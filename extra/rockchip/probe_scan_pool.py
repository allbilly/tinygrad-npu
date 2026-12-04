#!/usr/bin/env python3
"""A/B the scan's pool: generic rkpool (shipped) vs AttentionPool's decode-spin address.

`recurrent.c` is byte-identical to the reference's; the reference dispatches it through
`AttentionPool` (persistent workers on CPU5-7, `pool.address` at capacity==1) while `scan_native`
uses `thread_split.pool_address()`. This measures both addresses on the same model state, in one
process, short enough that thermal drift cannot explain a 20% effect.

  python extra/rockchip/probe_scan_pool.py --ckpt <gguf> --warm 10 --steps 10
"""
from __future__ import annotations

import argparse, pathlib, statistics as st, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure as dm  # pins affinity
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.install()

from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL
from kernels.cpu import scan_native as SN

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough "
        "for ordinary readers, and the resulting spread of literacy reshaped religion, science, and politics. ")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--ckpt", required=True)
    ap.add_argument("--prompt", type=int, default=128)
    ap.add_argument("--context", type=int, default=512)
    ap.add_argument("--warm", type=int, default=10)
    ap.add_argument("--steps", type=int, default=10)
    a = ap.parse_args()

    kv, _ = gguf_parse(a.ckpt)
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:a.prompt]
    model, _ = Transformer.from_gguf(a.ckpt, max_context=a.context)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, a.context - 1)
    out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
    pos = len(ids)
    for _ in range(a.warm):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1

    def arm(tag: str, steps: int):
        ts, toks = [], []
        nonlocal pos, out
        for _ in range(steps):
            t0 = time.perf_counter()
            out = model(out, (var.bind(pos),), tp).realize()
            ts.append((time.perf_counter() - t0) * 1e3)
            toks.append(int(out.item())); pos += 1
        print(f"{tag:12s} median {st.median(ts):6.2f} ms  trials {[round(v,2) for v in ts]}  ids {toks}")
        return st.median(ts), toks

    a_ms, a_ids = arm("rkpool", a.steps)

    from tinygrad.llm.kernels.rockchip_pool import AttentionPool
    pool = AttentionPool()
    with pool:
        SN.set_pool(pool)
        SN._PROGRAMS.clear()
        # first two steps rebuild the scan with the pool address; not measured
        arm("pool warm", 2)
        b_ms, b_ids = arm("attentionpool" if False else "pool", a.steps)
    print(f"\npool vs rkpool: {b_ms / a_ms:.4f}x  ({a_ms:.2f} -> {b_ms:.2f} ms)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
