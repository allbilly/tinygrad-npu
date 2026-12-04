#!/usr/bin/env python3
"""Gate the expert-index rule against the CPU kernel's own output planes.

`r_896_6_40_32` resolves six expert indices from a 64-int permutation on the device. The rule
"positions in the permutation of the values 58..63" reproduces the six outputs on the one dumped
sample, which is not a gate. This snaps one real call - the permutation, the activation, and the six
planes the CPU kernel wrote - and then runs the NPU chain on those same inputs with the rule's experts:

  * if the rule is right, each NPU plane matches the CPU plane it was built for at the quantisation
    error (~1e-2); a wrong expert is a different vector entirely;
  * each NPU plane is also matched against all 64 experts' float64 products, so the answer is *which*
    expert it is, not just "close".

  python docs/rknpu/results/dsocr-npu/check_index_rule.py
"""
from __future__ import annotations

import ctypes, pathlib, sys

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.runtime.ops_cpu import CPUProgram  # noqa: E402
from tinygrad.runtime.ops_rockchip import Device, int8_task_plan_multi  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.runtime.ops_rockchip import _int8_padded_depth  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
N, K = 896, 1280
SNAP: dict[str, np.ndarray] = {}
_orig_call = CPUProgram.__call__


def hook(self, *args, **kwargs):
  if self.name == "r_896_6_40_32" and not SNAP:
    p = [int(a) for a in args]
    SNAP["perm"] = np.frombuffer(bytes((ctypes.c_int * 64).from_address(p[2])), dtype=np.int32).copy()
    SNAP["act"] = np.frombuffer(bytes((ctypes.c_float * 1280).from_address(p[1])), dtype=np.float32).copy()
    out = hook.__dict__.setdefault("_out", (p[0],))
    _ = out
  r = _orig_call(self, *args, **kwargs)
  if self.name == "r_896_6_40_32" and "out" not in SNAP:
    p = [int(a) for a in args]
    SNAP["out"] = np.frombuffer(bytes((ctypes.c_float * (6 * N)).from_address(p[0])), dtype=np.float32).copy()
    print(f"[snap] r_896 call captured: perm[0:6]={SNAP['perm'][:6].tolist()}", flush=True)
  return r


def dequant_expert(data: np.ndarray, expert: int, n: int, k: int) -> np.ndarray:
  blocks, row_bytes = k // 32, (k // 32) * 34
  e = data[expert * n * row_bytes:(expert + 1) * n * row_bytes].reshape(n, blocks, 34)
  scales = e[:, :, 0:2].copy().view(np.float16).astype(np.float32)
  codes = e[:, :, 2:34].view(np.int8).astype(np.float32)
  return (codes * scales).reshape(n, k)


