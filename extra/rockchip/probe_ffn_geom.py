#!/usr/bin/env python3
"""Print the FFN Linears' fused geometry, as the model actually builds them.

The pack port has to know the exact partition it must produce (down K tiles) and the exact plane
layout it must read (gate/up width, separate or one buffer), and both are decided by `fuse_linears`,
the tile width and `prepare`'s packing loop. Deriving them by hand from constants has produced two
wrong shapes in this project, so read them off the built model instead.

  DEV=CPU python extra/rockchip/probe_ffn_geom.py
"""
from __future__ import annotations
import pathlib, sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split as TS
TS.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"

model, _ = Transformer.from_gguf(CKPT, max_context=512)
NL.fuse_linears(model)
NL.replace_linears(model)
NL.prepare_linears(model)

seen: dict = {}
blocks = [b for b in getattr(model, "blk", getattr(model, "layers", [])) if hasattr(b, "ffn_gateup") or hasattr(b, "ffn_down")]
print(f"blocks_with_ffn {len(blocks)}")
for i, b in enumerate(getattr(model, "blk", getattr(model, "layers", []))):
  for name in ("ffn_gateup", "ffn_down", "ffn_gate", "ffn_up"):
    lin = getattr(b, name, None)
    if not isinstance(lin, NL.NPULinear):
      continue
    ents = tuple((g, c0, k0) for g, c0, k0, _w, _s in lin.packed)
    tag = (name, lin.columns, lin.depth, lin.tile, getattr(lin, "accepts_split", None),
           getattr(lin, "accepts_residual", None), len(ents), ents[:4])
    if tag not in seen:
      seen[tag] = i
for tag, i in seen.items():
  name, cols, depth, tile, split, res, n, ents = tag
  print(f"first_layer {i:2d} {name:10s} columns {cols:6d} depth {depth:6d} tile {tile:6d} "
        f"accepts_split {split} accepts_residual {res} entries {n} {ents}")
g = [t for t in seen if t[0] == "ffn_gateup"]
d = [t for t in seen if t[0] == "ffn_down"]
raise SystemExit(0 if len(g) == 1 and len(d) >= 1 else 1)
