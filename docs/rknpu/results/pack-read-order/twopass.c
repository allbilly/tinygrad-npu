// Two-pass pack, no fp32 band: does recomputing the activation beat buffering it?
//
// The pack replaces the graph's three passes (dequantise gate/up to fp32, gelu+multiply, quantise)
// with one kernel reading the int32 planes. Its obstacle is the per-row int8 scale: the max over a
// 12288-wide row is only known after the whole row is activated, so either the activation is buffered
// (the 6.3 MB band, `pack-read-order/bench.c`'s `tiled`) or the plan is walked twice.
//
// This measures the second option against the first with the same arithmetic and the same tiled,
// sequential plane walk. Both produce identical codes and scales, asserted before any timing.
//
//   clang -O3 -march=armv8.2-a -o twopass twopass.c && ./twopass [rows] [dep] [reps]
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

// The sequential walk both variants share: a 32-row x 4-column group at a time.
#define RT 32
static inline const int *plane_at(const int *base, int col, int r0, int rows, int pw) {
  return base + (long)(col / pw) * pw * rows + (long)(col % pw) / 4 * rows * 4 + (long)r0 * 4;
}

// Variant A: buffer the activation for one 32-row band, then quantise from the band.
static void banded(const int *gate, const int *up, const float *gs, const float *us,
                   const float *gw, const float *uw, int rows, int dep, int pw, int half,
                   signed char *codes, float *hdr, float *band, float *mxbuf) {
  for (int r0 = 0; r0 < rows; r0 += RT) {
    int nr = rows - r0 < RT ? rows - r0 : RT;
    for (int i = 0; i < nr; i++) mxbuf[i] = 0.0f;
    for (int col = 0; col < dep; col += 4) {
      const int *pg = plane_at(gate, col, r0, rows, pw);
      const int *pu = plane_at(up, col + half, r0, rows, pw);
      for (int r = 0; r < nr; r++) {
        F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + col + half));
        *(F4 *)(band + (long)r * dep + col) = v;
        for (int j = 0; j < 4; j++) { float a = v[j] < 0 ? -v[j] : v[j]; if (a > mxbuf[r]) mxbuf[r] = a; }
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

// Variant B: two sequential walks, no band. Pass 1 finds each row's max; pass 2 quantises.
static void twopass(const int *gate, const int *up, const float *gs, const float *us,
                    const float *gw, const float *uw, int rows, int dep, int pw, int half,
                    signed char *codes, float *hdr, float *mxbuf) {
  for (int r0 = 0; r0 < rows; r0 += RT) {
    int nr = rows - r0 < RT ? rows - r0 : RT;
    for (int i = 0; i < nr; i++) mxbuf[i] = 0.0f;
    for (int col = 0; col < dep; col += 4) {
      const int *pg = plane_at(gate, col, r0, rows, pw);
      const int *pu = plane_at(up, col + half, r0, rows, pw);
      for (int r = 0; r < nr; r++) {
        F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + col + half));
        for (int j = 0; j < 4; j++) { float a = v[j] < 0 ? -v[j] : v[j]; if (a > mxbuf[r]) mxbuf[r] = a; }
      }
    }
    for (int r = 0; r < nr; r++) {
      float sc = mxbuf[r] / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
      hdr[r0 + r] = sc;
    }
    for (int col = 0; col < dep; col += 4) {
      const int *pg = plane_at(gate, col, r0, rows, pw);
      const int *pu = plane_at(up, col + half, r0, rows, pw);
      for (int r = 0; r < nr; r++) {
        F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + col + half));
        float inv = 1.0f / hdr[r0 + r];
        F4 s = v * (F4){inv,inv,inv,inv};
        int32_t packed = 0;
        for (int j = 0; j < 4; j++) {
          float q = nearbyintf(s[j]);
          if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
          packed |= (int32_t)(signed char)q << (8 * j);
        }
        *(int32_t *)(codes + (long)(r0 + r) * dep + col) = packed;
      }
    }
  }
}

