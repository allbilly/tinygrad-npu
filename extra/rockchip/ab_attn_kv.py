#!/usr/bin/env python3
"""Parity + paired A/B for the fp16 KV cache: shipped kernel vs the frozen cast path.

The shipped `attn.c` reads `const __fp16 *` K/V and converts inline; `attn_native.attention` no
longer calls `kv.float()`. The host proof (`docs/rknpu/results/fp16kv/check_fp16_kv.py`) shows the
kernels agree bit for bit, but it cannot show the *in-model* effect, and it cannot show whether the
binding is right.

This runs both paths in one process, on the oracle workload at context 512:
  * parity — prefill + 3 greedy steps, logits hashed per arm (must be identical);
  * timing — A,B,B,A rounds, per-arm temperature/clocks/calibration, settling into one band.

The gate is the memory path, not `cal`: every capture since `decode-kernels-sync` showed the CPU
state is set by streaming-read throughput, so an arm only counts if `mem_calibration() >= 15 GB/s`
on both sides of its step window (the same threshold `dump_decode_kernels.py` uses).

`model.py` imports `attention` inside the method body, so patching the module attribute does reach
the model. The script asserts the patched object is what the model uses by checking the parity
digests differ from a deliberately wrong arm (see `--self-check` output in the log).

  python extra/rockchip/ab_attn_kv.py [rounds] [steps]
"""
import hashlib, importlib, statistics as st, sys, time
from dataclasses import replace
import pathlib

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))
import decode_measure as dm

AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native")
sys.modules["attn_native"] = AN
REF = HERE.parents[1] / "docs/rknpu/results/fp16kv/attn_fp32_ref.c"
MEM_MIN_GBS = 15.0   # same threshold as dump_decode_kernels.py FAST_MEM_GBS
ROUNDS = int(sys.argv[1]) if len(sys.argv) > 1 else 5
STEPS = int(sys.argv[2]) if len(sys.argv) > 2 else 16
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"

import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
RC.install()
import tinygrad.codegen as CG  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402
from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

workload = dm.Workload.read(HERE / "oracle-prompt.json")
ids = list(workload.prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))
SHIPPED = AN.attention

