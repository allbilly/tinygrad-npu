#!/usr/bin/env python3
"""Dump the exact C associated with each compiled kernel in one instrumented decode step.

One call per replay segment measures a different execution mode than the shipped benchmark.
Reconcile against this window's own wall and compare instrumentation overhead separately.
"""
from __future__ import annotations

import argparse, collections, hashlib, json, pathlib, re, sys, time
from contextvars import ContextVar

import decode_measure as dm

HERE = pathlib.Path(__file__).resolve().parent
RESULTS = HERE.parents[1] / "docs/rknpu/results"
CKPT = pathlib.Path("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf")
ANSI = re.compile(r"\x1b\[[0-9;]*m")


def text_sha(text: str) -> str: return hashlib.sha256(text.encode()).hexdigest()


# Two requirements for a source capture, both learned the hard way:
#   * CACHELEVEL=0 -- with a warm kernel cache the compiled programs never enter
#     `compile_cached`, so no source is recorded (a warm run saw 91 compiles and dropped
#     all 20 elementwise rows).
#   * a quiet host -- a capture at `cal > 5.9` is labelled contended and its wall is
#     unusable (383.9 ms against a 238.3 ms steady state).


class CompilerSources:
  """Join the input and object bytes to the text observed after the compiler transform."""
  def __init__(self):
    self.original: ContextVar[str|None] = ContextVar("compiler_source_input", default=None)
    self.sources: dict[tuple[str, bytes], set[str]] = collections.defaultdict(set)
    # A PROGRAM carries the source AFTER the compiler transform (WORD_LOAD / THREAD_SPLIT rewrite
    # it), so the (pre-transform, binary) key never matches and every rewritten kernel was dropped
    # as "no unique compiler-observed source" -- which is why the steady-state capture had zero
    # elementwise rows. The binary hash alone is unique per compiled kernel, so index that too.
    self.by_binary: dict[bytes, str] = {}

  def observe_actual(self, compile_cached):
    def capture(compiler, src):
      binary = compile_cached(compiler, src)
      digest = hashlib.sha256(binary).digest()
      self.by_binary[digest] = src
      if (original := self.original.get()) is not None:
        self.sources[(original, digest)].add(src)
      return binary
    return capture

  def observe_original(self, compile_cached):
    def capture(compiler, src):
      handle = self.original.set(src)
      try: return compile_cached(compiler, src)
      finally: self.original.reset(handle)
    return capture

  def lookup(self, original: str, binary: bytes) -> str|None:
    digest = hashlib.sha256(binary).digest()
    found = self.sources.get((original, digest), ())
    if len(found) == 1: return next(iter(found))
    return self.by_binary.get(digest)   # transformed sources: match on the binary alone


def kernel_class(name: str) -> str:
  if name.startswith("rockchip_linear"): return "fused INT8 Linear"
  if "scan" in name: return "GDN scan"
  if "attn" in name: return "attention"
  if name.startswith("E"): return "elementwise"
  if name.startswith("r_"): return "reduce"
  if name in ("memcpy", "memset"): return "replay copy/fill"
  return "other"


def collect(trace, lookup, counts: tuple[float, int, int], wall_ms: float, probe_ms: float = 0.0):
  rows, sources, problems = {}, {}, []
  for call in trace:
    name = ANSI.sub("", call.name)
    if not 0 <= call.submit_ms <= call.ms or call.submits < 0 or call.tasks < 0:
      problems.append(f"{name}: invalid elapsed or submit counters")
    if call.program is None and name in ("memcpy", "memset") and call.submits == call.tasks == call.submit_ms == 0:
      source = None  # an inline libc operation, not a compiled kernel
    elif call.program is None or (source := lookup(call.program)) is None:
      problems.append(f"{name}: no unique compiler-observed source")
      continue
    digest = text_sha(source) if source is not None else None
    if digest is not None: sources[digest] = source
    row = rows.setdefault((name, digest), dict(kernel=name, cls=kernel_class(name),
                         source=f"kernels/{digest}.c" if digest else None, source_sha256=digest,
                         calls=0, submits=0, tasks=0, ms=0.0, submit_ms=0.0))
    row["calls"] += 1
    for key in ("submits", "tasks", "ms", "submit_ms"): row[key] += getattr(call, key)
  if not trace or not sources: problems.append("no compiled kernel calls captured")
  if tuple(sum(r[k] for r in rows.values()) for k in ("submits", "tasks")) != counts[1:]:
    problems.append("per-call submit/task counts do not match the decode window")
  if abs(sum(r["submit_ms"] for r in rows.values()) - counts[0]) > 0.01:
    problems.append("per-call submit ms do not match the decode window")
  table = sorted(rows.values(), key=lambda r: -r["ms"])
  # The capture reads three device counters twice per emitted call. Those reads are instrument
  # cost, not workload: exclude the measured probe time instead of reporting it as glue.
  parts = dm.exclusive_wall(wall_ms - probe_ms, {"instrumented_calls_ms": sum(r["ms"] for r in table)})
  parts["probe_ms"] = probe_ms
  if parts["unclassified_ms"] < 0: problems.append("instrumented calls exceed the timed wall")
  return table, sources, sorted(set(problems)), parts


