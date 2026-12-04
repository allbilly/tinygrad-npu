#!/usr/bin/env python3
"""Streaming ffn-tail pack: one row resident, g and u never materialised.

The previous pack was 29-31% slower than the four passes because it still wrote full-size
`g`, `u` and `y` scratch buffers -- it removed invocations, not traffic. This one keeps a
single row of `y` (N floats, 36 KB at N=9216, cache-resident) and dequantises gate and up
inline per element, so neither `g` nor `u` ever exists as a buffer.

silu is the same exp2-polynomial as swiglu.c / E_393216_3, written per lane: the vector form
in swiglu.c and this scalar form evaluate identical operations in identical order.
"""
from __future__ import annotations

import ctypes
import pathlib
import statistics as st
import subprocess
import sys
import tempfile
import time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent


def emit(m: int, n: int) -> str:
  parts = ((0, 864), (864, 864), (1728, 832)) if n == 2560 else ((0, n),)
  body = "".join(f"""
    {{ const int *gp = gate_raw + {off}*{m} + (long)row*{w};
      const int *up = up_raw  + {off}*{m} + (long)row*{w};
      int j = 0;
      for (; j + 4 <= {w}; j += 4) {{
        f4 gv = __builtin_convertvector(*(const i4 *)(gp + j), f4) * ga * *(const f4 *)(gate_w + {off} + j);
        f4 uv = __builtin_convertvector(*(const i4 *)(up + j), f4) * ua * *(const f4 *)(up_w + {off} + j);
        *(f4 *)(yrow + {off} + j) = silu4(gv) * uv;
      }}
      for (; j < {w}; j++) {{
        float gv = (float)gp[j] * ga * gate_w[{off} + j];
        float uv = (float)up[j] * ua * up_w[{off} + j];
        yrow[{off} + j] = silu_poly(gv) * uv;
      }} }}""" for off, w in parts)
  return f"""#pragma clang fp contract(off)
typedef unsigned int U32;
typedef float f4 __attribute__((ext_vector_type(4)));
typedef int   i4 __attribute__((ext_vector_type(4)));

/* swiglu.c's exp2 polynomial, 4 lanes at a time: exp(-x) then x/(1+exp(-x)). */
static f4 silu4(f4 x) {{
  const f4 zero = (f4){{0,0,0,0}}, one = (f4){{1,1,1,1}};
  const f4 ninf = (f4){{-__builtin_inff(),-__builtin_inff(),-__builtin_inff(),-__builtin_inff()}};
  const f4 pinf = (f4){{ __builtin_inff(), __builtin_inff(), __builtin_inff(), __builtin_inff()}};
  const f4 nanv = (f4){{__builtin_nanf(""),__builtin_nanf(""),__builtin_nanf(""),__builtin_nanf("")}};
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
  return x / (one + r);
}}

/* One lane of swiglu.c's exp2 polynomial: exp(-x) then x/(1+exp(-x)). */
static float silu_poly(float x) {{
  float e = x * -1.4426950216293335f;
  float t = e;
  if (e != e) t = 0.0f;                        /* NaN */
  float adj = (t < 0.0f) ? -0.5f : 0.5f;
  int ci = (int)(t + adj);
  int hi = ci >> 1;
  float frac = t - (float)ci;
  float poly = ((((((0.00015359208919107914f*frac + 0.0013392627006396651f)*frac
              + 0.009618384763598442f)*frac + 0.055503472685813904f)*frac
              + 0.24022644758224487f)*frac + 0.6931471824645996f)*frac + 1.0f);
  float b1 = __builtin_bit_cast(float, (hi + 127) << 23);
  float b2 = __builtin_bit_cast(float, ((ci - hi) + 127) << 23);
  float r = poly * b1 * b2;
  return x / (1.0f + r);
}}

void rockchip_ffn_stream(void *args) {{
  const int *gate_raw = *(const int **)args;
  const float *gate_scales = *((const float **)args + 1);
  const float *gate_w = *((const float **)args + 2);
  const int *up_raw = *((const int **)args + 3);
  const float *up_scales = *((const float **)args + 4);
  const float *up_w = *((const float **)args + 5);
  signed char *codes = *((signed char **)args + 6);
  float *scales = *((float **)args + 7);
  float *yrow = *((float **)args + 8);          /* ONE row, reused for every row */
  for (int row = 0; row < {m}; row++) {{
    float ga = gate_scales[row], ua = up_scales[row];{body}
    float largest = 0.0f;
    for (int j = 0; j < {n}; j++) {{ float a = yrow[j] < 0.0f ? -yrow[j] : yrow[j]; if (a > largest) largest = a; }}
    float scale = largest / 127.0f; if (scale < 1e-8f) scale = 1e-8f;
    scales[row] = scale;
    float inv = 1.0f / scale;
    for (int j = 0; j < {n}; j++) {{
      float q = __builtin_nearbyintf(yrow[j] * inv);
      if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
      codes[(long)row*{n} + j] = (signed char)q;
    }}
  }}
}}
"""


