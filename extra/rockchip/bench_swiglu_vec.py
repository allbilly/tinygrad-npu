#!/usr/bin/env python3
"""Is the swiglu gap vectorisation? Captured scalar-per-lane source vs a hand-written float4 kernel.

`E_128_1536_4` is the prefill gate/up silu-multiply: 128 x 6144 outputs, each reading one gate and
one up value. In-model it measures 2.33 ms/call split four ways (55.9 ms over 24 calls), and the
reference's `rockchip_int8_swiglu_pack` does strictly more per element (dequantise + silu + quantise)
in 1.10 ms/call. The emitted C expands the exp2 polynomial scalar-per-lane and leaves vectorisation
to clang's SLP pass; the reference's kernel uses explicit float4/int4. This measures that directly on
the real geometry, with a bitwise check so a changed expression is caught rather than measured.

  python extra/rockchip/bench_swiglu_vec.py
"""
from __future__ import annotations

import ctypes, pathlib, statistics as st, subprocess, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[2]
CAP = ROOT / "docs/rknpu/results/qwen35-2b-src/E_128_1536_4.c"
WORK = ROOT / "extra/rockchip/swiglu_vec"
ROWS, HALF = 128, 6144

# The same exp2 the emitted code and the reference both use (identical coefficients), but on float4
# so the polynomial runs four-wide by construction rather than by SLP luck.
VEC = r"""
typedef float float4 __attribute__((aligned(16), ext_vector_type(4)));
typedef int int4 __attribute__((aligned(16), ext_vector_type(4)));
static inline float4 exp2_4(float4 x) {
  int4 nan = x != x;
  float4 safe = ((x == (float4)__builtin_inff()) | (x == (float4)-__builtin_inff()) | nan) ? (float4)0 : x;
  int4 q = __builtin_convertvector(safe + (safe < 0 ? (float4)-.5f : (float4).5f), int4), q1 = q >> 1;
  float4 s = safe - __builtin_convertvector(q, float4);
  float4 y = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)+0.009618384763598442f)*s)
     +0.055503472685813904f)*s)+0.24022644758224487f)*s)+0.6931471824645996f)*s)+1.0f)
     * __builtin_bit_cast(float4, (q1+127)<<23) * __builtin_bit_cast(float4, (q-q1+127)<<23);
  y = x >= 128 ? (float4)__builtin_inff() : y;
  y = x < -150 ? (float4)0 : y;
  return nan ? (float4)__builtin_nanf("") : y;
}
void swiglu_vec(unsigned char *args) {
  float *out = *(float **)args;
  const float *in = *((const float **)args + 1);
  for (int row = 0; row < 128; row++) {
    const float4 *gate = (const float4 *)(in + (long)row * 12288);
    const float4 *up = (const float4 *)(in + (long)row * 12288 + 6144);
    float4 *dst = (float4 *)(out + (long)row * 6144);
    for (int j = 0; j < 1536; j++) {
      float4 g = gate[j];
      /* The captured source computes (g/(1+exp2(-g*log2e))) * u elementwise, in that order. */
      float4 d = (float4)1.0f + exp2_4(g * (float4)-1.4426950216293335f);
      dst[j] = (g / d) * up[j];
    }
  }
}
"""


def build(src: str, name: str) -> ctypes.CDLL:
    WORK.mkdir(parents=True, exist_ok=True)
    c, so = WORK / f"{name}.c", WORK / f"{name}.so"
    c.write_text(src)
    subprocess.run(["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
                    str(c), "-o", str(so)], check=True)
    return ctypes.CDLL(str(so))


def main() -> int:
    rng = np.random.default_rng(5)
    x = (rng.standard_normal(ROWS * 2 * HALF).astype(np.float32) * 1.5)
    x[::97] = -0.0   # a few zeros and signs, so the clamps and sign of zero are exercised
    x[3::389] = 90.0  # a few large values to enter the saturated branch
    o_bare = np.zeros(ROWS * HALF, dtype=np.float32)
    o_vec = np.zeros(ROWS * HALF, dtype=np.float32)

    bare = build(CAP.read_text(), "bare")
    vec = build(VEC, "vec")

    def run(lib, out):
        argv = (ctypes.c_void_p * 2)(out.ctypes.data, x.ctypes.data)
        lib["E_128_1536_4" if lib is bare else "swiglu_vec"](ctypes.c_void_p(ctypes.addressof(argv)))

    run(bare, o_bare); run(vec, o_vec)
    same = np.array_equal(o_bare, o_vec)
    print(f"bitwise identical: {same}   max|diff| {np.abs(o_bare - o_vec).max():.3e}   "
          f"abs-sum {float(np.abs(o_vec).sum()):.6f}")

    def timeit(fn, out, n=8):
        ts = []
        for _ in range(n):
            t0 = time.perf_counter(); fn(out); ts.append((time.perf_counter() - t0) * 1e3)
        return st.median(ts)

    # ABBA so a thermal or scheduling drift cannot favour whichever ran second.
    tb1, tv1 = timeit(lambda o: run(bare, o), o_bare), timeit(lambda o: run(vec, o), o_vec)
    tv2, tb2 = timeit(lambda o: run(vec, o), o_vec), timeit(lambda o: run(bare, o), o_bare)
    tb, tv = (tb1 + tb2) / 2, (tv1 + tv2) / 2
    print(f"bare (as emitted) {tb:7.3f} ms/call   float4 {tv:7.3f} ms/call   ratio {tb/tv:.2f}x")
    print(f"in-model reference points: our split row 2.33 ms/call; reference fused 1.10 ms/call")
    print(f"projected split row: {2.33*tv/tb:.2f} ms/call -> {24*2.33*tv/tb:.1f} ms over 24 calls "
          f"(now 55.9)")
    return 0 if same else 1


if __name__ == "__main__":
    raise SystemExit(main())
