#!/usr/bin/env python3
"""Prefill with the compiled-C replay installed; NO_REPLAY=1 gives the control."""
import os, pathlib, runpy, sys
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split; thread_split.install()
mod = None
if os.environ.get("NO_REPLAY") != "1":
    from tinygrad.llm.kernels import replay_c as mod
    import os as _os
    mod.VALIDATE_ONLY = _os.environ.get('VALIDATE_ONLY') == '1'
    mod.install()
argv = [a for a in sys.argv[1:] if a != "--"]
sys.argv = [str(HERE / "bench_llm.py"), *argv]
try:
    runpy.run_path(str(HERE / "bench_llm.py"), run_name="__main__")
finally:
    if mod is not None:
        s = mod.stats
        print(f"[replay-c] built={s['built']} fallback={s['fell_back']} segs={s['segments']} "
              f"c_calls={s['calls_c']} py_calls={s['calls_py']} compile_ms={s['compile_ms']:.1f} "
              f"exec_ms={s['exec_ms']:.1f}", flush=True)
        print(f"[replay-c] reasons: {sorted(s['reasons'].items(), key=lambda kv:-kv[1])[:4]}", flush=True)
        for tname, attrs in list(mod.addr_probe.items())[:4]:
            print(f"[replay-c] rt type {tname}:", flush=True)
            for a, v in list(attrs.items())[:12]:
                print(f"      {a} = {v[:70]}", flush=True)
        if mod.mismatch:
            print(f"[replay-c] MISMATCHES ({len(mod.mismatch)}):", flush=True)
            for m in mod.mismatch[:6]: print("   ", m, flush=True)
        else:
            print("[replay-c] descriptor audit: no mismatches", flush=True)
