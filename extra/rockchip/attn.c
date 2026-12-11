/* Causal GQA attention for the CPU host: 16 heads / 4 kv heads / 256 dim, fp16 KV cache.
 *
 * The cache is fp16 and stays fp16: the kernel converts inline in both passes. The earlier
 * `const float *` signature forced `kv.float()` in the graph, which converted the whole
 * (2,4,512,256) buffer -- 243.5 us per call at any key length (measured, spread 0.6%,
 * docs/rknpu/results/attn-port/bench.py) against 13.8 us of actual kernel savings. fp16->fp32 is
 * exact, so the arithmetic below is bitwise identical to the fp32-input version.
 *
 * The generated kernel this replaces costs 252 ms per block at B=1,T=128 -- 1.06 GFLOP/s against
 * the ~11 GFLOP/s these cores reach. This is a straightforward float4 implementation at 15.28
 * GFLOP/s, 17.54 ms per block, within 5.0e-06 of an fp64 reference.
 *
 * Interface note: the KV side is the *whole* cache buffer (2, B, KVH, CAP, D), not the symbolic
 * slice `cache[..., :start_pos+T, :]`. tinygrad cannot build a placeholder for a symbolic extent
 * ("no placeholder-like on symbolic shape"), and the cache buffer is concrete, so the kernel takes
 * the buffer plus `start_pos` as a runtime int and indexes by absolute position.
 *
 *   scores[j] = (q_i . k_j) * (1/sqrt(D))   for j <= pos+i        (causal, absolute positions)
 *   p         = softmax(scores)
 *   out_i     = sum_j p[j] * v_j
 *
 * -nostdlib, so exp comes from a polynomial exp2 (the same coefficients the reference uses).
 * Entry follows the CPU ABI: one packed argument buffer, entry the only non-static function.
 */
#include <stddef.h>
#if defined(__aarch64__)
#include <arm_neon.h>
static inline float rk_hsum_f16x8(float16x8_t v) {
  return vaddvq_f32(vaddq_f32(vcvt_f32_f16(vget_low_f16(v)), vcvt_f32_f16(vget_high_f16(v))));
}
#endif

typedef float F4 __attribute__((vector_size(16), aligned(1)));
typedef int   I4 __attribute__((vector_size(16), aligned(1)));
typedef __fp16 H4 __attribute__((vector_size(8), aligned(1)));
typedef __fp16 H8 __attribute__((vector_size(16), aligned(1)));   /* fp16 x8, used by the f16 arms */

#define EXP2_POLY(s) ((((((0.00015359208919107914f*(s)+0.0013392627006396651f)*(s) \
  +0.009618384763598442f)*(s)+0.055503472685813904f)*(s)+0.24022644758224487f)*(s) \
  +0.6931471824645996f)*(s)+1.0f)

static inline float exp2_scalar(float x) {
  float q = x < 0.0f ? x - 0.5f : x + 0.5f;
  int qi = (int)q;
  float s = x - (float)qi;
  union { float f; int i; } u;
  u.f = EXP2_POLY(s);
  u.i += qi * 0x800000;
  return u.f;
}

/* Four lanes of the scalar above: identical operations in the identical order, so it is bitwise. */
static inline F4 exp2_vec4(F4 x) {
  const F4 half = (F4){0.5f, 0.5f, 0.5f, 0.5f}, zero = (F4){0.0f, 0.0f, 0.0f, 0.0f};
  /* C has no vector ternary: a vector compare is an all-ones mask, so select bitwise. */
  const I4 m = (x < zero);
  F4 q = __builtin_bit_cast(F4, (__builtin_bit_cast(I4, x - half) & m) |
                                (__builtin_bit_cast(I4, x + half) & ~m));
  I4 qi = __builtin_convertvector(q, I4);
  F4 s = x - __builtin_convertvector(qi, F4);
  I4 bits = __builtin_bit_cast(I4, EXP2_POLY(s)) + qi * 0x800000;
  return __builtin_bit_cast(F4, bits);
}

#ifndef TOK
#define TOK 128
#endif
#ifndef CAP
#define CAP 512
#endif

#define H_ 16
#define KVH_ 4
#define D_ 256

static void attn_row(float *out, const float *q, const __fp16 *k, const __fp16 *v,
                     int i, int pos, int bh_q, int bh_kv);
/* Four-way split over heads through the in-process pool. Heads are independent: each writes its own
 * (bh_q, i, :) output rows and reads only the cache, so the partition is exact. The dispatcher is
 * reached through the `rk_ent` table `attn_native` prepends (see thread_split.py). */
static void rockchip_attn_part(void *args, int group);
static void rockchip_attn_group(void **ctx, int unused, int group);
void rockchip_attn(void *args) {
  void *ctx[1];
  ctx[0] = args;
#if RK_SPLIT
  if (RK_DISPATCH(rockchip_attn_group, ctx, 4) != 0)
#endif
    for (int g = 0; g < 4; g++) rockchip_attn_part(args, g);
}

static void rockchip_attn_group(void **ctx, int unused, int group) {
  (void)unused;
  rockchip_attn_part(ctx[0], group);
}

static void attn_row(float *out, const float *q, const __fp16 *k, const __fp16 *v,
                     int i, int pos, int bh_q, int bh_kv) {
  float scores[CAP];
  const int last = pos + i;                     /* absolute index of the last visible key */
  const float inv = 1.0f / 16.0f;               /* 1/sqrt(256) */
  const float *qi = q + ((size_t)bh_q * TOK + i) * D_;
  for (int j = 0; j <= last; j++) {
    const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    F4 acc = (F4){0, 0, 0, 0};
    for (int d = 0; d < D_; d += 4)
      acc = acc + *(const F4 *)(qi + d) * __builtin_convertvector(*(const H4 *)(kj + d), F4);
    scores[j] = (acc[0] + acc[1] + acc[2] + acc[3]) * inv;
  }
  float mx = scores[0];
  for (int j = 1; j <= last; j++) if (scores[j] > mx) mx = scores[j];
  const float log2e = 1.4426950216293335f;
  float sum = 0.0f;
  for (int j = 0; j <= last; j++) { scores[j] = exp2_scalar((scores[j] - mx) * log2e); sum += scores[j]; }
  const float inv_sum = 1.0f / sum;
  for (int j = 0; j <= last; j++) scores[j] *= inv_sum;
  /* Output is token-major: token i's whole row is H_*D_ contiguous, so the graph can reshape
   * (1,TOK,H*D) directly and no transpose kernel is scheduled. Each (head, token) row is still
   * D_ contiguous, so the PV tiling below is unchanged. Head-major cost one 262144-element permute
   * per layer (E_128_32_16_4: 22 calls, 2.32 ms of TinyLlama's 262 ms prefill ledger, and 22 calls
   * disappear from that ledger when this changed). */
  float *oi = out + ((size_t)i * H_ + bh_q) * D_;
  /* PV: tile the output row into 16-lane groups held in registers, then walk the keys. The old nest
   * was `for j { for d: out[d] += p[j]*v[j][d] }`, which loads and stores the whole output row on
   * every key -- 64 keys x D floats of read plus the same of write per (head, query). Interchanging
   * the loops keeps, for each output lane, exactly the same ascending j sequence of
   * `acc + p[j]*v[j][d]`, so the result is bit-identical (gated by
   * docs/rknpu/results/attn-port/check_tile.py), and the row is touched once while v is re-read per
   * 16-lane group. Measured worth is small (3-5% of the kernel) because the output row was already
   * L1-resident: the traffic removed was not the limit, so do not read this as a memory-bound fix. */
  for (int d0 = 0; d0 < D_; d0 += 16) {
    F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0}, a2 = (F4){0, 0, 0, 0}, a3 = (F4){0, 0, 0, 0};
    for (int j = 0; j <= last; j++) {
      const float p = scores[j];
      const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
      const F4 pv = (F4){p, p, p, p};
      a0 = a0 + pv * __builtin_convertvector(*(const H4 *)(vj),      F4);
      a1 = a1 + pv * __builtin_convertvector(*(const H4 *)(vj + 4),  F4);
      a2 = a2 + pv * __builtin_convertvector(*(const H4 *)(vj + 8),  F4);
      a3 = a3 + pv * __builtin_convertvector(*(const H4 *)(vj + 12), F4);
    }
    *(F4 *)(oi + d0)      = a0;
    *(F4 *)(oi + d0 + 4)  = a1;
    *(F4 *)(oi + d0 + 8)  = a2;
    *(F4 *)(oi + d0 + 12) = a3;
  }
}


/* One K/V read per KV head, shared by every query head in its group. `attn_row` read the visible K
 * and V slice once per query head, and 8 of TinyLlama's 32 query heads share a KV head, so the same
 * 19 KB slice was fetched 8 times. Pinning K/V to one row (so the reads stay in L1) measured the
 * serial kernel 215.5 -> 92.2 us, i.e. the reads were 57% of it. Each head's own arithmetic is
 * untouched: the dot runs over the same d order, max/exp/sum ascend over the same j range and the PV
 * accumulation ascends over j per lane, so the result is bitwise (attn-port/check_tile.py).
 * `MAXG` is H_/KVH_, a compile-time constant: 8 for TinyLlama's 32/4, 2 for 16/8, 1 for MHA. */
