#!/usr/bin/env python3
"""Per-geometry decode device time, against the reference's per-shape rows.

The decode residual is only known as an aggregate (device 61.5 vs 61.4). `fused_stats[16+slot]`
accumulates the driver's own NPU-busy nanoseconds per `(n, k)` geometry and `[32+slot]` its call
count, so each row can be compared with the reference's per-shape decode row from
`qwen35-2b-ref/report.json` under the same protocol (128 prompt, 63 intervals, ctx 512).

  python extra/rockchip/probe_device_shapes.py <gguf> [steps]
"""
from __future__ import annotations

import ctypes, json, pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.SITE_TIMING = True
RC.install()

from tinygrad import Device, Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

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
    nslots = len(RC.SITE_SLOTS)
    names = [None] * nslots
    for nm, sl in RC.SITE_SLOTS.items(): names[sl] = nm
    libs = [ctypes.CDLL(c.lib_path) for c in RC.COMPILED]

    def site():
        ns = (ctypes.c_uint64 * nslots)(); n = (ctypes.c_uint64 * nslots)()
        for lib in libs: lib.replay_times(ns, n, nslots)
        return [ns[i] for i in range(nslots)], [n[i] for i in range(nslots)]

    s0, _ = site()
    b = list(hw.fused_stats)
    t0 = time.perf_counter()
    for _ in range(steps):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1
    wall = (time.perf_counter() - t0) * 1e3 / steps
    a = list(hw.fused_stats)
    s1, sn = site()
    row_wall = {}
    for i, nm in enumerate(names):
        if nm and nm.startswith("rockchip_linear"):
            parts = nm.split("_")
            if len(parts) >= 5 and sn[i]:
                row_wall[f"{parts[-2]}x{parts[-1]}"] = (s1[i] - s0[i]) / 1e6 / steps / (sn[i] / steps) * 1000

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
    print(f"{'geometry':>12} {'calls':>5} {'busy':>7} {'submit':>7} {'ioctl-gap':>9} {'quant':>6} "
          f"{'sync':>6} {'deq':>6} {'counted':>8} {'row wall':>8}   (us/call)")
    for slot, name in sorted(NAMES.items()):
        cnt = (a[56 + slot] - b[56 + slot]) / steps
        if cnt == 0: continue

        def per(base: int) -> float:
            return (a[base + slot] - b[base + slot]) / 1e6 / steps / cnt * 1000

        busy, submit, quant, sync, deq = (per(16), per(24), per(32), per(40), per(48))
        counted = submit + quant + sync + deq
        row = row_wall.get(name, float("nan"))
        print(f"{name:>12} {cnt:5.0f} {busy:7.1f} {submit:7.1f} {submit-busy:9.1f} {quant:6.1f} "
              f"{sync:6.1f} {deq:6.1f} {counted:8.1f} {row:8.1f}")
    print("\ncounted = submit + quant + sync + deq (the whole fused call, which has no untimed region);")
    print("row wall = the same call measured independently by the replay-site timer.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
