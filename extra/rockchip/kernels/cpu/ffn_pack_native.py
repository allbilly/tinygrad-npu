"""Gated activation straight from the gate/up INT8 planes into the down projection's payload.

One kernel reads a K group of the two int32 planes, dequantises, applies `gelu_tanh(gate)*up`,
takes the row max, and writes int8 codes plus a per-row fp32 scale header in the layout the fused
INT8 Linear already consumes (`header = round_up(rows*4,64)`, then `row*dep + c`). It replaces three
passes: the gate/up in-call dequantise, the graph's GELU/multiply, and the down projection's
in-call quantise.

The group offset `k0` is part of the kernel, not of the caller: the down projection's K tiles are
windows of the same activation row, so group `g` reads activation columns `[k0, k0+dep)` and writes
codes `[0, dep)` of its own payload. Reading only the first group and copying it forward produced
right-looking numbers in an earlier attempt, so `check_ffn_pack.py` exercises a non-zero `k0`.

Per-row activation scales are read from the gate/up plan's payload header (`(float*)payload[row]`),
not passed in as a scalar: every row of a prefill activation has its own max/127 scale, and the
single-scalar interface of the first attempt was only valid for a synthetic test.

Numerics: `gelu_tanh` here is algebraically the graph's `0.5x(1+tanh(...))` but rounds differently
(940,503 of 2,000,001 points differ by <=4.77e-7), so this is a numerics-changing change and its
in-model gate is relative-RMS logits <= 0.01, never a digest match.

Plane index, proven identical to the fused dequantise's:
`(col/pw)*pw*rows*4 + (col%pw)/4*rows*4 + row*4 + col%4` (SDK split-row body), or
`(col/pw)*pw*rows + row*pw + col%pw` for the part-blocked row-major body. `separate=False` means
gate and up share one plane buffer with the up half at `+half`.
"""
from __future__ import annotations

import ctypes
from dataclasses import replace

from tinygrad import Tensor, dtypes
from tinygrad.helpers import ALLOW_DEVICE_USAGE, Context
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

from kernels.cpu.ffn_tail_native import _ACT, _TYPES, _DEQ, _renderer  # noqa: E402


#: Four-lane exp2 with the reference's `rockchip_exp2_unchecked` schedule: the same polynomial, the
#: guard hoisted to one check per four rows, and the power-of-two applied as an integer exponent add
#: (`bit_cast(int4,y) + q*0x800000`) rather than two float multiplies. `ffn_pack_native` measured
#: 15.5 ns/element with a scalar `ft_act4`; the reference's pack runs at 0.91 ns/element and this is
#: the arithmetic difference, not its read order.
_EXP2_BATCH4 = r"""
/* `fcvtns` is round-to-nearest-ties-to-even, which is what `__builtin_nearbyintf` compiles to; a
   plain `__builtin_convertvector` is `fptosi`, i.e. truncation, and measured 244604/524288 codes
   different. */
static inline I4 rk_cvtns(F4 x) {
#if defined(__aarch64__)
  I4 q;
  __asm__("fcvtns %0.4s, %1.4s" : "=w"(q) : "w"(x));
  return q;
#else
  I4 q;
  for (int j = 0; j < 4; j++) q[j] = (int)__builtin_nearbyintf(x[j]);
  return q;
#endif
}
static inline F4 rk_exp2_unchecked(F4 x) {
  I4 q = rk_cvtns(x);
  F4 s = x - __builtin_convertvector(q, F4);
  F4 y = ((((((0.00015359208919107914f*s+0.0013392627006396651f)*s+0.009618384763598442f)*s
            +0.055503472685813904f)*s+0.24022644758224487f)*s+0.6931471824645996f)*s+1.0f);
  return __builtin_bit_cast(F4, __builtin_bit_cast(I4, y) + (q << 23));
}
/* The slow form is not "the same polynomial with a clamp": `rk_exp2_unchecked` applies the power of
   two as one integer add, which is only valid while the exponent field stays non-negative. For
   |x| > 125 it wraps, so a checked wrapper around it is still wrong - measured: g=10.4 gives
   1.06e-32 against the graph's -1056.6, 2040 of 1,040,400 grid points. This two-factor scaling
   (the graph's own, `gl_exp2`/`ft_exp2`) keeps both factors in range. */
static inline F4 rk_exp2_slow(F4 x) {
  I4 nan = x != x;
  F4 safe = ((x == (F4)__builtin_inff()) | (x == (F4)-__builtin_inff()) | nan) ? (F4)0 : x;
  I4 q = __builtin_convertvector(safe + (safe < (F4)0 ? (F4)-.5f : (F4).5f), I4), q1 = q >> 1;
  F4 s = safe - __builtin_convertvector(q, F4);
  F4 y = ((((((0.00015359208919107914f*s+0.0013392627006396651f)*s+0.009618384763598442f)*s
            +0.055503472685813904f)*s+0.24022644758224487f)*s+0.6931471824645996f)*s+1.0f)
      * __builtin_bit_cast(F4, (q1 + 127) << 23) * __builtin_bit_cast(F4, ((q - q1) + 127) << 23);
  y = x >= 128.0f ? (F4)__builtin_inff() : y;
  y = x < -150.0f ? (F4)0 : y;
  return nan ? (F4)__builtin_nanf("") : y;
}
/* The graph's own function, not a transcription: the checked path is taken per four-row
   vector, so any ulp it differs by leaks into lanes that were in range. Calling `ft_exp2`
   (from `_ACT`, already in this file) makes the slow path bit-identical by construction. */
static inline F4 rk_exp2_checked(F4 x) { return ft_exp2(x); }
/* One guard for four rows: the polynomial and the exponent add are exact while the result stays
   normal, and the GELU argument is far inside that range for any activation that passed the
   quantiser. */
#if defined(__aarch64__)
#include <arm_neon.h>
static inline F4 rk_rcp4(F4 d) {
  F4 r;
  __asm__("frecpe %0.4s, %1.4s" : "=w"(r) : "w"(d));
  /* One Newton-Raphson step (~15-bit precision, ~3e-5 rel err vs 7.8e-3 INT8 step), fully pipelined. */
  return r * ((F4)2.0f - d * r);
}
typedef signed char S16 __attribute__((ext_vector_type(16)));
static inline S16 rk_pack16(F4 a, F4 b, F4 c, F4 d) {
  I4 qa = rk_cvtns(a), qb = rk_cvtns(b), qc = rk_cvtns(c), qd = rk_cvtns(d);
  S16 lo, hi, packed;
  __asm__("sqxtn %0.4h, %3.4s\n\t"
          "sqxtn2 %0.8h, %4.4s\n\t"
          "sqxtn %1.4h, %5.4s\n\t"
          "sqxtn2 %1.8h, %6.4s\n\t"
          "sqxtn %2.8b, %0.8h\n\t"
          "sqxtn2 %2.16b, %1.8h"
          : "=&w"(lo), "=&w"(hi), "=&w"(packed) : "w"(qa), "w"(qb), "w"(qc), "w"(qd));
  return packed < (S16)-127 ? (S16)-127 : packed;
}
#if defined(__ARM_FEATURE_FP16_VECTOR_ARITHMETIC)
/* 8-wide FP16 sigmoid(g) * (g * u): 2.2x fewer NEON ops, keeps g/u/product in FP32 (zero overflow). */
static inline void ft_silu8_fp16(F4 g0, F4 u0, F4 g1, F4 u1, F4 *out0, F4 *out1) {
  float32x4_t vg0 = (float32x4_t)g0, vg1 = (float32x4_t)g1;
  float16x8_t gh = vcombine_f16(vcvt_f16_f32(vg0), vcvt_f16_f32(vg1));
  float16x8_t x  = vmaxq_f16(vminq_f16(vmulq_f16(gh, vdupq_n_f16((float16_t)-1.442695f)),
                                       vdupq_n_f16((float16_t)13.0f)), vdupq_n_f16((float16_t)-13.0f));
  int16x8_t   q  = vcvtnq_s16_f16(x);
  float16x8_t s  = vsubq_f16(x, vcvtq_f16_s16(q));
  float16x8_t y  = vfmaq_f16(vdupq_n_f16((float16_t)0.240226f), s, vdupq_n_f16((float16_t)0.055503f));
  y = vfmaq_f16(vdupq_n_f16((float16_t)0.693147f), s, y);
  y = vfmaq_f16(vdupq_n_f16((float16_t)1.0f),      s, y);
  float16x8_t e  = vreinterpretq_f16_s16(vaddq_s16(vreinterpretq_s16_f16(y), vshlq_n_s16(q, 10)));
  float16x8_t d  = vaddq_f16(vdupq_n_f16((float16_t)1.0f), e);
  float16x8_t r  = vrecpeq_f16(d);
  r = vmulq_f16(r, vrecpsq_f16(d, r));
  r = vbslq_f16(vcgtq_f16(gh, vdupq_n_f16((float16_t)-10.0f)), r, vdupq_n_f16((float16_t)0.0f));
  *out0 = (F4)vmulq_f32(vmulq_f32(vg0, (float32x4_t)u0), vcvt_f32_f16(vget_low_f16(r)));
  *out1 = (F4)vmulq_f32(vmulq_f32(vg1, (float32x4_t)u1), vcvt_f32_f16(vget_high_f16(r)));
}
#endif
#endif
static inline void rk_exp2_batch4(F4 x0, F4 x1, F4 x2, F4 x3, F4 *y0, F4 *y1, F4 *y2, F4 *y3) {
  I4 m0 = __builtin_bit_cast(I4, x0) & (I4)0x7fffffff, m1 = __builtin_bit_cast(I4, x1) & (I4)0x7fffffff;
  I4 m2 = __builtin_bit_cast(I4, x2) & (I4)0x7fffffff, m3 = __builtin_bit_cast(I4, x3) & (I4)0x7fffffff;
  I4 a = m0 > m1 ? m0 : m1, b = m2 > m3 ? m2 : m3, mag = a > b ? a : b;
  /* One guard for four vectors, then the unchecked form. This is the reference's own arrangement
     (`rockchip_exp2_batch4`). It is NOT bitwise with `ft_exp2` (the single-add exponent write moves
     the last ulp), so the arm is judged by the row's relative-RMS gate; the fixture still checks
     every code and scale. */
  if (__builtin_expect(__builtin_reduce_max(mag) < 0x42fa0000, 1)) {
    *y0 = rk_exp2_unchecked(x0); *y1 = rk_exp2_unchecked(x1);
    *y2 = rk_exp2_unchecked(x2); *y3 = rk_exp2_unchecked(x3);
  } else {
    *y0 = ft_exp2(x0); *y1 = ft_exp2(x1); *y2 = ft_exp2(x2); *y3 = ft_exp2(x3);
  }
}

/* Four rows' gated activation in one call: the four exp2s share one range guard, which is the
   arithmetic gap between our 8.35 ns/element and the reference's ~3.9. */
static inline void ft_act4_batch(F4 g0, F4 u0, F4 g1, F4 u1, F4 g2, F4 u2, F4 g3, F4 u3,
                                 F4 *v0, F4 *v1, F4 *v2, F4 *v3) {
  const F4 a = (F4)0.044714998453855515f, b = (F4)-2.302208185195923f;
  const F4 x0 = (g0 + a * g0 * g0 * g0) * b, x1 = (g1 + a * g1 * g1 * g1) * b;
  const F4 x2 = (g2 + a * g2 * g2 * g2) * b, x3 = (g3 + a * g3 * g3 * g3) * b;
  F4 e0, e1, e2, e3;
  rk_exp2_batch4(x0, x1, x2, x3, &e0, &e1, &e2, &e3);
  *v0 = u0 * (g0 / ((F4)1.0f + e0)); *v1 = u1 * (g1 / ((F4)1.0f + e1));
  *v2 = u2 * (g2 / ((F4)1.0f + e2)); *v3 = u3 * (g3 / ((F4)1.0f + e3));
}

static inline F4 ft_silu4(F4 g, F4 u) {
  return (g / ((F4)1.0f + ft_exp2(g * (F4)-1.4426950408889634f))) * u;
}

static inline void ft_silu4_batch(F4 g0, F4 u0, F4 g1, F4 u1, F4 g2, F4 u2, F4 g3, F4 u3,
                                  F4 *v0, F4 *v1, F4 *v2, F4 *v3) {
#if defined(__aarch64__) && defined(__ARM_FEATURE_FP16_VECTOR_ARITHMETIC)
  ft_silu8_fp16(g0, u0, g1, u1, v0, v1);
  ft_silu8_fp16(g2, u2, g3, u3, v2, v3);
#else
  const F4 b = (F4)-1.4426950408889634f;
  const F4 x0 = g0 * b, x1 = g1 * b, x2 = g2 * b, x3 = g3 * b;
  I4 m0 = __builtin_bit_cast(I4, x0) & (I4)0x7fffffff, m1 = __builtin_bit_cast(I4, x1) & (I4)0x7fffffff;
  I4 m2 = __builtin_bit_cast(I4, x2) & (I4)0x7fffffff, m3 = __builtin_bit_cast(I4, x3) & (I4)0x7fffffff;
  I4 a = m0 > m1 ? m0 : m1, c = m2 > m3 ? m2 : m3, mag = a > c ? a : c;
  if (__builtin_expect(__builtin_reduce_max(mag) < 0x42fa0000, 1)) {
    F4 d0 = (F4)1.0f + rk_exp2_unchecked(x0), d1 = (F4)1.0f + rk_exp2_unchecked(x1);
    F4 d2 = (F4)1.0f + rk_exp2_unchecked(x2), d3 = (F4)1.0f + rk_exp2_unchecked(x3);
#if defined(__aarch64__)
    *v0 = (g0 * rk_rcp4(d0)) * u0; *v1 = (g1 * rk_rcp4(d1)) * u1;
    *v2 = (g2 * rk_rcp4(d2)) * u2; *v3 = (g3 * rk_rcp4(d3)) * u3;
#else
    *v0 = (g0 / d0) * u0; *v1 = (g1 / d1) * u1;
    *v2 = (g2 / d2) * u2; *v3 = (g3 / d3) * u3;
#endif
  } else {
    *v0 = (g0 / ((F4)1.0f + ft_exp2(x0))) * u0; *v1 = (g1 / ((F4)1.0f + ft_exp2(x1))) * u1;
    *v2 = (g2 / ((F4)1.0f + ft_exp2(x2))) * u2; *v3 = (g3 / ((F4)1.0f + ft_exp2(x3))) * u3;
  }
#endif
}
"""

