#!/usr/bin/env python3
"""Does `qz_row_n` reproduce `(x*rms)*w` then quantise, bit for bit?

Two real fused plans over the same packed weight: the plain one fed `(x*rms)*w` (what the graph
writes today), and a `norm=True` one fed the raw `x` plus the per-row rms multiplier and the fp16 norm
weight (params[11]). If the int8 codes and scales match, the norm kernel and its pass can go.

  DEV=CPU .venv/bin/python extra/rockchip/probe_norm_quant.py [n] [k]
"""
from __future__ import annotations

import ctypes, pathlib, statistics as st, sys, time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

from tinygrad import Tensor  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

N = int(sys.argv[1]) if len(sys.argv) > 1 else 1024
K = int(sys.argv[2]) if len(sys.argv) > 2 else 1024


def addr(t: Tensor) -> int:
  b = t.uop.buffer._buf
  return b if isinstance(b, int) else ctypes.addressof(b)


def main() -> int:
  dev = NL._device("ROCKCHIP")
  rng = np.random.default_rng(3)
  dense = Tensor((rng.standard_normal((N, K)) * 0.05).astype(np.float32))
  codes, scales = (t.realize() for t in NL.pack_weight_int8(dense, "ROCKCHIP"))
  x = (rng.standard_normal((1, K)) * 0.7).astype(np.float32)
  w = (rng.standard_normal(K) * 0.02 + 1.0).astype(np.float16)     # the rmsnorm weight
  # `Tensor.rmsnorm` multiplies by this rsqrt value, so the fused arm must be fed the same one.
  rms = np.array([float(1.0 / np.sqrt((x.astype(np.float32) ** 2).mean() + 1e-6))], dtype=np.float32)
  x_norm = ((x * rms[0]) * w.astype(np.float32)).astype(np.float32)
  print(f"n={N} k={K}  rms={rms[0]:.6f}  |x|max={np.abs(x).max():.3f}")

  def plan(norm: bool):
    return NL._fused_plan(dev, 1, N, K, K, 3, 0, K, 0, 0, codes, scales, norm=norm)

  plain, nrm = plan(False), plan(True)
  # params[11] = the static fp16 norm weight, written the same way the skip-quantise word is
  wt = Tensor(w, device="CPU").contiguous().realize()
  pbuf = nrm.params.buffer._buf
  base = pbuf if isinstance(pbuf, int) else ctypes.addressof(pbuf)
  ctypes.memmove(base + 11 * 8, ctypes.byref(ctypes.c_uint64(addr(wt))), 8)
  dn = Tensor(rms, device="CPU").contiguous().realize()

  def run(p, xv, **kw):
    p(Tensor(xv, device="CPU").contiguous().realize(), **kw).realize()
  run(plain, x_norm)
  run(nrm, x, rms=dn)
  o_plain = plain(Tensor(x_norm, device="CPU").contiguous().realize()).numpy()
  o_norm = nrm(Tensor(x, device="CPU").contiguous().realize(), rms=dn).numpy()
  same = np.array_equal(o_plain, o_norm)
  print("  plain[:4]", o_plain.reshape(-1)[:4], " norm[:4]", o_norm.reshape(-1)[:4])
  back = ctypes.c_uint64.from_address(base + 11 * 8).value
  print(f"  params[11] wrote {addr(wt):#x}, reads back {back:#x}, weight tensor at {addr(wt):#x}")
  print(f"bitwise identical: {same}  n_differ {int((o_plain != o_norm).sum())} of {o_plain.size}  "
        f"max|diff| {np.abs(o_plain - o_norm).max():.3e}")

  def t(fn, n=20):
    ts = []
    for _ in range(n):
      s0 = time.perf_counter(); fn(); ts.append((time.perf_counter() - s0) * 1e3)
    return st.median(ts) * 1e3

  xt, xnt = Tensor(x, device="CPU").contiguous().realize(), Tensor(x_norm, device="CPU").contiguous().realize()
  a1 = t(lambda: plain(xnt).realize()); b1 = t(lambda: nrm(xt, rms=dn).realize())
  b2 = t(lambda: nrm(xt, rms=dn).realize()); a2 = t(lambda: plain(xnt).realize())
  ta, tb = (a1 + a2) / 2, (b1 + b2) / 2
  print(f"per call: plain {ta:6.1f} us   norm-plan {tb:6.1f} us   (both include the submit)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