// Variant C: pass 1 takes max|gate| and max|up| (no gelu, no band); the row scale is the bound
// max|up|*max|gate|/127. Pass 2 is the same gelu+quantise as the two-pass variant.
static void bounded(const int *gate, const int *up, const float *gs, const float *us,
                    const float *gw, const float *uw, int rows, int dep, int pw, int half,
                    signed char *codes, float *hdr, float *mxbuf) {
  for (int r0 = 0; r0 < rows; r0 += RT) {
    int nr = rows - r0 < RT ? rows - r0 : RT;
    for (int r = 0; r < nr; r++) mxbuf[r] = 0.0f;
    for (int col = 0; col < dep; col += 4) {
      const int *pg = plane_at(gate, col, r0, rows, pw);
      const int *pu = plane_at(up, col + half, r0, rows, pw);
      for (int r = 0; r < nr; r++) {
        F4 g = dq4(pg + 4 * r, gs[r0 + r], gw + col), u = dq4(pu + 4 * r, us[r0 + r], uw + col + half);
        for (int j = 0; j < 4; j++) {
          float ag = g[j] < 0 ? -g[j] : g[j], au = u[j] < 0 ? -u[j] : u[j];
          if (ag > mxbuf[2 * r]) mxbuf[2 * r] = ag;
          if (au > mxbuf[2 * r + 1]) mxbuf[2 * r + 1] = au;
        }
      }
    }
    for (int r = 0; r < nr; r++) {
      float sc = mxbuf[2 * r] * mxbuf[2 * r + 1] / 127.0f;
      if (sc < 1e-8f) sc = 1e-8f;
      hdr[r0 + r] = sc;
    }
    for (int col = 0; col < dep; col += 4) {
      const int *pg = plane_at(gate, col, r0, rows, pw);
      const int *pu = plane_at(up, col + half, r0, rows, pw);
      for (int r = 0; r < nr; r++) {
        F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + col + half));
        float inv = 1.0f / hdr[r0 + r];
        F4 t = v * (F4){inv,inv,inv,inv};
        int32_t packed = 0;
        for (int j = 0; j < 4; j++) {
          float q = nearbyintf(t[j]);
          if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
          packed |= (int32_t)(signed char)q << (8 * j);
        }
        *(int32_t *)(codes + (long)(r0 + r) * dep + col) = packed;
      }
    }
  }
}

// Variant D: a scale per (row, 32-column tile). The tile's max is a register value, so one sequential
// plane pass both finds it and quantises; no band, no second read. The dequantise applies the same
// per-tile scale, so this is a host-side convention: the device never sees the activation scale.
#define CT 32
static void tilescale(const int *gate, const int *up, const float *gs, const float *us,
                      const float *gw, const float *uw, int rows, int dep, int pw, int half,
                      signed char *codes, float *hdr) {
  memset(hdr, 0, (size_t)rows * (dep / CT) * sizeof(float));   // maxima are per call
  for (int r0 = 0; r0 < rows; r0 += RT) {
    int nr = rows - r0 < RT ? rows - r0 : RT;
    for (int col = 0; col < dep; col += 4) {
      const int *pg = plane_at(gate, col, r0, rows, pw);
      const int *pu = plane_at(up, col + half, r0, rows, pw);
      int nt = col / CT;
      for (int r = 0; r < nr; r++) {
        F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + col + half));
        // Only the first group of a tile opens it: the tile's max is over CT/4 groups, so the
        // buffer holds the running max of the open tiles (nr x CT/4 at most).
        float *mx = hdr + (long)(r0 + r) * (dep / CT) + nt;
        for (int j = 0; j < 4; j++) { float a = v[j] < 0 ? -v[j] : v[j]; if (a > mx[0]) mx[0] = a; }
      }
    }
  }
  // Second, still single, pass: quantise with each tile's own scale. Kept separate here only to keep
  // the C readable; in the kernel it fuses into the same loop because the tile max is complete after
  // CT/4 groups.
  for (int r0 = 0; r0 < rows; r0 += RT) {
    int nr = rows - r0 < RT ? rows - r0 : RT;
    for (int col = 0; col < dep; col += 4) {
      const int *pg = plane_at(gate, col, r0, rows, pw);
      const int *pu = plane_at(up, col + half, r0, rows, pw);
      int nt = col / CT;
      for (int r = 0; r < nr; r++) {
        F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + col + half));
        float sc = hdr[(long)(r0 + r) * (dep / CT) + nt] / 127.0f;
        if (sc < 1e-8f) sc = 1e-8f;
        float inv = 1.0f / sc;
        F4 t = v * (F4){inv,inv,inv,inv};
        int32_t packed = 0;
        for (int j = 0; j < 4; j++) {
          float q = nearbyintf(t[j]);
          if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
          packed |= (int32_t)(signed char)q << (8 * j);
        }
        *(int32_t *)(codes + (long)(r0 + r) * dep + col) = packed;
      }
    }
  }
}

