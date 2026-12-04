#!/usr/bin/env python3
"""Record every clock domain continuously while a benchmark runs.

The reference report samples clocks only at trial boundaries (`clocks_before` /
`clocks_after`), so a domain that drops *during* a prefill is invisible to it. Prefill
streams the weights, so a DDR drop is exactly the kind of thing that would show up as a
slow prefill with an unchanged submit count.

Writes one JSON row per poll with `time.perf_counter()` timestamps, which on Linux is
CLOCK_MONOTONIC and therefore comparable across processes.

Usage: python extra/rockchip/sample_clocks.py --out clocks.jsonl [--seconds N]
"""
from __future__ import annotations

import argparse
import json
import pathlib
import sys
import time

DOMAINS = {
    "npu": "/sys/class/devfreq/fdab0000.npu/cur_freq",
    "gpu": "/sys/class/devfreq/fb000000.gpu/cur_freq",
    "ddr": "/sys/class/devfreq/dmc/cur_freq",
    "cpu0": "/sys/devices/system/cpu/cpufreq/policy0/scaling_cur_freq",
    "cpu4": "/sys/devices/system/cpu/cpufreq/policy4/scaling_cur_freq",
    "cpu6": "/sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq",
}
TEMP = "/sys/class/thermal/thermal_zone0/temp"


def read(path: str) -> int:
    try:
        return int(pathlib.Path(path).read_text().split()[0])
    except (OSError, ValueError, IndexError):
        return -1


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--seconds", type=float, default=1800.0)
    ap.add_argument("--period", type=float, default=0.1)
    args = ap.parse_args()
    out = pathlib.Path(args.out)
    started = time.perf_counter()
    rows = 0
    with out.open("w") as handle:
        while time.perf_counter() - started < args.seconds:
            row = {"t": round(time.perf_counter(), 4), "temp_c": round(read(TEMP) / 1000, 1)}
            for name, path in DOMAINS.items():
                row[name] = read(path)
            handle.write(json.dumps(row) + "\n")
            handle.flush()
            rows += 1
            time.sleep(args.period)
    print(f"wrote {out} ({rows} samples)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
