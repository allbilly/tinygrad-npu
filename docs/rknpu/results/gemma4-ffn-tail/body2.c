
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
/* The same exp2 the graph emits and `gelu_native` transcribes: same coefficients, same two-factor
   scaling, same clamp order. Copied rather than imported because `gelu_native._MATH` also carries
   `gl_row_range`, and thread_split keys its transform on the first function in a source, so including
   that file made it reprocess this kernel (measured: `gl_row_range` compiled 72 times per prefill,
   107 ms of residual against the 48 ms of activation it replaced). */
static inline F4 ft_exp2(F4 x) {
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

#pragma clang fp contract(off)
static inline F4 ft_dq4(const int *src, float a, const float *w) {
  I4 r = *(const I4 *)src;
  F4 v = __builtin_convertvector(r, F4);
  F4 av = (F4){a, a, a, a};
  return (v * av) * *(const F4 *)w;
}
#pragma clang fp contract(on)

/* `up * (gate / (1 + exp2(z)))` with the graph's folded constants. */
static inline F4 ft_act4(F4 g, F4 u) {
  F4 z = (g + (F4)0.044714998453855515f * g * g * g) * (F4)-2.302208185195923f;
  return u * (g / ((F4)1.0f + ft_exp2(z)));
}

/* The plane buffer is part-blocked by core: the dequantise reads `raw + part*pw*rows + row*pw + j`,
   with `parts=((0,pw),(pw,pw),...)` for one call covering the whole tile. Addressing it as one
   row-major (rows, n) block mixes the parts (measured: max |diff| 10.4 against the control). */
static inline const int *ft_plane(const int *base, int row, int col) {
  return base + (long)(col / 4096) * 4096 * 4 + (long)row * 4096 + (col % 4096);
}
static inline void ft_row(int row, float *out, const int *gate_raw, const int *up_raw,
                          const float *gate_scales, const float *up_scales,
                          const float *gate_w, const float *up_w) {
  F4 *dst = (F4 *)(out + (long)row * 64);
  float ga = gate_scales[row], ua = up_scales[row];
  for (int j = 0; j < 16; j++) {
    int col = 4 * j;
    const int *g = ft_plane(gate_raw, row, col);
    const int *u = ft_plane(up_raw, row, col + 0);
    dst[j] = ft_act4(ft_dq4(g, ga, gate_w + col), ft_dq4(u, ua, up_w + col + 0));
  }
}
void rockchip_ffn_tail_4_64_sep(void *args) {
  float *out = *(float **)args;
  const int *gate_raw = *((const int **)args + 1);
  const int *up_raw = *((const int **)args + 2);
  const float *gate_w = *((const float **)args + 3);
  const float *up_w = *((const float **)args + 4);
  const float *gate_scales = (const float *)1234ULL;
  const float *up_scales = (const float *)1234ULL;  for (int row = 0; row < 4; row++)
    ft_row(row, out, gate_raw, up_raw, gate_scales, up_scales, gate_w, up_w);
}