#define MAXG (H_ / KVH_)
static void attn_headgroup(float *out, const float *q, const __fp16 *k, const __fp16 *v,
                           int i, int pos, int h0, int nh, int bh_kv) {
  float sc[MAXG][CAP];
  const int last = pos + i;
  const float inv = 1.0f / 16.0f;
#if RK_F16D_HOIST && !RK_SKIPQKD && !RK_SKIPSMD && defined(__aarch64__)
  /* GQA-hoisted pre-scaled FP16 NEON decode attention: loads each K and V row ONCE per KV head
     across all `nh` query heads (up to 8), using native `vfmaq_f16` (8 half lanes/cycle). */
  if (D_ % 8 == 0 && nh >= 1 && nh <= 8) {
    float16_t qh[MAXG][D_];
    const float32x4_t vinv_q = vdupq_n_f32(inv);
    for (int t = 0; t < nh; t++) {
      const float *qt = q + ((size_t)(h0 + t) * TOK + i) * D_;
      for (int d = 0; d < D_; d += 4)
        vst1_f16(qh[t] + d, vcvt_f16_f32(vmulq_f32(vld1q_f32(qt + d), vinv_q)));
    }
    for (int j = 0; j <= last; j++) {
      const float16_t *kj = (const float16_t *)(k + ((size_t)bh_kv * CAP + j) * D_);
      float16x8_t acc[8];
      for (int t = 0; t < nh; t++) acc[t] = vdupq_n_f16(0);
      for (int d = 0; d < D_; d += 8) {
        const float16x8_t kv = vld1q_f16(kj + d);
        for (int t = 0; t < nh; t++) acc[t] = vfmaq_f16(acc[t], vld1q_f16(qh[t] + d), kv);
      }
      for (int t = 0; t < nh; t++) sc[t][j] = rk_hsum_f16x8(acc[t]);
    }
    const float log2e = 1.4426950216293335f;
    const F4 vlog2e = (F4){log2e, log2e, log2e, log2e};
    float16_t p16[MAXG][CAP];
    for (int t = 0; t < nh; t++) {
      float *s = sc[t];
      float32x4_t vmx = vdupq_n_f32(s[0]);
      int j = 0;
      for (; j + 3 <= last; j += 4) vmx = vmaxq_f32(vmx, vld1q_f32(s + j));
      float mx = vmaxvq_f32(vmx);
      for (; j <= last; j++) if (s[j] > mx) mx = s[j];
      const F4 fmx = (F4){mx, mx, mx, mx};
      float32x4_t vsum = vdupq_n_f32(0.0f);
      j = 0;
      for (; j + 3 <= last; j += 4) {
        F4 e = exp2_vec4((*(const F4 *)(s + j) - fmx) * vlog2e);
        *(F4 *)(s + j) = e;
        vsum = vaddq_f32(vsum, (float32x4_t)e);
      }
      float sum = vaddvq_f32(vsum);
      for (; j <= last; j++) { s[j] = exp2_scalar((s[j] - mx) * log2e); sum += s[j]; }
      const float inv_sum = 1.0f / sum;
      const float32x4_t vinv = vdupq_n_f32(inv_sum);
      j = 0;
      for (; j + 3 <= last; j += 4)
        vst1_f16(p16[t] + j, vcvt_f16_f32(vmulq_f32(vld1q_f32(s + j), vinv)));
      for (; j <= last; j++) p16[t][j] = (float16_t)(s[j] * inv_sum);
    }
    if (nh <= 4 && D_ % 16 == 0) {
      for (int d0 = 0; d0 < D_; d0 += 16) {
        float16x8_t b0[4], b1[4];
        for (int t = 0; t < nh; t++) { b0[t] = vdupq_n_f16(0); b1[t] = vdupq_n_f16(0); }
        for (int j = 0; j <= last; j++) {
          const float16_t *vj = (const float16_t *)(v + ((size_t)bh_kv * CAP + j) * D_ + d0);
          const float16x8_t vv0 = vld1q_f16(vj), vv1 = vld1q_f16(vj + 8);
          for (int t = 0; t < nh; t++) {
            const float16x8_t pv = vdupq_n_f16(p16[t][j]);
            b0[t] = vfmaq_f16(b0[t], pv, vv0);
            b1[t] = vfmaq_f16(b1[t], pv, vv1);
          }
        }
        for (int t = 0; t < nh; t++) {
          float *oi = out + ((size_t)i * H_ + (h0 + t)) * D_ + d0;
          vst1q_f32(oi +  0, vcvt_f32_f16(vget_low_f16(b0[t])));
          vst1q_f32(oi +  4, vcvt_f32_f16(vget_high_f16(b0[t])));
          vst1q_f32(oi +  8, vcvt_f32_f16(vget_low_f16(b1[t])));
          vst1q_f32(oi + 12, vcvt_f32_f16(vget_high_f16(b1[t])));
        }
      }
    } else {
      for (int d0 = 0; d0 < D_; d0 += 8) {
        float16x8_t b[8];
        for (int t = 0; t < nh; t++) b[t] = vdupq_n_f16(0);
        for (int j = 0; j <= last; j++) {
          const float16_t *vj = (const float16_t *)(v + ((size_t)bh_kv * CAP + j) * D_ + d0);
          const float16x8_t vv = vld1q_f16(vj);
          for (int t = 0; t < nh; t++) b[t] = vfmaq_f16(b[t], vdupq_n_f16(p16[t][j]), vv);
        }
        for (int t = 0; t < nh; t++) {
          float *oi = out + ((size_t)i * H_ + (h0 + t)) * D_ + d0;
          vst1q_f32(oi + 0, vcvt_f32_f16(vget_low_f16(b[t])));
          vst1q_f32(oi + 4, vcvt_f32_f16(vget_high_f16(b[t])));
        }
      }
    }
    return;
  }
#endif
#if RK_SKIPQKD
  for (int t = 0; t < nh; t++) for (int j = 0; j <= last; j++) sc[t][j] = 0.0f;  /* attribution */
#else
#if RK_F16D
  if (nh == 8 && D_ % 8 == 0) {
    /* fp16 H8 QK for the 8:1 / dim-64 geometry (tinyllama): q rounded once per call, then each key's dot
       runs in 8 half lanes instead of 4 fp32 lanes with a widen per vector. NUMERICS-CHANGING - ppl gate. */
    __fp16 qh[8][D_];
    for (int t = 0; t < 8; t++) {
      const float *qt = q + ((size_t)(h0 + t) * TOK + i) * D_;
      for (int d = 0; d < D_; d++) qh[t][d] = (__fp16)qt[d];
    }
    for (int j = 0; j <= last; j++) {
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      for (int t = 0; t < 8; t++) {
        H8 acc = (H8){0,0,0,0,0,0,0,0};
        for (int d = 0; d < D_; d += 8) acc = acc + *(const H8 *)(qh[t] + d) * *(const H8 *)(kj + d);
        float ssum = 0.0f;
        for (int l = 0; l < 8; l++) ssum += (float)acc[l];
        sc[t][j] = ssum * inv;
      }
    }
  } else
#endif
  if (nh == 2) {
    /* Two query heads share this KV head, so the K row is loaded and widened once per key and fed to
       both accumulators. Each head keeps its own ascending-d sum, so this is bitwise (bench_attn_hoist:
       0 of 2048 lanes, 71.7 -> 63.4 us at TOK=1). */
    for (int j = 0; j <= last; j++) {
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      const float *q0 = q + ((size_t)(h0 + 0) * TOK + i) * D_;
      const float *q1 = q + ((size_t)(h0 + 1) * TOK + i) * D_;
      F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4) {
        const F4 kv = __builtin_convertvector(*(const H4 *)(kj + d), F4);
        a0 = a0 + *(const F4 *)(q0 + d) * kv;
        a1 = a1 + *(const F4 *)(q1 + d) * kv;
      }
      sc[0][j] = (a0[0] + a0[1] + a0[2] + a0[3]) * inv;
      sc[1][j] = (a1[0] + a1[1] + a1[2] + a1[3]) * inv;
    }
  } else if (MAXG >= 4 && nh == 4) {
    /* four query heads per KV head (gemma4): one K load and one widen per key, four accumulators.
       Bitwise - bench_attn_hoist_nh.py, 0 of 4096 lanes, 1.23x at (16,4,256). */
    for (int j = 0; j <= last; j++) {
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      const float *q0 = q + ((size_t)(h0 + 0) * TOK + i) * D_;
      const float *q1 = q + ((size_t)(h0 + 1) * TOK + i) * D_;
      const float *q2 = q + ((size_t)(h0 + 2) * TOK + i) * D_;
      const float *q3 = q + ((size_t)(h0 + 3) * TOK + i) * D_;
      F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0}, a2 = (F4){0, 0, 0, 0}, a3 = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4) {
        const F4 kv = __builtin_convertvector(*(const H4 *)(kj + d), F4);
        a0 = a0 + *(const F4 *)(q0 + d) * kv;
        a1 = a1 + *(const F4 *)(q1 + d) * kv;
        a2 = a2 + *(const F4 *)(q2 + d) * kv;
        a3 = a3 + *(const F4 *)(q3 + d) * kv;
      }
      sc[0][j] = (a0[0] + a0[1] + a0[2] + a0[3]) * inv;
      sc[1][j] = (a1[0] + a1[1] + a1[2] + a1[3]) * inv;
      sc[2][j] = (a2[0] + a2[1] + a2[2] + a2[3]) * inv;
      sc[3][j] = (a3[0] + a3[1] + a3[2] + a3[3]) * inv;
    }
  } else if (MAXG >= 8 && nh == 8) {
    /* eight query heads per KV head (tinyllama: 32/4, the 4-way pool split gives nh=8): one K load and
       one widen per key feeding eight accumulators, where the generic branch re-widens the same K row
       once per head. Each head keeps its own ascending-d F4 sum, so this is bitwise with the generic
       path - the property bench_attn_hoist measured for nh == 2 and nh == 4. The fp16 variant (F16D)
       is measured slower here (+1.27 ms), so this is fp32. */
    for (int j = 0; j <= last; j++) {
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      const float *q0 = q + ((size_t)(h0 + 0) * TOK + i) * D_;
      const float *q1 = q + ((size_t)(h0 + 1) * TOK + i) * D_;
      const float *q2 = q + ((size_t)(h0 + 2) * TOK + i) * D_;
      const float *q3 = q + ((size_t)(h0 + 3) * TOK + i) * D_;
      const float *q4 = q + ((size_t)(h0 + 4) * TOK + i) * D_;
      const float *q5 = q + ((size_t)(h0 + 5) * TOK + i) * D_;
      const float *q6 = q + ((size_t)(h0 + 6) * TOK + i) * D_;
      const float *q7 = q + ((size_t)(h0 + 7) * TOK + i) * D_;
      F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0}, a2 = (F4){0, 0, 0, 0}, a3 = (F4){0, 0, 0, 0}, a4 = (F4){0, 0, 0, 0}, a5 = (F4){0, 0, 0, 0}, a6 = (F4){0, 0, 0, 0}, a7 = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4) {
        const F4 kv = __builtin_convertvector(*(const H4 *)(kj + d), F4);
        a0 = a0 + *(const F4 *)(q0 + d) * kv;
        a1 = a1 + *(const F4 *)(q1 + d) * kv;
        a2 = a2 + *(const F4 *)(q2 + d) * kv;
        a3 = a3 + *(const F4 *)(q3 + d) * kv;
        a4 = a4 + *(const F4 *)(q4 + d) * kv;
        a5 = a5 + *(const F4 *)(q5 + d) * kv;
        a6 = a6 + *(const F4 *)(q6 + d) * kv;
        a7 = a7 + *(const F4 *)(q7 + d) * kv;
      }
      sc[0][j] = (a0[0] + a0[1] + a0[2] + a0[3]) * inv;
      sc[1][j] = (a1[0] + a1[1] + a1[2] + a1[3]) * inv;
      sc[2][j] = (a2[0] + a2[1] + a2[2] + a2[3]) * inv;
      sc[3][j] = (a3[0] + a3[1] + a3[2] + a3[3]) * inv;
      sc[4][j] = (a4[0] + a4[1] + a4[2] + a4[3]) * inv;
      sc[5][j] = (a5[0] + a5[1] + a5[2] + a5[3]) * inv;
      sc[6][j] = (a6[0] + a6[1] + a6[2] + a6[3]) * inv;
      sc[7][j] = (a7[0] + a7[1] + a7[2] + a7[3]) * inv;
    }
  } else if (MAXG >= 3 && nh == 3) {
    /* three query heads per KV head (qwen2-05b: 14 heads / 2 KV heads, pool groups of 3): one K load
       and one widen per key feeding three accumulators, where the generic branch below re-widens the
       same K row once per head. Each head keeps its own ascending-d F4 sum, so this is bitwise with
       the generic path - the same property bench_attn_hoist measured for nh == 2 and nh == 4. */
    for (int j = 0; j <= last; j++) {
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      const float *q0 = q + ((size_t)(h0 + 0) * TOK + i) * D_;
      const float *q1 = q + ((size_t)(h0 + 1) * TOK + i) * D_;
      const float *q2 = q + ((size_t)(h0 + 2) * TOK + i) * D_;
      F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0}, a2 = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4) {
        const F4 kv = __builtin_convertvector(*(const H4 *)(kj + d), F4);
        a0 = a0 + *(const F4 *)(q0 + d) * kv;
        a1 = a1 + *(const F4 *)(q1 + d) * kv;
        a2 = a2 + *(const F4 *)(q2 + d) * kv;
      }
      sc[0][j] = (a0[0] + a0[1] + a0[2] + a0[3]) * inv;
      sc[1][j] = (a1[0] + a1[1] + a1[2] + a1[3]) * inv;
      sc[2][j] = (a2[0] + a2[1] + a2[2] + a2[3]) * inv;
    }
  } else {
    for (int j = 0; j <= last; j++) {
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      for (int t = 0; t < nh; t++) {
        const float *qi = q + ((size_t)(h0 + t) * TOK + i) * D_;
        F4 acc = (F4){0, 0, 0, 0};
        for (int d = 0; d < D_; d += 4)
          acc = acc + *(const F4 *)(qi + d) * __builtin_convertvector(*(const H4 *)(kj + d), F4);
        sc[t][j] = (acc[0] + acc[1] + acc[2] + acc[3]) * inv;
      }
    }
  }
