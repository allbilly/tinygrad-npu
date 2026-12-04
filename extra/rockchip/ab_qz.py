#!/usr/bin/env python3
"""A/B our scalar `qz_row_n_pack` against a vector `fcvtns` form, same math, same blocked store.

The quantise class is the last one at ~2x the reference's total (ours ~24 ms after the pack removes
the gate/up dequantise, reference 12.04 ms). This isolates the routine itself on the model's own
shape (128 rows x 1536) and requires the codes to be bitwise before any timing is trusted.

  DEV=CPU .venv/bin/python extra/rockchip/ab_qz.py
"""
from __future__ import annotations

import ctypes
import pathlib
import subprocess
import tempfile
import time

import numpy as np

ROWS, DEPTH = 128, 1536
REPS = 9

SRC = r"""
typedef float F4 __attribute__((aligned(16), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(16), ext_vector_type(4)));
static inline float ft_exp2(float x);
static inline I4 rk_cvtns(F4 x) {
#if defined(__aarch64__)
  I4 q; __asm__("fcvtns %0.4s, %1.4s" : "=w"(q) : "w"(x)); return q;
#else
  I4 q; for (int j = 0; j < 4; j++) q[j] = (int)__builtin_nearbyintf(x[j]); return q;
#endif
}
__attribute__((noinline)) void qz_scalar(const float *xr, signed char *o, const float *w, float eps) {
  const int depth = DEPTH, k = DEPTH, r = 0, rows = ROWS;
  float ss = 0.0f;
  for (int i = 0; i < depth; i++) ss += xr[i] * xr[i];
  const float rms = 1.0f / __builtin_sqrtf(ss / (float)depth + eps);
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float a = v < 0.0f ? -v : v;
    if (a > largest) largest = a;
  }
  float scale = largest / 127.0f; if (scale < 1e-8f) scale = 1e-8f;
  float inv = 1.0f / scale;
  for (int i = 0; i < k; i++) o[((i/16)*rows + r)*16 + i%16] = 0;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float q = __builtin_nearbyintf(v * inv);
    if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
    o[((i/16)*rows + r)*16 + i%16] = (signed char)q;
  }
}
__attribute__((noinline)) void qz_vec(const float *xr, signed char *o, const float *w, float eps) {
  const int depth = DEPTH, k = DEPTH, r = 0, rows = ROWS;
  F4 ss4 = (F4)0;
  for (int i = 0; i < depth; i += 4) ss4 += *(const F4 *)(xr + i) * *(const F4 *)(xr + i);
  float ss = ss4[0] + ss4[1] + ss4[2] + ss4[3];
  const float rms = 1.0f / __builtin_sqrtf(ss / (float)depth + eps);
  F4 mx = (F4)0;
  for (int i = 0; i < depth; i += 4) {
    F4 v = (*(const F4 *)(xr + i) * (F4)rms) * *(const F4 *)(w + i);
    F4 a = v >= (F4)0 ? v : (F4)0 - v;
    mx = a > mx ? a : mx;
  }
  float largest = mx[0];
  for (int j = 1; j < 4; j++) if (mx[j] > largest) largest = mx[j];
  float scale = largest / 127.0f; if (scale < 1e-8f) scale = 1e-8f;
  const F4 inv = (F4)(1.0f / scale);
  for (int i = 0; i < depth; i += 4) {
    F4 v = ((*(const F4 *)(xr + i) * (F4)rms) * *(const F4 *)(w + i)) * inv;
    I4 q = rk_cvtns(v);
    q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
    signed char *dst = o + ((i/16)*rows + r)*16 + i%16;
    for (int j = 0; j < 4; j++) dst[j] = (signed char)q[j];
  }
}
"""


def build(d: pathlib.Path) -> ctypes.CDLL:
  src = SRC.replace("DEPTH", str(DEPTH)).replace("ROWS", str(ROWS))
  c, so = d / "qz.c", d / "qz.so"
  c.write_text(src)
  r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", str(c), "-o", str(so)],
                     capture_output=True, text=True)
  if r.returncode != 0:
    raise SystemExit(r.stderr[-3000:])
  lib = ctypes.CDLL(str(so))
  for name in ("qz_scalar", "qz_vec"):
    fn = getattr(lib, name)
    fn.restype = None
    fn.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_float]
  return lib


def main() -> int:
  rng = np.random.default_rng(3)
  x = (rng.standard_normal(ROWS * DEPTH, dtype=np.float32) * 0.03)
  w = rng.uniform(0.5, 1.5, ROWS * DEPTH).astype(np.float32)
  lib = build(pathlib.Path(tempfile.mkdtemp(prefix="qz-")))
  out_a = np.zeros(ROWS * DEPTH, dtype=np.int8)
  out_b = np.zeros(ROWS * DEPTH, dtype=np.int8)
  args = lambda o: (x.ctypes.data, o.ctypes.data, w.ctypes.data, 1e-6)
  lib.qz_scalar(*args(out_a)); lib.qz_vec(*args(out_b))
  same = np.array_equal(out_a, out_b)
  best = {}
  for name, fn, o in (("scalar", lib.qz_scalar, out_a), ("vec", lib.qz_vec, out_b)):
    fn(*args(o))
    b = float("inf")
    for _ in range(REPS):
      t = time.perf_counter(); fn(*args(o)); b = min(b, (time.perf_counter() - t) * 1e3)
    best[name] = b
  elems = ROWS * DEPTH
  print(f"128x{DEPTH} = {elems} elements, best of {REPS}, serial")
  for k, v in best.items():
    print(f"  {k:6s} {v:7.3f} ms   {v * 1e6 / elems:5.2f} ns/element")
  print(f"  ratio scalar/vec {best['scalar'] / best['vec']:.2f}x   codes bitwise: {same}")
  return 0 if same else 1


if __name__ == "__main__":
  raise SystemExit(main())
