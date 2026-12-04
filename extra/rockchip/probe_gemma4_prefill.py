"""gemma4-e2b prefill: which host class is the 285 ms, and is the replay inlining it?

The report says prefill is 268.0 ms device + ~285 ms host of a 553.0 ms TTFT, and its gap is 73.9 ms.
`replay_c` inlines a decode token's calls into 6 segments, so the first question for prefill is whether
the same happens here or whether the 297 submits / 1137 tasks fall back to per-kernel Python.

  .venv/bin/python extra/rockchip/probe_gemma4_prefill.py <ckpt> [prompt]
"""
import sys, pathlib, time
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm  # noqa: E402
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
import numpy as np  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = sys.argv[1]
P = int(sys.argv[2]) if len(sys.argv) > 2 else 128
ids = list(dm.Workload.read(HERE / "oracle-prompt.json").prompt_ids)[:P]
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
pre = Tensor(ids, dtype="int32").reshape(1, len(ids))

# warm (builds the plans + segments), then measure one clean prefill with the counters reset
model(pre, (var.bind(0),), tp).realize()
for k in ("linear", "segs", "calls_c", "calls_py", "fell_back", "built", "segments", "probe_ms"):
  RC.stats[k] = 0
RC.stats["reasons"] = {}
t0 = time.perf_counter()
model(pre, (var.bind(0),), tp).realize()
ms = (time.perf_counter() - t0) * 1e3
print(f"prefill {P} tokens: {ms:.1f} ms")
print("replay:", {k: RC.stats.get(k) for k in ("linear", "built", "segments", "segs", "calls_c", "calls_py", "fell_back")})
print("reasons:", RC.stats.get("reasons"))
dev = 0.0
try:
  from tinygrad import Device
  dev = Device["ROCKCHIP:0"].hw.submit_seconds
except Exception as e:
  print("no device counter", e)
print("cuda-free check: submit_seconds", dev)
