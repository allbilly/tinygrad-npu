#!/usr/bin/env python3
"""Per-kernel attribution in the replay path, from counters inside the emitted replay C.

`rest = wall - submit - every pool dispatch` is ~3.9 ms of the 2B step, and everything outside the
replay program is only 0.41 ms of it, so ~2.2 ms is spent inside replay call sites that no counter
covers: attention, the Q8 embedding, sampling, and whatever else the plan emits. This reads that
back per kernel name.

  python extra/rockchip/probe_replay_sites.py <gguf> [steps]
"""
from __future__ import annotations

import ctypes, pathlib, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.SITE_TIMING = True          # must be set before the first capture builds a segment
RC.install()

from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")


def main() -> int:
    ckpt = sys.argv[1]
    steps = int(sys.argv[2]) if len(sys.argv) > 2 else 12
    kv, _ = gguf_parse(ckpt)
    try:
        ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
    except Exception:   # unsupported tokenizer preset; timing does not need real text
        vocab = len(kv["tokenizer.ggml.tokens"]) if "tokenizer.ggml.tokens" in kv else kv[f"{kv['general.architecture']}.vocab_size"]
        ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
    model, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
    out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
    pos = len(ids)
    for _ in range(6):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1

    nslots = len(RC.SITE_SLOTS)
    names = [None] * nslots
    for name, slot in RC.SITE_SLOTS.items():
        names[slot] = name
    libs = [ctypes.CDLL(c.lib_path) for c in RC.COMPILED]

    def read():
        ns = (ctypes.c_uint64 * nslots)()
        n = (ctypes.c_uint64 * nslots)()
        for lib in libs:
            lib.replay_times(ns, n, nslots)
        return [ns[i] for i in range(nslots)], [n[i] for i in range(nslots)]

    b_ns, b_n = read()
    def read_env():
        buf = (ctypes.c_uint64 * 64)()
        for lib in libs:
            lib.replay_env(buf)
        return [buf[i] for i in range(64)]

    e0 = read_env()
    t0 = time.perf_counter()
    for _ in range(steps):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1
    wall = (time.perf_counter() - t0) * 1e3 / steps
    a_ns, a_n = read()
    e1 = read_env()

    rows = []
    for i in range(nslots):
        if names[i] is None: continue
        dns, dn = a_ns[i] - b_ns[i], a_n[i] - b_n[i]
        if dn == 0: continue
        rows.append((dns / 1e6 / steps, dn / steps, names[i]))
    rows.sort(reverse=True)
    total = sum(r[0] for r in rows)
    print(f"wall {wall:.2f} ms/step  |  replay call sites total {total:.2f} ms/step "
          f"({sum(r[1] for r in rows):.0f} calls/step)")
    print(f"{'kernel':44s} {'ms/step':>8} {'calls':>7} {'us/call':>8}")
    for ms, calls, name in rows:
        print(f"{name:44s} {ms:8.3f} {calls:7.1f} {ms / max(calls, 1e-9) * 1000:8.1f}")
    print(f"{'TOTAL':44s} {total:8.3f}")
    print(f"{'outside every replay site':44s} {wall - total:8.3f}")
    env_ms = (sum(e1) - sum(e0)) / 1e6 / steps
    print(f"{'segment envelope (packing + calls)':44s} {env_ms:8.3f} ms/step")
    print(f"{'  envelope - call sites (packing)':44s} {env_ms - total:8.3f} ms/step")
    print(f"{'  wall - envelope (python between segs)':44s} {wall - env_ms:8.3f} ms/step")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
