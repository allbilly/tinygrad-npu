#!/usr/bin/env python3
"""Which Linear calls consume the same activation at prefill?

The fused INT8 call quantises its A operand once per call. If two calls share one activation
Tensor, that quantisation is repeated for the same bytes. This prints, per call, the tagged
Linear, its (rows, columns, depth) and the identity of the input Tensor, so the duplicate work
is a count rather than an inference from kernel names.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/probe_prefill_consumers.py \
    --ckpt <gguf> --prompt 128 --context 512
"""
from __future__ import annotations

import argparse, collections, pathlib, sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402

thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402

RC.install()
from tinygrad import Device, Tensor, nn  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.llm.tokenizer import SimpleTokenizer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough "
        "for ordinary readers, and the resulting spread of literacy reshaped religion, "
        "science, and politics across Europe. ") * 8


def tag_linears(model) -> None:
  def walk(node, path, seen):
    if id(node) in seen:
      return
    seen.add(id(node))
    for key, value in list(vars(node).items()):
      p = f"{path}.{key}" if path else key
      if isinstance(value, (nn.Linear, NL.NPULinear)):
        value._tag = p
      elif isinstance(value, list):
        for i, item in enumerate(value):
          if hasattr(item, "__dict__") and not isinstance(item, Tensor):
            walk(item, f"{p}[{i}]", seen)
      elif hasattr(value, "__dict__") and not isinstance(value, Tensor):
        walk(value, p, seen)
  walk(model, "", set())


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", required=True)
  ap.add_argument("--prompt", type=int, default=128)
  ap.add_argument("--context", type=int, default=512)
  args = ap.parse_args()

  kv, _ = gguf_parse(args.ckpt)
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT)[:args.prompt]
  except Exception:
    vocab = int(kv.get(f"{kv['general.architecture']}.vocab_size") or 32000)
    ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(args.prompt - 1)]
  model, _ = Transformer.from_gguf(args.ckpt, max_context=args.context)
  tag_linears(model)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)
  tag_linears(model)

  calls: list[tuple[str, int, int, int, int]] = []
  orig = NL.NPULinear.__call__

  def wrapped(self, x, *a, **kw):
    try:
      shape = tuple(x.shape)
    except Exception:
      shape = ()
    rows = 1
    for d in shape[:-1]:
      rows *= d
    calls.append((getattr(self, "_tag", "?"), rows, self.columns, self.depth, id(x)))
    return orig(self, x, *a, **kw)

  NL.NPULinear.__call__ = wrapped
  try:
    pt = Tensor(ids, dtype="int32").reshape(1, len(ids))
    tp = Tensor([0.0])
    vs = UOp.variable("start_pos", 0, args.context - 1)
    model(pt, (vs.bind(0),), tp).realize()
  finally:
    NL.NPULinear.__call__ = orig

  print(f"\n{len(calls)} Linear calls\n")
  by_shape = collections.Counter((r, c, d) for _t, r, c, d, _i in calls)
  print("shape (rows, columns, depth), calls, distinct inputs")
  for (r, c, d), n in by_shape.most_common():
    distinct = len({i for _t, rr, cc, dd, i in calls if (rr, cc, dd) == (r, c, d)})
    print(f"  {r:5d} x {c:6d} x {d:5d}   {n:4d} calls   {distinct:4d} distinct inputs")

  print("\nper call, in order")
  seen_inputs: dict[int, int] = {}
  for t, r, c, d, i in calls:
    dup = seen_inputs.get(i)
    seen_inputs[i] = seen_inputs.get(i, 0) + 1
    print(f"  {t:44s} {r:5d} x {c:6d} x {d:5d}   input#{seen_inputs[i]}{'' if dup is None else ' SHARED'}")

  # repeated-input report: one quantisation of these bytes would serve every call on the input
  per_input = collections.Counter(i for _t, _r, _c, _d, i in calls)
  shared = {i: n for i, n in per_input.items() if n > 1}
  print(f"\ninputs used by more than one call: {len(shared)}")
  for t, r, c, d, i in calls:
    n = shared.get(i)
    if n:
      print(f"  {t:44s} {r:5d} x {c:6d} x {d:5d}   ({n} consumers)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
