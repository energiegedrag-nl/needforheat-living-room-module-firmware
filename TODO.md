# TODO – needforheat-living-room-module-firmware

Open work for this repository. Done items are removed; what the firmware can do is in the [README](README.md#features).

Items that touch several repositories are written out in full in one *lead* repository; the others list them with a link (→). Keep the details up to date in the lead repository only.

## Now: needed to run at home this winter

- [ ] → Battery monitor: check the estimate over a full discharge (running since 4-12-2026 on a BatteryBASE) — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#battery)
- [ ] → Batched uploads: finish the field test — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#batch)

## Soon: robustness and correctness

- [ ] <a id="photos"></a>**New photos for the manual.** (1) The parts as they lie in the box, next to each other: CoreInk, BatteryBASE with batteries, CO2L with its cable. (2) How the BatteryBASE clicks onto the back. (3) The screen that asks for new AAA batteries, for FAQ 7 (the photo there asks for USB power).
- [ ] <a id="rhswap"></a>**Check humidity and temperature property mapping.** Values of `relativeHumidity` and `roomTempCO2` looked swapped in earlier data. Check the mapping in the firmware and fix it if needed. If old data is affected, correct it during preprocessing rather than in the stored data.
- [ ] <a id="lrmgaps"></a>**Investigate data gaps of the living room module.** Some modules had gaps or a clock that did not sync with NTP. Re-check with the current firmware (no reboot on outage, plausible timestamps, persistent buffer). Known causes: 1970 timestamps when NTP fails, 2036 when the RTC lost all power. Also affects: needforheat-generic-firmware.
- [ ] → Make OTA updates trustworthy and staged — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#ota)
- [ ] → Let generic and device-specific code share buttons — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#buttons)
- [ ] → Actions through the menu (Uitzetten); buttons only open it: test on a device — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#menuactions)
- [ ] → Provisioning after a Wi-Fi reset fails if a measurement interrupts it — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#provint)
- [ ] → Stable Bluetooth presence detection — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#btstab)

## Later: features and ideas

- [ ] <a id="scd41"></a>**SCD41 improvements.** Detect automatically whether the SCD41 is on a CO2L unit or a Proto HAT; consider single-shot or always-on mode. (Switching off between rounds and Wi-Fi only at upload moments are done: see the README.)
- [ ] → BatteryBASE: test and finish the cell estimate — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#batterybase)
- [ ] → Spread uploads over the devices of a campaign — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#upload)
- [ ] → E-ink screen glitches — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#einkfix)
- [ ] → Finish the rename from Twomes to NeedForHeat — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#rename)
- [ ] → CONTRIBUTING.md with the branching workflow — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#contrib)
- [ ] → Register phones for presence detection — see [needforheat-server-api](https://github.com/energiegedrag-nl/needforheat-server-api/blob/main/TODO.md#bt)
- [ ] → Fix links and errors in device manuals — see [needforheat-manuals](https://github.com/energiegedrag-nl/needforheat-manuals/blob/prd/TODO.md#manlinks)
