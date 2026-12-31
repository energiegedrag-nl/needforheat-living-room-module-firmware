# LiPo discharge curves of the CoreInk

Measured discharges of the LiPo in an M5Stack CoreInk, one folder per experiment, so configurations are never mixed.

| Discharge | Configuration | Data |
|---|---|---|
| [2026-12-15](2026-12-15-lrm-rc30-batterybase/report.md), complete to 3.40 V | LRM v2.0.0-rc.30, off between rounds, upload every 3 h, BatteryBASE with an empty NiMH set | raw rounds |
| [2026-12-26](2026-12-26-lrm-rc36-lipo-only/report.md), stopped at 3.92 V | other CoreInk, LRM v2.0.0-rc.36, off between rounds, upload every 3 h, no BatteryBASE, no CO2 sensor | raw rounds |
| 24 to 30 November 2026, 5 runs | same CoreInk, no BatteryBASE, older firmware that **never switched off** (about 9 h per discharge) | [raw rounds](reference/2026-11-always-on.csv) |
| 29 August to 3 September 2022 (Brains4Buildings) | **other CoreInk**, off between rounds, upload and screen every round, no BatteryBASE | [digitized from a figure](#source-of-the-2022-curve) and smoothed: [table](reference/2022-b4b.csv), no raw data |

### Source of the 2022 curve

![Closed circuit voltage of the CoreInk LiPo, 29 August to 3 September 2022](reference/2022-b4b-figure-5.6-right.png)

Figure 5.6 (right half), page 59 of: I. Dols, R.-J. Dikken, B. Eslami Mossallam, D. Fortini, S. van Gameren,
H. ter Hofte, W. Kornaat, Y. Li, R. van der Linden, B. Muller, H. Rahmani, B. Salcedo, N. Visser, K. Wisse,
[*Building and building systems energy prediction models to enhance energy flexibility control*](https://www.dgbc.nl/app/uploads/2025/12/B4B-WP2-D2.1-2.2-2.31-Energy-Prediction-Models.pdf),
Brains for Buildings (B4B), deliverable 2.1 - 2.2 - 2.3, 2023. The image is the original from the PDF, unchanged. The
[Publinova record](https://publinova.nl/product/building-and-building-systems-energy-prediction-models-to-enhance-energy-flexibility-control)
of the report says "all rights reserved": the image is quoted here and not covered by the licence of this repository.

## What is measured

* `battery_voltage__V`: read late in the round, **radio on**, mean of 8 ADC samples, rounded to 0.01 V. No peak values.
* The voltage at boot, before Wi-Fi, is **not uploaded**. `battery_soc__0` (rounded to 0.01) and `battery_remaining__h`
  are computed from it through the 2022 table: they are no independent measurement of charge.
* Current out of the LiPo is not measured, so no curve here gives mAh.
* The ADC offset of this CoreInk against a multimeter is not known, nor that of the 2022 device.

## Safety limits

The cell named in the 2022 report is the FLY 502728 (390 mAh). Its
[data sheet](https://atta.szlcsc.com/upload/public/pdf/source/20220914/26DADB1697C2AEB7516680D8C536C975.pdf) gives a
discharge cut-off of **3.0 V**; its protection board (DW01) only cuts at **2.45 V** (2.30 to 2.60 V). Whether this
CoreInk holds the same pack has not been checked.

* **Stop and charge at the first reading of 3.40 V or lower.** Never go on below 3.30 V.
* Firmware up to v2.0.0-rc.32 does **not** stop: "Batterij leeg" is only a screen. On 30 November 2026 it went on to 2.63 V.
  From rc.33 on the module switches itself off near 3.60 V.
* **Take the AAA cells out before the LiPo reaches 3.60 V.** Below 3.5 V the BatteryBASE hardware (U3) starts a charge by
  itself, also from a set the firmware marked empty. That would bend the curve and drain the NiMH cells deeper.
  `bbase_starts` does not count such a charge.
* Be present for the steep end: 3.5 to 3.3 V took about 1.5 h in 2022, and uploads come only every 3 h. The voltage of
  the last round is in the device menu, *Batterij*. If the end would fall in the night, switch off (hold the power button for
  10 s) and go on in the morning; note both times.

## Definitions

* **Level reached**: first time the centred 3 h mean is at or below the level.
* **Plateau**: slope over 12 h closer to zero than -2 mV/h (raw voltage, least squares).
* **Knee**: slope over 3 h steeper than -8 mV/h, below 3.72 V.

The thresholds were chosen on 19 December 2026, before the end of the first experiment; keep them when comparing.

## Protocol

1. Make a folder `<start date>-<firmware>-<configuration>` with a `report.md`: device, firmware, cell, what is attached,
   intervals, how it was charged, start time, planned stop.
2. Charge full on USB, unplug, do not touch. Log every disturbance (USB, menu, button, cells in or out) with its time.
3. Export the raw measurements (columns `dev, t, name, value`, tab-separated) and run
   `python analyse.py <folder> --import raw.tsv --device <id> --start <UTC> --end <UTC>`. Run it again on `data.csv` at any time.
4. In the report keep observation, interpretation and hypothesis apart. Add dated entries; do not rewrite earlier forecasts.
5. After the stop: charge first, let the buffered rounds upload, then export. Flash new firmware only after that.

CO₂ and presence are left out of `data.csv` on purpose: this repository is public.