def main() -> int:
  kv, entries = gguf_parse(CK)
  ids = [1] + [(i * 37 + 11) % (len(kv["tokenizer.ggml.tokens"]) - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(CK, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  CPUProgram.__call__ = hook
  tp = Tensor([0.0])
  var = UOp.variable("start_pos", 0, 511)
  out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  # r_896_6_40_32 is the decode shape; prefill runs r_128_896_6_40_32, so step decode too
  for step in range(2):
    if "out" in SNAP: break
    out = model(out, (var.bind(len(ids) + step),), tp).realize()
  CPUProgram.__call__ = _orig_call
  if "out" not in SNAP: raise SystemExit("no r_896 call captured")

  perm, act, cpu_out = SNAP["perm"], SNAP["act"], SNAP["out"]
  rule = [int(np.where(perm == 58 + k)[0][0]) for k in range(6)]
  print(f"rule (positions of 58..63): {rule}")

  dev = Device["ROCKCHIP"]
  raw = entries["blk.1.ffn_gate_exps.weight"][0].numpy()
  padded = _int8_padded_depth(K)
  tiles, floats = [], {}
  for e in rule:
    f = dequant_expert(raw, e, N, K)
    codes, scales = NL.pack_weight_int8(Tensor(f).pad((0, padded - K)), "ROCKCHIP")
    tiles.append((codes.realize(), scales.realize()))
    floats[e] = f.astype(np.float64)

  mx = float(np.abs(act).max()); xs = mx / 127.0 if mx else 1.0
  q = np.clip(np.rint(act / xs), -127, 127).astype(np.int8)
  payload = NL._payload_buffer(dev, 1, padded)
  planes = NL._plane_buffer(dev, 1, N, 6, 0)
  header = 64
  ctypes.memmove(payload.addr, np.array([xs], dtype=np.float32).tobytes(), 4)
  ctypes.memmove(payload.addr + header, q.tobytes(), K)
  ctypes.memset(payload.addr + header + K, 0, padded - K)
  dev.sync(payload, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  srcs = tuple((1, N, padded, payload.dma + header, tiles[i][0].uop.buffer._buf.dma,
                planes.dma + i * N * 4) for i in range(6))
  cmd, task, tasks, core_mask, subcores, parts = int8_task_plan_multi(dev, srcs)
  rk.DRM_IOCTL_RKNPU_SUBMIT(dev.fd, flags=rk.RKNPU_JOB_PC | rk.RKNPU_JOB_BLOCK | rk.RKNPU_JOB_PINGPONG,
    timeout=6000, task_start=0, task_number=tasks, task_counter=0, priority=0,
    task_obj_addr=task.meta.obj_addr, iommu_domain_id=dev.domain, task_base_addr=0,
    hw_elapse_time=0, core_mask=core_mask, fence_fd=-1,
    subcore_task=(rk.struct_rknpu_subcore_task * 5)(*[rk.struct_rknpu_subcore_task(*s) for s in subcores]))
  dev.sync(planes, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
  got = np.frombuffer(bytes((ctypes.c_ubyte * (N * 4 * 6)).from_address(planes.addr)),
                      dtype=np.int32).reshape(6, N)

  # 6x6 slot matrix: our plane i (rule order) against the CPU kernel's plane j (its own order). A
  # diagonal means the orders coincide; a permutation is the slot mapping to apply before probs.
  np_planes = [got[i].astype(np.float64) * xs * tiles[i][1].numpy().astype(np.float64) for i in range(6)]
  cpu_planes = [cpu_out[j * N:(j + 1) * N].astype(np.float64) for j in range(6)]
  print("6x6 relative-error matrix (row = our rule-ordered slot, col = CPU kernel slot):")
  best = []
  for i in range(6):
    row = []
    for j in range(6):
      d = max(np.abs(cpu_planes[j]).max(), 1e-9)
      row.append(np.abs(np_planes[i] - cpu_planes[j]).max() / d)
    k = int(np.argmin(row)); best.append(k)
    print("  slot %d: " % i + " ".join(f"{v:.2e}" for v in row) + f"   -> CPU slot {k}")
  print(f"slot mapping (ours -> CPU): {best}   identity: {best == list(range(6))}")
  print(f"{'slot':>4} {'expert':>6} {'NPU vs CPU plane':>17} {'NPU vs float64':>15}")
  worst_cpu = 0.0
  for i, e in enumerate(rule):
    np_val = got[i].astype(np.float64) * xs * tiles[i][1].numpy().astype(np.float64)
    cpu = cpu_out[i * N:(i + 1) * N].astype(np.float64)
    ref = act.astype(np.float64) @ floats[e].T
    err_cpu = np.abs(np_val - cpu).max() / max(np.abs(cpu).max(), 1e-9)
    err_f64 = np.abs(np_val - ref).max() / max(np.abs(ref).max(), 1e-9)
    worst_cpu = max(worst_cpu, err_cpu)
    print(f"{i:>4} {e:>6} {err_cpu:>17.3e} {err_f64:>15.3e}")
  print(f"worst NPU-vs-CPU plane error: {worst_cpu:.3e}")
  # control: does the CPU plane match some other expert better?
  print("\ncontrol - each CPU plane's best-matching expert among all 64:")
  for i in range(6):
    best = min(range(64), key=lambda e: np.abs(act.astype(np.float64) @ dequant_expert(raw, e, N, K).astype(np.float64).T
                                                - cpu_out[i * N:(i + 1) * N].astype(np.float64)).max())
    print(f"  plane {i}: best expert {best}" + ("  <-- rule's choice" if best == rule[i] else ""))
  ok = worst_cpu < 5e-2
  print("PASS" if ok else "FAIL")
  return 0 if ok else 1


if __name__ == "__main__":
  sys.exit(main())
