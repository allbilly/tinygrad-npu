#!/usr/bin/env python3
"""Dump the INPUTS of each decode kernel call, which the capture never recorded.

`replay_c.Compiled.per_call` already holds `(call, ast, descs)` for every emitted call, and
`Compiled.names` holds the kernel name per call, but `dump_decode_kernels.py` exports neither. This
joins them and prints, per call: name, task count, and every argument's buffer numel / dtype /
byte offset. The offsets are what distinguish "one task over 864 columns" from "three tasks over
288 columns" -- the question the timing counters cannot answer.

  DEV=CPU:CLANG python docs/rknpu/results/split-bench/dump_inputs.py [max_calls]
"""
import sys, pathlib, collections
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
# Fail fast on the wrong renderer. Without DEV=CPU:CLANG this tree's programs compile through LLVM
# and die inside `LLVMParseIRInContext` with a pointer-type error, which reads like a kernel bug and
# is not. That failure has now cost three runs; it must be a one-line refusal instead.
from tinygrad import Device
_renderer = type(Device["CPU"].renderer).__name__
if "Clang" not in _renderer:
  raise SystemExit(f"wrong CPU renderer {_renderer}: run with DEV=CPU:CLANG (see run.sh here)")
from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL
from tinygrad.llm.kernels import replay_c as RC

MAX = int(sys.argv[1]) if len(sys.argv) > 1 else 40
instances: list = []
_init = RC.Compiled.__init__
def recording_init(self, *a, **k):
  _init(self, *a, **k)
  instances.append(self)
RC.Compiled.__init__ = recording_init

RC.REPLAY_SOURCE_OUT = None
RC.install()

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
out = model(Tensor(list(workload.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
for _ in range(3):
  out = model(out, (var.bind(len(workload.prompt_ids) + _),), tp).realize()

# `replay_c` builds one Compiled per (linear, inputs) and reuses it, so the decode plan may have been
# built during the warm-up step. Select the instance whose call names are decode kernels rather than
# assuming the last one is the decode one -- clearing the list before the traced step found none.
import collections as _c
print(f"Compiled instances recorded: {len(instances)}")
for i, c in enumerate(instances):
  kinds = _c.Counter(k for k, _ in c.plan)
  print(f"  [{i}] per_call {len(c.per_call):4d}  names {len(c.names):4d}  plan {dict(kinds)}  "
        f"first names {list(c.names[:4])}")
# Prefer an instance that actually carries generated kernel names; otherwise take the fullest one
# (this is REPORTED, not assumed: the print above says which it was).
cands = [c for c in instances if any(n.startswith(("E_", "r_")) for n in c.names)] or \
        sorted(instances, key=lambda c: -len(c.per_call))[:1]
if not cands: raise SystemExit("no Compiled with calls recorded")
comp = cands[-1]
print(f"decoded step: {len(comp.per_call)} calls, {len(comp.names)} names, "
      f"{len(comp.plan)} plan entries")
print(f"{'#':>3} {'kernel':<28}{'args (numel/dtype/offset)':<60}")
shown = collections.Counter()
for i, entry in enumerate(comp.per_call):
  # `per_call` mixes ("store", ...) tuples with (call, ast, descs) whose first element is a UOp.
  # Comparing a UOp with the string invokes UOp.__eq__ and tinygrad tries to broadcast "store",
  # which fails inside `dtypes.from_py`. Test the type, never the value.
  if isinstance(entry[0], str):
    continue
  call, ast, descs = entry
  name = comp.names[len([e for e in comp.per_call[:i] if not isinstance(e[0], str)])] if comp.names else "?"
  if name not in ("rockchip_linear_1_2560_4096", "rockchip_linear_1_9216_2560") and shown[name] >= 1:
    continue
  shown[name] += 1
  parts = []
  for slot, d in enumerate(descs):
    try:
      u = call.src[1 + ast.arg.globals[slot]]
      parts.append(f"{u.numel()}/{getattr(u.dtype,'name',u.dtype)}/{(d[2] if isinstance(d,tuple) else 0)}")
    except Exception as e:
      parts.append(f"?{type(e).__name__}")
  if sum(shown.values()) > MAX:
    break
  print(f"{i:>3} {name:<28}{' '.join(parts):<60}")