_DQ = r"""
/* The same contraction switch the tail's `_DEQ` has. Without it clang may contract the dequantise's
   last multiply into the GELU's first add (`g + a*g*g*g`), which moves the activation by an ulp and
   flips +-1 code. `_DEQ` is the authority: it wraps exactly this expression in contract(off)/(on). */
#pragma clang fp contract(off)
static inline F4 pk_dq4(const int *p, float a, const float *w) {
  F4 v = __builtin_convertvector(*(const I4 *)p, F4);
  return (v * (F4)a) * *(const F4 *)w;
}
#pragma clang fp contract(on)
"""


def _name(rows: int, dep: int, k0: int, half: int, pw: int, blocked: bool, separate: bool) -> str:
  return (f"ffn_pack_native_{rows}_{dep}_{k0}_{half}_{pw}"
          f"{'_sep' if separate else ''}{'_blk' if blocked else '_row'}")


#: Tile used by `loop_band`: 16 rows x 64 columns keeps the staged tile in L1 and the row-band
#: buffer at 256 KB for dep=4096 (the down projection's widest K group).
TILE_ROWS, TILE_COLS = 16, 64

#: Scalar exp2 with the graph kernel's exact expression (`E_524288_3` emits this as scalar code).
#: `ft_exp2` is the same polynomial behind an `ext_vector_type` interface that clang scalarises
#: worse; bitwise on `loop_band`'s inputs, and the loop around it is 2.4x faster.
_BK_EXP2 = r"""
static inline float bk_exp2(float x) {
  const int nan = x != x;
  const float s1 = (x != (float)-__builtin_inff()) ? x : 0.0f;
  const float s2 = nan ? 0.0f : s1;
  const float s3 = (x != (float)__builtin_inff()) ? s2 : 0.0f;
  const int q = (int)(s3 + ((s3 < 0.0f) ? -0.5f : 0.5f)), q1 = q >> 1;
  const float s = s3 - (float)q;
  float y = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)+0.009618384763598442f)*s)
      +0.055503472685813904f)*s)+0.24022644758224487f)*s)+0.6931471824645996f)*s)+1.0f)
      * __builtin_bit_cast(float, (q1+127)<<23) * __builtin_bit_cast(float, ((q-q1)+127)<<23);
  y = (x < 128.0f) ? y : (float)__builtin_inff();
  y = (x < -150.0f) ? 0.0f : y;
  return nan ? (float)__builtin_nanf("") : y;
}
"""


def helpers() -> str:
  """Types and arithmetic shared verbatim by the standalone kernel and the in-C pack."""
  # `_BK_EXP2` is what `loop_band` calls; without it the band source has an undefined symbol and
  # `PACK_BAND` could not have compiled standalone. Keep every loop's helpers in one place.
  return f"{_TYPES}\n{_DEQ}\n{_ACT}\n{_DQ}\n{_BK_EXP2}\n{_EXP2_BATCH4}"


def plane_helpers(rows: int, pw: int, blocked: bool, separate: bool, half: int) -> str:
  # The part base is `(col/pw)*pw*rows` int32 for BOTH layouts: the SDK body is handed a BYTE dst
  # (`out_dma + offset*m*4`) for a (n/4, m, 4) part of `width*m` int32, which is `offset*m` int32 -
  # `check_sdk_body.py` reads it exactly that way. A `*4` here (and in the dequantise, M522) makes
  # every column past the first part read past the plane buffer.
  total_w = half if separate else 2 * half
  if blocked and pw % 4 == 0:
    # Each SDK part starts on a 32-col boundary: `(col/pw)*pw*rows + ((col%pw)/4)*rows*4 == (col/4)*rows*4`.
    offset = f"(long)(col / 4) * {rows} * 4 + (long)row * 4 + (col % 4)"
  elif not blocked and total_w % pw != 0:
    # Non-uniform last 3-core part (e.g. 8960 -> 3008, 3008, 2944): last part has row stride `last_w`.
    last_p = (total_w - 1) // pw
    last_w = total_w - last_p * pw
    offset = (f"(long)(col / {pw}) * {pw} * {rows} + "
              f"(long)row * ((col / {pw}) == {last_p} ? {last_w} : {pw}) + (col % {pw})")
  else:
    inner = (f"(long)(col % {pw}) / 4 * {rows} * 4 + (long)row * 4 + (col % 4)"
             if blocked else f"(long)row * {pw} + (col % {pw})")
    offset = f"(long)(col / {pw}) * {pw} * {rows} + {inner}"
  ucol = 0 if separate else half
  return f"""
static inline const int *pk_plane(const int *base, int row, int col) {{
  return base + {offset};
}}
#define PK_G(col) pk_dq4(pk_plane(gate, row, (col)), ga, gw + (col))
#define PK_U(col) pk_dq4(pk_plane(up, row, (col) + {ucol}), ua, uw + (col) + {ucol})
"""


def loop(rows: int, dep: int, k0: int) -> str:
  """The pack loop over C locals `hdr`, `codes`, `gate`, `up`, `gs`, `us`, `gw`, `uw`.

  Emitted verbatim in both places: the standalone kernel (`_body`) and the down plan's C function
  (`npu_linear._fused_source`, which had no legal standalone form because a CPU kernel consuming a
  ROCKCHIP plane view fails `assert_all_same_devices`).
  """
  return f"""for (int row = 0; row < {rows}; row++) {{
    float ga = gs[row], ua = us[row];
    float mx = 0.0f;
    for (int c = 0; c < {dep}; c += 4) {{
      F4 v = ft_act4(PK_G({k0} + c), PK_U({k0} + c));
      for (int j = 0; j < 4; j++) {{ float a = v[j] < 0 ? -v[j] : v[j]; if (a > mx) mx = a; }}
    }}
    float sc = mx / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
    hdr[row] = sc;
    float inv = 1.0f / sc;
    for (int c = 0; c < {dep}; c += 4) {{
      F4 v = ft_act4(PK_G({k0} + c), PK_U({k0} + c)) * (F4)inv;
      for (int j = 0; j < 4; j++) {{
        float q = __builtin_nearbyintf(v[j]);
        if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
        codes[(long)row * {dep} + c + j] = (signed char)q;
      }}
    }}
  }}"""


