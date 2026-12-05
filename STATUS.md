# Status of the battery work (handover, 4 December 2026, ~20:00)

A snapshot for whoever picks this up (person or Claude session), independent of any assistant's memory. The
TODO lists in the repositories hold the longer-term items; this file holds the state of the work in flight.
Remove it when the stack below is merged.

## Running now

* **Long-term battery test** of device `FE2E-979798` (CoreInk on BatteryBASE, full LiPo and full LADDA cells),
  firmware **v2.0.0-rc.16**, erased and flashed via the Cockpit, provisioned 4 Dec 18:38 local with the app APK of
  needforheat-gearup-app PR #81 (run 47353096700). Server check at 18:38: `booted_fw` v2.0.0-rc.16, intervals
  600 / 10800 / 0. Uploads on battery at local 00, 03, 06 … h; first check after 21:00 local: all rounds since
  18:38 present, no gaps.
* Earlier run (rc.13, 4 Dec 09:45–15:39 local): no missing rounds; the backlog of a server outage
  (nfh-vm down ~12:00–13:34) was uploaded at the next retry. CoreInk 4.13 → 4.08 V in 3.8 h.
* Open question: does the CoreInk drain differently with the LADDA cells in the BatteryBASE?

## Test builds of this repository

Tags on branch `feat/upload-schedule` (PR #40), each a pre-release when published:

| Tag | Generic firmware branch | What |
|---|---|---|
| v2.0.0-rc.16 | `feat/default-server` (#86) | one build for test and production, no server flags; in the test now |
| v2.0.0-rc.17 | `feat/qr-power-state` (#88, first version) | superseded: the off footer did not fit |
| v2.0.0-rc.18 | `feat/qr-power-state` (#88) | provisioning QR footer: **Scan met app · Aan** / **Uit · Zet aan** |
| v2.0.0-rc.19 | `feat/qr-power-state` (#88, 13ca4b6) | switching on by hand opens the menu (no "Opgestart", no round); person tile always ("-" without a paired smartphone) |
| v2.0.0-rc.20 | `feat/qr-power-state` (#88) | on USB turning the wheel up or down wakes the module (the press no longer does) |
| v2.0.0-rc.21 | `feat/qr-power-state` (#88) | switching off (power button 10 s, 15-min pairing timeout) lands in deep sleep: the module no longer comes back by itself; the timeout shows "Uit" |

Next real-life test: rc.21 + app with the pairing fix (below) + the rewritten installation manual, starting the
way a participant would: the device arrives switched off showing the QR code with "Uit · Zet aan".

## What the firmware does (generic stack #82 → #83 → #86 → #88, as in rc.19)

Behaviour a tester sees on the CoreInk, and the reason behind it; details in the commit messages of the generic
firmware PRs.

**Rounds and power**

* On battery the module is **off between rounds**: the RTC alarm switches it on every 10 minutes (`*/10`). Right
  after the power-off it lands in deep sleep with GPIO1 and GPIO12 held low, so a collapsing rail cannot brown it
  out into a latched-on state (3 Dec: battery drained in 10 h).
* On USB the power stays: the module sleeps instead and its timer wakes it a few seconds before the next round
  (that wake is a scheduled round, not a start by hand). Turning the wheel up or down wakes it too (ext0 GPIO37,
  ext1 GPIO39); the press does not (the ESP32 has two such wake sources).
* On battery nothing but the power button and the RTC alarm can switch the module on: the wheel is not wired to the
  power-on circuit, so it does nothing while the module is off.
* Safety net on battery (#80): at every start the alarm for the next 10-minute boundary is set at once, a round
  watchdog restarts a round that hangs, and the round's stage is kept in NVS (breadcrumbs) so the next start reports
  where the previous one stopped. The alarm is read back before the power-off (retried once, else `AlarmNotSet`).
* Switching off on purpose (power button held 10 s; no pairing within 15 minutes) cuts the power and lands in deep
  sleep the same way; on USB it then sleeps until the power button. Until rc.21 it kept running and the UART's TX
  line latched the power on again: the module came back with "Scan met app · Aan".
* No power-off while the dial is in use: 30 s after the last turn or press, 2 minutes in the smartphones list;
  the menu is closed and the overview drawn before switching off.

**Starting the module**

| Start | What happens |
|---|---|
| RTC alarm (battery) or timer wake (USB) | a scheduled round: measure; upload only at an upload moment |
| power button on battery / turning the wheel on USB, paired module | **menu opens at once**, no round; closing it shows the last overview (kept in RTC memory and, since rc.19, in NVS); "Nu meten" measures |
| right after pairing | "Gekoppeld" steps until the first measurement |
| restart by the firmware (watchdog, crash, "Wifi opnieuw") | "Opgestart" and a round at once |
| not paired | provisioning QR; footer **Scan met app · Aan**, or **Uit · Zet aan** while it is switched off |

A USB flash or plugging USB into a switched-off module is a power-on too: since rc.19 a paired module then opens the
menu instead of measuring at once; choose "Nu meten" for a measurement right away.

**Uploads** (#82, #83)

* On battery uploads follow the server's `upload_schedule` in local time (`0 */3`: 00, 03, 06 … h; per-device
  offset 0 for now). On mains every round uploads; a start by hand, "Nu meten" and a new firmware version upload too.
* After a failed upload: retry after 1, 2, 4, 8 … rounds, never past the next upload moment; a full buffer gives no
  extra tries. Upload interval at most 24 h (whole hours dividing a day); pending limit "buffer half full".
* While uploads fail: from 3/4 buffer keep every 2nd round, from 7/8 every 4th (thinned at write time); dropping the
  oldest sector is the last resort.
* At a new version the device reports `booted_fw` and its intervals (`measurement_interval__s`,
  `upload_interval__s`, `upload_offset__s`), so the server knows them per device.
* One build for test and production (#86): production is built in; the app can point a device to the test server
  while provisioning.

**Screen** (design B)

* Header: date (no clock), Wi-Fi icon (connected, or the last upload not late), battery bars or USB.
* Big CO₂ value; tiles temperature, humidity and **persons** (smartphones that answered the last Bluetooth scan;
  "-" before a smartphone is paired; the count is kept in NVS and the overview is redrawn when it changes).
* Footer: "verstuurd 12:00", with the weekday when not today ("verstuurd di 23:50"), or the number of measurements
  not yet uploaded. Battery nearly empty: a full-screen "Batterij bijna leeg" (with one beep series 08–21 h when
  switched on in the menu).
* Rule for people: **turn the wheel to open the menu** (awake, or asleep on USB); when nothing happens the module is
  off: **press the power button**, which switches it on and opens the menu.
* Menu: Status (incl. next upload moment), Batterij, Nu meten, Wifi opnieuw, Smartphones (with presence detection).

## Pull requests in flight (energiegedrag-nl)

Generic firmware stack (merge in this order): #82 batch upload 3 h → #83 upload schedule → #86 default server →
#88 QR on/off → #87 rename twomes → nfh. Docs: #84 (developer docs v3, merge after #83/#86/#87),
#85 TODO updates.

| Repository | PR | What |
|---|---|---|
| needforheat-gearup-app | #81 | per-device intervals; **fix 4-12**: after pairing the app jumped back to "Apparaat verbinden … not found" (invalidating `["devices"]` refetched the activation screen's query); APK run 47402456838 |
| this repository | #36 | manuals: FAQ 12 (dial on battery), installation for a module that arrives switched off |
| this repository | #42 | rename (device type `nfh-co2-occupancy-scd41-m5coreink-firmware`) |
| needforheat-p1-reader-firmware | #15, #16 | one build per board; rename |
| needforheat-presence-detector-firmware / boiler-monitor-firmware | #11 / #12 | device type rename only |
| energiegedrag-cockpit | #31, #32 | deploying docs; rename |
| needforheat-server-configuration | #12 | v1 stacks removed, `NFH_*` variables (rename them in Portainer before redeploying a v2 stack) |
| needforheat-diagnosis-software, manual-server, boiler-monitor-hardware, static-analysis | #4, #19, #6, #1 | rename |
| this repository | #74 | to be closed by hand |

## twomes → nfh rename: done on the server (4 Dec)

* needforheat-server-api #46 merged, **v2.13.0 deployed** on nfh-vm (`NFH_API_TAG`, backup `.env.bak-2.12.0`): a
  type `nfh-x` also answers to the hash of `twomes-x`, so firmware with the old type name (rc.16 … rc.18) still
  provisions.
* `device_type` rows renamed to `nfh-…` in the production database (ids 1–3), API restarted.
* needforheat-manuals #21 merged and the manual server refreshed: friendly names ("woonkamermodule") work again.
* Decisions: new device names with the new type names (CRC prefix changes), NVS `nfh_storage` without migration,
  database names `twomes` / `twomes_v2` and historical Twomes names stay.

## Notes for working on this

* Local ESP-IDF 6 builds fail on Windows (path length while unpacking the framework): use the CI build checks,
  which run on every PR.
* Read-only server checks: `ssh nfh-vm`; the database password is in the MariaDB container's environment, e.g.
  `docker compose exec -T mariadb sh -c 'mariadb -u"$MARIADB_USER" -p"$MARIADB_PASSWORD" "$MARIADB_DATABASE"'`
  in `~/needforheat`.
