#!/usr/bin/env python3
"""Layout isolation for the patched 6-expert chain: which expert does each plane actually compute?

With every source built at expert 0 (no patch), all six planes must be expert 0's product. If they are
not, the planes/parts/chain ordering is wrong and the patch cannot work; if they are, the failure is in
the patch addend alone. Each plane is matched against all 64 experts' float64 products so the answer is
which expert it is, not merely "wrong".

  python docs/rknpu/results/dsocr-npu/check_chain_layout.py
"""
from __future__ import annotations

import ctypes, pathlib, sys

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.runtime.ops_rockchip import Device, int8_task_plan_multi  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.runtime.ops_rockchip import _int8_padded_depth  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
N, K = 896, 1280


def dequant_expert(data: np.ndarray, expert: int, n: int, k: int) -> np.ndarray:
  blocks, row_bytes = k // 32, (k // 32) * 34
  e = data[expert * n * row_bytes:(expert + 1) * n * row_bytes].reshape(n, blocks, 34)
  scales = e[:, :, 0:2].copy().view(np.float16).astype(np.float32)
  codes = e[:, :, 2:34].view(np.int8).astype(np.float32)
  return (codes * scales).reshape(n, k)


def main() -> int:
  dev = Device["ROCKCHIP"]
  kv, entries = gguf_parse(CK)
  raw = entries["blk.1.ffn_gate_exps.weight"][0].numpy()
  padded = _int8_padded_depth(K)
  expert_bytes = N * padded

  buf = np.zeros((64 * expert_bytes,), dtype=np.uint8)
  wsc = np.zeros((64 * N,), dtype=np.float32)
  floats = {}
  for e in range(64):
    f = dequant_expert(raw, e, N, K)
    codes, scales = NL.pack_weight_int8(Tensor(f).pad((0, padded - K)), "ROCKCHIP")
    buf[e * expert_bytes:(e + 1) * expert_bytes] = codes.numpy().view(np.uint8).reshape(-1)
    wsc[e * N:(e + 1) * N] = scales.numpy()
    floats[e] = f.astype(np.float64)
  W = Tensor(buf, dtype=dtypes.uint8).to("ROCKCHIP").realize()
  dev.sync(W.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  rng = np.random.default_rng(5)
  x = (rng.standard_normal(K) * 0.6).astype(np.float32)
  mx = float(np.abs(x).max()); xs = mx / 127.0 if mx else 1.0
  q = np.clip(np.rint(x / xs), -127, 127).astype(np.int8)

  payload = NL._payload_buffer(dev, 1, padded)
  planes = NL._plane_buffer(dev, 1, N, 6, 0)
  header = 64
  ctypes.memmove(payload.addr, np.array([xs], dtype=np.float32).tobytes(), 4)
  ctypes.memmove(payload.addr + header, q.tobytes(), K)
  ctypes.memset(payload.addr + header + K, 0, padded - K)
  dev.sync(payload, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  base = W.uop.buffer._buf.dma
  srcs = tuple((1, N, padded, payload.dma + header, base, planes.dma + i * N * 4) for i in range(6))
  cmd, task, tasks, core_mask, subcores, parts = int8_task_plan_multi(dev, srcs)

  rk.DRM_IOCTL_RKNPU_SUBMIT(dev.fd, flags=rk.RKNPU_JOB_PC | rk.RKNPU_JOB_BLOCK | rk.RKNPU_JOB_PINGPONG,
    timeout=6000, task_start=0, task_number=tasks, task_counter=0, priority=0,
    task_obj_addr=task.meta.obj_addr, iommu_domain_id=dev.domain, task_base_addr=0,
    hw_elapse_time=0, core_mask=core_mask, fence_fd=-1,
    subcore_task=(rk.struct_rknpu_subcore_task * 5)(*[rk.struct_rknpu_subcore_task(*s) for s in subcores]))
  dev.sync(planes, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
  got = np.frombuffer(bytes((ctypes.c_ubyte * (N * 4 * 6)).from_address(planes.addr)),
                      dtype=np.int32).reshape(6, N)

  # identify every plane against all 64 experts (dequantised with that expert's row scales)
  for i in range(6):
    best, best_err = None, 1e9
    for e in range(64):
      ref = x.astype(np.float64) @ floats[e].T
      val = got[i].astype(np.float64) * xs * wsc[e * N:(e + 1) * N].astype(np.float64)
      err = np.abs(val - ref).max() / max(np.abs(ref).max(), 1e-9)
      if err < best_err: best, best_err = e, err
    print(f"plane {i}: best-matching expert {best:2d} (relative error {best_err:.3e})")
  return 0


if __name__ == "__main__":
  sys.exit(main())
