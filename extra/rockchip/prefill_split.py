#!/usr/bin/env python3
"""qwen2-05b prefill and decode, split by the fused Linear's own C counters.

Adapted from `attr_fused_phases.py` (which is pinned to Qwen3.5-4B). One real warm run, no
per-geometry multiplication: the fused C accumulates submit / quantise / dequantise nanoseconds
per call, so the numbers are in-model. Residual = wall - submit - quantise - dequantise - sync,
which is the rest of the forward (CPU attention, norms, swiglu, replay dispatch).

  DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/prefill_split.py \
    --ckpt <gguf> --prompt 128 --gen 8
"""
from __future__ import annotations

import argparse, json, pathlib, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
from tinygrad import Device, Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.llm.tokenizer import SimpleTokenizer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
import numpy as np  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough "
        "for ordinary readers, and the resulting spread of literacy reshaped religion, "
        "science, and politics across Europe. ") * 8


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", required=True)
  ap.add_argument("--prompt", type=int, default=128)
  ap.add_argument("--context", type=int, default=512)
  ap.add_argument("--gen", type=int, default=8)
  ap.add_argument("--prefill-warm", type=int, default=2)
  ap.add_argument("--json-out", default=None)
  args = ap.parse_args()

  kv, _ = gguf_parse(args.ckpt)
  # Some GGUFs (TinyLlama) have no `tokenizer.ggml.pre`; the prompt's content does not matter for
  # per-kernel attribution, only its length, so fall back to synthetic ids like bench_llm does.
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT)[:args.prompt]
  except Exception as e:
    print(f"[tokenizer] {type(e).__name__}: {e}; using synthetic ids", flush=True)
    vocab = int(kv.get(f"{kv['general.architecture']}.vocab_size") or 32000)
    ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(args.prompt - 1)]
  model, _ = Transformer.from_gguf(args.ckpt, max_context=args.context)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  pt = Tensor(ids, dtype="int32").reshape(1, len(ids)); tp = Tensor([0.0])
  vs = UOp.variable("start_pos", 0, args.context - 1)
  hw = Device["ROCKCHIP:0"].hw
  out = model(pt, (vs.bind(0),), tp).realize()
  for _ in range(3):
    out = model(out, (vs.bind(len(ids)),), tp).realize()

  def snap() -> list[int]:
    return [hw.fused_stats[i] for i in range(8)]

  def block(fn) -> dict:
    b = snap(); t0 = time.perf_counter(); fn(); wall = (time.perf_counter() - t0) * 1e3
    d = [x - y for x, y in zip(snap(), b)]
    submit, calls, tasks, quant, sync, deq = d[0] / 1e6, d[1], d[2], d[4] / 1e6, d[5] / 1e6, d[6] / 1e6
    return {"wall_ms": wall, "fused_calls": calls, "fused_tasks": tasks, "submit_ms": submit,
            "quantise_ms": quant, "dequantise_ms": deq, "sync_ms": sync,
            "residual_ms": wall - submit - quant - deq - sync}

  # The first prefill after model load also builds its plans inside the capture, which swamped the
  # 2013 ms "prefill" measured earlier. Warm the prefill path itself, then measure.
  for _ in range(args.prefill_warm):
    model(pt, (vs.bind(0),), tp).realize()
  prefill = block(lambda: model(pt, (vs.bind(0),), tp).realize())

  pos = len(ids)
  slots = {3: "o 2048x2048", 4: "down 2048x4096", 6: "qkv 2560x2048"}
  slot_before = {sl: (hw.fused_stats[16 + sl], hw.fused_stats[40 + sl], hw.fused_stats[56 + sl]) for sl in slots}
  dec = {"wall_ms": 0.0, "fused_calls": 0, "fused_tasks": 0, "submit_ms": 0.0, "quantise_ms": 0.0,
         "dequantise_ms": 0.0, "sync_ms": 0.0, "residual_ms": 0.0}
  for _ in range(args.gen):
    r = block(lambda: model(out, (vs.bind(pos),), tp).realize())
    pos += 1
    for k in dec:
      dec[k] += r[k]
  for k in dec:
    if k not in ("fused_calls", "fused_tasks"):
      dec[k] /= args.gen
    else:
      dec[k] /= args.gen

  print()
  for sl, name in slots.items():
    d16 = hw.fused_stats[16 + sl] - slot_before[sl][0]
    d40 = hw.fused_stats[40 + sl] - slot_before[sl][1]
    d56 = hw.fused_stats[56 + sl] - slot_before[sl][2]
    if d56:
      print(f"  slot{sl} {name:<20} calls/token {d56/args.gen:.1f}  submit us/call {d16/d56/1e3:.1f}  sync us/call {d40/d56/1e3:.1f}")
  rows = [("prefill", prefill), ("decode/token", dec)]
  for label, r in rows:
    print(f"\n=== {label}  wall {r['wall_ms']:.2f} ms  ({r['fused_calls']:.0f} fused calls, {r['fused_tasks']:.0f} tasks)")
    for k in ("submit_ms", "quantise_ms", "dequantise_ms", "sync_ms", "residual_ms"):
      print(f"  {k:<14}{r[k]:>9.2f} ms   {100*r[k]/r['wall_ms']:>5.1f}%")
  if args.json_out:
    pathlib.Path(args.json_out).write_text(json.dumps({"prefill": prefill, "decode_per_token": dec}, indent=1) + "\n")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
