#!/usr/bin/env python3
"""Attribute the two Q8_0 dequant kernels from the PROGRAM's own buffers.

Kernel name is ambiguous, the compile-time Python stack is always `model.__call__` (compilation
happens in the JIT scheduler), and per-kernel timing gives cost only. The PROGRAM that runs does
carry its buffer declarations, so printing their shapes and dtypes names the tensor the kernel is
reading.

Attribution does not need a quiet host, so this deliberately skips the calibration gate: it makes
no timing claim.

  python docs/rknpu/results/identify-kernels/inspect_program.py [name ...]
"""
import collections, pathlib, re, sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path[:0] = [str(ROOT / "extra/rockchip"), str(ROOT)]
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
RC.MAX_CALLS_PER_SEG = 1
RC.install()
from tinygrad import Device, Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import Ops, UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

ANSI = re.compile(r"\x1b\[[0-9;]*m")
WANT = set(sys.argv[1:]) or {"E_80_32_64_4", "r_16_32_4", "r_640_4_64_4"}
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"

kv, _ = gguf_parse(CKPT)
import decode_measure as dm  # noqa: E402
workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
ids = list(workload.prompt_ids)
model(Tensor(ids, dtype="int32").reshape(1, len(ids)), (var.bind(0),), tp).realize()
for i in range(3):
  model(Tensor([100 + i], dtype="int32").reshape(1, 1), (var.bind(len(ids) + i),), tp).realize()

dev = Device["ROCKCHIP"]
RC.CALL_TRACE = ([], lambda: (dev.submit_seconds * 1e3, dev.submit_count, dev.task_count))
model(Tensor([200], dtype="int32").reshape(1, 1), (var.bind(len(ids) + 3),), tp).realize()
trace, _counters = RC.CALL_TRACE
RC.CALL_TRACE = None

shown = collections.Counter()
for call in trace:
  name = ANSI.sub("", str(call.name))
  if name not in WANT or shown[name] >= 1: continue
  shown[name] += 1
  print(f"\n=== {name}  (program {getattr(call.program, 'key', None)})", flush=True)
  if call.program is None:
    print("  no program recorded"); continue
  ops = collections.Counter(u.op.name for u in call.program.toposort())
  print("  ops:", dict(ops.most_common(8)))
  for u in call.program.toposort():
    if u.op is Ops.BUFFER:
      try: print(f"  buffer shape={u.arg.shape} dtype={u.arg.dtype}", flush=True)
      except Exception as e: print(f"  buffer <{e}>", flush=True)
print(f"\ntrace {len(trace)} calls; names {sorted({ANSI.sub("", str(c.name)) for c in trace})[:12]}")
print(f"seen: {dict(shown)}; missing: {sorted(WANT - set(shown))}")
