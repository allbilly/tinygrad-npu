
typedef float float4 __attribute__((aligned(16), ext_vector_type(4)));
typedef int int4 __attribute__((aligned(16), ext_vector_type(4)));
static inline float4 exp2_4(float4 x) {
  int4 nan = x != x;
  float4 safe = ((x == (float4)__builtin_inff()) | (x == (float4)-__builtin_inff()) | nan) ? (float4)0 : x;
  int4 q = __builtin_convertvector(safe + (safe < 0 ? (float4)-.5f : (float4).5f), int4), q1 = q >> 1;
  float4 s = safe - __builtin_convertvector(q, float4);
  float4 y = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)+0.009618384763598442f)*s)
     +0.055503472685813904f)*s)+0.24022644758224487f)*s)+0.6931471824645996f)*s)+1.0f)
     * __builtin_bit_cast(float4, (q1+127)<<23) * __builtin_bit_cast(float4, (q-q1+127)<<23);
  y = x >= 128 ? (float4)__builtin_inff() : y;
  y = x < -150 ? (float4)0 : y;
  return nan ? (float4)__builtin_nanf("") : y;
}
void swiglu_vec(unsigned char *args) {
  float *out = *(float **)args;
  const float *in = *((const float **)args + 1);
  for (int row = 0; row < 128; row++) {
    const float4 *gate = (const float4 *)(in + (long)row * 12288);
    const float4 *up = (const float4 *)(in + (long)row * 12288 + 6144);
    float4 *dst = (float4 *)(out + (long)row * 6144);
    for (int j = 0; j < 1536; j++) {
      float4 g = gate[j];
      /* The captured source computes (g/(1+exp2(-g*log2e))) * u elementwise, in that order. */
      float4 d = (float4)1.0f + exp2_4(g * (float4)-1.4426950216293335f);
      dst[j] = (g / d) * up[j];
    }
  }
}
