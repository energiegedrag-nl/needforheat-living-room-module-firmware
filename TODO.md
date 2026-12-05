# TODO – needforheat-living-room-module-firmware

Open work for this repository. Done items are removed; what the firmware can do is in the [README](README.md#features).

Items that touch several repositories are written out in full in one *lead* repository; the others list them with a link (→). Keep the details up to date in the lead repository only.

## Now: needed to run at home this winter


## Soon: robustness and correctness

- [ ] <a id="rhswap"></a>**Check humidity and temperature property mapping.** Values of `relativeHumidity` and `roomTempCO2` looked swapped in earlier data. Check the mapping in the firmware and fix it if needed. If old data is affected, correct it during preprocessing rather than in the stored data.
- [ ] <a id="lrmgaps"></a>**Investigate data gaps of the living room module.** Some modules had gaps or a clock that did not sync with NTP. Re-check with the current firmware (no reboot on outage, plausible timestamps, persistent buffer). Known causes: 1970 timestamps when NTP fails, 2036 when the RTC lost all power. Also affects: needforheat-generic-firmware.
- [ ] → Make OTA updates trustworthy and staged — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#ota)
- [ ] → Upgrade to ESP-IDF 5.5 (WPA3, Wi-Fi 6) — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#idf)
- [ ] → Let generic and device-specific code share buttons — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#buttons)
- [ ] → Provisioning after a Wi-Fi reset fails if a measurement interrupts it — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#provint)
- [ ] <a id="people"></a>**Show the number of people present on the e-ink overview.** Presence detection already measures and uploads it (`occupancy__p`), but the overview only shows CO2, temperature and humidity (`src/scd41_task.cpp`). Add a third tile (`icon:person`) with the count of the most recent scan, or "–" when no phone is registered or presence detection is off. Needs a getter in needforheat-generic-firmware ([#einkstatus](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#einkstatus)). The scan runs on its own interval, so the count can be older than the CO2 value; show it only if the scan is at most one presence interval old.
- [ ] → More on the e-ink overview — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#einkstatus)
- [ ] → Stable Bluetooth presence detection — see [needforheat-presence-detector-firmware](https://github.com/energiegedrag-nl/needforheat-presence-detector-firmware/blob/main/TODO.md#btstab)
- [ ] → Use the ESP-IDF certificate bundle — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#crtbundle)

## Later: features and ideas

- [ ] <a id="scd41"></a>**SCD41 improvements.** Detect automatically whether the SCD41 is on a CO2L unit or a Proto HAT; consider single-shot or always-on mode; save energy on battery by sleeping between measurements and switching Wi-Fi on only to upload (mains power remains the recommendation).
- [ ] → Upload every few hours instead of every round (battery life 1.5×; with a BatteryBASE about 3–4 weeks), wear levelling of the persistent memory — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#batch)
- [ ] → E-ink screen glitches — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#einkfix)
- [ ] → Finish the rename from Twomes to NeedForHeat — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#rename)
- [ ] → CONTRIBUTING.md with the branching workflow — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#contrib)
- [ ] → Register phones for presence detection — see [needforheat-server-api](https://github.com/energiegedrag-nl/needforheat-server-api/blob/main/TODO.md#bt)
- [ ] → Fix links and errors in device manuals — see [needforheat-manuals](https://github.com/energiegedrag-nl/needforheat-manuals/blob/prd/TODO.md#manlinks)
