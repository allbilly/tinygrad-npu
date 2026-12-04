// Does the microbench's 21 GB/s survive when every iteration reads a DIFFERENT 7.3 MB expert set,
// as the model does (22 layers x 7.3 MB of cold weights per step)? Same inner kernel as mode C.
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
#define ROW 1360
#define ESTRIDE 1218560
#define NEXPERTS 64
static unsigned char *W;
static int8_t QX[1280];
static float OUTV[EXP][OUT];
static int EXPIDX[EXP] = {7, 56, 1, 20, 34, 59};
static int T = 4;
static inline int dot32(const int8_t *a, const int8_t *b) {
  int32x4_t acc = vdupq_n_s32(0);
  acc = vdotq_s32(acc, vld1q_s8(a), vld1q_s8(b));
  acc = vdotq_s32(acc, vld1q_s8(a + 16), vld1q_s8(b + 16));
  return vaddvq_s32(acc);
}
static inline float half_at(const unsigned char *p){ unsigned short h; memcpy(&h,p,2); return (float)__builtin_bit_cast(__fp16,h); }
static void *work(void *arg) {
  int t = (int)(intptr_t)arg;
  int lo = OUT*t/T, hi = OUT*(t+1)/T;
  for (int o = lo; o < hi; o++) { float acc[EXP] = {0};
    for (int e = 0; e < EXP; e++) {
      const unsigned char *base = W + (size_t)EXPIDX[e]*ESTRIDE + (size_t)o*ROW;
      for (int b = 0; b < BLK; b++) { if (b == 0 && o + 2 < hi) __builtin_prefetch(base + 2*ROW, 0, 3); acc[e] += (float)dot32((const int8_t*)(base+b*34+2), QX+b*32) * half_at(base+b*34); }
    }
    for (int e = 0; e < EXP; e++) OUTV[e][o] = acc[e];
  }
  return NULL;
}
static double now_ms(void){ struct timespec ts; clock_gettime(CLOCK_MONOTONIC,&ts); return ts.tv_sec*1000.0+ts.tv_nsec/1e6; }
int main(int argc, char **argv) {
  int iters = argc > 1 ? atoi(argv[1]) : 22;
  T = argc > 2 ? atoi(argv[2]) : 4;
  W = aligned_alloc(64, (size_t)NEXPERTS*ESTRIDE);
  for (size_t i = 0; i < (size_t)NEXPERTS*ESTRIDE; i++) W[i] = (unsigned char)((i*2654435761u)>>13);
  for (int i = 0; i < 1280; i++) QX[i] = (int8_t)((i*37)%255 - 127);
  pthread_t th[8];
  double best = 1e9, tot = 0;
  for (int it = 0; it < iters; it++) {
    for (int e = 0; e < EXP; e++) EXPIDX[e] = (it*6 + e*11 + 7) % NEXPERTS;   // a new cold set every iteration
    double t0 = now_ms();
    for (int t = 0; t < T; t++) pthread_create(&th[t], NULL, work, (void*)(intptr_t)t);
    for (int t = 0; t < T; t++) pthread_join(th[t], NULL);
    double dt = now_ms() - t0; tot += dt; if (dt < best) best = dt;
  }
  double med = tot/iters, macs = (double)OUT*EXP*BLK*32;
  printf("cold sets: median %.3f ms  best %.3f ms  (%.1f GFLOP/s, %.1f GB/s)\n",
         med, best, 2*macs/med/1e6, (double)EXP*OUT*ROW/med/1e6);
  printf("checksum %.3f\n", OUTV[0][0]+OUTV[5][OUT-1]);
  return 0;
}
