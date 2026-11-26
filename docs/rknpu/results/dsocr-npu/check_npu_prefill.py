#!/usr/bin/env python3
"""Gate the NPU prefill expert plan: 64 experts, per-expert `m` chosen at runtime, one submit.

Real DeepSeekOCR weights (gate/up 896x1280 and down 1280x896), a random routing with the same shape as
a 128-token prefill (768 pairs over 64 experts), compared against float64 `x[row] @ W_e.T`.

The plan copies a per-`m` register template into each expert's command slot at runtime, then patches
lhs/rhs/dst, so the only thing under test is that mechanism plus the quantise/dequantise pair.

  DEV=CPU python docs/rknpu/results/dsocr-npu/check_npu_prefill.py
"""
from __future__ import annotations

import ctypes, pathlib, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401
import thread_split; thread_split.install()

from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402
from tinygrad.runtime.ops_rockchip import Device  # noqa: E402
import npu_linear as NL  # noqa: E402
from npu_experts_prefill import NpuPrefillPlan  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"


def pack_stack(w: np.ndarray) -> tuple[Tensor, Tensor]:
  ne, n, k = w.shape
  flat = w.reshape(ne * n, k).astype(np.float32)
  return NL.pack_weight_int8(Tensor(flat), "ROCKCHIP")


def main() -> int:
  dev = Device["ROCKCHIP"]
  model, _ = Transformer.from_gguf(CK, max_context=64)
  blk = model.blk[1]
  rng = np.random.default_rng(11)
  ok = True
  shapes = (("ffn_gate_exps", 8), ("ffn_gate_exps", 128), ("ffn_down_exps", 128))
  # One plan instance per process: a second plan's submit is refused (status=30) even when all of its
  # buffers are allocated before the first submit, so each shape is gated in its own process.
  pick = int(sys.argv[1]) if len(sys.argv) > 1 else None
  for index, (name, tokens) in enumerate(shapes):
    if pick is not None and index != pick: continue
    ew = getattr(blk, name)
    w = ew.weight.numpy().astype(np.float32)
    ne, n, k = w.shape
    codes, scales = pack_stack(w)
    codes, scales = codes.realize(), scales.realize()
    dev.sync(codes.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)
    rows = 1 if name == "ffn_gate_exps" else 6
    pairs = tokens * 6
    plan = NpuPrefillPlan(n, k, (codes, scales), dev, tokens)
    sel = rng.integers(0, ne, size=pairs).astype(np.int32)
    counts = np.bincount(sel, minlength=ne).astype(np.int32)
    slots = np.argsort(sel, kind="stable").astype(np.int32)
    rowmap = (np.arange(pairs) // 6 if rows == 1 else np.arange(pairs)).astype(np.int32)
    x_np = (rng.standard_normal((tokens * rows, k)) * 0.6).astype(np.float32)
    x = Tensor(x_np).to("ROCKCHIP").realize()
    rm_t = Tensor(rowmap).to("ROCKCHIP").realize()
    sl_t = Tensor(slots).to("ROCKCHIP").realize()
    co_t = Tensor(counts).to("ROCKCHIP").realize()
    out = Tensor(np.zeros(pairs * n, np.float32)).to("ROCKCHIP").realize()
    for t in (x, rm_t, sl_t, co_t, out): dev.sync(t.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)
    plan.call(x, rm_t, sl_t, co_t, out)
    got = out.numpy().reshape(pairs, n)
    w64 = w.astype(np.float64)
    worst = 0.0
    for p in range(pairs):
      row = rowmap[p]
      ref = x_np[row].astype(np.float64) @ w64[sel[p]].T
      worst = max(worst, float(np.abs(got[p] - ref).max() / max(np.abs(ref).max(), 1e-9)))
    ts = []
    for _ in range(10):
      t0 = time.perf_counter(); plan.call(x, rm_t, sl_t, co_t, out); ts.append((time.perf_counter() - t0) * 1e3)
    med = sorted(ts)[5]
    # The NPU body quantises weights per row (what `pack_weight_int8` produces), which is coarser than
    # the CPU path's Q8_0 per-32-block scales. On the down matrix that arithmetic's own error against
    # float64 is median 1.14e-2, max 3.67e-2 (measured with numpy on the same weights), so the bound is
    # the arithmetic, not a mechanism tolerance.
    good = worst < (3e-2 if name == "ffn_gate_exps" else 5e-2)
    ok &= good
    print(f"  {name:14s} tokens={tokens:3d} rows={rows} pairs={pairs:3d}: worst rel {worst:.3e}  "
          f"{med:6.2f} ms/call  {'OK' if good else 'FAIL'}", flush=True)
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