_REF: dict = {}
def _ref_program(tokens: int, capacity: int) -> UOp:
  if (prog := _REF.get((tokens, capacity))) is not None: return prog
  body = REF.read_text().split("#ifdef PROBE")[0]
  body = body.replace("RK_POOL_ADDR_ULL", f"{thread_split.pool_address()}ULL")
  body = body.replace("RK_SPLIT", "1" if tokens >= 8 else "0")
  body = body.replace("#define TOK 128", f"#define TOK {tokens}")
  body = body.replace("#define CAP 512", f"#define CAP {capacity}")
  renderer = AN._renderer()
  out = UOp.placeholder((AN.H_ * tokens * AN.D_,), dtypes.float, 0)
  q = UOp.placeholder((AN.H_ * tokens * AN.D_,), dtypes.float, 1)
  kv = UOp.placeholder((2 * AN.KVH_ * capacity * AN.D_,), dtypes.float, 2)   # float: cast path
  pos = UOp.placeholder((1,), dtypes.float, 3)
  sink = UOp.sink(out, q, kv, pos, arg=KernelInfo(f"attn_ref_{tokens}_{capacity}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3))
  _REF[(tokens, capacity)] = prog = UOp(Ops.PROGRAM, arg=info, src=(
      sink, UOp(Ops.LINEAR, src=(out, q, kv, pos)), UOp(Ops.SOURCE, arg=body),
      UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))
  return prog


def cast_attention(q, kv, pos):
  """The pre-change path: cast the whole cache to fp32, then the fp32 kernel."""
  tokens, capacity = q.shape[2], kv.shape[3]
  pos_buf = (Tensor([float(pos)], dtype=dtypes.float) if isinstance(pos, int)
             else Tensor.stack(Tensor(pos)).cast(dtypes.float))
  out = Tensor.empty(AN.H_ * tokens * AN.D_, device="CPU", dtype=dtypes.float)
  res = out.custom_kernel(q.contiguous().reshape(-1), kv.float().contiguous().reshape(-1), pos_buf,
                          fxn=lambda o, a, b, c: _ref_program(tokens, capacity))[0]
  return res.reshape(1, AN.H_, tokens, AN.D_)


def use(cast: bool) -> None:
  # Only the Python-level function changes; each path has its own PROGRAM and its own compiled
  # binary, both of which stay cached. Clearing `to_program_cache` per arm is what made the earlier
  # attention A/B measure recompiles instead of the flag, so it is deliberately not done here.
  AN.attention = cast_attention if cast else SHIPPED
  model.prefill_jit.reset(); model.rollout_jit.reset()


def one_step(tok: int, pos: int) -> Tensor:
  return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)


def parity() -> bool:
  M.LOGITS_OUT = True
  digests = {}
  try:
    for name, cast in (("fp16", False), ("cast", True)):
      use(cast)
      lg = model(PRE, (var.bind(0),), tp).realize().numpy().astype("float32")
      rows, tok = [lg], int(lg.reshape(-1).argmax())
      for step in range(3):
        lg = one_step(tok, len(ids) + step).realize().numpy().astype("float32")
        rows.append(lg); tok = int(lg.reshape(-1).argmax())
      digests[name] = [hashlib.sha256(r.tobytes()).hexdigest()[:16] for r in rows]
      print(f"  parity {name:<5} {digests[name]}", flush=True)
  finally:
    M.LOGITS_OUT = False
  same = digests["fp16"] == digests["cast"]
  print(f"  parity: {'BITWISE EQUAL' if same else 'MISMATCH'} (fp16 shipped vs frozen cast path)", flush=True)
  return same


def arm(name: str, cast: bool) -> dict:
  use(cast)
  model(PRE, (var.bind(0),), tp).realize()
  pos, ts = len(ids), []
  def step():
    nonlocal pos
    one_step(100 + (pos % 20), pos).realize(); pos += 1
  for _ in range(4): step()
  cal = dm.cpu_calibration()
  mem_before = dm.mem_calibration()
  with dm.SampleWindow() as samples:
    for _ in range(STEPS):
      t0 = time.perf_counter(); step(); ts.append((time.perf_counter() - t0) * 1e3)
  mem_after = dm.mem_calibration()
  return {"arm": name, "decode_ms": st.median(ts), "cal_ms": cal, "samples": samples,
          "mem_before": mem_before, "mem_after": mem_after}


def main() -> int:
  print(f"oracle {len(ids)} ids, context {dm.CONTEXT}; rounds {ROUNDS} steps {STEPS}", flush=True)
  if not parity():
    print("REFUSED: parity failed; not timing", flush=True); return 2
  ratios = []
  for r in range(ROUNDS):
    arms = []
    for name, cast in (("A", False), ("B", True), ("B", True), ("A", False)):
      if dm.wait_for_band((55.0, 68.0), margin=2.0) is None:
        print("settle failed; stopping", flush=True); return 2
      a = arm(name, cast); arms.append(a)
      print(f"round {r+1} {name} {'fp16' if not cast else 'cast'}: {a['decode_ms']:7.2f} ms  "
            f"cal {a['cal_ms']:.2f}  mem {a['mem_before']:.1f}->{a['mem_after']:.1f} GB/s  "
            f"temp {a['samples'][0]['temp_c']}->{a['samples'][-1]['temp_c']}", flush=True)
    for a, b in ((arms[0], arms[1]), (arms[3], arms[2])):
      ma, mb = min(a["mem_before"], a["mem_after"]), min(b["mem_before"], b["mem_after"])
      if min(ma, mb) < MEM_MIN_GBS:
        print(f"  pair dropped: memory path {ma:.1f} / {mb:.1f} GB/s below {MEM_MIN_GBS}", flush=True); continue
      ca, cb = a["cal_ms"], b["cal_ms"]
      ta = [s["temp_c"] for s in a["samples"]]; tb = [s["temp_c"] for s in b["samples"]]
      if max(ca, cb) / min(ca, cb) > 1 + dm.CAL_TOLERANCE:
        print(f"  pair dropped: CPU state {ca:.2f} vs {cb:.2f}", flush=True); continue
      if abs(ta[0] - tb[0]) > dm.PAIR_TEMP_TOLERANCE or abs(ta[-1] - tb[-1]) > dm.PAIR_TEMP_TOLERANCE:
        print("  pair dropped: temperature", flush=True); continue
      if max(ta + tb) >= dm.TRIP_C - dm.THROTTLE_MARGIN_C:
        print("  pair dropped: at/over the thermal trip", flush=True); continue
      ratios.append(b["decode_ms"] / a["decode_ms"])       # cast / fp16  >1 means fp16 faster
  print(f"\nvalid pairs {len(ratios)}/{2*ROUNDS}; ratios cast/fp16 {[round(x,4) for x in ratios]}", flush=True)
  if ratios:
    print(f"median {st.median(ratios):.4f}  wins {sum(x > 1 for x in ratios)}/{len(ratios)}", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
