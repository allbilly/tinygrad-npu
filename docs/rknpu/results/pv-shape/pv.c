// PV loop shapes for `attn_headgroup8` at gemma4's prefill geometry.
//
// The shipped hoist (`RK_PVH8D8`) keeps eight query accumulators in `F4 a0[8], a1[8]` and indexes
// them with the loop variable. This bench asks whether that loop is register-resident or spilling,
// and whether the per-query causal `continue` costs more than a select, at the same arithmetic:
// every lane still sums j ascending with the same p*vv product, and a masked-out p is exactly 0.0f
// (a softmax probability is non-negative), so `a + 0.0f*v` is a bitwise no-op.
//
//   clang -O3 -march=armv8.2-a -o pv pv.c -lm && ./pv [reps]
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));
typedef __fp16 H4 __attribute__((aligned(1), ext_vector_type(4)));
typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));

#define CAP 512
#define D_ 256
static double now(void){struct timespec t;clock_gettime(1,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}

// ---- shipped: arrays indexed by the loop variable
static void pv_ship(float *out, const float *sc, const __fp16 *v, int pos, int head_stride) {
  for (int d0 = 0; d0 < D_; d0 += 8) {
    F4 a0[8], a1[8];
    for (int qi = 0; qi < 8; qi++) { a0[qi] = (F4){0,0,0,0}; a1[qi] = (F4){0,0,0,0}; }
    for (int j = 0; j <= pos + 7; j++) {
      const __fp16 *vj = v + (long)j * D_ + d0;
      const F4 vv0 = __builtin_convertvector(*(const H4 *)(vj), F4);
      const F4 vv1 = __builtin_convertvector(*(const H4 *)(vj + 4), F4);
      for (int qi = 0; qi < 8; qi++) {
        if (j > pos + qi) continue;
        const float p = sc[(long)qi * head_stride + j];
        a0[qi] = a0[qi] + (F4){p,p,p,p} * vv0;
        a1[qi] = a1[qi] + (F4){p,p,p,p} * vv1;
      }
    }
    for (int qi = 0; qi < 8; qi++) {
      *(F4 *)(out + (long)qi * head_stride + d0) = a0[qi];
      *(F4 *)(out + (long)qi * head_stride + d0 + 4) = a1[qi];
    }
  }
}

// ---- named accumulators, qi fully unrolled by hand, causal bound as a select
#define FMA(Q) do { const float p = sc[(long)(Q) * head_stride + j]; \
                    F4 pv = (F4){p,p,p,p}; \
                    b##Q##0 = b##Q##0 + pv * vv0; b##Q##1 = b##Q##1 + pv * vv1; } while (0)
static void pv_named(float *out, const float *sc, const __fp16 *v, int pos, int head_stride) {
  for (int d0 = 0; d0 < D_; d0 += 8) {
    F4 b00=(F4){0,0,0,0}, b01=(F4){0,0,0,0}, b10=(F4){0,0,0,0}, b11=(F4){0,0,0,0},
       b20=(F4){0,0,0,0}, b21=(F4){0,0,0,0}, b30=(F4){0,0,0,0}, b31=(F4){0,0,0,0},
       b40=(F4){0,0,0,0}, b41=(F4){0,0,0,0}, b50=(F4){0,0,0,0}, b51=(F4){0,0,0,0},
       b60=(F4){0,0,0,0}, b61=(F4){0,0,0,0}, b70=(F4){0,0,0,0}, b71=(F4){0,0,0,0};
    for (int j = 0; j <= pos + 7; j++) {
      const __fp16 *vj = v + (long)j * D_ + d0;
      const F4 vv0 = __builtin_convertvector(*(const H4 *)(vj), F4);
      const F4 vv1 = __builtin_convertvector(*(const H4 *)(vj + 4), F4);
      // one select per query: p is non-negative, so a zero p is an exact no-op
      if (j <= pos + 0) FMA(0);
      if (j <= pos + 1) FMA(1);
      if (j <= pos + 2) FMA(2);
      if (j <= pos + 3) FMA(3);
      if (j <= pos + 4) FMA(4);
      if (j <= pos + 5) FMA(5);
      if (j <= pos + 6) FMA(6);
      FMA(7);
    }
    *(F4 *)(out + 0 * head_stride + d0) = b00; *(F4 *)(out + 0 * head_stride + d0 + 4) = b01;
    *(F4 *)(out + 1 * head_stride + d0) = b10; *(F4 *)(out + 1 * head_stride + d0 + 4) = b11;
    *(F4 *)(out + 2 * head_stride + d0) = b20; *(F4 *)(out + 2 * head_stride + d0 + 4) = b21;
    *(F4 *)(out + 3 * head_stride + d0) = b30; *(F4 *)(out + 3 * head_stride + d0 + 4) = b31;
    *(F4 *)(out + 4 * head_stride + d0) = b40; *(F4 *)(out + 4 * head_stride + d0 + 4) = b41;
    *(F4 *)(out + 5 * head_stride + d0) = b50; *(F4 *)(out + 5 * head_stride + d0 + 4) = b51;
    *(F4 *)(out + 6 * head_stride + d0) = b60; *(F4 *)(out + 6 * head_stride + d0 + 4) = b61;
    *(F4 *)(out + 7 * head_stride + d0) = b70; *(F4 *)(out + 7 * head_stride + d0 + 4) = b71;
  }
}

int main(int argc, char **argv) {
  int reps = argc > 1 ? atoi(argv[1]) : 20;
  int pos = 120;                      // worst block: 128 keys visible
  const int TOK = 128, H = 8, NH = 2; // two heads per pool group, as the split gives
  float *sc = aligned_alloc(64, (long)8 * CAP * 4);
  float *o1 = aligned_alloc(64, (long)8 * CAP * 4), *o2 = aligned_alloc(64, (long)8 * CAP * 4);
  __fp16 *v = aligned_alloc(64, (long)CAP * D_ * 2);
  srand(5);
  for (int j = 0; j < CAP; j++) for (int qi = 0; qi < 8; qi++) sc[(long)qi * CAP + j] = (float)(rand() % 1000) / 1000.0f;
  for (long i = 0; i < (long)CAP * D_; i++) v[i] = (__fp16)(((rand() % 2000) - 1000) / 1000.0f);
  memset(o1, 0, (long)8 * CAP * 4); memset(o2, 0, (long)8 * CAP * 4);

  // one GPU-equivalent unit of work: NH heads (2) x TOK/8 blocks (16)
  double best1 = 1e9, best2 = 1e9;
  for (int r = 0; r < reps + 3; r++) {
    double t = now();
    for (int t2 = 0; t2 < NH; t2++) for (int i = 0; i < TOK; i += 8) pv_ship(o1, sc, v, pos, CAP);
    double a = now() - t;
    t = now();
    for (int t2 = 0; t2 < NH; t2++) for (int i = 0; i < TOK; i += 8) pv_named(o2, sc, v, pos, CAP);
    double b = now() - t;
    if (r >= 3) { if (a < best1) best1 = a; if (b < best2) best2 = b; }
  }
  long diff = 0; double worst = 0;
  for (long i = 0; i < (long)8 * CAP; i++) {
    if (memcmp(&o1[i], &o2[i], 4)) diff++;
    double d = fabs((double)o1[i] - (double)o2[i]); if (d > worst) worst = d;
  }
  printf("pv_ship %.3f ms   pv_named %.3f ms   ratio %.3fx   floats differing %ld  worst %.3g\n",
         best1, best2, best2 / best1, diff, worst);
  double flop = 2.0 * 8 * (double)(pos + 8) * D_ * 2.0 * (TOK / 8) * NH;
  printf("GFLOP/s: ship %.1f  named %.1f   (%.3f GFLOP per 35-call-equivalent x%.1f)\n",
         flop / best1 / 1e6, flop / best2 / 1e6, flop / 1e9, 35.0);
  return 0;
}
