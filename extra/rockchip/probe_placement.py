#!/usr/bin/env python3
"""Print the IOMMU domain and IOVA of every decode-4096 weight in our model.

For each NPULinear whose packed tiles include a 4096-deep tile, print the Linear's domain, the
tile's n/k, its IOVA (`.dma`) and size. Then count the 96 per-token 4096 calls by domain so the
distribution can be compared with the reference profile's 65 calls on ROCKCHIP and 31 on
ROCKCHIP:1.
"""
import pathlib
import sys
from collections import Counter

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2]))

from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"


def main() -> int:
    model, _ = Transformer.from_gguf(CKPT, max_context=139)
    NL.fuse_linears(model)
    NL.replace_linears(model)
    NL.prepare_linears(model)
    rows = []
    NL._walk(model, lambda l: (rows.append(l) if isinstance(l, NL.NPULinear) else None, l)[1])
    calls = Counter()
    print("layer depth columns domain tile n k dma size")
    for l in sorted(rows, key=lambda x: x.layer_index):
        for c0, k0, codes, _ in l.packed:
            n = min(NL.TILE, l.columns - c0)
            k = min(NL.K_TILE, l.depth - k0)
            if k != 4096:
                continue
            buf = codes.uop.buffer._buf
            print(f"{l.layer_index:5d} {l.depth:5d} {l.columns:7d} {l.device:11s} "
                  f"{c0:5d} {n:5d} {k:5d} {buf.dma:12d} {codes.uop.buffer._buf.size:9d}")
            # one call per packed 4096 tile; the ffn_down 9216 Linears contribute two each
            calls[l.device] += 1
    print("calls by domain:", dict(calls), "total", sum(calls.values()))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
