#!/usr/bin/env python3
"""Find what changes between the fast and slow prefill trials.

The reference's 1+3 pattern is 1,225 / 9,266 / 20,037 ms for the same 128-token
prefill. Clocks, temperature, model reload and page faults are all ruled out, so
something warms up between trials. This samples, at every trial boundary:

  - `majflt` from /proc/<pid>/stat          (pages fetched from storage)
  - the GGUF mapping's `Rss` from smaps     (how much of the file is resident)
  - `VmRSS` and `VmSwap`
  - the benchmark's own trial rows          (preparation and first-token times)
  - the replay's per-label counters, if ONPU_REPLAY_PROFILE is on

Usage: DEV=CPU .venv/bin/python extra/rockchip/monitor_trials.py -- <benchmark command...>
"""
from __future__ import annotations

import argparse
import json
import os
import pathlib
import signal
import subprocess
import sys
import time


def read_int(path: str, default: int = -1) -> int:
    try:
        return int(pathlib.Path(path).read_text().split()[0])
    except (OSError, ValueError, IndexError):
        return default


def repin(pid: int, cpus: str) -> list[int]:
    """Re-pin any thread that escaped the affinity mask. Returns the tids moved."""
    moved = []
    allowed = {int(c) for c in cpus.split(",")}
    try:
        tids = [int(p.name) for p in pathlib.Path(f"/proc/{pid}/task").iterdir()]
    except OSError:
        return moved
    for tid in tids:
        try:
            cpu = int(pathlib.Path(f"/proc/{pid}/task/{tid}/stat").read_text().split()[38])
        except (OSError, ValueError, IndexError):
            continue
        if cpu in allowed:
            continue
        try:
            os.sched_setaffinity(tid, allowed)
            moved.append(tid)
        except OSError:
            pass
    return moved


def sample(pid: int, gguf: str) -> dict:
    out = {}
    try:
        stat = pathlib.Path(f"/proc/{pid}/stat").read_text().split()
        out["majflt"] = int(stat[11])
        out["minflt"] = int(stat[9])
    except (OSError, ValueError, IndexError):
        pass
    try:
        for line in pathlib.Path(f"/proc/{pid}/smaps").read_text().splitlines():
            if line.startswith("VmRSS"):
                out["vmrss_kb"] = int(line.split()[1])
            if line.startswith("VmSwap"):
                out["vmswap_kb"] = int(line.split()[1])
    except OSError:
        pass
    try:
        block, inside = {}, False
        for line in pathlib.Path(f"/proc/{pid}/smaps").read_text().splitlines():
            if gguf in line:
                inside = True
                continue
            if inside and line.startswith("Rss:"):
                out["gguf_rss_kb"] = int(line.split()[1])
                break
            if inside and not line.startswith(("Size:", "KernelPageSize:", "MMUPageSize:", "Rss:", "Pss:", "Shared", "Private", "Referenced", "Anonymous", "LazyFree", "AnonHugePages", "ShmemPmdMapped", "FilePmdMapped", "Shared_Hugetlb", "Private_Hugetlb", "Swap:", "SwapPss:", "Locked", "THPeligible", "VmFlags:")):
                inside = False
    except OSError:
        pass
    out["temp_c"] = round(read_int("/sys/class/thermal/thermal_zone0/temp", 0) / 1000, 1)
    out["t"] = round(time.time(), 2)
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--gguf", default="Qwen3.5-4B-Q8_0.gguf")
    ap.add_argument("--report", required=True, help="the benchmark's --report path")
    ap.add_argument("--out", required=True)
    ap.add_argument("--pin", default="", help="cpu list to keep every thread on, e.g. 4,5,6,7")
    ap.add_argument("cmd", nargs=argparse.REMAINDER)
    args = ap.parse_args()
    cmd = [c for c in args.cmd if c != "--"]
    if not cmd:
        print("no command given", file=sys.stderr)
        return 2

    proc = subprocess.Popen(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                            preexec_fn=os.setsid)
    rows, seen = [], -1
    try:
        while proc.poll() is None:
            try:
                report = json.loads(pathlib.Path(args.report).read_text())
                trials = report.get("trials") or []
            except (OSError, json.JSONDecodeError):
                trials = []
            # Sample every poll, not only at boundaries: the preparation phase is where
            # a warm-up would live, and it happens before the first trial exists.
            if args.pin:
                moved = repin(proc.pid, args.pin)
            else:
                moved = []
            row = sample(proc.pid, args.gguf)
            if moved:
                row["repinned"] = moved
            row["trials_done"] = len(trials)
            if len(trials) != seen:
                seen = len(trials)
                row["boundary"] = True
                if trials:
                    last = trials[-1]
                    row["first_token_ms"] = last.get("first_token_ms")
                    row["warmup"] = last.get("warmup")
            rows.append(row)
            if row.get("boundary"):
                print(json.dumps(row), flush=True)
            time.sleep(2)
    finally:
        if proc.poll() is None:
            os.killpg(os.getpgid(proc.pid), signal.SIGKILL)
    pathlib.Path(args.out).write_text("\n".join(json.dumps(r) for r in rows) + "\n")
    print(f"wrote {args.out} ({len(rows)} samples)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
