#!/usr/bin/env python3
"""Where a decode step's wall goes, outside the census's per-kernel timers.

The census attributes each in-graph call, but a step is `model(...) + out.item() + Python`, and the
2B ABBA says ~0.8 ms lives outside those timers. This times the three pieces separately on the same
steady state the harness uses, so the next change targets the piece that actually holds the wall.

  python extra/rockchip/probe_step_overhead.py --ckpt <gguf> --warm 14 --steps 20
"""
from __future__ import annotations

import argparse, pathlib, statistics as st, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure as dm  # pins affinity at import
import thread_split
thread_split.install()

from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.install()
RC.COLLECT_STATS = True   # this tool reads RC.stats

from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough "
        "for ordinary readers, and the resulting spread of literacy reshaped religion, "
        "science, and politics across Europe. ")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--ckpt", required=True)
    ap.add_argument("--prompt", type=int, default=128)
    ap.add_argument("--context", type=int, default=512)
    ap.add_argument("--warm", type=int, default=14)
    ap.add_argument("--steps", type=int, default=20)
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

    m_model, m_item, m_total = [], [], []
    for _ in range(a.steps):
        t0 = time.perf_counter()
        out = model(out, (var.bind(pos),), tp)
        t1 = time.perf_counter()
        out.realize()
        t2 = time.perf_counter()
        tok = int(out.item())
        t3 = time.perf_counter()
        m_model.append((t2 - t0) * 1e3); m_item.append((t3 - t2) * 1e3); m_total.append((t3 - t0) * 1e3)
        pos += 1
        assert 0 <= tok < 300000

    print(f"model+realize median {st.median(m_model):.3f} ms")
    print(f"out.item()   median {st.median(m_item):.3f} ms")
    print(f"step total   median {st.median(m_total):.3f} ms")
    print(f"replay stats: arr {RC.stats.get('arr_ms',0):.3f}  c {RC.stats.get('c_ms',0):.3f}  "
          f"probe {RC.stats.get('probe_ms',0):.3f}  py {RC.stats.get('py_ms',0):.3f}  segs {RC.stats.get('segs',0)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
