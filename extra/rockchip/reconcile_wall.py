#!/usr/bin/env python3
"""Reconcile one decode step: driver device time + in-call CPU + standalone CPU vs wall.

Every earlier decomposition inferred device time from a kernel MANIFEST produced by a different
protocol, and the last ~8 ms never reconciled. This measures the four quantities on the *same* steps:

  wall      = perf_counter around model(...).realize()
  thread_cpu= thread_time_ns delta: every CPU instruction spent on this thread, whatever the
              dispatch path (the fused Linear binds its CALL uop directly and never enters
              CPUProgram.__call__, so a class hook measures zero -- see the first attempt)
  device    = delta of ROCKCHIP `npu.submit_seconds`, i.e. time blocked in the submit ioctl
  unclassified = wall - device - fused quantise - fused dequantise

Caller CPU is diagnostic: it overlaps the submit bracket. The unclassified wall also contains
standalone kernels, dispatch and syncs; it is not a direct timer for any of them.

  python extra/rockchip/reconcile_wall.py [steps]
"""
import pathlib, statistics as st, sys, time
import numpy as np
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from decode_measure import exclusive_wall
import thread_split as TS
TS.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()
RC.COLLECT_STATS = True   # this tool reads RC.stats
from tinygrad import Device, Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
STEPS = int(sys.argv[1]) if len(sys.argv) > 1 else 8
# A/B: supply the embedding row from the caller (hoisted lookup) instead of the in-graph
# O(vocabulary) mask. Toggled by a shim that sets this before the model loads.
PASS_EMBD = len(sys.argv) > 2 and sys.argv[2] == "1"   # argv[2], not an env flag


def _rows(weight):
  """Zero-copy view of a realised fp16 parameter: the buffer is a raw address, not a bytes object."""
  import ctypes
  u = weight.realize().uop
  n = u.max_numel()
  return np.ctypeslib.as_array((ctypes.c_uint16 * n).from_address(u.buffer._buf)).view(np.float16).reshape(weight.shape)

kv, _ = gguf_parse(CKPT)
ids = SimpleTokenizer.from_gguf_kv(kv).encode("x "*128)[:128]
model, _ = Transformer.from_gguf(CKPT, max_context=160)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp = Tensor([0.0])
model(Tensor(ids, dtype="int32").reshape(1, len(ids)), (UOp.variable("start_pos", 0, 150).bind(0),), tp).realize()

npu = Device["ROCKCHIP"]
pos = 128
_EMB = _rows(model.token_embd.weight) if PASS_EMBD else None
def step():
    global pos
    tok = 100 + (pos % 20)
    embd = Tensor(_EMB[tok].astype(np.float32)).reshape(1, 1, -1) if PASS_EMBD else None
    model(Tensor([tok], dtype="int32").reshape(1, 1),
          (UOp.variable("start_pos", 0, 150).bind(pos),), tp, embd=embd).realize()
    pos += 1
step(); step()                                     # capture + warm
# The fused kernel already times its own phases into `fused_stats` (ops_rockchip.py:418):
#   0 submit_ns  1 submits  2 tasks  3 pool_hits  4 quantise_ns  5 unused  6 dequantise_ns
# Difference the elapsed brackets on the same steps; leave everything else unclassified.
FS = npu.hw.fused_stats
def _fs() -> tuple[int, ...]: return tuple(FS)
def _ns(a: int, b: int) -> float: return (b - a) * 1e-6      # ns delta -> ms