#endif
  const float log2e = 1.4426950216293335f;
  for (int t = 0; t < nh; t++) {
    float *s = sc[t];
#if !RK_SKIPSMD
    float mx = s[0];
    for (int j = 1; j <= last; j++) if (s[j] > mx) mx = s[j];
    float sum = 0.0f;
#if RK_SOFTMAXV
    /* Lane-for-lane the same exp2 (same polynomial, same rounding, same specials); the sum still runs
       ascending over j, so the result stays bitwise. Only the exp pass is four-wide. */
    {
      const F4 vmx = (F4){mx, mx, mx, mx}, vlog2e = (F4){log2e, log2e, log2e, log2e};
      int j = 0;
      for (; j + 3 <= last; j += 4) *(F4 *)(s + j) = exp2_vec4((*(const F4 *)(s + j) - vmx) * vlog2e);
      for (; j <= last; j++) s[j] = exp2_scalar((s[j] - mx) * log2e);
      for (int k = 0; k <= last; k++) sum += s[k];
    }
#else
    for (int j = 0; j <= last; j++) { s[j] = exp2_scalar((s[j] - mx) * log2e); sum += s[j]; }
#endif
    const float inv_sum = 1.0f / sum;
    for (int j = 0; j <= last; j++) s[j] *= inv_sum;
#else
    (void)log2e;
#endif
  }
#if RK_F16 && RK_VHOIST2
  if (nh == 2) {
    /* Two query heads share this KV head: load each V vector ONCE per key and feed both heads'
       accumulators, instead of walking the keys twice. Same per-head accumulations in the same j
       order, so it is bitwise against the per-head PV_NEW. */
    for (int d0 = 0; d0 < D_; d0 += 16) {
      H8 b0[2], b1[2];
      for (int t = 0; t < 2; t++) { b0[t] = (H8){0,0,0,0,0,0,0,0}; b1[t] = (H8){0,0,0,0,0,0,0,0}; }
      for (int j = 0; j <= last; j++) {
        const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
        const H8 v0 = *(const H8 *)(vj), v1 = *(const H8 *)(vj + 8);
        for (int t = 0; t < 2; t++) {
          const __fp16 p16 = (__fp16)sc[t][j];
          const H8 pv = (H8){p16, p16, p16, p16, p16, p16, p16, p16};
          b0[t] = b0[t] + pv * v0;
          b1[t] = b1[t] + pv * v1;
        }
      }
      for (int t = 0; t < 2; t++) {
        float *oi = out + ((size_t)i * H_ + (h0 + t)) * D_ + d0;
        *(F4 *)(oi)     = (F4){b0[t][0], b0[t][1], b0[t][2], b0[t][3]};
        *(F4 *)(oi + 4) = (F4){b0[t][4], b0[t][5], b0[t][6], b0[t][7]};
        *(F4 *)(oi + 8) = (F4){b1[t][0], b1[t][1], b1[t][2], b1[t][3]};
        *(F4 *)(oi + 12)= (F4){b1[t][4], b1[t][5], b1[t][6], b1[t][7]};
      }
    }
  } else
#endif
#if RK_VHOIST
  if (nh == 8) {
    /* V hoisted across the eight query heads: one V load per key for all eight instead of eight
       passes. K/marginal reads were L1-hot (M388) but V is 512 KB/layer for tinyllama, so the
       eight passes stream it from L2/L3. d0 steps 4 here so the eight accumulators fit registers;
       per head the j order is unchanged, so this is bitwise against the per-t loop. */
    for (int d0 = 0; d0 < D_; d0 += 4) {
      F4 b[8];
      for (int t = 0; t < 8; t++) b[t] = (F4){0, 0, 0, 0};
      for (int j = 0; j <= last; j++) {
        const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
        const F4 vv = __builtin_convertvector(*(const H4 *)(vj), F4);
        for (int t = 0; t < 8; t++) { const float p = sc[t][j]; b[t] = b[t] + (F4){p, p, p, p} * vv; }
      }
      for (int t = 0; t < 8; t++)
        *(F4 *)(out + ((size_t)i * H_ + (h0 + t)) * D_ + d0) = b[t];
    }
  } else
