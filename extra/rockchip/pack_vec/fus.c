#define ROWS_D 128
#define HALF_D 12288

typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
#pragma clang fp contract(off)
static inline float fq(const int *src, float a, const float *w, int j) {
  return (float)src[j] * a * w[j];
}
#pragma clang fp contract(on)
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
typedef struct { const int *rawg, *rawu; const float *a, *wg, *wu; float *out; } Args;
void pack_one(unsigned char *argsp) {
  Args *p = (Args *)argsp;
  for (int row = 0; row < ROWS_D; row++) {
    F4 *dst = (F4 *)(p->out + (long)row*HALF_D);
    const int *rg = p->rawg + (long)row*HALF_D, *ru = p->rawu + (long)row*HALF_D;
    for (int j = 0; j < HALF_D/4; j++) {
      /* dequantise both halves lane by lane, then the same vector GELU */
      float g0 = fq(rg, p->a[row], p->wg, 4*j+0), g1 = fq(rg, p->a[row], p->wg, 4*j+1);
      float g2 = fq(rg, p->a[row], p->wg, 4*j+2), g3 = fq(rg, p->a[row], p->wg, 4*j+3);
      float u0 = fq(ru, p->a[row], p->wu, 4*j+0), u1 = fq(ru, p->a[row], p->wu, 4*j+1);
      float u2 = fq(ru, p->a[row], p->wu, 4*j+2), u3 = fq(ru, p->a[row], p->wu, 4*j+3);
      F4 gv = (F4){g0, g1, g2, g3}, uv = (F4){u0, u1, u2, u3};
      F4 z = (gv + (F4)0.044714998453855515f * gv * gv * gv) * (F4)-2.302208185195923f;
      dst[j] = uv * (gv / ((F4)1.0f + pk_exp2(z)));
    }
  }
}
