#!/usr/bin/env python3
"""In-process verification and A/B for the 512-context THREAD_SPLIT entries.

Two questions, one process, both answered on the oracle workload (140 IDs, context 512):

  parity  Are the split and unsplit arms bit-identical? The transform partitions a loop whose
          iterations write disjoint output, so prefill and decode logits must hash the same.
          `thread_split.HITS` is recorded per arm, so a silent non-fire is visible.
  timing  Is it faster? A,B,B,A rounds with per-arm temperature, clocks and `cpu_calibration`;
          pairs are accepted only within one thermal band and one calibration state.

Caches that bake source text are cleared between arms (`to_program_cache` holds the PROGRAM uop
including its compiled binary), otherwise the second arm silently runs the first arm's kernels.

  python extra/rockchip/ab_thread_split.py [rounds] [steps]
"""
import hashlib, statistics as st, sys, time
import pathlib

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure as dm
import thread_split as TS

NEW = ("E_1024_4", "E_262144_4", "E_2_16_32_4", "E_8_32_4_4", "E_3072_3", "r_16_32_4", "E_8192_4")
BASE = {k: v for k, v in TS.THREAD_SPLIT.items() if k not in NEW}   # the control: no 512 entries
SPLIT = {**BASE, **{n: TS.THREAD_SPLIT[n] for n in NEW}}
# A control that still contains the treatment is the defect that invalidated the first run:
# every arm reported the same HITS, so the two arms were byte-identical. Fail loudly instead.
assert not (set(BASE) & set(NEW)), f"control table contains treatment entries: {sorted(set(BASE) & set(NEW))}"
assert set(SPLIT) - set(BASE) == set(NEW), "treatment table is missing entries"
ROUNDS = int(sys.argv[1]) if len(sys.argv) > 1 else 5
STEPS = int(sys.argv[2]) if len(sys.argv) > 2 else 16
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"

import thread_split  # noqa: E402,F811
thread_split.install()
# Dump every source the transform sees, so a kernel that fails to fire can be inspected instead
# of guessed about. Written before the transform, keyed by kernel name.
thread_split.DUMP_DIR = pathlib.Path("docs/rknpu/results/thread-split-src")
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


def apply(table: dict) -> None:
  TS.THREAD_SPLIT.clear(); TS.THREAD_SPLIT.update(table)
  CG.to_program_cache.clear()          # PROGRAM uop caches the compiled binary
  model.prefill_jit.reset(); model.rollout_jit.reset()


def hits(before: dict[str, int]) -> dict[str, int]:
  return {k: TS.HITS.get(k, 0) - before.get(k, 0) for k in NEW if TS.HITS.get(k, 0) - before.get(k, 0)}


def one_step(tok: int, pos: int) -> Tensor:
  return model(Tensor([tok], dtype="int32").reshape(1, 1), (var.bind(pos),), tp)


def parity() -> bool:
  """Prefill plus three greedy steps, hashed, for both arms."""
  M.LOGITS_OUT = True
  digests = {}
  try:
    for name, table in (("base", BASE), ("split", SPLIT)):
      apply(table)
      before = dict(TS.HITS)
      lg = model(PRE, (var.bind(0),), tp).realize().numpy().astype("float32")
      rows = [lg]
      tok = int(lg.reshape(-1).argmax())
      for step in range(3):
        lg = one_step(tok, len(ids) + step).realize().numpy().astype("float32")
        rows.append(lg); tok = int(lg.reshape(-1).argmax())
      digests[name] = [hashlib.sha256(r.tobytes()).hexdigest()[:16] for r in rows]
      print(f"  parity arm {name:<5} prefill+3 digests {digests[name]}  hits {hits(before)}", flush=True)
  finally:
    M.LOGITS_OUT = False
  ok = digests["base"] == digests["split"]
  print(f"  parity: {'BITWISE EQUAL' if ok else 'MISMATCH'}", flush=True)
  return ok


def arm(name: str, table: dict) -> dict:
  apply(table)
  before = dict(TS.HITS)
  model(PRE, (var.bind(0),), tp).realize()          # reset EVERYTHING from position 0
  pos, ts = len(ids), []
  def step():
    nonlocal pos
    one_step(100 + (pos % 20), pos).realize(); pos += 1
  for _ in range(4): step()                          # capture + warm
  cal = dm.cpu_calibration()
  with dm.SampleWindow() as samples:
    for _ in range(STEPS):
      t0 = time.perf_counter(); step(); ts.append((time.perf_counter() - t0) * 1e3)
  return {"arm": name, "decode_ms": st.median(ts), "cal_ms": cal, "samples": samples,
          "hits": hits(before), "problems": [], "prefill_samples": samples[:2], "decode_samples": samples}


def main() -> int:
  print(f"oracle workload {len(ids)} ids, context {dm.CONTEXT}; rounds {ROUNDS} steps {STEPS}", flush=True)
  print(f"  control entries {len(BASE)}, treatment entries {len(SPLIT)}; new {sorted(set(SPLIT)-set(BASE))}", flush=True)
  if not parity():
    print("REFUSED: the split is not bitwise exact; not timing it", flush=True)
    return 2
  rounds = []
  for r in range(ROUNDS):
    arms = []
    for name, table in (("A", SPLIT), ("B", BASE), ("B", BASE), ("A", SPLIT)):
      s = dm.wait_for_band((58.0, 74.0), margin=4.0)
      if s is None:
        print("settle failed; stopping", flush=True); return 2
      a = arm(name, table)
      arms.append(a)
      print(f"round {r+1} {name} {'split' if table is SPLIT else 'base '}: "
            f"{a['decode_ms']:7.2f} ms  cal {a['cal_ms']:.2f}  temp {a['samples'][0]['temp_c']}->{a['samples'][-1]['temp_c']}"
            f"  hits {a['hits']}", flush=True)
    rounds.append(arms)
  # `paired_trials` compares token ids; these arms use fixed tokens, so compare walls only.
  good = []
  for arms in rounds:
    for a, b in ((arms[0], arms[1]), (arms[3], arms[2])):
      if not a["hits"]:
        print(f"  pair dropped: split arm never fired {NEW}", flush=True); continue
      ca, cb = a["cal_ms"], b["cal_ms"]
      ta = [s["temp_c"] for s in a["samples"]]; tb = [s["temp_c"] for s in b["samples"]]
      if max(ca, cb) / min(ca, cb) > 1 + dm.CAL_TOLERANCE:
        print(f"  pair dropped: CPU state {ca:.2f} vs {cb:.2f} ms", flush=True); continue
      if abs(ta[0] - tb[0]) > dm.PAIR_TEMP_TOLERANCE or abs(ta[-1] - tb[-1]) > dm.PAIR_TEMP_TOLERANCE:
        print(f"  pair dropped: temp {ta[0]}->{ta[-1]} vs {tb[0]}->{tb[-1]}", flush=True); continue
      if max(ta + tb) >= dm.TRIP_C - dm.THROTTLE_MARGIN_C:
        print("  pair dropped: at/over the thermal trip", flush=True); continue
      good.append(b["decode_ms"] / a["decode_ms"])
  print(f"\nvalid pairs {len(good)}/{2*ROUNDS}; ratios base/split {[round(x,4) for x in good]}", flush=True)
  if good:
    print(f"median ratio {st.median(good):.4f}  ({100*(st.median(good)-1):+.1f}% on the split arm)", flush=True)
    print(f"wins {sum(x > 1 for x in good)}/{len(good)}", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
