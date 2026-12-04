#!/usr/bin/env python3
"""Null A/B: the same configuration four times in one process, to measure the instrument, not a change.

Every wall number in this project is compared across processes and hours apart, and the board's
temperature moves 10-15 C in that window. Before attributing 6 ms to a code change, measure what the
same code does when nothing changes: four arms, identical configuration, re-prefilled from position 0
each time (so no arm inherits another's GDN state), with the temperature read before and after.

If the spread here is comparable to the effect being claimed, the effect was the instrument.

  python extra/rockchip/ab_null.py [rounds] [steps]
"""
import pathlib, statistics as st, sys, time
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()
from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
ROUNDS = int(sys.argv[1]) if len(sys.argv) > 1 else 3
STEPS = int(sys.argv[2]) if len(sys.argv) > 2 else 8
TEMP = pathlib.Path("/sys/class/thermal/thermal_zone0/temp")
# The arms are not just hot or cold: they are bimodal (see null-cool). A 17% gap is not a thermal
# curve, it is a clock state, so record the clocks with every arm instead of assuming they held.
FREQ = {"cpu6": "/sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq",
        "npu": "/sys/class/devfreq/fdab0000.npu/cur_freq",
        "ddr": "/sys/class/devfreq/dmc/cur_freq"}

kv, _ = gguf_parse(CKPT)
ids = SimpleTokenizer.from_gguf_kv(kv).encode("x " * 128)[:128]
model, _ = Transformer.from_gguf(CKPT, max_context=160)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp = Tensor([0.0])
PRE = Tensor(ids, dtype="int32").reshape(1, len(ids))
V0 = UOp.variable("start_pos", 0, 150).bind(0)


def temp_c() -> float:
  try: return float(TEMP.read_text()) / 1000
  except OSError: return float("nan")


def clocks() -> str:
  """cpu6 / npu / ddr in MHz -- the state that decides whether two arms are comparable."""
  out = []
  for k, path in FREQ.items():
    try: out.append(f"{k} {int(pathlib.Path(path).read_text())//1000}")
    except OSError: out.append(f"{k} ?")
  return " ".join(out)


def arm() -> tuple[float, float, float, float]:
  """Identical work every time: re-prefill from 0, warm, then time STEPS decode steps."""
  model.prefill_jit.reset(); model.rollout_jit.reset()
  model(PRE, (V0,), tp).realize()
  pos = len(ids)

  def step():
    nonlocal pos
    model(Tensor([100 + (pos % 20)], dtype="int32").reshape(1, 1),
          (UOp.variable("start_pos", 0, 150).bind(pos),), tp).realize()
    pos += 1

  for _ in range(4): step()
  t0, ts = temp_c(), []
  for _ in range(STEPS):
    a = time.perf_counter(); step(); ts.append((time.perf_counter() - a) * 1e3)
  return st.median(ts), t0, temp_c(), st.pstdev(ts), clocks()


res = []
for r in range(ROUNDS):
  for k in range(4):
    ms, t0, t1, sd, cl = arm()
    res.append(ms)
    print(f"round {r+1} arm {k+1}/4: {ms:7.2f} ms  (sd {sd:5.2f})  temp {t0:.1f}->{t1:.1f} C  {cl}", flush=True)

med = st.median(res)
print(f"\n{len(res)} identical arms: min {min(res):.2f}  median {med:.2f}  max {max(res):.2f}  "
      f"spread {100*(max(res)-min(res))/med:.2f}%")
print(f"pstdev {st.pstdev(res):.2f} ms   -> a claimed effect smaller than this is not measured")
# paired: consecutive arms in the order they ran, which is what a cross-run comparison really is
pairs = [(res[i], res[i+1]) for i in range(len(res)-1)]
print(f"consecutive ratios: {[round(a/b, 4) for a, b in pairs]}")
print(f"worst consecutive ratio {max(max(a/b, b/a) for a, b in pairs):.4f}")
