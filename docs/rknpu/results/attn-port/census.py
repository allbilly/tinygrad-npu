#!/usr/bin/env python3
"""Per-arm kernel census for one decode step: does the fp16 path actually stop casting?

The A/B (`ab_attn_kv.py`) came back 1/6 valid pairs and a dead heat, while the isolated bench
says `kv.float()` costs 243.5 us per call. One of those two facts must be wrong about what runs,
so this counts executions per kernel name in each arm instead of timing them.

  python docs/rknpu/results/attn-port/census.py
"""
import collections, re, sys, pathlib

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
sys.path.insert(0, str(ROOT))
import decode_measure as dm

ANSI = re.compile(r"\x1b\[[0-9;]*m")
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
import importlib
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native")
sys.modules["attn_native"] = AN
SHIPPED = AN.attention

import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
RC.MAX_CALLS_PER_SEG = 1   # CALL_TRACE needs one operation per compiled segment
RC.install()
import tinygrad.llm.model as M  # noqa: E402
from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
ids = list(workload.prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))

from dataclasses import replace
_REF: dict = {}
def cast_program(tokens: int, capacity: int) -> UOp:
  if (prog := _REF.get((tokens, capacity))) is not None: return prog
  body = (ROOT / "docs/rknpu/results/fp16kv/attn_fp32_ref.c").read_text().split("#ifdef PROBE")[0]
  body = body.replace("RK_POOL_ADDR_ULL", f"{thread_split.pool_address()}ULL")
  body = body.replace("RK_SPLIT", "0")
  body = body.replace("#define TOK 128", f"#define TOK {tokens}").replace("#define CAP 512", f"#define CAP {capacity}")
  renderer = AN._renderer()
  out = UOp.placeholder((AN.H_ * tokens * AN.D_,), dtypes.float, 0)
  q = UOp.placeholder((AN.H_ * tokens * AN.D_,), dtypes.float, 1)
  kv = UOp.placeholder((2 * AN.KVH_ * capacity * AN.D_,), dtypes.float, 2)
  pos = UOp.placeholder((1,), dtypes.float, 3)
  sink = UOp.sink(out, q, kv, pos, arg=KernelInfo(f"attn_ref_{tokens}_{capacity}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3))
  _REF[(tokens, capacity)] = prog = UOp(Ops.PROGRAM, arg=info, src=(
      sink, UOp(Ops.LINEAR, src=(out, q, kv, pos)), UOp(Ops.SOURCE, arg=body),
      UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))
  return prog

def cast_attention(q, kv, pos):
  tokens, capacity = q.shape[2], kv.shape[3]
  pos_buf = (Tensor([float(pos)], dtype=dtypes.float) if isinstance(pos, int)
             else Tensor.stack(Tensor(pos)).cast(dtypes.float))
  out = Tensor.empty(AN.H_ * tokens * AN.D_, device="CPU", dtype=dtypes.float)
  res = out.custom_kernel(q.contiguous().reshape(-1), kv.float().contiguous().reshape(-1), pos_buf,
                          fxn=lambda o, a, b, c: cast_program(tokens, capacity))[0]
  return res.reshape(1, AN.H_, tokens, AN.D_)

def use(cast: bool):
  AN.attention = cast_attention if cast else SHIPPED
  model.prefill_jit.reset(); model.rollout_jit.reset()

def step(tok: int, pos: int) -> Tensor:
  return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)

def census(cast: bool) -> dict:
  use(cast)
  model(PRE, (var.bind(0),), tp).realize()
  pos = len(ids)
  for _ in range(4):
    step(100 + (pos % 20), pos).realize(); pos += 1
  trace: list = []
  RC.CALL_TRACE = (trace, lambda: (0.0, 0, 0))
  try:
    step(100 + (pos % 20), pos).realize()
  finally:
    RC.CALL_TRACE = None
  agg = collections.defaultdict(lambda: [0, 0.0])
  srcs = {}
  for c in trace:
    n = ANSI.sub("", c.name)
    agg[n][0] += 1; agg[n][1] += c.ms
    if c.program is not None and n not in srcs:
      srcs[n] = next((u.arg for u in c.program.src if u.op is Ops.SOURCE), None)
  agg["__srcs__"] = srcs  # type: ignore[assignment]
  return agg

# ABBA so the first pass (which runs on a freshly loaded model) is not compared with the last.
passes = []
print(f"{'pass':<7}{'arm':<6}{'temp':>7}{'mem':>8}{'attn ms':>9}{'cast calls':>11}{'cast ms':>9}{'total ms':>10}")
import decode_measure as _dm
import ctypes
_pool = ctypes.CDLL(str(ROOT / "extra/rockchip" / "librkpool.so"))
_pool.rk_calls.restype = ctypes.c_long; _pool.rk_refused.restype = ctypes.c_long
for name, cast in (("1", False), ("2", True), ("3", True), ("4", False)):
  temp = float(open("/sys/class/thermal/thermal_zone0/temp").read()) / 1000.0
  mem = _dm.mem_calibration()
  pool0 = (_pool.rk_calls(), _pool.rk_refused())
  agg = census(cast)
  pool1 = (_pool.rk_calls(), _pool.rk_refused())
  srcs = agg.pop("__srcs__")
  attn = sum(v[1] for k, v in agg.items() if "attn" in k)
  castrow = sum(v[1] for k, v in agg.items() if k.startswith("E_262144_4"))
  tot = sum(v[1] for v in agg.values())
  for nm, body in srcs.items():
    if body is None: continue
    if nm.startswith("E_262144_4") or "attn" in nm:
      import hashlib
      tag = hashlib.sha256(body.encode()).hexdigest()[:10]
      out = HERE / f"src-{'cast' if cast else 'fp16'}-{nm.split('_')[1] if '_' in nm else nm}-{tag}.c"
      out.write_text(body)
      kind = "CONVERT" if "\n  half" in body or "convert" in body.lower() or "0.0f;" in body and "float*" in body else "?"
      print(f"    {nm} -> {out.name} ({len(body)} chars)")
  passes.append((cast, attn, castrow, tot, mem))
  print(f"{name:<7}{'cast' if cast else 'fp16':<6}{temp:>7.1f}{mem:>8.1f}{attn:>9.3f}"
        f"{sum(v[0] for k, v in agg.items() if k.startswith('E_262144_4')):>11}{castrow:>9.3f}{tot:>10.3f}"
        f"   pool {pool1[0]-pool0[0]} calls, {pool1[1]-pool0[1]} refused")

fp = [p for p in passes if not p[0]]; ca = [p for p in passes if p[0]]
import statistics as st
for label, rows in (("fp16", fp), ("cast", ca)):
  print(f"{label}: attention {st.median(r[1] for r in rows):.3f} ms, cast {st.median(r[2] for r in rows):.3f} ms, "
        f"total {st.median(r[3] for r in rows):.3f} ms")
print(f"attention + cast row: fp16 {st.median(r[1] + r[2] for r in fp):.3f} ms  "
      f"cast {st.median(r[1] + r[2] for r in ca):.3f} ms  -> per token {st.median(r[1]+r[2] for r in ca) - st.median(r[1]+r[2] for r in fp):+.3f} ms")
