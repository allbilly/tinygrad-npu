#define ROWS_D 128
#define HALF_D 12288

typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
static inline F4 pk_exp2(F4 x) {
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
static inline void pk_row(int row, float *out, const float *g, const float *u) {
  const F4 *g4 = (const F4 *)(g + (long)row*HALF_D);
  const F4 *u4 = (const F4 *)(u + (long)row*HALF_D);
  F4 *dst = (F4 *)(out + (long)row*HALF_D);
  for (int j = 0; j < HALF_D/4; j++) {
    F4 gv = g4[j];
    F4 z = (gv + (F4)0.044714998453855515f * gv * gv * gv) * (F4)-2.302208185195923f;
    dst[j] = u4[j] * (gv / ((F4)1.0f + pk_exp2(z)));
  }
}
