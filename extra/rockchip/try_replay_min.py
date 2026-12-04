#!/usr/bin/env python3
"""Measure the reduced replay builder's COVERAGE without executing it.

BUILD_ONLY mode builds a `replay()` for each captured linear, then runs the ordinary
executor anyway. So this reports how much of a real prefill the builder can express --
the number that decides whether executing it is worth wiring -- with zero correctness
risk to the run.

Usage: PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/try_replay_min.py -- <bench args>
"""
import pathlib, runpy, sys
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split
from tinygrad.llm.kernels import replay_min

thread_split.install()
replay_min.BUILD_ONLY = True
replay_min.NATIVE_REPLAY = False
replay_min.install()
argv = [a for a in sys.argv[1:] if a != "--"]
sys.argv = [str(HERE / "bench_llm.py"), *argv]
try:
    runpy.run_path(str(HERE / "bench_llm.py"), run_name="__main__")
finally:
    s = replay_min.stats
    print(f"[replay-min] linear={s['linear']} built={s['built']} rejected={s['rejected']} "
          f"calls={s['calls']} param_args={s['param_args']} const_args={s['const_args']} "
          f"stores={s['stores']} build_ms={s['compile_ms']:.1f}", flush=True)
    top = sorted(s['reasons'].items(), key=lambda kv: -kv[1])[:6]
    print(f"[replay-min] reject reasons: {top}", flush=True)
    print(f"[replay-min] call device kinds: {sorted(s['devices'].items(), key=lambda kv: -kv[1])}", flush=True)