#endif
  {
#if RK_F16PV
#if RK_F16PV4
    if (D_ == 64 && H_ == 16 && KVH_ == 2 && nh == 4) {
      /* Four-head PV hoist for the one 16/2/64 geometry in the fleet (MiniCPM4-0.5B). One V load
         per key per 16 lanes feeds all four heads; each head keeps its own accumulator and still
         sums j ascending with the same p*v product, so it is bitwise against the per-head loop.
         Measured 12.7 -> 12.0 us/call (pool dispatch wall, 5 rounds x 200 calls, pos=128); the
         reads were L1-hot, which is why this is small - it removes 3 of 4 loads, not bandwidth. */
      for (int d0 = 0; d0 < D_; d0 += 16) {
        H8 b0[4], b1[4];
        for (int t = 0; t < 4; t++) { b0[t] = (H8){0,0,0,0,0,0,0,0}; b1[t] = (H8){0,0,0,0,0,0,0,0}; }
        for (int j = 0; j <= last; j++) {
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const H8 v0 = *(const H8 *)(vj), v1 = *(const H8 *)(vj + 8);
          for (int t = 0; t < 4; t++) {
            const __fp16 p16 = (__fp16)sc[t][j];
            const H8 pv = (H8){p16, p16, p16, p16, p16, p16, p16, p16};
            b0[t] = b0[t] + pv * v0;
            b1[t] = b1[t] + pv * v1;
          }
        }
        for (int t = 0; t < 4; t++) {
          float *oi = out + ((size_t)i * H_ + (h0 + t)) * D_ + d0;
          *(F4 *)(oi)      = (F4){b0[t][0], b0[t][1], b0[t][2], b0[t][3]};
          *(F4 *)(oi + 4)  = (F4){b0[t][4], b0[t][5], b0[t][6], b0[t][7]};
          *(F4 *)(oi + 8)  = (F4){b1[t][0], b1[t][1], b1[t][2], b1[t][3]};
          *(F4 *)(oi + 12) = (F4){b1[t][4], b1[t][5], b1[t][6], b1[t][7]};
        }
      }
    } else
#endif
    if (D_ % 8 == 0 && nh <= 4) {   /* qwen2-05b's 3/4-head groups only; nh<=8 was a silent change to tinyllama */
      /* fp16 PV for the fp32-head geometries (qwen2-05b's 7:1 / dim-64 parts get nh=3 or 4): one H8 load and
         one half-precision FMA per key per 8 lanes, instead of four H4 loads, four widens and four fp32 FMAs per
         16 lanes. NUMERICS-CHANGING - the accumulation runs in fp16; gate with ppl_gate, not parity. */
      for (int t = 0; t < nh; t++) {
        float *s = sc[t];
        float *oi = out + ((size_t)i * H_ + (h0 + t)) * D_;
        for (int d0 = 0; d0 < D_; d0 += 8) {
          H8 b = (H8){0,0,0,0,0,0,0,0};
          for (int j = 0; j <= last; j++) {
            const __fp16 p16 = (__fp16)s[j];
            const H8 pv = (H8){p16, p16, p16, p16, p16, p16, p16, p16};
            b = b + pv * *(const H8 *)(v + ((size_t)bh_kv * CAP + j) * D_ + d0);
          }
          *(F4 *)(oi + d0)     = (F4){b[0], b[1], b[2], b[3]};
          *(F4 *)(oi + d0 + 4) = (F4){b[4], b[5], b[6], b[7]};
        }
      }
    } else
#endif
#if RK_PVHOISTD
    if (nh == 4) {
      /* decode PV hoisted across the four heads that share this KV head: one V load and one widen per
         key per 4-lane block instead of four. Each head sums j ascending, so it is bitwise. */
      for (int d0 = 0; d0 < D_; d0 += 4) {
        F4 a0 = (F4){0,0,0,0}, a1 = (F4){0,0,0,0}, a2 = (F4){0,0,0,0}, a3 = (F4){0,0,0,0};
        for (int j = 0; j <= last; j++) {
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const F4 vv = __builtin_convertvector(*(const H4 *)(vj), F4);
          const float p0 = sc[0][j], p1 = sc[1][j], p2 = sc[2][j], p3 = sc[3][j];
          a0 = a0 + (F4){p0, p0, p0, p0} * vv;
          a1 = a1 + (F4){p1, p1, p1, p1} * vv;
          a2 = a2 + (F4){p2, p2, p2, p2} * vv;
          a3 = a3 + (F4){p3, p3, p3, p3} * vv;
        }
        *(F4 *)(out + ((size_t)i * H_ + (h0 + 0)) * D_ + d0) = a0;
        *(F4 *)(out + ((size_t)i * H_ + (h0 + 1)) * D_ + d0) = a1;
        *(F4 *)(out + ((size_t)i * H_ + (h0 + 2)) * D_ + d0) = a2;
        *(F4 *)(out + ((size_t)i * H_ + (h0 + 3)) * D_ + d0) = a3;
      }
    } else
#endif
    for (int t = 0; t < nh; t++) {
      float *s = sc[t];
      float *oi = out + ((size_t)i * H_ + (h0 + t)) * D_;
      for (int d0 = 0; d0 < D_; d0 += 16) {
        F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0}, a2 = (F4){0, 0, 0, 0}, a3 = (F4){0, 0, 0, 0};
        for (int j = 0; j <= last; j++) {
          const float p = s[j];
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const F4 pv = (F4){p, p, p, p};
          a0 = a0 + pv * __builtin_convertvector(*(const H4 *)(vj),      F4);
          a1 = a1 + pv * __builtin_convertvector(*(const H4 *)(vj + 4),  F4);
          a2 = a2 + pv * __builtin_convertvector(*(const H4 *)(vj + 8),  F4);
          a3 = a3 + pv * __builtin_convertvector(*(const H4 *)(vj + 12), F4);
        }
        *(F4 *)(oi + d0)      = a0;
        *(F4 *)(oi + d0 + 4)  = a1;
        *(F4 *)(oi + d0 + 8)  = a2;
        *(F4 *)(oi + d0 + 12) = a3;
      }
    }
  }
}

static void attn_headgroup8(float *out, const float *q, const __fp16 *k, const __fp16 *v,
                             int i, int pos, int h0, int nh, int bh_kv) {
  float sc[MAXG][8][CAP];
#if RK_QK16
  /* Numerics-changing: q is rounded to fp16 once per call and the QK dot accumulates in fp16 H8
     lanes, which halves the register traffic of the fp32 form. The softmax and PV stay fp32. Gate is
     `ppl_gate` + ids, not bitwise (mistake.md M408). */
  /* Per-CALL, not static: `rockchip_attn_part` runs on four pool threads and a function-static
     scratch buffer is shared by all of them (measured: segfault on the first prefill). 32-64 KB
     beside `sc`'s 64 KB is well inside the pool's stacks. */
  __fp16 qh[MAXG][8][CAP];
  for (int t = 0; t < nh; t++)
    for (int qi = 0; qi < 8; qi++)
      for (int d = 0; d < D_; d++) qh[t][qi][d] = (__fp16)q[((size_t)(h0 + t) * TOK + (i + qi)) * D_ + d];
#endif
  const float inv = 1.0f / 16.0f;
  const int lastmax = pos + i + 7;
#if RK_PV16 && defined(__aarch64__)
  float16_t sc16[MAXG][CAP][8];
#endif
#if RK_PVFLASH
  /* Online-softmax (flash) form: one pass over the keys, no score row. Numerics-changing (the
     running rescale changes the summation order), so the gate is relative-RMS logits <= 0.01, never
     a digest. `acc` is 8 KB of stack per head-block; `exp2_scalar` is the file's own 2^x. */
  {
    const float log2e = 1.4426950216293335f;
    for (int t = 0; t < nh; t++) {
      float m[8], l[8], acc[8][D_];
      for (int qi = 0; qi < 8; qi++) {
        m[qi] = -1e30f; l[qi] = 0.0f;
        for (int d = 0; d < D_; d++) acc[qi][d] = 0.0f;
      }
      for (int j = 0; j <= lastmax; j++) {
        const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
        const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_;
        for (int qi = 0; qi < 8; qi++) {
          if (j > pos + i + qi) continue;
          const float *qrow = q + ((size_t)(h0 + t) * TOK + (i + qi)) * D_;
          F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0};
          for (int d = 0; d < D_; d += 8) {
            a0 = a0 + *(const F4 *)(qrow + d) * __builtin_convertvector(*(const H4 *)(kj + d), F4);
            a1 = a1 + *(const F4 *)(qrow + d + 4) * __builtin_convertvector(*(const H4 *)(kj + d + 4), F4);
          }
          const float s = (a0[0] + a0[1] + a0[2] + a0[3] + a1[0] + a1[1] + a1[2] + a1[3]) * inv;
          float *ac = acc[qi];
          if (s > m[qi]) {
            /* on the first key m is -1e30, exp2(-inf * log2e) is 0, so the accumulator clears */
            const float sc_ = exp2_scalar((m[qi] - s) * log2e);
            for (int d = 0; d < D_; d += 4) *(F4 *)(ac + d) = *(const F4 *)(ac + d) * (F4){sc_, sc_, sc_, sc_};
            l[qi] *= sc_; m[qi] = s;
          }
          const float pr = exp2_scalar((s - m[qi]) * log2e);
          l[qi] += pr;
          const F4 pv = (F4){pr, pr, pr, pr};
          for (int d = 0; d < D_; d += 4)
            *(F4 *)(ac + d) = *(const F4 *)(ac + d) + pv * __builtin_convertvector(*(const H4 *)(vj + d), F4);
        }
      }
      for (int qi = 0; qi < 8; qi++) {
        const float r = 1.0f / l[qi];
        float *oi = out + ((size_t)(i + qi) * H_ + (h0 + t)) * D_;
        for (int d = 0; d < D_; d += 4) *(F4 *)(oi + d) = *(const F4 *)(acc[qi] + d) * (F4){r, r, r, r};
      }
    }
    return;
  }
#endif
#if RK_SKIPQK8
  /* attribution only: leave the score row zero, so QK contributes nothing */
  for (int t = 0; t < nh; t++) for (int qi = 0; qi < 8; qi++) for (int j = 0; j <= lastmax; j++) sc[t][qi][j] = 0.0f;
