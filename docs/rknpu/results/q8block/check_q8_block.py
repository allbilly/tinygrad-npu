#!/usr/bin/env python3
"""Vectorised Q8_0 block unpack vs the scalar byte-at-a-time form the generated kernels emit.

`r_16_32_4` and `E_80_32_64_4` both read a Q8_0 row (34-byte blocks: fp16 scale + 32 int8) with
scalar byte loads, reconstruct each value as `(float)scale * (float)(signed char)b`, and only then
multiply/square. 2 KB therefore costs 34 us.

This builds both forms from one source, checks the **values and the reduced result are bitwise
equal**, and times them on 256 rows (one 2560-value row per block set, i.e. the shape of
`E_80_32_64_4`). Host only: no model, no NPU.

  python docs/rknpu/results/q8block/check_q8_block.py
"""
import ctypes, pathlib, statistics as st, subprocess, tempfile, time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent

C = r"""
#include <arm_neon.h>
#include <string.h>
#include <math.h>
typedef __fp16 f16;

static inline float h2f(unsigned short b) { f16 h; memcpy(&h, &b, 2); return (float)h; }

/* The form the generated kernels use: one scalar load and one convert per value. */
void unpack_scalar(const unsigned char *p, float *dst, int nblocks) {
  for (int b = 0; b < nblocks; b++) {
    const unsigned char *blk = p + b * 34;
    unsigned short sb; memcpy(&sb, blk, 2);
    float d = h2f(sb);
    for (int i = 0; i < 32; i++) dst[b * 32 + i] = d * (float)(signed char)blk[2 + i];
  }
}

/* Vector form: two 16-byte loads, s8 -> s16 -> s32 -> f32, one multiply. Bitwise identical
   because each value is the same pair of exact conversions and the same single multiply. */
void unpack_vec(const unsigned char *p, float *dst, int nblocks) {
  for (int b = 0; b < nblocks; b++) {
    const unsigned char *blk = p + b * 34;
    unsigned short sb; memcpy(&sb, blk, 2);
    float32x4_t dv = vdupq_n_f32(h2f(sb));
    int8x16_t q0 = vld1q_s8((const int8_t *)(blk + 2));
    int8x16_t q1 = vld1q_s8((const int8_t *)(blk + 18));
    int16x8_t w0 = vmovl_s8(vget_low_s8(q0)),  w1 = vmovl_s8(vget_high_s8(q0));
    int16x8_t w2 = vmovl_s8(vget_low_s8(q1)),  w3 = vmovl_s8(vget_high_s8(q1));
    float32x4_t f[8] = {
      vcvtq_f32_s32(vmovl_s16(vget_low_s16(w0))),  vcvtq_f32_s32(vmovl_s16(vget_high_s16(w0))),
      vcvtq_f32_s32(vmovl_s16(vget_low_s16(w1))),  vcvtq_f32_s32(vmovl_s16(vget_high_s16(w1))),
      vcvtq_f32_s32(vmovl_s16(vget_low_s16(w2))),  vcvtq_f32_s32(vmovl_s16(vget_high_s16(w2))),
      vcvtq_f32_s32(vmovl_s16(vget_low_s16(w3))),  vcvtq_f32_s32(vmovl_s16(vget_high_s16(w3)))};
    for (int j = 0; j < 8; j++) vst1q_f32(dst + b * 32 + j * 4, vmulq_f32(f[j], dv));
  }
}

/* The reduction the generated kernel does, kept in the same order so it can be compared bitwise. */
float norm_scalar(const float *v, int n) {
  float s = 0.0f;
  for (int i = 0; i < n; i++) s += v[i] * v[i];
  return sqrtf(s * (1.0f / (float)n) + 1e-6f);
}
"""


def build():
  d = pathlib.Path(tempfile.mkdtemp(prefix="q8-"))
  c, so = d / "q8.c", d / "q8.so"
  c.write_text(C)
  r = subprocess.run(["clang", "-O2", "-shared", "-fPIC", "-Werror=incompatible-pointer-types",
                      "-o", str(so), str(c)], capture_output=True, text=True)
  assert r.returncode == 0, r.stderr[:1500]
  lib = ctypes.CDLL(str(so))
  for fn in ("unpack_scalar", "unpack_vec"):
    getattr(lib, fn).argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_int]
  lib.norm_scalar.argtypes, lib.norm_scalar.restype = [ctypes.c_void_p, ctypes.c_int], ctypes.c_float
  return lib


def main() -> int:
  lib = build()
  rng = np.random.default_rng(11)
  rows, depth = 256, 2560                      # E_80_32_64_4: 256 rows of 2560
  blocks = depth // 32
  scales = (rng.standard_normal(rows * blocks).astype(np.float32) * 0.01).astype(np.float16)
  qs = rng.integers(-127, 128, size=(rows, blocks, 32), dtype=np.int8)
  packed = np.zeros((rows, blocks * 34), np.uint8)
  sb = scales.view(np.uint16).reshape(rows, blocks)
  for b in range(blocks):
    packed[:, b * 34 + 0] = (sb[:, b] & 0xFF).astype(np.uint8)
    packed[:, b * 34 + 1] = (sb[:, b] >> 8).astype(np.uint8)
    packed[:, b * 34 + 2:b * 34 + 34] = qs[:, b, :].view(np.uint8)

  a = np.zeros(rows * depth, np.float32); b = np.zeros(rows * depth, np.float32)
  lib.unpack_scalar(packed.ctypes.data, a.ctypes.data, rows * blocks)
  lib.unpack_vec(packed.ctypes.data, b.ctypes.data, rows * blocks)
  same_vals = np.array_equal(a.view(np.uint32), b.view(np.uint32))
  print(f"values bitwise equal: {same_vals}  max|diff| {float(np.max(np.abs(a - b))):.3g}")

  na = np.array([lib.norm_scalar(a[i * depth:(i + 1) * depth].ctypes.data, depth) for i in range(rows)])
  nb = np.array([lib.norm_scalar(b[i * depth:(i + 1) * depth].ctypes.data, depth) for i in range(rows)])
  same_norm = np.array_equal(na.view(np.uint32), nb.view(np.uint32))
  print(f"norms bitwise equal:  {same_norm}  max|diff| {float(np.max(np.abs(na - nb))):.3g}")
  assert same_vals and same_norm, "vectorised Q8_0 unpack is not bitwise identical"

  def bench(fn, out):
    ts = []
    for _ in range(9):
      t0 = time.perf_counter(); fn(packed.ctypes.data, out.ctypes.data, rows * blocks)
      ts.append((time.perf_counter() - t0) * 1e3)
    return st.median(ts)

  ms_s, ms_v = bench(lib.unpack_scalar, a), bench(lib.unpack_vec, b)
  print(f"\nunpack {rows} rows x {depth} values (the E_80_32_64_4 shape):")
  print(f"  scalar {ms_s:6.2f} ms   vector {ms_v:6.2f} ms   {ms_s/ms_v:.2f}x")
  print(f"  the generated kernel measured 1.57 ms for this shape in the fast capture,")
  print(f"  i.e. {6.1:.1f} us/row; the vectoriser's ceiling is the scalar time above.")


if __name__ == "__main__":
  raise SystemExit(main())
