#!/usr/bin/env python3
"""One scan call, three dispatch paths: rkpool, AttentionPool fast, AttentionPool parked.

`recurrent.c` is identical to the reference's, so the 2B's scan gap (107.9 vs 88.7 us) is dispatch.
Wiring the pool into the model made a step 95x slower, so this isolates a single call and reports,
per mode: the wall, the output hash, and the pool's own `pool_calls` delta (a call that falls back
to serial never increments it).
"""
from __future__ import annotations

import ctypes, hashlib, pathlib, statistics as st, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import thread_split; thread_split.install()

import numpy as np
from tinygrad import Tensor
from kernels.cpu import scan_native as SN

SHAPE = dict(batch=1, heads=16, tokens=1, value_dim=128, key_dim=128, alpha_dim=1)


def inputs():
    rng = np.random.default_rng(7)
    b, h, t, vd, kd = SHAPE["batch"], SHAPE["heads"], SHAPE["tokens"], SHAPE["value_dim"], SHAPE["key_dim"]
    mk = lambda *s: Tensor((rng.standard_normal(s) * 0.3).astype(np.float32))
    q = mk(b, h, t, kd); k = mk(b, h, t, kd); v = mk(b, h, t, vd)
    beta = mk(b, h, t); alpha = mk(b, h, t, 1)
    state = mk(b, h, kd, vd)
    return q, k, v, beta, alpha, state, rng


def run(mode: str, pool, steps: int = 20):
    q, k, v, beta, alpha, state, _ = inputs()
    SN._PROGRAMS.clear()
    # `_build` does `from thread_split import pool_address` inside the function, so patching the
    # module attribute is enough to re-emit the scan against a different entry point.
    orig = thread_split.pool_address
    if mode == "fast":
        thread_split.pool_address = lambda: pool.address
    elif mode == "parked":
        thread_split.pool_address = lambda: pool.prefill_address
    c0 = pool.lib.pool_calls() if pool is not None else 0
    t0_stats = [0] * 6
    if pool is not None:
        pool.lib.pool_timing.argtypes = [ctypes.POINTER(ctypes.c_uint64)]
        arr0 = (ctypes.c_uint64 * 6)(); pool.lib.pool_timing(arr0)
        t0_stats = [arr0[i] for i in range(6)]
    for _ in range(3):
        o, _st = SN.gated_delta_scan_simd(q, k, v, beta, alpha, state)
        o.realize()
    ts = []
    for _ in range(steps):
        t0 = time.perf_counter()
        o, _st = SN.gated_delta_scan_simd(q, k, v, beta, alpha, state)
        o.realize()
        ts.append((time.perf_counter() - t0) * 1e6)
    digest = hashlib.sha256(o.numpy().tobytes()).hexdigest()[:16]
    c1 = pool.lib.pool_calls() if pool is not None else 0
    timing = ""
    if pool is not None:
        pool.lib.pool_timing.argtypes = [ctypes.POINTER(ctypes.c_uint64)]
        arr = (ctypes.c_uint64 * 6)()
        pool.lib.pool_timing(arr)
        d = [arr[i] - t0_stats[i] for i in range(6)]
        n = max(1, c1 - c0)
        timing = (f"  wait {d[0]/n/1e6:7.3f} ms/call ({d[1]/n:6.0f} rounds)"
                  f"  main {d[5]/n/1e3:7.1f} us  workers {[round(d[2+i]/n/1e3,1) for i in range(3)]} us")
    thread_split.pool_address = orig
    print(f"{mode:8s} median {st.median(ts):8.1f} us  min {min(ts):8.1f}  hash {digest}  pool_calls +{c1-c0}{timing}")
    return st.median(ts), digest


def main() -> int:
    run("rkpool", None)
    from tinygrad.llm.kernels.rockchip_pool import AttentionPool
    pool = AttentionPool()
    with pool:
        run("fast", pool)
        run("parked", pool)
    pool.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
