#!/usr/bin/env python3
"""Does the preceding call change the 2560x4096 submit's device time?

The reference's 4096 submit is 346/367 us in its model but 397 us standalone in either tree, so the
difference is state created by the surrounding calls, not the kernel. This probe measures the same
4096 call twice in one process: alone, and immediately after a call of another shipped shape.

`elapsed_ns` is cleared around each measured call so the recorded value is that call's own
`hw_elapse_time`, not a mixture.
"""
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

elapsed_ns: list[int] = []
_orig = rk.DRM_IOCTL_RKNPU_SUBMIT


def _wrapped(*args, **kwargs):
    made = _orig(*args, **kwargs)
    elapsed_ns.append(int(made.hw_elapse_time))
    return made


rk.DRM_IOCTL_RKNPU_SUBMIT = _wrapped

DEV = "ROCKCHIP"
N, K = 2560, 4096
WARM = [(int(a.split("x")[0]), int(a.split("x")[1])) for a in sys.argv[1:]] or [(18432, 2560)]
rng = np.random.default_rng(5)


def packed(n: int, k: int):
    w = Tensor(((rng.standard_normal((n, k)) * 0.02).astype(np.float16))).contiguous().realize()
    codes, scales = (t.realize() for t in NL.pack_weight_int8(w, DEV))
    return codes, scales


codes, scales = packed(N, K)
x = Tensor(((rng.standard_normal((1, K)) * 0.5).astype(np.float32))).contiguous().realize()
target = TinyJit(lambda: NL.packed_matmul_int8_fused(x, codes, scales, N, DEV, 1))

warms = []
for n, k in WARM:
    wc, ws = packed(n, k)
    xw = Tensor(((rng.standard_normal((1, k)) * 0.5).astype(np.float32))).contiguous().realize()
    warms.append((f"{n}x{k}", TinyJit(lambda wc=wc, ws=ws, xw=xw, n=n: NL.packed_matmul_int8_fused(xw, wc, ws, n, DEV, 1))))

for _ in range(3):
    target().realize()
    for _, f in warms:
        f().realize()


DEVICE = NL._device(DEV)


def measured(fn) -> float:
    # The fused C path issues its ioctl from C, so the Python wrapper never sees it. The device's
    # own fused counter does: [0] ns, [1] submits.
    ns0, n0 = DEVICE.hw.fused_stats[0], DEVICE.hw.fused_stats[1]
    fn().realize()
    ns1, n1 = DEVICE.hw.fused_stats[0], DEVICE.hw.fused_stats[1]
    return (ns1 - ns0) / 1000 / max(1, n1 - n0)


alone = [measured(target) for _ in range(15)]
print(f"4096 alone            median {st.median(alone):7.1f} us  min {min(alone):.1f}  max {max(alone):.1f}")
for name, f in warms:
    after = []
    for _ in range(15):
        f().realize()          # the preceding shipped-shape call
        after.append(measured(target))
    print(f"4096 after {name:<12} median {st.median(after):7.1f} us  min {min(after):.1f}  max {max(after):.1f}"
          f"  delta {st.median(after) - st.median(alone):+.1f}")
