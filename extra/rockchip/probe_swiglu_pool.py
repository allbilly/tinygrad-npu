#!/usr/bin/env python3
"""Bitwise + timing check of swiglu_native's single-row pool arm against its serial build.

The decode case is `rows == 1`, where `_build` splits the float4 lane loop across the pool instead of
the row loop. That arm was unreachable while `_build` gated the pool on `rows >= THREADS`, so it had
never executed; forcing it on exposed an index bug in the `sw_row_range` call. This builds both
variants for the same shape, checks they agree bit for bit, and times them.

Each phase clears the program cache ONCE, then times the cached program -- clearing inside the loop
recompiles every call (measured: 1590 us/call, `compile_cached calls 202`), which is not the kernel.

  DEV=CPU .venv/bin/python extra/rockchip/probe_swiglu_pool.py [half] [calls]
"""
from __future__ import annotations

import pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # pins affinity to the A76 cluster
import thread_split; thread_split.install()
import numpy as np
from tinygrad import Tensor
from kernels.cpu import swiglu_native as SN

HALF = int(sys.argv[1]) if len(sys.argv) > 1 else 4864
CALLS = int(sys.argv[2]) if len(sys.argv) > 2 else 200
REAL_ADDR = SN._pool_addr


def use_pool(on: bool) -> None:
  SN._pool_addr = REAL_ADDR if on else (lambda: None)
  SN._PROGRAMS.clear()      # one compile per phase, never inside a timed loop


def call(x: Tensor) -> Tensor:
  return SN.gated(x, HALF).realize()


def phase(x: Tensor, pooled: bool) -> tuple[Tensor, float]:
  use_pool(pooled)
  out = call(x).numpy().copy()          # compiles the variant, then warms it
  ts = []
  for _ in range(CALLS):
    t0 = time.perf_counter()
    call(x)
    ts.append((time.perf_counter() - t0) * 1e6)
  return out, st.median(ts)


rng = np.random.default_rng(0)
x = Tensor(rng.standard_normal((1, 2 * HALF)).astype(np.float32)).realize()

serial, ms_serial = phase(x, False)
pooled, ms_pooled = phase(x, True)
use_pool(True)

same = np.array_equal(serial.view(np.int32), pooled.view(np.int32))
print(f"half={HALF} rows=1  bitwise_identical={same}  "
      f"max|diff|={0.0 if same else float(np.max(np.abs(serial - pooled))):g}  "
      f"nonzero={int(np.count_nonzero(serial))}/{serial.size}")
print(f"serial {ms_serial:7.2f} us/call   pooled {ms_pooled:7.2f} us/call   "
      f"speedup {ms_serial / ms_pooled:.2f}x   saved {ms_serial - ms_pooled:.2f} us x 24 layers "
      f"= {(ms_serial - ms_pooled) * 24 / 1000:.3f} ms/token")
