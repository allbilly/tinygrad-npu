#!/usr/bin/env python3
"""Attribute a kernel from the PROGRAM under `do_compile`: buffer shapes and dtypes.

Three methods failed: kernel name (shape-encoded, shared), Python stack at compile time (always
`model.__call__`, because compilation happens in the JIT scheduler), and the captured CALL's
toposort (buffers are linearised to PARAM by then).

`do_compile(ctx, prg, source)` still holds the PROGRAM *before* linearisation, and the compiler
hook is called from it. So walk up the stack to the frame with `prg` and print every BUFFER with
its shape and dtype. That names the tensor.

  python docs/rknpu/results/identify-kernels/inspect_graph.py [name ...]
"""
import collections, pathlib, re, sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path[:0] = [str(ROOT / "extra/rockchip"), str(ROOT)]
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.runtime.support.compiler_cpu import ClangCompiler  # noqa: E402
from tinygrad.uop.ops import Ops  # noqa: E402

ANSI = re.compile(r"\x1b\[[0-9;]*m")
ENTRY = re.compile(r"void\s+([A-Za-z_]\w*)\s*\(")
WANT = set(sys.argv[1:]) or {"E_80_32_64_4", "r_16_32_4", "r_640_4_64_4", "E_262144_4"}
shown: collections.Counter = collections.Counter()
_orig = ClangCompiler.compile_cached


def find_prg():
  f = sys._getframe(2)
  for _ in range(8):
    if f is None: return None
    if "prg" in f.f_locals and isinstance(f.f_locals["prg"], object) and hasattr(f.f_locals["prg"], "toposort"):
      return f.f_locals["prg"]
    f = f.f_back
  return None


def hooked(self, src: str):
  m = ENTRY.search(ANSI.sub("", src))
  name = m.group(1) if m else "?"
  if name in WANT and shown[name] < 1:
    shown[name] += 1
    print(f"\n=== {name}", flush=True)
    prg = find_prg()
    if prg is None:
      print("  (no PROGRAM frame found)", flush=True)
    else:
      seen = set()
      for u in prg.toposort():
        # shape/dtype live on the UOp; the Buffer arg only carries size/device.
        if u.op is Ops.BUFFER and id(u.arg) not in seen:
          seen.add(id(u.arg))
          print(f"  BUFFER shape={tuple(u.shape)} dtype={u.dtype} nbytes={getattr(u.arg, 'size', '?')}", flush=True)
        elif u.op is Ops.STORE:
          b = u.src[0]
          if b.op is Ops.BUFFER and id(b.arg) not in seen:
            seen.add(id(b.arg))
            print(f"  STORE  shape={tuple(b.shape)} dtype={b.dtype} nbytes={getattr(b.arg, 'size', '?')}", flush=True)
  return _orig(self, src)


ClangCompiler.compile_cached = hooked

import decode_measure as dm  # noqa: E402
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
kv, _ = gguf_parse(CKPT)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
ids = list(workload.prompt_ids)
model(Tensor(ids, dtype="int32").reshape(1, len(ids)), (var.bind(0),), tp).realize()
for i in range(3):
  model(Tensor([100 + i], dtype="int32").reshape(1, 1), (var.bind(len(ids) + i),), tp).realize()
print(f"\nseen: {dict(shown)}; missing: {sorted(WANT - set(shown))}")
