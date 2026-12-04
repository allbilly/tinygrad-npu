#!/usr/bin/env python3
"""Why a 2B step is 6.5 s when the scan is dispatched through AttentionPool.

The pool handshake itself measures 61 us (parked) / 1.4 ms (fast) with a single call, so the 95x
step inflation cannot be the dispatch. `AttentionPool.__enter__` also narrows the *main thread's*
affinity to CPU4; this probe separates the two by running the same steps with (a) no pool,
(b) pool entered (CPU4 pin + pool dispatch), (c) CPU4 pin only, no pool.
"""
from __future__ import annotations

import os, pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure as dm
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
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")


def main() -> int:
    ckpt = sys.argv[1]
    kv, _ = gguf_parse(ckpt)
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
    model, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
    out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
    pos = len(ids)
    for _ in range(6):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1

    def steps(tag: str, n: int = 3):
        nonlocal pos, out
        ts = []
        for _ in range(n):
            t0 = time.perf_counter()
            out = model(out, (var.bind(pos),), tp).realize()
            ts.append((time.perf_counter() - t0) * 1e3); pos += 1
        print(f"{tag:22s} {[round(v,1) for v in ts]} ms  median {st.median(ts):.1f}  affinity {sorted(os.sched_getaffinity(0))}")
        return st.median(ts)

    steps("no pool (4-7)")
    # (c) CPU4 pin only, no pool
    prev = os.sched_getaffinity(0)
    try:
        os.sched_setaffinity(0, {4})
        steps("cpu4 pin only")
    finally:
        os.sched_setaffinity(0, prev)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
