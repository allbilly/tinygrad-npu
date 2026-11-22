#include <stddef.h>
typedef __fp16 H;
#define D 128
#define ROWS 32
typedef float F4 __attribute__((vector_size(16), aligned(1)));

static inline float exp2_poly(float s) {
  return ((((((0.00015359208919107914f*(s)+0.0013392627006396651f)*(s)
    +0.009618384763598442f)*(s)+0.055503472685813904f)*(s)+0.24022644758224487f)*(s)
    +0.6931471824645996f)*(s)+1.0f);
}
static inline float exp2f_(float x) {
  float q = x < 0.0f ? x - 0.5f : x + 0.5f;
  int qi = (int)q;
  float s = x - (float)qi;
  union { float f; unsigned int i; } u;
  u.f = exp2_poly(s);
  u.i += (unsigned int)qi << 23;
  return u.f;
}
static inline float sigmoid_(float v) { return 1.0f / (1.0f + exp2f_(-v * 1.4426950408889634f)); }

void gdn_norm_gate(void *args) {
  H *out = *(H **)args;
  const float *x = *((const float **)args + 1);
  const float *w = *((const float **)args + 2);
  const float *g = *((const float **)args + 3);
  for (int r = 0; r < ROWS; r++) {
    const float *xr = x + (size_t)r * D;
    const float *gr = g + (size_t)r * D;
    F4 acc = (F4){0, 0, 0, 0};
    for (int d = 0; d < D; d += 4) {
      F4 v = *(const F4 *)(xr + d);
      acc = acc + v * v;
    }
    float s = (acc[0] + acc[1] + acc[2] + acc[3]) * (1.0f / (float)D) + 9.999999974752427e-07f;
    float rinv = 1.0f / __builtin_sqrtf(s);
    H *o = out + (size_t)r * D;
    for (int d = 0; d < D; d += 4) {
      F4 xv = *(const F4 *)(xr + d);
      F4 wv = *(const F4 *)(w + d);
      F4 gv = *(const F4 *)(gr + d);
      F4 y = xv * rinv * wv * (F4){(sigmoid_(gv[0]) * gv[0]), (sigmoid_(gv[1]) * gv[1]), (sigmoid_(gv[2]) * gv[2]), (sigmoid_(gv[3]) * gv[3])};
      o[d + 0] = (H)y[0]; o[d + 1] = (H)y[1]; o[d + 2] = (H)y[2]; o[d + 3] = (H)y[3];
    }
  }
}