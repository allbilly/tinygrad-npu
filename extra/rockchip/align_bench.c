/* Does the +2-byte code offset in the 34-byte Q8 block cost throughput on A76?
 *
 * The DSOCR expert GEMM runs at 86.8 GFLOP/s against a 289 GFLOP/s four-core sdot peak. Its weight loads
 * are all at `p + 2` because `pack_q8` interleaves a 2-byte fp16 scale with the 32 codes, so every vld1q
 * is 2-byte misaligned. This isolates that one variable: the same 8 x vdotq inner body, once from aligned
 * pointers and once from pointers offset by 2, over the same working set.
 *
 *   clang -O2 -march=native -o /tmp/align_bench extra/rockchip/align_bench.c && /tmp/align_bench
 */
#include <arm_neon.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BLOCKS 40          /* k=1280 -> 40 Q8 blocks, as the down projection */
#define PAIRS  12          /* c, the routed pairs per expert */

static double now_ms(void) {
  struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

/* One row of one expert: BLOCKS blocks of 32 codes, against PAIRS activation rows. */
static long long body(const int8_t *row_aligned, const int8_t *act, int reps) {
  long long sink = 0;
  for (int r = 0; r < reps; r++) {
    for (int b = 0; b < BLOCKS; b += 4) {
      const int8_t *p0 = row_aligned + b * 32, *p1 = p0 + 32, *p2 = p1 + 32, *p3 = p2 + 32;
      for (int i = 0; i < PAIRS; i++) {
        const int8_t *v = act + i * BLOCKS * 32 + b * 32;
        int32x4_t d0 = vdupq_n_s32(0), d1 = d0, d2 = d0, d3 = d0;
        d0 = vdotq_s32(d0, vld1q_s8(p0),      vld1q_s8(v));
        d0 = vdotq_s32(d0, vld1q_s8(p0 + 16), vld1q_s8(v + 16));
        d1 = vdotq_s32(d1, vld1q_s8(p1),      vld1q_s8(v + 32));
        d1 = vdotq_s32(d1, vld1q_s8(p1 + 16), vld1q_s8(v + 48));
        d2 = vdotq_s32(d2, vld1q_s8(p2),      vld1q_s8(v + 64));
        d2 = vdotq_s32(d2, vld1q_s8(p2 + 16), vld1q_s8(v + 80));
        d3 = vdotq_s32(d3, vld1q_s8(p3),      vld1q_s8(v + 96));
        d3 = vdotq_s32(d3, vld1q_s8(p3 + 16), vld1q_s8(v + 112));
        d0 = vaddq_s32(vaddq_s32(d0, d1), vaddq_s32(d2, d3));
        sink += vaddvq_s32(d0);
      }
    }
  }
  return sink;
}

/* Same body, but with the pair count as a RUNTIME value and the accumulators in an array - which is
 * what the shipped kernel does with `acc[{pairs}]`/`facc[{pairs}]` indexed by a runtime `c`. */
static long long body_var(const int8_t *row, const int8_t *act, int reps, int c) {
  long long sink = 0;
  float acc[64];
  for (int r = 0; r < reps; r++) {
    for (int b = 0; b < BLOCKS; b += 4) {
      const int8_t *p0 = row + b * 32, *p1 = p0 + 32, *p2 = p1 + 32, *p3 = p2 + 32;
      for (int i = 0; i < c; i++) acc[i] = 0.0f;
      for (int i = 0; i < c; i++) {
        const int8_t *v = act + i * BLOCKS * 32 + b * 32;
        int32x4_t d0 = vdupq_n_s32(0), d1 = d0, d2 = d0, d3 = d0;
        d0 = vdotq_s32(d0, vld1q_s8(p0),      vld1q_s8(v));
        d0 = vdotq_s32(d0, vld1q_s8(p0 + 16), vld1q_s8(v + 16));
        d1 = vdotq_s32(d1, vld1q_s8(p1),      vld1q_s8(v + 32));
        d1 = vdotq_s32(d1, vld1q_s8(p1 + 16), vld1q_s8(v + 48));
        d2 = vdotq_s32(d2, vld1q_s8(p2),      vld1q_s8(v + 64));
        d2 = vdotq_s32(d2, vld1q_s8(p2 + 16), vld1q_s8(v + 80));
        d3 = vdotq_s32(d3, vld1q_s8(p3),      vld1q_s8(v + 96));
        d3 = vdotq_s32(d3, vld1q_s8(p3 + 16), vld1q_s8(v + 112));
        d0 = vaddq_s32(vaddq_s32(d0, d1), vaddq_s32(d2, d3));
        acc[i] += (float)vaddvq_s32(d0);
      }
    }
    for (int i = 0; i < c; i++) sink += (long long)acc[i];
  }
  return sink;
}

/* The shipped kernel's full per-(pair, block-group) tail: four scales, four cross-lane adds and four
 * multiplies folded into one accumulator, which the arms above omit. */
static long long body_tail(const int8_t *row, const int8_t *act, const float *scl, int reps, int c) {
  long long sink = 0;
  float acc[64];
  for (int r = 0; r < reps; r++) {
    for (int b = 0; b < BLOCKS; b += 4) {
      const int8_t *p0 = row + b * 32, *p1 = p0 + 32, *p2 = p1 + 32, *p3 = p2 + 32;
      const float s0 = scl[b], s1 = scl[b + 1], s2 = scl[b + 2], s3 = scl[b + 3];
      for (int i = 0; i < c; i++) acc[i] = 0.0f;
      for (int i = 0; i < c; i++) {
        const int8_t *v = act + i * BLOCKS * 32 + b * 32;
        int32x4_t d0 = vdupq_n_s32(0), d1 = d0, d2 = d0, d3 = d0;
        d0 = vdotq_s32(d0, vld1q_s8(p0),      vld1q_s8(v));
        d0 = vdotq_s32(d0, vld1q_s8(p0 + 16), vld1q_s8(v + 16));
        d1 = vdotq_s32(d1, vld1q_s8(p1),      vld1q_s8(v + 32));
        d1 = vdotq_s32(d1, vld1q_s8(p1 + 16), vld1q_s8(v + 48));
        d2 = vdotq_s32(d2, vld1q_s8(p2),      vld1q_s8(v + 64));
        d2 = vdotq_s32(d2, vld1q_s8(p2 + 16), vld1q_s8(v + 80));
        d3 = vdotq_s32(d3, vld1q_s8(p3),      vld1q_s8(v + 96));
        d3 = vdotq_s32(d3, vld1q_s8(p3 + 16), vld1q_s8(v + 112));
        acc[i] += (float)vaddvq_s32(d0) * s0 + (float)vaddvq_s32(d1) * s1
                + (float)vaddvq_s32(d2) * s2 + (float)vaddvq_s32(d3) * s3;
      }
    }
    for (int i = 0; i < c; i++) sink += (long long)acc[i];
  }
  return sink;
}

int main(void) {
  /* rows x 4 blocks-in-flight x 32 codes, with 34-byte striding emulated by a 2-byte prefix */
  const int N = 20000;                       /* rows to iterate: enough to dominate cache */
  size_t row_bytes = BLOCKS * 34;
  uint8_t *heap = aligned_alloc(64, (size_t)N * row_bytes + 64);
  memset(heap, 1, (size_t)N * row_bytes + 64);
  int8_t *act = aligned_alloc(64, (size_t)PAIRS * BLOCKS * 32);
  memset(act, 3, (size_t)PAIRS * BLOCKS * 32);

  /* aligned arm: treat the codes as if the scale were elsewhere (offset 0) */
  double t0 = now_ms();
  long long s0 = 0;
  for (int r = 0; r < N; r++) s0 += body((const int8_t *)(heap + (size_t)r * row_bytes), act, 1);
  double aligned = now_ms() - t0;

  /* misaligned arm: every code pointer shifted by the 2-byte scale, exactly as the kernel does */
  t0 = now_ms();
  long long s1 = 0;
  for (int r = 0; r < N; r++) s1 += body((const int8_t *)(heap + (size_t)r * row_bytes + 2), act, 1);
  double shifted = now_ms() - t0;

  double mac = (double)N * BLOCKS * 32 * PAIRS;      /* MACs per arm */
  printf("rows %d, %.1f M MAC per arm\n", N, mac / 1e6);
  printf("aligned   %7.2f ms  %6.1f GFLOP/s\n", aligned, 2 * mac / aligned / 1e6);
  printf("offset+2  %7.2f ms  %6.1f GFLOP/s\n", shifted, 2 * mac / shifted / 1e6);
  printf("ratio offset/aligned %.3fx  (sink %lld/%lld)\n", shifted / aligned, s0, s1);

  /* compile-time c vs runtime c, same arithmetic and same bytes */
  const int C = 12;
  t0 = now_ms();
  long long s2 = 0;
  for (int r = 0; r < N; r++) s2 += body((const int8_t *)(heap + (size_t)r * row_bytes + 2), act, 1);
  double compile_c = now_ms() - t0;
  t0 = now_ms();
  long long s3 = 0;
  for (int r = 0; r < N; r++) s3 += body_var((const int8_t *)(heap + (size_t)r * row_bytes + 2), act, 1, C);
  double runtime_c = now_ms() - t0;
  printf("compile-time c %7.2f ms  %6.1f GFLOP/s\n", compile_c, 2 * mac / compile_c / 1e6);
  printf("runtime c      %7.2f ms  %6.1f GFLOP/s\n", runtime_c, 2 * mac / runtime_c / 1e6);
  printf("ratio runtime/compile %.3fx  (sink %lld/%lld)\n", runtime_c / compile_c, s2, s3);

  /* faithful to the kernel: runtime c AND the four-scale tail */
  float scl[BLOCKS];
  for (int i = 0; i < BLOCKS; i++) scl[i] = 0.001f * (float)(i + 1);
  t0 = now_ms();
  long long s4 = 0;
  for (int r = 0; r < N; r++) s4 += body_tail((const int8_t *)(heap + (size_t)r * row_bytes + 2), act, scl, 1, C);
  double tail = now_ms() - t0;
  printf("runtime c + scale tail %7.2f ms  %6.1f GFLOP/s\n", tail, 2 * mac / tail / 1e6);
  printf("ratio tail/runtime-c %.3fx  (sink %lld)\n", tail / runtime_c, s4);
  free(heap); free(act);
  return 0;
}
