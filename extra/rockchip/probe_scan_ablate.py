#!/usr/bin/env python3
"""Ablate the scan to measure its true in-model share (census says 18 x 107.9 us = 1.94 ms).

The census attributes per-kernel time from the replay; an ablation is the independent check, because
it removes the work from the whole step. The stub returns a zero output and the untouched state, so
the model produces garbage but the rest of the graph, the submit sequence and the host path are
unchanged.

  python extra/rockchip/probe_scan_ablate.py <gguf>
"""
from __future__ import annotations

import pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure as dm  # pins affinity
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.install()

from tinygrad import Tensor, dtypes
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL
from kernels.cpu import scan_native as SN

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")


def step_times(model, out, tp, var, pos, n):
    ts = []
    for _ in range(n):
        t0 = time.perf_counter()
        out = model(out, (var.bind(pos),), tp).realize()
        ts.append((time.perf_counter() - t0) * 1e3); pos += 1
    return out, pos, st.median(ts), ts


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

    out, pos, base, ts = step_times(model, out, tp, var, pos, 5)
    print(f"baseline   median {base:6.2f} ms  {[round(v,2) for v in ts]}")

    # Ablate: same call sites, zero output, state untouched.
    real = SN.gated_delta_scan_simd
    cache: dict = {}

    def stub(q, k, v, beta, alpha, state):
        # the model expects (batch, tokens, heads, value_dim) from the scan
        key = (q.shape[0], q.shape[1], v.shape[-1])
        zeros = cache.get(key)
        if zeros is None:
            zeros = cache[key] = Tensor.zeros(key[0], 1, key[1], key[2], device="CPU", dtype=dtypes.float)
        return zeros, state

    SN.gated_delta_scan_simd = stub
    model.prefill_jit.reset(); model.rollout_jit.reset()
    out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
    pos = len(ids)
    for _ in range(3):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1
    out, pos, abl, ts2 = step_times(model, out, tp, var, pos, 5)
    print(f"scan no-op median {abl:6.2f} ms  {[round(v,2) for v in ts2]}")
    print(f"scan share {base - abl:+.2f} ms/step  (census said 1.94)")
    SN.gated_delta_scan_simd = real
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