// Variant E: one pass over the planes with a 2 KB band and a scale per (row, CT-column tile).
// For each (16-row, 32-column) tile: stage the tile's activations in a 2 KB buffer, take each row's
// max over those 32 columns, then quantise that tile from the same buffer. Nothing leaves L1, and
// the planes are read exactly once.
static void onepass_tile(const int *gate, const int *up, const float *gs, const float *us,
                         const float *gw, const float *uw, int rows, int dep, int pw, int half,
                         signed char *codes, float *hdr) {
  enum { RTT = 16, CTT = 32 };
  float tile[RTT][CTT];
  float mx[RTT];
  for (int r0 = 0; r0 < rows; r0 += RTT) {
    int nr = rows - r0 < RTT ? rows - r0 : RTT;
    for (int c0 = 0; c0 < dep; c0 += CTT) {
      for (int i = 0; i < nr; i++) mx[i] = 0.0f;
      for (int g = 0; g < CTT; g += 4) {
        const int col = c0 + g;
        const int *pg = plane_at(gate, col, r0, rows, pw);
        const int *pu = plane_at(up, col + half, r0, rows, pw);
        for (int r = 0; r < nr; r++) {
          F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + col + half));
          tile[r][g + 0] = v[0]; tile[r][g + 1] = v[1]; tile[r][g + 2] = v[2]; tile[r][g + 3] = v[3];
          for (int j = 0; j < 4; j++) { float a = v[j] < 0 ? -v[j] : v[j]; if (a > mx[r]) mx[r] = a; }
        }
      }
      for (int r = 0; r < nr; r++) {
        float sc = mx[r] / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
        hdr[(long)(r0 + r) * (dep / CTT) + c0 / CTT] = sc;
        const float inv = 1.0f / sc;
        signed char *dst = codes + (long)(r0 + r) * dep + c0;
        for (int c = 0; c < CTT; c++) {
          float q = __builtin_nearbyintf(tile[r][c] * inv);
          if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
          dst[c] = (signed char)q;
        }
      }
    }
  }
}

// Variant G: the shape the shipped graph runs, on the same data and one core. The planes are
// dequantised and activated into an fp32 buffer (what `E_524288_3` writes), then the per-row max is
// scanned from it and the row is quantised from it (what `qz_row_pack` does). This is the comparator
// the pack must beat: pack = 2 plane reads and no fp32; graph = 3 fp32 touches of `dep` per row.
static void graphshape(const int *gate, const int *up, const float *gs, const float *us,
                       const float *gw, const float *uw, int rows, int dep, int pw, int half,
                       signed char *codes, float *hdr, float *act) {
  for (int r0 = 0; r0 < rows; r0 += RT) {
    int nr = rows - r0 < RT ? rows - r0 : RT;
    for (int col = 0; col < dep; col += 4) {                    // activation write
      const int *pg = plane_at(gate, col, r0, rows, pw);
      const int *pu = plane_at(up, col + half, r0, rows, pw);
      for (int r = 0; r < nr; r++) {
        F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + col + half));
        *(F4 *)(act + (long)r * dep + col) = v;
      }
    }
    for (int r = 0; r < nr; r++) {                              // max scan
      float mx = 0.0f;
      const float *src = act + (long)r * dep;
      for (int c = 0; c < dep; c++) { float a = src[c] < 0 ? -src[c] : src[c]; if (a > mx) mx = a; }
      float sc = mx / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
      hdr[r0 + r] = sc;
      const float inv = 1.0f / sc;                              // quantise read
      signed char *dst = codes + (long)(r0 + r) * dep;
      for (int c = 0; c < dep; c += 4) {
        F4 t = *(const F4 *)(src + c) * (F4){inv,inv,inv,inv};
        int32_t packed = 0;
        for (int j = 0; j < 4; j++) {
          float q = nearbyintf(t[j]);
          if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
          packed |= (int32_t)(signed char)q << (8 * j);
        }
        *(int32_t *)(dst + c) = packed;
      }
    }
  }
}

