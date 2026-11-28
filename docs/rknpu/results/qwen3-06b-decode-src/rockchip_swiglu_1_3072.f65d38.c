
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
/* The same exp2 the graph emits and the reference's kernel uses: same coefficients, same two-factor
   scaling, same clamp order. Only the types are different. */
static inline F4 sw_exp2(F4 x) {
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
/* One row, float4 indices [j0, j1): the same expression `sw_row` runs over all of them. */
static inline void sw_row_range(int row, int half, float *out, const float *in, int j0, int j1) {
  const F4 *gate = (const F4 *)(in + (long)row * 2 * half);
  const F4 *up = (const F4 *)(in + (long)row * 2 * half + half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = j0; j < j1; j++) {
    F4 g = gate[j];
    F4 d = (F4)1.0f + sw_exp2(g * (F4)-1.4426950216293335f);
    dst[j] = (g / d) * up[j];
  }
}
/* One row: gate and up are halves of one contiguous row of 2*half floats. */
static inline void sw_row(int row, int half, float *out, const float *in) {
  const F4 *gate = (const F4 *)(in + (long)row * 2 * half);
  const F4 *up = (const F4 *)(in + (long)row * 2 * half + half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = 0; j < half / 4; j++) {
    F4 g = gate[j];
    F4 d = (F4)1.0f + sw_exp2(g * (F4)-1.4426950216293335f);
    dst[j] = (g / d) * up[j];
  }
}

void rockchip_swiglu_1_3072(void *args) {
  float *out = *(float **)args;
  const float *in = *((const float **)args + 1);
  for (int row = 0; row < 1; row++) sw_row(row, 3072, out, in);
}