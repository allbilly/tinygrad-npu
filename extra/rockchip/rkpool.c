/* Four-way work pool, built as a normal shared object.
 *
 * Why a separate .so: kernels compiled by tinygrad's ClangCompiler are loaded with
 * `jit_loader`, which gives file-scope data address 0 on this tree (measured: `&g_x == 0x0`,
 * and stores to it are lost). Statics inside a dlopen'd .so are real, so the pool's state
 * lives here, and the kernel receives rk_run's address as an integer baked into its source --
 * exactly how the reference passes its dispatcher into `rockchip_norm_quantize`.
 *
 * Contract: rk_run(fn, args, groups) calls fn(args, 0, g) for g = 0..split-1, running
 * split-1 of them on parked workers and one on the caller. Returns 0 on success; a nonzero
 * return means the pool could not start and the caller must run every group serially.
 *
 * fn receives (args, unused, group); args is an opaque pointer the kernel builds locally.
 */
typedef unsigned long rk_thread_t;
extern int pthread_create(rk_thread_t *, const void *, void *(*)(void *), void *);
extern int sched_setaffinity(int, unsigned long, const void *);

typedef struct { unsigned long bits[16]; } rk_cpuset;
typedef void (*rk_fn)(void **, int, int);

#define RK_MAX 4
#define RK_WORKERS (RK_MAX - 1)

static struct {
  volatile int seq;      /* incremented by the caller to publish a task */
  volatile int done;     /* incremented by each worker when its group finishes */
  rk_fn fn;
  void **args;
  int group;
} rk_slot[RK_WORKERS];

static rk_thread_t rk_tid[RK_WORKERS];
/* Interval recording, for measuring achieved overlap rather than assuming it. */
extern int clock_gettime(int, void *);
static double rk_t0;
static double rk_start[RK_MAX], rk_end[RK_MAX];
static int rk_cpu[RK_MAX];
extern int sched_getcpu(void);
int rk_group_cpu(int i) { return i >= 0 && i < RK_MAX ? rk_cpu[i] : -1; }
static double rk_now(void) { struct { long s, ns; } t; clock_gettime(1, &t); return t.s * 1e3 + t.ns / 1e6; }
double rk_group_start(int i) { return i >= 0 && i < RK_MAX ? rk_start[i] - rk_t0 : 0; }
double rk_group_end(int i) { return i >= 0 && i < RK_MAX ? rk_end[i] - rk_t0 : 0; }
static volatile int rk_started;
static volatile int rk_failed;
/* Accounting: how often the pool was asked, and how often it declined (caller ran serial). */
static long rk_calls_total, rk_refused_total;
extern long write(int, const void *, unsigned long);
long rk_calls(void) { return rk_calls_total; }
long rk_refused(void) { return rk_refused_total; }
/* Time accounting, accumulated over the process, in nanoseconds. `rk_dispatch` is entry-to-return of
   rk_run (so it contains the wake); `rk_caller` is the caller's own group; `rk_worker[i]` is each
   helper's group. Reading them from Python is exact because this library is a real file loaded by
   path, so a second ctypes.CDLL in the same process shares these statics. */
static volatile long long rk_dispatch_ns, rk_caller_ns, rk_worker_ns[RK_MAX];
long long rk_dispatch_total(void) { return rk_dispatch_ns; }
long long rk_caller_total(void) { return rk_caller_ns; }
long long rk_worker_total(int i) { return (i >= 0 && i < RK_MAX) ? rk_worker_ns[i] : 0; }
void rk_account_reset(void) {
  rk_dispatch_ns = 0; rk_caller_ns = 0;
  for (int i = 0; i < RK_MAX; i++) rk_worker_ns[i] = 0;
}