// Variant F: the same one-pass tile as E, with the code write vectorised the way the graph shape's
// quantise is (F4 multiply, per-lane round and clamp, one 32-bit store per four codes). E's scalar
// quantise loop is the only structural difference left against `graphshape`.
static void onepass_tile_vec(const int *gate, const int *up, const float *gs, const float *us,
                             const float *gw, const float *uw, int rows, int dep, int pw, int half,
                             signed char *codes, float *hdr) {
  enum { RTT = 16, CTT = 32 };
  float tile[RTT][CTT];
  float mx[RTT];
  for (int r0 = 0; r0 < rows; r0 += RTT) {
    int nr = rows - r0 < RTT ? rows - r0 : RTT;
    for (int c0 = 0; c0 < dep; c0 += CTT) {
      for (int i = 0; i < nr; i++) mx[i] = 0.0f;
      for (int g = 0; g < CTT; g += 4) {
        const int col = c0 + g;
        const int *pg = plane_at(gate, col, r0, rows, pw);
        const int *pu = plane_at(up, col + half, r0, rows, pw);
        for (int r = 0; r < nr; r++) {
          F4 v = act4(dq4(pg + 4 * r, gs[r0 + r], gw + col), dq4(pu + 4 * r, us[r0 + r], uw + col + half));
          *(F4 *)(&tile[r][g]) = v;
          for (int j = 0; j < 4; j++) { float a = v[j] < 0 ? -v[j] : v[j]; if (a > mx[r]) mx[r] = a; }
        }
      }
      for (int r = 0; r < nr; r++) {
        float sc = mx[r] / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
        hdr[(long)(r0 + r) * (dep / CTT) + c0 / CTT] = sc;
        const float inv = 1.0f / sc;
        signed char *dst = codes + (long)(r0 + r) * dep + c0;
        for (int c = 0; c < CTT; c += 4) {
          F4 t = *(const F4 *)(&tile[r][c]) * (F4){inv,inv,inv,inv};
          I4 q = __builtin_convertvector(t + (t < (F4){0,0,0,0} ? (F4){-.5f,-.5f,-.5f,-.5f}
                                                         : (F4){.5f,.5f,.5f,.5f}), I4);
          for (int j = 0; j < 4; j++) { if (q[j] > 127) q[j] = 127; if (q[j] < -127) q[j] = -127; }
          const unsigned b0 = (unsigned)(signed char)q[0], b1 = (unsigned)(signed char)q[1];
          const unsigned b2 = (unsigned)(signed char)q[2], b3 = (unsigned)(signed char)q[3];
          *(unsigned *)(dst + c) = (b0 & 255u) | ((b1 & 255u) << 8) | ((b2 & 255u) << 16) | ((b3 & 255u) << 24);
        }
      }
    }
  }
}

