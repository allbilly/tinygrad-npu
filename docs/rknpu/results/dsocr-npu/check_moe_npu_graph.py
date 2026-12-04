#!/usr/bin/env python3
"""Does the NPU expert call re-execute inside a captured function?

The Python `call` runs once and would freeze under a capture, so the plan is also exposed as a PROGRAM
UOp. This gates that: one TinyJit'ed function, two different (activation, permutation) pairs, and each
result must match float64 *for its own* rule experts. A frozen plan returns the first pair's planes for
the second call, which this catches.

  python docs/rknpu/results/dsocr-npu/check_moe_npu_graph.py
"""
from __future__ import annotations

import pathlib, sys

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor, TinyJit, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402
from tinygrad.runtime.ops_rockchip import Device, _int8_padded_depth  # noqa: E402
from kernels.npu import moe_npu  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
N, K = 896, 1280


def dequant_all(data: np.ndarray, n: int, k: int) -> np.ndarray:
  blocks, row_bytes = k // 32, (k // 32) * 34
  e = data[:64 * n * row_bytes].reshape(64, n, blocks, 34)
  scales = e[:, :, :, 0:2].copy().view(np.float16).astype(np.float32)
  codes = e[:, :, :, 2:34].view(np.int8).astype(np.float32)
  return (codes * scales).reshape(64, n, k)


def main() -> int:
  dev = Device["ROCKCHIP"]
  kv, entries = gguf_parse(CK)
  padded = _int8_padded_depth(K)
  raw = entries["blk.1.ffn_gate_exps.weight"][0].numpy()
  floats = dequant_all(raw, N, K)
  stacked = np.concatenate([floats.reshape(64 * N, K),
                            np.zeros((64 * N, padded - K), dtype=np.float32)], axis=1)
  codes_t, scales_t = NL.pack_weight_int8(Tensor(stacked), "ROCKCHIP")
  codes_t, scales_t = codes_t.realize(), scales_t.realize()
  dev.sync(codes_t.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)
  plan = moe_npu.ExpertPlan(N, K, codes_t, scales_t, dev, rows=1)

  rng = np.random.default_rng(21)
  cases = []
  for _ in range(2):
    perm = rng.permutation(64).astype(np.int32)
    x = (rng.standard_normal(K) * 0.6).astype(np.float32)
    rule = [int(np.where(perm == 58 + k)[0][0]) for k in range(6)]
    cases.append((perm, x, rule))
  print(f"case A experts {cases[0][2]}   case B experts {cases[1][2]}")

  xa = Tensor(cases[0][1]).to("ROCKCHIP").realize()
  pa = Tensor(np.array(cases[0][2], dtype=np.float32)).to("ROCKCHIP").realize()
  xb = Tensor(cases[1][1]).to("ROCKCHIP").realize()
  pb = Tensor(np.array(cases[1][2], dtype=np.float32)).to("ROCKCHIP").realize()
  for t in (xa, xb, pa, pb): dev.sync(t.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  # ROCKCHIP has no host mapping for a freshly UOp.alloc'd tensor (`.numpy()` raises "need map"), so the
  # check reads the plan's *planes* buffer, which the C function itself reads and which is host-mapped.
  def planes() -> np.ndarray:
    return np.frombuffer(bytes((ctypes.c_ubyte * (6 * N * 4)).from_address(plan.planes.addr)),
                         dtype=np.int32).reshape(6, N).copy()

  step = TinyJit(lambda x, s: plan.call_graph(x, s))
  step(xa, pa).realize()
  pl_a = planes()
  step(xb, pb).realize()
  pl_b = planes()                            # a frozen plan would leave case A's planes here

  wsc = scales_t.numpy().reshape(64, N)
  worst = 0.0
  for tag, pl, (perm, x, rule) in (("A", pl_a, cases[0]), ("B", pl_b, cases[1])):
    # the activation scale the C wrote into the payload's first float
    s_act = float(np.frombuffer(bytes((ctypes.c_ubyte * 4).from_address(plan.payload.addr)),
                                dtype=np.float32)[0])
    case_worst = 0.0
    for i, e in enumerate(rule):
      ref = x.astype(np.float64) @ floats[e].astype(np.float64).T
      val = pl[i].astype(np.float64) * s_act * wsc[e].astype(np.float64)
      err = np.abs(val - ref).max() / max(np.abs(ref).max(), 1e-9)
      case_worst = max(case_worst, err)
    worst = max(worst, case_worst)
    print(f"  case {tag}: worst over six planes {case_worst:.3e}")
  same = np.array_equal(pl_a, pl_b)
  print(f"case A and case B outputs identical: {same} (must be False)")
  ok = (not same) and worst < 5e-2
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
