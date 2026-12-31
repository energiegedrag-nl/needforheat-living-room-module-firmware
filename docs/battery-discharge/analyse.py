"""Analyse one LiPo discharge of an M5Stack CoreInk. See README.md in this folder.

    python analyse.py <experiment folder> [--import raw.tsv --device 8 --start 2026-12-15T05:30Z --end 2026-12-22T06:20Z]

--import rewrites <experiment>/data.csv from a raw export (columns dev, t, name, value, ...); without it the stored
data.csv is used. --end leaves out what came after the stop (USB). The lower chart also shows the other experiments
in this folder. Prints the tables of the report and writes curve.png. Needs numpy, pandas and matplotlib.
"""
import argparse
import pathlib

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

HERE = pathlib.Path(__file__).parent
# No CO2 or presence: this repository is public and the data come from a home.
KEEP = {"battery_voltage__V": "lipo_V", "battery_soc__0": "fw_soc", "battery_remaining__h": "fw_hours_left",
        "bbase_cells__V": "cells_V", "bbase_charge__A": "charge_A", "bbase_starts": "starts",
        "temp_in__degC": "temp_C", "heartbeat": "heartbeat"}
LEVELS = [4.00, 3.95, 3.90, 3.85, 3.80, 3.78, 3.76, 3.75, 3.74, 3.73, 3.72, 3.70, 3.68, 3.65, 3.60, 3.55, 3.50, 3.45, 3.40]
ALIGN = 3.95         # V: reached by every discharge so far
KNEE_SLOPE = -8.0    # mV/h over 3 h, below 3.72 V: the steep end has begun (definition in README.md)
PLATEAU_SLOPE = -2.0 # mV/h over 12 h, closer to zero than this: a plateau


def crossing(hours, volts, level):
    """First time the running minimum of the smoothed curve is at or below level."""
    low = np.minimum.accumulate(volts)
    hit = np.flatnonzero(low <= level)
    return hours[hit[0]] if len(hit) and hit[0] > 0 else np.nan


def smooth(v):
    return v.rolling(19, center=True, min_periods=6).mean().to_numpy()  # 3 hours


def slope(hours, volts, end, window):
    """Least-squares slope (mV/h) and its standard error over the window before end."""
    m = (hours > end - window) & (hours <= end)
    if m.sum() < 0.8 * window * 6:
        return np.nan, np.nan
    (a, _), cov = np.polyfit(hours[m], volts[m], 1, cov=True)
    return a * 1000, cov[0, 0] ** 0.5 * 1000


