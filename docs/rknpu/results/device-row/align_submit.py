#!/usr/bin/env python3
"""Does weight placement explain the 413-vs-354 us per-submit gap? No root needed.

`submit_split.py` measures one allocation, so it cannot separate placement from everything else. This
allocates the same packed weight repeatedly -- each `Tensor.rand(...)` + `pack_weight_int8` gets a
fresh device buffer, so the address varies -- records the address, its alignment modulo 2 MB and 64 KB,
and measures NPU-busy (`href_elapse`) per submit for each.

If per-submit time tracks alignment, placement is a lever we can control by padding the allocation.
If it is flat across alignments, the device row is not placement and needs the driver trace.

  make -C docs/rknpu align-submit
"""
from __future__ import annotations
import pathlib, statistics as st, sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
from tinygrad import Device, Tensor
from tinygrad.engine.jit import TinyJit
from kernels.npu import npu_linear as NL

REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 10
ALLOCS = int(sys.argv[2]) if len(sys.argv) > 2 else 8
N, K = 2560, 4096
dev = Device["ROCKCHIP"]
stats = dev.hw.fused_stats
x = Tensor.rand(1, K).realize()


def measure(packed, wscale):
  f = TinyJit(lambda xx: NL.packed_matmul_int8_fused(xx, packed, wscale, N, "ROCKCHIP", 1))
  f(x).realize()
  hw, ioctl = [], []
  for _ in range(REPS):
    s0, s7, c0 = int(stats[0]), int(stats[7]), int(stats[1])
    f(x).realize()
    n = int(stats[1]) - c0
    if n:
      hw.append((int(stats[7]) - s7) / n / 1e3)
      ioctl.append((int(stats[0]) - s0) / n / 1e3)
  return st.median(hw), st.median(ioctl)


print(f"{N}x{K} packed weight, {ALLOCS} allocations x {REPS} reps")
print(f"{'dma':>14}{'%2MB':>8}{'%64KB':>8}{'NPU us/submit':>15}{'ioctl':>9}")
rows = []
for i in range(ALLOCS):
  w = Tensor.rand(N, K).realize()
  packed, wscale = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
  rb = packed.uop.buffer.get_buf(packed.device)
  dma, cpu = int(rb.dma), int(rb.addr)      # the NPU reads `dma`; alignment must be judged on it
  hw, ioctl = measure(packed, wscale)
  rows.append((dma, dma % (2 << 20), dma % (64 << 10), hw))
  print(f"{dma:>14x}{dma % (2 << 20):>8}{dma % (64 << 10):>8}{hw:>15.1f}{ioctl:>9.1f}   (cpu {cpu:x})")

al = [r[1] for r in rows]; tm = [r[3] for r in rows]
print(f"\nalignment variants: {len(set(al))} distinct %2MB values | "
      f"NPU {min(tm):.1f}-{max(tm):.1f} us, spread {100*(max(tm)-min(tm))/st.median(tm):.1f}%")
print("reference per-submit: 353.7 us")
