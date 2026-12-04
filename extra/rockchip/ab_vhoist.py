#!/usr/bin/env python3
"""In-process parity + ABBA for the nh==8 V hoist (attn_native.V_HOIST), both columns.

The hoist's 3+3 reports read 26.6256 / 26.6330 tok/s against 26.4682 for the serial PV loop, but
their TTFT read 249.99 / 245.13 ms against 230.2 for the certified baseline - and prefill runs
`attn_headgroup8`, a function the hoist does not touch. Two separate runs cannot say whether that
20 ms is the change or the machine, so both columns are measured here in ONE process, A,B,B,A, with
temperature read per trial.

  python extra/rockchip/ab_vhoist.py <ckpt> [rounds] [steps]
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
# `model.py` imports `extra.rockchip.kernels.cpu.attn_native`; the bare name is a DIFFERENT module object, so
# toggling it left the arm unfired and made this script's A/B a configuration against itself (M518).
# Use the object the model holds, and give the bare name the same object.
import importlib  # noqa: E402
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native")  # noqa: E402
sys.modules["attn_native"] = AN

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


def apply(hoist: bool) -> str:
  AN.V_HOIST = hoist
  AN._PROGRAM.clear()                 # rebuild the PROGRAM with the new RK_VHOIST
  CG.to_program_cache.clear()         # ... and not the cached binary of the other arm
  model.prefill_jit.reset(); model.rollout_jit.reset()
  return f"V_HOIST={hoist}"


def one_step(tok: int, pos: int) -> Tensor:
  return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)


def parity() -> bool:
  M.LOGITS_OUT = True
  digests, tags = {}, {}
  try:
    for name, hoist in (("serial", False), ("hoist", True)):
      tags[name] = apply(hoist)
      lg = model(PRE, (var.bind(0),), tp).realize().numpy().astype("float32")
      rows = [lg]; tok = int(lg.reshape(-1).argmax())
      for step in range(3):
        lg = one_step(tok, len(ids) + step).realize().numpy().astype("float32")
        rows.append(lg); tok = int(lg.reshape(-1).argmax())
      digests[name] = [hashlib.sha256(r.tobytes()).hexdigest()[:16] for r in rows]
      print(f"  parity arm {name:<6} {tags[name]}  digests {digests[name]}", flush=True)
  finally:
    M.LOGITS_OUT = False
  ok = digests["serial"] == digests["hoist"]
  print(f"  parity: {'BITWISE EQUAL' if ok else 'MISMATCH'} (4 rows: prefill + 3 decode)", flush=True)
  return ok


def arm(name: str, hoist: bool) -> dict:
  apply(hoist)
  # Prefill: the first token's latency is the 128-token prompt's TTFT, measured on its own call so
  # the decode loop cannot be charged to it.
  pre = []
  for _ in range(2):
    t0 = time.perf_counter()
    model(PRE, (var.bind(0),), tp).realize()
    pre.append((time.perf_counter() - t0) * 1e3)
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
  return {"arm": name, "ttft_ms": pre[-1], "decode_ms": st.median(ts), "cal_ms": cal,
          "samples": samples, "mem_before": mem_before, "mem_after": mem_after}


def main() -> int:
  print(f"{CKPT}\noracle workload {len(ids)} ids, context {dm.CONTEXT}; rounds {ROUNDS} steps {STEPS}", flush=True)
  if not parity():
    print("REFUSED: parity failed; not timing it", flush=True)
    return 2
  r_pre, r_dec = [], []
  for r in range(ROUNDS):
    arms = []
    for name, hoist in (("A", True), ("B", False), ("B", False), ("A", True)):
      if dm.wait_for_band((58.0, 74.0), margin=4.0) is None:
        print("settle failed; stopping", flush=True); return 2
      a = arm(name, hoist); arms.append(a)
      print(f"round {r+1} {name} {'hoist ' if hoist else 'serial'}: ttft {a['ttft_ms']:7.2f} ms  "
            f"decode {a['decode_ms']:7.2f} ms  cal {a['cal_ms']:.2f}  "
            f"mem {a['mem_before']:.1f}  temp {a['samples'][0]['temp_c']}->{a['samples'][-1]['temp_c']}", flush=True)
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
      r_pre.append(b["ttft_ms"] / a["ttft_ms"])
      r_dec.append(b["decode_ms"] / a["decode_ms"])
  print(f"\nvalid pairs {len(r_dec)}/{2*ROUNDS}", flush=True)
  for label, rs, unit in (("ttft", r_pre, "serial/hoist"), ("decode", r_dec, "serial/hoist")):
    if rs:
      print(f"{label:>6} ratios {[round(x, 4) for x in rs]}  median {st.median(rs):.4f}  "
            f"hoist faster {sum(x > 1 for x in rs)}/{len(rs)}", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
