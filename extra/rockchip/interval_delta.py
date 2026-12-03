#!/usr/bin/env python3
"""One block's own wall saving, separated from an arm-level offset.

`ab_fused_host.py` reports a paired delta per stamp interval, but an arm whose whole host path is
slower moves *every* interval, not just the target one (`M618`: 1.58 ms on all 36 intervals and
4.01 on the target). Localising a block therefore needs a control inside the same run: the median
delta of the intervals the change does not touch.

  .venv/bin/python extra/rockchip/interval_delta.py docs/rknpu/results/abba-block17-additive 18
"""
from __future__ import annotations

import json
import pathlib
import statistics as st
import sys

RESULTS = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results"


def main() -> int:
  run = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else RESULTS / "abba-block17-additive"
  target = int(sys.argv[2]) if len(sys.argv) > 2 else 18
  rep = json.loads((run / "report.json").read_text())
  per_round = rep["layer_deltas"]["per_round"]
  n = min(len(r) for r in per_round)
  if not 0 <= target < n:
    raise SystemExit(f"interval {target} out of range for {n} intervals")
  deltas = [r[target] for r in per_round]
  offsets = [st.median([x for i, x in enumerate(r) if i != target]) for r in per_round]
  effects = [d - o for d, o in zip(deltas, offsets)]
  trials = [t for t in rep["trials"] if t.get("layer_ms") is not None]
  on = [t["layer_ms"][target] for t in trials if t["arm"] == "on"]
  off = [t["layer_ms"][target] for t in trials if t["arm"] == "off"]
  print(f"run {run.name}  which={rep['which']}  problems={rep['problems']}")
  print(f"target interval {target}  rounds {len(per_round)}")
  print(f"  paired delta (off - on)   {[round(x, 2) for x in deltas]}   median {st.median(deltas):+.2f}")
  print(f"  arm offset (other 35)     {[round(x, 2) for x in offsets]}   median {st.median(offsets):+.2f}")
  print(f"  block's own effect        {[round(x, 2) for x in effects]}   median {st.median(effects):+.2f}")
  print(f"  off arm interval  min/med/max {min(off):.2f} / {st.median(off):.2f} / {max(off):.2f}")
  print(f"  on  arm interval  min/med/max {min(on):.2f} / {st.median(on):.2f} / {max(on):.2f}")
  gate = rep.get("logits_gate") or {}
  work = {(t["submits"], t["tasks"]) for t in trials}
  print(f"  logits bitwise={gate.get('bitwise')} digest={gate.get('sha256_16')} submits/tasks={work}")
  if st.median(effects) <= 0 or not all(e > 0 for e in effects):
    print("VERDICT: no local win -- the target interval did not move beyond the arm offset")
  else:
    print("VERDICT: local win in every round")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
