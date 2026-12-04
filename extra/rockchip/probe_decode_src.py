#!/usr/bin/env python3
"""Dump the source of every kernel a decode step actually calls, keyed by its own body.

The site table names kernels structurally (`E_256_4` is "256 float4, 4 buffers"), and one name
covers several different ops, so a fusion cannot be planned from the table alone: `qwen3-06b-src`
is a prefill dump whose `E_256_4` is a masked gather, not the residual add the decode order
suggests. This walks the replay's own call list and writes each distinct body, so the op is read
from its source rather than inferred from its name.

  DEV=CPU HALF=1 .venv/bin/python extra/rockchip/probe_decode_src.py <gguf> <out-dir> [steps]

Writes `<out-dir>/<name>.<hash6>.c` and prints a table of name, calls/token and body size.
"""
from __future__ import annotations

import collections
import hashlib
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  pin the A76 cluster before any worker exists
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import Ops, UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = sys.argv[1]
OUT = pathlib.Path(sys.argv[2])
STEPS = int(sys.argv[3]) if len(sys.argv) > 3 else 3


def bodies() -> dict[str, str]:
  """name -> source for every PROGRAM body the compiled segments call."""
  found: dict[str, str] = {}
  for comp in RC.COMPILED:
    for entry in comp.per_call:
      if entry[0] == "store":
        continue
      ast = entry[1]
      if not isinstance(ast, UOp) or ast.op is not Ops.PROGRAM:
        continue
      body = ast
      name = body.src[0].arg.function_name
      src = body.src[2].arg
      found[name] = src
  return found


def main() -> int:
  OUT.mkdir(parents=True, exist_ok=True)
  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128)
  tp = Tensor([0.0])
  vs0 = UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs0,), tp).realize()                       # capture + compile the prefill graph
  vs = UOp.variable("start_pos", 0, 511).bind(200)
  tok = Tensor([200], dtype="int32").reshape(1, 1)
  for _ in range(2):
    model(tok, (vs,), tp).realize()                       # append the decode shapes
  src = bodies()
  print(f"{len(src)} distinct kernel bodies in the decode plan\n")
  counts = collections.Counter()
  for comp in RC.COMPILED:
    for entry in comp.per_call:
      if entry[0] == "store":
        continue
      ast = entry[1]
      if isinstance(ast, UOp) and ast.op is Ops.PROGRAM:
        counts[ast.src[0].arg.function_name] += 1
  for name, text in sorted(src.items(), key=lambda kv: -len(kv[1].splitlines())):
    h = hashlib.sha256(text.encode()).hexdigest()[:6]
    (OUT / f"{name}.{h}.c").write_text(text)
    print(f"{name:34} {len(text.splitlines()):5} lines  {len(text):6} B  {text.count('Lidx'):4} loop idx")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
