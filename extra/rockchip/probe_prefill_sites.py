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
import thread_split
# `serial` skips the four-way pool rewrite so `wall - call sites` isolates the dispatch itself: with
# the pool installed every site pays a wake and a join, without it the site is one thread.
if "serial" not in sys.argv: thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.SITE_TIMING = True
#: Ordered per-call durations, so the prefill can be segmented per layer exactly like the reference.
RC.SITE_SEQUENCE = True
# Segment size is a module constant, so a comparison must set it before the first capture.
if len(sys.argv) > 3 and sys.argv[3].startswith("seg"):
  RC.MAX_CALLS_PER_SEG = int(sys.argv[3][3:])
RC.install()

from tinygrad import Device, Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")


def main() -> int:
    ckpt = sys.argv[1]
    seq_path = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else None
    # `pack` runs the probe with the FFN pack enabled, so a layer's row can be measured for the
    # arm instead of projected from the whole-prefill delta.
    pack = len(sys.argv) > 3 and sys.argv[3] == "pack"
    kv, _ = gguf_parse(ckpt)
    try:
        ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
    except Exception:   # e.g. gemma2's tokenizer preset is not supported; timing does not need text
        vocab = len(kv["tokenizer.ggml.tokens"]) if "tokenizer.ggml.tokens" in kv else kv[f"{kv['general.architecture']}.vocab_size"]
        ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
    if pack:
        NL.FFN_PACK_NATIVE = NL.PACK_BATCH4 = NL.PACK_POOL = True
    model, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
    # Realized once: a lazy input costs 21-22 ms per forward inside the JIT (M619).
    prompt = Tensor(ids, dtype="int32").reshape(1, -1).contiguous().realize()
    hw = Device["ROCKCHIP:0"].hw

    # Warm: captures the graph and builds the replay segments. Timing a first call would include
    # ~0.7 s of compilation (the decode log reports compile_ms 740).
    for _ in range(2):
        model(prompt, (var.bind(0),), tp).realize()

    libs = [ctypes.CDLL(c.lib_path) for c in RC.COMPILED]

    def read_seq() -> list[tuple[int, int]]:
        """(site id, ns) per executed call, in order. The id is authoritative: the emitted source
        stores it next to the duration, so a name can never be paired with another call's time."""
        out: list[tuple[int, int]] = []
        for lib in libs:
            ns = (ctypes.c_uint64 * 4096)(); sites = (ctypes.c_int * 4096)(); n = ctypes.c_int(0)
            lib.replay_sequence(ns, sites, ctypes.byref(n))
            out.extend((int(sites[i]), int(ns[i])) for i in range(n.value))
        return out
    def read_env() -> list[int]:
        """Per-library segment wall accumulators (`replay_env`), summing every segment's run."""
        buf = (ctypes.c_uint64 * 64)()
        for lib in libs:
            lib.replay_env(buf)
        return [int(buf[i]) for i in range(64)]
    read_seq()   # the warm-up passes filled the buffer; the timed pass must start empty
    e0 = read_env()
    b_sub, b_calls, b_quant, b_sync, b_deq, b_hw = (hw.fused_stats[0], hw.fused_stats[1],
                                                   hw.fused_stats[4], hw.fused_stats[5],
                                                   hw.fused_stats[6], hw.fused_stats[7])
    # Per-geometry device attribution (`npu_linear._SHAPE_IDS`): hw ns lands at [16+id] and the call
    # count at [56+id]. Without this, a per-site `ms` cannot be split into device and host, which is
    # exactly the ambiguity that made a projection family look 20-45% slower than the reference when
    # its site also carried the quantise and dequantise the reference bills separately.
    shape_before = {idx: (hw.fused_stats[16 + idx], hw.fused_stats[56 + idx])
                    for idx in NL._SHAPE_IDS.values()}
    t0 = time.perf_counter()
    out = model(prompt, (var.bind(0),), tp).realize()
    wall = (time.perf_counter() - t0) * 1e3
    seq = read_seq()
    e1 = read_env()
    envelope = (sum(e1) - sum(e0)) / 1e6
    nseg = len(libs)
    seq_named = [(RC.SITE_NAMES[site], ns) for site, ns in seq]
    if seq_path is not None:
        import json
        seq_path.write_text(json.dumps({"calls": [[n, ns] for n, ns in seq_named]}) + "\n")
        print(f"sequence written: {seq_path} ({len(seq_named)} calls)", flush=True)

    agg = {}
    for name, ns in seq_named:
        ms, calls = agg.get(name, (0.0, 0))
        agg[name] = (ms + ns / 1e6, calls + 1)
    rows = sorted(((ms, calls, name) for name, (ms, calls) in agg.items()), reverse=True)
    total = sum(r[0] for r in rows)
    submit = (hw.fused_stats[0] - b_sub) / 1e6
    busy = (hw.fused_stats[7] - b_hw) / 1e6
    print(f"one 128-token prefill: wall {wall:.1f} ms  |  replay call sites {total:.1f} ms "
          f"({sum(r[1] for r in rows)} calls)")
    print(f"device: submit ioctl {submit:.1f} ms, driver-reported NPU-busy {busy:.1f} ms")
    # Where the wall outside the call sites sits. `replay_env` sums each segment's own wall, so
    # envelope - sites is in-segment overhead (pool dispatch, guards) and wall - envelope is the
    # Python between segments. Naming them separately is what decides which one a fix can reach.
    print(f"outside the call sites: {wall - total:.2f} ms total = "
          f"{envelope - total:.2f} in-segment + {wall - envelope:.2f} between segments"
          f" ({nseg} segments)")
    print(f"host inside the fused call: quantise {(hw.fused_stats[4]-b_quant)/1e6:.1f} ms, "
          f"dequantise {(hw.fused_stats[6]-b_deq)/1e6:.1f} ms, "
          f"syncs {(hw.fused_stats[5]-b_sync)/1e6:.1f} ms, fused calls {hw.fused_stats[1]-b_calls}")
    print(f"\n{'kernel':44s} {'ms':>8} {'calls':>6}")
    for ms, calls, name in rows:
        print(f"{name:44s} {ms:8.2f} {calls:6}")
    print(f"{'TOTAL replay sites':44s} {total:8.2f}")
    by_kn = {}
    for ms, calls, name in rows:
        if not name.startswith("rockchip_linear_"):
            continue
        _, _, m, n, k = name.split("_")
        # `_SHAPE_IDS` is keyed `(n, k)` (`npu_linear.py:938`), not `(k, n)`.
        by_kn[(int(n), int(k))] = (ms, calls)
    print(f"\n{'family (n x k)':22s} {'site ms':>8} {'hw ms':>8} {'host ms':>8} {'calls':>6} {'us/call':>8}")
    for (n, k), idx in sorted(NL._SHAPE_IDS.items(), key=lambda kv: -(by_kn.get(kv[0], (0, 0))[0])):
        if (n, k) not in by_kn:
            continue
        site_ms, calls = by_kn[(n, k)]
        hw_ms = (hw.fused_stats[16 + idx] - shape_before[idx][0]) / 1e6
        done = hw.fused_stats[56 + idx] - shape_before[idx][1]
        print(f"{f'{n} x {k}':22s} {site_ms:8.2f} {hw_ms:8.2f} {site_ms - hw_ms:8.2f} "
              f"{done:6d} {site_ms / max(done, 1) * 1000:8.1f}")
    print(f"{'outside every replay site':44s} {wall-total:8.2f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
