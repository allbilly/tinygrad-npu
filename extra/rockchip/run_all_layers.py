#!/usr/bin/env python3
"""Dump every depth-4096 layer's output for the split arm and the unsplit control.

Run on the gate's exact prompt (128 tokens, context 139), one prefill + one decode step.
Layers are the construction indices 1,5,...,125. The control dumps through
`packed_matmul_int8_fused(dump_buf=...)`; the split arm through `_fused_split_pair(dump_buf=...)`.

Usage:
  ... run_all_layers.py split   out.npy
  ... run_all_layers.py control out.npy
"""
import pathlib
import sys

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2]))

from kernels.npu import npu_linear as NL  # noqa: E402

mode = sys.argv[1]
out = pathlib.Path(sys.argv[2])
NL.ALL_LAYER_DUMP = True
if mode == "split":
    NL.K_SPLIT_4096 = True
    NL.K_SPLIT_DEPTHS = {4096}
    NL.K_SPLIT_LAYERS = None
    NL.K_SPLIT_PRIVATE = True
else:
    NL.K_SPLIT_4096 = False
    NL.K_SPLIT_LAYERS = None
    NL.K_SPLIT_DEPTHS = None
    NL.K_SPLIT_PRIVATE = False

import json  # noqa: E402

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"


def main() -> int:
    g = json.load(open("docs/rknpu/results/k-split/ref/fused.json"))
    prompt_ids, context = g["prompt_ids"], g["context"]
    model, _ = Transformer.from_gguf(CKPT, max_context=context)
    NL.fuse_linears(model)
    NL.replace_linears(model)
    NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, context - 1)
    ids = Tensor(list(prompt_ids), dtype="int32").reshape(1, -1)
    out_pre = model(ids, (var.bind(0),), tp).realize()
    nxt = out_pre.argmax(-1).reshape(1, 1).cast("int32")
    model(nxt, (var.bind(len(prompt_ids)),), tp).realize()
    from collections import Counter
    counts = Counter(l for l, m, n, buf in NL.LAYER_DUMPS if m == 1)
    print("m=1 calls per layer >1:", {l: c for l, c in sorted(counts.items()) if c > 1},
          "| total calls", sum(counts.values()), "| distinct", len(counts), flush=True)
    best = {}
    for layer, m, n, buf in NL.LAYER_DUMPS:
        if m == 1 and layer not in best:
            best[layer] = (m, n, buf)          # first dump is the one the cached plan writes
    rows = [(layer, *best[layer]) for layer in sorted(best)]
    if not rows:
        print("no decode-step layer dumps", flush=True)
        return 1
    arrays = {str(l): np.ctypeslib.as_array(buf).reshape(m, n).copy() for l, m, n, buf in rows}
    np.savez(out, **arrays)
    shapes = {l: arrays[l].shape for l in arrays}
    print(f"{mode}: {len(rows)} layers, shapes {shapes}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
