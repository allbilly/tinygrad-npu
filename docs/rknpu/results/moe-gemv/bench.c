// Ceiling check for a hand-written DeepSeekOCR expert GEMV: is an int8-dot body fast enough to matter?
//
// Shape per call, taken from the emitted kernel r_896_6_40_32: 896 outputs x 6 experts x 40 Q8_0
// blocks, each block a 2-byte fp16 scale followed by 32 int8 codes, expert stride 1218560 bytes.
// The generated body is scalar and measures 71.76 ms for 22 calls (3.26 ms/call) after the 4-way
// thread split. This measures the same memory traffic with int8 dot products (SDOT when the target
// has it) and 4 threads, so the decision to write the real kernel rests on a number.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <pthread.h>
#include <arm_neon.h>

#define OUT 896
#define EXP 6
#define BLK 40
#define ROW 1360          // 40 blocks x 34 bytes
#define ESTRIDE 1218560   // one expert's bytes: OUT * ROW
#define NEXPERTS 64

static unsigned char *W;
static int8_t QX[1280];
static float OUTV[EXP][OUT];
static int EXPIDX[EXP] = {7, 56, 1, 20, 34, 59};
static int NTHREADS = 4;

static void quantize(const float *x, int n) {
  float mx = 0;
  for (int i = 0; i < n; i++) { float a = x[i] < 0 ? -x[i] : x[i]; if (a > mx) mx = a; }
  float s = mx / 127.0f;
  if (s == 0) s = 1.0f;
  for (int i = 0; i < n; i++) {
    float v = x[i] / s;
    QX[i] = (int8_t)(v < -127 ? -127 : (v > 127 ? 127 : (v < 0 ? v - 0.5f : v + 0.5f)));
  }
}

static inline int32_t dot32(const int8_t *a, const int8_t *b) {
#if defined(__ARM_FEATURE_DOTPROD)
  int32x4_t acc = vdupq_n_s32(0);
  acc = vdotq_s32(acc, vld1q_s8(a), vld1q_s8(b));
  acc = vdotq_s32(acc, vld1q_s8(a + 16), vld1q_s8(b + 16));
  return vaddvq_s32(acc);
#else
  int16x8_t p0 = vmull_s8(vld1_s8(a), vld1_s8(b));
  int16x8_t p1 = vmull_s8(vld1_s8(a + 8), vld1_s8(b + 8));
  int16x8_t p2 = vmull_s8(vld1_s8(a + 16), vld1_s8(b + 16));
  int16x8_t p3 = vmull_s8(vld1_s8(a + 24), vld1_s8(b + 24));
  int32x4_t s0 = vpadalq_s16(vpaddlq_s16(p0), p1);
  int32x4_t s1 = vpadalq_s16(vpaddlq_s16(p2), p3);
  return vaddvq_s32(vaddq_s32(s0, s1));
#endif
  return 0;
}

static void *work(void *arg) {
  int t = (int)(intptr_t)arg;
  int lo = OUT * t / NTHREADS, hi = OUT * (t + 1) / NTHREADS;
  for (int o = lo; o < hi; o++) {
    float acc[EXP] = {0};
    for (int b = 0; b < BLK; b++) {
      const int8_t *x = QX + b * 32;
      for (int e = 0; e < EXP; e++) {
        const unsigned char *p = W + (size_t)EXPIDX[e] * ESTRIDE + (size_t)o * ROW + b * 34;
        uint16_t h; memcpy(&h, p, 2);
        float s = ((union { uint16_t u; __fp16 f; }){h}).f;
        acc[e] += (float)dot32((const int8_t *)(p + 2), x) * s;
      }
    }
    for (int e = 0; e < EXP; e++) OUTV[e][o] = acc[e];
  }
  return NULL;
}

static double now_ms(void) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

int main(int argc, char **argv) {
  int iters = argc > 1 ? atoi(argv[1]) : 20;
  NTHREADS = argc > 2 ? atoi(argv[2]) : 4;
  W = aligned_alloc(64, (size_t)NEXPERTS * ESTRIDE);
  if (!W) { perror("alloc"); return 1; }
  srand(1);
  for (size_t i = 0; i < (size_t)NEXPERTS * ESTRIDE; i++) W[i] = (unsigned char)(rand() & 0xff);
  float x[1280];
  for (int i = 0; i < 1280; i++) x[i] = (rand() % 2001 - 1000) / 1000.0f;
  quantize(x, 1280);
  pthread_t th[8];
  double best = 1e9, total = 0;
  for (int it = 0; it < iters; it++) {
    double t0 = now_ms();
    for (int t = 0; t < NTHREADS; t++) pthread_create(&th[t], NULL, work, (void *)(intptr_t)t);
    for (int t = 0; t < NTHREADS; t++) pthread_join(th[t], NULL);
    double dt = now_ms() - t0;
    total += dt;
    if (dt < best) best = dt;
  }
  double macs = (double)OUT * EXP * BLK * 32;
  printf("call: median %.3f ms  best %.3f ms  (%.2f GFLOP/s best)  threads=%d  dotprod=%s\n",
         total / iters, best, 2 * macs / best / 1e6, NTHREADS,
#if defined(__ARM_FEATURE_DOTPROD)
         "yes"
#else
         "no"
#endif
  );
  printf("checksum %.6f (to keep the loop honest)\n", OUTV[0][0] + OUTV[5][OUT - 1]);
  return 0;
}
