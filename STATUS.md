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

Next real-life test: rc.18 + app with the pairing fix (below) + the rewritten installation manual, starting the
way a participant would: the device arrives switched off showing the QR code with "Uit · Zet aan".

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
