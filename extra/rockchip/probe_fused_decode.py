#!/usr/bin/env python3
"""The 2B decode step, decomposed in the replay path by the fused C's own counters.

The census table in `qwen35-2b.md` was taken with one call per replay segment, which inflates every
per-call number (it puts the executor inside the timer): its scan row said 107.9 us/call where
`rkpool`'s own accumulators, read in-model, say **13.0 us**. This probe replaces that table with the
same kind of decomposition the reference's profile has, but from inside the emitted C, so no timer
wraps the executor and nothing is multiplied by a call count:

  fused_stats[0]  submit ioctl nanoseconds      -> device
  fused_stats[4]  quantise wall (with its pool dispatch)
  fused_stats[6]  dequantise wall (with its pool dispatch)
  rkpool totals   every pool dispatch in the step (scan, norms, elementwise, qz/dq parts)

  python extra/rockchip/probe_fused_decode.py <gguf> [steps]
"""
from __future__ import annotations

import ctypes, pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.install()
RC.COLLECT_STATS = True   # this tool reads RC.stats

from tinygrad import Device, Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")
SO = pathlib.Path(__file__).resolve().parent / "librkpool.so"


def main() -> int:
    ckpt = sys.argv[1]
    steps = int(sys.argv[2]) if len(sys.argv) > 2 else 20
    lib = ctypes.CDLL(str(SO))
    lib.rk_calls.restype = ctypes.c_long
    lib.rk_dispatch_total.restype = ctypes.c_longlong
    lib.rk_caller_total.restype = ctypes.c_longlong
    lib.rk_worker_total.restype = ctypes.c_longlong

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

    def snap():
        return ([hw.fused_stats[i] for i in range(8)],
                lib.rk_calls(), lib.rk_dispatch_total(), lib.rk_caller_total(),
                [lib.rk_worker_total(i) for i in range(3)])

    print(f"{'step':>4} {'wall':>7} {'submit':>7} {'quant':>6} {'sync':>6} {'deq':>6} "
          f"{'pool':>6} {'rest':>6}")
    rows = []
    prev = snap()
    prev_exec = [RC.stats["exec_ms"]]
    for i in range(steps):
        t0 = time.perf_counter()
        out = model(out, (var.bind(pos),), tp).realize()
        wall = (time.perf_counter() - t0) * 1e3; pos += 1
        cur = snap()
        d = [(cur[0][k] - prev[0][k]) for k in range(8)]
        submit, calls, quant, syncs, deq = d[0] / 1e6, d[1], d[4] / 1e6, d[5] / 1e6, d[6] / 1e6
        hw_ms = d[7] / 1e6   # driver-reported NPU-busy (submit.user); do not shadow `hw`
        pool = (cur[2] - prev[2]) / 1e6
        exec_ms = RC.stats["exec_ms"] - prev_exec[0]
        prev_exec[0] = RC.stats["exec_ms"]
        ncalls = cur[1] - prev[1]
        # quantise and dequantise are themselves pool dispatches, so they are inside `pool`;
        # subtracting them again would double count. `rest` is everything the step does outside
        # the submits and outside every pool dispatch.
        rest = wall - submit - pool
        rows.append((wall, submit, quant, syncs, deq, pool, calls, ncalls, rest,
                     exec_ms, wall - exec_ms, hw_ms))
        prev = cur
        print(f"{i:4d} {wall:7.2f} {submit:7.2f} {quant:6.2f} {syncs:6.2f} {deq:6.2f} "
              f"{pool:6.2f} {rest:6.2f}")

    med = lambda k: st.median(r[k] for r in rows)
    print(f"\nper step, median of {len(rows)}:")
    print(f"  wall               {med(0):7.2f} ms")
    print(f"  device submit      {med(1):7.2f} ms  ({med(6)} fused calls)")
    print(f"  quantise (host)    {med(2):7.2f} ms  (inside the pool)")
    print(f"  cache syncs        {med(3):7.2f} ms  ({2*med(6):.0f} sync ioctls, outside the pool)")
    print(f"  dequantise (host)  {med(4):7.2f} ms  (inside the pool)")
    print(f"  every pool call    {med(5):7.2f} ms  ({med(7)} dispatches, all kernels)")
    print(f"  rest               {med(8):7.2f} ms  (wall - submit - pool: syncs, attention,")
    print(f"                            embedding, sampling, executor)")
    print(f"  check: submit+pool+rest = {med(1)+med(5)+med(8):.2f} vs wall {med(0):.2f}")
    print(f"  of which: replay C segments {med(9):5.2f} ms (submit + pool + syncs + loop)")
    print(f"            everything else {med(10):5.2f} ms (non-replay kernels + Python executor)")
    print(f"  driver-reported NPU-busy {med(11):7.2f} ms -> submit-path overhead "
          f"{med(1)-med(11):+.2f} ms")
    print(f"  rkpool refused (serial fallback) {lib.rk_refused()} calls")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