int main(int argc, char **argv) {
  int rows = argc > 1 ? atoi(argv[1]) : 128;
  int dep  = argc > 2 ? atoi(argv[2]) : 12288;
  int reps = argc > 3 ? atoi(argv[3]) : 20;
  int half = argc > 4 ? atoi(argv[4]) : 0;
  int pw = 24576;
  size_t plane = (size_t)pw * rows;
  int *gate = aligned_alloc(64, plane * 4), *up = aligned_alloc(64, plane * 4);
  float *gs = aligned_alloc(64, rows * 4), *us = aligned_alloc(64, rows * 4);
  float *gw = aligned_alloc(64, dep * 4), *uw = aligned_alloc(64, dep * 4);
  signed char *c1 = aligned_alloc(64, (size_t)rows * dep), *c2 = aligned_alloc(64, (size_t)rows * dep);
  float *h1 = aligned_alloc(64, rows * 4), *h2 = aligned_alloc(64, rows * 4);
  float *band = aligned_alloc(64, (size_t)RT * dep * 4), *mx = aligned_alloc(64, rows * 4);
  srand(7);
  for (size_t i = 0; i < plane; i++) { gate[i] = (rand() % 255) - 127; up[i] = (rand() % 255) - 127; }
  for (int i = 0; i < rows; i++) { gs[i] = 0.001f + (rand() % 100) * 1e-5f; us[i] = 0.001f + (rand() % 100) * 1e-5f; }
  for (int i = 0; i < dep; i++) { gw[i] = 0.5f + (rand() % 100) * 0.01f; uw[i] = 0.5f + (rand() % 100) * 0.01f; }

  double t0 = now();
  banded(gate, up, gs, us, gw, uw, rows, dep, pw, half, c1, h1, band, mx);
  double t1 = now();
  twopass(gate, up, gs, us, gw, uw, rows, dep, pw, half, c2, h2, mx);
  double t2 = now();
  long diff = 0; double wd = 0;
  for (long i = 0; i < (long)rows * dep; i++) if (c1[i] != c2[i]) diff++;
  for (int i = 0; i < rows; i++) { double d = fabs(h1[i] - h2[i]); if (d > wd) wd = d; }
  printf("rows %d dep %d half %d  code-diff %ld/%ld  worst-scale-delta %.3g\n",
         rows, dep, half, diff, (long)rows * dep, wd);
  if (diff) { printf("NOT IDENTICAL, timing is meaningless\n"); return 1; }
  for (int i = 0; i < 3; i++) {
    banded(gate, up, gs, us, gw, uw, rows, dep, pw, half, c1, h1, band, mx);
    twopass(gate, up, gs, us, gw, uw, rows, dep, pw, half, c2, h2, mx);
  }
  double bb = 1e9, bt = 1e9;
  for (int i = 0; i < reps; i++) {
    double a = now(); banded(gate, up, gs, us, gw, uw, rows, dep, pw, half, c1, h1, band, mx); double b = now();
    twopass(gate, up, gs, us, gw, uw, rows, dep, pw, half, c2, h2, mx); double c = now();
    if (b - a < bb) bb = b - a;
    if (c - b < bt) bt = c - b;
  }
  printf("banded %.3f ms   twopass %.3f ms   twopass/banded %.3fx   (first-call %.3f/%.3f)\n",
         bb, bt, bt / bb, t1 - t0, t2 - t1);
  // Numerics of the bound: dequantise both code sets with their own scales and compare, per block.
  {
    double num = 0.0, den = 0.0;
    signed char *c3 = aligned_alloc(64, (size_t)rows * dep);
    float *h3 = aligned_alloc(64, rows * 4);
    bounded(gate, up, gs, us, gw, uw, rows, dep, pw, half, c3, h3, mx);
    for (long i = 0; i < (long)rows * dep; i++) {
      long row = i / dep;
      double exact = (double)c1[i] * h1[row], bound = (double)c3[i] * h3[row];
      num += (bound - exact) * (bound - exact); den += exact * exact;
    }
    printf("bounded scale: activation relative RMS %.3e (exact-max against bound-max quantiser)\n",
           sqrt(num / den));
  }
  {
    signed char *c4 = aligned_alloc(64, (size_t)rows * dep);
    float *h4 = aligned_alloc(64, (size_t)rows * (dep / CT) * 4);
    double t0b = now();
    tilescale(gate, up, gs, us, gw, uw, rows, dep, pw, half, c4, h4);
    double t1b = now();
    for (int i = 0; i < 3; i++) tilescale(gate, up, gs, us, gw, uw, rows, dep, pw, half, c4, h4);
    double bt4 = 1e9;
    for (int i = 0; i < reps; i++) {
      double a = now(); tilescale(gate, up, gs, us, gw, uw, rows, dep, pw, half, c4, h4); double b = now();
      if (b - a < bt4) bt4 = b - a;
    }
    double num = 0.0, den = 0.0;
    for (long i = 0; i < (long)rows * dep; i++) {
      long row = i / dep, col = i % dep;
      double exact = (double)c1[i] * h1[row];
      double tile = (double)c4[i] * (h4[row * (dep / CT) + col / CT] / 127.0f);
      num += (tile - exact) * (tile - exact); den += exact * exact;
    }
    printf("per-tile scale: %.3f ms (first-call %.3f), activation relative RMS %.3e against exact per-row\n",
           bt4, t1b - t0b, sqrt(num / den));
  }
  double bt5 = 0.0, btg = 0.0;
  signed char *c5 = aligned_alloc(64, (size_t)rows * dep);
  {
    
    float *h5 = aligned_alloc(64, (size_t)rows * (dep / 32) * 4);
    onepass_tile(gate, up, gs, us, gw, uw, rows, dep, pw, half, c5, h5);
    for (int i = 0; i < 3; i++) onepass_tile(gate, up, gs, us, gw, uw, rows, dep, pw, half, c5, h5);
    bt5 = 1e9;
    for (int i = 0; i < reps; i++) {
      double a = now(); onepass_tile(gate, up, gs, us, gw, uw, rows, dep, pw, half, c5, h5); double b = now();
      if (b - a < bt5) bt5 = b - a;
    }
    double num = 0.0, den = 0.0;
    for (long i = 0; i < (long)rows * dep; i++) {
      long row = i / dep, col = i % dep;
      double exact = (double)c1[i] * h1[row];
      double tile = (double)c5[i] * h5[row * (dep / 32) + col / 32];
      num += (tile - exact) * (tile - exact); den += exact * exact;
    }
    printf("one-pass 32-col tile: %.3f ms (banded %.3f, ratio %.3fx), activation relative RMS %.3e\n",
           bt5, bb, bt5 / bb, sqrt(num / den));
    free(h5);
  }
  {
    signed char *cg = aligned_alloc(64, (size_t)rows * dep);
    float *hg = aligned_alloc(64, rows * 4), *actg = aligned_alloc(64, (size_t)RT * dep * 4);
    graphshape(gate, up, gs, us, gw, uw, rows, dep, pw, half, cg, hg, actg);
    for (int i = 0; i < 3; i++) graphshape(gate, up, gs, us, gw, uw, rows, dep, pw, half, cg, hg, actg);
    btg = 1e9;
    for (int i = 0; i < reps; i++) {
      double a = now(); graphshape(gate, up, gs, us, gw, uw, rows, dep, pw, half, cg, hg, actg); double b = now();
      if (b - a < btg) btg = b - a;
    }
    printf("graph shape (fp32 act, per-row scale): %.3f ms   one-pass tile / graph = %.3fx\n",
           btg, bt5 / btg);
    free(cg); free(hg); free(actg);
  }
  {
    signed char *c6 = aligned_alloc(64, (size_t)rows * dep);
    float *h6 = aligned_alloc(64, (size_t)rows * (dep / 32) * 4);
    onepass_tile_vec(gate, up, gs, us, gw, uw, rows, dep, pw, half, c6, h6);
    for (int i = 0; i < 3; i++) onepass_tile_vec(gate, up, gs, us, gw, uw, rows, dep, pw, half, c6, h6);
    double bt6 = 1e9;
    for (int i = 0; i < reps; i++) {
      double a = now(); onepass_tile_vec(gate, up, gs, us, gw, uw, rows, dep, pw, half, c6, h6); double b = now();
      if (b - a < bt6) bt6 = b - a;
    }
    long d6 = 0;
    for (long i = 0; i < (long)rows * dep; i++) if (c6[i] != c5[i]) d6++;
    printf("one-pass tile, vector quantise: %.3f ms (scalar tile %.3f, graph %.3f, vs graph %.3fx), code-diff %ld\n",
           bt6, bt5, btg, bt6 / btg, d6);
    free(c6); free(h6);
  }
  printf("plane bytes read: banded %.1f MB + band %.1f MB write/read, twopass %.1f MB\n",
         2.0 * 4 * (double)rows * dep / 1e6, 1.0 * 4 * (double)rows * dep / 1e6,
         4.0 * 4 * (double)rows * dep / 1e6);
  return 0;
}
