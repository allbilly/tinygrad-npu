#!/usr/bin/env python3
"""Reference runtime, same 2560x4096 int8 call, driver hw_elapse_time.

Runs inside the archived reference tree (`~/tinygrad`) with its own venv:
  PYTHONPATH=/home/orangepi/tinygrad PYTHONDONTWRITEBYTECODE=1 \
    /home/orangepi/tinygrad/.venv/bin/python extra/rockchip/probe_ref_elapse.py

It builds one int8 weight the way `RockchipInt8Linear.prepare` does, calls `raw_int8_matmul`
(m=1, n=2560, k=4096) through the reference's own runtime, and reads the driver's returned
`hw_elapse_time` by wrapping `DRM_IOCTL_RKNPU_SUBMIT`. Read-only on the archive: no writes, no
bytecode.
"""
import ctypes
import statistics as st
import sys
import time

import numpy as np

sys.path.insert(0, "/home/orangepi/tinygrad")

import tinygrad  # noqa: E402
from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.engine.jit import TinyJit  # noqa: E402
from tinygrad.llm.kernels.rockchip_int8 import quantize, raw_int8_matmul  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402

print("tinygrad", tinygrad.__file__, flush=True)

elapsed: list[int] = []
_orig = rk.DRM_IOCTL_RKNPU_SUBMIT


def _wrap(*a, **kw):
    made = _orig(*a, **kw)
    elapsed.append(int(made.hw_elapse_time))
    return made


rk.DRM_IOCTL_RKNPU_SUBMIT = _wrap

N, K = 2560, 4096
rng = np.random.default_rng(3)
w = Tensor(((rng.standard_normal((N, K)) * 0.02).astype(np.float16)), device="CPU").contiguous().realize()
raw, scales = quantize(w, K, weight=True)
n = (N + 31) // 32 * 32
header = (N * 4 + 63) // 64 * 64
codes = raw[header:].bitcast(dtypes.int8).reshape(N, K).pad(((0, n - N), (0, 0)))
weight = codes.reshape(n // 32, 32, K // 32, 32).permute(0, 2, 1, 3).contiguous().to("ROCKCHIP").realize()
x = Tensor(((rng.standard_normal((1, K)) * 0.5).astype(np.float32)), device="CPU").contiguous().realize()
payload, ascale = quantize(x, K)

call = TinyJit(lambda: raw_int8_matmul(payload, weight, 1, N, cpu_output=False))
for _ in range(3):
    call().realize()
elapsed.clear()
walls = []
for _ in range(20):
    t0 = time.perf_counter(); call().realize(); walls.append((time.perf_counter() - t0) * 1e6)
hw = [v / 1000 for v in elapsed if v > 0]
print(f"wall median {st.median(walls):.1f} us (n={len(walls)})", flush=True)
print(f"ioctls {len(elapsed)}, hw>0 {len(hw)}", flush=True)
if hw:
    print(f"hw_elapse_time median {st.median(hw):.1f} us min {min(hw):.1f} max {max(hw):.1f}", flush=True)
    print("hw samples us:", [round(v, 1) for v in hw[:10]], flush=True)