#elif RK_QK44
  /* Four queries x four keys per block, fully unrolled so all 16 accumulators live in registers.
     Per d step that is 4 q loads + 4 k loads for 16 FMAs (1.5 ops/FMA against 2.1), and each q
     vector is re-read 4x fewer times. Every accumulator still sums d ascending with the same four
     lane partials, so the result is bitwise; keys past `lastmax` fall to the scalar tail. */
  for (int t = 0; t < nh; t++) {
    for (int qi0 = 0; qi0 < 8; qi0 += 4) {
      const float *q0 = q + ((size_t)(h0 + t) * TOK + (i + qi0 + 0)) * D_;
      const float *q1 = q + ((size_t)(h0 + t) * TOK + (i + qi0 + 1)) * D_;
      const float *q2 = q + ((size_t)(h0 + t) * TOK + (i + qi0 + 2)) * D_;
      const float *q3 = q + ((size_t)(h0 + t) * TOK + (i + qi0 + 3)) * D_;
      int j = 0;
      for (; j + 3 <= lastmax; j += 4) {
        const __fp16 *kj0 = k + ((size_t)bh_kv * CAP + (j + 0)) * D_;
        const __fp16 *kj1 = k + ((size_t)bh_kv * CAP + (j + 1)) * D_;
        const __fp16 *kj2 = k + ((size_t)bh_kv * CAP + (j + 2)) * D_;
        const __fp16 *kj3 = k + ((size_t)bh_kv * CAP + (j + 3)) * D_;
        F4 a00 = (F4){0,0,0,0}, a01 = (F4){0,0,0,0}, a02 = (F4){0,0,0,0}, a03 = (F4){0,0,0,0}, a10 = (F4){0,0,0,0}, a11 = (F4){0,0,0,0}, a12 = (F4){0,0,0,0}, a13 = (F4){0,0,0,0}, a20 = (F4){0,0,0,0}, a21 = (F4){0,0,0,0}, a22 = (F4){0,0,0,0}, a23 = (F4){0,0,0,0}, a30 = (F4){0,0,0,0}, a31 = (F4){0,0,0,0}, a32 = (F4){0,0,0,0}, a33 = (F4){0,0,0,0};
        for (int d = 0; d < D_; d += 4) {
          const F4 qv0 = *(const F4 *)(q0 + d);
          const F4 qv1 = *(const F4 *)(q1 + d);
          const F4 qv2 = *(const F4 *)(q2 + d);
          const F4 qv3 = *(const F4 *)(q3 + d);
          const F4 kv0 = __builtin_convertvector(*(const H4 *)(kj0 + d), F4);
          const F4 kv1 = __builtin_convertvector(*(const H4 *)(kj1 + d), F4);
          const F4 kv2 = __builtin_convertvector(*(const H4 *)(kj2 + d), F4);
          const F4 kv3 = __builtin_convertvector(*(const H4 *)(kj3 + d), F4);
            a00 = a00 + qv0 * kv0;
            a01 = a01 + qv0 * kv1;
            a02 = a02 + qv0 * kv2;
            a03 = a03 + qv0 * kv3;
            a10 = a10 + qv1 * kv0;
            a11 = a11 + qv1 * kv1;
            a12 = a12 + qv1 * kv2;
            a13 = a13 + qv1 * kv3;
            a20 = a20 + qv2 * kv0;
            a21 = a21 + qv2 * kv1;
            a22 = a22 + qv2 * kv2;
            a23 = a23 + qv2 * kv3;
            a30 = a30 + qv3 * kv0;
            a31 = a31 + qv3 * kv1;
            a32 = a32 + qv3 * kv2;
            a33 = a33 + qv3 * kv3;
        }
          sc[t][qi0 + 0][j + 0] = (a00[0] + a00[1] + a00[2] + a00[3]) * inv;
          sc[t][qi0 + 0][j + 1] = (a01[0] + a01[1] + a01[2] + a01[3]) * inv;
          sc[t][qi0 + 0][j + 2] = (a02[0] + a02[1] + a02[2] + a02[3]) * inv;
          sc[t][qi0 + 0][j + 3] = (a03[0] + a03[1] + a03[2] + a03[3]) * inv;
          sc[t][qi0 + 1][j + 0] = (a10[0] + a10[1] + a10[2] + a10[3]) * inv;
          sc[t][qi0 + 1][j + 1] = (a11[0] + a11[1] + a11[2] + a11[3]) * inv;
          sc[t][qi0 + 1][j + 2] = (a12[0] + a12[1] + a12[2] + a12[3]) * inv;
          sc[t][qi0 + 1][j + 3] = (a13[0] + a13[1] + a13[2] + a13[3]) * inv;
          sc[t][qi0 + 2][j + 0] = (a20[0] + a20[1] + a20[2] + a20[3]) * inv;
          sc[t][qi0 + 2][j + 1] = (a21[0] + a21[1] + a21[2] + a21[3]) * inv;
          sc[t][qi0 + 2][j + 2] = (a22[0] + a22[1] + a22[2] + a22[3]) * inv;
          sc[t][qi0 + 2][j + 3] = (a23[0] + a23[1] + a23[2] + a23[3]) * inv;
          sc[t][qi0 + 3][j + 0] = (a30[0] + a30[1] + a30[2] + a30[3]) * inv;
          sc[t][qi0 + 3][j + 1] = (a31[0] + a31[1] + a31[2] + a31[3]) * inv;
          sc[t][qi0 + 3][j + 2] = (a32[0] + a32[1] + a32[2] + a32[3]) * inv;
          sc[t][qi0 + 3][j + 3] = (a33[0] + a33[1] + a33[2] + a33[3]) * inv;
      }
      for (; j <= lastmax; j++) {
        const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
        F4 b0 = (F4){0,0,0,0}, b1 = (F4){0,0,0,0}, b2 = (F4){0,0,0,0}, b3 = (F4){0,0,0,0};
        for (int d = 0; d < D_; d += 4) {
          const F4 kv = __builtin_convertvector(*(const H4 *)(kj + d), F4);
          b0 = b0 + *(const F4 *)(q0 + d) * kv;
          b1 = b1 + *(const F4 *)(q1 + d) * kv;
          b2 = b2 + *(const F4 *)(q2 + d) * kv;
          b3 = b3 + *(const F4 *)(q3 + d) * kv;
        }
        sc[t][qi0 + 0][j] = (b0[0] + b0[1] + b0[2] + b0[3]) * inv;
        sc[t][qi0 + 1][j] = (b1[0] + b1[1] + b1[2] + b1[3]) * inv;
        sc[t][qi0 + 2][j] = (b2[0] + b2[1] + b2[2] + b2[3]) * inv;
        sc[t][qi0 + 3][j] = (b3[0] + b3[1] + b3[2] + b3[3]) * inv;
      }
    }
  }
#elif RK_QK16
  for (int j = 0; j <= lastmax; j++) {
    const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    for (int t = 0; t < nh; t++) {
      H8 acc[8];
      for (int qi = 0; qi < 8; qi++) acc[qi] = (H8){0,0,0,0,0,0,0,0};
      for (int d = 0; d < D_; d += 8) {
        const H8 kv = *(const H8 *)(kj + d);
        for (int qi = 0; qi < 8; qi++) acc[qi] = acc[qi] + *(const H8 *)(qh[t][qi] + d) * kv;
      }
      for (int qi = 0; qi < 8; qi++) {
        float ssum = 0.0f;
        for (int l = 0; l < 8; l++) ssum += (float)acc[qi][l];
        sc[t][qi][j] = ssum * inv;
      }
    }
  }
#elif RK_QK16F && defined(__aarch64__)
  /* Pre-scaled fp16 NEON QK (2 keys per pass, 16 fmla.8h accumulators, 19 live SIMD regs). */
  {
    float16_t qh[MAXG][8][D_];
    const float32x4_t vinv_q = vdupq_n_f32(inv);
    for (int t = 0; t < nh; t++)
      for (int qi = 0; qi < 8; qi++) {
        const float *qs = q + ((size_t)(h0 + t) * TOK + (i + qi)) * D_;
        for (int d = 0; d < D_; d += 4)
          vst1_f16(qh[t][qi] + d, vcvt_f16_f32(vmulq_f32(vld1q_f32(qs + d), vinv_q)));
      }
    for (int j = 0; j <= lastmax; j += 2) {
      const int two = (j + 1 <= lastmax);
      const float16_t *kj0 = (const float16_t *)(k + ((size_t)bh_kv * CAP + j) * D_);
      const float16_t *kj1 = (const float16_t *)(k + ((size_t)bh_kv * CAP + (j + 1)) * D_);
      for (int t = 0; t < nh; t++) {
        const float16_t *q0 = qh[t][0], *q1 = qh[t][1], *q2 = qh[t][2], *q3 = qh[t][3];
        const float16_t *q4 = qh[t][4], *q5 = qh[t][5], *q6 = qh[t][6], *q7 = qh[t][7];
        float16x8_t a0 = vdupq_n_f16(0), a1 = vdupq_n_f16(0), a2 = vdupq_n_f16(0), a3 = vdupq_n_f16(0);
        float16x8_t a4 = vdupq_n_f16(0), a5 = vdupq_n_f16(0), a6 = vdupq_n_f16(0), a7 = vdupq_n_f16(0);
        if (two) {
          float16x8_t b0 = vdupq_n_f16(0), b1 = vdupq_n_f16(0), b2 = vdupq_n_f16(0), b3 = vdupq_n_f16(0);
          float16x8_t b4 = vdupq_n_f16(0), b5 = vdupq_n_f16(0), b6 = vdupq_n_f16(0), b7 = vdupq_n_f16(0);
          for (int d = 0; d < D_; d += 8) {
            const float16x8_t kv0 = vld1q_f16(kj0 + d), kv1 = vld1q_f16(kj1 + d);
            float16x8_t qv;
            qv = vld1q_f16(q0 + d); a0 = vfmaq_f16(a0, qv, kv0); b0 = vfmaq_f16(b0, qv, kv1);
            qv = vld1q_f16(q1 + d); a1 = vfmaq_f16(a1, qv, kv0); b1 = vfmaq_f16(b1, qv, kv1);
            qv = vld1q_f16(q2 + d); a2 = vfmaq_f16(a2, qv, kv0); b2 = vfmaq_f16(b2, qv, kv1);
            qv = vld1q_f16(q3 + d); a3 = vfmaq_f16(a3, qv, kv0); b3 = vfmaq_f16(b3, qv, kv1);
            qv = vld1q_f16(q4 + d); a4 = vfmaq_f16(a4, qv, kv0); b4 = vfmaq_f16(b4, qv, kv1);
            qv = vld1q_f16(q5 + d); a5 = vfmaq_f16(a5, qv, kv0); b5 = vfmaq_f16(b5, qv, kv1);
            qv = vld1q_f16(q6 + d); a6 = vfmaq_f16(a6, qv, kv0); b6 = vfmaq_f16(b6, qv, kv1);
            qv = vld1q_f16(q7 + d); a7 = vfmaq_f16(a7, qv, kv0); b7 = vfmaq_f16(b7, qv, kv1);
          }
          sc[t][0][j] = rk_hsum_f16x8(a0); sc[t][1][j] = rk_hsum_f16x8(a1);
          sc[t][2][j] = rk_hsum_f16x8(a2); sc[t][3][j] = rk_hsum_f16x8(a3);
          sc[t][4][j] = rk_hsum_f16x8(a4); sc[t][5][j] = rk_hsum_f16x8(a5);
          sc[t][6][j] = rk_hsum_f16x8(a6); sc[t][7][j] = rk_hsum_f16x8(a7);
          sc[t][0][j+1] = rk_hsum_f16x8(b0); sc[t][1][j+1] = rk_hsum_f16x8(b1);
          sc[t][2][j+1] = rk_hsum_f16x8(b2); sc[t][3][j+1] = rk_hsum_f16x8(b3);
          sc[t][4][j+1] = rk_hsum_f16x8(b4); sc[t][5][j+1] = rk_hsum_f16x8(b5);
          sc[t][6][j+1] = rk_hsum_f16x8(b6); sc[t][7][j+1] = rk_hsum_f16x8(b7);
        } else {
          for (int d = 0; d < D_; d += 8) {
            const float16x8_t kv0 = vld1q_f16(kj0 + d);
            a0 = vfmaq_f16(a0, vld1q_f16(q0 + d), kv0); a1 = vfmaq_f16(a1, vld1q_f16(q1 + d), kv0);
            a2 = vfmaq_f16(a2, vld1q_f16(q2 + d), kv0); a3 = vfmaq_f16(a3, vld1q_f16(q3 + d), kv0);
            a4 = vfmaq_f16(a4, vld1q_f16(q4 + d), kv0); a5 = vfmaq_f16(a5, vld1q_f16(q5 + d), kv0);
            a6 = vfmaq_f16(a6, vld1q_f16(q6 + d), kv0); a7 = vfmaq_f16(a7, vld1q_f16(q7 + d), kv0);
          }
          sc[t][0][j] = rk_hsum_f16x8(a0); sc[t][1][j] = rk_hsum_f16x8(a1);
          sc[t][2][j] = rk_hsum_f16x8(a2); sc[t][3][j] = rk_hsum_f16x8(a3);
          sc[t][4][j] = rk_hsum_f16x8(a4); sc[t][5][j] = rk_hsum_f16x8(a5);
          sc[t][6][j] = rk_hsum_f16x8(a6); sc[t][7][j] = rk_hsum_f16x8(a7);
        }
      }
    }
  }
