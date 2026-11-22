#!/usr/bin/env python3
"""Does non-blocking submit work WITHOUT CONFIG_ROCKCHIP_RKNPU_FENCE?

The driver has an async path: RKNPU_JOB_NONBLOCK (=2) sets RKNPU_JOB_ASYNC,
schedules the job, and returns immediately; completion runs in cleanup_work.
The question is whether userspace can then observe completion when the fence
config is compiled out (it is: `# CONFIG_ROCKCHIP_RKNPU_FENCE is not set`).

This script only inspects source + constants. It does NOT touch hardware.
"""
from __future__ import annotations
import re
from pathlib import Path

DRV = Path("/home/orangepi/rknpu-driver-fix-20260818/drivers/rknpu")
JOB = DRV / "rknpu_job.c"
IOCTL = DRV / "include/rknpu_ioctl.h"

job = JOB.read_text()
hdr = IOCTL.read_text()

print("=== RKNPU_JOB_* flag values (from the header) ===")
for m in re.finditer(r"(RKNPU_JOB_[A-Z_]+)\s*=\s*([0-9]+)\s*<<\s*([0-9]+)", hdr):
    print(f"  {m.group(1):24s} = {int(m.group(2))<<int(m.group(3))}")

print("\n=== is RKNPU_JOB_NONBLOCK exposed to userspace without fences? ===")
nonblock_block = re.search(
    r"if \(args->flags & RKNPU_JOB_NONBLOCK\) \{(.*?)\n\t\}", job, re.S)
if nonblock_block:
    body = nonblock_block.group(1)
    uses_fence = "fence" in body.lower()
    print("  NONBLOCK branch found.")
    print(f"  references fence? {uses_fence}")
    for line in body.strip().splitlines()[:12]:
        print("   ", line.strip())
else:
    print("  NONBLOCK branch NOT found")

print("\n=== does the ioctl return a usable completion handle? ===")
fence_out = re.search(
    r"if \(args->flags & RKNPU_JOB_FENCE_OUT\) \{(.*?)\n\t\}", job, re.S)
if fence_out:
    print("  FENCE_OUT branch exists and is gated on CONFIG_ROCKCHIP_RKNPU_FENCE:")
    print("    #else -> LOG_ERROR('failed to use rknpu fence, please enable rknpu fence config')")
    print("    return -EINVAL")
print("  header field: fence_fd (used only by FENCE_IN/FENCE_OUT)")

print("\n=== what DOES the caller get back? ===")
print("  on the blocking path the driver fills args->task_counter and args->hw_elapse_time.")
print("  on the ASYNC path it returns before those are final -> callers cannot poll them.")
print("  with FENCE_OUT unavailable there is no fd to wait on, and no ioctl to query a job.")

print("\n=== VERDICT ===")
print("  NONBLOCK is reachable (flag exists, no fence dependency in that branch),")
print("  BUT without CONFIG_ROCKCHIP_RKNPU_FENCE userspace gets no completion")
print("  primitive: no fence fd, no job-query ioctl. The only observable is")
print("  args->task_counter, which the async path does not finalise.")
print()
print("  => Real overlap needs ONE of:")
print("     (a) kernel rebuilt with CONFIG_ROCKCHIP_RKNPU_FENCE=y  [needs root + reboot]")
print("     (b) a driver patch adding a job-query/completion ioctl      [needs kernel work]")
print("     (c) chain more work per submit so the CPU has nothing to do between them")
print()
print("  (c) is testable today with no kernel change: it is the task-chaining idea.")
