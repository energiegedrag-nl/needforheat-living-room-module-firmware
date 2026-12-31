# Discharge from 26 December 2026: LRM rc.36 on the LiPo only (stopped early)

Method, definitions and safety limits: [README](../README.md). Times in UTC (local time is one hour later).

## Configuration

* Another CoreInk (server device 13, newer display panel), firmware v2.0.0-rc.36, no BatteryBASE, no CO2 sensor.
  Off between rounds, measures every 10 minutes, uploads every 3 hours.
* On battery since the evening of 24 December (rc.35). On USB for a few minutes on 26 December around 08:09, for the
  update to rc.36. The analysis starts after that, at 08:20 and 4.15 V.
* Stopped at 3.92 V on 29 December, after the round of 10:10, because the module was needed for something else.

## Analysis (written 31 December)

![Voltage over time, and aligned with the other discharges](curve.png)

* 444 rounds, all 10 minutes apart.
* From 4.00 to 3.95 V took 18.3 h, against 9.0 h for the [discharge of 15 December](../2026-12-15-lrm-rc30-batterybase/report.md)
  and 10.5 h in 2022.
* Upload rounds read 13 mV lower than the others.

**Not known**: whether that comes from the missing CO2 sensor, from the firmware, from the cell or from the ADC. The
discharge did not reach the plateau, so it says nothing about the total time.
