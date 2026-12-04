#!/usr/bin/env python3
"""In-model split probe: run one prefill + one decode step with SPLIT_PROBE on, then print the
difference between the split path and the single-tile path on the layer's real activation."""
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2]))

from kernels.npu import npu_linear as NL  # noqa: E402

NL.K_SPLIT_4096 = True
NL.K_SPLIT_DEPTHS = {4096}
NL.K_SPLIT_LAYERS = {1}
NL.K_SPLIT_PRIVATE = True
NL.SPLIT_PROBE = True
print(f"constants: K_SPLIT_4096={NL.K_SPLIT_4096} K_SPLIT_DEPTHS={NL.K_SPLIT_DEPTHS} "
      f"K_SPLIT_LAYERS={NL.K_SPLIT_LAYERS} K_SPLIT_PRIVATE={NL.K_SPLIT_PRIVATE}", flush=True)

import decode_measure as dm  # noqa: E402
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"


def main() -> int:
    w = dm.Workload.read(pathlib.Path("extra/rockchip/oracle-prompt.json"))
    model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
    NL.fuse_linears(model)
    NL.replace_linears(model)
    NL.prepare_linears(model)
    print(f"probe tiles prepared: {list(NL._SPLIT_PROBE_TILES)}", flush=True)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
    ids = Tensor(list(w.prompt_ids), dtype="int32").reshape(1, -1)
    out = model(ids, (var.bind(0),), tp).realize()
    nxt = out.argmax(-1).reshape(1, 1).cast("int32")
    model(nxt, (var.bind(len(w.prompt_ids)),), tp).realize()
    return 0 if NL.dump_split_probe() else 1


if __name__ == "__main__":
    raise SystemExit(main())
