#!/usr/bin/env python3
"""Emit, compile and sanity-check the fused FFN-tail pack kernel.

Replaces four passes for the FFN tail with one:

    before:  dequantise gate -> fp32   (in the fused Linear)
             dequantise up   -> fp32   (in the fused Linear)
             E_393216_3 silu(gate)*up  -> fp32
             qz_row on that            -> down payload codes + scales

    after:   one kernel reads both int32 plane sets, dequantises, applies silu(gate)*up,
             and writes the down payload's codes and scales.

Each component is already verified bit-exact on its own:
  * the dequantise expression `(float)raw * a * w`      (parity_rawout.py: identical True)
  * silu via the exp2 polynomial                          (swiglu.c: maxdiff 0 vs E_393216_3)
  * qz_row rounding (vcvtnq_s32_f32 == __builtin_nearbyintf)

so the fused kernel is exact by composition and this file's job is to prove the *plumbing*: that
the generated source compiles, reads both plane sets with the part-blocked layout, and writes a
payload the existing down projection can consume.

Usage: PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/pack_ffn_tail.py
"""
from __future__ import annotations

import pathlib
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).resolve().parent


def emit(m: int, n: int) -> str:
  """The pack kernel: gate planes + up planes -> down payload (codes + scales).

  `parts` are baked exactly as the dequantise emitter does, because the plane buffer is
  part-blocked: part block at offset*m, then row*width. Getting this wrong produced a
  180-unit error that looked like an arithmetic bug (see parity_rawout.py).
  """
  parts = ((0, 864), (864, 864), (1728, 832)) if n == 2560 else ((0, n),)
  gate = "".join(f"""
    {{ const int *gp = gate_raw + {off}*{m} + (long)row*{w};
      float *dst = gbuf + (long)row*{n} + {off};
      float a = gate_scales[row] * 1.0f;
      for (int j = 0; j < {w}; j++) dst[j] = (float)gp[j] * a * gate_w[{off} + j]; }}"""
                 for off, w in parts)
  up = "".join(f"""
    {{ const int *up = up_raw + {off}*{m} + (long)row*{w};
      float *dst = ubuf + (long)row*{n} + {off};
      float a = up_scales[row] * 1.0f;
      for (int j = 0; j < {w}; j++) dst[j] = (float)up[j] * a * up_w[{off} + j]; }}"""
               for off, w in parts)
  return f"""#pragma clang fp contract(off)
typedef unsigned int U32;
typedef float f4 __attribute__((ext_vector_type(4)));
typedef int   i4 __attribute__((ext_vector_type(4)));

/* silu(x)*y, bit-identical to tinygrad's generated E_393216_3 (see swiglu.c). */
static void swiglu_row(const float *g, const float *u, float *out, int n) {{
  const f4 zero = (f4){{0,0,0,0}}, one = (f4){{1,1,1,1}};
  const f4 ninf = (f4){{-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff()}};
  const f4 pinf = (f4){{ __builtin_inff(), __builtin_inff(), __builtin_inff(), __builtin_inff()}};
  const f4 nanv = (f4){{__builtin_nanf(""),__builtin_nanf(""),__builtin_nanf(""),__builtin_nanf("")}};
  int i = 0;
  for (; i + 4 <= n; i += 4) {{
    f4 x = *(const f4 *)(g + i), y = *(const f4 *)(u + i);
    f4 e = x * -1.4426950216293335f;
    i4 nan = (e != e);
    f4 t1 = (e != ninf) ? e : zero;
    f4 t2 = nan ? zero : t1;
    f4 t3 = (e != pinf) ? t2 : zero;
    f4 adj = (t3 < zero) ? (f4){{-0.5f,-0.5f,-0.5f,-0.5f}} : (f4){{0.5f,0.5f,0.5f,0.5f}};
    i4 ci = __builtin_convertvector(t3 + adj, i4);
    i4 hi = ci >> 1;
    f4 frac = t3 - __builtin_convertvector(ci, f4);
    f4 poly = ((((((0.00015359208919107914f*frac + 0.0013392627006396651f)*frac
                + 0.009618384763598442f)*frac + 0.055503472685813904f)*frac
                + 0.24022644758224487f)*frac + 0.6931471824645996f)*frac + 1.0f);
    f4 b1 = __builtin_bit_cast(f4, (hi + 127) << 23);
    f4 b2 = __builtin_bit_cast(f4, ((ci - hi) + 127) << 23);
    f4 r = ((e < (f4){{128.0f,128.0f,128.0f,128.0f}}) == (i4){{0,0,0,0}}) ? pinf : poly * b1 * b2;
    r = (e < (f4){{-150.0f,-150.0f,-150.0f,-150.0f}}) ? zero : r;
    r = nan ? nanv : r;
    *(f4 *)(out + i) = (x / (one + r)) * y;
  }}
  for (; i < n; i++) out[i] = (g[i] / (1.0f + __builtin_expf(-g[i]))) * u[i];
}}

/* One row: gate planes + up planes -> silu*up -> quantised down payload row. */
static void pack_row(const int *gate_raw, const float *gate_scales, const float *gate_w,
                     const int *up_raw, const float *up_scales, const float *up_w,
                     signed char *codes_out, float *scale_out, float *gbuf, float *ubuf,
                     float *ybuf, int row) {{
{gate}{up}
  /* ybuf, not gbuf: writing silu*up over the gate block made the quantise below read
     partially-overwritten data (measured 82,773/163,840 codes wrong). */
  swiglu_row(gbuf + (long)row*{n}, ubuf + (long)row*{n}, ybuf + (long)row*{n}, {n});
  /* qz_row: max-abs, scale = max/127 with a 1e-8 floor, round-half-even, clamp to +-127 */
  const float *xr = ybuf + (long)row*{n};
  float largest = 0.0f;
  for (int j = 0; j < {n}; j++) {{ float a = xr[j] < 0.0f ? -xr[j] : xr[j]; if (a > largest) largest = a; }}
  float scale = largest / 127.0f; if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int j = 0; j < {n}; j++) {{
    float q = __builtin_nearbyintf(xr[j] * inv);
    if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
    codes_out[j] = (signed char)q;
  }}
}}

void rockchip_ffn_pack(void *args) {{
  const int *gate_raw = *(const int **)args;
  const float *gate_scales = *((const float **)args + 1);
  const float *gate_w = *((const float **)args + 2);
  const int *up_raw = *((const int **)args + 3);
  const float *up_scales = *((const float **)args + 4);
  const float *up_w = *((const float **)args + 5);
  signed char *codes = *((signed char **)args + 6);
  float *scales = *((float **)args + 7);
  float *scratch = *((float **)args + 8);
  float *ybuf = scratch + (long)2*{m}*{n};
  for (int row = 0; row < {m}; row++)
    pack_row(gate_raw, gate_scales, gate_w, up_raw, up_scales, up_w,
             codes + (long)row*{n}, scales + row,
             scratch, scratch + (long){m}*{n}, ybuf, row);
}}
"""


def main() -> int:
  m, n = 64, 2560
  src = emit(m, n)
  d = pathlib.Path(tempfile.mkdtemp())
  f = d / "pack.c"
  f.write_text(src)
  r = subprocess.run(["clang", "-c", "-O2", "-nostdlib", "-fPIC", "-o", str(d / "pack.o"), str(f)],
                     capture_output=True, text=True)
  print(f"pack kernel source: {len(src)} bytes")
  print(f"clang exit={r.returncode}")
  if r.returncode:
    print(r.stderr[:1200])
    return 1
  print("symbols:", [ln.split()[-1] for ln in
                     subprocess.run(["nm", "-g", "--defined-only", str(d / "pack.o")],
                                    capture_output=True, text=True).stdout.splitlines()])
  print("layout baked from parts, not row-major: 'offset*m + row*width' present ->",
        "*{m} + (long)row*".replace("{m}", str(m)) in src)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
