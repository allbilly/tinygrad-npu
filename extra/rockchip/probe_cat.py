#!/usr/bin/env python3
"""Which graph op allocates the 8 MB two-source concat in Phi3's prefill?

Phi3's prefill ledger contains a kernel, E_128_4096_4, that copies 16384 floats per row from two
buffers (12288 + 4096). It is memory-bound (32 calls x 16.8 MB at 23 GB/s), so the only way to
recover its 23 ms is to not materialise the concat at all - which needs the op that asks for it.

This wraps `Tensor.cat` and prints one line per (input shapes -> output shape) above a size floor,
with the model-side call sites, then runs one prefill. Diagnostic only: it does not change the graph.
"""
from __future__ import annotations

import pathlib, sys, traceback

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import thread_split

thread_split.install()
from tinygrad.llm.kernels import replay_c  # noqa: E402

replay_c.install()

from tinygrad import Tensor, dtypes  # noqa: E402

_orig = Tensor.cat
_seen: set[tuple] = set()


def cat(self: Tensor, *args: Tensor, dim: int = 0) -> Tensor:
  out = _orig(self, *args, dim=dim)
  try:
    n = out.numel()
  except Exception:
    n = -1
  if isinstance(n, int) and n >= 1 << 20 and out.dtype == dtypes.float:
    key = (tuple(self.shape), tuple(tuple(a.shape) for a in args), dim)
    if key not in _seen:
      _seen.add(key)
      frames = [f for f in traceback.extract_stack()
                if "/llm/" in f.filename or "/extra/rockchip/" in f.filename][-3:]
      where = " <- ".join(f"{pathlib.Path(f.filename).name}:{f.name}:{f.lineno}" for f in frames)
      print(f"CAT {tuple(self.shape)} + {[tuple(a.shape) for a in args]} dim={dim} -> {tuple(out.shape)}"
            f"  [{where}]", flush=True)
  return out


Tensor.cat = cat

import bench_llm  # noqa: E402

sys.argv = ["probe_cat.py", "--ckpt",
            "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Phi3-3.8B/Phi-3-mini-4k-instruct-Q8_0.gguf",
            "--name", "phi3-cat", "--out", "docs/rknpu/results/phi3-cat", "--npu",
            "--prompt", "128", "--gen", "1", "--context", "512", "--warmups", "0", "--runs", "1"]
raise SystemExit(bench_llm.main(replay_installed=True))
