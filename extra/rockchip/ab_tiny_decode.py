#!/usr/bin/env python3
"""In-process ABBA for one decode-only arm on TinyLlama, with the module-identity trap fixed.

Why this exists. `model.py` imports `extra.rockchip.kernels.cpu.attn_native`; `ab_vhoist.py`, `ab_softmax.py`
and `run_host_arm.py` toggle the bare-name module `attn_native`, which is a DIFFERENT object. Their
arms therefore never fired, and the "V hoist FLAT" / "softmax vec FLAT" verdicts they produced are
void (M518). This harness imports the module the model actually holds, aliases the bare name to it,
and refuses to time anything unless the generated attention source differs between the two arms and
the logits are bitwise equal.

Arms (`--arm`):
    vhoist      AN.V_HOIST        one V load per key for all eight heads in the nh==8 group
    softmaxvec  AN.SOFTMAX_VEC    four-wide exp2 with the same polynomial and an ascending sum

Both are documented as lane-for-lane bitwise in attn.c; the parity check below is the gate, not the
docstring. Timing is decode-only, A,B,B,A per round, temperature read per arm, and the same drop
rules as ab_attn_decode.py.

  .venv/bin/python extra/rockchip/ab_tiny_decode.py --ckpt <gguf> --arm vhoist [--rounds 3] [--steps 24]
"""
from __future__ import annotations

import argparse, hashlib, importlib, statistics as st, sys, time
import pathlib

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT))

import decode_measure as dm  # noqa: E402  pins the A76 cluster at import
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native")
sys.modules["attn_native"] = AN     # one object under both names, before anything imports the bare name

import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
RC.install()
import tinygrad.codegen as CG  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

