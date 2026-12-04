#!/usr/bin/env python3
"""Per-kernel attribution at the steady level, without the compiler hook.

The source-joined capture cannot see decode's generated kernels in this tree (they never enter
`compile_cached`), and four attempts at a steady-state table failed on that. `RC.CALL_TRACE` reads
per-call `ms` from the replay plan itself, so it needs no sources -- but it requires one call per
segment. This runs it after enough warm steps to be in the steady level, reports the class rollup,
and reconciles the attributed total against the step wall, so a fast-phase sample is visible rather
than assumed.

  make -C docs/rknpu steady-census [warm] [segs]
"""
from __future__ import annotations
import collections, statistics as st, sys, time, pathlib
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
# The shipped entry point (bench_replay_c) installs the four-way CPU split before anything compiles;
# a census without it measures a different configuration. A bare sweep run reads 167.3-172.1 ms with
# no split installed at all, so the split's in-model value is only visible when both are measured.
import thread_split
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC

WARM = int(sys.argv[1]) if len(sys.argv) > 1 else 14
SEGS = int(sys.argv[2]) if len(sys.argv) > 2 else 1
RC.REPLAY_SOURCE_OUT = None
RC.MAX_CALLS_PER_SEG = SEGS
RC.install()

from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
w = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
out = model(Tensor(list(w.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
pos = len(w.prompt_ids)
for _ in range(WARM):
  out = model(out, (var.bind(pos),), tp).realize(); pos += 1

trace: list = []
# The real harness counters (dump_decode_kernels.py): the zero stub left CallTiming.submit_ms empty.
npu_dev = NL._device("ROCKCHIP")
def counters(): return npu_dev.submit_seconds * 1e3, npu_dev.submit_count, npu_dev.task_count
RC.CALL_TRACE = (trace, counters)
t0 = time.perf_counter()
out = model(out, (var.bind(pos),), tp).realize()
wall = (time.perf_counter() - t0) * 1e3
RC.CALL_TRACE = None

agg = collections.defaultdict(lambda: [0, 0.0, 0.0, 0])
for c in trace:
  a = agg[c.name]; a[0] += 1; a[1] += c.ms; a[2] += c.submit_ms; a[3] += c.submits
tot = sum(v[1] for v in agg.values())
subtot = sum(v[2] for v in agg.values())
import os
print(f"warm {WARM}, MAX_CALLS_PER_SEG {SEGS}, affinity {sorted(os.sched_getaffinity(0))}: "
      f"wall {wall:.2f} ms, attributed {tot:.2f} ms ({100*tot/wall:.0f}%), calls {len(trace)}")
# Every term of the wall must be named: per-call timers, the harness's own array/probe work, the
# Python between calls, and what is left. A table that does not close is not a decomposition.
probe, arr = RC.stats.get("probe_ms", 0.0), RC.stats.get("arr_ms", 0.0)
py = RC.stats.get("py_ms", 0.0)
print(f"  reconcile: calls {tot:.2f} + probe {probe:.2f} + arr {arr:.2f} + py {py:.2f} = "
      f"{tot+probe+arr+py:.2f} ms; residual to wall {wall-(tot+probe+arr+py):.2f} ms")
# `rockchip_linear` is the *linear class wall*: the fused call includes quantise, the blocking
# submit, the syncs and dequantise. It is not device time; device is `submit_ms` from the harness
# counters. Labelling it "device" is the unit error M92/M107 exist to prevent.
CLS = (("linear-wall", "rockchip_linear"), ("attn", "rockchip_attn"), ("scan", "rockchip_scan"),
       ("argmax", "rockchip_argmax"), ("elementwise", "E_"), ("reduce", "r_"))
roll = collections.defaultdict(lambda: [0, 0.0])
for name, (n, ms, sms, subs) in agg.items():
  key = next((c for c, pre in CLS if name.startswith(pre)), "other")
  roll[key][0] += n; roll[key][1] += ms
print(f"{'class':<14}{'calls':>6}{'ms':>9}{'% wall':>8}")
for k, (n, ms) in sorted(roll.items(), key=lambda kv: -kv[1][1]):
  print(f"{k:<14}{n:>6}{ms:>9.2f}{100*ms/wall:>7.1f}%")
print(f"{'kernel':<30}{'calls':>6}{'ms':>9}{'us/call':>9}")
for name, (n, ms, sms, subs) in sorted(agg.items(), key=lambda kv: -kv[1][1])[:18]:
  print(f"{name[:30]:<30}{n:>6}{ms:>9.3f}{1000*ms/n:>9.1f}")
print(f"submit-only total: {subtot:.3f} ms/token (wall {wall:.2f})")
print(f"{'kernel':<30}{'calls':>6}{'wall us':>9}{'submit us':>10}{'sub/call':>9}")
for name, (n, ms, sms, subs) in sorted(agg.items(), key=lambda kv: -kv[1][2])[:18]:
  print(f"{name[:30]:<30}{n:>6}{1000*ms/n:>9.1f}{1000*sms/n:>10.1f}{subs/n:>9.2f}")
