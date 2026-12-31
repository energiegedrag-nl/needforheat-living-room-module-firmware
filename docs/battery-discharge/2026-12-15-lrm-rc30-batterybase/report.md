# Discharge from 15 December 2026: LRM rc.30 with BatteryBASE (finished 22 December)

Method, definitions and safety limits: [README](../README.md). Times in UTC (local time is one hour later).

## Configuration

* CoreInk living room module (server device 8), CO2L unit, firmware v2.0.0-rc.30; off between rounds, measures every
  10 minutes, uploads every 3 hours.
* BatteryBASE with 3 x IKEA LADDA AAA. It charges the LiPo only; it does not feed the CoreInk directly.
* Starts at the end of the last full BatteryBASE charge (15 December, about 05:20; not charged on USB).
* Same LiPo as the five always-on discharges of November, which ended at 2.63 to 3.46 V (last reading).

## Log

| Time | Event |
|---|---|
| 15 Dec 05:20 | BatteryBASE charge ends |
| 16 Dec 13:20 | 8th charge starts, cut within 10 minutes (about 5 mAh); set marked empty, no charge since |
| 19 Dec 11:00 | state of the first analysis below |
| 19 Dec, shortly before 13:06 | AAA cells taken out by the user (exact time not noted); LiPo about 3.72 V at the last analysis. From here the LiPo discharges alone. |
| 22 Dec 06:20 | 3.40 V: end of the discharge, USB connected |

## Analysis of 19 December, 11:00

![Voltage over time, and aligned with 2022](curve-2026-12-19.png)

**Observations**

* 610 rounds, all 10 minutes apart, no restart. Four rounds lack the cell voltage, none the LiPo voltage.
* Last readings 3.72 to 3.73 V. Slope over the last 12 h: -1.2 ± 0.1 mV/h; over 24 h: -2.2 ± 0.1 mV/h. On 17 and
  18 December it was about -4 mV/h.
* The plateau criterion is met for every 12 h window ending from 19 December 06:20 on, so it started around the
  evening of 18 December, near 3.75 V. The knee has not been reached.
* Time between levels (hours):

| From to | This discharge | 2022 |
|---|---:|---:|
| 3.90 to 3.80 V | 28.3 | 24.0 |
| 3.80 to 3.78 V | 5.3 | 16.1 |
| 3.78 to 3.73 V | 17.5 | 13.4 |
| 3.90 to 3.73 V | 51.2 | 53.6 |

* Upload rounds read 11 mV lower than the others; the others scatter by 4 mV. Indoor temperature stayed between about
  18.5 and 21 °C and shows no relation with the remaining scatter.

**Interpretation**

* The total time from 3.90 to 3.73 V is close to 2022, but the shape is not: the flat part of 2022 (3.78 to 3.80 V) is
  missing here, and this curve flattens lower. The 2022 table is therefore not a calibrated curve for this device.
* The firmware's hours left (18.3 h) lean on that table. The jump from 11 to 19 h at 06:10 was a learning step of the
  factor, not a change in the battery.

**Hypotheses, not decided by these data**

1. The ADCs differ: our 3.73 V would be about 3.79 V in 2022. Then far more time is left than the table says.
2. The cell has aged or suffered from the November discharges. Uploading every 3 h should cost a third less than in
   2022, yet the time is about the same; less capacity, or a higher use than modelled, would explain that.
3. This is the short shoulder just before the knee. The November runs also flattened, at 3.66 to 3.69 V under load.

**Forecast (made 19 December, 11:00)**

| Method | 3.70 V | 3.60 V |
|---|---|---|
| 2022 table as it is | 19 Dec 18:00 | 20 Dec 01:00 |
| 2022 and November curves fitted to this one | 20 Dec 10:00 to 22:30 | 20 Dec 19:00 to 22 Dec 09:00 |

Back-test: the same fits made with the data of 12 and 24 hours earlier put the present voltage 8 to 58 mV too high. They
run late, so the early side of the range deserves more weight.

**Open**: boot voltage not uploaded; no multimeter check; no current measurement; LiPo type not confirmed.

## Final analysis: complete to 3.40 V (written 31 December)

![Complete discharge, and aligned with the other discharges](curve.png)

**Observations**

* 1014 rounds from 15 December 05:30 to 22 December 06:20, all 10 minutes apart: 169 h from 4.12 to 3.40 V. Six rounds
  lack the cell voltage, none the LiPo voltage. The last reading before USB is used where a minute has two.
* The plateau ran without a break for 12 h windows ending from 19 December 06:20 to 20 December 17:00 (about 3.73 to
  3.68 V). Later windows met the criterion only now and then, near 3.67 V and, briefly, near 3.60 V.
* The knee was reached on 22 December at 02:00, about 4 h before the end, at 3.57 V.
* First single reading at or below 3.60 V: 21 December 17:00; 3.50 V: 22 December 05:00; 3.40 V: 06:20.
* Time between levels (3 h mean, hours):

| From to | This discharge | 2022 |
|---|---:|---:|
| 3.90 to 3.80 V | 28.3 | 24.0 |
| 3.80 to 3.73 V | 22.8 | 29.5 |
| 3.73 to 3.65 V | 51.7 | 13.0 |
| 3.65 to 3.60 V | 13.0 | 1.0 |
| 3.60 to 3.50 V | 7.3 | 1.7 |
| 3.90 to 3.50 V | 123.2 | 69.2 |

**The forecast of 19 December**

| Method | 3.70 V | 3.60 V |
|---|---|---|
| 2022 table as it is | 9 h too early | 44.5 h too early |
| 2022 and November curves fitted | 7 to 19 h too late | measured time is inside the range |
| Measured (3 h mean) | 20 Dec 03:10 | 21 Dec 21:30 |

**Interpretation**

* This CoreInk took 1.8 times as long from 3.90 to 3.50 V as the 2022 table says. The difference is nearly all below
  3.73 V: the table drops steeply where this device still had about three days left.
* Hypothesis 3 of 19 December (a short shoulder just before the knee) is refuted. The data do not separate hypothesis 1
  (ADC offset) from a real difference in the cell or its use.
* Below 3.60 V little time is left: 7 h to 3.50 V, then 1.5 h to 3.40 V.
