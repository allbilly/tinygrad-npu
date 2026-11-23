#!/usr/bin/env python3
"""Can one submit carry all 64 experts at their per-expert row counts?

The fp16 six-expert submit is proven (2.1e-4..7.9e-4 per plane, 0.488 ms/call), but submitting six
experts *per token* costs ~2.1 s of prefill. The reference's 617 ms needs the other shape: per layer and
per matrix, gather each expert's tokens and submit **one** chain covering all 64 experts, each body with
its own `m` (0..6 tokens here, 768 pairs over 128 tokens).

This proves that geometry on the real Q8_0 weights: pack all 64 experts into the f16 (n/16,k/32,16,32)
layout, gather a token range per expert, build 64x3 bodies (3 column parts each, grouped by core), submit
once, and compare every expert's planes against float64 `x_e @ W_e.T`.

  DEV=CPU python docs/rknpu/results/dsocr-npu/check_expert_batch.py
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
N, K, TOK, PER = 896, 1280, 128, 6      # gate shape; 6 slots per token


def dequant_expert(data: np.ndarray, expert: int, n: int, k: int) -> np.ndarray:
  blocks = k // 32
  row_bytes = blocks * 34
  e = data[expert * n * row_bytes:(expert + 1) * n * row_bytes].reshape(n, blocks, 34)
  scales = e[:, :, 0:2].copy().view(np.float16).astype(np.float32)
  codes = e[:, :, 2:34].view(np.int8).astype(np.float32)
  return (codes * scales).reshape(n, k)


def pack(w: np.ndarray, n: int, k: int) -> np.ndarray:
  """(n,k) f16 -> (n/16, k/32, 16, 32); a permutation, values untouched."""
  return w.reshape(n // 16, 16, k // 32, 32).transpose(0, 2, 1, 3).copy()


def upload(dev, array: np.ndarray):
  storage = dev.allocator.alloc(array.nbytes)
  dev.allocator._copyin(storage.buf, memoryview(bytearray(array.tobytes())))
  return storage.buf


def main() -> int:
  dev = Device["ROCKCHIP"]
  kv, entries = gguf_parse(CK)
  raw = entries["blk.1.ffn_gate_exps.weight"][0].numpy()
  rng = np.random.default_rng(7)
  # 128 tokens x 6 slots: 768 (token, expert) pairs, i.e. what the router produces
  sel = np.stack([rng.choice(64, PER, replace=False) for _ in range(TOK)])
  tokens = (rng.standard_normal((TOK, K)) * 0.6).astype(np.float32)
  rows = {e: np.nonzero(sel == e)[0].tolist() for e in range(64)}
  counts = [len(rows[e]) for e in range(64)]
  print(f"pairs {sum(counts)} over 64 experts, max rows/expert {max(counts)}")

  w64 = {e: dequant_expert(raw, e, N, K) for e in range(64)}
  packed = np.concatenate([pack(w64[e], N, K) for e in range(64)]).astype(np.float16)
  wbuf = upload(dev, packed)

  # activations gathered per expert, padded to a 16-row multiple is NOT needed: m is per body
  # the body reads lhs as (k/8, m, 8), a permutation that is the identity only at m == 1 -- which is
  # why the six-expert (m=1) check passed without it -- and it is TIGHT in m, so each expert's block
  # must be exactly m*k halves: a block padded to the widest expert is read at the wrong stride.
  ms = [max(1, c) for c in counts]
  lhs_off = np.concatenate([[0], np.cumsum([m * K for m in ms])])
  lhs_np = np.zeros(int(lhs_off[-1]), np.float16)
  for e in range(64):
    m = ms[e]
    blk = np.zeros((m, K), np.float16)
    if counts[e]: blk[:counts[e]] = tokens[rows[e]]
    lhs_np[int(lhs_off[e]):int(lhs_off[e + 1])] = blk.reshape(m, K // 8, 8).transpose(1, 0, 2).reshape(-1)
  lhs = upload(dev, lhs_np)
  # each body writes a tight (n/4, m, 4) block, so the per-expert output offsets are prefix sums
  out_off = np.concatenate([[0], np.cumsum([m * N for m in ms])])
  outs = upload(dev, np.zeros(int(out_off[-1]), np.float32))

  per_source, parts_tab = [], []
  for e in range(64):
    m = max(1, counts[e])                      # an idle expert still needs a legal body
    parts = _matmul_parts(m, N, K, 3, int8=False)
    per_source.append([_matmul_body(m, w, K, lhs.dma + int(lhs_off[e]) * 2,
                                    wbuf.dma + e * N * K * 2 + off * K * 2,
                                    outs.dma + int(out_off[e]) * 4 + off * m * 4) for off, w in parts])
    parts_tab.append(parts)
  bodies = [per_source[e][core] for core in range(3) for e in range(64)]
  cmd, task, tasks, core_mask, subcores = _encode_task_chain(dev, tuple(bodies), 3)
  print(f"chain: {tasks} tasks, core mask {core_mask}")

  def submit():
    rk.DRM_IOCTL_RKNPU_SUBMIT(dev.fd, flags=rk.RKNPU_JOB_PC | rk.RKNPU_JOB_BLOCK | rk.RKNPU_JOB_PINGPONG,
      timeout=6000, task_start=0, task_number=tasks, task_counter=0, priority=0,
      task_obj_addr=task.meta.obj_addr, iommu_domain_id=dev.domain, task_base_addr=0,
      hw_elapse_time=0, core_mask=core_mask, fence_fd=-1,
      subcore_task=(rk.struct_rknpu_subcore_task * 5)(*[rk.struct_rknpu_subcore_task(*s) for s in subcores]))

  submit()
  dev.sync(outs, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
  flat = np.frombuffer(bytes((ctypes.c_ubyte * (int(out_off[-1]) * 4)).from_address(outs.addr)), dtype=np.float32)
  # the body writes (n/4, m, 4); transpose each expert's block to (m, n)
  got = [flat[int(out_off[e]):int(out_off[e + 1])].reshape(N // 4, ms[e], 4).transpose(1, 0, 2).reshape(ms[e], N)
         for e in range(64)]

  worst = 0.0
  for e in range(64):
    if not counts[e]: continue
    ref = tokens[rows[e]].astype(np.float64) @ w64[e].astype(np.float64).T
    val = got[e][:counts[e]].astype(np.float64)
    err = np.abs(val - ref).max() / max(np.abs(ref).max(), 1e-9)
    worst = max(worst, err)
  print(f"worst relative error over 64 experts: {worst:.3e}")
  ts = []
  for _ in range(10):
    t0 = time.perf_counter(); submit(); ts.append((time.perf_counter() - t0) * 1e3)
  print(f"one 64-expert submit: median {np.median(ts):.3f} ms  spread {min(ts):.3f}-{max(ts):.3f}")
  # --- the mixture: gather -> submit -> scatter with the router's probs, against the dense reference
  probs = rng.random((TOK, PER)).astype(np.float32)
  probs /= probs.sum(axis=1, keepdims=True)
  ref_mix = np.zeros((TOK, N), dtype=np.float64)
  for t in range(TOK):
    for j in range(PER):
      ref_mix[t] += probs[t, j] * (tokens[t].astype(np.float64) @ w64[int(sel[t, j])].astype(np.float64).T)
  # scatter: expert e's row i is (token, slot) pair number i, in the order the router produced them
  mix = np.zeros((TOK, N), dtype=np.float64)
  for e in range(64):
    pairs = [(t, j) for t in range(TOK) for j in range(PER) if sel[t, j] == e]
    for i, (t, j) in enumerate(pairs):
      mix[t] += probs[t, j] * got[e][i].astype(np.float64)
  mix_err = float(np.abs(mix - ref_mix).max() / max(np.abs(ref_mix).max(), 1e-9))
  print(f"mixture (gather + scatter with probs) relative error: {mix_err:.3e}")

  ok = worst < 5e-3 and mix_err < 5e-3
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
