#!/usr/bin/env python3
"""Six experts in one INT8 submit: geometry, output layout and arithmetic.

Before any C generation, prove the piece that carries the risk: `int8_task_plan_multi` with six sources
(the six experts the captured kernel selected) at the DeepSeekOCR gate/up shape (m=1, n=896, k=1280 ->
padded 1536), one submit, six planes. The reference is float64 `x @ W_e.T` per expert, computed from the
real Q8_0 weights.

This is the same submission the fused C program would make; what the C program adds is the runtime
patch of each task's weight word 34 and the index read, neither of which changes this geometry.

  python docs/rknpu/results/dsocr-npu/check_multi_experts.py
"""
from __future__ import annotations

import ctypes, pathlib, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.runtime.ops_rockchip import (Device, _encode_task_chain, _int8_matmul_body,  # noqa: E402
                                           int8_task_plan_multi)
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.runtime.ops_rockchip import _int8_padded_depth  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
EXPERTS = (7, 56, 1, 20, 34, 59)     # the six the captured r_896 kernel resolved
N, K = 896, 1280


def dequant_expert(data: np.ndarray, expert: int, n: int, k: int) -> np.ndarray:
  blocks = k // 32
  row_bytes = blocks * 34
  e = data[expert * n * row_bytes:(expert + 1) * n * row_bytes].reshape(n, blocks, 34)
  scales = e[:, :, 0:2].copy().view(np.float16).astype(np.float32)
  codes = e[:, :, 2:34].view(np.int8).astype(np.float32)
  return (codes * scales).reshape(n, k)


def quant_row(x: np.ndarray) -> tuple[np.ndarray, float]:
  mx = float(np.abs(x).max())
  s = mx / 127.0 if mx > 0 else 1.0
  q = np.clip(np.rint(x / s), -127, 127).astype(np.int8)
  return q, s


def main() -> int:
  dev = Device["ROCKCHIP"]
  kv, entries = gguf_parse(CK)
  raw = entries["blk.1.ffn_gate_exps.weight"][0].numpy()
  padded = _int8_padded_depth(K)
  tiles, w64 = [], []
  for e in EXPERTS:
    floats = dequant_expert(raw, e, N, K)
    codes, scales = NL.pack_weight_int8(Tensor(floats).pad((0, padded - K)), "ROCKCHIP")
    tiles.append((codes.realize(), scales.realize()))
    w64.append(floats.astype(np.float64))

  rng = np.random.default_rng(5)
  x = (rng.standard_normal(K) * 0.6).astype(np.float32)
  q, xs = quant_row(x)

  # payload: one fp32 scale + `padded` int8 codes, the layout the INT8 body expects
  payload = NL._payload_buffer(dev, 1, padded)
  planes = NL._plane_buffer(dev, 1, N, 6, 0)
  header = 64
  raw_p = (ctypes.c_ubyte * payload.size).from_address(payload.addr)
  ctypes.memmove(payload.addr, np.array([xs], dtype=np.float32).tobytes(), 4)
  ctypes.memmove(payload.addr + header, q.tobytes(), K)
  ctypes.memset(payload.addr + header + K, 0, padded - K)
  _ = raw_p
  dev.sync(payload, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  srcs = tuple((1, N, padded, payload.dma + header, tiles[i][0].uop.buffer._buf.dma,
                planes.dma + i * N * 4) for i in range(len(EXPERTS)))
  cmd, task, tasks, core_mask, subcores, parts = int8_task_plan_multi(dev, srcs)
  print(f"chain: {tasks} tasks, core mask {core_mask}, parts per source {tuple(parts[0])}")

  def submit():
    rk.DRM_IOCTL_RKNPU_SUBMIT(dev.fd, flags=rk.RKNPU_JOB_PC | rk.RKNPU_JOB_BLOCK | rk.RKNPU_JOB_PINGPONG,
      timeout=6000, task_start=0, task_number=tasks, task_counter=0, priority=0,
      task_obj_addr=task.meta.obj_addr, iommu_domain_id=dev.domain, task_base_addr=0,
      hw_elapse_time=0, core_mask=core_mask, fence_fd=-1,
      subcore_task=(rk.struct_rknpu_subcore_task * 5)(*[rk.struct_rknpu_subcore_task(*s) for s in subcores]))

  submit()
  dev.sync(planes, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
  got = np.frombuffer(bytes((ctypes.c_ubyte * (N * 4 * 6)).from_address(planes.addr)), dtype=np.int32).reshape(6, N)

  worst = 0.0
  for i, e in enumerate(EXPERTS):
    ref = x.astype(np.float64) @ w64[i].T
    # the planes are int32: dequantise with the activation scale AND the weight's per-row scale
    wscale = tiles[i][1].numpy().astype(np.float64)
    val = got[i].astype(np.float64) * xs * wscale
    err = np.abs(val - ref).max() / max(np.abs(ref).max(), 1e-9)
    worst = max(worst, err)
    print(f"  expert {e:2d}: relative error {err:.3e}")
  print(f"worst relative error over six experts: {worst:.3e}")

  ts = []
  for _ in range(20):
    t0 = time.perf_counter(); submit(); ts.append((time.perf_counter() - t0) * 1e3)
  print(f"one 6-expert submit: median {np.median(ts):.3f} ms  spread {min(ts):.3f}-{max(ts):.3f}")
  ok = worst < 5e-2
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
