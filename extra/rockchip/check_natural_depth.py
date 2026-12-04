#!/usr/bin/env python3
"""Qualify natural K depths 896 and 1280: the padded and natural INT8 recipes must be bit-for-bit equal.

`_int8_padded_depth` rounds a non-qualified depth up to a 512 multiple, so a 896-wide Linear reads
1024 columns of weight bytes (14% of them zero) on a DRAM-bound decode step. `896` and `1280` are the
depths DeepSeekOCR's experts and Qwen2-0.5B's hidden width actually use, and the reference recipe runs
both without padding (`EXPERT_DEPTHS` in its `rockchip_int8.py`).

Bitwise is the right gate here, not a tolerance: the padded recipe sums the same 28 (or 40) real
32-wide tiles and then 4 (or 8) tiles whose weight codes and activation codes are all zero, so the
int32 accumulator cannot differ. A tolerance test would hide exactly the failure this checks for
(a stride/register field that reads the pad as data).

  python extra/rockchip/check_natural_depth.py
"""
from __future__ import annotations

import ctypes, pathlib, sys

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.helpers import round_up  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402
from tinygrad.runtime.ops_rockchip import Device, int8_task_plan_multi  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

# (label, m, n, k) - every pair the two models need: Qwen2-0.5B's hidden 896 at m=1 and 1280 at m>1.
SHAPES = (("qwen2 attn/ffn 896x896", 1, 896, 896),
          ("qwen2 gate/up 1792x896", 1, 1792, 896),
          ("dsocr down 1280x896 m=6", 6, 1280, 896),
          ("dsocr gate/up 896x1280", 1, 896, 1280))


def quant_rows(x: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
  """Per-row symmetric int8, the same rule as npu_linear.quantize_rows."""
  scale = np.maximum(np.abs(x).max(axis=-1, keepdims=True) / 127.0, 1e-8).astype(np.float32)
  codes = np.clip(np.rint(x / scale), -127, 127).astype(np.int8)
  return codes, scale.reshape(-1)


def run(dev: Device, w: np.ndarray, x: np.ndarray, m: int, k: int, pad: int, slot: int):
  """One (m,n) INT8 matmul at physical depth `pad`; returns (int32 planes, weight scales)."""
  n = w.shape[0]
  codes, wsc = NL.pack_weight_int8(Tensor(w).pad((0, pad - k)) if pad > k else Tensor(w), "ROCKCHIP")
  codes, wsc = codes.realize(), wsc.realize()
  dev.sync(codes.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  q, xs = quant_rows(x)
  payload = NL._payload_buffer(dev, m, pad)
  header = round_up(m * 4, 64)
  ctypes.memmove(payload.addr, xs.astype(np.float32).tobytes(), m * 4)
  ctypes.memset(payload.addr + header, 0, m * pad)
  for r in range(m):
    ctypes.memmove(payload.addr + header + r * pad, q[r].tobytes(), k)
  dev.sync(payload, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  planes = NL._plane_buffer(dev, m, n, 1, slot)
  cmd, task, tasks, core_mask, subcores, parts = int8_task_plan_multi(
    dev, ((m, n, pad, payload.dma + header, codes.uop.buffer._buf.dma, planes.dma),))
  rk.DRM_IOCTL_RKNPU_SUBMIT(dev.fd, flags=rk.RKNPU_JOB_PC | rk.RKNPU_JOB_BLOCK | rk.RKNPU_JOB_PINGPONG,
    timeout=6000, task_start=0, task_number=tasks, task_counter=0, priority=0,
    task_obj_addr=task.meta.obj_addr, iommu_domain_id=dev.domain, task_base_addr=0,
    hw_elapse_time=0, core_mask=core_mask, fence_fd=-1,
    subcore_task=(rk.struct_rknpu_subcore_task * 5)(*[rk.struct_rknpu_subcore_task(*s) for s in subcores]))
  dev.sync(planes, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
  raw = np.frombuffer(bytes((ctypes.c_ubyte * (m * n * 4)).from_address(planes.addr)),
                      dtype=np.int32).reshape(-1).copy()
  # `int8_task_plan_multi` lays each column part out as an (m rows x part width) block, so a
  # multi-part m>1 result is part-major, not row-major: `run.py`'s sharded dequantise reads the same
  # layout as `(dst_col)*m`. Reassemble with the parts the chain reported.
  dense = np.empty((m, n), dtype=np.int32)
  for off, w in parts[0]:
    dense[:, off:off + w] = raw[off * m:off * m + m * w].reshape(m, w)
  return dense, raw, wsc.numpy(), xs


def main() -> int:
  dev = Device["ROCKCHIP"]
  rng = np.random.default_rng(11)
  ok = True
  for label, m, n, k in SHAPES:
    pad = round_up(k, 512)
    w = (rng.standard_normal((n, k)) * 0.05).astype(np.float32)
    x = (rng.standard_normal((m, k)) * 0.6).astype(np.float32)
    nat, nat_raw, nat_wsc, xs = run(dev, w, x, m, k, k, slot=0)
    ctl, ctl_raw, ctl_wsc, _ = run(dev, w, x, m, k, pad, slot=1)
    same_codes = np.array_equal(nat_raw, ctl_raw)
    same_scales = np.array_equal(nat_wsc, ctl_wsc)
    # the honest reference: dequantised float64 product, so the check covers the whole recipe
    w64 = w.astype(np.float64)
    want = x.astype(np.float64) @ w64.T
    val = nat.astype(np.float64) * xs[:, None] * nat_wsc[None, :]
    err = float(np.abs(val - want).max() / max(np.abs(want).max(), 1e-9))
    good = same_codes and same_scales and err < 2e-2
    ok &= good
    print(f"  {label:26s} m={m} n={n:4d} k={k:4d} (pad {pad:4d}): "
          f"planes bitwise {'EQUAL' if same_codes else 'DIFFER'}, "
          f"scales {'equal' if same_scales else 'DIFFER'}, float64 rel {err:.3e}  "
          f"{'OK' if good else 'FAIL'}")
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
