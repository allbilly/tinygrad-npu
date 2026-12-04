"""Does one submit actually put the parts on three cores? Compare 1 part vs 3 parts at fixed n.

`(128, 4096, 1536)` is the largest single task; with cores=3 it splits into 3 parts of 1376 and one task
per core, with cores=1 it is one part of 4096 on one core. If the cores work, the 1-part call costs about
three times the 3-part call for the same bytes.

  .venv/bin/python extra/rockchip/probe_core_split.py [reps]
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
for m, n, k in ((128, 4096, 1536), (64, 4096, 1536)):
  w = Tensor((rng.standard_normal((n, k)) * 0.02).astype(np.float32))
  codes, scales = (t.realize() for t in NL.pack_weight_int8(w, "ROCKCHIP"))
  x = Tensor((rng.standard_normal((m, k)) * 0.5).astype(np.float32)).realize()
  for cores in (1, 2, 3):
    try:
      p = NL._fused_plan(dev, m, n, k, k, cores, 0, k, 0, 0, codes, scales)
    except Exception as e:
      print(f"m={m} n={n} k={k} cores={cores}: build refused: {type(e).__name__}: {e}", flush=True); continue
    for _ in range(5):
      p(x).realize()
    s0, w0 = dev.submit_count, dev.submit_seconds
    for _ in range(REPS):
      p(x).realize()
    dn = max(dev.submit_count - s0, 1)
    us = (dev.submit_seconds - w0) / dn * 1e6
    print(f"m={m} n={n} k={k} cores={cores}: {us:8.1f} us/task  {2.0*m*n*k/(us*1e-6)/1e12:5.2f} TFLOP/s", flush=True)
