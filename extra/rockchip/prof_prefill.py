#!/usr/bin/env python3
"""Attribute the non-program residual of one Qwen3.5-4B prefill, in-model, same run.

What is measured
----------------
`compare-ours-vs-ref.md` reports 155.5 ms of "outside every kernel" as a residual
(`prefill wall - sum(program durations)`). A residual cannot say what the time is, and the
previous attempt (`probe_executor.py`) could not either: its `rewrite` bucket contains the
kernel execution, so the executor's own Python work was hidden inside it. This probe splits
that bucket by wrapping `exec_kernel`, whose Python part is exactly
`exec_kernel_total - (time inside the runtime call)`:

    wall                       one prefill, `model(...)` + `.realize()`
      pm_exec.rewrite          pattern match + exec_copy/exec_kernel, per call
        exec_kernel            `_resolve`, `ensure_allocated`, `get_runtime`, launch_dims, args
          CPUProgram.__call__  pack + fxn  (the only place device or kernel time lives)
    -> exec_kernel_python = exec_kernel - CPUProgram.__call__

Every comparison this script makes is a **same-process, adjacent-trial** comparison. Nothing is
subtracted across runs, because the archive's 155.5 ms was obtained by subtracting a
2,549.7 ms prefill's program sum from the *canonical* 1,402.60 ms wall, which are different
machine states.

Trials
------
3 warm-ups, then `bare, inst, inst, bare` (ABBA). The two `bare` trials bracket the
instrumented pair, so the observer effect is a measured ratio rather than an assumption. The
profile window is a separate phase whose timing is never reported.

Usage
-----
  PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/prof_prefill.py \
      --ckpt /home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf \
      --out docs/rknpu/results/prof
"""
from __future__ import annotations

import argparse, collections, json, os, pathlib, subprocess, sys, time

PROMPT = ("The history of the printing press begins with movable type in East Asia. "
          "By the fifteenth century, metal type and oil-based ink made books cheap enough "
          "for ordinary readers, and the resulting spread of literacy reshaped religion, "
          "science, and politics across Europe. Printers set each page by hand, one letter "
          "at a time, and a single mistake could ruin an entire sheet. ") * 8

HERE = pathlib.Path(__file__).resolve().parent
_pc = time.perf_counter


def _read(path: str) -> str | None:
  try: return pathlib.Path(path).read_text().strip()
  except OSError: return None


def clocks() -> dict:
  return {"npu_cur_hz": _read("/sys/class/devfreq/fdab0000.npu/cur_freq"),
          "npu_min_hz": _read("/sys/class/devfreq/fdab0000.npu/min_freq"),
          "ddr_cur_hz": _read("/sys/class/devfreq/dmc/cur_freq"),
          "cpu4_cur_hz": _read("/sys/devices/system/cpu/cpufreq/policy4/scaling_cur_freq"),
          "cpu6_cur_hz": _read("/sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq"),
          "cpu6_governor": _read("/sys/devices/system/cpu/cpufreq/policy6/scaling_governor"),
          "temperature_c": round(int(_read("/sys/class/thermal/thermal_zone0/temp") or 0) / 1000, 1)}