ARMS = {
  "vhoist": (("V_HOIST",), "nh==8 V hoist (one V load per key for the group)"),
  "softmaxvec": (("SOFTMAX_VEC",), "four-wide exp2, ascending sum"),
  "both": (("V_HOIST", "SOFTMAX_VEC"), "the two decode attention arms that were mis-measured as flat"),
}
MEM_MIN_GBS = 15.0   # same floor as ab_attn_decode.py: below this the memory path moved, not the arm


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", required=True)
  ap.add_argument("--arm", choices=sorted(ARMS), required=True)
  ap.add_argument("--rounds", type=int, default=3)
  ap.add_argument("--steps", type=int, default=24)
  ap.add_argument("--prompt", type=int, default=128)
  ap.add_argument("--context", type=int, default=512)
  ap.add_argument("--heat", type=float, default=72.0, help="heat the board to this many C before round 1")
  args = ap.parse_args()
  const, what = ARMS[args.arm]
  kv, _ = gguf_parse(args.ckpt)
  vocab = len(kv["tokenizer.ggml.tokens"])
  arch = kv["general.architecture"]
  heads, kv_heads = kv[f"{arch}.attention.head_count"], kv[f"{arch}.attention.head_count_kv"]
  dim = kv[f"{arch}.embedding_length"] // heads
  # Same synthetic in-vocab ids as bench_llm.py when the tokenizer has no `tokenizer.ggml.pre`
  # (TinyLlama Q8_0). The certified row records `prompt_source: synthetic`, so this matches it.
  ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(args.prompt - 1)]

  model, _ = Transformer.from_gguf(args.ckpt, max_context=args.context)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, args.context - 1)
  PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))
  print(f"{args.ckpt}\narm {args.arm}: {what}; {heads}/{kv_heads} heads, dim {dim}, "
        f"context {args.context}, rounds {args.rounds}, steps {args.steps}", flush=True)

  def apply(on: bool) -> str:
    for name in const: setattr(AN, name, on)
    AN._PROGRAM.clear()                 # rebuild the PROGRAM with the new #if
    CG.to_program_cache.clear()         # ... and not the cached uop+binary of the other arm
    model.prefill_jit.reset(); model.rollout_jit.reset()
    # Hash the source the kernel would emit for the decode geometry actually used here.
    src = AN._source(1, args.context, heads, kv_heads, dim, False, False)
    return hashlib.sha256(src.encode()).hexdigest()[:12]

  def one_step(tok: int, pos: int) -> Tensor:
    return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)

  def parity() -> bool:
    M.LOGITS_OUT = True
    digests, srcs = {}, {}
    try:
      for name, on in (("off", False), ("on", True)):
        srcs[name] = apply(on)
        lg = model(PRE, (var.bind(0),), tp).realize().numpy().astype("float32")
        rows, tok = [lg], int(lg.reshape(-1).argmax())
        for step in range(3):
          lg = one_step(tok, len(ids) + step).realize().numpy().astype("float32")
          rows.append(lg); tok = int(lg.reshape(-1).argmax())
        digests[name] = [hashlib.sha256(r.tobytes()).hexdigest()[:16] for r in rows]
        print(f"  parity {name:<3} src {srcs[name]}  digests {digests[name]}", flush=True)
    finally:
      M.LOGITS_OUT = False
    held = {k: v for k, v in sys.modules.items() if k.endswith("attn_native")}
    same = all(v is AN for v in held.values())
    fired = srcs["off"] != srcs["on"]
    print(f"  modules holding attn_native: {sorted(held)}; all the toggled object: {same}", flush=True)
    print(f"  source differs between arms: {fired}; logits bitwise equal: {digests['off'] == digests['on']}", flush=True)
    return fired and same and digests["off"] == digests["on"]

  def warm() -> float:
    """Heat the board with the row's own work, so round 1 starts at the top of the band."""
    if (t := dm.board_sample()["temp_c"]) is not None and t >= args.heat:
      print(f"  already at {t} C, no heating needed", flush=True)
      return t
    pos, t0 = len(ids), time.perf_counter()
    while time.perf_counter() - t0 < 900.0:
      for _ in range(120):
        one_step(100 + (pos % 20), pos).realize(); pos += 1
      temp = dm.board_sample()["temp_c"]
      if temp is not None and temp >= args.heat:
        print(f"  heated to {temp} C after {time.perf_counter() - t0:.0f} s", flush=True)
        return temp
    print(f"  heat cap reached at {dm.board_sample()['temp_c']} C", flush=True)
    return float("nan")

  def arm(name: str, on: bool) -> dict:
    src = apply(on)
    pos, ts = len(ids), []

    def step():
      nonlocal pos
      one_step(100 + (pos % 20), pos).realize(); pos += 1

    model(PRE, (var.bind(0),), tp).realize()
    for _ in range(4): step()
    cal, mem_before = dm.cpu_calibration(), dm.mem_calibration()
    with dm.SampleWindow() as samples:
      for _ in range(args.steps):
        t0 = time.perf_counter(); step(); ts.append((time.perf_counter() - t0) * 1e3)
    mem_after = dm.mem_calibration()
    return {"arm": name, "ms": st.median(ts), "spread": (max(ts) - min(ts)) / st.median(ts),
            "cal": cal, "samples": samples, "src": src, "mem_before": mem_before, "mem_after": mem_after}

  if not parity():
    print("REFUSED: the arm did not fire or the result is not bitwise; not timing it", flush=True)
    return 2
  warm()
  ratios, rows = [], []
  for r in range(args.rounds):
    group = []
    for name, on in (("A", True), ("B", False), ("B", False), ("A", True)):
      if dm.wait_for_band((58.0, 71.5), margin=0.5) is None:
        print("settle failed; stopping", flush=True); return 2
      a = arm(name, on); group.append(a)
      print(f"round {r+1} {name} {'on ' if on else 'off'}: {a['ms']:7.3f} ms  spread {100*a['spread']:4.1f}%  "
            f"cal {a['cal']:.2f}  mem {a['mem_before']:.1f}->{a['mem_after']:.1f} GB/s  "
            f"temp {a['samples'][0]['temp_c']}->{a['samples'][-1]['temp_c']}  src {a['src']}", flush=True)
    for a, b in ((group[0], group[1]), (group[3], group[2])):
      ma, mb = min(a["mem_before"], a["mem_after"]), min(b["mem_before"], b["mem_after"])
      if min(ma, mb) < MEM_MIN_GBS:
        print(f"  pair dropped: memory path {ma:.1f} / {mb:.1f} GB/s below {MEM_MIN_GBS}", flush=True); continue
      if max(a["cal"], b["cal"]) / min(a["cal"], b["cal"]) > 1 + dm.CAL_TOLERANCE:
        print(f"  pair dropped: CPU state {a['cal']:.2f} vs {b['cal']:.2f}", flush=True); continue
      ta = [s["temp_c"] for s in a["samples"]]; tb = [s["temp_c"] for s in b["samples"]]
      if abs(ta[0] - tb[0]) > dm.PAIR_TEMP_TOLERANCE or abs(ta[-1] - tb[-1]) > dm.PAIR_TEMP_TOLERANCE:
        print(f"  pair dropped: temp {ta[0]}->{ta[-1]} vs {tb[0]}->{tb[-1]}", flush=True); continue
      if max(ta + tb) >= dm.TRIP_C - dm.THROTTLE_MARGIN_C:
        print("  pair dropped: at/over the thermal trip", flush=True); continue
      ratios.append(b["ms"] / a["ms"]); rows.append((a["ms"], b["ms"]))
  print(f"\nvalid pairs {len(ratios)}/{2*args.rounds}; ratios off/on {[round(x, 4) for x in ratios]}", flush=True)
  if ratios:
    print(f"median ratio {st.median(ratios):.4f}  on-arm faster {sum(x > 1 for x in ratios)}/{len(ratios)}  "
          f"on {st.median([r[0] for r in rows]):.3f} ms  off {st.median([r[1] for r in rows]):.3f} ms", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
