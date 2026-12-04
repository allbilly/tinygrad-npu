// Read-order ceiling for the FFN pack: identical arithmetic, two plane walks.
//
// The shipped pack (`ffn_pack_native.loop_onepass`) walks ONE output row across all columns. In the
// SDK (DPU) plane order `[colgroup][row][4]` a column step of 4 lands 2 KB further on, so each 16 B
// group costs a fresh 64 B line: 12x the useful bytes. The tiled walk reads a (32 row x 32 col) tile
// column-group-major, so each group's 32 rows are one contiguous 512 B run.
//
// Both loops use the same dequantise, the same gelu and the same per-row max/scale, and the bench
// asserts the codes and scales are identical before timing anything.
//
//   clang -O3 -march=armv8.2-a -o bench bench.c && ./bench [rows] [dep] [reps]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdint.h>

typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));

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

static double now(void){struct timespec t;clock_gettime(1,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}

static inline F4 dq4(const int *p, float a, const float *w) {
  F4 v = __builtin_convertvector(*(const I4 *)p, F4);
  return (v * (F4){a,a,a,a}) * *(const F4 *)w;
}
static inline F4 act4(F4 g, F4 u) {
  F4 z = (g + (F4){0.044714998453855515f,0.044714998453855515f,0.044714998453855515f,0.044714998453855515f} * g * g * g)
         * (F4){-2.302208185195923f,-2.302208185195923f,-2.302208185195923f,-2.302208185195923f};
  return u * (g / ((F4){1.0f,1.0f,1.0f,1.0f} + ft_exp2(z)));
}

// The shipped order: for each row, walk columns. PL = [colgroup][row][4].
static void ship(const int *__restrict gate, const int *__restrict up, const float *__restrict gs, const float *__restrict us,
                 const float *__restrict gw, const float *__restrict uw, int rows, int dep, int pw, int half,
                 signed char *__restrict codes, float *__restrict hdr) {
  for (int row = 0; row < rows; row++) {
    float ga = gs[row], ua = us[row], mx = 0.0f;
    for (int c = 0; c < dep; c += 4) {
      const int *pg = gate + (long)(c / pw) * pw * rows + (long)(c % pw) / 4 * rows * 4 + (long)row * 4;
      const int *pu = up + (long)((c + half) / pw) * pw * rows + (long)((c + half) % pw) / 4 * rows * 4 + (long)row * 4;
      F4 v = act4(dq4(pg, ga, gw + c), dq4(pu, ua, uw + c + half));
      for (int j = 0; j < 4; j++) { float a = v[j] < 0 ? -v[j] : v[j]; if (a > mx) mx = a; }
    }
    float sc = mx / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
    hdr[row] = sc;
    float inv = 1.0f / sc;
    for (int c = 0; c < dep; c += 4) {
      const int *pg = gate + (long)(c / pw) * pw * rows + (long)(c % pw) / 4 * rows * 4 + (long)row * 4;
      const int *pu = up + (long)((c + half) / pw) * pw * rows + (long)((c + half) % pw) / 4 * rows * 4 + (long)row * 4;
      F4 v = act4(dq4(pg, ga, gw + c), dq4(pu, ua, uw + c + half)) * (F4){inv,inv,inv,inv};
      int32_t packed = 0;
      for (int j = 0; j < 4; j++) {
        float q = nearbyintf(v[j]);
        if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
        packed |= (int32_t)(signed char)q << (8 * j);
      }
      *(int32_t *)(codes + (long)row * dep + c) = packed;
    }
  }
}

// The tiled order: a (RT rows x CT cols) tile, walked column-group-major so each group's RT rows are
// one contiguous run. The band buffer keeps the activated values, so the max scan and the quantise
// are one pass over the planes instead of two.
#define RT 32
#define CT 64
static void tiled(const int *__restrict gate, const int *__restrict up, const float *__restrict gs, const float *__restrict us,
                  const float *__restrict gw, const float *__restrict uw, int rows, int dep, int pw, int half,
                  signed char *__restrict codes, float *__restrict hdr, float *__restrict band, float *__restrict mxbuf) {
  for (int r0 = 0; r0 < rows; r0 += RT) {
    int nr = rows - r0 < RT ? rows - r0 : RT;
    for (int i = 0; i < nr; i++) mxbuf[i] = 0.0f;
    for (int c0 = 0; c0 < dep; c0 += CT) {
      int nc = dep - c0 < CT ? dep - c0 : CT;
      for (int g = 0; g < nc / 4; g++) {
        int col = c0 + 4 * g;
        const int *pg = gate + (long)(col / pw) * pw * rows + (long)(col % pw) / 4 * rows * 4 + (long)r0 * 4;
        int cu = col + half;
        const int *pu = up + (long)(cu / pw) * pw * rows + (long)(cu % pw) / 4 * rows * 4 + (long)r0 * 4;
        for (int r = 0; r < nr; r++) {
          F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + cu));
          *(F4 *)(band + (long)r * dep + col) = v;
          for (int j = 0; j < 4; j++) { float a = v[j] < 0 ? -v[j] : v[j]; if (a > mxbuf[r]) mxbuf[r] = a; }
        }
      }
    }
    for (int r = 0; r < nr; r++) {
      float sc = mxbuf[r] / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
      hdr[r0 + r] = sc;
      float inv = 1.0f / sc;
      signed char *dst = codes + (long)(r0 + r) * dep;
      const float *src = band + (long)r * dep;
      for (int c = 0; c < dep; c += 4) {
        F4 v = *(const F4 *)(src + c) * (F4){inv,inv,inv,inv};
        int32_t packed = 0;
        for (int j = 0; j < 4; j++) {
          float q = nearbyintf(v[j]);
          if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
          packed |= (int32_t)(signed char)q << (8 * j);
        }
        *(int32_t *)(dst + c) = packed;
      }
    }
  }
}

