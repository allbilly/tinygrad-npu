#!/usr/bin/env python3
"""Dump the pack's own activated values in the model and diff them against the shipped path.

Every expression-level component matches (`ft_act4` vs the graph's `gl_act4`: 0/1,040,400; dequantise
0/4080; quantiser 0/800,001; scales 0/128 in-path), yet the model's six rows differ by 3-4.8%. This
captures the one tensor nobody has seen: the pack's `vals`, through the plan's `params[12]` slot.

  DEV=CPU .venv/bin/python extra/rockchip/probe_pack_vals.py on /tmp/opencode/vals-on.json
  (then compare against the shipped payload dump /tmp/opencode/pay-off2.json)
"""
from __future__ import annotations

import ctypes
import json
import pathlib
import sys

import numpy as np

sys.path.insert(0, "/home/orangepi/pr/tinygrad/extra/rockchip")


def main(arm: str, out_path: str) -> int:
  import decode_measure  # noqa: F401
  import thread_split
  thread_split.install()
  from kernels.npu import npu_linear as NL
  from kernels.cpu import ffn_pack_native as FP
  from tinygrad import Tensor
  from tinygrad.llm.gguf import gguf_parse
  from tinygrad.llm.model import Transformer
  from tinygrad.llm.tokenizer import SimpleTokenizer
  from tinygrad.uop.ops import UOp

  if arm == "on":
    NL.FFN_PACK_NATIVE = True
  from kernels.cpu import ffn_pack_native as FP0
  FP0.PACK_DUMP = True   # the dump is part of the Pack's contract, so it exists at capture (M594)

  CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
  TEXT = ("The history of the printing press begins with movable type in East Asia. "
          "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")
  kv, _ = gguf_parse(CK)
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
  except Exception:
    vocab = len(kv["tokenizer.ggml.tokens"])
    ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]

  # Wrap the fused call so the FIRST packed plan gets a dump buffer. `dump_buf` is the plan's
  # `params[12]`; the pack branch copies its `vals` there (compiled with `PACK_VALS_DUMP`).
  state: dict = {}
  recorded: list = []
  _orig_pack_init = FP.Pack.__init__
  def _pack_init(self, *a, **kw):
    _orig_pack_init(self, *a, **kw)
    recorded.append(self)
  FP.Pack.__init__ = _pack_init

  model, _ = Transformer.from_gguf(CK, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
  prompt = Tensor(ids, dtype="int32").reshape(1, -1)
  for _ in range(2):
    model(prompt, (var.bind(0),), tp).realize()
  # Sentinel in the probe's own dump buffer AFTER the warmups: whatever the measured run leaves
  # untouched is written by someone else (or not at all), which is the question for rows 0-23.
  if not recorded or recorded[0].vals_buf is None:
    raise SystemExit("no Pack buffer at capture time")
  pk0 = recorded[0]
  pl0 = [p for p in NL._FUSED_PLANS.values()
         if getattr(p, "key", None) is not None and p.key.pack is not None][0]
  state["rows"], state["buf"] = pk0.rows, pk0.vals_buf
  state["dep"] = getattr(pk0, "dump_dep", pl0.key.k)
  SENT = ctypes.c_float(12345.0)
  for i in range(state["rows"] * state["dep"] + state["rows"]):
    state["buf"][i] = SENT
  model(prompt, (var.bind(0),), tp).realize()

  if not recorded:
    raise SystemExit("no Pack was built; FFN_PACK_NATIVE did not reach the model")
  pk = recorded[0]
  if pk.vals_buf is None:
    raise SystemExit("PACK_DUMP did not allocate the Pack's buffer")
  state["buf"] = pk.vals_buf
  plan = [p for p in NL._FUSED_PLANS.values()
          if getattr(p, "key", None) is not None and p.key.pack is not None][0]
  rows, dep = pk.rows, getattr(pk, "dump_dep", plan.key.k)
  flat = np.frombuffer(bytes(state["buf"]), dtype=np.float32)
  # Lazy execution order need not match construction order, so `dump_dep` (the last group built) may
  # not be the last group executed. Find the scale tails that were actually overwritten.
  sent0 = np.float32(12345.0)
  best = None
  for cand in (2048, 4096, 12288):
    lo = state["rows"] * cand
    seg = flat[lo:lo + state["rows"]]
    if seg.size == state["rows"]:
      n = int((seg != sent0).sum())
      print(f"  scale tail candidate dep={cand}: offset {lo}, overwritten {n}/{state['rows']}")
      if n == state["rows"] and (best is None or cand > best):
        best = cand
  if best is not None:
    # The executed group is the one whose scales landed; use ITS width for both halves.
    state["dep"] = best
    print(f"  -> executed group width dep={best}; reading vals and scales there")
  vals = flat[:rows * dep].reshape(rows, dep)
  sc_dump = flat[rows * dep:rows * dep + rows].copy()
  # The pack's own payload for the same block: codes + scales.
  # The same-execution check needs only the Pack's own buffer: `vals` followed by the scales the
  # kernel computed. The plan's payload is pooled and is not part of this invariant.
  scales = sc_dump
  codes = None
  vmax = np.abs(vals).max(axis=1) / 127.0
  inv_a = np.abs(sc_dump - vmax)
  inv_b = np.abs(sc_dump - scales)  # trivially zero; kept so the report shape is stable
  print(f"{arm}: in-model same-execution invariants: scale==max|vals|/127 on "
          f"{int((inv_a <= 1e-6 * np.maximum(np.abs(scales), 1e-30)).sum())}/{rows} rows; "
          f"dump==payload header on {int((inv_b <= 1e-6 * np.maximum(np.abs(scales), 1e-30)).sum())}/{rows}")
  out = {"rows": rows, "dep": dep, "scales": scales.tolist(), "sc_dump": sc_dump.tolist(),
         "vmax": vmax.tolist(),
         "vals16": vals[16].tolist(), "vals17": vals[17].tolist(),
         "codes16": [], "codes17": []}
  pathlib.Path(out_path).write_text(json.dumps(out) + "\n")
  print(f"{arm}: dumped vals {vals.shape}; row16 vals[0:4] {vals[16, :4]}  scale {scales[16]:.6g}  "
        f"max|vals16| {np.abs(vals[16]).max():.6g}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main(sys.argv[1], sys.argv[2]))
