#!/usr/bin/env python3
"""Null A/A on two metrics: wall and thread CPU. Which one survives host contention?

Wall is unusable when other processes steal timeslices: a 60 us kernel loses its whole duration to
one scheduling gap, and every capture since `decode-kernels-sync` has been refused for that reason
(`cal 5.36 -> 6.72` during the step).

`time.thread_time_ns()` counts CPU time *of the calling thread*, so a descheduled thread does not
accrue any. The replay runs on the calling thread (the pool is unused at this workload), so this
should track the work done rather than the wall it happened to take.

Four identical arms, five rounds, both metrics recorded per step. If the CPU metric's spread is
small next to the wall's, changes can be judged on a contended host.

  python extra/rockchip/ab_cpu_null.py [rounds] [steps]
"""
import pathlib, statistics as st, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))
import decode_measure as dm

ROUNDS = int(sys.argv[1]) if len(sys.argv) > 1 else 5
STEPS = int(sys.argv[2]) if len(sys.argv) > 2 else 16
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"

import thread_split  # noqa: E402,F401
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
RC.install()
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


def arm() -> dict:
  model.prefill_jit.reset(); model.rollout_jit.reset()
  model(PRE, (var.bind(0),), tp).realize()
  pos = len(ids)
  def step():
    nonlocal pos
    model(Tensor([100 + (pos % 20)], dtype="int32").reshape(1, 1), (var.bind(pos),), tp).realize()
    pos += 1
  for _ in range(4): step()
  walls, cpus = [], []
  for _ in range(STEPS):
    c0, w0 = time.thread_time_ns(), time.perf_counter_ns()
    step()
    cpus.append((time.thread_time_ns() - c0) / 1e6)
    walls.append((time.perf_counter_ns() - w0) / 1e6)
  return {"wall": st.median(walls), "cpu": st.median(cpus), "cal": dm.cpu_calibration(),
          "temp": dm.board_sample()["temp_c"]}


def report(name: str, xs: list[float]) -> tuple[float, float]:
  med = st.median(xs)
  spread = 100 * (max(xs) - min(xs)) / med
  print(f"  {name:<5} min {min(xs):7.2f}  median {med:7.2f}  max {max(xs):7.2f}  spread {spread:5.1f}%")
  return med, spread


def main() -> int:
  print(f"oracle {len(ids)} ids, ctx {dm.CONTEXT}; {ROUNDS} rounds x 4 identical arms, {STEPS} steps")
  arms = []
  for r in range(ROUNDS):
    for k in range(4):
      a = arm(); a["round"] = r
      arms.append(a)
      print(f"  r{r+1} arm {k+1}: wall {a['wall']:7.2f}  cpu {a['cpu']:7.2f}  cal {a['cal']:.2f}  temp {a['temp']}")
  print("\nall arms:")
  wmed, wspread = report("wall", [a["wall"] for a in arms])
  cmed, cspread = report("cpu", [a["cpu"] for a in arms])
  # paired: consecutive arms, which is what a cross-arm comparison really is
  wrat = [arms[i]["wall"] / arms[i + 1]["wall"] for i in range(len(arms) - 1)]
  crat = [arms[i]["cpu"] / arms[i + 1]["cpu"] for i in range(len(arms) - 1)]
  print(f"\nconsecutive ratios: wall {[round(x,4) for x in wrat]}")
  print(f"consecutive ratios: cpu  {[round(x,4) for x in crat]}")
  print(f"\nworst consecutive ratio: wall {max(max(x,1/x) for x in wrat):.4f}   cpu {max(max(x,1/x) for x in crat):.4f}")
  print(f"compared: wall spread {wspread:.1f}% vs cpu spread {cspread:.1f}%")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
