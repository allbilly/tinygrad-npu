#!/usr/bin/env python3
"""Physical page placement of the INT8 weight buffer, and the 4096 submit's device time.

Run as root: `/proc/self/pagemap` hides PFNs from unprivileged users, and PFN placement is the one
variable left that could explain why the reference's in-model `2560x4096` submit is 340-346 us while
the same kernel is ~397 us standalone in both trees (docs/rknpu/results/single-submit-4096.md).

    sudo .venv/bin/python extra/rockchip/pagemap_probe.py

It allocates the same 2560x4096 INT8 tile the model uses, reports how its physical pages are laid
out (4 KB vs 2 MB backing, contiguity runs, PFN range), then runs 20 fused submits and prints the
driver's `hw_elapse_time`. Compare the layout and the time against the same run inside the
reference tree; if the reference's tile is 2 MB-backed and ours is 4 KB-backed, that is the
mechanism and the fix is an allocation hint, not a kernel change.
"""
from __future__ import annotations

import ctypes
import os
import pathlib
import statistics as st
import sys

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

from tinygrad import Tensor  # noqa: E402
from tinygrad.engine.jit import TinyJit  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402

from kernels.npu import npu_linear as NL  # noqa: E402

DEVICE = NL._device("ROCKCHIP")
N, K = 2560, 4096
PAGE = os.sysconf("SC_PAGE_SIZE")

_orig = rk.DRM_IOCTL_RKNPU_SUBMIT
seen: list[int] = []


def _wrapped(*a, **kw):
    made = _orig(*a, **kw)
    seen.append(int(made.hw_elapse_time))
    return made


rk.DRM_IOCTL_RKNPU_SUBMIT = _wrapped


def pagemap(addr: int, size: int) -> list[int]:
    """PFNs backing [addr, addr+size). Zero means the page is not present or not readable."""
    fd = os.open("/proc/self/pagemap", os.O_RDONLY)
    try:
        out, first = [], addr // PAGE
        for i in range((size + PAGE - 1) // PAGE):
            os.lseek(fd, (first + i) * 8, os.SEEK_SET)
            raw = int.from_bytes(os.read(fd, 8), "little")
            out.append(0 if not raw & (1 << 63) else raw & ((1 << 55) - 1))
    finally:
        os.close(fd)
    return out


def report(tag: str, addr: int, size: int) -> None:
    pfns = pagemap(addr, size)
    present = [p for p in pfns if p]
    if not present:
        print(f"{tag}: no PFNs visible — run as root (pagemap is restricted)", flush=True)
        return
    runs, cur = [], 1
    for a, b in zip(pfns, pfns[1:]):
        if a and b and b == a + 1:
            cur += 1
        else:
            runs.append(cur); cur = 1
    runs.append(cur)
    aligned_2m = sum(1 for p in pfns if p and (p * PAGE) % (2 << 20) == 0)
    print(f"{tag}: {len(pfns)} pages, present {len(present)}, "
          f"pfn range {min(present)}-{max(present)} ({max(present)-min(present)+1} span), "
          f"longest contiguous run {max(runs)} pages, runs>1 {sum(1 for r in runs if r > 1)}, "
          f"2MB-aligned pages {aligned_2m}", flush=True)


rng = np.random.default_rng(7)
w = Tensor(((rng.standard_normal((N, K)) * 0.02).astype(np.float16))).contiguous().realize()
codes, scales = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
x = Tensor(((rng.standard_normal((1, K)) * 0.5).astype(np.float32))).contiguous().realize()
fused = TinyJit(lambda: NL.packed_matmul_int8_fused(x, codes, scales, N, "ROCKCHIP", 1))
for _ in range(3):
    fused().realize()

for name, t in (("weight codes", codes), ("activation", x), ("scales", scales)):
    b = t.uop.buffer
    raw = b._buf                      # RockchipBuffer for packed tensors, a raw address for plain ones
    addr = int(getattr(raw, "addr", raw))
    size = int(getattr(raw, "size", b.nbytes))
    report(f"{name} ({size} bytes)", addr, size)

hw = []
for _ in range(20):
    ns0, n0 = DEVICE.hw.fused_stats[0], DEVICE.hw.fused_stats[1]
    fused().realize()
    ns1, n1 = DEVICE.hw.fused_stats[0], DEVICE.hw.fused_stats[1]
    hw.append((ns1 - ns0) / 1000 / max(1, n1 - n0))
print(f"hw_elapse_time median {st.median(hw):.1f} us  min {min(hw):.1f}  max {max(hw):.1f}  n={len(hw)}",
      flush=True)
print(f"fused stats hw/submit {DEVICE.hw.fused_stats[7]/1000/max(1, DEVICE.hw.fused_stats[1]):.1f} us",
      flush=True)
