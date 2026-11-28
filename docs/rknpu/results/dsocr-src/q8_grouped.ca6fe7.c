
#include <arm_neon.h>
typedef unsigned char U8; typedef signed char I8;
static inline float q8_scale(const U8 *p) {
  unsigned short hs; __builtin_memcpy(&hs, p, 2);
  return (float)__builtin_bit_cast(__fp16, hs);
}
/* 32 int8 codes against 32 int8 activations -> int32 */
static inline int q8_dot32(const I8 *c, const I8 *v) {
  int32x4_t d = vdupq_n_s32(0);
  d = vdotq_s32(d, vld1q_s8((const int8_t*)c),      vld1q_s8((const int8_t*)v));
  d = vdotq_s32(d, vld1q_s8((const int8_t*)c + 16), vld1q_s8((const int8_t*)v + 16));
  return vaddvq_s32(d);
}

/* args: out (float*), packed weights (U8*), slots (int*), counts (int*), codes (I8*), scales (float*),
   rowmap (int*).  One weight row is read once and dotted against every pair that chose the expert. */
void q8_grouped(unsigned char *restrict args) {
  float *out = *(float**)args;
  const U8 *wq = *((const U8**)args + 1);
  const int *slots = *((const int**)args + 2);
  const int *counts = *((const int**)args + 3);
  const I8 *codes = *((const I8**)args + 4);
  const float *scales = *((const float**)args + 5);
  const int *rowmap = *((const int**)args + 6);
  for (int e = 0; e < 64; e++) {
    const int c = counts[e];
    if (c == 0) continue;
    int start = 0;
    for (int q = 0; q < e; q++) start += counts[q];
    const U8 *base = wq + (long)e * 1218560;
    /* per-pair source pointer and activation scale, resolved once per expert instead of once per
       (pair, block): the block loop then only advances by 32 bytes */
    const I8 *src[768];
    float scl[768];
    for (int i = 0; i < c; i++) {
      const int pair = slots[start + i];
      src[i] = codes + (long)rowmap[pair] * 896;
      scl[i] = scales[rowmap[pair]];
    }
    float32x4_t facc[768];
    for (int j = 0; j < 1280; j++) {
      const U8 *row = base + (long)j * (28 * 34);
      /* Four float lanes instead of four cross-lane reductions per group. The isolated body measures
         this tail at 1.40x (35.3 -> 25.3 GFLOP/s, align_bench.c) and it is 39 of the 40 `vaddvq` per
         (row, pair). Numerics associate per lane instead of per block, so the parity gate is the
         arbiter (was 2.404e-07 / 2.587e-07). */
      for (int i = 0; i < c; i++) facc[i] = vdupq_n_f32(0.0f);
      /* four blocks per step: four independent sdot chains, so the 4-cycle sdot latency is covered
         by the next block instead of stalling (blocks is 40 or 28, both divisible by four) */
      for (int b = 0; b < 28; b += 4) {
        const U8 *p0 = row + b * 34, *p1 = p0 + 34, *p2 = p1 + 34, *p3 = p2 + 34;
        /* The stream runs at 2.0 GB/s of 33.79 with the core at only 30% of sdot peak, i.e. it waits on
           loads. Pull the next block-group in while the current one computes - prefetch cannot change a
           value, so parity is untouched. */
        if (b + 8 < 28) {
          __builtin_prefetch(row + (b + 8) * 34, 0, 3);
          __builtin_prefetch(row + (b + 8) * 34 + 64, 0, 3);
        }
        const float s0 = q8_scale(p0), s1 = q8_scale(p1), s2 = q8_scale(p2), s3 = q8_scale(p3);
        for (int i = 0; i < c; i++) {
          const I8 *v = src[i] + b * 32;
          int32x4_t d0 = vdupq_n_s32(0), d1 = d0, d2 = d0, d3 = d0;
          /* block b+i owns activation bytes 32*i .. 32*i+31 */
          d0 = vdotq_s32(d0, vld1q_s8((const int8_t*)p0 + 2),  vld1q_s8((const int8_t*)v));
          d0 = vdotq_s32(d0, vld1q_s8((const int8_t*)p0 + 18), vld1q_s8((const int8_t*)v + 16));
          d1 = vdotq_s32(d1, vld1q_s8((const int8_t*)p1 + 2),  vld1q_s8((const int8_t*)v + 32));
          d1 = vdotq_s32(d1, vld1q_s8((const int8_t*)p1 + 18), vld1q_s8((const int8_t*)v + 48));
          d2 = vdotq_s32(d2, vld1q_s8((const int8_t*)p2 + 2),  vld1q_s8((const int8_t*)v + 64));
          d2 = vdotq_s32(d2, vld1q_s8((const int8_t*)p2 + 18), vld1q_s8((const int8_t*)v + 80));
          d3 = vdotq_s32(d3, vld1q_s8((const int8_t*)p3 + 2),  vld1q_s8((const int8_t*)v + 96));
          d3 = vdotq_s32(d3, vld1q_s8((const int8_t*)p3 + 18), vld1q_s8((const int8_t*)v + 112));
          facc[i] = vfmaq_f32(facc[i], vcvtq_f32_s32(d0), vdupq_n_f32(s0));
          facc[i] = vfmaq_f32(facc[i], vcvtq_f32_s32(d1), vdupq_n_f32(s1));
          facc[i] = vfmaq_f32(facc[i], vcvtq_f32_s32(d2), vdupq_n_f32(s2));
          facc[i] = vfmaq_f32(facc[i], vcvtq_f32_s32(d3), vdupq_n_f32(s3));
        }
      }
      for (int i = 0; i < c; i++) out[(long)slots[start + i] * 1280 + j] = vaddvq_f32(facc[i]) * scl[i];
    }
  }
}
