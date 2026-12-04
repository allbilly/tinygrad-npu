#!/usr/bin/env python3
"""Is the fused FFN tail reading the same planes as the fused Linear's own dequantise?

Builds the real packed gate/up of one gemma4 block, runs both paths on the same synthetic
activation, and compares `gelu(fp32 gate) * fp32 up` (from the existing dequantise) against the
fused tail's output. A mismatch here is an input/layout bug; the kernel's own arithmetic is
already checked against numpy in `test_ffn_tail.py`.

  DEV=CPU HALF=1 PARALLEL=0 .venv/bin/python extra/rockchip/probe_ffn_tail_block.py --ckpt <gguf>
"""
from __future__ import annotations

import argparse, pathlib, sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402

thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402

RC.install()
import numpy as np  # noqa: E402
from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402


def gelu_ref(g: np.ndarray, u: np.ndarray) -> np.ndarray:
  z = (g + np.float32(0.044714998453855515) * g * g * g) * np.float32(-2.302208185195923)
  return (u * (g / (np.float32(1.0) + np.exp2(z).astype(np.float32)))).astype(np.float32)


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", required=True)
  ap.add_argument("--rows", type=int, default=128)
  args = ap.parse_args()
  NL.FFN_TAIL_NATIVE = True
  model, _ = Transformer.from_gguf(args.ckpt, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)

  picks, wide = [], []
  def walk(node, seen):
    if id(node) in seen: return
    seen.add(id(node))
    for v in vars(node).values():
      if isinstance(v, list):
        for item in v:
          if hasattr(item, "__dict__") and not isinstance(item, Tensor): walk(item, seen)
      elif hasattr(v, "__dict__") and not isinstance(v, Tensor) and not isinstance(v, NL.NPULinear): walk(v, seen)
    if isinstance(node, NL.NPULinear) and getattr(node, "columns", 0) == 2 * getattr(node, "tile", 0) // 2 * 1 and hasattr(node, "_gateup_width"):
      picks.append(node)
  # walk picks up the blocks; fetch their ffn_gateup directly
  blocks = []
  def walk_blocks(node, seen):
    if id(node) in seen: return
    seen.add(id(node))
    if hasattr(node, "ffn_gateup"): blocks.append(node)
    for v in vars(node).values():
      if isinstance(v, list):
        for item in v:
          if hasattr(item, "__dict__") and not isinstance(item, Tensor): walk_blocks(item, seen)
      elif hasattr(v, "__dict__") and not isinstance(v, Tensor): walk_blocks(v, seen)
  walk_blocks(model, set())
  print(f"blocks with ffn_gateup: {len(blocks)}")
  narrow = [b for b in blocks if b.ffn_gateup.columns == 12288]
  wideb = [b for b in blocks if b.ffn_gateup.columns == 24576]
  print(f"  one-call blocks {len(narrow)}, tiled blocks {len(wideb)}")

  rng = np.random.default_rng(0)
  for tag, block in (("narrow", narrow[0] if narrow else None), ("wide", wideb[0] if wideb else None)):
    if block is None:
      continue
    lin = block.ffn_gateup
    half = block._gateup_width
    rows = args.rows
    x = ((rng.random((rows, lin.depth)) - 0.5) * 2).astype(np.float32)
    xt = Tensor(x, device="CPU", dtype=dtypes.float).contiguous().realize()
    # control: the fused call's own dequantise, one call per packed tile
    ents = sorted((e for e in lin.packed if e[2] == 0), key=lambda e: e[1])
    parts = []
    for e in ents:
      w = 2 * half if len(ents) == 1 else half
      parts.append(np.asarray(NL.packed_matmul_int8_fused(xt, e[3], e[4], w, lin.device, rows).numpy(),
                             dtype=np.float32).reshape(rows, w))
    ref = np.concatenate(parts, axis=1) if len(parts) > 1 else parts[0]
    want = gelu_ref(ref[:, :half], ref[:, half:])
    # the tail
    got = NL.ffn_gateup_activation(lin, xt, half)
    if got is None:
      print(f"  {tag}: tail returned None")
      continue
    g = np.asarray(got.numpy(), dtype=np.float32).reshape(rows, half)
    import ctypes
    plans = []
    first = [e for e in ents][0]
    _ = NL.packed_matmul_int8_fused(xt, first[3], first[4], 2 * half if len(ents) == 1 else half,
                                    lin.device, rows, raw_out=True, plan_out=plans)
    if plans:
      a_seen = np.ctypeslib.as_array((ctypes.c_float * rows).from_address(plans[0].payload.addr)).copy()
      # Dequantise the plan's own planes in numpy and compare to the control's fp32 output: this
      # separates "the plane view is wrong" from "the weight scale view is wrong".
      w0 = 2 * half if len(ents) == 1 else half
      pw = plans[0].key.parts[0][1]
      flat = np.ctypeslib.as_array((ctypes.c_int32 * (rows * w0)).from_address(plans[0].out.addr)).copy()
      plane = flat.reshape(w0 // pw, rows, pw).transpose(1, 0, 2).reshape(rows, w0).astype(np.float32)
      wv = first[4].numpy().astype(np.float32)[:w0]
      np_ref = (plane * a_seen[:, None]) * wv[None, :]
      dd = np.abs(np_ref - ref[:, :w0])
      print(f"    planes: numpy-dequant vs control max |diff| {dd.max():.3e} "
            f"(ref mean {ref[:, :w0].mean():.6f}, np mean {np_ref.mean():.6f})")
      k = plans[0].key
      print(f"    key m={k.m} n={k.n} parts={k.parts} m_rows={k.m_rows} slots={k.plane_slots} "
            f"tasks={k.tasks} subcores={k.subcores}")
    d = np.abs(g - want)
    print(f"  {tag}: half {half} ref mean {want.mean():.6f} got mean {g.mean():.6f} "
          f"max |diff| {d.max():.3e} max rel {(d / np.maximum(np.abs(want), 1e-6)).max():.3e}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
