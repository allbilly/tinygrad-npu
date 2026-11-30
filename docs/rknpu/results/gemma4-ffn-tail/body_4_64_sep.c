
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
/* The same exp2 the graph emits and the reference's kernel uses: same coefficients, same two-factor
   scaling, same clamp order. Only the types are different. */
static inline F4 gl_exp2(F4 x) {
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
/* One row, float4 indices [j0, j1): the same expression `gl_row` runs over all of them. */
static inline void gl_row_range(int row, int half, float *out, const float *in, int j0, int j1) {
  const F4 *gate = (const F4 *)(in + (long)row * 2 * half);
  const F4 *up = (const F4 *)(in + (long)row * 2 * half + half);
  F4 *dst = (F4 *)(out + (long)row * half);
  for (int j = j0; j < j1; j++) {
    F4 g = gate[j];
    /* `-2.302208185195923f` is -2*sqrt(2/pi)*log2(e): the graph folds log2e into the constant and
       calls exp2, which is why the polynomial is fed the scaled value directly. */
    F4 z = (g + (F4)0.044714998453855515f * g * g * g) * (F4)-2.302208185195923f;
    dst[j] = up[j] * (g / ((F4)1.0f + gl_exp2(z)));
  }
}
/* One row: gate and up are halves of one contiguous row of 2*half floats. */
static inline void gl_row(int row, int half, float *out, const float *in) {
  gl_row_range(row, half, out, in, 0, half / 4);
}

#pragma clang fp contract(off)
static inline F4 ft_dq4(const int *src, float a, const float *w) {
  I4 r = *(const I4 *)src;
  F4 v = __builtin_convertvector(r, F4);
  F4 av = (F4){a, a, a, a};
  return (v * av) * *(const F4 *)w;
}
#pragma clang fp contract(on)

/* `up * (gate / (1 + exp2(z)))` with the graph's folded constants - `gelu_native`'s expression. */
static inline F4 ft_act4(F4 g, F4 u) {
  F4 z = (g + (F4)0.044714998453855515f * g * g * g) * (F4)-2.302208185195923f;
  return u * (g / ((F4)1.0f + gl_exp2(z)));
}

static inline void ft_row(int row, float *out, const int *gate_raw, const int *up_raw,
                          const float *gate_scales, const float *up_scales,
                          const float *gate_w, const float *up_w) {
  const int *g = gate_raw + (long)row * (64);
  const int *u = up_raw + (long)row * (64);
  F4 *dst = (F4 *)(out + (long)row * 64);
  float ga = gate_scales[row], ua = up_scales[row];
  for (int j = 0; j < 16; j++)
    dst[j] = ft_act4(ft_dq4(g + 4 * j, ga, gate_w + 4 * j), ft_dq4(u + 4 * j, ua, up_w + 4 * j));
}
void rockchip_ffn_tail_4_64_sep(void *args) {
  float *out = *(float **)args;
  const int *gate_raw = *((const int **)args + 1);
  const int *up_raw = *((const int **)args + 2);
  /* The per-row activation scales live in the plan's payload header, which is a device-owned
     buffer rather than a Tensor, so its address is baked here the way `logits_native` bakes its
     own payload address. Both halves quantise the same rows of the same activation, so they share
     one payload and one scale vector. */
  const float *gate_scales = (const float *)1234ULL;
  const float *up_scales = (const float *)1234ULL;
  const float *gate_w = *((const float **)args + 5);
  const float *up_w = *((const float **)args + 6);
  for (int row = 0; row < 4; row++)
    ft_row(row, out, gate_raw, up_raw, gate_scales, up_scales, gate_w, up_w);
}