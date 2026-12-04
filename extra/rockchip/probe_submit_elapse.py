#!/usr/bin/env python3
"""Split the 4096 submit into NPU-busy vs submit-path overhead.

The driver returns `hw_elapse_time` in the submit struct: NPU-busy nanoseconds for the whole
submit. The census's 403.4 us is the ioctl wall, which contains device time plus driver/queue
overhead. Wrapping the ioctl records the returned field, so the two can be separated for the same
geometry the reference calls 346.0/365.6 us.

Runs the unfused RockchipMatmul path (which goes through the instrumented ioctl) and the fused
C path (whose ioctl is inside C) for wall comparison.
"""
import os
import pathlib
import statistics as st
import sys
import time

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

DEVNAME = sys.argv[1] if len(sys.argv) > 1 else "ROCKCHIP"
PAD_MB = int(os.getenv("PAD_MB", "0"))
N, K = int(os.getenv("PROBE_N", "2560")), int(os.getenv("PROBE_K", "4096"))
print(f"geometry {N}x{K}", flush=True)
rng = np.random.default_rng(3)
dummy = NL._device(DEVNAME).allocate(PAD_MB * 1024 * 1024) if PAD_MB else None
print(f"pad {PAD_MB} MB -> {getattr(dummy, 'dma', None)}", flush=True)
w = Tensor(((rng.standard_normal((N, K)) * 0.02).astype(np.float16))).contiguous().realize()
codes, scales = (t.realize() for t in NL.pack_weight_int8(w, DEVNAME))
x = Tensor(((rng.standard_normal((1, K)) * 0.5).astype(np.float32))).contiguous().realize()

CORES = int(os.getenv("CORES", "3"))
if (wb := os.getenv("WEIGHT_BANKS")):
    from tinygrad.runtime import ops_rockchip as _O
    _O.CBUF_BANKS_OVERRIDE = int(wb)
    print(f"weight_banks {wb} -> CBUF {(int(wb)<<4) | 1:#04x}", flush=True)
print(f"cores {CORES}", flush=True)
# The unfused path hardcodes 3 cores in RockchipMatmul.prepare, so it stays at 3; only the fused
# arm takes the experimented core count.
unfused = TinyJit(lambda: NL.packed_matmul_int8(x, codes, scales, N, DEVNAME, cores=3))
fused = TinyJit(lambda: NL.packed_matmul_int8_fused(x, codes, scales, N, DEVNAME, 1, cores=CORES))
for _ in range(3):
    unfused().realize(); fused().realize()

wall_u, wall_f = [], []
elapsed_ns.clear()
for _ in range(20):
    t0 = time.perf_counter(); unfused().realize(); wall_u.append((time.perf_counter() - t0) * 1e6)
    t0 = time.perf_counter(); fused().realize(); wall_f.append((time.perf_counter() - t0) * 1e6)
hw = [v / 1000 for v in elapsed_ns if v > 0]
try:
    NPU = pathlib.Path("/sys/class/devfreq/fdab0000.npu")
    print(f"npu min {int(NPU.joinpath('min_freq').read_text())//10**6} MHz  "
          f"cur {int(NPU.joinpath('cur_freq').read_text())//10**6} MHz  "
          f"governor {NPU.joinpath('governor').read_text().strip()}", flush=True)
except OSError as e:
    print(f"npu clock unreadable: {e}", flush=True)
print(f"device {DEVNAME}", flush=True)
print(f"unfused wall median {st.median(wall_u):.1f} us  (n={len(wall_u)})", flush=True)
print(f"fused   wall median {st.median(wall_f):.1f} us  (n={len(wall_f)})", flush=True)
print(f"ioctls recorded {len(elapsed_ns)}, hw_elapse>0 {len(hw)}", flush=True)
if hw:
    print(f"hw_elapse_time median {st.median(hw):.1f} us  min {min(hw):.1f}  max {max(hw):.1f}", flush=True)
    print(f"unfused wall - hw {st.median(wall_u) - st.median(hw):.1f} us", flush=True)
print("hw samples us:", [round(v, 1) for v in hw[:10]], flush=True)
# A faster geometry is worthless if it changes the result: compare against 3 cores in-process.
import numpy as _np
if CORES != 3:
    ref3 = NL.packed_matmul_int8_fused(x, codes, scales, N, DEVNAME, 1, cores=3).realize()
    got = NL.packed_matmul_int8_fused(x, codes, scales, N, DEVNAME, 1, cores=CORES).realize()
    a, b = _np.asarray(ref3.numpy()), _np.asarray(got.numpy())
    print(f"parity {CORES} vs 3 cores: max|diff| {float(_np.abs(a - b).max())!r} "
          f"equal {bool(_np.array_equal(a, b))}", flush=True)
fs = NL._device(DEVNAME).hw.fused_stats
if fs[1]:
    print(f"fused stats: hw/submit {fs[7]/1000/fs[1]:.1f} us, ioctl/submit {fs[0]/1e6/fs[1]:.1f} us, submits {fs[1]}", flush=True)