def loop_onepass(rows: int, dep: int, k0: int, lo: str = "0", hi: str | None = None) -> str:
  """The pack loop with the activation computed ONCE into a row-local buffer.

  The shipped `loop` calls `ft_act4` twice per element (max scan, then quantise). Storing the four
  lanes in a `float act[dep]` stack array keeps the same fp32 values and the same multiply chain, so
  the codes are bitwise against `loop`; it halves the exp2 work and the plane reads.
  """
  hi = hi if hi is not None else str(rows)
  return f"""for (int row = {lo}; row < {hi}; row++) {{
    float ga = gs[row], ua = us[row];
    float act[{dep}];
    float mx = 0.0f;
    for (int c = 0; c < {dep}; c += 4) {{
      F4 v = ft_act4(PK_G({k0} + c), PK_U({k0} + c));
      act[c+0] = v[0]; act[c+1] = v[1]; act[c+2] = v[2]; act[c+3] = v[3];
      for (int j = 0; j < 4; j++) {{ float a = v[j] < 0 ? -v[j] : v[j]; if (a > mx) mx = a; }}
    }}
    float sc = mx / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
    hdr[row] = sc;
    float inv = 1.0f / sc;
    for (int c = 0; c < {dep}; c += 4) {{
      for (int j = 0; j < 4; j++) {{
        float q = __builtin_nearbyintf(act[c+j] * inv);
        if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
        codes[(long)row * {dep} + c + j] = (signed char)q;
      }}
    }}
  }}"""


