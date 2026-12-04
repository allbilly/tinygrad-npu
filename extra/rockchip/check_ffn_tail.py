#!/usr/bin/env python3
"""Two-arm bitwise gate for the fused FFN tail (`ffn_tail_native`).

Runs the same prefill with the tail pack off and on **in one process**, and compares the logits bit
for bit. Both arms re-trace the graph, so the second arm never reuses the first arm's programs.

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/check_ffn_tail.py \
    --ckpt <gguf> --prompt 128 --context 512
"""
from __future__ import annotations

import argparse, hashlib, pathlib, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402

thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402

RC.install()
import numpy as np  # noqa: E402
from tinygrad import Device, Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.llm.tokenizer import SimpleTokenizer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough "
        "for ordinary readers, and the resulting spread of literacy reshaped religion, "
        "science, and politics across Europe. ") * 8

TAKEN = [0, 0]


def arm(on: bool) -> None:
  NL.FFN_TAIL_NATIVE = on
  M.FFN_TAIL_ACTIVATION = NL.ffn_gateup_activation if on else None


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", required=True)
  ap.add_argument("--prompt", type=int, default=128)
  ap.add_argument("--context", type=int, default=512)
  ap.add_argument("--reps", type=int, default=2)
  ap.add_argument("--arm", choices=("both", "on", "off"), default="both")
  args = ap.parse_args()

  kv, _ = gguf_parse(args.ckpt)
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT)[:args.prompt]
  except Exception:
    vocab = int(kv.get(f"{kv['general.architecture']}.vocab_size") or 32000)
    ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(args.prompt - 1)]
  model, _ = Transformer.from_gguf(args.ckpt, max_context=args.context)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)

  # Count takeovers without changing the arithmetic: wrap the installed hook.
  real = NL.ffn_gateup_activation

  def counted(linear, x, half=0):
    out = real(linear, x, half)
    if out is not None:
      TAKEN[1] += 1
    return out

  M.FFN_TAIL_ACTIVATION = counted

  pt = Tensor(ids, dtype="int32").reshape(1, len(ids))
  tp = Tensor([0.0])
  vs = UOp.variable("start_pos", 0, args.context - 1)
  hashes: dict[str, list[str]] = {False: [], True: []}
  times: dict[str, list[float]] = {False: [], True: []}
  logits: dict[str, np.ndarray] = {}
  arms = {"both": (False, True), "on": (True,), "off": (False,)}[args.arm]
  import numpy as _np
  dbg = {"done": set()}
  _real = NL.ffn_gateup_activation

  def checked(linear, x, half=0):
    out = _real(linear, x, half)
    if out is None or (half, out.shape[-1]) in dbg["done"]:
      return out
    dbg["done"].add((half, out.shape[-1]))
    g = _np.asarray(out.numpy(), dtype=_np.float32).reshape(-1, half)
    print(f"  [dbg] half {half} act min {g.min():.4f} max {g.max():.4f} mean {g.mean():.6f}", flush=True)
    return out

  for _ in range(args.reps):
    for on in arms:
      arm(on)
      NL.ffn_gateup_activation = checked if on else real
      M.FFN_TAIL_ACTIVATION = counted if on else None
      TAKEN[1] = 0
      t0 = time.perf_counter()
      out = model.logits(pt, vs.bind(0)).realize()
      times[on].append((time.perf_counter() - t0) * 1e3)
      logits[on] = np.asarray(out.numpy(), dtype=np.float32).reshape(-1)
      hashes[on].append(hashlib.sha256(logits[on].tobytes()).hexdigest()[:16])
      print(f"  tail={on}  prefill {times[on][-1]:8.2f} ms  logits {hashes[on][-1]}  takeovers {TAKEN[1]}",
            flush=True)
  same = hashes[False] == hashes[True]
  n_diff = int((logits[False] != logits[True]).sum())
  print(f"\nbitwise {same}  n_differ {n_diff} / {logits[False].size}")
  if not same:
    d = np.abs(logits[False] - logits[True])
    print(f"max |diff| {d.max():.3e}  mean {d.mean():.3e}  argmax {logits[False].argmax()} / {logits[True].argmax()}")
  print(f"prefill off {min(times[False]):.2f} ms  on {min(times[True]):.2f} ms  "
        f"delta {min(times[True]) - min(times[False]):+.2f} ms")
  return 0 if same else 1


if __name__ == "__main__":
  raise SystemExit(main())