#elif RK_QK2
  /* Two keys per iteration: every q vector is loaded once for two keys instead of once per key.
     Each accumulator still sums over d ascending with the same four lane partials, so the result
     is bitwise - only the loop's trip count and the load count change. */
  for (int j = 0; j <= lastmax; j += 2) {
    const int two = (j + 1 <= lastmax);
    const __fp16 *kj0 = k + ((size_t)bh_kv * CAP + j) * D_;
    const __fp16 *kj1 = k + ((size_t)bh_kv * CAP + (j + 1)) * D_;
    for (int t = 0; t < nh; t++) {
      const float *q0 = q + ((size_t)(h0 + t) * TOK + (i + 0)) * D_;
      const float *q1 = q + ((size_t)(h0 + t) * TOK + (i + 1)) * D_;
      const float *q2 = q + ((size_t)(h0 + t) * TOK + (i + 2)) * D_;
      const float *q3 = q + ((size_t)(h0 + t) * TOK + (i + 3)) * D_;
      const float *q4 = q + ((size_t)(h0 + t) * TOK + (i + 4)) * D_;
      const float *q5 = q + ((size_t)(h0 + t) * TOK + (i + 5)) * D_;
      const float *q6 = q + ((size_t)(h0 + t) * TOK + (i + 6)) * D_;
      const float *q7 = q + ((size_t)(h0 + t) * TOK + (i + 7)) * D_;
      F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0}, a2 = (F4){0, 0, 0, 0}, a3 = (F4){0, 0, 0, 0};
      F4 a4 = (F4){0, 0, 0, 0}, a5 = (F4){0, 0, 0, 0}, a6 = (F4){0, 0, 0, 0}, a7 = (F4){0, 0, 0, 0};
      F4 b0 = (F4){0, 0, 0, 0}, b1 = (F4){0, 0, 0, 0}, b2 = (F4){0, 0, 0, 0}, b3 = (F4){0, 0, 0, 0};
      F4 b4 = (F4){0, 0, 0, 0}, b5 = (F4){0, 0, 0, 0}, b6 = (F4){0, 0, 0, 0}, b7 = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4) {
        const F4 kv0 = __builtin_convertvector(*(const H4 *)(kj0 + d), F4);
        const F4 kv1 = __builtin_convertvector(*(const H4 *)(kj1 + d), F4);
        const F4 qv0 = *(const F4 *)(q0 + d);
        const F4 qv1 = *(const F4 *)(q1 + d);
        const F4 qv2 = *(const F4 *)(q2 + d);
        const F4 qv3 = *(const F4 *)(q3 + d);
        const F4 qv4 = *(const F4 *)(q4 + d);
        const F4 qv5 = *(const F4 *)(q5 + d);
        const F4 qv6 = *(const F4 *)(q6 + d);
        const F4 qv7 = *(const F4 *)(q7 + d);
        a0 = a0 + qv0 * kv0; a1 = a1 + qv1 * kv0; a2 = a2 + qv2 * kv0; a3 = a3 + qv3 * kv0;
        a4 = a4 + qv4 * kv0; a5 = a5 + qv5 * kv0; a6 = a6 + qv6 * kv0; a7 = a7 + qv7 * kv0;
        if (two) {
          b0 = b0 + qv0 * kv1; b1 = b1 + qv1 * kv1; b2 = b2 + qv2 * kv1; b3 = b3 + qv3 * kv1;
          b4 = b4 + qv4 * kv1; b5 = b5 + qv5 * kv1; b6 = b6 + qv6 * kv1; b7 = b7 + qv7 * kv1;
        }
      }
      sc[t][0][j] = (a0[0] + a0[1] + a0[2] + a0[3]) * inv;
      sc[t][1][j] = (a1[0] + a1[1] + a1[2] + a1[3]) * inv;
      sc[t][2][j] = (a2[0] + a2[1] + a2[2] + a2[3]) * inv;
      sc[t][3][j] = (a3[0] + a3[1] + a3[2] + a3[3]) * inv;
      sc[t][4][j] = (a4[0] + a4[1] + a4[2] + a4[3]) * inv;
      sc[t][5][j] = (a5[0] + a5[1] + a5[2] + a5[3]) * inv;
      sc[t][6][j] = (a6[0] + a6[1] + a6[2] + a6[3]) * inv;
      sc[t][7][j] = (a7[0] + a7[1] + a7[2] + a7[3]) * inv;
      if (two) {
        sc[t][0][j + 1] = (b0[0] + b0[1] + b0[2] + b0[3]) * inv;
        sc[t][1][j + 1] = (b1[0] + b1[1] + b1[2] + b1[3]) * inv;
        sc[t][2][j + 1] = (b2[0] + b2[1] + b2[2] + b2[3]) * inv;
        sc[t][3][j + 1] = (b3[0] + b3[1] + b3[2] + b3[3]) * inv;
        sc[t][4][j + 1] = (b4[0] + b4[1] + b4[2] + b4[3]) * inv;
        sc[t][5][j + 1] = (b5[0] + b5[1] + b5[2] + b5[3]) * inv;
        sc[t][6][j + 1] = (b6[0] + b6[1] + b6[2] + b6[3]) * inv;
        sc[t][7][j + 1] = (b7[0] + b7[1] + b7[2] + b7[3]) * inv;
      }
    }
  }
#else
  for (int j = 0; j <= lastmax; j++) {
    const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
    for (int t = 0; t < nh; t++) {
      const float *q0 = q + ((size_t)(h0 + t) * TOK + (i + 0)) * D_;
      const float *q1 = q + ((size_t)(h0 + t) * TOK + (i + 1)) * D_;
      const float *q2 = q + ((size_t)(h0 + t) * TOK + (i + 2)) * D_;
      const float *q3 = q + ((size_t)(h0 + t) * TOK + (i + 3)) * D_;
      const float *q4 = q + ((size_t)(h0 + t) * TOK + (i + 4)) * D_;
      const float *q5 = q + ((size_t)(h0 + t) * TOK + (i + 5)) * D_;
      const float *q6 = q + ((size_t)(h0 + t) * TOK + (i + 6)) * D_;
      const float *q7 = q + ((size_t)(h0 + t) * TOK + (i + 7)) * D_;
      F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0}, a2 = (F4){0, 0, 0, 0}, a3 = (F4){0, 0, 0, 0}, a4 = (F4){0, 0, 0, 0}, a5 = (F4){0, 0, 0, 0}, a6 = (F4){0, 0, 0, 0}, a7 = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4) {
        const F4 kv = __builtin_convertvector(*(const H4 *)(kj + d), F4);
        a0 = a0 + *(const F4 *)(q0 + d) * kv;
        a1 = a1 + *(const F4 *)(q1 + d) * kv;
        a2 = a2 + *(const F4 *)(q2 + d) * kv;
        a3 = a3 + *(const F4 *)(q3 + d) * kv;
        a4 = a4 + *(const F4 *)(q4 + d) * kv;
        a5 = a5 + *(const F4 *)(q5 + d) * kv;
        a6 = a6 + *(const F4 *)(q6 + d) * kv;
        a7 = a7 + *(const F4 *)(q7 + d) * kv;
      }
      sc[t][0][j] = (a0[0] + a0[1] + a0[2] + a0[3]) * inv;
      sc[t][1][j] = (a1[0] + a1[1] + a1[2] + a1[3]) * inv;
      sc[t][2][j] = (a2[0] + a2[1] + a2[2] + a2[3]) * inv;
      sc[t][3][j] = (a3[0] + a3[1] + a3[2] + a3[3]) * inv;
      sc[t][4][j] = (a4[0] + a4[1] + a4[2] + a4[3]) * inv;
      sc[t][5][j] = (a5[0] + a5[1] + a5[2] + a5[3]) * inv;
      sc[t][6][j] = (a6[0] + a6[1] + a6[2] + a6[3]) * inv;
      sc[t][7][j] = (a7[0] + a7[1] + a7[2] + a7[3]) * inv;
    }
  }
#endif
  const float log2e = 1.4426950216293335f;