def main():
    p = argparse.ArgumentParser()
    p.add_argument("folder")
    p.add_argument("--import", dest="raw")
    p.add_argument("--device", type=int)
    p.add_argument("--start")
    p.add_argument("--end")
    a = p.parse_args()
    folder = pathlib.Path(a.folder)
    if a.raw:
        d = pd.read_csv(a.raw, sep="\t")
        d = d[(d.dev == a.device) & d.name.isin(KEEP)].copy()
        d["value"] = pd.to_numeric(d.value)
        d["t"] = pd.to_datetime(d.t)
        w = d.pivot_table(index="t", columns="name", values="value", aggfunc="first")  # a second reading in the same minute can be on USB
        w = w.rename(columns=KEEP)
        if a.end:
            w = w[w.index <= pd.Timestamp(a.end)]
        w = w[w.index >= pd.Timestamp(a.start)][[c for c in KEEP.values() if c in w]]
        w.index = w.index.strftime("%Y-%m-%dT%H:%M:%SZ")
        w.index.name = "time_utc"
        w.to_csv(folder / "data.csv", lineterminator="\n")
    x = pd.read_csv(folder / "data.csv", index_col="time_utc", parse_dates=True)
    v = x.lipo_V
    h = (x.index - x.index[0]).total_seconds().to_numpy() / 3600
    gaps = np.diff(h) * 60
    print(f"{len(x)} rounds, {x.index[0]} to {x.index[-1]}; intervals other than 10 min: {(abs(gaps - 10) > 0.5).sum()}; "
          f"missing cell voltage: {x.cells_V.isna().sum() if 'cells_V' in x else 'no BatteryBASE'}; heartbeat not 1: {(x.heartbeat != 1).sum()}")
    s = smooth(v)
    old = pd.read_csv(HERE / "reference" / "2022-b4b.csv", comment="#")

    print("\nlevel  first reached (3 h mean)   h since previous   2022")
    prev = None
    for level in LEVELS:
        c = crossing(h, s, level)
        if np.isnan(c):
            continue
        o = np.interp(-level, -old.V, old.hours)
        step = f"{c - prev[0]:14.1f} {o - prev[1]:10.1f}" if prev else ""
        print(f"{level:.2f}   {(x.index[0] + pd.Timedelta(hours=c)):%Y-%m-%d %H:%MZ} {step}")
        prev = (c, o)

    print("\nslope of the raw voltage up to the last round (mV/h, +- standard error):")
    for window in (3, 6, 12, 24):
        print("  %2d h: %.1f +- %.1f" % ((window,) + slope(h, v.to_numpy(), h[-1], window)))
    s12 = np.array([slope(h, v.to_numpy(), e, 12)[0] for e in h])
    s3 = np.array([slope(h, v.to_numpy(), e, 3)[0] for e in h])
    late = v.to_numpy() < 3.85
    flat = np.flatnonzero((s12 > PLATEAU_SLOPE) & late)
    print("plateau (12 h slope above %.0f mV/h): %s" % (PLATEAU_SLOPE, "windows ending %s to %s" % (x.index[flat[0]], x.index[flat[-1]]) if len(flat) else "none yet"))
    knee = np.flatnonzero((s3 < KNEE_SLOPE) & (s < 3.72))
    print("knee (3 h slope below %.0f mV/h, under 3.72 V): %s" % (KNEE_SLOPE, x.index[knee[0]] if len(knee) else "not reached"))
    up = (x.index.hour % 3 == 2) & (x.index.minute == 0)
    r = (v - s) * 1000
    print(f"upload rounds read {r[up].mean() - r[~up].mean():.0f} mV against the other rounds; "
          f"scatter of the others {r[~up].std():.0f} mV")

    ink, muted, grid = "#0b0b0b", "#52514e", "#e1e0d9"
    plt.rcParams.update({"font.size": 10, "text.color": ink, "axes.labelcolor": muted, "xtick.color": muted, "ytick.color": muted})
    fig, (ax, bx) = plt.subplots(2, 1, figsize=(9, 8), facecolor="#fcfcfb")
    ax.plot(x.index, v, ".", ms=3, color="#b5b4ad", label="each round")
    ax.plot(x.index, s, lw=2, color="#257de0", label="3 h mean")
    ax.set_title("LiPo voltage, radio on (UTC)", loc="left", color=ink)
    ax.legend(frameon=False)
    ax.axhline(3.40, lw=1, color=muted) if v.min() < 3.5 else None
    bx.plot(h - crossing(h, s, ALIGN), s, lw=2, color="#257de0", label=f"this discharge ({folder.name[:10]})")
    others = [f for f in sorted(HERE.glob("20*/data.csv")) if f.parent.resolve() != folder.resolve()]
    for f, color in zip(others, ("#1a9a6c", "#8a63d2", "#c2407a")):
        y = pd.read_csv(f, index_col="time_utc", parse_dates=True).lipo_V
        hy, sy = (y.index - y.index[0]).total_seconds().to_numpy() / 3600, smooth(y)
        bx.plot(hy - crossing(hy, sy, ALIGN), sy, lw=2, color=color, label=f.parent.name)
    bx.plot(old.hours - np.interp(-ALIGN, -old.V, old.hours), old.V, lw=2, ls="--", color="#f47230",
            label="Brains4Buildings 2022 (other CoreInk, upload every round)")
    bx.axhline(3.40, lw=1, color=muted)
    bx.text(-43, 3.41, "stop: 3.40 V", color=muted)
    bx.set_xlim(-45, 145)
    bx.set_ylim(3.25, 4.2)
    bx.set_xlabel(f"hours since {ALIGN:.2f} V")
    bx.set_title(f"Aligned at {ALIGN:.2f} V (V)", loc="left", color=ink)
    bx.legend(frameon=False, loc="lower left", bbox_to_anchor=(0, 0.2))
    for q in (ax, bx):
        q.set_facecolor("#fcfcfb")
        q.grid(color=grid, lw=0.8)
        q.spines[:].set_visible(False)
    fig.tight_layout()
    fig.savefig(folder / "curve.png", dpi=130)


if __name__ == "__main__":
    main()