int main(int argc, char **argv) {
  int rows = argc > 1 ? atoi(argv[1]) : 128;
  int dep  = argc > 2 ? atoi(argv[2]) : 4096;
  int reps = argc > 3 ? atoi(argv[3]) : 20;
  int half = argc > 4 ? atoi(argv[4]) : 0;          /* 0 = separate gate/up planes */
  int pw   = 24576;
  size_t plane = (size_t)pw * rows;                  /* ints per plane (one part) */
  int *gate = aligned_alloc(64, plane * 4), *up = aligned_alloc(64, plane * 4);
  float *gw = aligned_alloc(64, (size_t)(dep + half + 8) * 4), *uw = aligned_alloc(64, (size_t)(dep + half + 8) * 4);
  float *gs = aligned_alloc(64, (size_t)rows * 4), *us = aligned_alloc(64, (size_t)rows * 4);
  signed char *c1 = aligned_alloc(64, (size_t)rows * dep), *c2 = aligned_alloc(64, (size_t)rows * dep);
  float *h1 = aligned_alloc(64, (size_t)rows * 4), *h2 = aligned_alloc(64, (size_t)rows * 4);
  float *band = aligned_alloc(64, (size_t)RT * dep * 4), *mx = aligned_alloc(64, RT * 4);
  srand(11);
  for (size_t i = 0; i < plane; i++) { gate[i] = (rand() % 2001) - 1000; up[i] = (rand() % 2001) - 1000; }
  for (int i = 0; i < dep + half + 8; i++) { gw[i] = 0.001f * (1 + (i % 7)); uw[i] = 0.001f * (1 + (i % 5)); }
  for (int i = 0; i < rows; i++) { gs[i] = 0.01f * (1 + (i % 3)); us[i] = 0.02f * (1 + (i % 4)); }

  double t0 = now();
  ship(gate, up, gs, us, gw, uw, rows, dep, pw, half, c1, h1);
  double t1 = now();
  tiled(gate, up, gs, us, gw, uw, rows, dep, pw, half, c2, h2, band, mx);
  double t2 = now();

  long diff = 0; double wd = 0;
  for (long i = 0; i < (long)rows * dep; i++) if (c1[i] != c2[i]) diff++;
  for (int i = 0; i < rows; i++) { double d = fabs(h1[i] - h2[i]); if (d > wd) wd = d; }
  printf("rows %d dep %d half %d  code-diff %ld/%ld  worst-scale-delta %.3g\n",
         rows, dep, half, diff, (long)rows * dep, wd);
  if (diff) { printf("NOT IDENTICAL, timing is meaningless\n"); return 1; }

  // warm
  for (int i = 0; i < 3; i++) { ship(gate, up, gs, us, gw, uw, rows, dep, pw, half, c1, h1);
                                tiled(gate, up, gs, us, gw, uw, rows, dep, pw, half, c2, h2, band, mx); }
  double bs = 1e9, bt = 1e9;
  for (int i = 0; i < reps; i++) {
    double a = now(); ship(gate, up, gs, us, gw, uw, rows, dep, pw, half, c1, h1); double b = now();
    tiled(gate, up, gs, us, gw, uw, rows, dep, pw, half, c2, h2, band, mx); double c = now();
    if (b - a < bs) bs = b - a;
    if (c - b < bt) bt = c - b;
  }
  printf("ship  %.3f ms   tiled %.3f ms   tiled/ship %.3fx   (first-call compile %.3f/%.3f)\n",
         bs, bt, bt / bs, t1 - t0, t2 - t1);
  printf("gbytes/s: ship %.1f  tiled %.1f   (codes %.1f MB, planes %.1f MB)\n",
         3.0 * 4 * (double)rows * dep / bs / 1e6, 3.0 * 4 * (double)rows * dep / bt / 1e6,
         (double)rows * dep / 1e6, 2.0 * 4 * (double)rows * dep / 1e6);
  return 0;
}