#if RK_PV16 && RK_PVHOIST8 && !RK_SKIPSM8 && !RK_SKIPPV8 && defined(__aarch64__)
  /* Vectorised softmax (NEON vmax/vadd/exp2_vec4) + 8x4 NEON vzip transpose into sc16[t][j][0..7]. */
  {
    const F4 vlog2e = (F4){log2e, log2e, log2e, log2e};
    for (int t = 0; t < nh; t++) {
      for (int qi = 0; qi < 8; qi++) {
        const int last = pos + i + qi;
        float *s = sc[t][qi];
        float32x4_t vmx = vdupq_n_f32(s[0]);
        int j = 0;
        for (; j + 3 <= last; j += 4) vmx = vmaxq_f32(vmx, vld1q_f32(s + j));
        float mx = vmaxvq_f32(vmx);
        for (; j <= last; j++) if (s[j] > mx) mx = s[j];
        const F4 fmx = (F4){mx, mx, mx, mx};
        float32x4_t vsum = vdupq_n_f32(0.0f);
        j = 0;
        for (; j + 3 <= last; j += 4) {
          const F4 e = exp2_vec4((*(const F4 *)(s + j) - fmx) * vlog2e);
          *(F4 *)(s + j) = e;
          vsum = vaddq_f32(vsum, (float32x4_t)e);
        }
        float sum = vaddvq_f32(vsum);
        for (; j <= last; j++) { s[j] = exp2_scalar((s[j] - mx) * log2e); sum += s[j]; }
        const float inv_sum = 1.0f / sum;
        const float32x4_t vinv = vdupq_n_f32(inv_sum);
        j = 0;
        for (; j + 3 <= last; j += 4) vst1q_f32(s + j, vmulq_f32(vld1q_f32(s + j), vinv));
        for (; j <= last; j++) s[j] *= inv_sum;
        for (; j <= lastmax; j++) s[j] = 0.0f;
      }
      int j = 0;
      for (; j + 3 <= lastmax; j += 4) {
        float16x4_t r0 = vcvt_f16_f32(vld1q_f32(sc[t][0] + j));
        float16x4_t r1 = vcvt_f16_f32(vld1q_f32(sc[t][1] + j));
        float16x4_t r2 = vcvt_f16_f32(vld1q_f32(sc[t][2] + j));
        float16x4_t r3 = vcvt_f16_f32(vld1q_f32(sc[t][3] + j));
        float16x4_t r4 = vcvt_f16_f32(vld1q_f32(sc[t][4] + j));
        float16x4_t r5 = vcvt_f16_f32(vld1q_f32(sc[t][5] + j));
        float16x4_t r6 = vcvt_f16_f32(vld1q_f32(sc[t][6] + j));
        float16x4_t r7 = vcvt_f16_f32(vld1q_f32(sc[t][7] + j));
        float16x4_t t01l = vzip1_f16(r0, r1), t01h = vzip2_f16(r0, r1);
        float16x4_t t23l = vzip1_f16(r2, r3), t23h = vzip2_f16(r2, r3);
        float16x4_t t45l = vzip1_f16(r4, r5), t45h = vzip2_f16(r4, r5);
        float16x4_t t67l = vzip1_f16(r6, r7), t67h = vzip2_f16(r6, r7);
        float16x4_t u03_0 = vreinterpret_f16_u32(vzip1_u32(vreinterpret_u32_f16(t01l), vreinterpret_u32_f16(t23l)));
        float16x4_t u03_1 = vreinterpret_f16_u32(vzip2_u32(vreinterpret_u32_f16(t01l), vreinterpret_u32_f16(t23l)));
        float16x4_t u03_2 = vreinterpret_f16_u32(vzip1_u32(vreinterpret_u32_f16(t01h), vreinterpret_u32_f16(t23h)));
        float16x4_t u03_3 = vreinterpret_f16_u32(vzip2_u32(vreinterpret_u32_f16(t01h), vreinterpret_u32_f16(t23h)));
        float16x4_t u47_0 = vreinterpret_f16_u32(vzip1_u32(vreinterpret_u32_f16(t45l), vreinterpret_u32_f16(t67l)));
        float16x4_t u47_1 = vreinterpret_f16_u32(vzip2_u32(vreinterpret_u32_f16(t45l), vreinterpret_u32_f16(t67l)));
        float16x4_t u47_2 = vreinterpret_f16_u32(vzip1_u32(vreinterpret_u32_f16(t45h), vreinterpret_u32_f16(t67h)));
        float16x4_t u47_3 = vreinterpret_f16_u32(vzip2_u32(vreinterpret_u32_f16(t45h), vreinterpret_u32_f16(t67h)));
        vst1q_f16(sc16[t][j + 0], vcombine_f16(u03_0, u47_0));
        vst1q_f16(sc16[t][j + 1], vcombine_f16(u03_1, u47_1));
        vst1q_f16(sc16[t][j + 2], vcombine_f16(u03_2, u47_2));
        vst1q_f16(sc16[t][j + 3], vcombine_f16(u03_3, u47_3));
      }
      for (; j <= lastmax; j++) {
        for (int qi = 0; qi < 8; qi++) sc16[t][j][qi] = (float16_t)sc[t][qi][j];
      }
    }
  }
#else
  for (int qi = 0; qi < 8; qi++) {
    const int last = pos + i + qi;
    for (int t = 0; t < nh; t++) {
      float *s = sc[t][qi];
#if !RK_SKIPSM8
      float mx = s[0];
      for (int j = 1; j <= last; j++) if (s[j] > mx) mx = s[j];
      float sum = 0.0f;
#if RK_SM8VEC
      /* The prefill softmax ran the scalar `exp2_scalar` per score while the decode kernel already
         had the four-lane form. `exp2_vec4` is the same sequence lane for lane, and the sum stays in
         the same ascending order, so `s` and `sum` are bitwise against the scalar loop. */
      {
        const F4 vmx = (F4){mx, mx, mx, mx}, vlog2e = (F4){log2e, log2e, log2e, log2e};
        int j = 0;
        for (; j + 3 <= last; j += 4) {
          const F4 e = exp2_vec4((*(const F4 *)(s + j) - vmx) * vlog2e);
          *(F4 *)(s + j) = e;
          sum += e[0]; sum += e[1]; sum += e[2]; sum += e[3];
        }
        for (; j <= last; j++) { s[j] = exp2_scalar((s[j] - mx) * log2e); sum += s[j]; }
      }
#else
      for (int j = 0; j <= last; j++) { s[j] = exp2_scalar((s[j] - mx) * log2e); sum += s[j]; }
#endif
      const float inv_sum = 1.0f / sum;
#if RK_PV16 && defined(__aarch64__)
      {
        int j = 0;
        for (; j <= last; j++) sc16[t][j][qi] = (float16_t)(s[j] * inv_sum);
        for (; j <= lastmax; j++) sc16[t][j][qi] = (float16_t)0;
      }
#elif RK_SM8VEC
      {
        const F4 vinv = (F4){inv_sum, inv_sum, inv_sum, inv_sum};
        int j = 0;
        for (; j + 3 <= last; j += 4) *(F4 *)(s + j) = *(const F4 *)(s + j) * vinv;
        for (; j <= last; j++) s[j] *= inv_sum;
      }
#else
      for (int j = 0; j <= last; j++) s[j] *= inv_sum;
#endif
#else
      (void)log2e;   /* attribution only: PV then consumes raw scores */
#endif
      float *oi = out + ((size_t)(i + qi) * H_ + (h0 + t)) * D_;
#if RK_SKIPPV8
      (void)oi;   /* attribution only: no PV accumulation, the output keeps whatever it had */
#elif RK_PVHOIST8
      (void)oi;   /* done once for all eight queries below */
#else
      for (int d0 = 0; d0 < D_; d0 += 16) {
        F4 b0 = (F4){0, 0, 0, 0}, b1 = (F4){0, 0, 0, 0}, b2 = (F4){0, 0, 0, 0}, b3 = (F4){0, 0, 0, 0};
        for (int j = 0; j <= last; j++) {
          const float p = s[j];
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const F4 pv = (F4){p, p, p, p};
          b0 = b0 + pv * __builtin_convertvector(*(const H4 *)(vj),      F4);
          b1 = b1 + pv * __builtin_convertvector(*(const H4 *)(vj + 4),  F4);
          b2 = b2 + pv * __builtin_convertvector(*(const H4 *)(vj + 8),  F4);
          b3 = b3 + pv * __builtin_convertvector(*(const H4 *)(vj + 12), F4);
        }
        *(F4 *)(oi + d0)      = b0;
        *(F4 *)(oi + d0 + 4)  = b1;
        *(F4 *)(oi + d0 + 8)  = b2;
        *(F4 *)(oi + d0 + 12) = b3;
      }
#endif
    }
  }
#endif
#if (RK_PVHOIST8 && !RK_NOPV8)
  /* PV hoisted across the eight queries: one V load and one widen per key per lane block instead of
     eight. Each query keeps its own accumulator and still sums j ascending, so the result is bitwise.
     Measured: PV was 46.2 ms of this kernel's 69.5 ms exposed (M419). */
#if RK_PV16 && defined(__aarch64__)
  /* Sixteen d-lanes per pass via vfmaq_laneq_f16: 1 load gets all 8 query probs, 2 loads get 16 V
     lanes, 16 fmla.8h (19 live SIMD regs, zero spills, zero branches). */
  for (int t = 0; t < nh; t++) {
    for (int d0 = 0; d0 < D_; d0 += 16) {
      float16x8_t a0 = vdupq_n_f16(0), a1 = vdupq_n_f16(0), a2 = vdupq_n_f16(0), a3 = vdupq_n_f16(0);
      float16x8_t a4 = vdupq_n_f16(0), a5 = vdupq_n_f16(0), a6 = vdupq_n_f16(0), a7 = vdupq_n_f16(0);
      float16x8_t b0 = vdupq_n_f16(0), b1 = vdupq_n_f16(0), b2 = vdupq_n_f16(0), b3 = vdupq_n_f16(0);
      float16x8_t b4 = vdupq_n_f16(0), b5 = vdupq_n_f16(0), b6 = vdupq_n_f16(0), b7 = vdupq_n_f16(0);
      for (int j = 0; j <= lastmax; j++) {
        const float16_t *vj = (const float16_t *)(v + ((size_t)bh_kv * CAP + j) * D_ + d0);
        const float16x8_t vp = vld1q_f16(sc16[t][j]);
        const float16x8_t vv0 = vld1q_f16(vj), vv1 = vld1q_f16(vj + 8);
        a0 = vfmaq_laneq_f16(a0, vv0, vp, 0); b0 = vfmaq_laneq_f16(b0, vv1, vp, 0);
        a1 = vfmaq_laneq_f16(a1, vv0, vp, 1); b1 = vfmaq_laneq_f16(b1, vv1, vp, 1);
        a2 = vfmaq_laneq_f16(a2, vv0, vp, 2); b2 = vfmaq_laneq_f16(b2, vv1, vp, 2);
        a3 = vfmaq_laneq_f16(a3, vv0, vp, 3); b3 = vfmaq_laneq_f16(b3, vv1, vp, 3);
        a4 = vfmaq_laneq_f16(a4, vv0, vp, 4); b4 = vfmaq_laneq_f16(b4, vv1, vp, 4);
        a5 = vfmaq_laneq_f16(a5, vv0, vp, 5); b5 = vfmaq_laneq_f16(b5, vv1, vp, 5);
        a6 = vfmaq_laneq_f16(a6, vv0, vp, 6); b6 = vfmaq_laneq_f16(b6, vv1, vp, 6);
        a7 = vfmaq_laneq_f16(a7, vv0, vp, 7); b7 = vfmaq_laneq_f16(b7, vv1, vp, 7);
      }
      const float16x8_t as[8] = {a0, a1, a2, a3, a4, a5, a6, a7};
      const float16x8_t bs[8] = {b0, b1, b2, b3, b4, b5, b6, b7};
      for (int qi = 0; qi < 8; qi++) {
        float *oi = out + ((size_t)(i + qi) * H_ + (h0 + t)) * D_ + d0;
        vst1q_f32(oi +  0, vcvt_f32_f16(vget_low_f16(as[qi])));
        vst1q_f32(oi +  4, vcvt_f32_f16(vget_high_f16(as[qi])));
        vst1q_f32(oi +  8, vcvt_f32_f16(vget_low_f16(bs[qi])));
        vst1q_f32(oi + 12, vcvt_f32_f16(vget_high_f16(bs[qi])));
      }
    }
  }
