#!/usr/bin/env python3
"""Split one fused submit into NPU-busy time and ioctl overhead, using the driver's own field.

The per-submit gap on `ffn_down` was ~42 us unattributed, because every timer we had measured the
ioctl as a whole. The submit struct carries `hw_elapse_time`, which the driver fills with the job's
hardware time; slot 7 of `fused_stats` now accumulates it. So per submit:

  ioctl ns (stats[0])  =  driver entry + queue + NPU busy + wake
  hw    ns (stats[7])  =  NPU busy
  overhead             =  ioctl - hw

If the driver does not populate the field, stats[7] stays 0 and this prints that instead of a number.

  make -C docs/rknpu submit-split
"""
from __future__ import annotations
import sys, pathlib, statistics as st
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
from tinygrad import Device, Tensor
from tinygrad.engine.jit import TinyJit
from kernels.npu import npu_linear as NL

REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 20
N, K = 2560, 4096
dev = Device["ROCKCHIP"]
stats = dev.hw.fused_stats

w = Tensor.rand(N, K).realize()
packed, wscale = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
x = Tensor.rand(1, K).realize()
f = TinyJit(lambda xx: NL.packed_matmul_int8_fused(xx, packed, wscale, N, "ROCKCHIP", 1))
f(x).realize()   # capture

ioctl, hw, subs, tasks = [], [], [], []
for _ in range(REPS):
  s0, s7, c0, t0 = int(stats[0]), int(stats[7]), int(stats[1]), int(stats[2])
  out = f(x).realize()
  d1 = int(stats[1]) - c0
  tasks.append(int(stats[2]) - t0)
  subs.append(d1)
  if d1:
    ioctl.append((int(stats[0]) - s0) / d1 / 1e3)
    hw.append((int(stats[7]) - s7) / d1 / 1e3)

if not ioctl:
  raise SystemExit("no submits recorded")
print(f"{N}x{K}, {REPS} reps, {st.median(subs):.0f} submit(s) and {st.median(tasks):.0f} task(s) per call")
print(f"output shape {tuple(out.shape)}  -> columns computed {out.shape[-1] if len(out.shape) else '?'}")
print(f"{'ioctl (stats[0])':<22}{st.median(ioctl):9.1f} us/submit   spread {100*(max(ioctl)-min(ioctl))/st.median(ioctl):.1f}%")
print(f"{'NPU busy (hw_elapse)':<22}{st.median(hw):9.1f} us/submit   spread {100*(max(hw)-min(hw))/st.median(hw):.1f}%" if any(hw) else
      f"{'NPU busy (hw_elapse)':<22}{'not populated by the driver':>9}")
if any(hw):
  print(f"{'overhead (ioctl-hw)':<22}{st.median(ioctl)-st.median(hw):9.1f} us/submit")
  print(f"\nreference per-submit (their profile): 353.7 us")
  print(f"ours: ioctl {st.median(ioctl):.1f}  =  NPU {st.median(hw):.1f}  +  overhead {st.median(ioctl)-st.median(hw):.1f}")
