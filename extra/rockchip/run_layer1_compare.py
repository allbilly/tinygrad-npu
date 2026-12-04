#!/usr/bin/env python3
"""Compare layer 1's dequantised output: split vs the unsplit control, same prompt/token.

Usage:
  DEV=CPU:CLANG .venv/bin/python extra/rockchip/run_layer1_compare.py split   out.npy
  DEV=CPU:CLANG .venv/bin/python extra/rockchip/run_layer1_compare.py control out.npy

Both run one prefill and one decode step on the oracle prompt. The split arm uses
K_SPLIT_LAYERS={1}; the control keeps the split off and dumps layer 1 through
`packed_matmul_int8_fused(dump_buf=...)`. The prefill logits are identical, so both decode steps
consume the same token.
"""
import pathlib
import sys

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2]))

from kernels.npu import npu_linear as NL  # noqa: E402

mode = sys.argv[1]
out = pathlib.Path(sys.argv[2])
GATE = "--gate" in sys.argv
NL.SPLIT_PROBE = True
if mode == "split":
    NL.K_SPLIT_4096 = True
    NL.K_SPLIT_DEPTHS = {4096}
    NL.K_SPLIT_LAYERS = {1}
    NL.K_SPLIT_PRIVATE = True
else:
    NL.K_SPLIT_4096 = False
    NL.K_SPLIT_LAYERS = None
    NL.K_SPLIT_DEPTHS = None
    NL.K_SPLIT_PRIVATE = False

import decode_measure as dm  # noqa: E402
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"


def main() -> int:
    if GATE:
        import json
        g = json.load(open("docs/rknpu/results/k-split/ref/fused.json"))
        prompt_ids, context = g["prompt_ids"], g["context"]
    else:
        w = dm.Workload.read(pathlib.Path("extra/rockchip/oracle-prompt.json"))
        prompt_ids, context = w.prompt_ids, dm.CONTEXT
    model, _ = Transformer.from_gguf(CKPT, max_context=context)
    NL.fuse_linears(model)
    NL.replace_linears(model)
    NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, context - 1)
    ids = Tensor(list(prompt_ids), dtype="int32").reshape(1, -1)
    out_pre = model(ids, (var.bind(0),), tp).realize()
    nxt = out_pre.argmax(-1).reshape(1, 1).cast("int32")
    model(nxt, (var.bind(len(prompt_ids)),), tp).realize()
    if mode == "split":
        plan, buf, _ = NL._SPLIT_PROBE_ON[-1]
        arr = np.ctypeslib.as_array(buf).reshape(plan.shape).copy()
        layer = getattr(plan, "_probe_layer", -1)
    else:
        layer, m, n, buf = NL.LAYER1_DUMP[-1]
        arr = np.ctypeslib.as_array(buf).reshape(m, n).copy()
    np.save(out, arr)
    print(f"{mode}: layer {layer} shape {arr.shape} saved {out}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
