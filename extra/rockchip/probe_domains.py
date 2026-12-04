#!/usr/bin/env python3
"""Does a second IOMMU domain give a second NPU job queue? Measured, not assumed.

The reference runs its 475 prefill submits across **7 domains**; this tree uses
one. If domains are separate queues, a blocking submit on domain 0 must not wait
for domain 1, and two threads submitting to two domains should finish in about
the time of one.

Design: identical validated FP16 matmuls (64x64x64, the smoke geometry -- the
INT8 recipe's k<=4096 wall is not touched). Three arms, each N blocking submits:

  serial-1dom    N submits on domain 0, one thread
  serial-2dom    N/2 on domain 0 then N/2 on domain 1, one thread
  parallel-2dom  N/2 on each domain, two threads

If `parallel-2dom` ~= `serial-2dom` (and both ~= serial-1dom) the domains share
one engine and the lever is dead. If `parallel-2dom` is materially below
`serial-1dom`, a second queue exists and partitioning is worth building.

Every submit here is the stock blocking flag set the working path uses, so this
cannot produce an invalid submit: same geometry, same flags, same buffer sizes.
"""
from __future__ import annotations

import struct
import sys
import threading
import time

import numpy as np

from tinygrad import Device
from tinygrad.helpers import Target
from tinygrad.renderer import TinyELF

M = N = K = 64
REPEATS = int(sys.argv[1]) if len(sys.argv) > 1 else 60


def matmul_setup(device_name: str):
  dev = Device[device_name]
  rng = np.random.default_rng(0)
  lhs = rng.standard_normal((M, K)).astype(np.float16)
  rhs = rng.standard_normal((N, K)).astype(np.float16)
  lhs_packed = lhs.reshape(M, K // 8, 8).transpose(1, 0, 2).copy()
  rhs_packed = rhs.reshape(N // 16, 16, K // 32, 32).transpose(0, 2, 1, 3).copy()

  def upload(array):
    storage = dev.allocator.alloc(array.nbytes)
    dev.allocator._copyin(storage.buf, memoryview(bytearray(array.tobytes())))
    return storage.buf

  lhs_buf = upload(lhs_packed)
  rhs_buf = upload(rhs_packed)
  out_buf = upload(np.zeros((N // 4, M, 4), np.float32))
  prog = dev.runtime(TinyELF(struct.pack("<4I", M, N, K, 1), "rockchip_matmul", Target("ROCKCHIP"), ()))
  return dev, prog, out_buf, lhs_buf, rhs_buf


def run(prog, out_buf, lhs_buf, rhs_buf, n: int) -> float:
  t0 = time.perf_counter()
  for _ in range(n):
    prog(out_buf, lhs_buf, rhs_buf)
  return (time.perf_counter() - t0) * 1e3


def main() -> int:
  print(f"domains available: {[Device['ROCKCHIP'].domain]}", flush=True)
  try:
    d0, p0, o0, l0, r0 = matmul_setup("ROCKCHIP:0")
    d1, p1, o1, l1, r1 = matmul_setup("ROCKCHIP:1")
  except Exception as exc:
    print(f"cannot open a second domain: {type(exc).__name__}: {exc}")
    return 1
  print(f"domain0 id={d0.domain} domain1 id={d1.domain} same-device={d0 is d1}", flush=True)

  warm = 5
  run(p0, o0, l0, r0, warm); run(p1, o1, l1, r1, warm)

  t_1dom = run(p0, o0, l0, r0, REPEATS)
  t_2dom_serial = run(p0, o0, l0, r0, REPEATS // 2) + run(p1, o1, l1, r1, REPEATS // 2)

  results = {}
  def worker(tag, prog, out_buf, lhs_buf, rhs_buf):
    results[tag] = run(prog, out_buf, lhs_buf, rhs_buf, REPEATS // 2)

  a = threading.Thread(target=worker, args=("a", p0, o0, l0, r0))
  b = threading.Thread(target=worker, args=("b", p1, o1, l1, r1))
  t0 = time.perf_counter()
  a.start(); b.start(); a.join(); b.join()
  t_2dom_par = (time.perf_counter() - t0) * 1e3

  per = t_1dom / REPEATS
  print(f"\n{'arm':16} {'ms':>9} {'ms/submit':>11} {'vs 1dom':>9}")
  print(f"{'serial-1dom':16} {t_1dom:9.1f} {per:11.3f} {1.0:8.2f}x")
  print(f"{'serial-2dom':16} {t_2dom_serial:9.1f} {t_2dom_serial/REPEATS:11.3f} {t_2dom_serial/t_1dom:8.2f}x")
  print(f"{'parallel-2dom':16} {t_2dom_par:9.1f} {t_2dom_par/REPEATS:11.3f} {t_2dom_par/t_1dom:8.2f}x")
  speedup = t_1dom / t_2dom_par
  print(f"\nparallel speedup over one domain: {speedup:.2f}x"
        f"  ({'SECOND QUEUE EXISTS' if speedup > 1.3 else 'domains share one engine -- lever dead'})")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
