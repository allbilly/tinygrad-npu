#!/usr/bin/env python3
"""Split each prefill into main-thread CPU, total CPU, and time off-CPU.

The reference configuration does identical work in every trial -- 475 prefill
submits, 128 prompt tokens, identical generated ids -- yet prefill wall time ranges
1,204..19,637 ms. So the question is where the time goes.

Three quantities, deliberately kept apart:

  main_cpu_ms   /proc/<pid>/task/<pid>/stat utime+stime -- the main thread alone.
                Only this can be compared with one thread's wall time. Using the
                process-wide figure instead makes cpu exceed wall by the pool's
                parallelism and produces nonsense (4.7x wall once).
  cpu_total_ms  /proc/<pid>/stat utime+stime -- every thread, so
                cores_busy = cpu_total_ms / wall_ms is the average number of cores
                the trial actually kept busy.
  off_cpu_ms    wall - main_cpu_ms -- the main thread was not running. The state
                says why:
                  D  uninterruptible, i.e. in the kernel (RKNPU_JOB_BLOCK ioctl)
                  S  interruptible sleep (futex / poll / read)
                and `wchan` names the kernel function it was parked in.

Decode is measured the same way as a control: it is stable across trials.

Usage:
  DEV=CPU .venv/bin/python extra/rockchip/trial_phase_probe.py \
      --report R.json --out O.jsonl -- <benchmark command...>
"""
from __future__ import annotations

import argparse
import collections
import hashlib
import json
import os
import pathlib
import signal
import subprocess
import sys
import threading
import time

NPU_FREQ = "/sys/class/devfreq/fdab0000.npu/cur_freq"
TEMP = "/sys/class/thermal/thermal_zone0/temp"


def read_stat(pid: int) -> dict:
    """Host CPU time, faults and state. Field N of /proc/pid/stat is f[N-3].

    Two different quantities, because conflating them made `main_cpu` exceed wall:
      cpu_*   /proc/<pid>/stat        sum over every thread (main + pool workers)
      main_*  /proc/<pid>/task/<pid>  the main thread alone
    """
    out = {}
    for key, path in (("cpu", f"/proc/{pid}/stat"), ("main", f"/proc/{pid}/task/{pid}/stat")):
        try:
            raw = pathlib.Path(path).read_text()
        except OSError:
            continue
        _, tail = raw.rsplit(")", 1)
        f = tail.split()
        try:
            out[f"{key}_utime"], out[f"{key}_stime"] = int(f[11]), int(f[12])
            out[f"{key}_minflt"], out[f"{key}_majflt"] = int(f[7]), int(f[9])
            if key == "main":
                out["state"] = f[0]
        except (IndexError, ValueError):
            continue
    return out


def read_status(pid: int) -> dict:
    out = {}
    try:
        for line in pathlib.Path(f"/proc/{pid}/status").read_text().splitlines():
            key, _, rest = line.partition(":")
            if key in ("VmRSS", "VmSwap"):
                out[key] = int(rest.split()[0])
    except (OSError, ValueError):
        pass
    return out


def read_int(path: str) -> int:
    try:
        return int(pathlib.Path(path).read_text().split()[0])
    except (OSError, ValueError, IndexError):
        return -1


def read_wchan(pid: int) -> str:
    try:
        return pathlib.Path(f"/proc/{pid}/wchan").read_text().strip() or "running"
    except OSError:
        return "?"


def read_report_snapshot(path: str) -> dict:
    """Digest the captured graph and replay state after a trial.

    `captured_calls` is the op mix of the graph the JIT captured. If the model is being
    re-captured between trials, this changes; if the same graph is being replayed, it does
    not. `native_execution` carries the replay's run count and fallback reason.
    """
    try:
        report = json.loads(pathlib.Path(path).read_text())
    except (OSError, json.JSONDecodeError):
        return {}
    calls = report.get("captured_calls") or {}
    native = report.get("native_execution") or {}
    digest = hashlib.sha256(json.dumps(calls, sort_keys=True).encode()).hexdigest()[:12]
    return {"trials_done": len(report.get("trials") or []),
            "capture_digest": digest,
            "captured_ops": {phase: sum(ops.values()) if isinstance(ops, dict) else 0
                             for phase, ops in calls.items()},
            "native": {phase: {"runs": state.get("runs"), "reason": state.get("reason")}
                       for phase, state in native.items()}}


