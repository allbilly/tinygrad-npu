/* Scalar vs NEON for the inner loop our fused elementwise kernels run.
 *
 * The reference's elementwise kernels take fp32 (their dequant is a separate kernel); ours fuse it,
 * so per float4 output we do 64 int8 loads + 16-term dot products + the sigmoid. The ablation says
 * the byte loads are free and the arithmetic is the cost, so this measures exactly that arithmetic:
 *
 *   out[j] = sigmoid(scale * sum_{i<16} q[16j+i] * w[i])      j = 0..3, 64 bytes per iteration
 *
 * Both functions compute the identical expression with the identical guarded exp2 polynomial the
 * generated kernels use, so the outputs must agree bitwise; the harness asserts that before timing.
 */
#include <stddef.h>
#include <stdint.h>
#ifdef __aarch64__
#include <arm_neon.h>
#endif

static inline float exp2_scalar(float x) {
  float q = x < 0.0f ? x - 0.5f : x + 0.5f;
  int qi = (int)q;
  float s = x - (float)qi;
  union { float f; int i; } u;
  u.f = ((((((0.00015359208919107914f*(s)+0.0013392627006396651f)*(s)
    +0.009618384763598442f)*(s)+0.055503472685813904f)*(s)+0.24022644758224487f)*(s)
    +0.6931471824645996f)*(s)+1.0f);
  u.i += qi * 0x800000;
  return u.f;
}
static inline float sigmoid_(float v) { return 1.0f / (1.0f + exp2_scalar(-v * 1.4426950408889634f)); }

void dd_scalar(float *out, const int8_t *q, const float *w, int iters, float scale) {
  for (int it = 0; it < iters; it++) {
    const int8_t *base = q + (size_t)it * 64;
    for (int j = 0; j < 4; j++) {
      float acc = 0.0f;
      for (int i = 0; i < 16; i++) acc += (float)base[j * 16 + i] * w[i];
      out[it * 4 + j] = sigmoid_(acc * scale);
    }
  }
}

#ifdef __aarch64__
void dd_neon(float *out, const int8_t *q, const float *w, int iters, float scale) {
  const int32x4_t zero = vdupq_n_s32(0);
  for (int it = 0; it < iters; it++) {
    const int8_t *base = q + (size_t)it * 64;
    for (int j = 0; j < 4; j++) {
      int8x16_t v = vld1q_s8(base + j * 16);
      /* widen 16 x int8 -> 2 x int32x4, then float */
      int16x8_t lo = vmovl_s8(vget_low_s8(v));
      int16x8_t hi = vmovl_s8(vget_high_s8(v));
      int32x4_t a0 = vmovl_s16(vget_low_s16(lo));
      int32x4_t a1 = vmovl_s16(vget_high_s16(lo));
      int32x4_t a2 = vmovl_s16(vget_low_s16(hi));
      int32x4_t a3 = vmovl_s16(vget_high_s16(hi));
      (void)zero;
      float32x4_t x0 = vcvtq_f32_s32(a0), x1 = vcvtq_f32_s32(a1);
      float32x4_t x2 = vcvtq_f32_s32(a2), x3 = vcvtq_f32_s32(a3);
      float32x4_t acc = vmulq_f32(x0, vld1q_f32(w + 0));
      acc = vfmaq_f32(acc, x1, vld1q_f32(w + 4));
      acc = vfmaq_f32(acc, x2, vld1q_f32(w + 8));
      acc = vfmaq_f32(acc, x3, vld1q_f32(w + 12));
      float s = vaddvq_f32(acc) * scale;
      out[it * 4 + j] = sigmoid_(s);
    }
  }
}
#else
void dd_neon(float *out, const int8_t *q, const float *w, int iters, float scale) {
  dd_scalar(out, q, w, iters, scale);
}
#endif
