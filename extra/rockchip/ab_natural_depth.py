#!/usr/bin/env python3
"""A/B one model row across the 896/1280 natural-depth recipe, same command, alternating processes.

The variant is a module constant, so it cannot be toggled inside one captured forward. This wrapper
sets `ops_rockchip._INT8_NATURAL_DEPTHS` before the bench runs and then executes `bench_replay_c.py`
with the remaining arguments verbatim, so both arms use one argv and one protocol:

  python extra/rockchip/ab_natural_depth.py padded  --ckpt ... --name qwen2-padded-a  --out ... --npu --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3
  python extra/rockchip/ab_natural_depth.py natural --ckpt ... --name qwen2-natural-a --out ... --npu --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3

`padded` is exactly the tree before the change (896 -> 1024, 1280 -> 1536); `natural` is the candidate.
Run them A,B,B,A and compare per-trial medians, not two single numbers.
"""
from __future__ import annotations

import os, pathlib, runpy, sys

# Must be set before any tinygrad import: importing ops_rockchip first initialises the default device,
# and this board's default is CL (Mali), which cannot compile the CPU kernels the plan build needs.
os.environ.setdefault("DEV", "CPU")

from tinygrad.runtime import ops_rockchip as O

HEAD = frozenset((576, 768, 1152, 2304))          # the set before this change
NEW = frozenset((576, 768, 896, 1152, 1280, 2304))  # + the two expert/hidden widths

arm = sys.argv[1]
if arm not in ("padded", "natural"): raise SystemExit("first argument must be 'padded' or 'natural'")
O._INT8_NATURAL_DEPTHS = HEAD if arm == "padded" else NEW
print(f"[ab-natural] arm={arm} natural depths {sorted(O._INT8_NATURAL_DEPTHS)}", flush=True)

sys.argv = [str(pathlib.Path(__file__).with_name("bench_replay_c.py"))] + sys.argv[2:]
runpy.run_path(sys.argv[0], run_name="__main__")
