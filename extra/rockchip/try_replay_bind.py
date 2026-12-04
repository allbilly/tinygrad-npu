#!/usr/bin/env python3
"""Run the prefill with pre-bound call replay, reporting coverage and timing.

Two runs make the gate: this one (replay on) and the same command with NO_REPLAY=1
(replay off). `inmodel_program_cost.py` is the logits-hash producer; here we only need
"does it run, how many calls replay, and is prefill faster".
"""
import os, pathlib, runpy, sys
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split
thread_split.install()
mod = None
if os.environ.get("NO_REPLAY") != "1":
    from tinygrad.llm.kernels import replay_bind as mod
    mod.install()
argv = [a for a in sys.argv[1:] if a != "--"]
sys.argv = [str(HERE / "bench_llm.py"), *argv]
try:
    runpy.run_path(str(HERE / "bench_llm.py"), run_name="__main__")
finally:
    if mod is not None:
        s = mod.stats
        print(f"[replay-bind] plans={s['plans']} rejected={s['rejected']} replays={s['replayed']} "
              f"calls={s['calls_replayed']} opaque={s['opaque']} "
              f"rebind_ms={s['rebind_ms']:.1f} dispatch_ms={s['dispatch_ms']:.1f}", flush=True)
        print(f"[replay-bind] reasons: {sorted(s['reasons'].items(), key=lambda kv:-kv[1])[:5]}", flush=True)
