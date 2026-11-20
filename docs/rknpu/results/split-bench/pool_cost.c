/* What does one rk_run dispatch cost, with no work in the parts?
 *
 * The per-kernel split bench reads a flat ~145 us for kernels whose bare cost is 27-60 us, which is
 * either a fixed pool cost or a bug in that harness. This measures the pool alone: a no-op part
 * dispatched 1, 2 and 4 ways, plus a tiny real loop, with the same back-to-back call pattern the
 * benchmark uses (so workers stay warm).
 *
 *   clang -O2 -o pool_cost pool_cost.c ../../../../extra/rockchip/librkpool.so && ./pool_cost
 */
#include <stdio.h>
#include <time.h>

typedef unsigned long ulong;
static double now_us(void) {
  struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
  return (double)t.tv_sec * 1e6 + (double)t.tv_nsec / 1e3;
}

typedef void rk_fn_t(void **, int, int);
extern int rk_run(rk_fn_t *, void **, int);
extern long rk_calls(void);

static volatile unsigned long sink;
static void noop(void **c, int u, int g) { (void)c; (void)u; sink += (ulong)g; }

/* a part with the shape of a split generated kernel: ~7 us of scalar work */
static void small(void **c, int u, int g) {
  (void)c; (void)u;
  unsigned long a = 0x9e3779b97f4a7c15UL * (ulong)(g + 1);
  for (int i = 0; i < 20000; i++) { a ^= a << 13; a ^= a >> 7; a ^= a << 17; }
  sink += a;
}

static void bench(const char *label, rk_fn_t *fn, int groups, int iters) {
  void *args[1] = {0};
  for (int i = 0; i < 50; i++) rk_run(fn, args, groups);          /* warm the workers */
  double best = 1e18;
  for (int r = 0; r < 5; r++) {
    double t0 = now_us();
    for (int i = 0; i < iters; i++) rk_run(fn, args, groups);
    double dt = (now_us() - t0) / iters;
    if (dt < best) best = dt;
  }
  printf("%-28s groups %d  %8.2f us/dispatch\n", label, groups, best);
}

int main(void) {
  for (int g = 1; g <= 4; g++) bench("no-op part", noop, g, 2000);
  for (int g = 1; g <= 4; g++) bench("small part (20k rounds)", small, g, 500);
  printf("rk_run calls total %ld\n", rk_calls());
  return 0;
}
