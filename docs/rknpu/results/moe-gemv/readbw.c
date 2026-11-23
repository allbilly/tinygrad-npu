// Streaming-read ceiling for four A76 cores: how fast can the CPU that runs the expert GEMV read
// a 7.3 MB region (the six selected experts of one layer's projection) at all?
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>
#include <time.h>
#define N (78u<<20)   // the whole 64-expert buffer, so nothing is cached
static unsigned char *W;
static int T = 4;
static volatile unsigned long long SINK;
static void *work(void *arg) {
  int t = (int)(intptr_t)arg;
  size_t lo = (size_t)N * t / T, hi = (size_t)N * (t + 1) / T;
  unsigned long long s = 0;
  for (size_t i = lo; i < hi; i += 64) s += *(volatile unsigned long long *)(W + i);
  SINK += s;
  return NULL;
}
static double now_ms(void){ struct timespec ts; clock_gettime(CLOCK_MONOTONIC,&ts); return ts.tv_sec*1000.0+ts.tv_nsec/1e6; }
int main(int argc, char **argv) {
  int iters = argc > 1 ? atoi(argv[1]) : 10;
  T = argc > 2 ? atoi(argv[2]) : 4;
  W = aligned_alloc(4096, N);
  for (size_t i = 0; i < N; i += 4096) W[i] = (unsigned char)i;
  pthread_t th[8];
  double best = 1e9, tot = 0;
  for (int it = 0; it < iters; it++) {
    double t0 = now_ms();
    for (int t = 0; t < T; t++) pthread_create(&th[t], NULL, work, (void *)(intptr_t)t);
    for (int t = 0; t < T; t++) pthread_join(th[t], NULL);
    double dt = now_ms() - t0;
    tot += dt; if (dt < best) best = dt;
  }
  printf("stream read: median %.2f GB/s  best %.2f GB/s  threads=%d  (7.3 MB layer projection -> %.2f ms)\n",
         N / (tot/iters) / 1e6, N / best / 1e6, T, 7.3e6 / (N / (tot/iters) / 1e3));
  return 0;
}
