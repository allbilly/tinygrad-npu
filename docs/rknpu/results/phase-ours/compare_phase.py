#!/usr/bin/env python3
"""Print the phase-level comparison: our prefill against the reference's 720/5,140/486.

The reference's own decomposition of its 1,206 ms prefill is not per kernel -- it is per phase:
how much wall the main thread is busy, how much CPU the process burns across all threads, how much
is blocked off-CPU, and the cores that implies. `trial_phase_probe.py` measures exactly those four,
so this is the only like-for-like decomposition between the two trees.

Usage: python compare_phase.py [phases.jsonl]
"""
from __future__ import annotations

import json, pathlib, statistics, sys, time

REFERENCE = {"wall_ms": 1206.0, "main_cpu_ms": 720.0, "cpu_total_ms": 5140.0,
             "cores_busy": 4.26, "off_cpu_ms": 486.0}


def main() -> int:
  path = pathlib.Path(sys.argv[1] if len(sys.argv) > 1
                      else pathlib.Path(__file__).parent / "phases.jsonl")
  # A progress log can be newer than the phases file it will eventually produce. Reading a stale
  # phases.jsonl silently compares an older configuration -- which is exactly what happened once.
  log = path.parent / "run-1402.log"
  if log.exists() and path.exists() and path.stat().st_mtime < log.stat().st_mtime:
    print(f"WARNING: {path.name} is older than {log.name} -- it may describe an earlier run.")
    print(f"         phases {time.ctime(path.stat().st_mtime)} vs log {time.ctime(log.stat().st_mtime)}")
  rows = [json.loads(l) for l in path.read_text().splitlines() if l.strip()]
  pre = [r for r in rows if r.get("phase") == "prefill"]
  # trial 0/1 are warm-up windows; the stable ones are the last three
  stable = pre[-3:] if len(pre) >= 3 else pre
  if not stable:
    print("no prefill rows"); return 2
  med = lambda k: statistics.median(r[k] for r in stable)

  print(f"stable prefill windows: {len(stable)}  (all prefill windows: {len(pre)})")
  print(f"{'quantity':16s} {'ours':>9s} {'reference':>10s} {'delta':>9s}")
  for key, name in (("wall_ms", "wall"), ("main_cpu_ms", "main-thread CPU"),
                    ("cpu_total_ms", "total CPU"), ("cores_busy", "cores busy"),
                    ("off_cpu_ms", "off-CPU")):
    ours = med(key)
    ref = REFERENCE[key]
    print(f"{name:16s} {ours:9.1f} {ref:10.1f} {ours-ref:+9.1f}")
  print()
  print("per window:")
  print(f"{'idx':>4s} {'wall':>7s} {'main':>7s} {'total':>7s} {'cores':>6s} {'off':>6s}")
  for r in stable:
    print(f"{r['index']:4d} {r['wall_ms']:7.0f} {r['main_cpu_ms']:7.0f} "
          f"{r['cpu_total_ms']:7.0f} {r['cores_busy']:6.2f} {r['off_cpu_ms']:6.0f}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
