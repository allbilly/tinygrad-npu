

typedef float F4 __attribute__((aligned(16), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(16), ext_vector_type(4)));
static inline F4 g_exp2(F4 x) {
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
/* one row of `half` outputs; `stride` is the gate buffer's row stride (2*half when fused) */
static inline void g_row(int row, int half, int stride, float *out, const float *in) {
  const F4 *gate = (const F4 *)(in + (long)row * stride);
  const F4 *up = (const F4 *)(in + (long)row * stride + half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = 0; j < half / 4; j++) {
    F4 g = gate[j];
    F4 z = (g + (F4)0.044714998453855515f * g * g * g) * (F4)-2.302208185195923f;
    dst[j] = up[j] * (g / ((F4)1.0f + g_exp2(z)));
  }
}
void fused128(unsigned char *args) {
  float *out = *(float **)args;
  const float *in = *((const float **)args + 1);
  for (int row = 0; row < 128; row++) g_row(row, 6144, 12288, out, in);
}
/* gate and up in two separate buffers, exactly what a split fused gate/up hands over */
static inline void g2_row(int row, int half, float *out, const float *gate, const float *up) {
  const F4 *g4 = (const F4 *)(gate + (long)row * half);
  const F4 *u4 = (const F4 *)(up + (long)row * half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = 0; j < half / 4; j++) {
    F4 g = g4[j];
    F4 z = (g + (F4)0.044714998453855515f * g * g * g) * (F4)-2.302208185195923f;
    dst[j] = u4[j] * (g / ((F4)1.0f + g_exp2(z)));
  }
}
void separate(unsigned char *args) {
  float *out = *(float **)args;
  const float *gate = *((const float **)args + 1);
  const float *up = *((const float **)args + 2);
  for (int row = 0; row < 128; row++) g2_row(row, 12288, out, gate, up);
}
