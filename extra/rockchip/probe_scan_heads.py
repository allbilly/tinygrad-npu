#!/usr/bin/env python3
"""Per-call cost of the scan kernel in the replay path, 16 heads vs 8.

In-model the census/ablation says 176 us per call and the reference's profile says 88.7 for the same
18 calls and byte-identical source. Two hypotheses: our heads take twice as long, or our call
processes twice as many heads. A JIT-captured call removes the eager overhead (11.8 ms) that made the
earlier probe useless, so the per-call cost here is comparable to in-model.
"""
from __future__ import annotations

import pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure as dm  # pins affinity
import thread_split; thread_split.install()

import numpy as np
from tinygrad import Tensor
from tinygrad.engine.jit import TinyJit
from kernels.cpu import scan_native as SN


def bench(heads: int, steps: int = 20):
    rng = np.random.default_rng(11)
    b, t, kd, vd = 1, 1, 128, 128
    mk = lambda *s: Tensor((rng.standard_normal(s) * 0.3).astype(np.float32)).contiguous().realize()
    q, k, v = mk(b, heads, t, kd), mk(b, heads, t, kd), mk(b, heads, t, vd)
    beta, alpha = mk(b, heads, t), mk(b, heads, t, 1)
    state = mk(b, heads, kd, vd)
    SN._PROGRAMS.clear()
    f = TinyJit(lambda: SN.gated_delta_scan_simd(q, k, v, beta, alpha, state))
    for _ in range(3):
        o, _s = f(); o.realize()
    ts = []
    for _ in range(steps):
        t0 = time.perf_counter()
        o, _s = f()
        o.realize()
        ts.append((time.perf_counter() - t0) * 1e6)
    print(f"heads {heads:2d}: median {st.median(ts):7.1f} us/call  min {min(ts):7.1f}  "
          f"({st.median(ts)/heads:5.1f} us/head)")


def main() -> int:
    bench(16)
    bench(8)
    bench(16)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
