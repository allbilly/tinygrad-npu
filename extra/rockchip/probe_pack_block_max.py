#!/usr/bin/env python3
"""Which arm is right on the six rows: recompute one block's activation max from the planes.

The pack arm and the shipped arm disagree on the activation scale for a handful of rows (group 0:
{16,17,93,98}, group 1: {16,17,47,86}), and the in-path gate is bitwise, so the disagreement is in
the model's data path. This dumps, for the first packed block of one prefill, the gate/up planes, the
per-row input scales, the per-column weight scales and the pack's own row scales; then it recomputes
`max |up*gelu(gate)|` per row in numpy over the same window and says which arm's scales it matches.

  DEV=CPU .venv/bin/python extra/rockchip/probe_pack_block_max.py dump /tmp/opencode/block.npz
  .venv/bin/python extra/rockchip/probe_pack_block_max.py check /tmp/opencode/block.npz /tmp/opencode/pay-off2.json
"""
from __future__ import annotations

import ctypes
import json
import pathlib
import sys

import numpy as np

sys.path.insert(0, "/home/orangepi/pr/tinygrad/extra/rockchip")


def dump(out_path: str) -> int:
  import decode_measure  # noqa: F401
  import thread_split
  thread_split.install()
  from kernels.npu import npu_linear as NL
  from tinygrad import Tensor
  from tinygrad.llm.gguf import gguf_parse
  from tinygrad.llm.model import Transformer
  from tinygrad.llm.tokenizer import SimpleTokenizer
  from tinygrad.uop.ops import UOp

  NL.FFN_PACK_NATIVE = True
  # Capture the plane addresses when the Pack is built: the fused plans pool their allocations, so a
  # post-run `plan.out.addr` is not necessarily the buffer that was written (M576).
  from kernels.cpu import ffn_pack_native as FP
  recorded: list[tuple] = []
  _orig_pack_init = FP.Pack.__init__
  def _pack_init(self, *a, **kw):
    _orig_pack_init(self, *a, **kw)
    # Keep the Pack itself: `gate_w.numpy()` raises during capture, but the tensors are alive and
    # readable after the prefill, unlike the pooled plane buffers.
    recorded.append(self)
  FP.Pack.__init__ = _pack_init
  CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
  TEXT = ("The history of the printing press begins with movable type in East Asia. "
          "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")
  kv, _ = gguf_parse(CK)
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
  except Exception:
    vocab = len(kv["tokenizer.ggml.tokens"])
    ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(CK, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
  prompt = Tensor(ids, dtype="int32").reshape(1, -1)
  for _ in range(2):
    model(prompt, (var.bind(0),), tp).realize()
  model(prompt, (var.bind(0),), tp).realize()

  # The first packed plan: its payload scales, and the plane/scales addresses the Pack itself kept at
  # build time. Reading `plan.out.addr` after the prefill returned 1.57 M zero int32s - the fused
  # plans pool their allocations (M576).
  packed = [p for p in NL._FUSED_PLANS.values()
            if getattr(p, "key", None) is not None and p.key.pack is not None]
  plan = packed[0]
  k = plan.key
  rows, dep, k0 = (k.m_rows or k.m), k.k, k.k_offset
  scales_pack = np.frombuffer(bytes((ctypes.c_ubyte * (rows * 4)).from_address(plan.payload.addr)),
                              dtype=np.float32).copy()
  if not recorded:
    raise SystemExit("no Pack was built: FFN_PACK_NATIVE did not reach ffn_gateup_activation")
  pk = recorded[0]
  gate_addr, up_addr, a_gate, a_up = pk.gate_plane_addr, pk.up_plane_addr, pk.a_gate, pk.a_up
  plane_rows, half, pw, blocked, separate = pk.rows, pk.half, pk.pw, pk.blocked, pk.separate
  gw = pk.gate_w.numpy().copy()
  uw = pk.up_w.numpy().copy()
  n = 2 * half
  plane_ints = np.frombuffer(bytes((ctypes.c_ubyte * (n * plane_rows * 4)).from_address(gate_addr)),
                             dtype=np.int32).copy()
  gs = np.frombuffer(bytes((ctypes.c_ubyte * (plane_rows * 4)).from_address(a_gate)),
                     dtype=np.float32).copy()
  codes = np.frombuffer(bytes((ctypes.c_ubyte * (rows * dep)).from_address(plan.payload.addr + k.header)),
                        dtype=np.int8).reshape(rows, dep).copy()
  np.savez(out_path, plane=plane_ints, gs=gs, gw=gw, uw=uw, pack_scales=scales_pack, codes=codes,
           meta=np.array([rows, dep, k0, half, pw, int(blocked), int(separate), n, plane_rows], dtype=np.int64))
  print(f"dumped block: rows {rows} dep {dep} k0 {k0} half {half} pw {pw} blocked {blocked} "
        f"separate {separate} plane_n {n}; pack scales[16:18] {scales_pack[16:18]}")
  return 0


def check(npz_path: str, payloads: str) -> int:
  z = np.load(npz_path)
  rows, dep, k0, half, pw, blocked, separate, n, plane_rows = [int(x) for x in z["meta"]]
  plane = z["plane"]
  gs = z["gs"]
  gw = z["gw"]
  uw = z["uw"]
  pack_scales = z["pack_scales"]
  gates, ups = {}, {}
  # Weight scales are not dumped; the activation magnitude is dominated by the plane and gs, so the
  # comparison uses `(raw * gs)` and is valid for locating *which arm is off*, not for bitwise.
  def at(row, col):
    part, inner = divmod(col, pw)
    base = part * pw * plane_rows
    return base + (inner // 4) * plane_rows * 4 + row * 4 + (inner % 4)
  g = np.zeros((rows, dep), dtype=np.float64)
  u = np.zeros((rows, dep), dtype=np.float64)
  for row in range(rows):
    for c in range(dep):
      g[row, c] = plane[at(row, k0 + c)] * gs[row] * gw[k0 + c]
      ucol = 0 if separate else half
      u[row, c] = plane[at(row, k0 + c + ucol)] * gs[row] * uw[k0 + c + ucol]
  zz = (g + 0.044714998453855515 * g ** 3) * -2.302208185195923
  act = u * (g / (1.0 + np.exp2(zz)))
  mx = np.abs(act).max(axis=1) / 127.0
  off = json.load(open(payloads))
  key5 = None
  for r in off:
    if r["key"][0] == rows and r["key"][2] == dep and r["key"][3] == k0:
      key5 = r
      break
  shipped = np.array(key5["scales"], dtype=np.float64) if key5 else None
  print(f"rows {rows} dep {dep} k0 {k0}")
  worst = []
  for row in range(rows):
    d_pack = abs(pack_scales[row] - mx[row]) / max(mx[row], 1e-30)
    d_ship = abs(shipped[row] - mx[row]) / max(mx[row], 1e-30) if shipped is not None else float("nan")
    if d_pack > 1e-3 or (shipped is not None and d_ship > 1e-3):
      worst.append((row, float(mx[row]), float(pack_scales[row]), float(shipped[row]) if shipped is not None else None,
                    float(d_pack), float(d_ship)))
  print(f"{'row':>4} {'numpy max/127':>14} {'pack':>12} {'shipped':>12} {'d_pack':>8} {'d_ship':>8}")
  for row, m, p, s, dp, ds in worst[:12]:
    print(f"{row:4d} {m:14.6g} {p:12.6g} {s if s is not None else float('nan'):12.6g} {dp:8.4%} {ds:8.4%}")
  print(f"rows where numpy matches the pack within 0.1%: "
        f"{sum(1 for r in range(rows) if abs(pack_scales[r] - mx[r]) / max(mx[r], 1e-30) <= 1e-3)}/{rows}")
  if shipped is not None:
    print(f"rows where numpy matches the shipped path within 0.1%: "
          f"{sum(1 for r in range(rows) if abs(shipped[r] - mx[r]) / max(mx[r], 1e-30) <= 1e-3)}/{rows}")
  return 0


if __name__ == "__main__":
  raise SystemExit(dump(sys.argv[2]) if sys.argv[1] == "dump" else check(sys.argv[2], sys.argv[3]))