def main() -> int:
  p = argparse.ArgumentParser()
  p.add_argument("--ckpt", type=pathlib.Path, required=True)
  p.add_argument("--out", type=pathlib.Path, default=pathlib.Path("docs/rknpu/results/prof"))
  p.add_argument("--prompt", type=int, default=128)
  p.add_argument("--warmups", type=int, default=3)
  p.add_argument("--rounds", type=int, default=2, help="ABBA rounds: bare, inst, inst, bare")
  p.add_argument("--reps", type=int, default=8, help="prefills inside the py-spy window")
  p.add_argument("--pyspy-rate", type=int, default=400)
  p.add_argument("--pyspy-duration", type=float, default=0.0, help="0 = 6 s attach margin + reps")
  p.add_argument("--no-pyspy", action="store_true")
  args = p.parse_args()
  args.out.mkdir(parents=True, exist_ok=True)

  # ---------------------------------------------------------------- instrumentation
  import ctypes, struct
  from tinygrad.helpers import data64_le, unwrap, cpu_profile
  from tinygrad.runtime.ops_cpu import CPUProgram
  import tinygrad.engine.realize as _R
  import tinygrad.engine.jit as _J
  from tinygrad.helpers import DEBUG as _DEBUG
  from tinygrad.uop.ops import Ops as _Ops

  st = {"on": False}

  def fresh() -> dict:
    return {"calls": 0, "outer_ns": 0, "pack_ns": 0, "fxn_ns": 0,
            "exec_ns": 0, "exec_py_ns": 0, "rewrite_ns": 0,
            "without_after_ns": 0, "track_stats_ns": 0, "loop_ns": 0}

  stats = fresh()
  by_name: dict[str, list[int]] = collections.defaultdict(lambda: [0, 0, 0, 0])  # calls, outer, fxn, pack
  by_exec: dict[str, list[int]] = collections.defaultdict(lambda: [0, 0, 0])    # calls, exec, exec_py

  _orig_exec_kernel = _R.exec_kernel

  def timed_exec_kernel(ctx, call, ast, devices=None):
    if not st["on"]:
      return _orig_exec_kernel(ctx, call, ast, devices)
    outer0 = stats["outer_ns"]
    t0 = _pc()
    out = _orig_exec_kernel(ctx, call, ast, devices)
    dt = _pc() - t0
    # `rt(...)` runs synchronously inside `_orig_exec_kernel`, so anything CPUProgram adds in
    # that window is the runtime call and the remainder is exec_kernel's own Python work.
    # All buckets in `stats` are integer nanoseconds; dt is seconds.
    dtn = int(dt * 1e9)
    py = dtn - (stats["outer_ns"] - outer0)
    stats["exec_ns"] += dtn
    stats["exec_py_ns"] += py
    name = getattr(getattr(ast, "arg", None), "name", None) or "<none>"
    row = by_exec[name]
    row[0] += 1; row[1] += dt; row[2] += py
    return out

  # pm_exec stores a lambda that resolves `exec_kernel` as a module global, so patching the
  # module attribute is visible to it (the same from-import trap does not apply here).
  _R.exec_kernel = timed_exec_kernel

  _orig_cpu_call = CPUProgram.__call__

  def timed_cpu_call(self, *fargs, global_size=(1, 1, 1), local_size=(1, 1, 1), wait=False, timeout=None):
    if not st["on"]:
      return _orig_cpu_call(self, *fargs, global_size=global_size, local_size=local_size, wait=wait, timeout=timeout)
    assert self.dev.remote is None, "this probe only instruments the local CPU device"
    t0 = _pc()
    hdr = 12 if self.lvp else 0
    kernargs = ctypes.create_string_buffer(hdr + len(fargs) * 8)
    if self.lvp:
      struct.pack_into('<3I', kernargs, 0, *data64_le(ctypes.addressof(kernargs) + hdr), len(fargs) * 2)
    self.packer.pack_into(kernargs, hdr, *fargs)
    t1 = _pc()
    with cpu_profile(self.name, self.dev.device, profile_key=self.profile_key) as prof:
      self.fxn(kernargs)
    t2 = _pc()
    stats["calls"] += 1
    stats["pack_ns"] += int((t1 - t0) * 1e9)
    stats["fxn_ns"] += int((t2 - t1) * 1e9)
    stats["outer_ns"] += int((t2 - t0) * 1e9)
    row = by_name[self.name]
    row[0] += 1; row[1] += int((t2 - t0) * 1e9); row[2] += int((t2 - t1) * 1e9); row[3] += int((t1 - t0) * 1e9)
    return float(unwrap(prof.en) - prof.st) * 1e-6 if wait else None

  CPUProgram.__call__ = timed_cpu_call

  _orig_run_linear = _R.run_linear

  def run_linear_prof(linear, var_vals=None, input_uops=(), update_stats=True, jit=False, wait=False):
    """`realize.run_linear` verbatim, with a timer around each of its four steps."""
    if not st["on"] or linear.op is not _Ops.LINEAR or len(linear.src) == 0 or not jit:
      return _orig_run_linear(linear, var_vals, input_uops, update_stats, jit, wait)
    inputs = tuple(input_uops)
    ctx = _R.ExecContext(var_vals or {}, inputs, update_stats, jit, wait or _DEBUG >= 2)
    calls = linear.src
    t_loop = _pc()
    for i in range(len(calls)):
      tA = _pc()
      c = calls[i].without_after
      tB = _pc()
      tC = _pc()
      ets = _R.pm_exec.rewrite(c, ctx)
      tD = _pc()
      tE = _pc()
      _R.track_stats(ctx, c, _R.perf_counter_us(), ets)
      tF = _pc()
      stats["without_after_ns"] += int((tB - tA) * 1e9)
      stats["rewrite_ns"] += int((tD - tC) * 1e9)
      stats["track_stats_ns"] += int((tF - tE) * 1e9)
    stats["loop_ns"] += int((_pc() - t_loop) * 1e9)

  _R.run_linear = run_linear_prof
  # `tinygrad.engine.jit` did `from ...realize import run_linear`, so patch both (same trap as
  # inmodel_program_cost.py).
  _J.run_linear = run_linear_prof

  # ---------------------------------------------------------------- model
  import thread_split
  thread_split.install()
  print(f"thread_split: {sorted(thread_split.THREAD_SPLIT)}", flush=True)

  from tinygrad import Device, Tensor
  from tinygrad.llm.gguf import gguf_parse
  from tinygrad.llm.model import Transformer
  from tinygrad.llm.tokenizer import SimpleTokenizer
  from tinygrad.uop.ops import UOp

  kv, _ = gguf_parse(str(args.ckpt))
  ids = SimpleTokenizer.from_gguf_kv(kv).encode(PROMPT)[:args.prompt]
  max_context = args.prompt + 64 + 16

  t_load = time.time()
  model, _ = Transformer.from_gguf(str(args.ckpt), max_context=max_context)
  from kernels.npu.npu_linear import packed_weight_bytes, prepare_linears, replace_linears, fuse_linears
  fused = fuse_linears(model)
  n_linears = replace_linears(model)
  prepare_linears(model)
  nbytes = packed_weight_bytes(model)
  load_seconds = time.time() - t_load

  temperature = Tensor([0.0])
  prompt_tensor = Tensor(ids, dtype="int32").reshape(1, args.prompt)
  v_start = UOp.variable("start_pos", 0, max_context - 1)
  pos_zero = v_start.bind(0)
  npu = Device["ROCKCHIP"]

  def prefill():
    """One prefill, with the pre/realize split so a hidden graph rebuild cannot hide here."""
    t0 = _pc()
    lazy = model(prompt_tensor, (pos_zero,), temperature)
    t1 = _pc()
    lazy.realize()
    t2 = _pc()
    return (t2 - t0) * 1e3, (t1 - t0) * 1e3, (t2 - t1) * 1e3

  def take(instrument: bool) -> dict:
    stats.clear(); stats.update(fresh())
    by_name.clear(); by_exec.clear()
    st["on"] = instrument
    s0, w0 = npu.submit_count, npu.submit_seconds
    wall, t_model, t_realize = prefill()
    st["on"] = False
    clk = clocks()
    row = {"instrumented": instrument, "wall_ms": round(wall, 1),
           "model_call_ms": round(t_model, 1), "realize_ms": round(t_realize, 2),
           "cpu_programs": stats["calls"],
           "cpu_program_ms": round(stats["outer_ns"] / 1e6, 1),
           "pack_ms": round(stats["pack_ns"] / 1e6, 1),
           "fxn_ms": round(stats["fxn_ns"] / 1e6, 1),
           "exec_kernel_ms": round(stats["exec_ns"] / 1e6, 1),
           "exec_kernel_python_ms": round(stats["exec_py_ns"] / 1e6, 1),
           "rewrite_ms": round(stats["rewrite_ns"] / 1e6, 1),
           "without_after_ms": round(stats["without_after_ns"] / 1e6, 2),
           "track_stats_ms": round(stats["track_stats_ns"] / 1e6, 2),
           "loop_ms": round(stats["loop_ns"] / 1e6, 2),
           "npu_submits": npu.submit_count - s0,
           "npu_seconds": round(npu.submit_seconds - w0, 3),
           "temperature_c": clk["temperature_c"],
           "clocks": clk}
    if instrument:
      row["non_program_ms"] = round(wall - stats["outer_ns"] / 1e6, 1)
      row["top_by_name"] = sorted(({"name": n, "calls": v[0], "outer_ms": round(v[1] / 1e6, 1),
                                    "fxn_ms": round(v[2] / 1e6, 1)} for n, v in by_name.items()),
                                  key=lambda r: -r["outer_ms"])[:12]
      row["top_by_exec_python"] = sorted(({"name": n, "calls": v[0], "exec_ms": round(v[1] / 1e6, 1),
                                           "exec_python_ms": round(v[2] / 1e6, 1)} for n, v in by_exec.items()),
                                         key=lambda r: -r["exec_python_ms"])[:12]
    return row

  # ---------------------------------------------------------------- trial plan
  print(f"loaded in {load_seconds:.1f}s, {n_linears} linears, {nbytes/2**20:.0f} MiB, "
        f"fused {fused} qkv groups", flush=True)
  trials: list[dict] = []
  for i in range(args.warmups):
    wall, _, _ = prefill()
    print(f"  warmup {i+1}/{args.warmups} {wall:.1f} ms", flush=True)

  plan = ["bare", "inst", "inst", "bare"] * args.rounds
  for i, tag in enumerate(plan):
    row = take(tag == "inst")
    row["tag"] = f"{tag}-{i+1}"
    trials.append(row)
    print(json.dumps({k: v for k, v in row.items() if not k.startswith("top_") and k != "clocks"}), flush=True)
    (args.out / "report.json").write_text(json.dumps(
        {"checkpoint": str(args.ckpt), "prompt_tokens": args.prompt, "fused_qkv": fused,
         "npu_linears": n_linears, "npu_weight_mib": round(nbytes / 2**20, 1),
         "load_seconds": round(load_seconds, 2), "warmups": args.warmups,
         "trials": trials}, indent=2) + "\n")

  # ---------------------------------------------------------------- profile window
  profile = {"enabled": False}
  if not args.no_pyspy and args.reps > 0:
    spy = pathlib.Path(sys.executable).parent / "py-spy"
    out_path = args.out / "pyspy-prefill.speedscope.json"
    dur = args.pyspy_duration or (6.0 + args.reps * 2.0)
    cmd = [str(spy), "record", "-f", "speedscope", "-o", str(out_path), "-p", str(os.getpid()),
           "-d", f"{dur:.0f}", "-r", str(args.pyspy_rate), "-t", "--full-filenames"]
    print(f"PROFILE-READY launching {cmd}", flush=True)
    proc = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    time.sleep(6.0)  # attach margin: py-spy samples nothing while this thread sleeps
    reps = []
    for i in range(args.reps):
      wall, _, _ = prefill()
      reps.append(round(wall, 1))
    try: spy_out = proc.communicate(timeout=dur + 30)[0]
    except subprocess.TimeoutExpired:
      proc.kill(); spy_out = proc.communicate()[0]
    profile = {"enabled": True, "cmd": cmd, "rc": proc.returncode, "output": (spy_out or "").strip()[-2000:],
               "duration_s": dur, "rate": args.pyspy_rate, "reps": reps,
               "reps_median_ms": sorted(reps)[len(reps) // 2] if reps else None,
               "speedscope": str(out_path), "speedscope_bytes": out_path.stat().st_size if out_path.exists() else 0}
    print(f"PROFILE-DONE rc={proc.returncode} bytes={profile['speedscope_bytes']}\n{profile['output']}", flush=True)

  report = {"checkpoint": str(args.ckpt), "prompt_tokens": args.prompt, "fused_qkv": fused,
            "npu_linears": n_linears, "npu_weight_mib": round(nbytes / 2**20, 1),
            "load_seconds": round(load_seconds, 2), "warmups": args.warmups,
            "plan": plan, "trials": trials, "profile": profile}
  (args.out / "report.json").write_text(json.dumps(report, indent=2) + "\n")
  print(f"wrote {args.out/'report.json'}")
  return 0


if __name__ == "__main__":
  sys.exit(main())
