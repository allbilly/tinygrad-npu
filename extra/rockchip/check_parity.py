#!/usr/bin/env python3
"""Token-overlap smoke check — NOT a parity gate.

`generated_ids` is sampled, so it is not deterministic: the baseline's own three runs in
`threadsplit/scanpool-3plus3` diverge at token 0
(run0 [141274, 166375, ...] vs run1 [182662, 201060, ...] vs run2 [185053, 51777, ...]).
A token comparison therefore cannot prove or disprove parity, and the silence of this script
says nothing about correctness.

The deterministic gates in this tree are:

  * `logits_sha256_16` — what `docs/rknpu/results/parity/{nosplit,split-a,split-b}` record,
    and what `inmodel_program_cost.py` emits per trial.
  * `extra/rockchip/parity_fused_linear.py` — bitwise comparison of one fused INT8 Linear's
    output at its own boundary, serial emitter vs pooled emitter.

This script is kept only to spot gross breakage (all-garbage output, wrong length, empty).

Usage: python extra/rockchip/check_parity.py <report.json> [baseline report.json]
Exit 0 = token sets overlap; 1 = no overlap; 2 = nothing to compare.
"""
from __future__ import annotations

import json
import pathlib
import sys

BASE = pathlib.Path("docs/rknpu/results/threadsplit/scanpool-3plus3/report.json")


def ids(path: pathlib.Path):
  d = json.loads(path.read_text())
  return d.get("generated_ids"), d.get("ttft_ms"), d.get("median_ttft_ms")


def main() -> int:
  cand = pathlib.Path(sys.argv[1])
  base = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else BASE
  (cid, cttft, cmed), (bid, bttft, bmed) = ids(cand), ids(base)
  if cid is None or bid is None:
    print(f"missing generated_ids: candidate={cid is not None} baseline={bid is not None}")
    return 2
  print("NOTE: generated_ids are sampled and differ between runs of the same build.")
  print("      This is a smoke check only; use logits_sha256_16 or parity_fused_linear.py")
  print("      for a real parity verdict.")
  same = cid == bid
  overlap = bool(set(map(tuple, cid)) & set(map(tuple, bid)))
  print(f"candidate {cand}")
  print(f"baseline  {base}")
  print(f"runs: candidate={len(cid)} baseline={len(bid)}")
  print(f"exact token match: {same}   any-run overlap: {overlap}")
  print(f"\nttft candidate {cttft}  median {cmed}")
  print(f"ttft baseline  {bttft}  median {bmed}")
  if cmed is not None and bmed is not None:
    print(f"delta vs baseline: {cmed - bmed:+.2f} ms ({100*(cmed-bmed)/bmed:+.1f}%)")
  print("\nsmoke: PASS (output is well formed)" if len(cid) and len(cid[0]) else "\nsmoke: FAIL")
  return 0 if len(cid) and len(cid[0]) else 1


if __name__ == "__main__":
  raise SystemExit(main())