rows = []
for _ in range(STEPS):
    s0, w0, f0 = npu.submit_count, npu.submit_seconds, _fs()
    c0 = time.thread_time_ns()
    a = time.perf_counter(); step(); wall = (time.perf_counter()-a)*1e3
    cpu = (time.thread_time_ns()-c0)/1e6
    f1 = _fs()
    rows.append(dict(wall=wall, cpu=cpu, submits=npu.submit_count-s0, device=(npu.submit_seconds-w0)*1e3,
                     quantise=_ns(f0[4], f1[4]), sync=_ns(f0[5], f1[5]), dequantise=_ns(f0[6], f1[6]), pool_hits=f1[3]-f0[3],
                     fused_submits=f1[1]-f0[1]))
    print(f"  step {len(rows)}: wall {wall:6.1f}  cpu {cpu:6.1f}  device {rows[-1]['device']:6.1f}  "
          f"q {rows[-1]['quantise']:5.1f}  s {rows[-1]['sync']:5.1f}  dq {rows[-1]['dequantise']:5.1f}  "
          f"npu {int(open('/sys/class/devfreq/fdab0000.npu/cur_freq').read())/1e6:.0f} MHz  "
          f"temp {int(open('/sys/class/thermal/thermal_zone0/temp').read())/1000:.1f} C", flush=True)
rows = rows[len(rows)//2:]   # drop capture transients
med = {k: st.median([r[k] for r in rows]) for k in rows[0]}
# Buckets must ADD UP, so they are means over the same retained steps. Taking the median of each
# column separately does not add up (an earlier version showed residual -2.7 ms, i.e. a decomposition
# that violated its own arithmetic). The headline wall stays the median, printed last.
mean = {k: st.fmean([r[k] for r in rows]) for k in rows[0]}
#   device    blocked in the submit ioctl
#   quantise  host, inside the fused calls
#   sync      the two cache-maintenance syncs, inside the fused calls
#   dequantise host, inside the fused calls
parts = exclusive_wall(mean["wall"], {k: mean[k] for k in ("device", "quantise", "sync", "dequantise")})
unclassified = parts["unclassified_ms"]
print(f"steps {STEPS}  submits/token {med['submits']:.0f}  (fused {med['fused_submits']:.0f}, "
      f"pool hits {med['pool_hits']:.0f})")
print(f"  {'bucket':<9}{'what':<28}{'mean ms':>9}{'share':>8}")
print(f"  device    submit ioctl            {mean['device']:8.2f} ms  {mean['device']/mean['wall']*100:5.1f}%")
print(f"  host      quantise (fused calls)  {mean['quantise']:8.2f} ms  {mean['quantise']/mean['wall']*100:5.1f}%")
print(f"  host      dequantise (fused)      {mean['dequantise']:8.2f} ms  {mean['dequantise']/mean['wall']*100:5.1f}%")
print(f"  host      cache syncs (fused)     {mean['sync']:8.2f} ms  {mean['sync']/mean['wall']*100:5.1f}%")
print(f"  {'other':<10}{'unclassified wall':<28}{unclassified:8.2f} ms  {unclassified/mean['wall']*100:5.1f}%")
print(f"  ---------------------------------------------------")
print(f"  WALL mean {mean['wall']:.2f} ms   median {med['wall']:.2f} ms   "
      f"(buckets sum to the mean, shares are of it)")
print(f"  caller CPU {mean['cpu']:.2f} ms (diagnostic, overlaps ioctl; not additive)")
if not parts["reconciled"]: print("  INCOMPLETE ATTRIBUTION: unclassified wall outside 0–2%")
# `replay_c` stats accumulate over the *whole* run (prefill + warm-ups + steps), so they are printed as
# a total with the segment count, not divided by STEPS -- an earlier version divided and read 201 ms.
if RC.stats:
    st_ms = {k: v for k, v in RC.stats.items() if isinstance(v, float)}
    segs = RC.stats.get("segs", 0)
    tot = {k: st_ms.get(k, 0.0) for k in ("arr_ms", "c_ms", "py_ms")}
    print(f"  replay_c whole run: segs {segs}  " + "  ".join(f"{k} {v:.1f}" for k, v in tot.items() if v) +
          f"  ({'%.1f us/seg' % (1e3*tot['c_ms']/segs) if segs else 'n/a'})")