def build(src: str):
  d = pathlib.Path(tempfile.mkdtemp())
  (d / "k.c").write_text(src)
  so = d / "lib.so"
  r = subprocess.run(["clang", "-shared", "-fPIC", "-O2", "-o", str(so), str(d / "k.c")],
                     capture_output=True, text=True)
  if r.returncode:
    raise SystemExit(r.stderr[:800])
  return ctypes.CDLL(str(so))


def timeit(fn, n=30):
  fn()
  ts = []
  for _ in range(n):
    t0 = time.perf_counter(); fn(); ts.append((time.perf_counter() - t0) * 1e3)
  return st.median(ts)


def main() -> int:
  rng = np.random.default_rng(0)
  for M, N in ((64, 9216), (128, 9216)):
    g = np.ascontiguousarray(((rng.random((M, N)) - 0.5) * 20).astype(np.float32))
    u = np.ascontiguousarray(((rng.random((M, N)) - 0.5) * 20).astype(np.float32))
    y = np.zeros((M, N), np.float32)
    codes = np.zeros((M, N), np.int8); scales = np.zeros(M, np.float32)

    sw = build((HERE / "swiglu.c").read_text().replace("N_ELEM", str(M * N)))
    def four_pass():
      a = (ctypes.c_void_p * 3)(y.ctypes.data, g.ctypes.data, u.ctypes.data)
      sw.rk_swiglu(a)
      largest = np.abs(y).max(axis=1); sc = np.maximum(largest / 127.0, 1e-8).astype(np.float32)
      codes[:] = np.clip(np.rint(y / sc[:, None]), -127, 127).astype(np.int8); scales[:] = sc
    t4 = timeit(four_pass)

    lib = build(emit(M, N))
    gi = np.ascontiguousarray((rng.random((M, N)) * 2000 - 1000).astype(np.int32))
    ui = np.ascontiguousarray((rng.random((M, N)) * 2000 - 1000).astype(np.int32))
    gs = np.full(M, 0.001, np.float32); gw = np.full(N, 0.001, np.float32)
    yrow = np.zeros(N, np.float32)
    co = np.zeros((M, N), np.int8); so_ = np.zeros(M, np.float32)
    args = (ctypes.c_void_p * 9)(gi.ctypes.data, gs.ctypes.data, gw.ctypes.data,
                                 ui.ctypes.data, gs.ctypes.data, gw.ctypes.data,
                                 co.ctypes.data, so_.ctypes.data, yrow.ctypes.data)
    ts = timeit(lambda: lib.rockchip_ffn_stream(args))
    print(f"M={M} N={N}: four-pass {t4:7.3f} ms   streaming pack {ts:7.3f} ms   delta {ts-t4:+7.3f} ms"
          f"   ({100*(ts-t4)/t4:+.0f}%)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
