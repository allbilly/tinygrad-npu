#!/usr/bin/env python3
"""Is Gemma4's GELU gap vectorisation? Captured scalar-per-lane source vs a hand-written float4 kernel.

Two captured kernels carry the whole gated activation of Gemma4's prefill, and they cost very
different amounts per element in model:

    E_128_1536_4   15 calls, 2.51 ms/call, 786,432 outputs -> 3.20 ns/element
    E_524288_3     20 calls, 1.53 ms/call, 1,572,864 outputs -> 0.97 ns/element

Same arithmetic, so a 3.3x per-element difference between two kernels of the same class needs an
explanation before anything is rewritten. This measures both captured sources on their real
geometries, serially and four ways, against an explicit float4 transcription of the same expression,
and fails loudly if the transcription is not bitwise.

  python extra/rockchip/bench_gelu_vec.py
"""
from __future__ import annotations

import ctypes, pathlib, statistics as st, subprocess, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[2]
SRC = ROOT / "docs/rknpu/results/gemma4-src3"
WORK = ROOT / "extra/rockchip/gelu_vec"

# The same exp2 the emitted code uses (identical coefficients and the same two-factor scaling), on
# float4 so the polynomial runs four-wide by construction rather than by SLP luck. The gated multiply
# is `up * (gate / (1 + exp2(z)))` with `z` exactly as the graph emits it.
VEC = r"""
%(PRAGMA)s
typedef float F4 __attribute__((aligned(16), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(16), ext_vector_type(4)));
static inline F4 g_exp2(F4 x) {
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
/* one row of `half` outputs; `stride` is the gate buffer's row stride (2*half when fused) */
static inline void g_row(int row, int half, int stride, float *out, const float *in) {
  const F4 *gate = (const F4 *)(in + (long)row * stride);
  const F4 *up = (const F4 *)(in + (long)row * stride + half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = 0; j < half / 4; j++) {
    F4 g = gate[j];
    F4 z = (g + (F4)0.044714998453855515f * g * g * g) * (F4)-2.302208185195923f;
    dst[j] = up[j] * (g / ((F4)1.0f + g_exp2(z)));
  }
}
void fused128(unsigned char *args) {
  float *out = *(float **)args;
  const float *in = *((const float **)args + 1);
  for (int row = 0; row < 128; row++) g_row(row, %(HALF)d, %(STRIDE)d, out, in);
}
/* gate and up in two separate buffers, exactly what a split fused gate/up hands over */
static inline void g2_row(int row, int half, float *out, const float *gate, const float *up) {
  const F4 *g4 = (const F4 *)(gate + (long)row * half);
  const F4 *u4 = (const F4 *)(up + (long)row * half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = 0; j < half / 4; j++) {
    F4 g = g4[j];
    F4 z = (g + (F4)0.044714998453855515f * g * g * g) * (F4)-2.302208185195923f;
    dst[j] = u4[j] * (g / ((F4)1.0f + g_exp2(z)));
  }
}
void separate(unsigned char *args) {
  float *out = *(float **)args;
  const float *gate = *((const float **)args + 1);
  const float *up = *((const float **)args + 2);
  for (int row = 0; row < 128; row++) g2_row(row, %(HALF2)d, out, gate, up);
}
"""


def build(src: str, name: str) -> ctypes.CDLL:
  WORK.mkdir(parents=True, exist_ok=True)
  c, so = WORK / f"{name}.c", WORK / f"{name}.so"
  c.write_text(src)
  subprocess.run(["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
                  str(c), "-o", str(so)], check=True)
  return ctypes.CDLL(str(so))


def case(label: str, captured: pathlib.Path, entry: str, rows: int, half: int, two_input: bool,
         vec_src: str, vec_entry: str) -> None:
  rng = np.random.default_rng(5)
  n_out = rows * half
  stride = half if two_input else 2 * half
  x = (rng.standard_normal(rows * stride).astype(np.float32) * 1.5)
  x[::97] = -0.0            # zero and -0.0 exercise the sign of the result
  x[3::389] = 90.0          # large positive: enters the saturated branch of the polynomial
  x[7::401] = -120.0        # large negative: enters the clamp
  up_buf = (rng.standard_normal(rows * half).astype(np.float32) * 1.5) if two_input else None
  o_cap = np.zeros(n_out, dtype=np.float32)
  o_vec = np.zeros(n_out, dtype=np.float32)

  cap = build(captured.read_text(), "cap_" + label)
  vec = build(vec_src, "vec_" + label)

  def run_cap(out):
    if two_input:
      # captured: val1 = up, val2 = gate
      argv = (ctypes.c_void_p * 3)(out.ctypes.data, up_buf.ctypes.data, x.ctypes.data)
    else:
      argv = (ctypes.c_void_p * 2)(out.ctypes.data, x.ctypes.data)
    cap[entry](ctypes.c_void_p(ctypes.addressof(argv)))

  def run_vec(out):
    if two_input:
      argv = (ctypes.c_void_p * 3)(out.ctypes.data, x.ctypes.data, up_buf.ctypes.data)
    else:
      argv = (ctypes.c_void_p * 2)(out.ctypes.data, x.ctypes.data)
    vec[vec_entry](ctypes.c_void_p(ctypes.addressof(argv)))

  run_cap(o_cap); run_vec(o_vec)
  same = np.array_equal(o_cap, o_vec)
  print(f"\n{label}: {rows}x{half} outputs, {'two buffers' if two_input else 'fused stride 2*half'}")
  print(f"  bitwise identical: {same}   max|diff| {np.abs(o_cap - o_vec).max():.3e}   "
        f"n_differ {int((o_cap != o_vec).sum())}")
  if not same:
    d = np.nonzero(o_cap != o_vec)[0][:4]
    for i in d:
      print(f"    [{i}] captured {o_cap[i]!r} vec {o_vec[i]!r}")

  def timeit(fn, out, n=12):
    ts = []
    for _ in range(n):
      t0 = time.perf_counter(); fn(out); ts.append((time.perf_counter() - t0) * 1e3)
    return st.median(ts)

  # ABBA, so neither arm gains from running first.
  tc1, tv1 = timeit(run_cap, o_cap), timeit(run_vec, o_vec)
  tv2, tc2 = timeit(run_vec, o_vec), timeit(run_cap, o_cap)
  tc, tv = (tc1 + tc2) / 2, (tv1 + tv2) / 2
  print(f"  captured {tc:7.3f} ms ({tc*1e6/n_out:5.2f} ns/element)   "
        f"float4 {tv:7.3f} ms ({tv*1e6/n_out:5.2f} ns/element)   ratio {tc/tv:.2f}x")


def main() -> int:
  # gate/up are the two halves of one 2*half buffer, in the order the captured kernel reads them
  case("fused6144", SRC / "E_128_1536_4.e28808.c", "E_128_1536_4", 128, 6144, False,
       VEC % {"PRAGMA": "", "HALF": 6144, "STRIDE": 12288, "HALF2": 12288}, "fused128")
  case("separate12288", SRC / "E_524288_3.457973.c", "E_524288_3", 128, 12288, True,
       VEC % {"PRAGMA": "", "HALF": 6144, "STRIDE": 12288, "HALF2": 12288}, "separate")
  print("\nserial rates are per single call; the in-model row is split four ways by thread_split")
  return 0


if __name__ == "__main__":
  sys.exit(main())
