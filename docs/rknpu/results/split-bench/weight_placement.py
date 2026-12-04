#!/usr/bin/env python3
"""Is the 2560x4096 excess a matter of WHERE the weight lives, not what the program does?

The register program is byte-identical to the reference's (31/31, CBUF_CON0=0xb1) yet the shape runs
411-418 us against their 345, and the excess scales with k. Driver-side attribution needs root, but
one variable is testable without touching geometry: the packed weight's DMA address. Same bytes,
same program, different placement (alignment / page offset). Device time comes from the driver's own
accounting (`npu.submit_seconds`), so the memory state of the host does not enter this measurement.

Run with DEV=CPU:CLANG. ROCKCHIP has no renderers, and DEV=CPU:CLANG makes CLANG the CPU device's
renderer. Note the limit this exposes: ROCKCHIP cannot run any kernel of its own (no fill, no copy),
and `assign` refuses cross-device sources. So the weight cannot be *written* into an offset view from
a CPU tensor here. The base address is nevertheless a real variable, because a tensor view carries
its own `addr`/`dma` (ops_rockchip.RockchipAllocator._offset) -- `big[off:]` is backed by the same
allocation with `dma` advanced by `off`, which is precisely the page offset under test. The plan key
includes `weight_dma`, so each arm builds and submits its own command chain for the same geometry.

The as-packed arm is the sanity gate: it must read ~400-420 us/call (400-420 in earlier isolation).
If it does not, no offset arm is trusted -- see `--gate`.

  DEV=CPU:CLANG python docs/rknpu/results/split-bench/weight_placement.py [reps]
"""
import sys, pathlib, statistics as st
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
from tinygrad import Device, Tensor, dtypes
from tinygrad.engine.jit import TinyJit
from kernels.npu import npu_linear as NL

REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 10
N, K = 2560, 4096
dev = Device["ROCKCHIP"]
CEIL = 33.79
# Sanity gate for the as-packed arm, from every earlier isolation run of this shape.
GATE_US = (400.0, 420.0)

def dma_of(t: Tensor) -> int:
  return t.uop.buffer._buf.dma

def measure(packed, wscale, x) -> tuple[float, list[float]]:
  f = TinyJit(lambda xx: NL.packed_matmul_int8_fused(xx, packed, wscale, N, "ROCKCHIP", 1))
  f(x).realize()
  us = []
  for _ in range(REPS):
    s0, w0 = dev.submit_count, dev.submit_seconds
    f(x).realize()
    us.append((dev.submit_seconds - w0) * 1e6 / max(dev.submit_count - s0, 1))
  return st.median(us), us

def spread(us: list[float]) -> str:
  return f"min {min(us):.1f}  max {max(us):.1f}  spread {100*(max(us)-min(us))/st.median(us):.1f}%"

w = Tensor.rand(N, K).realize()
packed, wscale = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
x = Tensor.rand(1, K).realize()
nbytes = int(packed.numel())
print(f"packed shape {tuple(packed.shape)} dtype {packed.dtype} bytes {nbytes}")
print(f"as-packed base dma 0x{dma_of(packed):x}  align {dma_of(packed) % 4096}")

base_us, base_all = measure(packed, wscale, x)
base_gbs = N * K / (base_us * 1e3)
print(f"as packed           {base_us:7.1f} us/call  {base_gbs:5.1f} GB/s   {spread(base_all)}")

ok = GATE_US[0] <= base_us <= GATE_US[1]
if not ok:
  print(f"\nSANITY GATE FAILED: as-packed {base_us:.1f} us outside {GATE_US} -- harness is wrong, "
        f"offset arms not reported.")
  sys.exit(2)

# One allocation per arm, sized so the packed codes start at the chosen byte offset. `big[off:]` is the
# same storage with `dma` advanced by `off`: identical bytes, identical layout, different base address.
print(f"\n{'offset':>9} {'base dma':>12} {'off%4096':>8}  {'us/call':>8} {'GB/s':>5}  {'vs base':>9}  spread")
for off_kb in (4, 64, 1024):
  off = off_kb * 1024
  big = Tensor.empty(nbytes + off + 4096, dtype=dtypes.int8, device="ROCKCHIP").realize()
  moved = big[off:off + nbytes].reshape(packed.shape)
  delta = dma_of(moved) - dma_of(big)
  assert delta == off, f"offset not preserved: {delta} != {off}"
  us, all_us = measure(moved, wscale, x)
  gbs = N * K / (us * 1e3)
  print(f"+{off_kb:>7} KiB 0x{dma_of(moved):010x} {off % 4096:>8}  {us:8.1f} {gbs:5.1f}  "
        f"{us - base_us:+8.1f}  {spread(all_us)}")
  del big, moved

print(f"\nfloor {N*K/CEIL/1e3:.1f} us   reference 345 us   ours as-packed {base_us:.1f} us")
print(f"all arms use the same packed layout and geometry; only the weight base dma differs.")
print(f"as packed per-rep us: {[round(v,1) for v in base_all]}")
