#!/usr/bin/env python3
"""Does one fused dequantise+tanh-GELU kernel match the two-step path bit for bit?

Gemma4's 20 wide FFN blocks hand the gate and up halves over as two separate 128x12288 buffers.
Today each half is dequantised by the fused Linear's own tail (int32 plane -> fp32, `#pragma clang
fp-contract(off)`), and then `E_524288_3` computes `up * gate/(1+exp2(z))` with clang's *default*
contraction. A single kernel that does both therefore has to switch contraction mid-file: off for
the dequantise multiplies, on for the GELU polynomial. If that switch is wrong the output moves by
one ulp and every downstream row changes, so it is checked here on the real geometry before any
model code is touched.

  python extra/rockchip/bench_pack_vec.py
"""
from __future__ import annotations

import ctypes, pathlib, statistics as st, subprocess, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[2]
CAP = ROOT / "docs/rknpu/results/gemma4-src3/E_524288_3.457973.c"
WORK = ROOT / "extra/rockchip/pack_vec"
ROWS, HALF = 128, 12288

# The tail `_dequant_source` emits, one loop per part, contraction OFF (two roundings per element).
DEQ = r"""
#pragma clang fp contract(off)
static inline float dq(const int *src, float a, const float *w, int j) {
  return (float)src[j] * a * w[j];
}
void dequant(const int *rawg, const int *rawu, const float *a, const float *wg, const float *wu,
             float *outg, float *outu) {
  for (int row = 0; row < ROWS_D; row++) {
    for (int j = 0; j < HALF_D; j++) {
      outg[(long)row*HALF_D + j] = dq(rawg + (long)row*HALF_D, a[row], wg, j);
      outu[(long)row*HALF_D + j] = dq(rawu + (long)row*HALF_D, a[row], wu, j);
    }
  }
}
"""

# The same GELU as `gelu_native.gl_row`, contract ON (clang default), reading two dequantised rows.
GELU = r"""
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
static inline F4 pk_exp2(F4 x) {
  I4 nan = x != x;
  F4 safe = ((x == (F4)__builtin_inff()) | (x == (F4)-__builtin_inff()) | nan) ? (F4)0 : x;
  I4 q = __builtin_convertvector(safe + (safe < 0 ? (F4)-.5f : (F4).5f), I4), q1 = q >> 1;
  F4 s = safe - __builtin_convertvector(q, F4);
  F4 y = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)+0.009618384763598442f)*s)
      +0.055503472685813904f)*s)+0.24022644758224487f)*s)+0.6931471824645996f)*s)+1.0f)
      * __builtin_bit_cast(F4, (q1+127)<<23) * __builtin_bit_cast(F4, (q-q1+127)<<23);
  y = x >= 128 ? (F4)__builtin_inff() : y;
  y = x < -150 ? (F4)0 : y;
  return nan ? (F4)__builtin_nanf("") : y;
}
static inline void pk_row(int row, float *out, const float *g, const float *u) {
  const F4 *g4 = (const F4 *)(g + (long)row*HALF_D);
  const F4 *u4 = (const F4 *)(u + (long)row*HALF_D);
  F4 *dst = (F4 *)(out + (long)row*HALF_D);
  for (int j = 0; j < HALF_D/4; j++) {
    F4 gv = g4[j];
    F4 z = (gv + (F4)0.044714998453855515f * gv * gv * gv) * (F4)-2.302208185195923f;
    dst[j] = u4[j] * (gv / ((F4)1.0f + pk_exp2(z)));
  }
}
"""

# One kernel: dequantise both halves with contraction off, then GELU with it on.
FUSED = r"""
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
#pragma clang fp contract(off)
static inline float fq(const int *src, float a, const float *w, int j) {
  return (float)src[j] * a * w[j];
}
#pragma clang fp contract(on)
static inline F4 pk_exp2(F4 x) {
  I4 nan = x != x;
  F4 safe = ((x == (F4)__builtin_inff()) | (x == (F4)-__builtin_inff()) | nan) ? (F4)0 : x;
  I4 q = __builtin_convertvector(safe + (safe < 0 ? (F4)-.5f : (F4).5f), I4), q1 = q >> 1;
  F4 s = safe - __builtin_convertvector(q, F4);
  F4 y = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)+0.009618384763598442f)*s)
      +0.055503472685813904f)*s)+0.24022644758224487f)*s)+0.6931471824645996f)*s)+1.0f)
      * __builtin_bit_cast(F4, (q1+127)<<23) * __builtin_bit_cast(F4, (q-q1+127)<<23);
  y = x >= 128 ? (F4)__builtin_inff() : y;
  y = x < -150 ? (F4)0 : y;
  return nan ? (F4)__builtin_nanf("") : y;
}
typedef struct { const int *rawg, *rawu; const float *a, *wg, *wu; float *out; } Args;
void pack_one(unsigned char *argsp) {
  Args *p = (Args *)argsp;
  for (int row = 0; row < ROWS_D; row++) {
    F4 *dst = (F4 *)(p->out + (long)row*HALF_D);
    const int *rg = p->rawg + (long)row*HALF_D, *ru = p->rawu + (long)row*HALF_D;
    for (int j = 0; j < HALF_D/4; j++) {
      /* dequantise both halves lane by lane, then the same vector GELU */
      float g0 = fq(rg, p->a[row], p->wg, 4*j+0), g1 = fq(rg, p->a[row], p->wg, 4*j+1);
      float g2 = fq(rg, p->a[row], p->wg, 4*j+2), g3 = fq(rg, p->a[row], p->wg, 4*j+3);
      float u0 = fq(ru, p->a[row], p->wu, 4*j+0), u1 = fq(ru, p->a[row], p->wu, 4*j+1);
      float u2 = fq(ru, p->a[row], p->wu, 4*j+2), u3 = fq(ru, p->a[row], p->wu, 4*j+3);
      F4 gv = (F4){g0, g1, g2, g3}, uv = (F4){u0, u1, u2, u3};
      F4 z = (gv + (F4)0.044714998453855515f * gv * gv * gv) * (F4)-2.302208185195923f;
      dst[j] = uv * (gv / ((F4)1.0f + pk_exp2(z)));
    }
  }
}
"""


