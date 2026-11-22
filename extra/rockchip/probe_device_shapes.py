#!/usr/bin/env python3
"""Per-geometry decode device time, against the reference's per-shape rows.

The decode residual is only known as an aggregate (device 61.5 vs 61.4). `fused_stats[16+slot]`
accumulates the driver's own NPU-busy nanoseconds per `(n, k)` geometry and `[32+slot]` its call
count, so each row can be compared with the reference's per-shape decode row from
`qwen35-2b-ref/report.json` under the same protocol (128 prompt, 63 intervals, ctx 512).

  python extra/rockchip/probe_device_shapes.py <gguf> [steps]
"""
from __future__ import annotations

import json, pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.install()

from tinygrad import Device, Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")
NAMES = {v: f"{n}x{k}" for (n, k), v in NL._SHAPE_IDS.items()}


def main() -> int:
    ckpt = sys.argv[1]
    steps = int(sys.argv[2]) if len(sys.argv) > 2 else 12
    kv, _ = gguf_parse(ckpt)
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
    model, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
    out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
    pos = len(ids)
    for _ in range(6):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1

    hw = Device["ROCKCHIP:0"].hw
    b = list(hw.fused_stats)
    t0 = time.perf_counter()
    for _ in range(steps):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1
    wall = (time.perf_counter() - t0) * 1e3 / steps
    a = list(hw.fused_stats)

    # The reference's own decode profile, per step (its report is over 32 runs).
    ref = json.load(open(pathlib.Path(__file__).resolve().parents[2] /
                         "docs/rknpu/results/qwen35-2b-ref/report.json"))
    r = ref["native_execution"]["decode"]
    rmap = {}
    for row in r["profile"]:
        name = row["name"].split(":", 1)[1]
        if name.startswith("rockchip_int8_1_") or name.startswith("rockchip_linear_1_"):
            parts = name.split("_")
            n, k = int(parts[-3]), int(parts[-2])
            rmap[(n, k)] = (row["ms"] / r["runs"], row["calls"] / r["runs"])

    total_busy = (a[7] - b[7]) / 1e6
    print(f"wall {wall:.2f} ms/step   driver NPU-busy {total_busy/steps:.2f} ms/step "
          f"(all 131 fused calls)")
    print(f"{'geometry':>12} {'busy us/call':>13} {'calls':>6} {'ours wall':>10} {'ref wall':>9} "
          f"{'device delta':>13}")
    tb = tr = 0.0
    for slot, name in sorted(NAMES.items()):
        cnt = (a[32 + slot] - b[32 + slot]) / steps
        if cnt == 0: continue
        busy = (a[16 + slot] - b[16 + slot]) / 1e6 / steps / cnt * 1000
        key = tuple(int(v) for v in name.split("x"))
        ref_row = rmap.get(key) or rmap.get((24384, 2048) if key == (24384, 2048) else key)
        ref_call = ref_row[0] / ref_row[1] * 1000 if ref_row else float("nan")
        print(f"{name:>12} {busy:13.1f} {cnt:6.0f} {'':>10} {ref_call:9.1f} {'':>13}")
    print(f"\nreference per-shape rows are call walls (device + its host); ours here is device only")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
