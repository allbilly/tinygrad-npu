#!/usr/bin/env python3
"""Bitwise gate for the SwiGLU `exp2` fast path.

`sw_exp2` folded the two power-of-two multiplies into one exponent add for the normal range
(|x| < 100), leaving the NaN/inf/subnormal path untouched. Both multiplies are exact for those
exponents, so the result must be bit-identical to the two-factor form the tree shipped before.
This compiles the live `_MATH` next to that form and compares the raw bits, including the inputs
where the guard has to fall back.

    .venv/bin/python extra/rockchip/test_swiglu_exp2.py
"""
from __future__ import annotations
import ctypes, pathlib, sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import numpy as np
from tinygrad.runtime.support.jit_program import JITProgram

from kernels.cpu.swiglu_native import _MATH

# The pre-change definition, kept verbatim: it is the reference this pins the fast path to.
_REF = r"""
static inline F4 ref_exp2(F4 x) {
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
void t_fast(const float *x, float *y, int n4) {
  const F4 *v = (const F4 *)x; F4 *o = (F4 *)y;
  for (int i = 0; i < n4; i++) o[i] = sw_exp2(v[i]);
}
void t_ref(const float *x, float *y, int n4) {
  const F4 *v = (const F4 *)x; F4 *o = (F4 *)y;
  for (int i = 0; i < n4; i++) o[i] = ref_exp2(v[i]);
}
"""


def main() -> int:
  prog = JITProgram(_MATH + _REF)
  args = (None, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_int)
  fast, ref = prog.fn("t_fast", *args), prog.fn("t_ref", *args)

  rng = np.random.default_rng(20261208)
  cases = {
    "uniform +-120": rng.uniform(-120.0, 120.0, 4096).astype(np.float32),
    "uniform +-8": rng.uniform(-8.0, 8.0, 4096).astype(np.float32),
    "exact ints": np.arange(-64, 64, dtype=np.float32),
    "range edges": np.array([-150.0, -149.99999, -128.0, -99.999, -100.0, -100.00001,
                             99.999, 100.0, 100.00001, 127.999, 128.0, 1e9, -1e9], np.float32),
    "zeros": np.array([0.0, -0.0], np.float32),
    "denormal": np.array([1e-40, -1e-40, 5e-45], np.float32),
    "special": np.array([np.inf, -np.inf, np.nan], np.float32),
  }
  # Signalling NaN payloads, which the `x != x` test must still catch.
  snan = np.array([0x7f800001, 0xff800001, 0x7fc00000], np.uint32).view(np.float32)
  cases["sNaN"] = snan

  for name, values in cases.items():
    x = values.astype(np.float32)
    n4 = (len(x) + 3) // 4 * 4
    buf = np.zeros(n4, np.float32)
    buf[:len(x)] = x
    a, b = np.zeros(n4, np.float32), np.zeros(n4, np.float32)
    fast(buf.ctypes.data, a.ctypes.data, n4 // 4)
    ref(buf.ctypes.data, b.ctypes.data, n4 // 4)
    if not np.array_equal(a.view(np.uint32), b.view(np.uint32)):
      bad = np.argwhere(a.view(np.uint32) != b.view(np.uint32))[:4].tolist()
      raise AssertionError(f"{name}: bits differ at {bad} (in {buf[bad[0][0]]!r}, "
                           f"got {a[bad[0][0]]!r}, want {b[bad[0][0]]!r})")
  print(f"sw_exp2 bitwise matches the two-factor form: ok ({len(cases)} input sets)")
  return 0


if __name__ == "__main__":
  sys.exit(main())
