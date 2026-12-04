#!/usr/bin/env python3
"""What is one NPU submit actually costing? Fixed cost vs weight traffic, and device vs host.

Every kernel measurement in this tree fits `t = bytes / 31.3 GB/s + 16 us`, and the reference decodes with
127 submits/token at 20.15 ms, so whether that 16 us is silicon or our own per-call construction decides
whether the three trailing decode rows are reachable at all:

  * silicon  -> 97 submits x 16 us = 1.55 ms is a floor, and the reference pays 2.03 ms of it;
  * ours     -> it is a launch/alloc/quantise cost we can attack, and it is 1.55 ms of a 20.96 ms step.

The device number comes from the driver's own counter (`dev.submit_seconds`, the blocking ioctl), so wall
minus that is everything the host does around the submit. Three shapes separate fixed cost from traffic.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/probe_submit_cost.py [N]
"""
import statistics as st, sys, time, pathlib
import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402

thread_split.install()
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad import Tensor  # noqa: E402

N = int(sys.argv[1]) if len(sys.argv) > 1 else 200
SHAPES = [(896, 896), (9728, 896), (24384, 896)]
dev = NL._device("ROCKCHIP")
rng = np.random.default_rng(0)

rows = []
for n, k in SHAPES:
  w = Tensor((rng.standard_normal((n, k)) * 0.02).astype(np.float32))
  codes, scales = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
  plan = NL._fused_plan(dev, 1, n, k, k, 3, 0, k, 0, 0, codes, scales)
  x = Tensor((rng.standard_normal((1, k)) * 0.5).astype(np.float32)).realize()
  for _ in range(20):
    plan(x).realize()
  s0, w0 = dev.submit_count, dev.submit_seconds
  wall = []
  for _ in range(N):
    t0 = time.perf_counter()
    plan(x).realize()
    wall.append((time.perf_counter() - t0) * 1e6)
  dn = dev.submit_count - s0
  dev_us = (dev.submit_seconds - w0) / max(dn, 1) * 1e6
  wall_us = st.median(wall)
  rows.append((n, k, wall_us, dev_us, wall_us - dev_us, dn / N))
  print(f"n={n:6d} k={k:5d}  wall {wall_us:8.2f} us  device submit {dev_us:8.2f} us  "
        f"host {wall_us - dev_us:8.2f} us  submits/call {dn / N:.2f}", flush=True)

print("\nfit: wall = c + bytes/BW, using the two wide shapes", flush=True)
(a, b, c2) = rows[1], rows[2], rows[0]
by_a, by_b = a[0] * a[1], b[0] * b[1]
bw = (by_b - by_a) / ((b[2] - a[2]) * 1e-6) / 1e9
print(f"  effective weight bandwidth from wall: {bw:.1f} GB/s", flush=True)
dev_bw = (by_b - by_a) / ((b[3] - a[3]) * 1e-6) / 1e9
print(f"  effective weight bandwidth from device: {dev_bw:.1f} GB/s", flush=True)
print(f"  fixed cost (device, extrapolated to zero bytes): {a[3] - by_a / (dev_bw * 1e9) * 1e6:.2f} us", flush=True)
print(f"  per-call host around the submit: {c2[4]:.2f} us at 896x896 (0.8 MB), {a[4]:.2f} us at 9728x896 (8.7 MB)", flush=True)
