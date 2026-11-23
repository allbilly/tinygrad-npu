#!/usr/bin/env python3
"""Six experts in one FP16 submit: does the f16 path carry the same patchable body?

The int8 expert plan works because `_int8_matmul_body` bakes its own weight address into one word
(word 34) that can be rewritten per expert. The f16 body (`_matmul_body`, "FP16 streaming with native
weights") differs in exactly one word for a weight address change, so the same patch works -- but the
*precision* reason for using it is different: f16 weights are the exact Q8_0 dequantisation, so there
is no second quantisation, which is what costs the int8 path 5-11e-3 per plane.

This builds one submit carrying six experts at DeepSeekOCR's gate shape (m=1, n=896, k=1280), patches
each body's weight address, and compares each plane against float64 `x @ W_e.T` from the real weights.

  DEV=CPU python docs/rknpu/results/dsocr-npu/check_fp16_experts.py
"""
from __future__ import annotations

import ctypes, pathlib, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()

from tinygrad import Device  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.runtime.ops_rockchip import _encode_task_chain, _matmul_body, _matmul_parts  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
EXPERTS = (23, 19, 35, 50, 14, 0)     # the rule's six for the snapped call (check_index_rule.py)
N, K = 896, 1280


def dequant_expert(data: np.ndarray, expert: int, n: int, k: int) -> np.ndarray:
  """The GGUF entry is the raw Q8_0 block stream; this is the f32 dequantisation of one expert."""
  blocks = k // 32
  row_bytes = blocks * 34
  e = data[expert * n * row_bytes:(expert + 1) * n * row_bytes].reshape(n, blocks, 34)
  scales = e[:, :, 0:2].copy().view(np.float16).astype(np.float32)
  codes = e[:, :, 2:34].view(np.int8).astype(np.float32)
  return (codes * scales).reshape(n, k)


def pack(w: np.ndarray, n: int, k: int) -> np.ndarray:
  """(n,k) f16 -> the NPU's (n/16, k/32, 16, 32) layout. A permutation: the values are untouched."""
  return w.reshape(n // 16, 16, k // 32, 32).transpose(0, 2, 1, 3).copy()


def fp16_task_plan_multi(dev, sources):
  """`int8_task_plan_multi` with the f16 body: 3 parts per source, bodies grouped by core."""
  per_source, part_tables = [], []
  for m, n, k, lhs_dma, rhs_dma, out_dma in sources:
    parts = _matmul_parts(m, n, k, 3, int8=False)
    # f16: the packed weight's column offset is offset*k*2 bytes, the fp32 output offset is offset*m*4
    per_source.append([_matmul_body(m, w, k, lhs_dma, rhs_dma + offset * k * 2,
                                    out_dma + offset * m * 4) for offset, w in parts])
    part_tables.append(parts)
  bodies = [per_source[src][core] for core in range(3) for src in range(len(per_source))]
  if len(bodies) % 3: raise ValueError(f"unbalanced chain: {len(bodies)} tasks")
  cmd, task, tasks, core_mask, subcores = _encode_task_chain(dev, tuple(bodies), 3)
  return cmd, task, tasks, core_mask, subcores, tuple(part_tables)


def upload(dev, array: np.ndarray):
  storage = dev.allocator.alloc(array.nbytes)
  dev.allocator._copyin(storage.buf, memoryview(bytearray(array.tobytes())))
  return storage.buf


def main() -> int:
  dev = Device["ROCKCHIP"]
  kv, entries = gguf_parse(CK)
  raw = entries["blk.1.ffn_gate_exps.weight"][0].numpy()      # Q8_0 block stream, 64 experts
  print(f"expert entry {raw.shape} {raw.dtype} ({len(raw) * 1.0 / 2**20:.1f} MiB)")
  w64 = {e: dequant_expert(raw, e, N, K) for e in EXPERTS}    # float32, the model's f16 source
  packed = np.concatenate([pack(w64[e], N, K) for e in EXPERTS]).astype(np.float16)
  wbuf = upload(dev, packed)                                   # 6 experts, contiguous

  rng = np.random.default_rng(5)
  x = (rng.standard_normal(K) * 0.6).astype(np.float32)
  # m=1: lhs (k/8, 1, 8) and out (n/4, 1, 4) are byte-identical to a plain row
  lhs = upload(dev, x.astype(np.float16))
  outs = upload(dev, np.zeros(6 * N, np.float32))

  srcs = tuple((1, N, K, lhs.dma, wbuf.dma + i * N * K * 2, outs.dma + i * N * 4) for i in range(6))
  cmd, task, tasks, core_mask, subcores, parts = fp16_task_plan_multi(dev, srcs)
  print(f"chain: {tasks} tasks, core mask {core_mask}, parts {parts[0]}")

  def submit():
    rk.DRM_IOCTL_RKNPU_SUBMIT(dev.fd, flags=rk.RKNPU_JOB_PC | rk.RKNPU_JOB_BLOCK | rk.RKNPU_JOB_PINGPONG,
      timeout=6000, task_start=0, task_number=tasks, task_counter=0, priority=0,
      task_obj_addr=task.meta.obj_addr, iommu_domain_id=dev.domain, task_base_addr=0,
      hw_elapse_time=0, core_mask=core_mask, fence_fd=-1,
      subcore_task=(rk.struct_rknpu_subcore_task * 5)(*[rk.struct_rknpu_subcore_task(*s) for s in subcores]))

  submit()
  dev.sync(outs, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
  got = np.frombuffer(bytes((ctypes.c_ubyte * (N * 4 * 6)).from_address(outs.addr)), dtype=np.float32).reshape(6, N)

  worst = 0.0
  for i, e in enumerate(EXPERTS):
    ref = x.astype(np.float64) @ w64[e].astype(np.float64).T
    err = np.abs(got[i].astype(np.float64) - ref).max() / max(np.abs(ref).max(), 1e-9)
    worst = max(worst, err)
    print(f"  expert {e:2d}: relative error {err:.3e}")
  print(f"worst relative error over six experts: {worst:.3e}")

  ts = []
  for _ in range(20):
    t0 = time.perf_counter(); submit(); ts.append((time.perf_counter() - t0) * 1e3)
  print(f"one 6-expert f16 submit: median {np.median(ts):.3f} ms  spread {min(ts):.3f}-{max(ts):.3f}")
  ok = worst < 5e-3
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
