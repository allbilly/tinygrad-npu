#!/usr/bin/env python3
"""Map every packed Linear in a model to its module path, so call counts can be attributed.

`attr_by_name` gives `rockchip_linear_1_12288_1536 x 55` -- a shape and a count, with no way to tell
which module that is or whether it shares an input with a neighbour (the only thing that decides if
two calls can become one submit). This walks the prepared model and prints, per NPULinear:

    module.path  columns x depth  tile  ->  the kernel name `attr_by_name` shows

  DEV=CPU .venv/bin/python extra/rockchip/linear_map.py [--ckpt PATH] [--group b|attn|all]
"""
from __future__ import annotations

import argparse
import collections
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

from tinygrad import nn, Tensor  # noqa: E402,F401
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402


def walk(node, prefix: str, out: list, depth: int = 0) -> None:
  if depth > 8:
    return
  for name, value in list(vars(node).items()) if hasattr(node, "__dict__") else []:
    path = f"{prefix}.{name}" if prefix else name
    if isinstance(value, NL.NPULinear):
      out.append((path, value))
    elif isinstance(value, (list, tuple)):
      for i, item in enumerate(value):
        if isinstance(item, NL.NPULinear):
          out.append((f"{path}[{i}]", item))
        elif hasattr(item, "__dict__") and not isinstance(item, Tensor):
          walk(item, f"{path}[{i}]", out, depth + 1)
    elif hasattr(value, "__dict__") and not isinstance(value, Tensor) and not isinstance(value, (int, float, str)):
      walk(value, path, out, depth + 1)


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", default="/home/orangepi/vlm-bench/baseline-20261021/checkpoints/"
                                   "Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf")
  ap.add_argument("--group", default="all", choices=("all", "b", "attn"))
  args = ap.parse_args()

  model, _ = Transformer.from_gguf(args.ckpt, max_context=512)
  NL.fuse_linears(model)
  n = NL.replace_linears(model)
  print(f"replace_linears -> {n} NPULinear, fused weight {NL.packed_weight_bytes(model)/1e9:.3f} GB")

  found: list = []
  walk(model, "", found)
  print(f"walked {len(found)} packed Linears\n")

  rows = []
  for path, lin in found:
    cols = getattr(lin, "columns", None)
    depth = getattr(lin, "depth", None)
    tile = getattr(lin, "tile", None)
    rows.append((path, cols, depth, tile))

  if args.group == "b":
    rows = [r for r in rows if ".blk[" not in r[0] and "blk." not in r[0]]
  elif args.group == "attn":
    rows = [r for r in rows if "attn" in r[0]]

  print(f"{'module path':56}{'n':>7}{'k':>7}{'tile':>6}")
  for path, cols, depth, tile in rows:
    p = path.replace("model.", "")
    print(f"{p[:56]:56}{cols if cols is not None else -1:7}{depth if depth is not None else -1:7}"
          f"{tile if tile is not None else -1:6}")

  print("\nby shape (what attr_by_name prints on the left):")
  for (cols, depth), c in collections.Counter((r[1], r[2]) for r in rows).most_common():
    print(f"  rockchip_linear_1_{cols}_{depth}: {c}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
