#!/usr/bin/env python3
"""Bitwise gate for the prefill softmax vectorisation (`RK_SM8VEC`), on the real kernel.

The change replaces the scalar `exp2_scalar` loop in `attn_headgroup8` with four-lane `exp2_vec4`
and a four-lane normalise, keeping the sum in the same ascending order. `exp2_vec4` is documented as
the scalar sequence lane for lane, so the whole prefill output must be **bitwise identical**.

This compiles `attn.c` twice with the flag off and on, runs both on the same buffers, and compares
the output with `memcmp`. It uses the prefill geometry (TOK=128, CAP=512, pos=0) and the same
`PVHOIST8`/`PVH8D8` arms the model runs, so the comparison is of the shipped code shape.

  .venv/bin/python extra/rockchip/check_softmax8_bitwise.py
"""
from __future__ import annotations

import ctypes
import pathlib
import subprocess
import sys
import tempfile

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
TOK, CAP = 128, 512
H, KVH, D = 16, 4, 256
DEFS = ["-DTOK=128", "-DCAP=512", "-DRK_SPLIT=0", "-DRK_POOL_ADDR_ULL=0",
        "-DRK_PVHOIST8=1", "-DRK_PVH8D8=1"]


def build(softmax_vec8: bool) -> ctypes.CDLL:
  d = pathlib.Path(tempfile.mkdtemp(prefix=f"sm8-{int(softmax_vec8)}-"))
  so = d / "attn.so"
  cmd = ["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", *DEFS,
         f"-DRK_SM8VEC={int(softmax_vec8)}", str(HERE / "attn.c"), "-o", str(so)]
  r = subprocess.run(cmd, capture_output=True, text=True)
  if r.returncode != 0:
    raise SystemExit(f"clang failed (RK_SM8VEC={int(softmax_vec8)})\n{r.stderr[-2000:]}")
  lib = ctypes.CDLL(str(so))
  lib.rockchip_attn.restype = None
  lib.rockchip_attn.argtypes = [ctypes.c_void_p]
  return lib


def main() -> int:
  rng = np.random.default_rng(3)
  q = ((rng.random((1, H, TOK, D), dtype=np.float32) - 0.5)).astype(np.float32)
  kv = ((rng.random((1, 2, KVH, CAP, D), dtype=np.float32) - 0.5).astype(np.float16))
  pos = np.array([0.0], dtype=np.float32)
  out = {k: np.zeros((TOK, H, D), dtype=np.float32) for k in (False, True)}
  libs = {k: build(k).rockchip_attn for k in out}
  keep = (q, kv, pos, out)  # buffers must outlive the calls

  for k in out:
    args = (ctypes.c_void_p * 4)(out[k].ctypes.data, q.ctypes.data, kv.ctypes.data, pos.ctypes.data)
    libs[k](args)

  a = out[False].view(np.uint32)
  b = out[True].view(np.uint32)
  differ = int((a != b).sum())
  print(f"prefill softmax vectorisation, TOK={TOK} CAP={CAP} pos=0, H={H} KVH={KVH} D={D}")
  print(f"outputs: {a.size} values, bitwise differences {differ}")
  print(f"off[0,0,:3] {np.round(out[False][0, 0, :3], 7)}")
  print(f"on [0,0,:3] {np.round(out[True][0, 0, :3], 7)}")
  import time
  times = {}
  for k in out:
    args = (ctypes.c_void_p * 4)(out[k].ctypes.data, q.ctypes.data, kv.ctypes.data, pos.ctypes.data)
    best = 1e9
    for _ in range(20):
      t0 = time.perf_counter(); libs[k](args); best = min(best, time.perf_counter() - t0)
    times[k] = best * 1e3
  print(f"kernel time (isolated, best of 20): off {times[False]:.3f} ms  on {times[True]:.3f} ms  "
        f"on/off {times[True] / times[False]:.3f}x")
  print("VERDICT:", "PASS bitwise" if differ == 0 else "FAIL")
  return 0 if differ == 0 else 1


if __name__ == "__main__":
  raise SystemExit(main())