def loop_batch4(rows: int, dep: int, k0: int, half: int, pw: int, blocked: bool, separate: bool,
                lo: str = "0", hi: str | None = None, dump: bool = False,
                write_from: int = 0, scan_depth: int | None = None,
                codes_stride: int | None = None, codes_at: int = 0,
                tile_rows: int = 0, group_index: int = 0, act: str = "gelu_tanh",
                dst_sdk: bool = False, dst_m: int = 0, inline_clean: bool = False,
                depth_in: int = 0) -> str:
  """`max_depth` is the reference's wide-tile form (`ONPU_FFN_PACKED_UPLOAD`): the row max is taken
  over the whole activation row, not over this K group, so the scale is shared by every group and one
  payload can be uploaded once. The write still covers `[k0, k0+dep)`."""
  """Four rows per pass, unrolled by lane, vector absmax and a vector `fcvtns` quantise.

  The reference's pack (`rockchip_int8_gelu_pack`) runs at 1.43 ms for 128x12288. Each structural
  piece was measured on the way here, and the last one was the expensive surprise:

  * four rows per pass over the `[colgroup][row][4]` plane: 9.20 ms standalone, worse than the tiled
    scalar `loop_band` (4.50);
  * the batched exp2: 5.68, still behind;
  * vector absmax + `fcvtns`: 5.29, and a plain `__builtin_convertvector` truncates (`fptosi`),
    which changed 244,604 of 524,288 codes - the inline-asm `fcvtns` is what makes it bitwise;
  * **lane loops written as C loops**: `for (lane...) { v[lane]; mx[lane]; slot[lane]; }` emitted
    218 instructions per 16 elements, a third of them `mov v.16b` register shuffles, because a
    dynamically indexed vector array cannot stay in registers. The reference unrolls its lanes in
    Python (`for lane in range(batch)`), so its C has four named vectors. This one now does too.
  """
  ucol = 0 if separate else half
  hi = hi if hi is not None else str(rows)
  # `scan_depth` is the row window the max is taken over (the full activation depth for the
  # single-scale form); `dep - write_from` is how many codes this group writes.
  eff_dep = depth_in if (depth_in > 0 and depth_in < dep) else dep
  scan = scan_depth if scan_depth is not None else eff_dep
  dm = dst_m or rows
  cstride = codes_stride if codes_stride is not None else dep
  act_batch = "ft_silu4_batch" if act == "silu" else "ft_act4_batch"
  act_one = "ft_silu4" if act == "silu" else "ft_act4"
  #: The reference's payload tiling: `row_tile` rows share one scale block, so the pack can write a
  #: whole block once and each 64-row submit read its own contiguous window. `tile_rows=0` keeps the
  #: single-header layout our plans use today.
  # The single-header store must be suppressed in the tiled layout: with `header = 512` and
  # `hdr = codes`, `hdr[64]` lands on `codes + 256`, i.e. the first four codes of tile 0. Measured:
  # payload[768..771] held a float scale (111,56,204,59) instead of the codes 27,14,0,1.
  scale_store = "" if tile_rows else "hdr[r0 + lane] = sc;"
  if tile_rows:
    block = tile_rows * 4
    region = rows * dep + (rows // tile_rows) * block
    base = (f"codes + {group_index} * {region} + (long)((r0 + lane) / {tile_rows}) * "
            f"({block} + {tile_rows} * {dep})")
    tile_scale_rewrite = (f"\n        hdr = (float *)({base}); hdr[(r0 + lane) % {tile_rows}] = sc;"
                          f"\n        dst = (signed char *)({base} + {block} + "
                          f"(long)((r0 + lane) % {tile_rows}) * {dep});")
  else:
    tile_scale_rewrite = ""
  #: Model-run dump: `PACK_VALS_DUMP` is the plan's `params[12]` slot when the plan is built with a
  #: dump buffer, so the pack's own activated values can be diffed against the graph's activation.
  #: The scale the kernel computed for this row, dumped next to `vals` so the invariant can be checked
  #: on the same execution that wrote the payload - the check that has been missing every time.
  dump_scale = (f" if (PACK_VALS_DUMP) PACK_VALS_DUMP[(long){rows * scan} + r0 + lane] = sc;"
                if dump else "")
  pack_dump = "\n      ".join(
      "if (PACK_VALS_DUMP) for (int i = 0; i < " + str(scan) + "; i++)"
      " PACK_VALS_DUMP[(long)(r0 + " + str(lane) + ") * " + str(scan) + " + i]"
      " = vals[(long)" + str(lane) + " * " + str(scan) + " + i];"
      for lane in range(4)) if dump else ""
  update_max = "\n        ".join(
    f"mx{lane} = __builtin_elementwise_max(mx{lane}, __builtin_elementwise_abs(v{lane}));"
    for lane in range(4)) if separate else """
        const F4 a0 = v0 >= zero ? v0 : zero - v0, a1 = v1 >= zero ? v1 : zero - v1;
        const F4 a2 = v2 >= zero ? v2 : zero - v2, a3 = v3 >= zero ? v3 : zero - v3;
        mx0 = a0 > mx0 ? a0 : mx0; mx1 = a1 > mx1 ? a1 : mx1;
        mx2 = a2 > mx2 ? a2 : mx2; mx3 = a3 > mx3 ? a3 : mx3;"""
  q16_end = (eff_dep // 16) * 16
  clean_line = (
      "\n#if defined(__aarch64__)\n          asm volatile(\"dc cvac, %0\" :: \"r\"(b) : \"memory\");\n#endif"
      if inline_clean else "")
  clean_row = (f"""
#if defined(__aarch64__)
        for (int _cl = 0; _cl < {dep}; _cl += 64) asm volatile("dc cvac, %0" :: "r"(dst + _cl) : "memory");
#endif""" if inline_clean else "")
  if dst_sdk and not tile_rows:
    # 4-row-batched SDK `(k/16, dm, 16)` write: 4 rows x 16 cols = 64 contiguous bytes (1 cache line).
    pad_sdk = ""
    if eff_dep < dep:
      pad_sdk = f"""
      for (int c = {q16_end}; c < {dep}; c += 16) {{
        signed char *b = reg_codes + ((long)(c >> 4) * {dm} + rl) * 16;
        if (c >= {eff_dep}) {{
          __builtin_memset(b, 0, 64);{clean_line}
        }}
      }}"""
    tail_sdk = ""
    if q16_end < eff_dep:
      tail_sdk = f"""
      {{
        signed char *b = reg_codes + ((long)({q16_end} >> 4) * {dm} + rl) * 16;
        __builtin_memset(b, 0, 64);
        for (int lane = 0; lane < 4; lane++) {{
          const F4 *src = (const F4 *)(vals + (long)lane * {scan} + {write_from});
          for (int c = {q16_end}; c < {eff_dep}; c += 4) {{
            I4 q = rk_cvtns(src[c / 4] * invv[lane]);
            q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
            const U4V pk = __builtin_convertvector(q, U4V);
            *(unsigned *)(b + lane * 16 + (c - {q16_end})) = *(const unsigned *)&pk;
          }}
        }}{clean_line}
      }}"""
    quant_block = f"""
      F4 invv[4];
      for (int lane = 0; lane < 4; lane++) {{
        float m = mxv[lane][0];
        for (int j = 1; j < 4; j++) if (mxv[lane][j] > m) m = mxv[lane][j];
        float sc = m / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
        hdr[r0 + lane] = sc;{dump_scale}
        invv[lane] = (F4)(1.0f / sc);
      }}
      const int rg = r0 / {dm}, rl = r0 - rg * {dm};
      signed char *reg_codes = codes + (long)rg * {dm} * {cstride} + {codes_at};
      const F4 *s0 = (const F4 *)(vals + 0L * {scan} + {write_from});
      const F4 *s1 = (const F4 *)(vals + 1L * {scan} + {write_from});
      const F4 *s2 = (const F4 *)(vals + 2L * {scan} + {write_from});
      const F4 *s3 = (const F4 *)(vals + 3L * {scan} + {write_from});
      const F4 inv0 = invv[0], inv1 = invv[1], inv2 = invv[2], inv3 = invv[3];
      for (int c = 0; c < {q16_end}; c += 16) {{
        signed char *b = reg_codes + ((long)(c >> 4) * {dm} + rl) * 16;
        const int ci = c >> 2;
#if defined(__aarch64__)
        const S16 p0 = rk_pack16(s0[ci+0]*inv0, s0[ci+1]*inv0, s0[ci+2]*inv0, s0[ci+3]*inv0);
        const S16 p1 = rk_pack16(s1[ci+0]*inv1, s1[ci+1]*inv1, s1[ci+2]*inv1, s1[ci+3]*inv1);
        const S16 p2 = rk_pack16(s2[ci+0]*inv2, s2[ci+1]*inv2, s2[ci+2]*inv2, s2[ci+3]*inv2);
        const S16 p3 = rk_pack16(s3[ci+0]*inv3, s3[ci+1]*inv3, s3[ci+2]*inv3, s3[ci+3]*inv3);
        __builtin_memcpy(b +  0, &p0, 16); __builtin_memcpy(b + 16, &p1, 16);
        __builtin_memcpy(b + 32, &p2, 16); __builtin_memcpy(b + 48, &p3, 16);
#else
        const F4 *ss[4] = {{s0, s1, s2, s3}};
        for (int lane = 0; lane < 4; lane++) {{
          for (int k = 0; k < 4; k++) {{
            I4 q = rk_cvtns(ss[lane][ci + k] * invv[lane]);
            q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
            const U4V pk = __builtin_convertvector(q, U4V);
            *(unsigned *)(b + lane * 16 + k * 4) = *(const unsigned *)&pk;
          }}
        }}
#endif{clean_line}
      }}{tail_sdk}{pad_sdk}"""
  else:
    pad_tail = (f"__builtin_memset(dst + {eff_dep}, 0, {dep - eff_dep});" if eff_dep < dep else "")
    quantise_scalar = f"""
        for (int c = 0; c < {eff_dep}; c += 4) {{
          const F4 v = src[c / 4] * inv;
          I4 q = rk_cvtns(v);
          q = q > (I4)127 ? (I4)127 : q;
          q = q < (I4)-127 ? (I4)-127 : q;
          const U4V packed = __builtin_convertvector(q, U4V);
          *(unsigned *)(dst + c) = *(const unsigned *)&packed;
        }}"""
    if q16_end > 0:
      rem_q = (f"""
        for (int c = {q16_end}; c < {eff_dep}; c += 4) {{
          I4 q = rk_cvtns(src[c / 4] * inv);
          q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
          const U4V packed = __builtin_convertvector(q, U4V);
          *(unsigned *)(dst + c) = *(const unsigned *)&packed;
        }}""" if q16_end < eff_dep else "")
      quantise = f"""
#if defined(__aarch64__)
        for (int c = 0; c < {q16_end}; c += 16) {{
          const F4 *v = src + c / 4;
          const S16 packed = rk_pack16(v[0] * inv, v[1] * inv, v[2] * inv, v[3] * inv);
          __builtin_memcpy(dst + c, &packed, sizeof(packed));
        }}{rem_q}
#else
        {quantise_scalar}
#endif"""
    else:
      quantise = quantise_scalar
    quant_block = f"""
      for (int lane = 0; lane < 4; lane++) {{
        float m = mxv[lane][0];
        for (int j = 1; j < 4; j++) if (mxv[lane][j] > m) m = mxv[lane][j];
        float sc = m / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
        {scale_store}{dump_scale}
        const F4 inv = (F4)(1.0f / sc);
        signed char *dst = codes + (long)(r0 + lane) * {cstride} + {codes_at};{tile_scale_rewrite}
        const F4 *src = (const F4 *)(vals + (long)lane * {scan} + {write_from});
        {quantise}
        {pad_tail}{clean_row}
      }}"""
  if blocked and pw % 4 == 0:
    load_gu = f"""        const int *gp = gate + (long)(col >> 2) * {rows} * 4 + (long)r0 * 4;
        const int *up_p = up + (long)(colu >> 2) * {rows} * 4 + (long)r0 * 4;
        if (col + 16 < {k0} + {scan}) {{
          __builtin_prefetch((const void *)(gp + 16L * {rows}), 0, 3);
          __builtin_prefetch((const void *)(up_p + 16L * {rows}), 0, 3);
        }}
        const F4 g0 = pk_dq4(gp +  0, gs[r0 + 0], gw + col);
        const F4 g1 = pk_dq4(gp +  4, gs[r0 + 1], gw + col);
        const F4 g2 = pk_dq4(gp +  8, gs[r0 + 2], gw + col);
        const F4 g3 = pk_dq4(gp + 12, gs[r0 + 3], gw + col);
        const F4 u0 = pk_dq4(up_p +  0, us[r0 + 0], uw + colu);
        const F4 u1 = pk_dq4(up_p +  4, us[r0 + 1], uw + colu);
        const F4 u2 = pk_dq4(up_p +  8, us[r0 + 2], uw + colu);
        const F4 u3 = pk_dq4(up_p + 12, us[r0 + 3], uw + colu);"""
  else:
    load_gu = f"""        if (col + 16 < {k0} + {scan}) {{
          __builtin_prefetch((const void *)pk_plane(gate, r0, col + 16), 0, 3);
          __builtin_prefetch((const void *)pk_plane(up, r0, col + 16 + {ucol}), 0, 3);
        }}
        const F4 g0 = pk_dq4(pk_plane(gate, r0 + 0, col), gs[r0 + 0], gw + col);
        const F4 g1 = pk_dq4(pk_plane(gate, r0 + 1, col), gs[r0 + 1], gw + col);
        const F4 g2 = pk_dq4(pk_plane(gate, r0 + 2, col), gs[r0 + 2], gw + col);
        const F4 g3 = pk_dq4(pk_plane(gate, r0 + 3, col), gs[r0 + 3], gw + col);
        const F4 u0 = pk_dq4(pk_plane(up, r0 + 0, colu), us[r0 + 0], uw + colu);
        const F4 u1 = pk_dq4(pk_plane(up, r0 + 1, colu), us[r0 + 1], uw + colu);
        const F4 u2 = pk_dq4(pk_plane(up, r0 + 2, colu), us[r0 + 2], uw + colu);
        const F4 u3 = pk_dq4(pk_plane(up, r0 + 3, colu), us[r0 + 3], uw + colu);"""
  tail_pad = (f"__builtin_memset(dst + {eff_dep}, 0, {dep - eff_dep});" if eff_dep < dep else "")
  return f"""{{
    typedef unsigned char U4V __attribute__((aligned(1), ext_vector_type(4)));
    const int _main_end = {lo} + ((({hi}) - ({lo})) / 4) * 4;
    const F4 zero = (F4)0, av = (F4)0.044714998453855515f, bv = (F4)-2.302208185195923f;
    const F4 one = (F4)1.0f;
    /* Four per-lane planes, so the quantise reads each lane's row contiguously (`values + c` in
       the reference) instead of a 16-byte-strided gather. Same total size as before. */
    float vals[{scan} * 4] __attribute__((aligned(16)));
    for (int r0 = {lo}; r0 < _main_end; r0 += 4) {{
      F4 mx0 = zero, mx1 = zero, mx2 = zero, mx3 = zero;
      for (int c = 0; c < {scan}; c += 4) {{
        const int col = {k0} + c, colu = col + {ucol};
        /* The SDK plane is [colgroup][row][4], so four adjacent rows of one column group are the
           64 bytes of a single cache line: one prefetch per plane covers all four lanes. Measured
           without it the blocked gather costs 2x the same arithmetic on row-major planes
           (9.9 vs 4.8 ns/element, `BLOCKED=0 check_ffn_pack_batch4.py`); the reference prefetches
           16 columns ahead for the same reason (`ONPU_SWIGLU_C4_PREFETCH=16`). */
{load_gu}
        /* Call `ft_act4` itself rather than re-expanding it: the expression is identical, but clang's
           FMA contraction for `g + a*g*g*g` is decided per context, and an inline copy can contract
           where the function call does not (or the reverse). One function means one code shape. */
        (void)av; (void)bv; (void)one;
        F4 v0, v1, v2, v3;
        {act_batch}(g0, u0, g1, u1, g2, u2, g3, u3, &v0, &v1, &v2, &v3);
        *(F4 *)(vals + 0 * {scan} + c) = v0; *(F4 *)(vals + 1 * {scan} + c) = v1;
        *(F4 *)(vals + 2 * {scan} + c) = v2; *(F4 *)(vals + 3 * {scan} + c) = v3;
        {update_max}
      }}
      F4 mxv[4] = {{mx0, mx1, mx2, mx3}};
      {pack_dump}
{quant_block}
    }}
    for (int row = _main_end; row < ({hi}); row++) {{
      const float ga = gs[row], ua = us[row];
      F4 mx = zero;
      for (int c = 0; c < {q16_end}; c += 16) {{
        const int col = {k0} + c, colu = col + {ucol};
        F4 g0 = pk_dq4(pk_plane(gate, row, col +  0), ga, gw + col +  0);
        F4 u0 = pk_dq4(pk_plane(up,   row, colu +  0), ua, uw + colu +  0);
        F4 g1 = pk_dq4(pk_plane(gate, row, col +  4), ga, gw + col +  4);
        F4 u1 = pk_dq4(pk_plane(up,   row, colu +  4), ua, uw + colu +  4);
        F4 g2 = pk_dq4(pk_plane(gate, row, col +  8), ga, gw + col +  8);
        F4 u2 = pk_dq4(pk_plane(up,   row, colu +  8), ua, uw + colu +  8);
        F4 g3 = pk_dq4(pk_plane(gate, row, col + 12), ga, gw + col + 12);
        F4 u3 = pk_dq4(pk_plane(up,   row, colu + 12), ua, uw + colu + 12);
        F4 v0, v1, v2, v3;
        {act_batch}(g0, u0, g1, u1, g2, u2, g3, u3, &v0, &v1, &v2, &v3);
        *(F4 *)(vals + c +  0) = v0; *(F4 *)(vals + c +  4) = v1;
        *(F4 *)(vals + c +  8) = v2; *(F4 *)(vals + c + 12) = v3;
        F4 m01 = __builtin_elementwise_max(__builtin_elementwise_abs(v0), __builtin_elementwise_abs(v1));
        F4 m23 = __builtin_elementwise_max(__builtin_elementwise_abs(v2), __builtin_elementwise_abs(v3));
        mx = __builtin_elementwise_max(mx, __builtin_elementwise_max(m01, m23));
      }}
      for (int c = {q16_end}; c < {eff_dep}; c += 4) {{
        F4 v = {act_one}(pk_dq4(pk_plane(gate, row, {k0} + c), ga, gw + {k0} + c),
                         pk_dq4(pk_plane(up, row, {k0} + c + {ucol}), ua, uw + {k0} + c + {ucol}));
        *(F4 *)(vals + c) = v;
        mx = __builtin_elementwise_max(mx, __builtin_elementwise_abs(v));
      }}
      float mxr = mx[0];
      if (mx[1] > mxr) mxr = mx[1];
      if (mx[2] > mxr) mxr = mx[2];
      if (mx[3] > mxr) mxr = mx[3];
      float sc = mxr / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
      hdr[row] = sc;
      const F4 inv = (F4)(1.0f / sc);
      signed char *dst = codes + (long)row * {cstride} + {codes_at};
      const F4 *src = (const F4 *)vals;
#if defined(__aarch64__)
      for (int c = 0; c < {q16_end}; c += 16) {{
        const F4 *v = src + (c >> 2);
        const S16 packed = rk_pack16(v[0] * inv, v[1] * inv, v[2] * inv, v[3] * inv);
        __builtin_memcpy(dst + c, &packed, sizeof(packed));
      }}
      for (int c = {q16_end}; c < {eff_dep}; c += 4) {{
        I4 q = rk_cvtns(src[c >> 2] * inv);
        q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
        const U4V packed = __builtin_convertvector(q, U4V);
        *(unsigned *)(dst + c) = *(const unsigned *)&packed;
      }}
#else
      for (int c = 0; c < {eff_dep}; c += 4) {{
        I4 q = rk_cvtns(src[c >> 2] * inv);
        q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
        const U4V packed = __builtin_convertvector(q, U4V);
        *(unsigned *)(dst + c) = *(const unsigned *)&packed;
      }}
#endif
      {tail_pad}{clean_row}
    }}
  }}"""


def loop_band(rows: int, dep: int, k0: int, half: int, pw: int, blocked: bool, separate: bool,
              lo: str = "0", hi: str | None = None) -> str:
  """One pass over the planes in cache-line tiles, with a row band for the max scan.

  Two measured defects in `loop_onepass`, both from the generated code rather than the arithmetic:

  * it walks one output row across all columns. The SDK plane is `[colgroup][row][4]`, so a 4-column
    step moves 2 KB and each 16 B group costs a fresh 64 B line. This walks a (RT row x CT col) tile
    column-group-major instead: `plane[row * 4]` is contiguous over rows, so a group's RT rows are
    one run of 16*RT bytes and the tile is staged through a row-band buffer in activation-major
    order, which is what the max scan and the quantise read.
  * `ft_act4` is `ext_vector_type` code, which clang scalarises here: the standalone rate is
    3.8 ns/element against the graph's own gelu kernel at ~1 ns/element for the same expression.
    This emits that expression as scalar code, which is what the graph kernel emits.

  Bitwise against `loop_onepass` at (128 rows, 4096 dep): 0/524288 codes differ, worst scale delta 0,
  and 0.42x the time (16.50 -> 6.96 ms for 524288 elements, `results/pack-read-order/pack.c`).
  """
  ucol = 0 if separate else half
  rstride = 4 if blocked else pw
  hi = hi if hi is not None else str(rows)
  return f"""{{
    extern void *malloc(unsigned long);
    extern void free(void *);
    const int RT = {TILE_ROWS};
    float *aband = (float *)malloc((long)RT * {dep} * sizeof(float));
    float *mxbuf = (float *)malloc((long)RT * sizeof(float));
    if (aband && mxbuf) {{
      for (int r0 = {lo}; r0 < {hi}; r0 += RT) {{
        const int nr = ({hi} - r0 < RT) ? ({hi} - r0) : RT;
        for (int i = 0; i < nr; i++) mxbuf[i] = 0.0f;
        for (int c0 = 0; c0 < {dep}; c0 += {TILE_COLS}) {{
          const int nc = ({dep} - c0 < {TILE_COLS}) ? ({dep} - c0) : {TILE_COLS};
          for (int g = 0; g < nc; g += 4) {{
            const int c = {k0} + c0 + g;
            const int cu = c + {ucol};
            const long goff = (long)(c / {pw}) * {pw} * {rows}
                            + (long)(c % {pw}) / 4 * {rows} * 4 + (long)r0 * {rstride};
            const long uoff = (long)(cu / {pw}) * {pw} * {rows}
                            + (long)(cu % {pw}) / 4 * {rows} * 4 + (long)r0 * {rstride};
            const int *pg = gate + goff;
            const int *pu = up + uoff;
            for (int r = 0; r < nr; r++) {{
              const float ga = gs[r0 + r], ua = us[r0 + r];
              const float g0 = (float)pg[0] * ga * gw[c + 0], g1 = (float)pg[1] * ga * gw[c + 1];
              const float g2 = (float)pg[2] * ga * gw[c + 2], g3 = (float)pg[3] * ga * gw[c + 3];
              const float u0 = (float)pu[0] * ua * uw[cu + 0], u1 = (float)pu[1] * ua * uw[cu + 1];
              const float u2 = (float)pu[2] * ua * uw[cu + 2], u3 = (float)pu[3] * ua * uw[cu + 3];
              const float z0 = (g0 + 0.044714998453855515f * g0 * g0 * g0) * -2.302208185195923f;
              const float z1 = (g1 + 0.044714998453855515f * g1 * g1 * g1) * -2.302208185195923f;
              const float z2 = (g2 + 0.044714998453855515f * g2 * g2 * g2) * -2.302208185195923f;
              const float z3 = (g3 + 0.044714998453855515f * g3 * g3 * g3) * -2.302208185195923f;
              const float v0 = u0 * (g0 / (1.0f + bk_exp2(z0)));
              const float v1 = u1 * (g1 / (1.0f + bk_exp2(z1)));
              const float v2 = u2 * (g2 / (1.0f + bk_exp2(z2)));
              const float v3 = u3 * (g3 / (1.0f + bk_exp2(z3)));
              float *dst = aband + (long)r * {dep} + c0 + g;
              dst[0] = v0; dst[1] = v1; dst[2] = v2; dst[3] = v3;
              const float a0 = v0 < 0 ? -v0 : v0, a1 = v1 < 0 ? -v1 : v1;
              const float a2 = v2 < 0 ? -v2 : v2, a3 = v3 < 0 ? -v3 : v3;
              float m = a0 > a1 ? a0 : a1;
              m = m > a2 ? m : a2;
              m = m > a3 ? m : a3;
              if (m > mxbuf[r]) mxbuf[r] = m;
              pg += {rstride}; pu += {rstride};
            }}
          }}
        }}
        for (int r = 0; r < nr; r++) {{
          float sc = mxbuf[r] / 127.0f;
          if (sc < 1e-8f) sc = 1e-8f;
          hdr[r0 + r] = sc;
          const float inv = 1.0f / sc;
          const float *src = aband + (long)r * {dep};
          signed char *dstc = codes + (long)(r0 + r) * {dep};
          for (int c = 0; c < {dep}; c += 4) {{
            float q0 = __builtin_nearbyintf(src[c + 0] * inv);
            float q1 = __builtin_nearbyintf(src[c + 1] * inv);
            float q2 = __builtin_nearbyintf(src[c + 2] * inv);
            float q3 = __builtin_nearbyintf(src[c + 3] * inv);
            if (q0 > 127.0f) q0 = 127.0f; if (q0 < -127.0f) q0 = -127.0f;
            if (q1 > 127.0f) q1 = 127.0f; if (q1 < -127.0f) q1 = -127.0f;
            if (q2 > 127.0f) q2 = 127.0f; if (q2 < -127.0f) q2 = -127.0f;
            if (q3 > 127.0f) q3 = 127.0f; if (q3 < -127.0f) q3 = -127.0f;
            const unsigned b0 = (unsigned)(signed char)(int)q0, b1 = (unsigned)(signed char)(int)q1;
            const unsigned b2 = (unsigned)(signed char)(int)q2, b3 = (unsigned)(signed char)(int)q3;
            *(unsigned *)(dstc + c) = (b0 & 255u) | ((b1 & 255u) << 8)
                                     | ((b2 & 255u) << 16) | ((b3 & 255u) << 24);
          }}
        }}
      }}
    }}
    free(aband); free(mxbuf);
  }}"""


def _body(rows: int, dep: int, k0: int, half: int, pw: int, blocked: bool, separate: bool,
          a_gate: int, a_up: int, loop_kind: str = "onepass") -> str:
  header = (rows * 4 + 63) // 64 * 64
  name = _name(rows, dep, k0, half, pw, blocked, separate)
  loop_source = {"onepass": lambda: loop_onepass(rows, dep, k0),
                 "band": lambda: loop_band(rows, dep, k0, half, pw, blocked, separate),
                 "batch4": lambda: loop_batch4(rows, dep, k0, half, pw, blocked, separate)}[loop_kind]()
  return f"""
{helpers()}
{plane_helpers(rows, pw, blocked, separate, half)}
void {name}(void **args) {{
  unsigned char *base = (unsigned char *)args[0];   /* ONE payload buffer: header then codes */
  float *hdr = (float *)base;
  signed char *codes = (signed char *)(base + {header});
  const int *gate = (const int *)args[1];
  const int *up = (const int *)args[2];
  const float *gw = (const float *)args[3];
  const float *uw = (const float *)args[4];
  /* Per-row activation scales: baked as addresses, not tensor arguments. A `from_addr` view of the
     plan's payload header arrives in this kernel as a zeroed pointer (measured: every code 0, the
     header lands on its 1e-8 floor), while the same view reads correctly from numpy. `_raw_view`
     warns about exactly that, and `ffn_tail_native` avoids it the same way. The payload buffer is
     pooled per (rows, k), so every block of a geometry shares one address and one compiled source. */
  const float *gs = (const float *){a_gate}ULL;
  const float *us = (const float *){a_up}ULL;
  {loop_source}
}}"""


def _build(o, g, u, gw, uw, rows: int, dep: int, k0: int, half: int, pw: int,
           blocked: bool, separate: bool, a_gate: int, a_up: int) -> UOp:
  src = _body(rows, dep, k0, half, pw, blocked, separate, a_gate, a_up)
  sink = UOp.sink(o, g, u, gw, uw, arg=KernelInfo(_name(rows, dep, k0, half, pw, blocked, separate)))
  info = replace(ProgramInfo.from_sink(sink, _renderer().target), outs=(0,), ins=(1, 2, 3, 4))
  return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=(o, g, u, gw, uw)),
                                        UOp(Ops.SOURCE, arg=src),
                                        UOp(Ops.BINARY, arg=_renderer().compiler.compile_cached(src))))


