#!/usr/bin/env python3
"""Check the NPU expert JIT buffers on the host. fd=-1 fails the first payload sync.

  .venv/bin/python extra/rockchip/test_moe_native.py
"""
import ctypes, pathlib, struct, sys
import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from tinygrad.runtime.support.jit_program import JITProgram
from kernels.npu import moe_npu, npu_experts_prefill as PREFILL


def expected_payload(rows, header, size):
  scales = np.abs(rows).max(axis=1) / np.float32(127)
  scales[scales == 0] = 1
  values = rows / scales[:, None]
  codes = np.copysign(np.floor(np.abs(values) + np.float32(0.5)), values).clip(-127, 127).astype(np.int8)
  return scales.tobytes().ljust(header, b"\0") + codes.tobytes().ljust(size - header, b"\0")


def case_moe():
  n, k, rows = 8, 32, 6
  padded = ((k + 31) // 32) * 32
  tasks = 18
  expert_bytes, cmd_size = n * padded, 4096
  payload_size = 64 + rows * padded
  planes_size = 6 * n * 4
  offs = [i * 12 for i in range(tasks)]
  orig = [0x12341000 + i * 0x100 for i in range(tasks)]
  src = moe_npu._source(n, k, padded, expert_bytes, offs, orig, tasks, rows, 7, ((0, 3), (1, 4), (2, 5)),
                        payload_size, planes_size, cmd_size)
  rng = np.random.default_rng(7)
  x = np.ascontiguousarray(rng.standard_normal((rows, k), dtype=np.float32))
  perm = np.arange(64, dtype=np.float32)
  payload = (ctypes.c_ubyte * payload_size)()
  planes = (ctypes.c_ubyte * planes_size)()
  cmd = (ctypes.c_ubyte * cmd_size)()
  wsc = np.ascontiguousarray(rng.standard_normal(64 * n, dtype=np.float32) * 0.01)
  status = ctypes.c_int(0)
  params = (ctypes.c_uint64 * 10)(ctypes.addressof(payload), 0, ctypes.addressof(planes), 0,
                                  wsc.ctypes.data, 0, ctypes.addressof(cmd), 0, -1, ctypes.addressof(status))
  args = (ctypes.c_void_p * 4)(ctypes.addressof(planes), x.ctypes.data, perm.ctypes.data,
                               ctypes.addressof(params))
  ctypes.memset(planes, 0xa5, planes_size)
  ctypes.memset(cmd, 0xcc, cmd_size)
  expected_cmd = bytearray(bytes(cmd))
  for t, offset in enumerate(offs):
    struct.pack_into("<I", expected_cmd, (offset + 34) * 8 + 2, orig[t] + (58 + t % 6) * expert_bytes)
  JITProgram(src).fn("moe_experts", None, ctypes.c_void_p)(ctypes.addressof(args))
  assert bytes(status) == struct.pack("<i", -1), status.value
  assert bytes(payload) == expected_payload(x, 64, payload_size), "decode payload"
  assert bytes(planes) == b"\xa5" * planes_size, "decode planes"
  assert bytes(cmd) == expected_cmd, "decode commands"
  return "moe_experts"


def case_prefill():
  n, k, tokens = 8, 32, 4
  padded, experts = k, PREFILL.EXPERTS
  pairs = tokens * 6
  header = ((pairs * 4 + 63) // 64) * 64
  expert_bytes = n * padded
  payload_size = header + (pairs + 1) * padded
  planes_size = (pairs + 1) * n * 4
  cmd_size = PREFILL.SLOTS * PREFILL.STRIDE_WORDS * 8
  src = PREFILL._source(n, padded, pairs, expert_bytes, header, payload_size, planes_size,
                        PREFILL.SLOTS, 7, ((0, 3), (1, 4), (2, 5)), cmd_size)
  rng = np.random.default_rng(11)
  x = np.ascontiguousarray(rng.standard_normal((tokens, k), dtype=np.float32))
  rowmap = np.arange(pairs, dtype=np.int32) // 6
  slots = rng.permutation(pairs).astype(np.int32)
  counts = np.zeros(experts, dtype=np.int32)
  counts[:pairs] = 1      # one pair per expert
  tmpl = np.zeros((tokens, PREFILL.BODY), dtype=np.uint64)
  tm = np.zeros(10 + 2 * PREFILL.CALL_LOG, dtype=np.uint64)
  payload = (ctypes.c_ubyte * payload_size)()
  planes = (ctypes.c_ubyte * planes_size)()
  cmd = (ctypes.c_ubyte * cmd_size)()
  wsc = np.zeros(experts * n, dtype=np.float32)
  status = ctypes.c_int(-1)
  params = (ctypes.c_uint64 * 18)(ctypes.addressof(payload), 0, ctypes.addressof(planes), 0,
                                  ctypes.addressof(cmd), 0, -1, ctypes.addressof(status), 0, 0, 0,
                                  n, padded, expert_bytes, pairs, 0, tm.ctypes.data, cmd_size)
  args = (ctypes.c_void_p * 8)(ctypes.addressof(planes), x.ctypes.data, rowmap.ctypes.data,
                               slots.ctypes.data, counts.ctypes.data, tmpl.ctypes.data,
                               wsc.ctypes.data, ctypes.addressof(params))
  ctypes.memset(planes, 0xa5, planes_size)
  ctypes.memset(cmd, 0xcc, cmd_size)
  JITProgram(src).fn("npu_experts_prefill", None, ctypes.c_void_p)(ctypes.addressof(args))
  assert bytes(status) == struct.pack("<i", 10), status.value
  assert bytes(payload) == expected_payload(x[rowmap[slots]], header, payload_size), "prefill payload"
  assert bytes(planes) == b"\xa5" * planes_size, "prefill planes"
  assert bytes(cmd) == b"\xcc" * cmd_size, "prefill commands"
  return "npu_experts_prefill"


if __name__ == "__main__":
  for case in (case_moe, case_prefill):
    print("PASS", case(), flush=True)
