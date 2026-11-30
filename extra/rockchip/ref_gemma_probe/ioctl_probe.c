/* Reference-run NPU submit observer, injected with LD_PRELOAD.
 *
 * The reference's native replay compiles C that calls libc `ioctl` directly, so a
 * Python-level hook on `rk.DRM_IOCTL_RKNPU_SUBMIT` sees nothing (measured: 0 of 17830
 * submits). This wraps libc `ioctl` instead, keeps the driver's own NPU-busy figure
 * (`hw_elapse_time`, the field our `fused_stats[7]` accumulates) and a monotonic
 * timestamp per submit, and dumps the samples to $PROBE_IOCTL_OUT on SIGUSR2, SIGTERM,
 * SIGINT and normal exit.
 *
 * Why the timestamp matters: `sum(hw)` is device busy and `last-first` is the span it
 * happened in. If the span is close to `sum(hw)` the NPU never waited for the host; if
 * it is much larger, the device was idle between submits and the host is exposed.
 *
 * Request 0x41 is RKNPU_SUBMIT; only that struct is parsed. Field offsets match both
 * the packed Python struct in tinygrad/runtime/autogen/rockchip.py and the kernel's
 * natural-alignment layout (task_number at 12, hw_elapse_time at 48, task obj at 24).
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdarg.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define RKNPU_SUBMIT_NR 0x41
#define MAX_SAMPLES (1u << 21)

static int (*real_ioctl)(int, unsigned long, ...) = NULL;
static int installed = 0;

struct sample { uint64_t ts_ns; int64_t hw_ns; uint32_t tasks; uint32_t core_mask; };
static struct sample *samples = NULL;
static uint32_t nsamples = 0;
static uint64_t sync_count = 0, sync_ns = 0, other_count = 0;
static char out_path[512];

static uint64_t now_ns(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}

static void dump(void) {
  if (!out_path[0] || !samples || nsamples == 0) return;   /* the app process has no NPU: keep the worker's dump */
  FILE *f = fopen(out_path, "w");
  if (!f) return;
  fprintf(f, "{\"submits\":%u,\"syncs\":%llu,\"sync_ns\":%llu,\"other\":%llu,\"samples\":[",
          nsamples, (unsigned long long)sync_count, (unsigned long long)sync_ns,
          (unsigned long long)other_count);
  for (uint32_t i = 0; i < nsamples; i++)
    fprintf(f, "%s[%llu,%lld,%u,%u]", i ? "," : "",
            (unsigned long long)samples[i].ts_ns, (long long)samples[i].hw_ns,
            samples[i].tasks, samples[i].core_mask);
  fprintf(f, "]}\n");
  fclose(f);
}

static void on_signal(int sig) { (void)sig; dump(); }
static void on_term(int sig) { (void)sig; dump(); _exit(0); }
static void at_exit_dump(void) { dump(); }

int ioctl(int fd, unsigned long request, ...) {
  va_list ap;
  void *arg;
  va_start(ap, request);
  arg = va_arg(ap, void *);
  va_end(ap);
  if (!real_ioctl) real_ioctl = dlsym(RTLD_NEXT, "ioctl");
  if (!installed) {
    installed = 1;
    const char *p = getenv("PROBE_IOCTL_OUT");
    if (p) snprintf(out_path, sizeof(out_path), "%s", p);
    samples = calloc(MAX_SAMPLES, sizeof(struct sample));
    atexit(at_exit_dump);
    signal(SIGUSR2, on_signal);
    signal(SIGTERM, on_term);
    signal(SIGINT, on_term);
  }
  uint64_t t0 = now_ns();
  int ret = real_ioctl(fd, request, arg);
  if ((request & 0xffu) == RKNPU_SUBMIT_NR && arg && nsamples < MAX_SAMPLES) {
    const unsigned char *b = (const unsigned char *)arg;
    int64_t hw;
    uint32_t tasks, core_mask;
    memcpy(&tasks, b + 12, 4);
    memcpy(&hw, b + 48, 8);
    memcpy(&core_mask, b + 56, 4);
    samples[nsamples].ts_ns = t0;
    samples[nsamples].hw_ns = hw;
    samples[nsamples].tasks = tasks;
    samples[nsamples].core_mask = core_mask;
    nsamples++;
  } else if ((request & 0xffu) == 0x45) {
    sync_count++;
    sync_ns += now_ns() - t0;
  } else {
    other_count++;
  }
  return ret;
}