def from_addr(addr: int, shape: tuple[int, ...], dtype) -> Tensor:
  """A Tensor over an address the plan already owns, created here and not by the caller.

  `Tensor.from_blob` realises eagerly, which the model's @function capture forbids, so every
  address view goes through this one escape hatch (the same construction `_FusedInt8Plan._raw_view`
  uses).
  """
  with Context(ALLOW_DEVICE_USAGE=1):
    return Tensor.from_blob(addr, shape, dtype=dtype, device="CPU")


#: Diagnostic: allocate a per-block buffer for the kernel's `vals` and the scales it computed, and
#: have the plan pass it as `dump_buf`. Because the buffer is created where the `Pack` is built, it
#: exists at capture time and the measured run writes it - the failure mode that voided the previous
#: probe (M594). Off in the shipped path: it costs rows*2*half floats per block (~6 MB at 128x12288).
PACK_DUMP = False


class Pack:
  """One FFN block's gate/up planes, ready to fill a down projection's payload.

  Built by `npu_linear.ffn_gateup_activation` from the plans that just ran, and consumed by the
  down projection's `packed_matmul_int8_fused(..., pack=...)`: the down call asks for its own K
  group, which keeps one pooled payload buffer sufficient (`pack` is a per-group fill, not a
  whole-activation buffer).

  `token()` is a `(rows, half)` float view over the block's plane buffer: shape and dependency
  only, never read. The down plan binds it as its activation input, which is what orders the pack
  before the submit in the captured graph; the quantise that would read it is skipped.
  """

  def __init__(self, gate_raw: Tensor, up_raw: Tensor, a_gate: int, a_up: int,
               gate_w: Tensor, up_w: Tensor, rows: int, half: int, pw: int, blocked: bool,
               separate: bool, token_addr: int, device: str = "ROCKCHIP",
               gate_plane_addr: int = 0, up_plane_addr: int = 0, act: str = "gelu_tanh"):
    self.gate_raw, self.up_raw = gate_raw, up_raw
    #: CPU addresses of the two int32 plane buffers, for the in-C pack (`params[13]`/`[14]`).
    self.gate_plane_addr, self.up_plane_addr = gate_plane_addr, up_plane_addr
    self.vals_buf = (ctypes.c_float * (rows * 2 * half + rows))() if PACK_DUMP else None
    self.a_gate, self.a_up = a_gate, a_up
    self.gate_w, self.up_w = gate_w, up_w
    self.rows, self.half, self.pw = rows, half, pw
    self.blocked, self.separate = blocked, separate
    self.act = act
    self._token_addr = token_addr
    #: the device the down projection's output must land on. The token is a CPU view (it is only a
    #: shape and an ordering edge), so `dense.device` would put the down's fp32 output on the host
    #: and drag the residual stream across the bus.
    self.device = device
    self._token: Tensor | None = None
    self.deps: tuple[Tensor, ...] = ()
    self.fills: list[tuple[int, int]] = []

  def token(self) -> Tensor:
    if self._token is None:
      self._token = from_addr(self._token_addr, (self.rows, self.half), dtypes.float)
    return self._token

  #: timing ablation, set by npu_linear from its own switch: skip the kernel, return the token
  ablate = False
  #: kernels emitted (not executed: `fill` builds the graph), so an A/B can prove the mechanism
  #: ran in one arm and not the other. Emitted, not per-trial, because capture traces once.
  emitted = 0

  def fill(self, dst: int, dep: int, k0: int) -> Tensor:
    """Write one `dep`-deep group at activation column `k0` into the payload at `dst`.

    Returns the payload view the kernel wrote, ordered after it: the down projection binds it as
    its activation input, so the captured graph carries a real producer->consumer edge.
    """
    if dep % 4:
      raise ValueError(f"ffn_pack_native needs dep % 4 == 0, got {dep}")
    if Pack.ablate:
      self.fills.append((k0, dep))
      return self.token()
    Pack.emitted += 1
    header = (self.rows * 4 + 63) // 64 * 64
    out = from_addr(dst, (header + self.rows * dep,), dtypes.uint8)
    packed = out.custom_kernel(
        self.gate_raw, self.up_raw, self.gate_w, self.up_w,
        fxn=lambda o, g, u, gw, uw: _build(o, g, u, gw, uw, self.rows, dep, k0, self.half, self.pw,
                                           self.blocked, self.separate, self.a_gate, self.a_up))[0]
    self.fills.append((k0, dep))
    # `custom_kernel` already returns `out.after(the kernel)`, i.e. this payload buffer with the
    # pack as its producer. Binding that directly as the down projection's activation input is the
    # whole dependency: no extra AFTER (a second one over the same buffer is dropped, and with it
    # the kernel), and no token buffer the kernel never touches.
    return packed


