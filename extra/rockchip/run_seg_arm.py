#!/usr/bin/env python3
"""Run the certified bench with a chosen replay segment cap (calls per compiled C segment).

The decode token's 342 inlined calls are cut into 6 segments by `MAX_CALLS_PER_SEG` (64) alone - there are no
fallbacks - so the cap decides how many C frames a token runs as. Raising it to 512 gives one frame, which is
the reference's `scalar_decode_loop` shape.

  python extra/rockchip/run_seg_arm.py <cap> --ckpt ... --npu --prompt 128 --gen 16 ...
"""
import sys
cap = int(sys.argv[1]); sys.argv = [sys.argv[0]] + sys.argv[2:]
import pathlib
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import thread_split
thread_split.install()
from tinygrad.llm.kernels import replay_c
replay_c.install()
replay_c.MAX_CALLS_PER_SEG = cap
from bench_llm import main
if "--npu" not in sys.argv: sys.exit("requires --npu")
raise SystemExit(main())
