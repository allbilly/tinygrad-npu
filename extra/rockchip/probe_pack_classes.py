#!/usr/bin/env python3
"""Class totals of ONE 128-token prefill, from the counters the fused call always keeps.

The site timer (`SITE_TIMING`) inflates the pack arm by ~27 ms, so it cannot price the pack. The
four classes below are accumulated unconditionally inside `rockchip_linear` and are what the
per-layer table's "host" column was derived from:

  quantise   stats[4]  the in-C pack when the FFN pack is on, the input quantise otherwise
  syncs      stats[5]  `sync_mem` TO_DEVICE (payload) + FROM_DEVICE (planes), inside the call
  dequantise stats[6]  the fp32 materialisation of the int32 planes
  submit     stats[0]  the blocking ioctl (device)

One arm per process, chosen by argv, so nothing is toggled mid-capture:

  DEV=CPU .venv/bin/python extra/rockchip/probe_pack_classes.py <gguf> off|on [trials]
"""
from __future__ import annotations

import json, pathlib, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.SITE_TIMING = False     # the counter classes, not the site timer
RC.SITE_SEQUENCE = False
RC.install()

from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")


def main() -> int:
  ckpt, arm = sys.argv[1], sys.argv[2]
  trials = int(sys.argv[3]) if len(sys.argv) > 3 else 3
  if arm not in ("off", "on"):
    raise SystemExit("arm must be off or on")
  if arm == "on":
    NL.FFN_PACK_NATIVE = NL.PACK_BATCH4 = NL.PACK_POOL = True
  kv, _ = gguf_parse(ckpt)
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
  except Exception:
    vocab = len(kv["tokenizer.ggml.tokens"]) if "tokenizer.ggml.tokens" in kv \
      else kv[f"{kv['general.architecture']}.vocab_size"]
    ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(ckpt, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
  prompt = Tensor(ids, dtype="int32").reshape(1, -1)
  hw = NL._device("ROCKCHIP").hw

  for _ in range(2):
    model(prompt, (var.bind(0),), tp).realize()   # capture and compile
  out = []
  for _ in range(trials):
    b = [hw.fused_stats[i] for i in range(8)]
    t0 = time.perf_counter()
    model(prompt, (var.bind(0),), tp).realize()
    wall = (time.perf_counter() - t0) * 1e3
    a = [hw.fused_stats[i] for i in range(8)]
    out.append({"wall_ms": wall, "submit_ms": (a[0]-b[0])/1e6, "calls": a[1]-b[1],
                "quant_ms": (a[4]-b[4])/1e6, "sync_ms": (a[5]-b[5])/1e6,
                "deq_ms": (a[6]-b[6])/1e6, "npu_busy_ms": (a[7]-b[7])/1e6})
  shapes = []
  for (n, k), idx in NL._SHAPE_IDS.items():
    shapes.append({"n": n, "k": k, "hw_ms": hw.fused_stats[16 + idx] / 1e6,
                   "calls": hw.fused_stats[56 + idx]})
  print(json.dumps({
    "arm": arm, "prompt": 128, "trials": out, "shapes": shapes,
    "pack_enabled": NL.FFN_PACK_NATIVE, "pack_kernels": __import__("ffn_pack_native").Pack.emitted,
    "plans": len(NL._FUSED_PLANS),
    "pack_plans": sum(p.key.pack is not None for p in NL._FUSED_PLANS.values()),
  }), flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
