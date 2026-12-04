#!/usr/bin/env python3
"""What is the host time BETWEEN replay segments on a decode step?

qwen2-05b: step 20.96 ms, device 18.10 ms -> 2.86 ms of host, of which the in-call trio is 0.78 ms (M405). The
replay runs the token as 6 C segments, so the rest is whatever happens between them: the JIT dispatch, the
per-segment ctypes call, argmax/sampling, `out.item()`. `replay_c.TRACE` records every segment with its own
duration, so the sum can be compared with the step.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/probe_between_segments.py <ckpt>
"""
import statistics as st, sys, time
import pathlib
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm
ROOT = HERE.parent.parent
sys.path.insert(0, str(ROOT))
import thread_split  # noqa: E402,F401
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = sys.argv[1]
ids = list(dm.Workload.read(HERE / "oracle-prompt.json").prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
model(Tensor(ids, dtype="int32").reshape(1, len(ids)), (var.bind(0),), tp).realize()
pos = len(ids)
for _ in range(4):
  model(Tensor([100 + pos % 20], dtype="int32").reshape(1, 1), (var.bind(pos),), tp).realize(); pos += 1

step_ms, seg_ms, nsegs, submit_ms = [], [], [], []
for _ in range(12):
  RC.TRACE = []
  t0 = time.perf_counter()
  out = model(Tensor([100 + pos % 20], dtype="int32").reshape(1, 1), (var.bind(pos),), tp).realize()
  wall = (time.perf_counter() - t0) * 1e3
  tr = RC.TRACE or []
  _ = out.item()
  pos += 1
  step_ms.append(wall)
  seg_ms.append(sum(x[1] for x in tr))
  submit_ms.append(sum(x[2] for x in tr))
  nsegs.append(len(tr))
  RC.TRACE = None
print(f"step             {st.median(step_ms):7.2f} ms")
print(f"segments/token   {st.median(nsegs):7.1f}")
print(f"sum of segments  {st.median(seg_ms):7.2f} ms")
print(f"  of which npu   {st.median(submit_ms):7.2f} ms")
print(f"between segments {st.median(step_ms) - st.median(seg_ms):7.2f} ms  "
      f"({(st.median(step_ms) - st.median(seg_ms)) / st.median(step_ms) * 100:.1f}%)")
