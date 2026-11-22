#!/usr/bin/env python3
"""How much of our fused elementwise loop is vectorisable arithmetic?

`dequant_dot.c` computes the exact inner loop our generated kernels run (64 int8 loads, 16-term dot
per output, scale, guarded exp2 sigmoid) twice: scalar, and with NEON widening + FMA. Both use the
same polynomial, so the outputs must match bitwise; the harness asserts that before timing, then
times them ABBA in one process.

  make -C docs/rknpu dequant-dot
"""
from __future__ import annotations
import ctypes, pathlib, statistics as st, subprocess, sys, time

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
ITERS = 1 << 16
ROUNDS, REPS = 5, 20

so = HERE / "dequant_dot.so"
r = subprocess.run(["clang", "-O2", "-fPIC", "-shared", "-o", str(so), str(HERE / "dequant_dot.c")],
                   capture_output=True, text=True)
if r.returncode: raise SystemExit(f"compile failed:\n{r.stderr[:1200]}")
lib = ctypes.CDLL(str(so))
for fn in (lib.dd_scalar, lib.dd_neon):
  fn.argtypes = [ctypes.POINTER(ctypes.c_float), ctypes.POINTER(ctypes.c_int8),
                 ctypes.POINTER(ctypes.c_float), ctypes.c_int, ctypes.c_float]

import numpy as np
rng = np.random.default_rng(7)
q = (rng.integers(-127, 128, size=ITERS * 64, dtype=np.int16).astype(np.int8))
w = (rng.standard_normal(16).astype(np.float32) * 0.1)
scale = np.float32(0.0078125)

a = np.zeros(ITERS * 4, np.float32); b = np.zeros(ITERS * 4, np.float32)
lib.dd_scalar(a.ctypes.data_as(ctypes.POINTER(ctypes.c_float)), q.ctypes.data_as(ctypes.POINTER(ctypes.c_int8)),
              w.ctypes.data_as(ctypes.POINTER(ctypes.c_float)), ITERS, float(scale))
lib.dd_neon(b.ctypes.data_as(ctypes.POINTER(ctypes.c_float)), q.ctypes.data_as(ctypes.POINTER(ctypes.c_int8)),
            w.ctypes.data_as(ctypes.POINTER(ctypes.c_float)), ITERS, float(scale))
same = np.array_equal(a.view(np.uint32), b.view(np.uint32))
print(f"scalar vs NEON: bitwise {'EQUAL' if same else 'DIFFERENT'} "
      f"(max abs {float(np.abs(a - b).max()):.3e})")
if not same:
  raise SystemExit("outputs differ; timing would compare different work")

def run(fn) -> float:
  t0 = time.perf_counter_ns()
  for _ in range(REPS): fn(a.ctypes.data_as(ctypes.POINTER(ctypes.c_float)),
                           q.ctypes.data_as(ctypes.POINTER(ctypes.c_int8)),
                           w.ctypes.data_as(ctypes.POINTER(ctypes.c_float)), ITERS, float(scale))
  return (time.perf_counter_ns() - t0) / REPS / ITERS   # ns per iteration (4 outputs)

sc, ne = [], []
for _ in range(ROUNDS):
  sc.append(run(lib.dd_scalar)); ne.append(run(lib.dd_neon))
  ne.append(run(lib.dd_neon)); sc.append(run(lib.dd_scalar))
s, n = st.median(sc), st.median(ne)
print(f"{'iters':>8}{'scalar ns/it':>14}{'NEON ns/it':>12}{'ratio':>8}{'spread s/n':>14}")
print(f"{ITERS:>8}{s:>14.2f}{n:>12.2f}{s/n:>8.2f}x{100*(max(sc)-min(sc))/s:>7.1f}%/{100*(max(ne)-min(ne))/n:.1f}%")
print(f"\nour E_1024_4 is 1024 iterations at 68.6 ns/iter (70.3 us); the same loop at the NEON rate "
      f"would be {1024*n/1000:.1f} us")