#elif RK_PVH8D8
  /* Eight d-lanes per pass: half the passes over the score array and V, 16 accumulators (fits the 32
     SIMD registers). Every lane still sums j ascending with the same p*vv product, so bitwise. */
  for (int t = 0; t < nh; t++) {
    for (int d0 = 0; d0 < D_; d0 += 8) {
      F4 a0[8], a1[8];
      for (int qi = 0; qi < 8; qi++) { a0[qi] = (F4){0, 0, 0, 0}; a1[qi] = (F4){0, 0, 0, 0}; }
#if RK_PVSPLIT
      /* Every key j <= pos+i is seen by all eight queries, and only the last seven are masked for
         some of them. Split those two ranges so the inner loop carries no branch. Each query still
         accumulates j ascending with the same p*vv product, so the result is bitwise. */
      {
        int j = 0;
        for (; j <= (pos + i); j++) {
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const F4 vv0 = __builtin_convertvector(*(const H4 *)(vj), F4);
          const F4 vv1 = __builtin_convertvector(*(const H4 *)(vj + 4), F4);
          for (int qi = 0; qi < 8; qi++) {
            const float p = sc[t][qi][j];
            const F4 pv = (F4){p, p, p, p};
            a0[qi] = a0[qi] + pv * vv0;
            a1[qi] = a1[qi] + pv * vv1;
          }
        }
        for (; j <= (pos + i + 7); j++) {
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const F4 vv0 = __builtin_convertvector(*(const H4 *)(vj), F4);
          const F4 vv1 = __builtin_convertvector(*(const H4 *)(vj + 4), F4);
          for (int qi = j - (pos + i); qi < 8; qi++) {
            const float p = sc[t][qi][j];
            const F4 pv = (F4){p, p, p, p};
            a0[qi] = a0[qi] + pv * vv0;
            a1[qi] = a1[qi] + pv * vv1;
          }
        }
      }
#else
      for (int j = 0; j <= (pos + i + 7); j++) {
        const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
        const F4 vv0 = __builtin_convertvector(*(const H4 *)(vj), F4);
        const F4 vv1 = __builtin_convertvector(*(const H4 *)(vj + 4), F4);
        for (int qi = 0; qi < 8; qi++) {
          if (j > pos + i + qi) continue;   /* later queries have a larger causal bound */
          const float p = sc[t][qi][j];
          const F4 pv = (F4){p, p, p, p};
          a0[qi] = a0[qi] + pv * vv0;
          a1[qi] = a1[qi] + pv * vv1;
        }
      }
#endif
      for (int qi = 0; qi < 8; qi++) {
        float *oi = out + ((size_t)(i + qi) * H_ + (h0 + t)) * D_ + d0;
        *(F4 *)(oi) = a0[qi];
        *(F4 *)(oi + 4) = a1[qi];
      }
    }
  }
#else
  for (int t = 0; t < nh; t++) {
    for (int d0 = 0; d0 < D_; d0 += 4) {
      F4 a[8];
      for (int qi = 0; qi < 8; qi++) a[qi] = (F4){0, 0, 0, 0};
      for (int j = 0; j <= (pos + i + 7); j++) {
        const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
        const F4 vv = __builtin_convertvector(*(const H4 *)(vj), F4);
        for (int qi = 0; qi < 8; qi++) {
          if (j > pos + i + qi) continue;   /* later queries have a larger causal bound */
          const float p = sc[t][qi][j];
          a[qi] = a[qi] + (F4){p, p, p, p} * vv;
        }
      }
      for (int qi = 0; qi < 8; qi++)
        *(F4 *)(out + ((size_t)(i + qi) * H_ + (h0 + t)) * D_ + d0) = a[qi];
    }
  }
#endif
#endif
}

static void rockchip_attn_part(void *args, int group) {
  float *out = *(float **)args;
  const float *q = *((const float **)args + 1);
  const __fp16 *kv = *((const __fp16 **)args + 2);
  const int pos = (int)(*(*((const float **)args + 3)));
  const __fp16 *k = kv;
  const __fp16 *v = kv + (size_t)KVH_ * CAP * D_;
  const int first = H_ * group / 4, last = H_ * (group + 1) / 4;
  /* Groups of H_/KVH_ query heads share a KV head; a split boundary can fall inside one, so the
   * group is clamped to [first, last). */
  for (int bh_kv = 0; bh_kv < KVH_; bh_kv++) {
    const int h0 = bh_kv * (H_ / KVH_);
    int a = h0 < first ? first : h0, b = (h0 + (H_ / KVH_)) > last ? last : (h0 + (H_ / KVH_));
    if (a >= b) continue;
    for (int i = 0; i < TOK; i += 8) {
#if RK_NOATTND
      (void)i;   /* attribution only: skip the whole decode attention call */
#elif RK_NOATTN8
      /* attribution only: skip the whole prefill attention call, leaving the output untouched */
      (void)a; (void)i;
#else
      if (i + 7 < TOK) attn_headgroup8(out, q, k, v, i, pos, a, b - a, bh_kv);
      else for (int kk = i; kk < TOK; kk++) attn_headgroup(out, q, k, v, kk, pos, a, b - a, bh_kv);
#endif
    }
  }
}

#ifdef PROBE
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
int main(int argc, char **argv) {
  const int pos = argc > 1 ? atoi(argv[1]) : 0;
  size_t nq = (size_t)H_ * TOK * D_, nk = (size_t)2 * KVH_ * CAP * D_;
  float *q = malloc(nq * 4), *out = malloc(nq * 4);
  __fp16 *kv = malloc(nk * 2);
  srand(7);
  for (size_t i = 0; i < nq; i++) q[i] = (float)rand() / RAND_MAX - 0.5f;
  for (size_t i = 0; i < nk; i++) kv[i] = (float)rand() / RAND_MAX - 0.5f;
  const __fp16 *k = kv, *v = kv + (size_t)KVH_ * CAP * D_;
  float posbuf = (float)pos;   /* the graph passes start_pos as a float32 buffer */
  void *args[4] = {out, q, (void *)kv, &posbuf};
  rockchip_attn(args);

  /* double reference for a sample of rows */
  double worst = 0.0;
  for (int h = 0; h < H_; h += 5) {
    int bh_q = h, bh_kv = h / (H_ / KVH_);
    for (int i = 0; i < TOK; i += (TOK > 1 ? 31 : 1)) {
      int last = pos + i;
      double sc[CAP], mx = -1e30, sum = 0.0;
      for (int j = 0; j <= last; j++) {
        double a = 0.0;
        const float *qi = q + (size_t)(bh_q * TOK + i) * D_;
        const __fp16 *kj = k + (size_t)(bh_kv * CAP + j) * D_;
        for (int d = 0; d < D_; d++) a += (double)qi[d] * kj[d];
        sc[j] = a / 16.0;
        if (sc[j] > mx) mx = sc[j];
      }
      for (int j = 0; j <= last; j++) { sc[j] = exp(sc[j] - mx); sum += sc[j]; }
      for (int j = 0; j <= last; j++) sc[j] /= sum;
      for (int d = 0; d < D_; d += 37) {
        double a = 0.0;
        for (int j = 0; j <= last; j++) a += sc[j] * (double)(float)v[(size_t)(bh_kv * CAP + j) * D_ + d];
        double got = out[(size_t)(bh_q * TOK + i) * D_ + d];
        double r = fabs(a - got) / (fabs(a) + 1e-6);
        if (r > worst) worst = r;
      }
    }
  }
  struct timespec a0, b0; double best = 1e9;
  for (int r = 0; r < 3; r++) {
    clock_gettime(CLOCK_MONOTONIC, &a0); rockchip_attn(args); clock_gettime(CLOCK_MONOTONIC, &b0);
    double ms = ((b0.tv_sec - a0.tv_sec) * 1e3 + (b0.tv_nsec - a0.tv_nsec) / 1e6);
    if (ms < best) best = ms;
  }
  /* FLOP count: sum over heads and rows of (last+1) x 2 x D x 2 matmuls */
  double flop = 0.0;
  for (int i = 0; i < TOK; i++) flop += 4.0 * (double)D_ * (pos + i + 1);
  flop *= H_;
  printf("PROBE TOK=%d CAP=%d pos=%d  max rel err vs fp64 = %.3e   %.2f ms  %.2f GFLOP/s\n",
         TOK, CAP, pos, worst, best, flop / (best * 1e6));
  return 0;
}
#endif
