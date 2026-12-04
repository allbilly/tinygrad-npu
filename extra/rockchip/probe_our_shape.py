import sys, statistics
sys.path.insert(0, '/home/orangepi/pr/tinygrad/extra/rockchip')
sys.path.insert(0, '/home/orangepi/pr/tinygrad')
import numpy as np
from tinygrad import Tensor
from kernels.npu import npu_linear as NL
# n k [m] [cores]: one real fused plan, device time from its own submit counters, so the rate is
# bytes over device time rather than over the in-model wall.
N, K = int(sys.argv[1]), int(sys.argv[2])
M = int(sys.argv[3]) if len(sys.argv) > 3 else 1
CORES = int(sys.argv[4]) if len(sys.argv) > 4 else 3
dev = NL._device("ROCKCHIP")
rng = np.random.default_rng(1)
W = Tensor((rng.standard_normal((N, K)) * 0.05).astype(np.float32))
codes, scales = (t.realize() for t in NL.pack_weight_int8(W, "ROCKCHIP"))
x = Tensor((rng.standard_normal((M, K)) * 0.3).astype(np.float32)).contiguous().realize()
plan = NL._FusedInt8Plan(dev, m=M, n=N, k=K, depth_in=K, cores=CORES, column_offset=0,
                         row_stride=K, row_offset=0, k_offset=0,
                         weight_dma=codes.uop.buffer._buf.dma,
                         w_scale_addr=int(scales.uop.buffer._buf))
for _ in range(3): plan(x).realize()
ts = []
for _ in range(20):
    s0, c0 = int(dev.hw.fused_stats[0]), int(dev.hw.fused_stats[1])
    plan(x).realize()
    n = int(dev.hw.fused_stats[1]) - c0
    ts.append((int(dev.hw.fused_stats[0]) - s0) / n / 1e3)
med = statistics.median(ts)
print(f"m={M} n={N} k={K} cores={CORES} | device us median {med:.1f} min {min(ts):.1f} max {max(ts):.1f}"
      f" | {N*K/1e3/med:.1f} GB/s  {2*M*N*K/1e6/(med/1e3)/1e3:.2f} TFLOP/s")
