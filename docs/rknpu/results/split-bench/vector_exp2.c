/* Vector exp2 / sigmoid / silu for the CPU host (Cortex-A76/A55, RK3588), NEON only.
 *
 * Port of the reference tree's idiom (~/tinygrad/tinygrad/llm/kernels/rockchip_cpu.py,
 * `_vector_exp2_source` / `_vector_sigmoid_source`, and rockchip_sigmoid.c): keep the
 * SAME 7-term polynomial as tinygrad's scalar `exp2`, but evaluate it on four lanes at
 * once and fold the integer part of the argument into the exponent bits, instead of
 * assembling two power-of-two floats per lane.
 *
 *   q  = round-away-from-zero(x)                     (same rule as exp2_scalar)
 *   s  = x - q                                       in [-0.5, 0.5]
 *   y  = P(s)                                        the 7-term polynomial
 *   r  = (int)y + q*0x800000                         ONE bit_cast exponent assembly
 *
 * The whole range decision is one `fmax` of the four |x| lanes against a threshold.
 * Anything past that threshold (saturation, +-inf, NaN, the extreme tails) falls to the
 * scalar guarded path, which is bit-identical to what the generated kernels compute.
 *
 * Freestanding on purpose: no libm, no memcpy, no stdint -- it builds with
 * `-nostdlib -ffreestanding`, which is what the jit_loader'd kernels need. The scalar
 * guarded path is included here too because the A/B harness needs both arms in one
 * shared object; it is a transcription of `exp2_scalar` (extra/rockchip/attn.c) plus
 * the guard order of the generated kernels (`E_2_16_32_4__3337120d.c`, alu fields).
 */

typedef float f4 __attribute__((ext_vector_type(4), aligned(16)));
typedef int i4 __attribute__((ext_vector_type(4), aligned(16)));
typedef __fp16 h4 __attribute__((ext_vector_type(4), aligned(8)));

/* The coefficients are the ones in extra/rockchip/attn.c (EXP2_POLY) and in
 * tinygrad/llm/kernels/rockchip_cpu.py (_EXP2_POLYNOMIAL). Not retuned: the point of
 * this file is output parity with the scalar path, not a better polynomial. */
#define VEC_EXP2_POLY(s) ((((((0.00015359208919107914f * (s) + 0.0013392627006396651f) * (s) \
  + 0.009618384763598442f) * (s) + 0.055503472685813904f) * (s) + 0.24022644758224487f) * (s) \
  + 0.6931471824645996f) * (s) + 1.0f)

#define VEC_LOG2E 1.4426950216293335f

/* Beyond |x| = 125 the single exponent-bit add overflows/underflows the float exponent
 * field, so those lanes must take the scalar path. 0x42fa0000 is the bit pattern of 125.0f.
 * Same bound as the reference tree. */
#define VEC_FAST_BOUND_BITS 0x42fa0000u

/* ---------------------------------------------------------------- scalar guarded path */

/* 1/(1+exp2(-x*log2e)) with the full guard chain, lane by lane. This is what tinygrad's
 * generated kernels emit today, in the same order: NaN/inf -> 0, round, reduce, two
 * power-of-two multiplies, x>=128 -> inf, x<-150 -> 0, NaN -> NaN. */
static inline float vec_exp2_scalar_guarded(float x) {
  int nan = x != x;
  float a = (x != -__builtin_inff()) ? x : 0.0f;
  float b = nan ? 0.0f : a;
  float safe = (x != __builtin_inff()) ? b : 0.0f;
  float h = (safe < 0.0f) ? -0.5f : 0.5f;
  int q = (int)(safe + h);
  int q1 = q >> 1;
  float s = safe - (float)q;
  union { float f; int i; } u, hi, lo;
  u.f = VEC_EXP2_POLY(s);
  hi.i = (q1 + 127) << 23;
  lo.i = (q - q1 + 127) << 23;
  float r = u.f * hi.f * lo.f;
  r = !(x < 128.0f) ? __builtin_inff() : r;   /* the kernel emits ((x<128)==0) */
  r = (x < -150.0f) ? 0.0f : r;
  return nan ? __builtin_nanf("") : r;
}

/* ------------------------------------------------------------------ vector fast path */

/* Any lane at or beyond the bound sends all four to the scalar path. One fmaxv on the
 * magnitude bits; the common case is not taken, so it is the cheap direction. */
static inline int vec_any_big(f4 x) {
  i4 mag = __builtin_bit_cast(i4, x) & (i4)0x7fffffff;
  return __builtin_reduce_max(mag) >= (int)VEC_FAST_BOUND_BITS;
}

/* |x| < 125 on every lane: polynomial + one exponent-bit add, no range selects at all. */
static inline f4 vec_exp2_fast(f4 x) {
  i4 q = __builtin_convertvector(x + (x < (f4)0 ? (f4)-0.5f : (f4)0.5f), i4);
  f4 s = x - __builtin_convertvector(q, f4);
  f4 y = VEC_EXP2_POLY(s);
  i4 shifted = __builtin_bit_cast(i4, y) + q * (i4)0x800000;
  return __builtin_bit_cast(f4, shifted);
}


