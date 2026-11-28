#!/usr/bin/env python3
"""bench_replay_c with the replay segment cap chosen on the command line.

`replay_c.MAX_CALLS_PER_SEG` is read when the replay is compiled, so it has to be set before
`install()`. The shipped value (64) is documented as "the minimum of the measured curve", but that
curve predates the current call mix: a decode token is now 119-175 fused calls in 18 segments on
Qwen2-0.5B, and every segment is one entry into the executor. This exists to price a launch.

  HALF=1 DEV=CPU .venv/bin/python extra/rockchip/bench_segs.py <segs> --ckpt <gguf> --name n \
      --out <dir> --npu --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3
"""
from __future__ import annotations

import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import thread_split  # noqa: E402

thread_split.install()

from tinygrad.llm.kernels import replay_c as RC  # noqa: E402

if len(sys.argv) < 2:
  raise SystemExit("usage: bench_segs.py <calls-per-segment> <bench_replay_c args...>")
RC.MAX_CALLS_PER_SEG = int(sys.argv.pop(1))
RC.install()

assert "rkpool" in __import__("tinygrad.runtime.support.c", fromlist=["DLL"]).DLL._loaded_, (
  "librkpool.so is not loaded: the four-way kernels would run serially")

import bench_llm  # noqa: E402

print(f"[bench_segs] MAX_CALLS_PER_SEG={RC.MAX_CALLS_PER_SEG}", flush=True)
raise SystemExit(bench_llm.main(replay_installed=True))
