#!/usr/bin/env python3
"""In-process parity + A/B for the decode norm-into-quantise fusion (`model.NORM_IN_QUANT`).

The fusion deletes each block's explicit rmsnorm kernel by handing `(weight, denom)` to the
projection's quantise, so it is only worth shipping where a paired in-model trial says so. The
width gate in `model._norm_quant_ok` is widened here to 896/2048, so both a bitwise parity check
and a paired decode timing are needed on the row that gate now selects.

  python extra/rockchip/ab_norm_quant.py <ckpt> [rounds] [steps]

Trap this script exists to avoid (same one as `ab_attn_decode.py`): the flag is read inside the
block's `@function(precompile=True)` body, so an arm must clear the PROGRAM/uop caches and reset
both jits, and the module the model actually calls must be the module being toggled.
"""
import hashlib, statistics as st, sys, time
import pathlib

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm

ROOT = HERE.parent.parent
sys.path.insert(0, str(ROOT))
import thread_split  # noqa: E402,F401
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
RC.install()
import tinygrad.codegen as CG  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = sys.argv[1]
ROUNDS = int(sys.argv[2]) if len(sys.argv) > 2 else 4
STEPS = int(sys.argv[3]) if len(sys.argv) > 3 else 16
MEM_MIN_GBS = 15.0

workload = dm.Workload.read(HERE / "oracle-prompt.json")
ids = list(workload.prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))

# Wrap the gate so the arm can prove the flag reached the graph builder (0 hits = the A/B compared
# a configuration with itself).
_ORIG_OK = M._norm_quant_ok
HITS: list[int] = []
def _counting_ok(cfg):
  ok = _ORIG_OK(cfg)
  if ok: HITS.append(1)
  return ok
M._norm_quant_ok = _counting_ok


def apply(on: bool) -> str:
  M.NORM_IN_QUANT = on
  HITS.clear()
  CG.to_program_cache.clear()
  model.prefill_jit.reset(); model.rollout_jit.reset()
  return f"NORM_IN_QUANT={on}"


def one_step(tok: int, pos: int) -> Tensor:
  return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)


def parity() -> bool:
  M.LOGITS_OUT = True
  digests, tags, hits, outs = {}, {}, {}, {}
  try:
    for name, on in (("plain", False), ("fused", True)):
      tags[name] = apply(on)
      lg = model(PRE, (var.bind(0),), tp).realize().numpy().astype("float32")
      rows = [lg]; tok = int(lg.reshape(-1).argmax())
      for step in range(3):
        lg = one_step(tok, len(ids) + step).realize().numpy().astype("float32")
        rows.append(lg); tok = int(lg.reshape(-1).argmax())
      digests[name] = [hashlib.sha256(r.tobytes()).hexdigest()[:16] for r in rows]
      outs[name] = rows
      hits[name] = len(HITS)
      print(f"  parity arm {name:<5} {tags[name]}  norm-fusions {hits[name]}  digests {digests[name]}", flush=True)
  finally:
    M.LOGITS_OUT = False
  # The fusion repeats `Tensor.rmsnorm`'s multiplies in its order, but the graph's own rmsnorm kernel
  # and the standalone `mean/rsqrt` that feeds the C round the reduce differently, so logits are not
  # bitwise. The bar is therefore "same argmax and a change below fp32 noise" - and any shipped arm
  # then needs `ppl_gate.py`, not this.
  deltas = [float(abs(a - b).max()) for a, b in zip(outs["plain"], outs["fused"])]
  argmax_same = all(int(a.reshape(-1).argmax()) == int(b.reshape(-1).argmax())
                    for a, b in zip(outs["plain"], outs["fused"]))
  ok = hits["plain"] == 0 and hits["fused"] > 0 and argmax_same and max(deltas) <= 1e-3
  print(f"  parity: argmax {'same' if argmax_same else 'DIFFERS'}; max|dlogits| {max(deltas):.3e} "
        f"(bar 1e-3); flag fired: {hits['plain'] == 0 < hits['fused']}", flush=True)
  return ok


def arm(name: str, on: bool) -> dict:
  apply(on)
  model(PRE, (var.bind(0),), tp).realize()
  pos, ts = len(ids), []
  def step():
    nonlocal pos
    one_step(100 + (pos % 20), pos).realize(); pos += 1
  for _ in range(4): step()
  fused = len(HITS)   # read after decode steps: the arm's own prefill cannot report the T==1 gate
  cal = dm.cpu_calibration()
  mem_before = dm.mem_calibration()
  with dm.SampleWindow() as samples:
    for _ in range(STEPS):
      t0 = time.perf_counter(); step(); ts.append((time.perf_counter() - t0) * 1e3)
  mem_after = dm.mem_calibration()
  return {"arm": name, "decode_ms": st.median(ts), "cal_ms": cal, "samples": samples,
          "fused": fused, "mem_before": mem_before, "mem_after": mem_after}


def main() -> int:
  print(f"{CKPT}\noracle workload {len(ids)} ids, context {dm.CONTEXT}; rounds {ROUNDS} steps {STEPS}", flush=True)
  if not parity():
    print("REFUSED: parity or flag failed; not timing it", flush=True)
    return 2
  ratios = []
  for r in range(ROUNDS):
    arms = []
    # A,B,B,A with A = fused, so the ratio is plain/fused (>1 means the fusion is faster).
    for name, on in (("A", True), ("B", False), ("B", False), ("A", True)):
      if dm.wait_for_band((58.0, 74.0), margin=4.0) is None:
        print("settle failed; stopping", flush=True); return 2
      a = arm(name, on); arms.append(a)
      print(f"round {r+1} {name} {'fused' if on else 'plain'}: {a['decode_ms']:7.2f} ms  "
            f"cal {a['cal_ms']:.2f}  mem {a['mem_before']:.1f}->{a['mem_after']:.1f} GB/s  "
            f"norms {a['fused']}/layer  temp {a['samples'][0]['temp_c']}->{a['samples'][-1]['temp_c']}", flush=True)
    for a, b in ((arms[0], arms[1]), (arms[3], arms[2])):
      ma, mb = min(a["mem_before"], a["mem_after"]), min(b["mem_before"], b["mem_after"])
      if min(ma, mb) < MEM_MIN_GBS:
        print(f"  pair dropped: memory path {ma:.1f} / {mb:.1f} GB/s", flush=True); continue
      ca, cb = a["cal_ms"], b["cal_ms"]
      ta = [s["temp_c"] for s in a["samples"]]; tb = [s["temp_c"] for s in b["samples"]]
      if max(ca, cb) / min(ca, cb) > 1 + dm.CAL_TOLERANCE:
        print(f"  pair dropped: CPU state {ca:.2f} vs {cb:.2f}", flush=True); continue
      if abs(ta[0] - tb[0]) > dm.PAIR_TEMP_TOLERANCE or abs(ta[-1] - tb[-1]) > dm.PAIR_TEMP_TOLERANCE:
        print(f"  pair dropped: temp {ta[0]}->{ta[-1]} vs {tb[0]}->{tb[-1]}", flush=True); continue
      if max(ta + tb) >= dm.TRIP_C - dm.THROTTLE_MARGIN_C:
        print("  pair dropped: at/over the thermal trip", flush=True); continue
      ratios.append(b["decode_ms"] / a["decode_ms"])
  print(f"\nvalid pairs {len(ratios)}/{2*ROUNDS}; ratios plain/fused {[round(x,4) for x in ratios]}", flush=True)
  if ratios:
    print(f"median ratio {st.median(ratios):.4f}  wins {sum(x > 1 for x in ratios)}/{len(ratios)}", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
