#!/usr/bin/env python3
"""Achievable weight-stream bandwidth for a decode GEMV, against the DDR ceiling.

The 87%-of-DDR figure in the ledger came from an end-to-end fit over the model's per-shape rows, never
from a sweep. This measures the stream directly: the SAME total bytes, delivered as 1, 3, 6 or 12
separate fused INT8 calls, so call count changes while the weight volume does not.

Device time comes from the driver's own counter (`fused_stats[7]`, `submit.user`) accumulated by the
emitted C, not from wall time, so a host stall cannot flatter the number.

  DEV=CPU .venv/bin/python extra/rockchip/bench_stream_bw.py
"""
from __future__ import annotations

import pathlib
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import numpy as np  # noqa: E402
from tinygrad import Device, Tensor, nn  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

DDR = 33.79e9   # RK3588 LPDDR5 at 2112 MHz, 64-bit, DDR: 2112e6 * 8 * 2
R = 20


def stats() -> tuple[int, ...]:
  return tuple(Device["ROCKCHIP"].hw.fused_stats)


def ddr_hz() -> int:
  try:
    return int(pathlib.Path("/sys/class/devfreq/dmc/cur_freq").read_text())
  except OSError:
    return -1


def npu_hz() -> int:
  try:
    return int(pathlib.Path("/sys/class/devfreq/fdab0000.npu/cur_freq").read_text())
  except OSError:
    return -1


def one(n: int, k: int, rng: np.random.Generator, warm: int = 2, reps: int = R):
  """One packed Linear, `reps` decode forwards; returns (device ms, wall ms)."""
  lin = nn.Linear(k, n, bias=False)
  lin.weight = Tensor(rng.standard_normal((n, k)).astype(np.float32) * 3).realize()
  nl = NL.NPULinear(lin)
  nl.prepare(NL._DOMAINS)
  x = Tensor(rng.standard_normal((1, k)).astype(np.float32))
  # The NPU sits at its 300 MHz minimum in a fresh process (`rknpu_ondemand`); a short burst never
  # ramps, which reads 3x low. Ramp for ~1 s of real work before the measured window.
  deadline = time.perf_counter() + 3.0
  while time.perf_counter() < deadline:
    nl(x).realize()
  a = stats()
  t0 = time.perf_counter()
  for _ in range(reps):
    nl(x).realize()
  wall = (time.perf_counter() - t0) / reps * 1e3
  b = stats()
  return (b[7] - a[7]) / 1e6 / reps, wall, (b[1] - a[1]) / reps


def sweep(label: str, total_n: int, k: int, splits: tuple[int, ...], rng) -> None:
  print(f"\n{label}: {total_n} x {k} = {total_n * k / 1e6:.2f} MB of int8 weights per forward")
  print(f"{'calls':>6}{'n/call':>8}{'device ms':>11}{'GB/s':>8}{'% DDR':>7}{'wall ms':>9}{'npu':>10}{'submits':>9}{'ddr':>8}{'% DDRclk':>10}")
  for parts in splits:
    n = total_n // parts
    assert n * parts == total_n
    rng2 = np.random.default_rng(0)
    dev_ms = wall_ms = 0.0
    subs_total = 0
    for _ in range(parts):
      d, w, subs = one(n, k, rng2)
      dev_ms += d
      wall_ms += w
      subs_total += subs
    gbs = total_n * k / (dev_ms * 1e-3) / 1e9
    print(f"{parts:>6}{n:>8}{dev_ms:>11.2f}{gbs:>8.2f}{100 * gbs * 1e9 / DDR:>6.0f}%{wall_ms:>9.2f}"
          f"{npu_hz() / 1e9:>7.2f}GHz{subs_total:>9.0f}{ddr_hz() / 1e9:>7.2f}G"
          f"{100 * gbs * 1e9 / (ddr_hz() * 16):>9.0f}%")


# (n, k, calls) exactly as `attr-by-name/gemma4-decode-current.json` reports them for one token.
MIX = ((12288, 1536, 55), (1536, 4096, 82), (24384, 1536, 10), (1536, 2048, 43),
       (1536, 512, 35), (2048, 1536, 16), (2560, 1536, 12), (256, 1536, 35),
       (4096, 1536, 4), (18304, 1536, 1))


def mix() -> None:
  """Aggregate efficiency of the model's own decode shape mix, at whatever clock is running.

  If this lands at the model's measured 89% of DDR, then 89% is the ceiling for this mix and
  coalescing buffers or reordering calls cannot recover the 5 points to a single big call's 94%.
  """
  total_bytes = total_ms = 0.0
  print(f"{'shape':>16}{'calls':>7}{'MB/call':>9}{'device ms':>11}{'GB/s':>8}{'% DDRclk':>10}")
  for n, k, calls in MIX:
    rng = np.random.default_rng(hash((n, k)) & 0xFFFF)
    d, w, subs = one(n, k, rng)
    packed = n * (-(-k // 512) * 512)
    total_bytes += packed * calls
    total_ms += d * calls
    ddr = ddr_hz()
    print(f"{f'{n}x{k}':>16}{calls:>7}{packed / 1e6:>9.2f}{d * calls:>11.2f}"
          f"{packed / (d * 1e-3) / 1e9:>8.2f}{100 * packed / (d * 1e-3) / (ddr * 16):>9.0f}%")
  print(f"\naggregate {total_bytes / 1e9:.3f} GB over {total_ms:.1f} ms = "
        f"{total_bytes / (total_ms * 1e-3) / 1e9:.2f} GB/s")


def main() -> int:
  rng = np.random.default_rng(0)
  sweep("gemma4 ffn_gateup", 12288, 1536, (1, 3, 6, 12), rng)
  sweep("gemma4 ffn_down tile", 1536, 4096, (1, 3), rng)
  sweep("gemma4 attn_qkv", 2560, 1536, (1, 2, 5), rng)
  print()
  mix()
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