/* Entry points. `n` need not be a multiple of 4; the tail is scalar. */
void vector_exp2(float *out, const float *in, long n) {
  long t = 0;
  for (; t + 3 < n; t += 4) {
    f4 x;
    __builtin_memcpy(&x, in + t, 16);
    f4 r;
    if (vec_any_big(x)) {
      r[0] = vec_exp2_scalar_guarded(x[0]); r[1] = vec_exp2_scalar_guarded(x[1]);
      r[2] = vec_exp2_scalar_guarded(x[2]); r[3] = vec_exp2_scalar_guarded(x[3]);
    } else r = vec_exp2_fast(x);
    __builtin_memcpy(out + t, &r, 16);
  }
  for (; t < n; t++) out[t] = vec_exp2_scalar_guarded(in[t]);
}

void vector_sigmoid(float *out, const float *in, long n) {
  long t = 0;
  for (; t + 3 < n; t += 4) {
    f4 x;
    __builtin_memcpy(&x, in + t, 16);
    f4 y = x * (-VEC_LOG2E), r;
    if (vec_any_big(y)) {
      r[0] = 1.0f / (1.0f + vec_exp2_scalar_guarded(y[0]));
      r[1] = 1.0f / (1.0f + vec_exp2_scalar_guarded(y[1]));
      r[2] = 1.0f / (1.0f + vec_exp2_scalar_guarded(y[2]));
      r[3] = 1.0f / (1.0f + vec_exp2_scalar_guarded(y[3]));
    } else r = (f4)1.0f / ((f4)1.0f + vec_exp2_fast(y));
    __builtin_memcpy(out + t, &r, 16);
  }
  for (; t < n; t++) out[t] = 1.0f / (1.0f + vec_exp2_scalar_guarded(in[t] * -VEC_LOG2E));
}

void vector_silu(float *out, const float *in, long n) {
  long t = 0;
  for (; t + 3 < n; t += 4) {
    f4 x;
    __builtin_memcpy(&x, in + t, 16);
    f4 y = x * (-VEC_LOG2E), r;
    if (vec_any_big(y)) {
      r[0] = x[0] / (1.0f + vec_exp2_scalar_guarded(y[0]));
      r[1] = x[1] / (1.0f + vec_exp2_scalar_guarded(y[1]));
      r[2] = x[2] / (1.0f + vec_exp2_scalar_guarded(y[2]));
      r[3] = x[3] / (1.0f + vec_exp2_scalar_guarded(y[3]));
    } else r = x / ((f4)1.0f + vec_exp2_fast(y));
    __builtin_memcpy(out + t, &r, 16);
  }
  for (; t < n; t++) out[t] = in[t] / (1.0f + vec_exp2_scalar_guarded(in[t] * -VEC_LOG2E));
}

/* The same three functions through the scalar guarded path only -- the A/B baseline. */
void scalar_exp2(float *out, const float *in, long n) {
  for (long t = 0; t < n; t++) out[t] = vec_exp2_scalar_guarded(in[t]);
}

void scalar_sigmoid(float *out, const float *in, long n) {
  for (long t = 0; t < n; t++) out[t] = 1.0f / (1.0f + vec_exp2_scalar_guarded(in[t] * -VEC_LOG2E));
}

void scalar_silu(float *out, const float *in, long n) {
  for (long t = 0; t < n; t++) out[t] = in[t] / (1.0f + vec_exp2_scalar_guarded(in[t] * -VEC_LOG2E));
}

/* Parity probes used by the harness: the two building blocks, exposed separately. */
void vector_exp2_fast_only(float *out, const float *in, long n) {
  long t = 0;
  for (; t + 3 < n; t += 4) {
    f4 x; __builtin_memcpy(&x, in + t, 16);
    f4 r = vec_exp2_fast(x);
    __builtin_memcpy(out + t, &r, 16);
  }
  for (; t < n; t++) out[t] = vec_exp2_scalar_guarded(in[t]);
}

/* Sigmoid -> fp16 -> fp32, the form a fused kernel's output actually takes. */
void vector_sigmoid_fp16_roundtrip(float *out, const float *in, long n) {
  long t = 0;
  for (; t + 3 < n; t += 4) {
    f4 x; __builtin_memcpy(&x, in + t, 16);
    f4 y = x * (-VEC_LOG2E), r;
    if (vec_any_big(y)) {
      r[0] = 1.0f / (1.0f + vec_exp2_scalar_guarded(y[0]));
      r[1] = 1.0f / (1.0f + vec_exp2_scalar_guarded(y[1]));
      r[2] = 1.0f / (1.0f + vec_exp2_scalar_guarded(y[2]));
      r[3] = 1.0f / (1.0f + vec_exp2_scalar_guarded(y[3]));
    } else r = (f4)1.0f / ((f4)1.0f + vec_exp2_fast(y));
    h4 h = __builtin_convertvector(r, h4);
    f4 back = __builtin_convertvector(h, f4);
    __builtin_memcpy(out + t, &back, 16);
  }
  for (; t < n; t++) {
    float r = 1.0f / (1.0f + vec_exp2_scalar_guarded(in[t] * -VEC_LOG2E));
    out[t] = (float)(__fp16)r;
  }
}

void scalar_sigmoid_fp16_roundtrip(float *out, const float *in, long n) {
  for (long t = 0; t < n; t++) {
    float r = 1.0f / (1.0f + vec_exp2_scalar_guarded(in[t] * -VEC_LOG2E));
    out[t] = (float)(__fp16)r;
  }
}
