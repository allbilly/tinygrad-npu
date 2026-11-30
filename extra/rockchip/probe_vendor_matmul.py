#!/usr/bin/env python3
"""Time the vendor librknnrt INT8 matmul at prefill `m`, against our own fused task.

The question this answers: gemma4's published prefill needs the NPU body to be 14-21% faster than
our 1.91-2.25 TFLOP/s (`plan-to-parity.md`). Our own recipe is at the CBUF/MAC limit it has been
measured at, so the only unmeasured body on this board is the vendor's `rknn_matmul`, which M413
timed at decode `m` only (0.79 ms at (1,896,9728) against our 0.29 ms).

One call, one shape, `rknn_matmul_run` repeated: what is measured is the vendor body, not the
harness. Compare against `probe_task_cost.py`, which reports our task's device time from the
driver counter (m=128, n=4096, k=1536 -> 759 us, 2.12 TFLOP/s).

  .venv/bin/python extra/rockchip/probe_vendor_matmul.py
"""
from __future__ import annotations

import ctypes, pathlib, statistics as st, time

LIB = pathlib.Path("/home/orangepi/tg-exp-jit/ref/npu/include/librknnrt.so")
RKNN_MAX_DIMS, RKNN_MAX_NAME_LEN = 16, 256
RKNN_INT8_MM_INT8_TO_INT32 = 2
RKNN_NPU_CORE_ALL = 0xFFFF


class MatmulInfo(ctypes.Structure):
  _fields_ = [("M", ctypes.c_int32), ("K", ctypes.c_int32), ("N", ctypes.c_int32),
              ("type", ctypes.c_int32), ("B_layout", ctypes.c_int16),
              ("B_quant_type", ctypes.c_int16), ("AC_layout", ctypes.c_int16),
              ("AC_quant_type", ctypes.c_int16), ("iommu_domain_id", ctypes.c_int32),
              ("group_size", ctypes.c_int16), ("reserved", ctypes.c_int8 * 34)]


class TensorAttr(ctypes.Structure):
  _fields_ = [("name", ctypes.c_char * RKNN_MAX_NAME_LEN), ("n_dims", ctypes.c_uint32),
              ("dims", ctypes.c_uint32 * RKNN_MAX_DIMS), ("size", ctypes.c_uint32),
              ("type", ctypes.c_int32)]


class IoAttr(ctypes.Structure):
  _fields_ = [("A", TensorAttr), ("B", TensorAttr), ("C", TensorAttr)]


def main() -> int:
  lib = ctypes.CDLL(str(LIB))
  lib.rknn_matmul_create.argtypes = [ctypes.POINTER(ctypes.c_void_p), ctypes.POINTER(MatmulInfo),
                                     ctypes.POINTER(IoAttr)]
  lib.rknn_matmul_create.restype = ctypes.c_int
  lib.rknn_matmul_set_io_mem.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.POINTER(TensorAttr)]
  lib.rknn_matmul_set_io_mem.restype = ctypes.c_int
  lib.rknn_matmul_set_core_mask.argtypes = [ctypes.c_void_p, ctypes.c_int]
  lib.rknn_matmul_set_core_mask.restype = ctypes.c_int
  lib.rknn_matmul_run.argtypes = [ctypes.c_void_p]
  lib.rknn_matmul_run.restype = ctypes.c_int
  lib.rknn_matmul_destroy.argtypes = [ctypes.c_void_p]
  lib.rknn_create_mem.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
  lib.rknn_create_mem.restype = ctypes.c_void_p

  # (m, n, k, our device us from probe_task_cost.py) - our column is the body this must beat
  cases = [(1, 896, 9728, 290), (128, 4096, 1536, 759), (128, 8192, 1536, 1432), (128, 12288, 1536, 2529)]
  for m, n, k, ours_us in cases:
    ctx = ctypes.c_void_p()
    info = MatmulInfo(M=m, K=k, N=n, type=RKNN_INT8_MM_INT8_TO_INT32, B_layout=0, B_quant_type=0,
                      AC_layout=0, AC_quant_type=0, iommu_domain_id=0, group_size=0)
    io = IoAttr()
    rc = lib.rknn_matmul_create(ctypes.byref(ctx), ctypes.byref(info), ctypes.byref(io))
    if rc != 0:
      print(f"  m={m} n={n} k={k}: rknn_matmul_create ret={rc}")
      continue
    a = lib.rknn_create_mem(ctx, io.A.size)
    b = lib.rknn_create_mem(ctx, io.B.size)
    c = lib.rknn_create_mem(ctx, io.C.size)
    for mem, attr in ((a, io.A), (b, io.B), (c, io.C)):
      r = lib.rknn_matmul_set_io_mem(ctx, mem, ctypes.byref(attr))
      if r != 0:
        print(f"  m={m}: set_io_mem rc={r}")
    lib.rknn_matmul_set_core_mask(ctx, RKNN_NPU_CORE_ALL)
    ts = []
    for _ in range(30):
      t0 = time.perf_counter()
      lib.rknn_matmul_run(ctx)
      ts.append((time.perf_counter() - t0) * 1e6)
    med = st.median(ts[5:])
    tf = 2 * m * n * k / (med * 1e-6) / 1e12
    print(f"  m={m:4d} n={n:6d} k={k:5d}: vendor {med:8.1f} us  {tf:5.2f} TFLOP/s   "
          f"ours {ours_us:6.0f} us  {2*m*n*k/(ours_us*1e-6)/1e12:5.2f} TFLOP/s  ratio {med/ours_us:5.2f}x")
    lib.rknn_matmul_destroy(ctx)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
