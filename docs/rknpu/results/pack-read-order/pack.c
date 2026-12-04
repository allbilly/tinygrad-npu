// A tiled, band-buffered FFN pack that keeps the graph kernel's arithmetic and loop shape.
//
// Two defects in `ffn_pack_native.loop_onepass` are measured, not suspected:
//  1. it walks ONE output row across the columns, and the SDK plane is `[colgroup][row][4]`, so a
//     4-column step lands 2 KB further on: 16 B used per 64 B line;
//  2. its `ft_exp2` is written with `ext_vector_type` intrinsics, which clang scalarises here; the
//     graph's own gelu kernel (`E_524288_3`) writes the same expression as scalar code over three
//     interleaved streams and runs ~3.5x faster per element.
//
// This bench holds (1) fixed by reading a (RT row x CT col) tile column-group-major and staging it
// through an L1 tile buffer, and (2) fixed by writing the scalar expression and letting clang
// vectorise. It asserts the codes and scales are bitwise against the shipped loop before timing.
//
//   clang -O3 -march=armv8.2-a -o pack pack.c -lm && ./pack [rows] [dep] [reps]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdint.h>

static double now(void){struct timespec t;clock_gettime(1,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}

// ---------- the shipped vector transcription, kept verbatim for the bitwise check
typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));
static inline F4 ft_exp2(F4 x) {
  I4 nan = x != x;
  F4 safe = ((x == (F4)__builtin_inff()) | (x == (F4)-__builtin_inff()) | nan) ? (F4){0,0,0,0} : x;
  I4 q = __builtin_convertvector(safe + (safe < 0 ? (F4){-.5f,-.5f,-.5f,-.5f} : (F4){.5f,.5f,.5f,.5f}), I4), q1 = q >> 1;
  F4 s = safe - __builtin_convertvector(q, F4);
  F4 y = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)+0.009618384763598442f)*s)
      +0.055503472685813904f)*s)+0.24022644758224487f)*s)+0.6931471824645996f)*s)+1.0f)
      * __builtin_bit_cast(F4, (q1+127)<<23) * __builtin_bit_cast(F4, (q-q1+127)<<23);
  y = x >= (F4){128,128,128,128} ? (F4){__builtin_inff(),__builtin_inff(),__builtin_inff(),__builtin_inff()} : y;
  y = x < (F4){-150,-150,-150,-150} ? (F4){0,0,0,0} : y;
  return y;
}
static inline F4 ft_act4(F4 g, F4 u) {
  F4 z = (g + (F4){0.044714998453855515f,0.044714998453855515f,0.044714998453855515f,0.044714998453855515f} * g * g * g) * (F4){-2.302208185195923f,-2.302208185195923f,-2.302208185195923f,-2.302208185195923f};
  return u * (g / ((F4){1.0f,1.0f,1.0f,1.0f} + ft_exp2(z)));
}

static void ship(const int *__restrict gate, const int *__restrict up, const float *__restrict gs,
                 const float *__restrict us, const float *__restrict gw, const float *__restrict uw,
                 int rows, int dep, int pw, int half, signed char *__restrict codes, float *__restrict hdr) {
  for (int row = 0; row < rows; row++) {
    float ga = gs[row], ua = us[row], mx = 0.0f;
    for (int c = 0; c < dep; c += 4) {
      const int *pg = gate + (long)(c / pw) * pw * rows + (long)(c % pw) / 4 * rows * 4 + (long)row * 4;
      const int *pu = up + (long)((c + half) / pw) * pw * rows + (long)((c + half) % pw) / 4 * rows * 4 + (long)row * 4;
      F4 v = ft_act4(__builtin_convertvector(*(const I4 *)pg, F4) * (F4){ga,ga,ga,ga} * *(const F4 *)(gw + c),
                     __builtin_convertvector(*(const I4 *)pu, F4) * (F4){ua,ua,ua,ua} * *(const F4 *)(uw + c + half));
      for (int j = 0; j < 4; j++) { float a = v[j] < 0 ? -v[j] : v[j]; if (a > mx) mx = a; }
    }
    float sc = mx / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
    hdr[row] = sc;
    float inv = 1.0f / sc;
    for (int c = 0; c < dep; c += 4) {
      const int *pg = gate + (long)(c / pw) * pw * rows + (long)(c % pw) / 4 * rows * 4 + (long)row * 4;
      const int *pu = up + (long)((c + half) / pw) * pw * rows + (long)((c + half) % pw) / 4 * rows * 4 + (long)row * 4;
      F4 v = ft_act4(__builtin_convertvector(*(const I4 *)pg, F4) * (F4){ga,ga,ga,ga} * *(const F4 *)(gw + c),
                     __builtin_convertvector(*(const I4 *)pu, F4) * (F4){ua,ua,ua,ua} * *(const F4 *)(uw + c + half)) * (F4){inv,inv,inv,inv};
      for (int j = 0; j < 4; j++) {
        float q = nearbyintf(v[j]);
        if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
        codes[(long)row * dep + c + j] = (signed char)q;
      }
    }
  }
}

