#!/usr/bin/env python3
"""In-model attribution of the scan's per-call cost, inside rkpool itself.

The scan costs 3.16 ms/step by ablation but the census attributes 1.94 (107.9 us/call), and the
reference's own decode profile reports 89.2 us/call for the same 18 calls of byte-identical C. The
disagreement is in *what is being timed*: the C entry, or the whole dispatch including the wake.

`librkpool.so` is a real file loaded by path, so a second `ctypes.CDLL` in this process shares its
statics (unlike a CPUProgram kernel, which is dlopen'd under a hashed name). Its accumulators give,
for every scan call in a real 63-step run:

  dispatch  entry to return of rk_run          (contains the wait)
  caller    the caller's own group
  worker    each helper's group

so `dispatch - caller - max(worker)` is literally the time spent waking and joining.

  python extra/rockchip/probe_pool_account.py <gguf> [steps]
"""
from __future__ import annotations

import ctypes, pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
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

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")

SO = pathlib.Path(__file__).resolve().parent / "librkpool.so"


def main() -> int:
    ckpt = sys.argv[1]
    steps = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lib = ctypes.CDLL(str(SO))
    lib.rk_calls.restype = ctypes.c_long
    lib.rk_dispatch_total.restype = ctypes.c_longlong
    lib.rk_caller_total.restype = ctypes.c_longlong
    lib.rk_worker_total.restype = ctypes.c_longlong
    lib.rk_group_start.restype = ctypes.c_double
    lib.rk_group_end.restype = ctypes.c_double
    lib.rk_group_cpu.restype = ctypes.c_int

    kv, _ = gguf_parse(ckpt)
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
    model, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
    out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
    pos = len(ids)
    for _ in range(6):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1

    def snap():
        return (lib.rk_calls(), lib.rk_dispatch_total(), lib.rk_caller_total(),
                [lib.rk_worker_total(i) for i in range(3)])

    # Report per step so a drift in the pool shows up as drift, not as an average.
    print(f"{'step':>4} {'ms':>7} {'calls':>6} {'disp/call':>10} {'caller':>8} {'w0':>8} {'w1':>8} {'w2':>8} {'wake':>8}")
    rows = []
    prev = snap()
    for i in range(steps):
        t0 = time.perf_counter()
        out = model(out, (var.bind(pos),), tp).realize()
        ms = (time.perf_counter() - t0) * 1e3; pos += 1
        cur = snap()
        n = max(1, cur[0] - prev[0])
        d = (cur[1] - prev[1]) / n / 1e3     # us
        c = (cur[2] - prev[2]) / n / 1e3
        w = [(cur[3][k] - prev[3][k]) / n / 1e3 for k in range(3)]
        wake = d - c - max(w)
        rows.append((d, c, *w, wake, n))
        prev = cur
        print(f"{i:4d} {ms:7.2f} {n:6d} {d:10.1f} {c:8.1f} "
              f"{w[0]:8.1f} {w[1]:8.1f} {w[2]:8.1f} {wake:8.1f}")

    med = lambda k: st.median(r[k] for r in rows)
    print(f"\nmedian per call over {len(rows)} steps: dispatch {med(0):.1f} us  caller {med(1):.1f}  "
          f"workers {[round(med(2+k),1) for k in range(3)]}  wake {med(5):.1f} us")
    print(f"reference decode profile: 89.2 us/call (51.364 ms / 576 calls, 32 runs x 18)")
    # Last call's group intervals: if the workers' windows overlap the caller's, the split is real.
    starts = [lib.rk_group_start(g) for g in range(4)]
    ends = [lib.rk_group_end(g) for g in range(4)]
    cpus = [lib.rk_group_cpu(g) for g in range(4)]
    print(f"last call groups: cpu {cpus}  start {[round(v,3) for v in starts]} ms  "
          f"end {[round(v,3) for v in ends]} ms  span {max(ends)-min(starts):.3f} ms")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
