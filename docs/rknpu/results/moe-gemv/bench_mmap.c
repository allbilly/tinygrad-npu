// Is the in-model 1.7x slowdown the *mapping*? The model reads expert weights from the mmap'd GGUF
// (file-backed, 4K pages); bench_cold used anonymous memory (which can get 2 MB THP). Same kernel,
// same 6-random-experts-per-iteration pattern, only the backing store differs.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <pthread.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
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
      for (int b = 0; b < BLK; b++) acc[e] += (float)dot32((const int8_t*)(base+b*34+2), QX+b*32) * half_at(base+b*34);
    }
    for (int e = 0; e < EXP; e++) OUTV[e][o] = acc[e];
  }
  return NULL;
}
static double now_ms(void){ struct timespec ts; clock_gettime(CLOCK_MONOTONIC,&ts); return ts.tv_sec*1000.0+ts.tv_nsec/1e6; }
int main(int argc, char **argv) {
  int iters = argc > 1 ? atoi(argv[1]) : 22;
  T = argc > 2 ? atoi(argv[2]) : 4;
  const char *path = argc > 3 ? argv[3] : 0;
  if (path) {
    int fd = open(path, O_RDONLY);
    struct stat st; fstat(fd, &st);
    size_t want = (size_t)NEXPERTS*ESTRIDE;
    if ((size_t)st.st_size < want) { fprintf(stderr, "file too small\n"); return 1; }
    W = mmap(0, want, PROT_READ, MAP_PRIVATE, fd, (off_t)((st.st_size/2) & ~4095L));   // a 78 MB window
    printf("mapping: file-backed %s (%zu MB window)\n", path, want>>20);
  } else {
    W = aligned_alloc(4096, (size_t)NEXPERTS*ESTRIDE);
    for (size_t i = 0; i < (size_t)NEXPERTS*ESTRIDE; i++) W[i] = (unsigned char)((i*2654435761u)>>13);
    printf("mapping: anonymous\n");
  }
  for (int i = 0; i < 1280; i++) QX[i] = (int8_t)((i*37)%255 - 127);
  pthread_t th[8];
  double best = 1e9, tot = 0;
  for (int it = 0; it < iters; it++) {
    for (int e = 0; e < EXP; e++) EXPIDX[e] = (it*6 + e*11 + 7) % NEXPERTS;
    double t0 = now_ms();
    for (int t = 0; t < T; t++) pthread_create(&th[t], NULL, work, (void*)(intptr_t)t);
    for (int t = 0; t < T; t++) pthread_join(th[t], NULL);
    double dt = now_ms() - t0; tot += dt; if (dt < best) best = dt;
  }
  double med = tot/iters; printf("checksum %.3f\n", OUTV[0][0]+OUTV[5][OUT-1]);
  printf("median %.3f ms  best %.3f ms  (%.1f GB/s)\n", med, best, (double)EXP*OUT*ROW/med/1e6);
  return 0;
}
