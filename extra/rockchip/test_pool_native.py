#!/usr/bin/env python3
"""Gate for the in-process dispatch pool: no .so, bitwise output, real dispatch, clean lifecycle.

Run with the tree's venv:
    .venv/bin/python extra/rockchip/test_pool_native.py
"""
from __future__ import annotations
import sys, pathlib

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import numpy as np
from tinygrad import Tensor, dtypes

def main() -> int:
  import thread_split
  assert not thread_split.pool_ready()
  thread_split.install()
  assert thread_split.pool_ready(), "install() did not load the pool"
  assert not thread_split.pool_failed(), "helpers failed to start"

  # E_1024_4 is in THREAD_SPLIT: one 1024-iteration loop with disjoint float4 stores, i.e. 4096
  # floats. 1024 floats lowers to E_256_4, which is not in the table.
  n = 4096
  x = Tensor(np.arange(n, dtype=np.float32), device="CPU")
  want = np.arange(n, dtype=np.float32) + 1.0
  for trial in range(3):
    got = (x + 1.0).realize().numpy()
    assert np.array_equal(got, want), f"trial {trial}: mismatch at {np.nonzero(got != want)[0][:4]}"
  s = thread_split.pool_stats()
  print(f"stats after 3 launches: {s}")
  assert s["calls"] > 0, "the pool was never called: the transform did not reach this kernel"
  assert s["refused"] == 0, f"pool refused {s['refused']} dispatches"
  assert s["dispatch_us"] < 5.0, f"dispatch {s['dispatch_us']:.3f} us is not the parked-worker path"

  # Lifecycle: uninstall joins the helpers and drops the image. Nothing may survive into the next
  # install, and the runtime cache must be repopulated against the new entry table.
  thread_split.uninstall()
  assert not thread_split.pool_ready()
  thread_split.install()
  assert thread_split.pool_ready() and not thread_split.pool_failed()
  got = (x + 2.0).realize().numpy()
  assert np.array_equal(got, np.arange(n, dtype=np.float32) + 2.0), "output wrong after reinstall"
  s2 = thread_split.pool_stats()
  print(f"stats after reinstall: {s2}")
  assert s2["calls"] > 0 and s2["refused"] == 0, "reinstalled pool is not dispatching"

  # Repeated install/uninstall: every cycle must rebuild the entry table, reload kernels against it,
  # and join the previous helpers. A stale address here would show up as a wrong result or a crash.
  for i in range(25):
    thread_split.uninstall()
    thread_split.install()
    assert thread_split.pool_ready() and not thread_split.pool_failed(), f"cycle {i}: pool not ready"
    got = (x + float(i + 3)).realize().numpy()
    assert np.array_equal(got, np.arange(n, dtype=np.float32) + (i + 3)), f"cycle {i}: wrong output"
    assert thread_split.pool_stats()["refused"] == 0, f"cycle {i}: dispatch refused"
  s3 = thread_split.pool_stats()
  print(f"25 install/uninstall cycles: calls {s3['calls']}, refused {s3['refused']}, dispatch {s3['dispatch_us']:.3f} us")

  print(f"PASS  dispatch {s3['dispatch_us']:.3f} us/call  caller {s3['caller_us']:.3f} us  "
        f"workers {['%.3f' % w for w in s3['worker_us']]}")
  return 0

if __name__ == "__main__":
  raise SystemExit(main())
