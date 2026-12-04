#!/usr/bin/env python3
"""In-process ABBA of the pool's decode spin, the reference's `ONPU_GDN_DECODE_SPIN`.

Every one of the 242 pool dispatches per step pays a worker wake if the helpers have parked on `wfe`
(rkpool parks after 2000 spins because the NPU ioctl blocks for hundreds of microseconds). The
reference keeps its decode workers spinning and measured +11% decode with it
(`benchmark-rwkv7-pool-spin-verification-v1`).

Both arms run inside one process, interleaved A,B,B,A, with the temperature read before every arm, so
thermal drift cannot be attributed to the arm that ran later. The pool mode is runtime state in
librkpool.so, so no kernel is recompiled between arms and no cache can leak one arm's binary into the
other.

  python extra/rockchip/ab_pool_spin.py <gguf> [steps-per-arm]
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
TEMP = pathlib.Path("/sys/class/thermal/thermal_zone0/temp")


def temp() -> float:
    return int(TEMP.read_text()) / 1000.0


def main() -> int:
    ckpt = sys.argv[1]
    steps = int(sys.argv[2]) if len(sys.argv) > 2 else 25
    lib = ctypes.CDLL(str(SO))
    lib.rk_set_spin.argtypes = [ctypes.c_int]

    kv, _ = gguf_parse(ckpt)
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
    model, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
    out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
    pos = len(ids)
    for _ in range(6):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1

    def arm(spin: int):
        nonlocal out, pos
        lib.rk_set_spin(spin)
        t_before = temp()
        ts = []
        for _ in range(steps):
            t0 = time.perf_counter()
            out = model(out, (var.bind(pos),), tp).realize()
            ts.append((time.perf_counter() - t0) * 1e3); pos += 1
        lib.rk_set_spin(0)
        print(f"spin={spin}  median {st.median(ts):6.2f} ms  mean {st.mean(ts):6.2f}  "
              f"spread {min(ts):.2f}-{max(ts):.2f}  temp {t_before:.1f}->{temp():.1f} C", flush=True)
        return st.median(ts)

    # Order A,B,B,A: the two cross pairs (B1/A1, A2/B2) each straddle the same thermal mid-point.
    a1 = arm(0); b1 = arm(1); b2 = arm(1); a2 = arm(0)
    pairs = [(b1 / a1), (a2 / b2)]
    print(f"\nspin/wfe: {pairs[0]:.4f}x and {pairs[1]:.4f}x  ({(pairs[0]+pairs[1])/2 - 1:+.2%})  "
          f"| wfe {a1:.2f}/{a2:.2f}  spin {b1:.2f}/{b2:.2f}")
    print("ratio < 1 means spin is faster" )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
