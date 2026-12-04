#!/usr/bin/env python3
"""Time `packed_matmul_int8_fused` in-model, and report what is left outside it.

The ported tree spends 34.8 ms of host time per prefill submit (22.09 s host / 635
submits) while its NPU time is only 0.67 ms per submit. Before porting the archive's
~3,000-line replay layer, this asks whether that 34.8 ms is inside the fused call or
outside it -- they need completely different fixes.

In-model, not isolated: the wrapper is installed and the benchmark runs normally, because
an isolated timing of the same function does not predict its in-model cost.

Usage (from ~/pr/tinygrad):
  DEV=CPU .venv/bin/python extra/rockchip/profile_fused_call.py -- <bench_llm args>
"""
from __future__ import annotations

import json
import os
import runpy
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))


def main() -> int:
    argv = [a for a in sys.argv[1:] if a != "--"]
    if not argv:
        print("no bench_llm args given", file=sys.stderr)
        return 2

    sys.path.insert(0, HERE)
    from kernels.npu import npu_linear

    original = npu_linear.packed_matmul_int8_fused
    stats = {"calls": 0, "ns": 0, "max_ns": 0}

    def wrapped(*args, **kwargs):
        start = time.perf_counter_ns()
        result = original(*args, **kwargs)
        elapsed = time.perf_counter_ns() - start
        stats["calls"] += 1
        stats["ns"] += elapsed
        stats["max_ns"] = max(stats["max_ns"], elapsed)
        return result

    npu_linear.packed_matmul_int8_fused = wrapped
    print(json.dumps({"event": "patch", "target": "packed_matmul_int8_fused"}), flush=True)

    sys.argv = ["bench_llm"] + argv
    try:
        runpy.run_path(os.path.join(HERE, "bench_llm.py"), run_name="__main__")
    finally:
        calls = max(1, stats["calls"])
        print(json.dumps({"event": "fused_stats", "calls": stats["calls"],
                          "total_s": round(stats["ns"] / 1e9, 2),
                          "ms_per_call": round(stats["ns"] / calls / 1e6, 3),
                          "max_ms": round(stats["max_ns"] / 1e6, 2)}), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
