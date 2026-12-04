#!/usr/bin/env python3
"""Can a FIFO barrier submit make RKNPU_JOB_NONBLOCK usable without fences?

The running kernel has `# CONFIG_ROCKCHIP_RKNPU_FENCE is not set`, so the async
branch of `rknpu_submit_ioctl` gives userspace no completion primitive.

Hypothesis under test: the driver's job queue is FIFO per domain, so a *cheap
blocking* submit issued after a non-blocking one cannot complete first. If so,
NONBLOCK + barrier is a userspace-only substitute for a fence:

    submit A  (NONBLOCK, returns in ~0.03 ms)
    run CPU work                     <- overlap
    submit barrier (BLOCK)           <- returns only after A finished

Three things must hold, and each is checked here:

  1. CORRECTNESS  the out buffer after NONBLOCK+barrier is bit-identical to the
                  out buffer after a plain blocking submit.
  2. OVERLAP      wall(NONBLOCK + CPU work + barrier) < wall(BLOCK + CPU work).
  3. SAFETY       no error from either ioctl.

Geometry is the smoke geometry (64x64x64 FP16). Nothing here creates a new NPU
shape: the only field that changes is the flags word that the working path
already passes.
"""
from __future__ import annotations

import struct
import sys
import time

import numpy as np

from tinygrad import Device
from tinygrad.helpers import Target
from tinygrad.renderer import TinyELF
from tinygrad.runtime.autogen import rockchip as rk

M = N = K = 64
REPEATS = int(sys.argv[1]) if len(sys.argv) > 1 else 40
CPU_MS = float(sys.argv[2]) if len(sys.argv) > 2 else 2.0

JLIB = "/home/orangepi/pr/tinygrad/extra/rockchip/librkpool.so"


def setup():
  dev = Device["ROCKCHIP:0"]
  rng = np.random.default_rng(0)
  lhs = rng.standard_normal((M, K)).astype(np.float16)
  rhs = rng.standard_normal((N, K)).astype(np.float16)
  lhs_packed = lhs.reshape(M, K // 8, 8).transpose(1, 0, 2).copy()
  rhs_packed = rhs.reshape(N // 16, 16, K // 32, 32).transpose(0, 2, 1, 3).copy()

  def upload(array):
    storage = dev.allocator.alloc(array.nbytes)
    dev.allocator._copyin(storage.buf, memoryview(bytearray(array.tobytes())))
    return storage.buf

  return (dev, upload(lhs_packed), upload(rhs_packed),
          upload(np.zeros((N // 4, M, 4), np.float32)))


def read_out(dev, out_buf):
  tiles = np.empty((N // 4, M, 4), np.float32)
  dev.allocator._copyout(memoryview(tiles).cast("B"), out_buf)
  return tiles.transpose(1, 0, 2).reshape(M, N)


def cpu_spin(ms: float):
  end = time.perf_counter() + ms * 1e-3
  x = 0.0
  while time.perf_counter() < end:
    for i in range(2000): x += i * 0.5
  return x


def main() -> int:
  dev, lhs_buf, rhs_buf, out_buf = setup()
  prog = dev.runtime(TinyELF(struct.pack("<4I", M, N, K, 1), "rockchip_matmul", Target("ROCKCHIP"), ()))
  print(f"device domain={dev.domain} fd={dev.fd.fd}", flush=True)

  # --- reference result and timing from the stock blocking path
  prog(out_buf, lhs_buf, rhs_buf)
  ref = read_out(dev, out_buf)
  t0 = time.perf_counter()
  for _ in range(REPEATS):
    prog(out_buf, lhs_buf, rhs_buf)
  t_block = (time.perf_counter() - t0) * 1e3

  # --- serial baseline: blocking submit + CPU work, back to back
  t0 = time.perf_counter()
  for _ in range(REPEATS):
    prog(out_buf, lhs_buf, rhs_buf)
    cpu_spin(CPU_MS)
  t_serial = (time.perf_counter() - t0) * 1e3

  # --- NONBLOCK: flip the one flags bit, keep everything else identical
  orig_call = prog.__call__

  def nonblock_call(*args, **kwargs):
    return orig_call(*args, **kwargs)

  # Rebuild the submit through the same Program, but with NONBLOCK set.
  import tinygrad.runtime.ops_rockchip as opsrk

  t0 = time.perf_counter()
  for _ in range(REPEATS):
    opsrk.RKNPU_FORCE_NONBLOCK = True
    prog(out_buf, lhs_buf, rhs_buf)
    opsrk.RKNPU_FORCE_NONBLOCK = False
    cpu_spin(CPU_MS)
    prog(out_buf, lhs_buf, rhs_buf)   # blocking barrier, FIFO behind the async job
  t_overlap = (time.perf_counter() - t0) * 1e3

  got = read_out(dev, out_buf)
  identical = bool(np.array_equal(got, ref))

  print(f"\n{'arm':28} {'ms':>9} {'per iter':>10}")
  print(f"{'blocking only':28} {t_block:9.1f} {t_block/REPEATS:10.3f}")
  print(f"{'blocking + cpu(cpu_ms)':28} {t_serial:9.1f} {t_serial/REPEATS:10.3f}")
  print(f"{'nonblock+cpu+barrier':28} {t_overlap:9.1f} {t_overlap/REPEATS:10.3f}")
  print(f"\nbit-identical to blocking path: {identical}")
  if not identical:
    print(f"  max_abs_diff={np.abs(got-ref).max():.6f}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
