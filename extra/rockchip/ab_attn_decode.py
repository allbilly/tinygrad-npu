#!/usr/bin/env python3
"""In-process parity + A/B for the decode attention head split (attn_native.SPLIT_DECODE).

`attn.c` splits over HEADS (16 -> 4 groups of 4), which works at TOK=1: head work scales with
capacity, not with the query row count. That is a different shape from the elementwise kernels
whose split was refuted, so it is measured on its own.

Trap this script exists to avoid: `import attn_native` (extra/rockchip on sys.path) and
`extra.rockchip.kernels.cpu.attn_native` (what `model.py` imports) are DIFFERENT module objects with separate
`_PROGRAM` and `SPLIT_DECODE`. Toggling the wrong one compares a configuration with itself. This
script toggles the module the model actually holds and asserts it.

  python extra/rockchip/ab_attn_decode.py [rounds] [steps]
"""
import hashlib, importlib, statistics as st, sys, time
import pathlib

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm

# Make both import paths resolve to ONE object. `model.py` tries `extra.rockchip.kernels.cpu.attn_native`
# and falls back to `attn_native`; whichever it picks must be the module this script toggles.
ROOT = HERE.parent.parent
sys.path.insert(0, str(ROOT))
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native")
sys.modules["attn_native"] = AN
MEM_MIN_GBS = 15.0   # same threshold as dump_decode_kernels.py FAST_MEM_GBS
ROUNDS = int(sys.argv[1]) if len(sys.argv) > 1 else 5
STEPS = int(sys.argv[2]) if len(sys.argv) > 2 else 16
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"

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

workload = dm.Workload.read(HERE / "oracle-prompt.json")
ids = list(workload.prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))


def flag_line(split: bool) -> str:
  AN.SPLIT_DECODE = split
  src = AN._source(1, dm.CONTEXT)
  return next(l.strip() for l in src.splitlines() if l.strip() in ("#if 1", "#if 0"))


def apply(split: bool) -> str:
  line = flag_line(split)
  AN._PROGRAM.clear()                 # rebuild the PROGRAM with the new #if
  CG.to_program_cache.clear()         # ... and not the cached uop+binary of the other arm
  model.prefill_jit.reset(); model.rollout_jit.reset()
  return line


def one_step(tok: int, pos: int) -> Tensor:
  return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)


def parity() -> bool:
  M.LOGITS_OUT = True
  digests, lines = {}, {}
  try:
    for name, split in (("serial", False), ("split", True)):
      lines[name] = apply(split)
      lg = model(PRE, (var.bind(0),), tp).realize().numpy().astype("float32")
      rows = [lg]; tok = int(lg.reshape(-1).argmax())
      for step in range(3):
        lg = one_step(tok, len(ids) + step).realize().numpy().astype("float32")
        rows.append(lg); tok = int(lg.reshape(-1).argmax())
      digests[name] = [hashlib.sha256(r.tobytes()).hexdigest()[:16] for r in rows]
      print(f"  parity arm {name:<6} {lines[name]}  digests {digests[name]}", flush=True)
  finally:
    M.LOGITS_OUT = False
  # Both import names must be the object we toggled, or the A/B compares a config with itself.
  held = {k: v for k, v in sys.modules.items() if k.endswith("attn_native")}
  same = all(v is AN for v in held.values())
  print(f"  modules holding attn_native: {sorted(held)}; all the toggled object: {same}", flush=True)
  ok = digests["serial"] == digests["split"] and lines["serial"] != lines["split"] and same
  print(f"  parity: {'BITWISE EQUAL' if digests['serial'] == digests['split'] else 'MISMATCH'}; "
        f"flag fired: {lines['serial'] != lines['split']}", flush=True)
  return ok


def arm(name: str, split: bool) -> dict:
  line = apply(split)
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
  return {"arm": name, "decode_ms": st.median(ts), "cal_ms": cal, "samples": samples, "flag": line,
          "mem_before": mem_before, "mem_after": mem_after}


def main() -> int:
  print(f"oracle workload {len(ids)} ids, context {dm.CONTEXT}; rounds {ROUNDS} steps {STEPS}", flush=True)
  if not parity():
    print("REFUSED: parity or flag failed; not timing it", flush=True)
    return 2
  ratios = []
  for r in range(ROUNDS):
    arms = []
    for name, split in (("A", True), ("B", False), ("B", False), ("A", True)):
      if dm.wait_for_band((58.0, 74.0), margin=4.0) is None:
        print("settle failed; stopping", flush=True); return 2
      a = arm(name, split); arms.append(a)
      print(f"round {r+1} {name} {'split ' if split else 'serial'}: {a['decode_ms']:7.2f} ms  "
            f"cal {a['cal_ms']:.2f}  mem {a['mem_before']:.1f}->{a['mem_after']:.1f} GB/s  "
            f"temp {a['samples'][0]['temp_c']}->{a['samples'][-1]['temp_c']}  {a['flag']}", flush=True)
    for a, b in ((arms[0], arms[1]), (arms[3], arms[2])):
      ma, mb = min(a["mem_before"], a["mem_after"]), min(b["mem_before"], b["mem_after"])
      if min(ma, mb) < MEM_MIN_GBS:
        print(f"  pair dropped: memory path {ma:.1f} / {mb:.1f} GB/s below {MEM_MIN_GBS}", flush=True); continue
      ca, cb = a["cal_ms"], b["cal_ms"]
      ta = [s["temp_c"] for s in a["samples"]]; tb = [s["temp_c"] for s in b["samples"]]
      if max(ca, cb) / min(ca, cb) > 1 + dm.CAL_TOLERANCE:
        print(f"  pair dropped: CPU state {ca:.2f} vs {cb:.2f}", flush=True); continue
      if abs(ta[0] - tb[0]) > dm.PAIR_TEMP_TOLERANCE or abs(ta[-1] - tb[-1]) > dm.PAIR_TEMP_TOLERANCE:
        print(f"  pair dropped: temp {ta[0]}->{ta[-1]} vs {tb[0]}->{tb[-1]}", flush=True); continue
      if max(ta + tb) >= dm.TRIP_C - dm.THROTTLE_MARGIN_C:
        print("  pair dropped: at/over the thermal trip", flush=True); continue
      ratios.append(b["decode_ms"] / a["decode_ms"])
  print(f"\nvalid pairs {len(ratios)}/{2*ROUNDS}; ratios serial/split {[round(x,4) for x in ratios]}", flush=True)
  if ratios:
    print(f"median ratio {st.median(ratios):.4f}  wins {sum(x > 1 for x in ratios)}/{len(ratios)}", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