def markdown_table(head, values) -> str:
  rows = [head, *values]
  widths = [max(3, *(len(cell) for cell in col)) for col in zip(*rows)]
  rows.insert(1, ["-" * width for width in widths])
  return "\n".join("| " + " | ".join(cell.ljust(w) for cell, w in zip(row, widths)) + " |" for row in rows)


def write_capture(out, table, sources, problems, parts, conditions) -> None:
  (out / "kernels").mkdir()
  for digest, source in sources.items(): (out / "kernels" / f"{digest}.c").write_bytes(source.encode())
  class_ms: dict[str, float] = collections.defaultdict(float)
  values = []
  for r in table:
    class_ms[r["cls"]] += r["ms"]
    values.append([f"`{r['kernel']}`", r["cls"], str(r["calls"]), str(r["submits"]), str(r["tasks"]), f"{r['ms']:.3f}",
                   f"{1000*r['ms']/r['calls']:.1f}", f"{r['submit_ms']:.3f}", f"{r['ms']-r['submit_ms']:.3f}",
                   f"`{r['source']}`" if r["source"] else "inline libc"])
  manifest = [
    "# Decode kernel capture", "",
    "Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.", "",
    f"Wall {parts['wall_ms'] + parts.get('probe_ms', 0):.3f} ms; instrument probe "
    f"{parts.get('probe_ms', 0):.3f} ms (excluded); outside attributed calls {parts['unclassified_ms']:.3f} ms; "
    f"source/count validation: {'FAIL' if problems else 'PASS'}; accounting within 2%: {parts['reconciled']}.", "",
    markdown_table(["kernel", "class", "calls", "submits", "tasks", "ms", "µs/call", "submit ms", "non-submit ms", "source"], values),
    "", "## Class rollup", "", markdown_table(["class", "ms"], [[c, f"{ms:.3f}"] for c, ms in class_ms.items()]), "",
  ]
  if fp := conditions.get("fused_phases"):
    manifest += ["## Inside the fused INT8 Linear (fused_stats deltas)", "",
                 markdown_table(["component", "ms"], [
                     ["submit ioctl", f"{fp['submit_ms']:.3f}"],
                     ["quantise", f"{fp['quantise_ms']:.3f}"],
                     ["cache syncs (2 per call)", f"{fp['sync_ms']:.3f}"],
                     ["dequantise", f"{fp['dequantise_ms']:.3f}"],
                     ["unaccounted in the call (ctypes/entry)", f"{fp['kernel_cpu_ms']:.3f}"],
                     ["fused non-submit total", f"{fp['non_submit_ms']:.3f}"]]), ""]
  manifest += [*[f"- {p}" for p in problems], ""]
  (out / "MANIFEST.md").write_text("\n".join(manifest))
  payload = {"attribution_ok": not problems, "problems": problems, "wall": parts, "conditions": conditions,
             "rows": table, "class_ms": class_ms}
  (out / "capture.json").write_text(json.dumps(payload, indent=2) + "\n")