// ---------- candidate: tiled plane read, scalar expression, band buffer
// exp2 as scalar code, same polynomial and same clamp order as the graph kernel emits
static inline float g_exp2(float x) {
  float alu3 = x;
  int nan = alu3 != alu3;
  float s1 = (alu3 != (float)-__builtin_inff()) ? alu3 : 0.0f;
  float s2 = nan ? 0.0f : s1;
  float s3 = (alu3 != (float)__builtin_inff()) ? s2 : 0.0f;
  float half = (s3 < 0.0f) ? -0.5f : 0.5f;
  int q = (int)(s3 + half);
  int q1 = q >> 1;
  float s = s3 - (float)q;
  float y = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)+0.009618384763598442f)*s)
      +0.055503472685813904f)*s)+0.24022644758224487f)*s)+0.6931471824645996f)*s)+1.0f)
      * __builtin_bit_cast(float, (q1+127)<<23) * __builtin_bit_cast(float, ((q-q1)+127)<<23);
  y = (alu3 < 128.0f) ? y : (float)__builtin_inff();
  y = (alu3 < -150.0f) ? 0.0f : y;
  return nan ? (float)__builtin_nanf("") : y;
}

#define RT 16
#define CT 64
static void band(const int *__restrict gate, const int *__restrict up, const float *__restrict gs,
                 const float *__restrict us, const float *__restrict gw, const float *__restrict uw,
                 int rows, int dep, int pw, int half, signed char *__restrict codes, float *__restrict hdr,
                 float *__restrict aband, float *__restrict mxbuf) {
  for (int r0 = 0; r0 < rows; r0 += RT) {
    int nr = rows - r0 < RT ? rows - r0 : RT;
    for (int i = 0; i < nr; i++) mxbuf[i] = 0.0f;
    for (int c0 = 0; c0 < dep; c0 += CT) {
      int nc = dep - c0 < CT ? dep - c0 : CT;
      for (int g = 0; g < nc; g += 4) {
        int c = c0 + g;
        const int *pg = gate + (long)(c / pw) * pw * rows + (long)(c % pw) / 4 * rows * 4 + (long)r0 * 4;
        int cu = c + half;
        const int *pu = up + (long)(cu / pw) * pw * rows + (long)(cu % pw) / 4 * rows * 4 + (long)r0 * 4;
        for (int r = 0; r < nr; r++) {
          const float ga = gs[r0 + r], ua = us[r0 + r];
          /* the shipped order is (plane * row_scale) * column_scale; keep that association */
          float g0 = (float)pg[4 * r + 0] * ga * gw[c + 0], g1 = (float)pg[4 * r + 1] * ga * gw[c + 1];
          float g2 = (float)pg[4 * r + 2] * ga * gw[c + 2], g3 = (float)pg[4 * r + 3] * ga * gw[c + 3];
          float u0 = (float)pu[4 * r + 0] * ua * uw[cu + 0], u1 = (float)pu[4 * r + 1] * ua * uw[cu + 1];
          float u2 = (float)pu[4 * r + 2] * ua * uw[cu + 2], u3 = (float)pu[4 * r + 3] * ua * uw[cu + 3];
          float z0 = (g0 + 0.044714998453855515f * g0 * g0 * g0) * -2.302208185195923f;
          float z1 = (g1 + 0.044714998453855515f * g1 * g1 * g1) * -2.302208185195923f;
          float z2 = (g2 + 0.044714998453855515f * g2 * g2 * g2) * -2.302208185195923f;
          float z3 = (g3 + 0.044714998453855515f * g3 * g3 * g3) * -2.302208185195923f;
          float v0 = u0 * (g0 / (1.0f + g_exp2(z0))), v1 = u1 * (g1 / (1.0f + g_exp2(z1)));
          float v2 = u2 * (g2 / (1.0f + g_exp2(z2))), v3 = u3 * (g3 / (1.0f + g_exp2(z3)));
          float *row = aband + (long)r * dep + c;
          row[0] = v0; row[1] = v1; row[2] = v2; row[3] = v3;
          float m0 = fabsf(v0), m1 = fabsf(v1), m2 = fabsf(v2), m3 = fabsf(v3);
          float m = m0 > m1 ? m0 : m1; m = m > m2 ? m : m2; m = m > m3 ? m : m3;
          if (m > mxbuf[r]) mxbuf[r] = m;
        }
      }
    }
    for (int r = 0; r < nr; r++) {
      float sc = mxbuf[r] / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
      hdr[r0 + r] = sc;
      float inv = 1.0f / sc;
      const float *src = aband + (long)r * dep;
      signed char *dst = codes + (long)(r0 + r) * dep;
      for (int c = 0; c < dep; c += 4) {
        float q0 = nearbyintf(src[c + 0] * inv), q1 = nearbyintf(src[c + 1] * inv);
        float q2 = nearbyintf(src[c + 2] * inv), q3 = nearbyintf(src[c + 3] * inv);
        if (q0 > 127.0f) q0 = 127.0f; if (q0 < -127.0f) q0 = -127.0f;
        if (q1 > 127.0f) q1 = 127.0f; if (q1 < -127.0f) q1 = -127.0f;
        if (q2 > 127.0f) q2 = 127.0f; if (q2 < -127.0f) q2 = -127.0f;
        if (q3 > 127.0f) q3 = 127.0f; if (q3 < -127.0f) q3 = -127.0f;
        int32_t packed = (int32_t)((uint8_t)(signed char)q0) | ((int32_t)((uint8_t)(signed char)q1) << 8)
                       | ((int32_t)((uint8_t)(signed char)q2) << 16) | ((int32_t)((uint8_t)(signed char)q3) << 24);
        *(int32_t *)(dst + c) = packed;
      }
    }
  }
}

