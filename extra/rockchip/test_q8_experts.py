#!/usr/bin/env python3
"""Host gate for the packed Q8 expert body: vector maximum, quantisation, and dot order.

Compiles the production source for the two DeepSeekOCR decode shapes plus two small shapes through
the serial split fallback, runs it, and compares against a NumPy model of the same Q8_0 arithmetic.

  .venv/bin/python extra/rockchip/test_q8_experts.py
"""
from __future__ import annotations
import ctypes, pathlib, subprocess, sys

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import thread_split
from kernels.npu import q8_experts as Q

HERE = pathlib.Path(__file__).resolve().parent


def reference(x: np.ndarray, packed: np.ndarray, sel: np.ndarray, n: int, k: int, rows: int) -> np.ndarray:
  tokens, blocks = x.shape[0], k // Q.BLOCK
  scales = np.abs(x).max(axis=-1) / 127.0
  scales[scales == 0] = 1
  values = x / scales[..., None]
  codes = np.copysign(np.floor(np.abs(values) + 0.5), values).clip(-127, 127).astype(np.int8)
  wscale = packed[..., :2].copy().view(np.float16)[..., 0]
  wcode = packed[..., 2:].view(np.int8)
  out = np.empty((tokens, 6, n), dtype=np.float32)
  for t in range(tokens):
    for e in range(6):
      row, expert = (0 if rows == 1 else e), sel[t * 6 + e]
      for j in range(n):
        dot = (wcode[expert, j].astype(np.int32) * codes[t, row].reshape(blocks, Q.BLOCK).astype(np.int32)).sum(-1)
        acc = np.float32(0)
        for b in range(blocks):
          acc = np.float32(acc + np.float32(dot[b]) * np.float32(wscale[expert, j, b]))
        out[t, e, j] = acc * np.float32(scales[t, row])
  return out


def run_case(tokens: int, n: int, k: int, rows: int, rng: np.random.Generator) -> None:
  blocks, expert_bytes = k // Q.BLOCK, n * (k // Q.BLOCK) * Q.BYTES
  packed = rng.integers(0, 256, size=(3, n, blocks, Q.BYTES), dtype=np.uint8)
  packed[..., :2] = rng.uniform(-2, 2, size=packed.shape[:-1]).astype(np.float16).view(np.uint8).reshape(*packed.shape[:-1], 2)
  x = rng.uniform(-3, 3, size=(tokens, rows, k)).astype(np.float32)
  if rows == 6: x[0, 2] = 0
  sel = np.tile(np.array([2, 0, 2, 1, 1, 0], dtype=np.int32), tokens)

  source = Q._HELPERS + Q._render(Q._SOURCE, tokens=tokens, rows=rows, n=n, k=k, blocks=blocks, expert_bytes=expert_bytes)
  source = thread_split.split_source(source, "q8_experts", thread_split.THREAD_SPLIT["q8_experts"], 4)
  assert source is not None
  # An empty dispatch table forces the production serial fallback for all four group bodies.
  source += "\n_Alignas(16) unsigned char rk_ent[16] = {0};\n"
  so = HERE / f".q8_experts-{tokens}-{n}-{k}.so"
  try:
    subprocess.run(["clang", "-O2", "-mcpu=cortex-a76", "-ffreestanding", "-fno-math-errno", "-fPIC", "-shared", "-x", "c", "-", "-o", str(so)],
                   input=source.encode(), check=True)
    out = np.full((tokens, 6, n), np.nan, dtype=np.float32)
    args = (ctypes.c_void_p * 4)(*(a.ctypes.data for a in (out, x, packed, sel)))
    ctypes.CDLL(str(so)).q8_experts(args)
  finally:
    so.unlink(missing_ok=True)
  assert np.isfinite(out).all(), "kernel left outputs unwritten"
  want = reference(x, packed, sel, n, k, rows)
  # FMA contraction in the C accumulator moves the last bits; a wrong maximum changes the scale
  # and the codes by far more than this.
  np.testing.assert_allclose(out, want, rtol=1e-3, atol=1e-3, err_msg=f"shape {(tokens, n, k, rows)}")


def main() -> int:
  rng = np.random.default_rng(9712)
  # The two production decode shapes (gate/up and down), then small shapes for edge cases.
  for tokens, n, k, rows in ((1, 896, 1280, 1), (1, 1280, 896, 6), (1, 17, 64, 1), (2, 32, 64, 6)):
    run_case(tokens, n, k, rows, rng)
    print(f"PASS {(tokens, n, k, rows)}")
  return 0


if __name__ == '__main__':
  sys.exit(main())