class Sampler(threading.Thread):
    """Polls the process every `period` seconds until stopped."""

    def __init__(self, pid: int, period: float = 0.1):
        super().__init__(daemon=True)
        self.pid, self.period = pid, period
        self.samples: list[dict] = []
        self.stop = threading.Event()

    def run(self) -> None:
        while not self.stop.is_set():
            row = {"t": time.perf_counter(), "npu_hz": read_int(NPU_FREQ),
                   "temp_c": round(read_int(TEMP) / 1000, 1)}
            row.update(read_stat(self.pid))
            if row.get("cpu_utime") is not None:
                row["wchan"] = read_wchan(self.pid)
                row.update(read_status(self.pid))
                self.samples.append(row)
            self.stop.wait(self.period)

    def at(self, when: float) -> dict:
        """The last sample taken at or before `when`."""
        best = {}
        for row in self.samples:
            if row["t"] <= when:
                best = row
            else:
                break
        return best

    def between(self, start: float, end: float) -> list[dict]:
        return [row for row in self.samples if start <= row["t"] <= end]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--report", required=True, help="the benchmark's --report path")
    ap.add_argument("--out", required=True, help="where to write the per-window rows")
    ap.add_argument("cmd", nargs=argparse.REMAINDER)
    args = ap.parse_args()
    cmd = [c for c in args.cmd if c != "--"]
    if not cmd:
        print("no command given", file=sys.stderr)
        return 2

    proc = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                            text=True, bufsize=1, preexec_fn=os.setsid)
    sampler = Sampler(proc.pid)
    sampler.start()
    events: list[dict] = []
    snapshots: list[dict] = []
    try:
        for line in proc.stdout:
            line = line.rstrip("\n")
            now = time.perf_counter()
            print(line, flush=True)
            try:
                payload = json.loads(line)
            except json.JSONDecodeError:
                continue
            if isinstance(payload, dict) and payload.get("event") in ("first_token", "run", "ready"):
                events.append({"t": now, "event": payload["event"], "index": payload.get("index"),
                               "first_token_ms": payload.get("first_token_ms"),
                               "decode_tps": payload.get("decode_tps"),
                               "prefill_submits": payload.get("prefill_submits"),
                               "decode_submits": payload.get("decode_submits")})
                if payload["event"] == "run":
                    snapshot = read_report_snapshot(args.report)
                    if snapshot:
                        snapshots.append(snapshot)
    finally:
        if proc.poll() is None:
            os.killpg(os.getpgid(proc.pid), signal.SIGKILL)
        sampler.stop.set()
        sampler.join(timeout=2)

    # A prefill window runs from the previous trial's `run` event to this trial's
    # `first_token`; a decode window from `first_token` to `run`.
    rows, open_prefill = [], None
    for ev in events:
        if ev["event"] == "ready":
            open_prefill = ev
        elif ev["event"] == "run":
            if open_prefill is not None:
                rows.append(finish(sampler, open_prefill, ev, "decode"))
            open_prefill = ev
        elif ev["event"] == "first_token":
            if open_prefill is not None:
                rows.append(finish(sampler, open_prefill, ev, "prefill"))
            open_prefill = ev
    pathlib.Path(args.out).write_text("\n".join(json.dumps(r) for r in rows) + "\n")

    print(f"\n{'phase':<8}{'idx':>4}{'wall_ms':>9}{'probe_ms':>9}{'main_ms':>9}{'total_ms':>9}"
          f"{'cores':>7}{'off_cpu':>9}{'D%':>6}{'S%':>6}")
    for r in rows:
        print(f"{r['phase']:<8}{r['index']:>4}{r['wall_ms']:>9.0f}{r['probe_wall_ms']:>9.0f}"
              f"{r['main_cpu_ms']:>9.0f}{r['cpu_total_ms']:>9.0f}{r['cores_busy']:>7.2f}"
              f"{r['off_cpu_ms']:>9.0f}{r['d_pct']:>5.0f}%{r['s_pct']:>5.0f}%")
    print(f"\n{'phase':<8}{'idx':>4}  where the main thread waited (top 3)")
    for r in rows:
        waits = "  ".join(f"{name}:{count}" for name, count in r["top_wchan"])
        print(f"{r['phase']:<8}{r['index']:>4}  {waits}")
    print(f"\n{'trial':>5}{'capture':>16}{'captured_ops':>16}  replay state")
    for snap in snapshots:
        ops = " ".join(f"{k}={v}" for k, v in sorted(snap["captured_ops"].items()))
        nat = " ".join(f"{k}:runs={v['runs']},reason={v['reason']}" for k, v in sorted(snap["native"].items()))
        print(f"{snap['trials_done']:>5}{snap['capture_digest']:>16}{ops or '-':>16}  {nat}")
    print(f"\nwrote {args.out}")
    return 0


def finish(sampler: Sampler, start: dict, end: dict, phase: str) -> dict:
    a, b = sampler.at(start["t"]), sampler.at(end["t"])
    hz = os.sysconf("SC_CLK_TCK")
    main_ticks = (b.get("main_utime", 0) - a.get("main_utime", 0)) + (b.get("main_stime", 0) - a.get("main_stime", 0))
    total_ticks = (b.get("cpu_utime", 0) - a.get("cpu_utime", 0)) + (b.get("cpu_stime", 0) - a.get("cpu_stime", 0))
    main_ms = main_ticks * 1000.0 / hz
    total_ms = total_ticks * 1000.0 / hz
    probe_wall_ms = (end["t"] - start["t"]) * 1000.0
    wall_ms = probe_wall_ms
    if phase == "prefill" and end.get("first_token_ms"):
        wall_ms = end["first_token_ms"]
    window = sampler.between(start["t"], end["t"])
    states = collections.Counter(row.get("state", "?") for row in window)
    total = max(1, sum(states.values()))
    # Only count wchan for samples that were not running, so "running" cannot
    # dominate the list and hide the actual wait.
    waits = collections.Counter(row.get("wchan", "?") for row in window if row.get("state") != "R")
    return {"phase": phase, "index": end.get("index"), "wall_ms": wall_ms,
            "probe_wall_ms": probe_wall_ms,
            "main_cpu_ms": main_ms, "cpu_total_ms": total_ms,
            "cores_busy": total_ms / probe_wall_ms if probe_wall_ms else 0.0,
            "off_cpu_ms": wall_ms - main_ms,
            "main_pct": 100.0 * main_ms / wall_ms if wall_ms else 0.0,
            "d_pct": 100.0 * states.get("D", 0) / total,
            "s_pct": 100.0 * states.get("S", 0) / total,
            "states": dict(states),
            "top_wchan": waits.most_common(3),
            "majflt": b.get("cpu_majflt", 0) - a.get("cpu_majflt", 0),
            "npu_hz": b.get("npu_hz"), "temp_c": b.get("temp_c"),
            "vmrss_kb": b.get("VmRSS"), "vmswap_kb": b.get("VmSwap"),
            "prefill_submits": end.get("prefill_submits"),
            "decode_submits": end.get("decode_submits")}


if __name__ == "__main__":
    sys.exit(main())
