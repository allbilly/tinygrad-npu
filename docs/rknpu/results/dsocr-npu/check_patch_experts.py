#!/usr/bin/env python3
"""Prove the runtime weight-address patch: 6 experts selected from a 64-expert packed buffer.

This is the mechanism the fused C program will use, exercised without any C. The chain is built with
all six sources pointing at expert 0's tile inside one 64-expert packed buffer; then word 34 of each of
the 18 task bodies (the weight-address word, verified by diffing bodies) is bumped by
`idx * expert_bytes`; one submit; six planes; compared against float64 `x @ W_e.T` from the real Q8_0
weights.

If this is exact, what the C program adds over it is only (a) reading the six indices on the device and
(b) doing this same store, neither of which changes the addressing.

  python docs/rknpu/results/dsocr-npu/check_patch_experts.py
"""
from __future__ import annotations

import ctypes, pathlib, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.runtime.ops_rockchip import Device, _int8_matmul_body, int8_task_plan_multi  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.runtime.ops_rockchip import _int8_padded_depth  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
EXPERTS = (7, 56, 1, 20, 34, 59)
N, K = 896, 1280
BODY_WORDS = 108
WEIGHT_WORD = 34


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
  expert_bytes = N * padded          # one expert's tile: n rows x padded k int8

  # pack all 64 experts into one contiguous codes buffer + one 64*n scales buffer, the real layout
  buf = np.zeros((64 * expert_bytes,), dtype=np.uint8)
  wsc = np.zeros((64 * N,), dtype=np.float32)
  w64 = {}
  for e in range(64):
    floats = dequant_expert(raw, e, N, K)
    codes, scales = NL.pack_weight_int8(Tensor(floats).pad((0, padded - K)), "ROCKCHIP")
    c = codes.numpy()
    buf[e * expert_bytes:(e + 1) * expert_bytes] = c.view(np.uint8).reshape(-1)
    wsc[e * N:(e + 1) * N] = scales.numpy()
    if e in EXPERTS: w64[e] = floats.astype(np.float64)
  print(f"packed 64 experts: codes {buf.nbytes>>20} MB, scales {wsc.nbytes>>10} KB, "
        f"expert stride {expert_bytes} B")

  from tinygrad import dtypes
  Wbuf = Tensor(buf, dtype=dtypes.uint8).to("ROCKCHIP").realize()
  # host -> device copy: clean the lines before the NPU reads them through DMA
  dev.sync(Wbuf.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)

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

  # all six sources start at expert 0's tile; the patch below selects the real experts
  base = Wbuf.uop.buffer._buf.dma
  srcs = tuple((1, N, padded, payload.dma + header, base, planes.dma + i * N * 4) for i in range(6))
  cmd, task, tasks, core_mask, subcores, parts = int8_task_plan_multi(dev, srcs)
  print(f"chain: {tasks} tasks ({BODY_WORDS} words each), task buffer {task.size} B, "
        f"expected {tasks * BODY_WORDS * 8} B")

  # The bodies live in the command buffer, not the task array, and each occupies
  # round_up(len(body)+4, 2) words. Re-derive them exactly as int8_task_plan_multi does (the chain is
  # core-major: core 0's six sources, then core 1's, ...) so the offsets are the encoder's. These same
  # offsets are what the fused C program will bake as literals.
  bodies = []
  for core in range(3):
    for i in range(len(EXPERTS)):
      off, wpart = parts[i][core]
      bodies.append(_int8_matmul_body(1, wpart, padded, payload.dma + header,
                                      base + off * padded, planes.dma + i * N * 4 + off * 4, wpart))
  offsets, o = [], 0
  for b in bodies:
    offsets.append(o); o += ((len(b) + 4 + 1) // 2) * 2
  print(f"body layout: {len(bodies)} bodies, lengths {sorted({len(b) for b in bodies})}, "
        f"cmd words {o} ({o*8} B), buffer {cmd.size} B")
  if o * 8 > cmd.size: raise SystemExit("offset table exceeds the command buffer")
  # The register-write word encodes a 32-bit address in two 16-bit halves:
  #   word = opcode<<48 | ((addr>>16)&0xffff)<<32 | (addr&0xffff)<<16 | reg(0x1110)
  # verified on values with low bits set (0x200001, 0x123456, 0xfffff000). So the addend is applied to
  # the reconstructed address (with carry between halves), never to the word.
  print(f"weight base dma {base:#010x}, top expert {max(EXPERTS)} -> "
        f"{base + max(EXPERTS) * expert_bytes:#010x} (must be < 0x100000000)")
  if base + max(EXPERTS) * expert_bytes >= 1 << 32: raise SystemExit("address range exceeds 32 bits")
  words = (ctypes.c_uint64 * (cmd.size // 8)).from_address(cmd.addr)
  for t, off in enumerate(offsets):
    src = t % len(EXPERTS)
    w = words[off + WEIGHT_WORD]
    addr = (((w >> 32) & 0xffff) << 16) | ((w >> 16) & 0xffff)
    addr += EXPERTS[src] * expert_bytes
    words[off + WEIGHT_WORD] = ((w >> 48) << 48) | (((addr >> 16) & 0xffff) << 32) | ((addr & 0xffff) << 16) | (w & 0xffff)
  dev.sync(cmd, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  def submit():
    rk.DRM_IOCTL_RKNPU_SUBMIT(dev.fd, flags=rk.RKNPU_JOB_PC | rk.RKNPU_JOB_BLOCK | rk.RKNPU_JOB_PINGPONG,
      timeout=6000, task_start=0, task_number=tasks, task_counter=0, priority=0,
      task_obj_addr=task.meta.obj_addr, iommu_domain_id=dev.domain, task_base_addr=0,
      hw_elapse_time=0, core_mask=core_mask, fence_fd=-1,
      subcore_task=(rk.struct_rknpu_subcore_task * 5)(*[rk.struct_rknpu_subcore_task(*s) for s in subcores]))

  submit()
  dev.sync(planes, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
  got = np.frombuffer(bytes((ctypes.c_ubyte * (N * 4 * 6)).from_address(planes.addr)),
                      dtype=np.int32).reshape(6, N)

  worst = 0.0
  for i, e in enumerate(EXPERTS):
    ref = x.astype(np.float64) @ w64[e].T
    val = got[i].astype(np.float64) * xs * wsc[e * N:(e + 1) * N].astype(np.float64)
    err = np.abs(val - ref).max() / max(np.abs(ref).max(), 1e-9)
    worst = max(worst, err)
    print(f"  expert {e:2d}: relative error {err:.3e}")
  ts = []
  for _ in range(20):
    t0 = time.perf_counter(); submit(); ts.append((time.perf_counter() - t0) * 1e3)
  print(f"worst relative error {worst:.3e}   submit median {np.median(ts):.3f} ms")
  ok = worst < 5e-2
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
