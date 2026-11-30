#!/usr/bin/env python3
"""Print each kernel name at dispatch, so the last line before SIGSEGV names the faulting kernel.

DEBUG=4 prints the scheduler, not the runtime dispatch, so it cannot name the kernel that faults.
This wraps `run_linear` BEFORE replay_c installs, so replay's own wrapper calls through this one and every
executed linear is printed with its kernel name.

  DEBUG=0 DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/probe_dsocr_names.py <gguf> [gen]
"""
import sys, pathlib, runpy
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import tinygrad.engine.jit as J          # CapturedJit calls the run_linear bound into THIS namespace
R = J
_orig = J.run_linear
_seen = set()
_n = {"i": 0}

def _patched(linear, *a, **k):
  nm = None
  try:
    nm = getattr(linear.arg, "name", None) or getattr(getattr(linear.arg, "outs", None), "name", None)
  except Exception:
    pass
  _n["i"] += 1
  key = id(linear)
  if key not in _seen:            # print the captured call list once per distinct linear
    _seen.add(key)
    names = []
    for c in linear.src:
      try: names.append(getattr(getattr(c, "arg", None), "name", None) or c.op.name)
      except Exception: names.append("?")
    print(f"CALLS {len(names)}: {names}", flush=True)
  print(f"K {_n['i']} {linear.op.name} {nm}", flush=True)
  return _orig(linear, *a, **k)

R.run_linear = _patched

bench = HERE / "bench_replay_c.py"
args = sys.argv[1:]
if args and not args[0].startswith("--"): args = ["--ckpt", args[0]] + args[1:]
sys.argv = [str(bench)] + args
runpy.run_path(str(bench), run_name="__main__")