static void *rk_worker(void *opaque) {
  int idx = (int)(long)opaque;
  /* One distinct core per worker. Allowing every worker on all of 4-7 lets the scheduler
     stack two groups on one core and leave another idle -- measured: two groups on cpu7,
     cpu6 unused, which halves the achieved overlap. The caller keeps 4-7 to itself, so it
     lands on whichever of the four the three workers did not take. */
  rk_cpuset set;
  for (int i = 0; i < 16; i++) set.bits[i] = 0;
  set.bits[0] = 1UL << (4 + idx);
  sched_setaffinity(0, sizeof(set), &set);
  int seen = 0;
  for (;;) {
    /* Bounded spin then wfe: wfe keeps three cores from burning power between kernels
       (the NPU ioctl blocks for hundreds of ms), while the spin keeps the wake latency low
       for back-to-back calls. */
    int spins = 0;
    while (__atomic_load_n(&rk_slot[idx].seq, __ATOMIC_ACQUIRE) == seen) {
      if (++spins > 2000) __asm__ volatile("wfe" ::: "memory");
    }
    seen = __atomic_load_n(&rk_slot[idx].seq, __ATOMIC_ACQUIRE);
    rk_cpu[rk_slot[idx].group] = sched_getcpu();
    rk_start[rk_slot[idx].group] = rk_now();
    double w0 = rk_now();
    rk_slot[idx].fn(rk_slot[idx].args, 0, rk_slot[idx].group);
    rk_worker_ns[rk_slot[idx].group] += (long long)((rk_now() - w0) * 1e6);
    rk_end[rk_slot[idx].group] = rk_now();
    __atomic_fetch_add(&rk_slot[idx].done, 1, __ATOMIC_RELEASE);
  }
}

int rk_run(rk_fn fn, void **args, int groups) {
  if (groups == 0) groups = RK_MAX;   /* the reference's scan passes 0 for "auto" */
  rk_calls_total++;
  rk_t0 = rk_now();
  if (groups > RK_MAX || groups < 1) return -1;
  if (!rk_started) {
    rk_started = 1;
    for (int i = 0; i < RK_WORKERS; i++)
      if (pthread_create(&rk_tid[i], (void *)0, rk_worker, (void *)(long)i) != 0) rk_failed = 1;
  }
  if (rk_failed) { rk_refused_total++; return -1; }
  int workers = groups - 1;
  for (int i = 0; i < workers; i++) {
    rk_slot[i].done = 0;
    rk_slot[i].fn = fn;
    rk_slot[i].args = args;
    rk_slot[i].group = i;
    __atomic_store_n(&rk_slot[i].seq, rk_slot[i].seq + 1, __ATOMIC_RELEASE);
  }
  __asm__ volatile("sev" ::: "memory");
  rk_cpu[groups - 1] = sched_getcpu();
  rk_start[groups - 1] = rk_now();
  double c0 = rk_start[groups - 1];
  fn(args, 0, groups - 1);                     /* the caller runs the last group */
  rk_end[groups - 1] = rk_now();
  rk_caller_ns += (long long)((rk_end[groups - 1] - c0) * 1e6);
  /* Wait by spinning with a periodic `sev`, never by sleeping on `wfe`.
     Measured: a `wfe` wait costs up to **145 us per dispatch** whenever a worker finishes before
     the caller's own part does, because nothing signals the caller's event -- it wakes on the next
     timer interrupt. A no-op part (workers finish instantly) showed the full stall: 0.24 us at one
     group, 39 us at two, 85 at three, 150 at four. The reference's `await_exit` spins with
     `sev` every 64 ticks for the same reason. Spinning is bounded by the work itself, and the
     workers re-enter their own spin/wfe after `done`. */
  for (int i = 0; i < workers; i++) {
    unsigned tick = 0;
    while (__atomic_load_n(&rk_slot[i].done, __ATOMIC_ACQUIRE) == 0) {
      if (!(tick++ & 63)) __asm__ volatile("sev" ::: "memory");
      else __asm__ volatile("" ::: "memory");
    }
  }
  rk_dispatch_ns += (long long)((rk_now() - rk_t0) * 1e6);
  return 0;
}
