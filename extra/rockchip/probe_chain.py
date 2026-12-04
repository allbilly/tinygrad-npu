#!/usr/bin/env python3
"""Can one submit carry two DIFFERENT Linears' bodies, and what does that save?

Each submit is a measured 20.5 us of device time, so chaining is the only way to remove it. The mechanism is
already shipped twice - the head chain (6 tiles, different weight bases, one submit) and `down`'s K split
(two sources, different lhs offsets) - but neither chains two *different activations*. This builds a
two-source plan from raw `int8_task_plan_multi` and compares it against the same two matmuls submitted
separately, on identical buffers.

  .venv/bin/python extra/rockchip/probe_chain.py [reps]
"""
import sys, pathlib
import numpy as np
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402
thread_split.install()
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad import Tensor  # noqa: E402

REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 30
dev = NL._device("ROCKCHIP")
rng = np.random.default_rng(0)
# qwen2-05b decode shapes: o (n=896,k=896) and the first gate/up piece (n=4096,k=896)
shapes = [(896, 896), (4096, 896)]
plans, xs = [], []
for n, k in shapes:
  w = Tensor((rng.standard_normal((n, k)) * 0.02).astype(np.float32))
  codes, scales = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
  plans.append(NL._fused_plan(dev, 1, n, k, k, 3, 0, k, 0, 0, codes, scales))
  xs.append(Tensor((rng.standard_normal((1, k)) * 0.5).astype(np.float32)).realize())

def timeit(fn):
  for _ in range(5): fn()
  s0, w0 = dev.submit_count, dev.submit_seconds
  n0 = dev.submit_count
  for _ in range(REPS): fn()
  dn = max(dev.submit_count - s0, 1)
  return (dev.submit_seconds - w0) / dn * 1e6, dn / REPS

sep_us, sep_sub = timeit(lambda: [p(x).realize() for p, x in zip(plans, xs)])
print(f"two separate submits: {sep_us:8.1f} us total, {sep_sub:.1f} submit/call", flush=True)

# chained: one task plan over both sources. The two activations live in their own payloads, so each source
# carries its own lhs; the fused plan only chains sources that share a payload, so this is the raw builder.
from tinygrad.runtime.ops_rockchip import int8_task_plan_multi  # noqa: E402
srcs = tuple((1, p.key.n, p.key.k, p.payload.dma + p.params.buffer._buf * 0, p.key.column_offset, p.out.dma)
             for p in plans)
try:
  cmd, task, tasks, core_mask, subcores, parts = int8_task_plan_multi(dev, srcs)
  print(f"chain built: tasks {tasks} cores {core_mask} parts {len(parts)}", flush=True)
except Exception as e:
  print("chain refused:", type(e).__name__, e, flush=True)
