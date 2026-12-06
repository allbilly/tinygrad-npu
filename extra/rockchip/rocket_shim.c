// SPDX-License-Identifier: MIT
// Host bridge from the fused INT8 wrapper's vendor submit/sync calls to the mainline Linux 6.18
// rocket UAPI. The generated kernel calls these through function pointers in its parameter block,
// so the JIT needs no external symbol resolution.
#include <errno.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include <time.h>

unsigned long long rk_last_prep_ns, rk_last_fini_ns, rk_total_prep_ns, rk_total_fini_ns;

static unsigned long long rk_now_ns(void) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return (unsigned long long)ts.tv_sec * 1000000000ULL + ts.tv_nsec;
}

struct rk_vendor_task {
  uint32_t flags, op_idx, enable_mask, int_mask, int_clear, int_status;
  uint32_t regcfg_amount, regcfg_offset;
  uint64_t regcmd_addr;
} __attribute__((packed));

struct rk_rocket_task { uint32_t regcmd, count; };
struct rk_rocket_job {
  uint64_t tasks, in_bos, out_bos;
  uint32_t task_count, task_size, in_count, out_count;
};
struct rk_rocket_submit { uint64_t jobs; uint32_t job_count, job_size; uint64_t reserved; };
struct rk_rocket_prep { uint32_t handle, reserved; int64_t timeout_ns; };
struct rk_rocket_fini { uint32_t handle, reserved; };

#define RK_IOCTL(nr, t) ((1u << 30) | ((uint32_t)sizeof(t) << 16) | ((uint32_t)'d' << 8) | (nr))
#define RK_SUBMIT RK_IOCTL(0x41, struct rk_rocket_submit)
#define RK_PREP   RK_IOCTL(0x42, struct rk_rocket_prep)
#define RK_FINI   RK_IOCTL(0x43, struct rk_rocket_fini)

int rk_rocket_submit(int fd, unsigned long task_addr, int n_tasks,
                     const unsigned *in, int n_in, const unsigned *out, int n_out) {
  struct rk_rocket_task tasks[64];
  if (n_tasks < 1 || n_tasks > 64 || n_in < 0 || n_in > 8 || n_out < 0 || n_out > 8) return -EINVAL;
  const struct rk_vendor_task *vt = (const struct rk_vendor_task *)task_addr;
  for (int i = 0; i < n_tasks; i++) {
    tasks[i].regcmd = (uint32_t)vt[i].regcmd_addr;
    tasks[i].count = vt[i].regcfg_amount;
  }
  struct rk_rocket_job job = {
    .tasks = (uint64_t)(uintptr_t)tasks,
    .in_bos = (uint64_t)(uintptr_t)in,
    .out_bos = (uint64_t)(uintptr_t)out,
    .task_count = (uint32_t)n_tasks,
    .task_size = (uint32_t)sizeof(struct rk_rocket_task),
    .in_count = (uint32_t)n_in,
    .out_count = (uint32_t)n_out,
  };
  struct rk_rocket_submit submit = {
    .jobs = (uint64_t)(uintptr_t)&job,
    .job_count = 1,
    .job_size = (uint32_t)sizeof(job),
    .reserved = 0,
  };
  int rc = ioctl(fd, RK_SUBMIT, &submit);
  return rc < 0 ? -errno : 0;
}

int rk_rocket_sync(int fd, unsigned handle, int flags, unsigned long size) {
  (void)size;
  if (flags & 1) {  // RKNPU_MEM_SYNC_TO_DEVICE -> FINI_BO
    struct rk_rocket_fini fini = { .handle = handle, .reserved = 0 };
    unsigned long long t0 = rk_now_ns();
    int rc = ioctl(fd, RK_FINI, &fini);
    rk_last_fini_ns = rk_now_ns() - t0; rk_total_fini_ns += rk_last_fini_ns;
    return rc < 0 ? -errno : 0;
  }
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  int64_t now = (int64_t)ts.tv_sec * 1000000000LL + ts.tv_nsec;
  struct rk_rocket_prep prep = { .handle = handle, .reserved = 0, .timeout_ns = now + 2000000000LL };
  // PREP_BO returns the remaining timeout (positive) on success; only a negative rc is an error.
  unsigned long long t0 = rk_now_ns();
  int rc = ioctl(fd, RK_PREP, &prep);
  rk_last_prep_ns = rk_now_ns() - t0; rk_total_prep_ns += rk_last_prep_ns;
  return rc < 0 ? -errno : 0;
}