int main(int argc, char **argv) {
  int rows = argc > 1 ? atoi(argv[1]) : 128;
  int dep  = argc > 2 ? atoi(argv[2]) : 4096;
  int reps = argc > 3 ? atoi(argv[3]) : 20;
  int half = 0;                 /* separate gate/up planes: the wide blocks */
  int pw = 24576;
  size_t plane = (size_t)pw * rows;
  int *gate = aligned_alloc(64, plane * 4), *up = aligned_alloc(64, plane * 4);
  float *gw = aligned_alloc(64, (size_t)(dep + 8) * 4), *uw = aligned_alloc(64, (size_t)(dep + 8) * 4);
  float *gs = aligned_alloc(64, (size_t)rows * 4), *us = aligned_alloc(64, (size_t)rows * 4);
  signed char *c1 = aligned_alloc(64, (size_t)rows * dep), *c2 = aligned_alloc(64, (size_t)rows * dep);
  float *h1 = aligned_alloc(64, (size_t)rows * 4), *h2 = aligned_alloc(64, (size_t)rows * 4);
  float *aband = aligned_alloc(64, (size_t)RT * dep * 4), *mx = aligned_alloc(64, RT * 4);
  srand(3);
  for (size_t i = 0; i < plane; i++) { gate[i] = (rand() % 2001) - 1000; up[i] = (rand() % 2001) - 1000; }
  for (int i = 0; i < dep + 8; i++) { gw[i] = 0.001f * (1 + i % 7); uw[i] = 0.001f * (1 + i % 5); }
  for (int i = 0; i < rows; i++) { gs[i] = 0.01f * (1 + i % 3); us[i] = 0.02f * (1 + i % 4); }

  double t0 = now(); ship(gate, up, gs, us, gw, uw, rows, dep, pw, half, c1, h1); double t1 = now();
  band(gate, up, gs, us, gw, uw, rows, dep, pw, half, c2, h2, aband, mx); double t2 = now();
  long diff = 0; double wd = 0;
  for (long i = 0; i < (long)rows * dep; i++) if (c1[i] != c2[i]) diff++;
  for (int i = 0; i < rows; i++) { double d = fabs((double)h1[i] - h2[i]); if (d > wd) wd = d; }
  printf("rows %d dep %d  code-diff %ld/%ld  worst-scale-delta %.3g\n", rows, dep, diff, (long)rows * dep, wd);
  if (diff || wd != 0) { printf("NOT BITWISE -- timing would be meaningless\n"); return 1; }

  for (int i = 0; i < 3; i++) { ship(gate, up, gs, us, gw, uw, rows, dep, pw, half, c1, h1);
                                band(gate, up, gs, us, gw, uw, rows, dep, pw, half, c2, h2, aband, mx); }
  double bs = 1e9, bt = 1e9;
  for (int i = 0; i < reps; i++) {
    double a = now(); ship(gate, up, gs, us, gw, uw, rows, dep, pw, half, c1, h1); double b = now();
    band(gate, up, gs, us, gw, uw, rows, dep, pw, half, c2, h2, aband, mx); double c = now();
    if (b - a < bs) bs = b - a; if (c - b < bt) bt = c - b;
  }
  double el = (double)rows * dep;
  printf("ship %.3f ms (%.2f ns/el)   band %.3f ms (%.2f ns/el)   ratio %.3fx   (compile %.1f/%.1f ms)\n",
         bs, bs * 1e6 / el, bt, bt * 1e6 / el, bt / bs, t1 - t0, t2 - t1);
  return 0;
}
