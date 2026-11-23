#!/usr/bin/env python3
"""Per-kernel attribution of ONE 128-token prefill, from counters inside the replay C.

Decode is at parity and prefill is 1.89x behind (905 ms against the reference's 479), and our own
phase line says only ~0.2 s of the 0.9 s is NPU. So the 700 ms is host work, and the reference's
prefill profile is the comparison: `native_execution.prefill.profile` in
`qwen35-2b-ref/report.json`, over 2 runs.

The replay-site timer is the same instrument that produced the decode ledger; it works for the
prefill graph unchanged because it counts per call site, not per phase.

  python extra/rockchip/probe_prefill_sites.py <gguf>
"""
from __future__ import annotations

import ctypes, pathlib, sys, time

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
import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")


def main() -> int:
    ckpt = sys.argv[1]
    kv, _ = gguf_parse(ckpt)
    try:
        ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
    except Exception:   # e.g. gemma2's tokenizer preset is not supported; timing does not need text
        vocab = len(kv["tokenizer.ggml.tokens"]) if "tokenizer.ggml.tokens" in kv else kv[f"{kv['general.architecture']}.vocab_size"]
        ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
    model, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
    prompt = Tensor(ids, dtype="int32").reshape(1, -1)
    hw = Device["ROCKCHIP:0"].hw

    # Warm: captures the graph and builds the replay segments. Timing a first call would include
    # ~0.7 s of compilation (the decode log reports compile_ms 740).
    for _ in range(2):
        model(prompt, (var.bind(0),), tp).realize()

    nslots = len(RC.SITE_SLOTS)
    names = [None] * nslots
    for name, slot in RC.SITE_SLOTS.items():
        names[slot] = name
    libs = [ctypes.CDLL(c.lib_path) for c in RC.COMPILED]

    def read():
        ns = (ctypes.c_uint64 * nslots)(); n = (ctypes.c_uint64 * nslots)()
        for lib in libs:
            lib.replay_times(ns, n)
        return [ns[i] for i in range(nslots)], [n[i] for i in range(nslots)]

    b_ns, b_n = read()
    b_sub, b_calls, b_quant, b_sync, b_deq, b_hw = (hw.fused_stats[0], hw.fused_stats[1],
                                                   hw.fused_stats[4], hw.fused_stats[5],
                                                   hw.fused_stats[6], hw.fused_stats[7])
    t0 = time.perf_counter()
    out = model(prompt, (var.bind(0),), tp).realize()
    wall = (time.perf_counter() - t0) * 1e3
    a_ns, a_n = read()

    rows = []
    for i in range(nslots):
        if names[i] is None: continue
        dn = a_n[i] - b_n[i]
        if dn == 0: continue
        rows.append(((a_ns[i] - b_ns[i]) / 1e6, dn, names[i]))
    rows.sort(reverse=True)
    total = sum(r[0] for r in rows)
    submit = (hw.fused_stats[0] - b_sub) / 1e6
    busy = (hw.fused_stats[7] - b_hw) / 1e6
    print(f"one 128-token prefill: wall {wall:.1f} ms  |  replay call sites {total:.1f} ms "
          f"({sum(r[1] for r in rows)} calls)")
    print(f"device: submit ioctl {submit:.1f} ms, driver-reported NPU-busy {busy:.1f} ms")
    print(f"host inside the fused call: quantise {(hw.fused_stats[4]-b_quant)/1e6:.1f} ms, "
          f"dequantise {(hw.fused_stats[6]-b_deq)/1e6:.1f} ms, "
          f"syncs {(hw.fused_stats[5]-b_sync)/1e6:.1f} ms, fused calls {hw.fused_stats[1]-b_calls}")
    print(f"\n{'kernel':44s} {'ms':>8} {'calls':>6}")
    for ms, calls, name in rows:
        print(f"{name:44s} {ms:8.2f} {calls:6}")
    print(f"{'TOTAL replay sites':44s} {total:8.2f}")
    print(f"{'outside every replay site':44s} {wall-total:8.2f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
