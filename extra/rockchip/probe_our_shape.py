import sys, statistics
sys.path.insert(0, '/home/orangepi/pr/tinygrad/extra/rockchip')
sys.path.insert(0, '/home/orangepi/pr/tinygrad')
import numpy as np
from tinygrad import Tensor
import npu_linear as NL
dev = NL._device("ROCKCHIP")
rng = np.random.default_rng(1)
W = Tensor((rng.standard_normal((2560, 4096)) * 0.05).astype(np.float32))
codes, scales = (t.realize() for t in NL.pack_weight_int8(W, "ROCKCHIP"))
x = Tensor((rng.standard_normal((1, 4096)) * 0.3).astype(np.float32)).contiguous().realize()
plan = NL._FusedInt8Plan(dev, m=1, n=2560, k=4096, depth_in=4096, cores=3, column_offset=0,
                         row_stride=4096, row_offset=0, k_offset=0,
                         weight_dma=codes.uop.buffer._buf.dma,
                         w_scale_addr=int(scales.uop.buffer._buf))
for _ in range(3): plan(x).realize()
ts = []
for _ in range(20):
    s0, c0 = int(dev.hw.fused_stats[0]), int(dev.hw.fused_stats[1])
    plan(x).realize()
    n = int(dev.hw.fused_stats[1]) - c0
    ts.append((int(dev.hw.fused_stats[0]) - s0) / n / 1e3)
print(f"OUR submit us median {statistics.median(ts):.1f} min {min(ts):.1f} max {max(ts):.1f} | {2560*4096/1e6/(statistics.median(ts)/1e3):.1f} GB/s")
