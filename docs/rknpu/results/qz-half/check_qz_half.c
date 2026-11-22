
#if defined(__aarch64__)
#include <arm_neon.h>
static void qz_row(const float *xr, int depth, int k, signed char *o, float *scale_out) {
  float32x4_t vmax = vdupq_n_f32(0.0f);
  const float32x4_t zero = vdupq_n_f32(0.0f);
  int i = 0;
  for (; i + 4 <= depth; i += 4) {
    float32x4_t a = vabsq_f32(vld1q_f32(xr + i));
    /* The scalar loop is `if (a > largest)`, which IGNORES NaN; vmaxq_f32 propagates it, and one
       NaN lane then makes the row's scale NaN, which zeroes every code and collapses the model.
       NaN test is `a != a` (vceqq is false for NaN, so negate it) -- NOT `a < a`, which is also
       false for NaN. Substituting 0 is exact because `largest` starts at 0 and every term is
       |x| >= 0, so a dropped NaN leaves the result unchanged, exactly as the scalar compare does. */
    a = vbslq_f32(vmvnq_u32(vceqq_f32(a, a)), zero, a);
    vmax = vmaxq_f32(vmax, a);
  }
  float largest = vmaxvq_f32(vmax);
  for (; i < depth; i++) { float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  const float32x4_t vinv = vdupq_n_f32(1.0f / scale);
  const int32x4_t lo = vdupq_n_s32(-127), hi = vdupq_n_s32(127);
  i = 0;
  for (; i + 4 <= depth; i += 4) {
    int32x4_t q = vcvtnq_s32_f32(vmulq_f32(vld1q_f32(xr + i), vinv));
    q = vminq_s32(vmaxq_s32(q, lo), hi);
    int16x4_t n = vmovn_s32(q);
    int8x8_t b = vmovn_s16(vcombine_s16(n, n));
    int32_t packed = vget_lane_s32(vreinterpret_s32_s8(b), 0);
    __builtin_memcpy(o + i, &packed, 4);
  }
  for (; i < depth; i++) {
    float q = __builtin_nearbyintf(xr[i] * (1.0f / scale));
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int j = depth; j < k; j++) o[j] = 0;
}
#else
static void qz_row(const float *xr, int depth, int k, signed char *o, float *scale_out) {
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) { float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < depth; i++) {
    float q = __builtin_nearbyintf(xr[i] * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int i = depth; i < k; i++) o[i] = 0;
}
#endif

#if defined(__aarch64__)
#include <arm_neon.h>
static void qz_row_h(const __fp16 *xr, int depth, int k, signed char *o, float *scale_out) {
  float32x4_t vmax = vdupq_n_f32(0.0f);
  const float32x4_t zero = vdupq_n_f32(0.0f);
  int i = 0;
  for (; i + 4 <= depth; i += 4) {
    float32x4_t a = vabsq_f32(vcvt_f32_f16(vld1_f16(xr + i)));
    /* NaN handling must match qz_row exactly: drop a NaN lane instead of propagating it. */
    a = vbslq_f32(vmvnq_u32(vceqq_f32(a, a)), zero, a);
    vmax = vmaxq_f32(vmax, a);
  }
  float largest = vmaxvq_f32(vmax);
  for (; i < depth; i++) { float a = (float)xr[i]; a = a < 0.0f ? -a : a; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  const float32x4_t vinv = vdupq_n_f32(1.0f / scale);
  const int32x4_t lo = vdupq_n_s32(-127), hi = vdupq_n_s32(127);
  i = 0;
  for (; i + 4 <= depth; i += 4) {
    int32x4_t q = vcvtnq_s32_f32(vmulq_f32(vcvt_f32_f16(vld1_f16(xr + i)), vinv));
    q = vminq_s32(vmaxq_s32(q, lo), hi);
    int16x4_t n = vmovn_s32(q);
    int8x8_t b = vmovn_s16(vcombine_s16(n, n));
    int32_t packed = vget_lane_s32(vreinterpret_s32_s8(b), 0);
    __builtin_memcpy(o + i, &packed, 4);
  }
  for (; i < depth; i++) {
    float q = __builtin_nearbyintf((float)xr[i] * (1.0f / scale));
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int j = depth; j < k; j++) o[j] = 0;
}
#else
static void qz_row_h(const __fp16 *xr, int depth, int k, signed char *o, float *scale_out) {
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) { float a = (float)xr[i]; a = a < 0.0f ? -a : a; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < depth; i++) {
    float q = __builtin_nearbyintf((float)xr[i] * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int i = depth; i < k; i++) o[i] = 0;
}
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long long seed = 88172645463325252ULL;
static double rnd(void) { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return (seed >> 11) * (1.0 / 9007199254740992.0); }

/* depths the model actually reaches: GDN projections (2560), ffn_down K tile (4096), the GDN
   group (9216 pre-fill), and a ragged tail, plus odd sizes to hit the scalar remainder. */
static const int depths[] = {2560, 4096, 9216, 1024, 64, 130, 7, 4, 1};
static const int nD = (int)(sizeof(depths) / sizeof(depths[0]));

int main(void) {
  int bad = 0, rows = 0;
  for (int d = 0; d < nD; d++) {
    for (int k = 0; k < nD; k++) {
      int depth = depths[d], kk = depths[k] < depth ? depth : depths[k];   /* k >= depth, as in the kernel */
      float *xf = (float *)malloc(sizeof(float) * depth);
      __fp16 *xh = (__fp16 *)malloc(sizeof(__fp16) * depth);
      signed char *of = (signed char *)calloc(kk, 1), *oh = (signed char *)calloc(kk, 1);
      for (int trial = 0; trial < 5; trial++) {
        for (int i = 0; i < depth; i++) {
          double r = rnd() * 2.0 - 1.0;
          xf[i] = (float)r * (trial == 0 ? 1.0f : (trial == 1 ? 1e-3f : (trial == 2 ? 37.0f : 1.0f)));
          xh[i] = (__fp16)xf[i];
          xf[i] = (float)xh[i];                       /* the exact value the fp32 path will see */
        }
        if (trial == 4) {                              /* a NaN lane must be ignored, not propagated */
          xh[depth / 2] = (__fp16)(0.0f / 0.0f);
          xf[depth / 2] = (float)xh[depth / 2];
        }
        if (trial == 3) {                              /* rounding ties: exact halves of the scale */
          float mx = 0.0f;
          for (int i = 0; i < depth; i++) { float a = xf[i] < 0 ? -xf[i] : xf[i]; if (a > mx) mx = a; }
          float step = (mx / 127.0f) / 2.0f;
          for (int i = 0; i < depth; i++) { xh[i] = (__fp16)((i & 1) ? step : -step) * (i % 3 ? 1 : -1); xf[i] = (float)xh[i]; }
        }
        memset(of, 0x7f, kk); memset(oh, 0x7f, kk);
        float sf = -1.0f, sh = -1.0f;
        qz_row(xf, depth, kk, of, &sf);
        qz_row_h(xh, depth, kk, oh, &sh);
        rows++;
        int diff = (sf != sh) || memcmp(of, oh, kk) != 0;
        if (diff) {
          int n = 0; for (int i = 0; i < kk; i++) n += of[i] != oh[i];
          printf("MISMATCH depth=%d k=%d trial=%d scale %.9g vs %.9g, %d/%d codes differ\n",
                 depth, kk, trial, sf, sh, n, kk);
          bad++;
        }
      }
      free(xf); free(xh); free(of); free(oh);
    }
  }
  printf("%d row cases, %s\n", rows, bad ? "MISMATCH" : "all identical (codes, scales, tail padding)");
  return bad ? 1 : 0;
}
