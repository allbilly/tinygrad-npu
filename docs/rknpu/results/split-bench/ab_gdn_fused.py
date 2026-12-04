#!/usr/bin/env python3
"""Paired A/B for the fused GDN norm+gate (GDN_FUSED), in one process, ABBA.

Greedy parity is already established (16/16 tokens identical). This measures the wall effect the
way the project requires: both arms inside one process, interleaved, temperature recorded per arm,
median step time and a pair ratio — never two separate runs.

  make -C docs/rknpu ab-gdn-fused [rounds] [steps]
"""
from __future__ import annotations
import statistics as st, sys, time, pathlib
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm
# The shipped decode path is the replay_c segment replay; without this the model runs eagerly and a
# step costs ~261 ms instead of ~175, so the A/B would measure a path that is never shipped.
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.install()
import tinygrad.llm.model as M
from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

ROUNDS = int(sys.argv[1]) if len(sys.argv) > 1 else 2
STEPS = int(sys.argv[2]) if len(sys.argv) > 2 else 12
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
w = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
ids = list(w.prompt_ids)
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))

def host_mem() -> float:
  """Memory throughput measured by a process that is NOT holding the model.

  In-process probing reported 5.9 GB/s inside this harness while three controls (no model, after
  load, after 36 steps) held 17-18.5 -- so the reading was this workload's own allocation churn
  (M116). A child process has none of that.
  """
  import subprocess
  r = subprocess.run([sys.executable, "-c",
                      "import sys;sys.path.insert(0,'extra/rockchip');import decode_measure as dm;"
                      "print(f'{dm.mem_calibration():.2f}')"], capture_output=True, text=True)
  return float(r.stdout.strip() or 0.0)

def temp() -> float:
  return float(open("/sys/class/thermal/thermal_zone0/temp").read()) / 1000.0

def arm(fused: bool) -> dict:
  # Every clean capture in this project was taken at 55-66 C; at 70-74 C the same step swings
  # 172-254 ms (spread 45%), which cannot resolve a sub-percent effect. Refuse to measure hot.
  if dm.wait_for_band((55.0, 66.0), margin=1.0) is None:
    raise SystemExit("board did not settle into 55-66 C; refusing to measure (see M116)")
  M.GDN_FUSED = fused
  model.prefill_jit.reset(); model.rollout_jit.reset()
  model(PRE, (var.bind(0),), tp).realize()
  pos, ts = len(ids), []
  def step():
    nonlocal pos
    model(Tensor([100 + (pos % 20)], dtype="int32").reshape(1, 1), (var.bind(pos),), tp).realize(); pos += 1
  for _ in range(3): step()
  t0 = temp()
  for _ in range(STEPS):
    a = time.perf_counter(); step(); ts.append((time.perf_counter() - a) * 1e3)
  # The two execution paths are discrete: ~173 ms captured, ~250-261 ms eager (M117). An arm that
  # mixes them measures neither, so split at 220 ms and use only the captured steps; report both
  # counts so the mix is visible rather than averaged into a median.
  FAST_MS = 220.0
  fast = [t for t in ts if t < FAST_MS]
  return {"ms": st.median(fast) if fast else float("nan"), "n_fast": len(fast), "n_slow": len(ts) - len(fast),
          "temp": t0, "spread": 100 * (max(fast) - min(fast)) / st.median(fast) if fast else 0.0,
          "mem": host_mem(), "mem_inproc": dm.mem_calibration()}

print(f"oracle {len(ids)} ids, ctx {dm.CONTEXT}, {ROUNDS} rounds x {STEPS} steps, ABBA")
ratios = []
for r in range(ROUNDS):
  a = arm(True); b = arm(False); b2 = arm(False); a2 = arm(True)
  print(f"round {r+1}: fused {a['ms']:7.2f}({a['n_fast']}/{a['n_fast']+a['n_slow']}) "
        f"{a2['ms']:7.2f}({a2['n_fast']}/{a2['n_fast']+a2['n_slow']})  "
        f"stock {b['ms']:7.2f}({b['n_fast']}/{b['n_fast']+b['n_slow']}) "
        f"{b2['ms']:7.2f}({b2['n_fast']}/{b2['n_fast']+b2['n_slow']})  "
        f"temp {a['temp']:.1f}/{b['temp']:.1f} C  mem {a['mem']:.1f} GB/s")
  for x, y in ((a, b), (a2, b2)):
    # A pair only counts if both arms are in the fast memory state (same rule as the captures):
    # 15 GB/s, measured at each arm's end, plus a 2 C temperature match.
    # An arm must be predominantly on the captured path (>=90% fast steps) or it is not an arm.
    for nm, z in (("A", x), ("B", y)):
      if z["n_fast"] < 0.9 * (z["n_fast"] + z["n_slow"]):
        print(f"  arm {nm} rejected: {z['n_fast']} fast / {z['n_slow']} slow steps (mixed paths)"); break
    else:
      if min(x["mem"], y["mem"]) < 15.0:
        print(f"  pair dropped: mem {x['mem']:.1f}/{y['mem']:.1f} GB/s"); continue
      if abs(x["temp"] - y["temp"]) > 2.0:
        print(f"  pair dropped: temp {x['temp']:.1f}/{y['temp']:.1f} C"); continue
      ratios.append(y["ms"] / x["ms"])          # stock/fused > 1 means fused is faster
print(f"\nratios stock/fused {[round(x,4) for x in ratios]}")
if ratios:
  print(f"median {st.median(ratios):.4f}  fused wins {sum(x > 1 for x in ratios)}/{len(ratios)}")
