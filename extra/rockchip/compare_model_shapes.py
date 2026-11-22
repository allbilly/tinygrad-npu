#!/usr/bin/env python3
"""Join the reference's per-call profile to this tree's census, per GEMM shape.

Both sides name the same geometry differently (`ROCKCHIP:rockchip_int8_1_2560_4096` vs
`rockchip_linear_1_2560_4096`), so the join key is the `_<m>_<n>_<k>` suffix, which is the only
thing that has to match for a cost comparison.

  python extra/rockchip/compare_model_shapes.py --ref <calls.jsonl> --ours <census.log>
"""
from __future__ import annotations

import argparse, collections, json, pathlib, re

SUFFIX = re.compile(r"_(\d+)_(\d+)_(\d+)$")


def shape_of(name: str):
    """GEMM rows only: the reference calls them `rockchip_int8_<m>_<n>_<k>`, ours `rockchip_linear_...`.
    CPU kernels such as `E_32_4_4` also end in three numbers, so the family must be checked first."""
    if "rockchip_int8" not in name and "rockchip_linear" not in name:
        return None
    m = SUFFIX.search(name)
    return (int(m.group(1)), int(m.group(2)), int(m.group(3))) if m else None


def ref_table(path: pathlib.Path, warm: int = 2):
    """Reference calls.jsonl: one object per step, `calls` = [[name, ns], ...]."""
    rows = [json.loads(l) for l in path.open() if l.strip()]
    rows = rows[warm:] or rows
    agg = collections.defaultdict(lambda: [0, 0.0])
    per_step = collections.Counter()
    for r in rows:
        per_step["n"] += 1
        for name, ns in r["calls"]:
            if not ns:
                continue
            s = shape_of(name)
            if s is None:
                continue
            a = agg[s]; a[0] += 1; a[1] += ns / 1e6
    steps = per_step["n"] or 1
    return {s: (n / steps, ms / steps) for s, (n, ms) in agg.items()}, steps


def ours_table(path: pathlib.Path):
    """Census log: `kernel  calls  wall us  submit us  sub/call` rows after the submit header."""
    out = {}
    for line in path.read_text().split("\n"):
        parts = line.split()
        if len(parts) != 5 or not parts[0].startswith("rockchip_linear"):
            continue
        name, calls, wall, submit, per_call = parts
        if not SUFFIX.search(name) or per_call.count(".") != 1:
            continue
        out[shape_of(name)] = (float(calls), float(submit) / 1000)
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--ref", required=True)
    ap.add_argument("--ours", required=True)
    ap.add_argument("--warm", type=int, default=2)
    args = ap.parse_args()
    ref, steps = ref_table(pathlib.Path(args.ref), args.warm)
    ours = ours_table(pathlib.Path(args.ours))
    print(f"reference steps {steps}; shapes ref {len(ref)} ours {len(ours)}")
    print(f"{'shape (m,n,k)':>22} {'calls/tok':>9} {'ref us':>8} {'ours us':>8} {'ref ms':>8} {'ours ms':>8} {'delta':>8}")
    tot_r = tot_o = 0.0
    for s in sorted(set(ref) | set(ours), key=lambda x: -(ref.get(x, (0, 0))[1])):
        rc, rms = ref.get(s, (0, 0.0))
        oc, oms = ours.get(s, (0, 0.0))
        r_ = rms * 1000 / rc if rc else 0.0
        o_ = oms * 1000 / oc if oc else 0.0
        tot_r += rms; tot_o += oms
        print(f"{str(s):>22} {max(rc, oc):9.0f} {r_:8.1f} {o_:8.1f} {rms:8.2f} {oms:8.2f} {oms-rms:+8.2f}")
    print(f"{'TOTAL gemm':>22} {'':>9} {'':>8} {'':>8} {tot_r:8.2f} {tot_o:8.2f} {tot_o-tot_r:+8.2f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
