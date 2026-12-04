#!/usr/bin/env python3
"""In-model A/B of the scan's dispatch: 4-way pool vs serial, measured by ablation-style steps.

The scan costs 3.16 ms/step and ~100 us of each 176 us call is fixed (16-vs-8-head scaling). An empty
pool dispatch measures 61 us, so the 4-way split may not pay for itself at 16 heads. Both arms run the
same model, same inputs, same number of steps; only scan_native.POOLED differs, with the program cache
and JITs reset between arms so the emitted source is rebuilt.

  python extra/rockchip/probe_scan_pooled.py <gguf>
"""
from __future__ import annotations

import pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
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
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")


def main() -> int:
    ckpt = sys.argv[1]
    kv, _ = gguf_parse(ckpt)
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
    model, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)

    def arm(pooled: bool, recapture: bool):
        SN.POOLED = pooled
        SN._PROGRAMS.clear()
        out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp)
        if recapture:
            model.prefill_jit.reset(); model.rollout_jit.reset()
        out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
        pos = len(ids)
        for _ in range(6):
            out = model(out, (var.bind(pos),), tp).realize(); pos += 1
        ts = []
        for _ in range(5):
            t0 = time.perf_counter()
            out = model(out, (var.bind(pos),), tp).realize()
            ts.append((time.perf_counter() - t0) * 1e3); pos += 1
        print(f"pooled={pooled!s:5s} median {st.median(ts):6.2f} ms  {[round(v,2) for v in ts]}", flush=True)
        return st.median(ts)

    a = arm(True, True)
    b = arm(False, True)
    c = arm(True, True)
    print(f"\nserial vs pooled: {b/a:.4f}x ({a:.2f} -> {b:.2f}); pooled rerun {c:.2f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