def loop_ktiles_batch4(rows: int, ktiles: tuple[tuple[int, int, int], ...],
                       a_offs: tuple[int, ...], half: int, pw: int, blocked: bool,
                       separate: bool, act: str = "silu", lo: str = "0",
                       hi: str | None = None, split_ktiles: bool = False,
                       dst_sdk: bool = False, dst_m: int = 0,
                       inline_clean: bool = False) -> str:
  """One L1-resident pass from gate/up int32 planes into a multi-K-tile down payload.

  When `blocked` is True (SDK `(col/4, rows, 4)` planes with `pw % 4 == 0`), processes 4 rows at a
  time so every 4-row x 4-col load hits one contiguous 64 B cache line with zero part boundaries.
  When `dst_sdk` is True, writes each K-tile directly in SDK `(kp/16, dst_m, 16)` layout and
  optionally cleans each 64 B cache line inline with `dc cvac`.
  """
  hi = hi if hi is not None else str(rows)
  ucol = 0 if separate else half
  act_batch = "ft_silu4_batch" if act == "silu" else "ft_act4_batch"
  act_one = "ft_silu4" if act == "silu" else "ft_act4"
  max_kl = max(kl for _ko, kl, _kp in ktiles)
  dm = dst_m or rows
  total_w = half if separate else 2 * half
  last_p = (total_w - 1) // pw
  last_w = total_w - last_p * pw
  clean_line = (
      "\n#if defined(__aarch64__)\n            asm volatile(\"dc cvac, %0\" :: \"r\"(b) : \"memory\");\n#endif"
      if inline_clean else "")

  if blocked and pw % 4 == 0:
    def _sdk_tile_body(ko: int, kl: int, kp: int, ao: int, ti: int) -> str:
      q16_end = (kl // 16) * 16
      if dst_sdk:
        tail_q = ""
        if q16_end < kl:
          tail_q = f"""
          {{
            signed char *b = reg_codes + ((long)({q16_end} >> 4) * {dm} + rl) * 16;
            __builtin_memset(b, 0, 64);
            for (int lane = 0; lane < 4; lane++) {{
              const F4 *src = (const F4 *)(vals + (long)lane * {max_kl});
              for (int c = {q16_end}; c < {kl}; c += 4) {{
                I4 q = rk_cvtns(src[c >> 2] * invv[lane]);
                q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
                const U4V pk = __builtin_convertvector(q, U4V);
                *(unsigned *)(b + lane * 16 + (c - {q16_end})) = *(const unsigned *)&pk;
              }}
            }}{clean_line}
          }}"""
        pad_q = ""
        if kl < kp:
          pad_start = ((kl + 15) // 16) * 16
          if pad_start < kp:
            pad_q = f"""
          for (int c = {pad_start}; c < {kp}; c += 16) {{
            signed char *b = reg_codes + ((long)(c >> 4) * {dm} + rl) * 16;
            __builtin_memset(b, 0, 64);{clean_line}
          }}"""
        q_code = f"""          F4 invv[4];
          for (int lane = 0; lane < 4; lane++) {{
            float m = mxv[lane][0];
            if (mxv[lane][1] > m) m = mxv[lane][1];
            if (mxv[lane][2] > m) m = mxv[lane][2];
            if (mxv[lane][3] > m) m = mxv[lane][3];
            float sc = m / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
            hdr[{ti * rows} + r0 + lane] = sc;
            invv[lane] = (F4)(1.0f / sc);
          }}
          const int rg = r0 / {dm}, rl = r0 - rg * {dm};
          signed char *reg_codes = codes + {ao} + (long)rg * {dm} * {kp};
          const F4 *s0 = (const F4 *)(vals + 0L * {max_kl});
          const F4 *s1 = (const F4 *)(vals + 1L * {max_kl});
          const F4 *s2 = (const F4 *)(vals + 2L * {max_kl});
          const F4 *s3 = (const F4 *)(vals + 3L * {max_kl});
          const F4 inv0 = invv[0], inv1 = invv[1], inv2 = invv[2], inv3 = invv[3];
          for (int c = 0; c < {q16_end}; c += 16) {{
            signed char *b = reg_codes + ((long)(c >> 4) * {dm} + rl) * 16;
            const int ci = c >> 2;
#if defined(__aarch64__)
            const S16 p0 = rk_pack16(s0[ci+0]*inv0, s0[ci+1]*inv0, s0[ci+2]*inv0, s0[ci+3]*inv0);
            const S16 p1 = rk_pack16(s1[ci+0]*inv1, s1[ci+1]*inv1, s1[ci+2]*inv1, s1[ci+3]*inv1);
            const S16 p2 = rk_pack16(s2[ci+0]*inv2, s2[ci+1]*inv2, s2[ci+2]*inv2, s2[ci+3]*inv2);
            const S16 p3 = rk_pack16(s3[ci+0]*inv3, s3[ci+1]*inv3, s3[ci+2]*inv3, s3[ci+3]*inv3);
            __builtin_memcpy(b +  0, &p0, 16); __builtin_memcpy(b + 16, &p1, 16);
            __builtin_memcpy(b + 32, &p2, 16); __builtin_memcpy(b + 48, &p3, 16);
#else
            const F4 *ss[4] = {{s0, s1, s2, s3}};
            for (int lane = 0; lane < 4; lane++) {{
              for (int k = 0; k < 4; k++) {{
                I4 q = rk_cvtns(ss[lane][ci + k] * invv[lane]);
                q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
                const U4V pk = __builtin_convertvector(q, U4V);
                *(unsigned *)(b + lane * 16 + k * 4) = *(const unsigned *)&pk;
              }}
            }}
#endif{clean_line}
          }}{tail_q}{pad_q}"""
      else:
        pad_tail = (f"__builtin_memset(dst + {kl}, 0, {kp - kl});" if kp > kl else "")
        clean_row = (f"""
#if defined(__aarch64__)
            for (int _cl = 0; _cl < {kp}; _cl += 64) asm volatile("dc cvac, %0" :: "r"(dst + _cl) : "memory");
#endif""" if inline_clean else "")
        q_code = f"""          for (int lane = 0; lane < 4; lane++) {{
            float m = mxv[lane][0];
            if (mxv[lane][1] > m) m = mxv[lane][1];
            if (mxv[lane][2] > m) m = mxv[lane][2];
            if (mxv[lane][3] > m) m = mxv[lane][3];
            float sc = m / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
            hdr[{ti * rows} + r0 + lane] = sc;
            const F4 inv = (F4)(1.0f / sc);
            signed char *dst = codes + {ao} + (long)(r0 + lane) * {kp};
            const F4 *src = (const F4 *)(vals + (long)lane * {max_kl});
#if defined(__aarch64__)
            for (int c = 0; c < {q16_end}; c += 16) {{
              const F4 *v = src + (c >> 2);
              const S16 pk = rk_pack16(v[0]*inv, v[1]*inv, v[2]*inv, v[3]*inv);
              __builtin_memcpy(dst + c, &pk, 16);
            }}
            for (int c = {q16_end}; c < {kl}; c += 4) {{
              I4 q = rk_cvtns(src[c >> 2] * inv);
              q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
              const U4V pk = __builtin_convertvector(q, U4V);
              *(unsigned *)(dst + c) = *(const unsigned *)&pk;
            }}
#else
            for (int c = 0; c < {kl}; c += 4) {{
              I4 q = rk_cvtns(src[c >> 2] * inv);
              q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
              const U4V pk = __builtin_convertvector(q, U4V);
              *(unsigned *)(dst + c) = *(const unsigned *)&pk;
            }}
#endif
            {pad_tail}{clean_row}
          }}"""
      return f"""      {{
        F4 mx0 = zero, mx1 = zero, mx2 = zero, mx3 = zero;
        const int *gp = gate + (long)({ko} >> 2) * {rows} * 4 + (long)r0 * 4;
        const int *up_p = up + (long)(({ko} + {ucol}) >> 2) * {rows} * 4 + (long)r0 * 4;
        const float *pwg = gw + {ko}, *pwu = uw + {ko + ucol};
        for (int c = 0; c < {kl}; c += 4) {{
          if (c + 16 < {kl}) {{
            __builtin_prefetch((const void *)(gp + 16L * {rows}), 0, 3);
            __builtin_prefetch((const void *)(up_p + 16L * {rows}), 0, 3);
          }}
          const F4 g0 = pk_dq4(gp +  0, ga0, pwg + c), u0 = pk_dq4(up_p +  0, ua0, pwu + c);
          const F4 g1 = pk_dq4(gp +  4, ga1, pwg + c), u1 = pk_dq4(up_p +  4, ua1, pwu + c);
          const F4 g2 = pk_dq4(gp +  8, ga2, pwg + c), u2 = pk_dq4(up_p +  8, ua2, pwu + c);
          const F4 g3 = pk_dq4(gp + 12, ga3, pwg + c), u3 = pk_dq4(up_p + 12, ua3, pwu + c);
          gp += {rows} * 4; up_p += {rows} * 4;
          F4 v0, v1, v2, v3;
          {act_batch}(g0, u0, g1, u1, g2, u2, g3, u3, &v0, &v1, &v2, &v3);
          *(F4 *)(vals + 0L * {max_kl} + c) = v0; *(F4 *)(vals + 1L * {max_kl} + c) = v1;
          *(F4 *)(vals + 2L * {max_kl} + c) = v2; *(F4 *)(vals + 3L * {max_kl} + c) = v3;
          mx0 = __builtin_elementwise_max(mx0, __builtin_elementwise_abs(v0));
          mx1 = __builtin_elementwise_max(mx1, __builtin_elementwise_abs(v1));
          mx2 = __builtin_elementwise_max(mx2, __builtin_elementwise_abs(v2));
          mx3 = __builtin_elementwise_max(mx3, __builtin_elementwise_abs(v3));
        }}
        F4 mxv[4] = {{mx0, mx1, mx2, mx3}};
{q_code}
      }}"""
    n_kt_threads = min(len(ktiles), 4)
    tile_blocks = []
    for ti, ((ko, kl, kp), ao) in enumerate(zip(ktiles, a_offs)):
      blk = _sdk_tile_body(ko, kl, kp, ao, ti)
      if split_ktiles:
        blk = f"      if (group == {ti % n_kt_threads})\n{blk}"
      tile_blocks.append(blk)
    return f"""{{
    typedef unsigned char U4V __attribute__((aligned(1), ext_vector_type(4)));
    const F4 zero = (F4)0;
    float vals[{max_kl} * 4] __attribute__((aligned(16)));
    for (int r0 = ({lo}); r0 < ({hi}); r0 += 4) {{
      const float ga0 = gs[r0+0], ga1 = gs[r0+1], ga2 = gs[r0+2], ga3 = gs[r0+3];
      const float ua0 = us[r0+0], ua1 = us[r0+1], ua2 = us[r0+2], ua3 = us[r0+3];
{chr(10).join(tile_blocks)}
    }}
  }}"""

  def _part_slices(col_start: int, col_end: int) -> list[tuple[int, int, int, int]]:
    """Split `[col_start, col_end)` along `pw` part boundaries: `(c_start, c_end, p_idx, p_stride)`."""
    res = []
    c = col_start
    while c < col_end:
      p = c // pw
      p_end = min(col_end, (p + 1) * pw)
      p_stride = last_w if p == last_p else pw
      res.append((c, p_end, p, p_stride))
      c = p_end
    return res

  def _slice_body(ko: int, kl: int, kp: int, ao: int, ti: int) -> str:
    # Intersect gate part boundaries and up part boundaries so both pointers stay purely contiguous.
    cuts = {ko, ko + kl}
    for c0, c1, _p, _s in _part_slices(ko, ko + kl):
      cuts.add(c0)
      cuts.add(c1)
    for c0, c1, _p, _s in _part_slices(ko + ucol, ko + kl + ucol):
      cuts.add(c0 - ucol)
      cuts.add(c1 - ucol)
    pts = sorted(cuts)
    seg_code = []
    for a, b in zip(pts, pts[1:]):
      length = b - a
      gp = a // pw
      g_stride = last_w if gp == last_p else pw
      g_base = gp * pw * rows + (a - gp * pw)
      up_a = a + ucol
      up_p = up_a // pw
      u_stride = last_w if up_p == last_p else pw
      u_base = up_p * pw * rows + (up_a - up_p * pw)
      n16 = (length // 16) * 16
      c_off = a - ko
      seg_code.append(f"""        {{
          const int *pg = gate + {g_base}L + (long)row * {g_stride};
          const int *pu = up + {u_base}L + (long)row * {u_stride};
          const float *pwg = gw + {a}, *pwu = uw + {up_a};
          float *vd = vals + {c_off};
          for (int c = 0; c < {n16}; c += 16) {{
            __builtin_prefetch(pg + c + 64, 0, 0);
            __builtin_prefetch(pu + c + 64, 0, 0);
            F4 g0 = pk_dq4(pg + c +  0, ga, pwg + c +  0), u0 = pk_dq4(pu + c +  0, ua, pwu + c +  0);
            F4 g1 = pk_dq4(pg + c +  4, ga, pwg + c +  4), u1 = pk_dq4(pu + c +  4, ua, pwu + c +  4);
            F4 g2 = pk_dq4(pg + c +  8, ga, pwg + c +  8), u2 = pk_dq4(pu + c +  8, ua, pwu + c +  8);
            F4 g3 = pk_dq4(pg + c + 12, ga, pwg + c + 12), u3 = pk_dq4(pu + c + 12, ua, pwu + c + 12);
            F4 v0, v1, v2, v3;
            {act_batch}(g0, u0, g1, u1, g2, u2, g3, u3, &v0, &v1, &v2, &v3);
            *(F4 *)(vd + c +  0) = v0; *(F4 *)(vd + c +  4) = v1;
            *(F4 *)(vd + c +  8) = v2; *(F4 *)(vd + c + 12) = v3;
            F4 m01 = __builtin_elementwise_max(__builtin_elementwise_abs(v0), __builtin_elementwise_abs(v1));
            F4 m23 = __builtin_elementwise_max(__builtin_elementwise_abs(v2), __builtin_elementwise_abs(v3));
            mx = __builtin_elementwise_max(mx, __builtin_elementwise_max(m01, m23));
          }}
          for (int c = {n16}; c < {length}; c += 4) {{
            F4 v = {act_one}(pk_dq4(pg + c, ga, pwg + c), pk_dq4(pu + c, ua, pwu + c));
            *(F4 *)(vd + c) = v;
            mx = __builtin_elementwise_max(mx, __builtin_elementwise_abs(v));
          }}
        }}""")
    pad_tail = (f"__builtin_memset(dst + {kl}, 0, {kp - kl});" if kp > kl else "")
    q16_end = (kl // 16) * 16
    clean_row = (f"""
#if defined(__aarch64__)
        for (int _cl = 0; _cl < {kp}; _cl += 64) asm volatile("dc cvac, %0" :: "r"(dst + _cl) : "memory");
#endif""" if inline_clean else "")
    return f"""      {{
        F4 mx = zero;
{chr(10).join(seg_code)}
        float m = mx[0];
        if (mx[1] > m) m = mx[1];
        if (mx[2] > m) m = mx[2];
        if (mx[3] > m) m = mx[3];
        float sc = m / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
        hdr[{ti * rows} + row] = sc;
        const F4 inv = (F4)(1.0f / sc);
        signed char *dst = codes + {ao} + (long)row * {kp};
        const F4 *src = (const F4 *)vals;
#if defined(__aarch64__)
        for (int c = 0; c < {q16_end}; c += 16) {{
          const F4 *v = src + c / 4;
          const S16 packed = rk_pack16(v[0] * inv, v[1] * inv, v[2] * inv, v[3] * inv);
          __builtin_memcpy(dst + c, &packed, sizeof(packed));
        }}
        for (int c = {q16_end}; c < {kl}; c += 4) {{
          I4 q = rk_cvtns(src[c / 4] * inv);
          q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
          const U4V packed = __builtin_convertvector(q, U4V);
          *(unsigned *)(dst + c) = *(const unsigned *)&packed;
        }}
#else
        for (int c = 0; c < {kl}; c += 4) {{
          I4 q = rk_cvtns(src[c / 4] * inv);
          q = q > (I4)127 ? (I4)127 : q; q = q < (I4)-127 ? (I4)-127 : q;
          const U4V packed = __builtin_convertvector(q, U4V);
          *(unsigned *)(dst + c) = *(const unsigned *)&packed;
        }}
#endif
        {pad_tail}{clean_row}
      }}"""

  n_kt_threads = min(len(ktiles), 4)
  tile_blocks = []
  for ti, ((ko, kl, kp), ao) in enumerate(zip(ktiles, a_offs)):
    blk = _slice_body(ko, kl, kp, ao, ti)
    if split_ktiles:
      blk = f"      if (group == {ti % n_kt_threads})\n{blk}"
    tile_blocks.append(blk)
  return f"""{{
    typedef unsigned char U4V __attribute__((aligned(1), ext_vector_type(4)));
    const F4 zero = (F4)0;
    float vals[{max_kl}] __attribute__((aligned(16)));
    for (int row = ({lo}); row < ({hi}); row++) {{
      const float ga = gs[row], ua = us[row];
{chr(10).join(tile_blocks)}
    }}
  }}"""


def _loop_wide(rows: int, dep: int, k0: int, half: int, pw: int, blocked: bool, separate: bool,
               lo: str, hi: str, max_depth: int, dump: bool) -> str:
  """Wide form: the max over `[0, max_depth)` and the codes for `[k0, k0+dep)`.

  This is the only form whose per-row scale can match a quantiser that scans the whole activation
  row, which is what the reference's packed upload relies on. It writes `dep` codes starting at the
  group's own payload offset, so three groups share one pack per block.
  """
  return loop_batch4(rows, max_depth, 0, half, pw, blocked, separate, lo, hi, dump=False,
                     max_depth=None).replace(
      "for (int c = 0; c < " + str(max_depth) + "; c += 4) {\n          const F4 v = vals",
      "for (int c = 0; c < " + str(dep) + "; c += 4) {\n          const F4 v = vals")


def loop_dual(rows: int, k0: int, dep0: int, dep1: int, half: int, pw: int,
              blocked: bool, separate: bool, lo: str = "0", hi: str | None = None,
              dump: bool = False) -> str:
  """One pass over the activation, two contiguous down groups, two payloads.

  Contract, like `loop`: the C locals `hdr0`, `hdr1`, `codes0`, `codes1`, `gate`, `up`, `gs`, `us`,
  `gw`, `uw` must exist at the emission site, and `hdr1`/`codes1` belong to the SECOND payload
  (its own 64-aligned header, its own `dep1`-wide row stride), not an offset inside the first.

  The narrow block's down groups are disjoint and contiguous (`[k0,k0+dep0)` then `[k0+dep0, ..)`),
  so one scan takes both row maxima and writes both code arrays. Arithmetic is `loop_batch4`'s own:
  `ft_act4_batch` behind one range guard, lane-wise maxima, `rk_cvtns`, `max/127`. The fixture
  `check_pack_dual.py` requires both headers and every code byte to equal what the two single-group
  packs write.
  """
  if k0 % 4 or dep0 % 4 or dep1 % 4:
    raise ValueError("loop_dual needs k0, dep0, dep1 divisible by 4")
  hi = hi if hi is not None else str(rows)
  ucol = 0 if separate else half
  total = dep0 + dep1
  dv = ("if (PACK_VALS_DUMP) for (int i = 0; i < " + str(total) + "; i++) "
        "PACK_VALS_DUMP[(long)(r0 + lane) * " + str(total) + " + i] = vals[(long)lane * "
        + str(total) + " + i];") if dump else ""
  return f"""{{
    typedef unsigned char U4V __attribute__((aligned(1), ext_vector_type(4)));
    const int _main_end = {lo} + ((({hi}) - ({lo})) / 4) * 4;
    const F4 zero = (F4)0;
    float vals[{total} * 4] __attribute__((aligned(16)));
    for (int r0 = {lo}; r0 < _main_end; r0 += 4) {{
      F4 mx00 = zero, mx01 = zero, mx02 = zero, mx03 = zero;
      F4 mx10 = zero, mx11 = zero, mx12 = zero, mx13 = zero;
      for (int c = 0; c < {total}; c += 4) {{
        const int col = {k0} + c, colu = col + {ucol};
        if (col + 16 < {k0} + {total}) {{
          __builtin_prefetch((const void *)pk_plane(gate, r0, col + 16), 0, 3);
          __builtin_prefetch((const void *)pk_plane(up, r0, col + 16 + {ucol}), 0, 3);
        }}
        const F4 g0 = pk_dq4(pk_plane(gate, r0 + 0, col), gs[r0 + 0], gw + col);
        const F4 g1 = pk_dq4(pk_plane(gate, r0 + 1, col), gs[r0 + 1], gw + col);
        const F4 g2 = pk_dq4(pk_plane(gate, r0 + 2, col), gs[r0 + 2], gw + col);
        const F4 g3 = pk_dq4(pk_plane(gate, r0 + 3, col), gs[r0 + 3], gw + col);
        const F4 u0 = pk_dq4(pk_plane(up, r0 + 0, colu), us[r0 + 0], uw + colu);
        const F4 u1 = pk_dq4(pk_plane(up, r0 + 1, colu), us[r0 + 1], uw + colu);
        const F4 u2 = pk_dq4(pk_plane(up, r0 + 2, colu), us[r0 + 2], uw + colu);
        const F4 u3 = pk_dq4(pk_plane(up, r0 + 3, colu), us[r0 + 3], uw + colu);
        F4 v0, v1, v2, v3;
        ft_act4_batch(g0, u0, g1, u1, g2, u2, g3, u3, &v0, &v1, &v2, &v3);
        *(F4 *)(vals + 0 * {total} + c) = v0; *(F4 *)(vals + 1 * {total} + c) = v1;
        *(F4 *)(vals + 2 * {total} + c) = v2; *(F4 *)(vals + 3 * {total} + c) = v3;
        const F4 a0 = v0 >= zero ? v0 : zero - v0, a1 = v1 >= zero ? v1 : zero - v1;
        const F4 a2 = v2 >= zero ? v2 : zero - v2, a3 = v3 >= zero ? v3 : zero - v3;
        /* The group boundary is the same column for every lane, so one branch selects the maxima. */
        if (c < {dep0}) {{
          mx00 = a0 > mx00 ? a0 : mx00; mx01 = a1 > mx01 ? a1 : mx01;
          mx02 = a2 > mx02 ? a2 : mx02; mx03 = a3 > mx03 ? a3 : mx03;
        }} else {{
          mx10 = a0 > mx10 ? a0 : mx10; mx11 = a1 > mx11 ? a1 : mx11;
          mx12 = a2 > mx12 ? a2 : mx12; mx13 = a3 > mx13 ? a3 : mx13;
        }}
      }}
      F4 mxv0[4] = {{mx00, mx01, mx02, mx03}}, mxv1[4] = {{mx10, mx11, mx12, mx13}};
      for (int lane = 0; lane < 4; lane++) {{
        float m = mxv0[lane][0];
        for (int j = 1; j < 4; j++) if (mxv0[lane][j] > m) m = mxv0[lane][j];
        float sc = m / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
        hdr0[r0 + lane] = sc;
        const F4 inv = (F4)(1.0f / sc);
        signed char *dst = codes0 + (long)(r0 + lane) * {dep0};
        for (int c = 0; c < {dep0}; c += 4) {{
          const F4 v = *(const F4 *)(vals + (long)lane * {total} + c) * inv;
          I4 q = rk_cvtns(v);
          q = q > (I4)127 ? (I4)127 : q;
          q = q < (I4)-127 ? (I4)-127 : q;
          const U4V packed = __builtin_convertvector(q, U4V);
          *(unsigned *)(dst + c) = *(const unsigned *)&packed;
        }}
        m = mxv1[lane][0];
        for (int j = 1; j < 4; j++) if (mxv1[lane][j] > m) m = mxv1[lane][j];
        sc = m / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
        hdr1[r0 + lane] = sc;
        const F4 inv1 = (F4)(1.0f / sc);
        dst = codes1 + (long)(r0 + lane) * {dep1};
        for (int c = {dep0}; c < {total}; c += 4) {{
          const F4 v = *(const F4 *)(vals + (long)lane * {total} + c) * inv1;
          I4 q = rk_cvtns(v);
          q = q > (I4)127 ? (I4)127 : q;
          q = q < (I4)-127 ? (I4)-127 : q;
          const U4V packed = __builtin_convertvector(q, U4V);
          *(unsigned *)(dst + (c - {dep0})) = *(const unsigned *)&packed;
        }}
        {dv}
      }}
    }}
    for (int row = _main_end; row < ({hi}); row++) {{
      const float ga = gs[row], ua = us[row];
      float mx0 = 0.0f, mx1 = 0.0f;
      for (int c = 0; c < {total}; c += 4) {{
        const int col = {k0} + c, colu = col + {ucol};
        F4 v = ft_act4(pk_dq4(pk_plane(gate, row, col), ga, gw + col),
                       pk_dq4(pk_plane(up, row, colu), ua, uw + colu));
        *(F4 *)(vals + c) = v;
        for (int j = 0; j < 4; j++) {{
          float q = v[j] < 0 ? -v[j] : v[j];
          if (c + j < {dep0}) {{ if (q > mx0) mx0 = q; }} else {{ if (q > mx1) mx1 = q; }}
        }}
      }}
      float sc = mx0 / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
      hdr0[row] = sc;
      float inv = 1.0f / sc;
      signed char *dst = codes0 + (long)row * {dep0};
      for (int c = 0; c < {dep0}; c += 4) {{
        I4 q = rk_cvtns(*(const F4 *)(vals + c) * (F4)inv);
        q = q > (I4)127 ? (I4)127 : q;
        q = q < (I4)-127 ? (I4)-127 : q;
        const U4V packed = __builtin_convertvector(q, U4V);
        *(unsigned *)(dst + c) = *(const unsigned *)&packed;
      }}
      sc = mx1 / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
      hdr1[row] = sc;
      inv = 1.0f / sc;
      dst = codes1 + (long)row * {dep1};
      for (int c = {dep0}; c < {total}; c += 4) {{
        I4 q = rk_cvtns(*(const F4 *)(vals + c) * (F4)inv);
        q = q > (I4)127 ? (I4)127 : q;
        q = q < (I4)-127 ? (I4)-127 : q;
        const U4V packed = __builtin_convertvector(q, U4V);
        *(unsigned *)(dst + (c - {dep0})) = *(const unsigned *)&packed;
      }}
    }}
  }}"""