def main() -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--ckpt", type=pathlib.Path, default=CKPT)
  parser.add_argument("--out", type=pathlib.Path, default=RESULTS / "decode-kernels-capture", help="must not exist")
  parser.add_argument("--warm-steps", type=int, default=5)
  args = parser.parse_args()
  if not 3 <= args.warm_steps < 63: parser.error("warm-steps must be 3–62")
  if args.out.exists(): parser.error("choose a fresh --out directory")
  if problems := dm.clock_problems(initial := dm.board_sample()): parser.error("; ".join(problems))
  workload = dm.Workload.read(HERE / "oracle-prompt.json")
  from bench_llm import sha256, source_identity
  if sha256(args.ckpt) != workload.checkpoint_sha256: parser.error("checkpoint hash mismatch")
  source_before = source_identity()

  import thread_split
  from tinygrad import Device, Tensor
  from tinygrad.llm.kernels import replay_c as RC
  from tinygrad.llm.model import Transformer
  from tinygrad.runtime.support.compiler_cpu import ClangCompiler
  from tinygrad.uop.ops import Ops, UOp
  from kernels.npu import npu_linear as NL

  if Device.DEFAULT != "CPU": parser.error("the source capture expects a CPU host device (DEV=CPU:CLANG)")
  # thread_split closes over the old compiler method. Install the inner hook first.
  capture = CompilerSources()
  ClangCompiler.compile_cached = capture.observe_actual(ClangCompiler.compile_cached)
  thread_split.install()
  ClangCompiler.compile_cached = capture.observe_original(ClangCompiler.compile_cached)
  RC.MAX_CALLS_PER_SEG = 1
  RC.REPLAY_SOURCE_OUT = None
  RC.install()

  model, _ = Transformer.from_gguf(args.ckpt, max_context=dm.CONTEXT)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  var = UOp.variable("start_pos", 0, dm.CONTEXT-1)
  tp = Tensor([0.0])
  out = model(Tensor(list(workload.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  for step in range(args.warm_steps):
    if int(out.item()) in workload.stop_ids: raise RuntimeError("greedy decode stopped before trace")
    out = model(out, (var.bind(dm.PROMPT_TOKENS + step),), tp).realize()
  if int(out.item()) in workload.stop_ids: raise RuntimeError("greedy decode stopped before trace")

  # Model load plus the warm-up steps heat this board ~8-10 C, so a capture started at 59 C would
  # still trace hot. Settle below the trip first; the CPU state itself is gated on `cal` below.
  settled = dm.wait_for_band((55.0, 66.0), margin=1.0)
  if settled is None:
    print("REFUSED: could not settle below 66 C before the traced step", file=sys.stderr)
    return 3
  print(f"settled at {settled['temp_c']} C before the traced step", flush=True)

  # What slows the kernels is the MEMORY path, not the core clock: wall and thread CPU move ~3x
  # together (176/36 -> 248/109 ms) while the compute probe moves only 1.26x, and a descheduled
  # thread accrues no CPU time at all (`ab-cpu-null`). Gate on streaming-read throughput, checked
  # on BOTH sides of the step (idle 17.3-17.7 GB/s, 2.4% spread).
  FAST_MEM_GBS = 15.0
  attempt = 0
  while True:
    attempt += 1
    mem_gate = None
    for _ in range(60):
      mem_gate = dm.mem_calibration()
      if mem_gate >= FAST_MEM_GBS: break
      time.sleep(5)
    if mem_gate is None or mem_gate < FAST_MEM_GBS:
      print(f"REFUSED: memory path is slow ({mem_gate:.1f} GB/s); not tracing", file=sys.stderr)
      return 3

    dev = Device["ROCKCHIP"]
    def counters(): return dev.submit_seconds * 1e3, dev.submit_count, dev.task_count
    def lookup(prg):
      raw = next((u.arg for u in prg.src if u.op is Ops.SOURCE), None)
      obj = next((u.arg for u in prg.src if u.op is Ops.BINARY), None)
      return capture.lookup(raw, obj) if isinstance(raw, str) and isinstance(obj, bytes) else None

    before = counters()
    fused_before = tuple(dev.hw.fused_stats)
    board_before = dm.board_sample()
    cal_before = dm.cpu_calibration()
    replay_before = {k: RC.stats[k] for k in ("built", "fell_back", "segs", "probe_ms")}
    trace: list[RC.CallTiming] = []
    RC.CALL_TRACE = (trace, counters)
    runtime_problems = []
    begin = time.perf_counter()
    try:
      token = int(model(out, (var.bind(dm.PROMPT_TOKENS + args.warm_steps),), tp).realize().item())
      if token in workload.stop_ids: runtime_problems.append("trace ended with EOS")
    except RuntimeError as e:
      runtime_problems.append(str(e))
    finally:
      wall = (time.perf_counter() - begin) * 1e3
      RC.CALL_TRACE = None
    after, board_after = counters(), dm.board_sample()
    fused_after = tuple(dev.hw.fused_stats)
    cal_after = dm.cpu_calibration()
    mem_after = dm.mem_calibration()
    if min(mem_gate, mem_after) >= FAST_MEM_GBS or attempt >= 8: break
    print(f"  step slow (mem {mem_gate:.1f} -> {mem_after:.1f} GB/s); retrying", flush=True)
  cal = max(cal_before, cal_after)
  # `cal` is the worst of the two probes around the step. The fast floor is ~5.37 ms; four busy
  # host threads raise it to 6.76 and inflate the small kernels far more than that.
  cpu_state = "fast" if cal <= 5.9 else "contended"
  counts = (after[0]-before[0], after[1]-before[1], after[2]-before[2])
  probe = RC.stats["probe_ms"] - replay_before["probe_ms"]
  table, sources, problems, parts = collect(trace, lookup, counts, wall, probe)
  fused_non_submit = sum(r["ms"] - r["submit_ms"] for r in table if r["cls"] == "fused INT8 Linear")
  fused_phases = {"submit_ms": counts[0], "quantise_ms": (fused_after[4]-fused_before[4]) * 1e-6,
                  "sync_ms": (fused_after[5]-fused_before[5]) * 1e-6,
                  "dequantise_ms": (fused_after[6]-fused_before[6]) * 1e-6,
                  "non_submit_ms": fused_non_submit,
                  "kernel_cpu_ms": fused_non_submit - ((fused_after[4]-fused_before[4])
                                                      + (fused_after[5]-fused_before[5])
                                                      + (fused_after[6]-fused_before[6])) * 1e-6}
  if fused_phases["kernel_cpu_ms"] < -0.05: problems.append("fused phase timers exceed the fused non-submit row")
  parts["fused_phases"] = fused_phases
  problems.extend(runtime_problems + dm.clock_problems(board_before) + dm.clock_problems(board_after))
  t0, t1 = board_before["temp_c"], board_after["temp_c"]
  # The traced step is sub-second, so a >2 C change is sensor lag from the preceding load, not a
  # real drift inside the window; both samples are recorded and the state is named by `cal`.
  if None in (t0, t1) or abs(t0 - t1) > 2.0: problems.append("temperature drift during capture")
  if board_before["npu"]["cur"] != board_after["npu"]["cur"]: problems.append("NPU clock changed during capture")
  replay = {k: RC.stats[k] - replay_before[k] for k in replay_before}
  if replay["built"] or replay["fell_back"] or not replay["segs"]: problems.append("not a warmed native replay window")
  source_after = source_identity()
  if source_before != source_after: problems.append("source changed during capture")
  if counts[1] != dm.CONTROL_SUBMITS_PER_STEP: problems.append("unexpected frozen-route submit count")
  args.out.mkdir(parents=True)
  write_capture(args.out, table, sources, problems, parts, {
    "argv": sys.argv, "checkpoint_sha256": workload.checkpoint_sha256, "prompt_ids": workload.prompt_ids,
    "prompt_provenance": workload.provenance, "context": dm.CONTEXT, "warm_steps": args.warm_steps,
    "segment_calls": 1, "before": board_before, "after": board_after, "source_before": source_before, "source_after": source_after,
    "submit_ms": counts[0], "submits": counts[1], "tasks": counts[2], "replay": replay,
    "probe_ms": probe, "fused_phases": fused_phases,
    "cal_before_ms": cal_before, "cal_after_ms": cal_after, "cal_ms": cal,
    "mem_gate_gbs": mem_gate, "mem_after_gbs": mem_after,
    "cpu_state": cpu_state})
  print(f"{args.out}: {len(trace)} calls, {len(sources)} exact sources, probe {probe:.2f} ms, "
        f"wall {wall:.2f} ms, cpu_state {cpu_state} (cal {cal:.2f} ms), problems={problems}")
  return 1 if problems else 0


if __name__ == "__main__": raise SystemExit(main())
