#!/usr/bin/env python3
"""Per-interval wall comparison of the shipped tree against the oNPU ordered trace.

Both engines are segmented by the same rule: an interval starts at one attention call's start and
ends at the next one's. Ours comes from `replay_c.SITE_STAMPS` (`trials[*].layer_ms`, one clock read
per marker); the reference comes from its own ordered call ledger, whose attention call opens each
block. Interval `k+1` therefore holds block `k`'s attention, output projection and FFN plus the next
block's input and QKV preparation; interval 0 is the prologue and interval 35 closes block 34 and the
head.

  .venv/bin/python extra/rockchip/layer_table_stamps.py docs/rknpu/results/stamps-shipped-all
"""
from __future__ import annotations

import json
import pathlib
import statistics as st
import sys

RESULTS = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results"
REF = RESULTS / "ref-gemma4-schedule/run3/calls.jsonl"


def reference_intervals(path: pathlib.Path, marker: str) -> list[float]:
  with path.open() as trace:
    calls = json.loads(next(trace))["calls"]
  starts = [i for i, (name, _) in enumerate(calls) if marker in name]
  if len(starts) != 35:
    raise ValueError(f"{path} has {len(starts)} attention markers, expected 35")
  edges = [0] + starts + [len(calls)]
  return [sum(ns for _, ns in calls[a:b]) / 1e6 for a, b in zip(edges, edges[1:])]


def main() -> int:
  run = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else RESULTS / "stamps-shipped-all"
  rep = json.loads((run / "report.json").read_text())
  if rep["problems"]:
    raise SystemExit(f"INVALID run: {rep['problems']}")
  trials = [t for t in rep["trials"] if t.get("layer_ms") is not None]
  if len(trials) < 2 or any(len(t["layer_ms"]) != 36 for t in trials):
    raise ValueError("expected 36 stamp intervals in every trial")
  widths = {len(t["layer_ms"]) for t in trials}
  if widths != {36}:
    raise ValueError(f"inconsistent interval counts {widths}")
  per_trial = [t["layer_ms"] for t in trials]
  ours = [st.median(x[i] for x in per_trial) for i in range(36)]
  spread = [max(x[i] for x in per_trial) - min(x[i] for x in per_trial) for i in range(36)]
  ref = reference_intervals(REF, "CPU:rockchip_cpu_attention")
  if len(ref) != 36:
    raise ValueError(f"reference has {len(ref)} intervals, expected 36")

  # Interval 0 starts at the trial's clock read, before `model(...)` dispatches, so it carries our
  # harness entry and is not comparable to a ledger that opens at its first call. It is shown and
  # excluded from every total below.
  print("| Interval | Covers | oNPU (ms) | Ours (ms) | Gap (ms) | Ours spread (ms) |")
  print("| -------: | ------ | --------: | --------: | -------: | ---------------: |")
  for i, (r, o, s) in enumerate(zip(ref, ours, spread, strict=True)):
    covers = ("prologue (entry)" if i == 0 else "blk 34 + head" if i == 35
              else f"blk {i - 1} rest + blk {i} head")
    print(f"| {i:8d} | {covers:20s} | {r:9.2f} | {o:9.2f} | {o - r:+8.2f} | {s:16.3f} |")
  r1, o1 = sum(ref[1:]), sum(ours[1:])
  print(f"| 1-35     |        | {r1:9.2f} | {o1:9.2f} | {o1 - r1:+8.2f} | {max(spread[1:]):16.3f} |")

  groups = {"narrow blocks 0-13 (1-14)": (1, 15), "block 14 = L15 (15)": (15, 16),
            "wide blocks 15-33 (16-34)": (16, 35), "block 34 + head (35)": (35, 36)}
  print("\n| Group | oNPU (ms) | Ours (ms) | Gap (ms) |")
  print("| ----- | --------: | --------: | -------: |")
  for name, (lo, hi) in groups.items():
    r, o = sum(ref[lo:hi]), sum(ours[lo:hi])
    print(f"| {name:24s} | {r:9.2f} | {o:9.2f} | {o - r:+8.2f} |")

  print(f"\ntrials: {len(trials)}  temperature {min(t['temp_c'] for t in trials):.1f}-"
        f"{max(t['temp_c'] for t in trials):.1f} C  submits/tasks "
        f"{ {(t['submits'], t['tasks']) for t in trials} }")
  print(f"pack kernels off/on {[rep['identities'][a]['pack_kernels'] for a in ('off', 'on')]}, "
        f"wide group offsets {[rep['identities'][a]['wide_pack_group_offsets'] for a in ('off', 'on')]}")
  print(f"which={rep['which']}  identity: identical-arm control (both captures are the shipped tree)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