def build(src: str, name: str, defines: dict) -> ctypes.CDLL:
  WORK.mkdir(parents=True, exist_ok=True)
  head = "".join(f"#define {k} {v}\n" for k, v in defines.items())
  c, so = WORK / f"{name}.c", WORK / f"{name}.so"
  c.write_text(head + src)
  subprocess.run(["clang", "-O2", "-fPIC", "-shared", str(c), "-o", str(so)], check=True)
  return ctypes.CDLL(str(so))


def main() -> int:
  rng = np.random.default_rng(7)
  d = {"ROWS_D": ROWS, "HALF_D": HALF}
  planes_g = rng.integers(-2**20, 2**20, size=ROWS * HALF, dtype=np.int32)
  planes_u = rng.integers(-2**20, 2**20, size=ROWS * HALF, dtype=np.int32)
  a = (rng.random(ROWS).astype(np.float32) * 0.02 + 1e-4)
  wg = (rng.random(HALF).astype(np.float32) * 0.01 + 1e-4)
  wu = (rng.random(HALF).astype(np.float32) * 0.01 + 1e-4)
  fg = np.zeros(ROWS * HALF, np.float32); fu = np.zeros(ROWS * HALF, np.float32)
  ref = np.zeros(ROWS * HALF, np.float32); got = np.zeros(ROWS * HALF, np.float32)

  deq = build(DEQ, "deq", d)
  gel = build(GELU, "gel", d)
  fus = build(FUSED, "fus", d)

  deq.dequant(planes_g.ctypes.data_as(ctypes.c_void_p), planes_u.ctypes.data_as(ctypes.c_void_p),
              a.ctypes.data_as(ctypes.c_void_p), wg.ctypes.data_as(ctypes.c_void_p),
              wu.ctypes.data_as(ctypes.c_void_p), fg.ctypes.data_as(ctypes.c_void_p),
              fu.ctypes.data_as(ctypes.c_void_p))
  cap = build(CAP.read_text(), "cap", d)
  argv = (ctypes.c_void_p * 3)(ref.ctypes.data, fu.ctypes.data, fg.ctypes.data)
  cap["E_524288_3"](ctypes.c_void_p(ctypes.addressof(argv)))

  class Args(ctypes.Structure):
    _fields_ = [(n, ctypes.c_void_p) for n in ("rawg", "rawu", "a", "wg", "wu", "out")]
  ap = Args(planes_g.ctypes.data, planes_u.ctypes.data, a.ctypes.data, wg.ctypes.data,
            wu.ctypes.data, got.ctypes.data)
  fus.pack_one(ctypes.c_void_p(ctypes.addressof(ap)))

  same = np.array_equal(ref, got)
  print(f"fused vs dequant+E_524288_3: bitwise {same}  n_differ {int((ref != got).sum())}  "
        f"max|diff| {np.abs(ref - got).max():.3e}")
  if not same:
    i = np.nonzero(ref != got)[0][:3]
    for k in i:
      print(f"  [{k}] two-step {ref[k]!r}  fused {got[k]!r}")

  def t(fn, n=10):
    ts = []
    for _ in range(n):
      t0 = time.perf_counter(); fn(); ts.append((time.perf_counter() - t0) * 1e3)
    return st.median(ts)

  def two_step():
    deq.dequant(planes_g.ctypes.data_as(ctypes.c_void_p), planes_u.ctypes.data_as(ctypes.c_void_p),
                a.ctypes.data_as(ctypes.c_void_p), wg.ctypes.data_as(ctypes.c_void_p),
                wu.ctypes.data_as(ctypes.c_void_p), fg.ctypes.data_as(ctypes.c_void_p),
                fu.ctypes.data_as(ctypes.c_void_p))
    argv = (ctypes.c_void_p * 3)(ref.ctypes.data, fu.ctypes.data, fg.ctypes.data)
    cap["E_524288_3"](ctypes.c_void_p(ctypes.addressof(argv)))
  def fused():
    fus.pack_one(ctypes.c_void_p(ctypes.addressof(ap)))

  t1, t2 = t(two_step), t(fused)
  t3, t4 = t(fused), t(two_step)
  ts, tf = (t1 + t3) / 2, (t2 + t4) / 2
  print(f"serial per layer: two-step {ts:6.2f} ms  fused {tf:6.2f} ms  ratio {ts/tf:.2f}x  "
        f"({100*(ts-tf)/ts:+.0f}%)")
  print(f"projected over 20 layers at 4 threads: {(ts-tf)/4*20:+.1f} ms of the prefill")
  return 0


if __name__ == "__main__":
  sys.exit(main())
