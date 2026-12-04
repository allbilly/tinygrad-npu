#!/usr/bin/env python3
"""Temperature-fair ABBA of the replay loop's per-call profiling bookkeeping, in one process.

The arm is a module flag read at every `run()`, so both arms share ONE capture: no re-JIT, no
re-prepare, and the only difference is the Python work between segment calls.

    on   COLLECT_STATS = True   the shipped loop as it was: per emitted call two `perf_counter()`
                                reads, a `Device["ROCKCHIP:0"]` lookup plus `fused_stats[0]` inside
                                a try/except, and three dict updates
    off  COLLECT_STATS = False  `run()` calls the segments and nothing else

Decode position is bound ONCE and reused: TinyJit keys the capture on the bound UOp, so a new
position would re-capture and swamp the measurement.

  DEV=CPU .venv/bin/python extra/rockchip/ab_replay_stats.py [--rounds 4]
"""
from __future__ import annotations

import argparse
import pathlib
import statistics as st
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.llm.tokenizer import SimpleTokenizer  # noqa: E402
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
PROMPT = ("The history of the printing press begins with movable type in East Asia. "
          "By the fifteenth century, metal type and oil-based ink made books cheap enough "
          "for ordinary readers, and the resulting spread of literacy reshaped religion, "
          "science, and politics across Europe. ")


def temp_c() -> float:
  try:
    return float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000.0
  except OSError:
    return float("nan")


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--rounds", type=int, default=4)
  ap.add_argument("--prompt", type=int, default=128)
  ap.add_argument("--position", type=int, default=200)
  ap.add_argument("--parity", action="store_true",
                  help="compare logits through both paths instead of timing them")
  args = ap.parse_args()

  RC.install()
  # Count the segments the capture actually emits, without touching the timed path.
  seen: list = []
  _orig = RC.Compiled.run
  def run(self, ctx, opaque_runner):
    if not seen or seen[-1] is not self: seen.append(self)
    return _orig(self, ctx, opaque_runner)
  RC.Compiled.run = run

  kv, _ = gguf_parse(CKPT)
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(PROMPT)[:args.prompt]
  except KeyError:      # Gemma4 carries no `tokenizer.ggml.pre`; only the shapes matter here
    ids = [1] + [(i * 37 + 11) % 1000 + 1 for i in range(args.prompt - 1)]
  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  print(f"packed weights {NL.packed_weight_bytes(model)/1e9:.3f} GB", flush=True)

  tp = Tensor([0.0])
  vs_p = UOp.variable("start_pos", 0, 511).bind(0)
  prompt = Tensor(ids, dtype="int32").reshape(1, args.prompt)
  for _ in range(2): model(prompt, (vs_p,), tp).realize()

  vs = UOp.variable("start_pos", 0, 511).bind(args.position)
  tok = Tensor([200], dtype="int32").reshape(1, 1)

  def step(stats: bool) -> tuple[float, float]:
    RC.COLLECT_STATS = stats
    t = temp_c()
    t0 = time.perf_counter()
    model(tok, (vs,), tp).realize()
    return (time.perf_counter() - t0) * 1e3, t

  for _ in range(3): step(True)          # capture + compile, outside the measurement
  comp = seen[-1]
  n_seg = sum(1 for k, _ in comp.plan if k == "c")
  print(f"decode plan: {len(comp.plan)} entries, {n_seg} C segments", flush=True)

  if args.parity:
    # The fast path must be bit-identical: same segments, same argument arrays, same order. Compare
    # raw logits bytes, interleaved, so a difference cannot come from a stale buffer.
    import hashlib
    def logits(stats: bool) -> tuple[str, object]:
      RC.COLLECT_STATS = stats
      return hashlib.sha256(model(tok, (vs,), tp).realize().numpy().tobytes()).hexdigest()[:16], None
    a, _ = logits(True); b, _ = logits(False); c, _ = logits(True); d, _ = logits(False)
    print(f"stats ON  {a}\nstats OFF {b}\nstats ON  {c}\nstats OFF {d}")
    ok = a == b == c == d
    print(f"PARITY {'PASS' if ok else 'FAIL'}: fast path is {'bit-identical' if ok else 'DIFFERENT'}")
    return 0 if ok else 1

  step(False)
  if comp._fast is None:
    raise SystemExit("fast path was NOT taken: TRACE/CALL_TRACE set, or COLLECT_STATS still True")
  print(f"fast path resolved {len(comp._fast)} segments", flush=True)

  rows = []
  for r in range(args.rounds):
    for arm in (True, False, False, True):      # ABBA; True = old (stats on)
      ms, t = step(arm)
      rows.append((r, "on" if arm else "off", ms, t))
      print(f"round {r} {'on ' if arm else 'off'} {ms:8.2f} ms  temp {t:5.1f} C", flush=True)

  ratios = []
  print(f"\n{'round':5} {'on ms':>8} {'off ms':>8} {'off/on':>9}")
  for r in range(args.rounds):
    on = st.mean([m for rr, a, m, _ in rows if rr == r and a == "on"])
    off = st.mean([m for rr, a, m, _ in rows if rr == r and a == "off"])
    ratios.append(off / on)
    print(f"{r:5} {on:8.2f} {off:8.2f} {off/on:8.4f}x")
  on_all = [m for _, a, m, _ in rows if a == "on"]
  off_all = [m for _, a, m, _ in rows if a == "off"]
  print(f"\non median {st.median(on_all):.2f} ms   off median {st.median(off_all):.2f} ms"
        f"   off/on {st.median(off_all)/st.median(on_all):.4f}x")
  print(f"saved {st.median(on_all)-st.median(off_all):.2f} ms/token "
        f"({1e3/st.median(off_all):.2f} vs {1e3/st.median(on_all):.2f} tok/s)")
  print(f"paired rounds where off is faster: {sum(1 for x in ratios if x < 1.0)}/{len(ratios)}")
  print(f"temperature range {min(t for *_, t in rows):.1f} - {max(t for *_, t in rows):.1f} C")
  print(f"on-arm spread {100*(max(on_all)-min(on_all))/st.median(on_all):.1f}%")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
