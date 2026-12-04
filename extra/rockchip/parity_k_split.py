#!/usr/bin/env python3
"""Prove the shared-scale k=4096 split at four levels; exit non-zero on any failure.

The claim this checks: one full-depth int8 quantisation (one row scale), two 2048-deep submits
reading windows of that payload, int32 planes summed, dequantised once -- is byte-identical to the
single 4096-deep call. Levels:

  1. raw int32 planes: two raw_out plans + sum  ==  one 4096-deep raw_out plan
  2. fused C, fp32, k_offset 0 (the shipped decode case)
  3. fused C, fp16, k_offset 4096 on a 9216-deep linear (the ffn_down case)
  4. whole NPULinear: split on vs off, same weights and activation

Usage: DEV=CPU:CLANG .venv/bin/python extra/rockchip/parity_k_split.py | tee <log>
The offsets are the shipped ones (payload stride 4096, windows 0/2048). Earlier prose cited a
k_offset=4096/stride-9216 check as if it were this path; it is level 3's case, not level 2's.
"""
from __future__ import annotations

import pathlib
import sys

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2]))

from tinygrad import Tensor, dtypes, nn  # noqa: E402

from kernels.npu import npu_linear as NL  # noqa: E402

RESULTS: list[tuple[str, bool, str]] = []


def check(name: str, ok: bool, detail: str = "") -> None:
    RESULTS.append((name, bool(ok), detail))
    print(f"{'PASS' if ok else 'FAIL'}  {name}  {detail}", flush=True)


def cna(codes: np.ndarray, n: int, k: int) -> Tensor:
    return (Tensor(codes, device="CPU").reshape(n // 32, 32, k // 32, 32)
            .permute(0, 2, 1, 3).contiguous().to("ROCKCHIP").realize())


def level1_raw_planes(N: int, K: int, KT: int) -> None:
    rng = np.random.default_rng(11)
    W = (rng.standard_normal((N, K)) * 0.05).astype(np.float32)
    x = Tensor((((np.arange(K, dtype=np.float32) % 89) / 89.0 - 0.5).reshape(1, K))).contiguous().realize()
    scale = np.maximum(np.abs(W).max(axis=1, keepdims=True) / 127.0, 1e-8)
    codes = np.clip(np.round(W / scale), -127, 127).astype(np.int8)
    tF, tA, tB = cna(codes, N, K), cna(codes[:, :KT], N, KT), cna(codes[:, KT:], N, KT)  # owners held
    ws = Tensor(scale.reshape(-1), device="ROCKCHIP").contiguous().realize()
    dev = NL._device("ROCKCHIP")

    def plan(tile, k, off, depth=K):
        return NL._FusedInt8Plan(dev, m=1, n=N, k=k, depth_in=depth, cores=3, column_offset=0,
                                 row_stride=K, row_offset=0, k_offset=0,
                                 weight_dma=tile.uop.buffer._buf.dma,
                                 w_scale_addr=int(ws.uop.buffer._buf.addr), raw_out=True,
                                 payload_stride=K, payload_offset=off)

    def run(p):
        p(x).realize()
        r = np.empty(N, np.int32)
        dev.allocator._copyout(memoryview(r).cast("B"), p.out)
        return r

    full = run(plan(tF, K, 0))
    a = run(plan(tA, KT, 0))
    b = run(plan(tB, KT, KT))
    check("1 raw planes: A+B == 4096-deep plane", np.array_equal(a.astype(np.int64) + b, full.astype(np.int64)),
          f"max int diff {int(np.abs(a.astype(np.int64) + b - full).max())}")


def split_vs_single(x: Tensor, W: Tensor, N: int, k_offset: int = 0, tag: str = "") -> None:
    codesF, scalesF = (t.realize() for t in NL.pack_weight_int8(W, "ROCKCHIP"))
    ref = NL.packed_matmul_int8_fused(x, codesF, scalesF, N, "ROCKCHIP", 1, k_offset=k_offset).realize()
    tiles = NL.pack_weight_int8_ktiles(W, "ROCKCHIP", 2048)
    (_, a, sa), (_, b, sb) = tiles
    scales = sa.realize()
    assert sb is sa, "halves must share one scale object"
    out = NL._fused_split_pair(x, a.realize(), b.realize(), scales, N, "ROCKCHIP", 1,
                               k_offset=k_offset).realize()
    r, o = ref.numpy(), out.numpy()
    check(tag, np.array_equal(r.view(np.uint8), o.view(np.uint8)), f"max|diff| {np.abs(r - o).max():g}")


def level2_fp32(N: int, K: int) -> None:
    rng = np.random.default_rng(12)
    W = Tensor((rng.standard_normal((N, K)) * 0.05).astype(np.float32))
    x = Tensor((rng.standard_normal((1, K)) * 0.3).astype(np.float32)).contiguous().realize()
    split_vs_single(x, W, N, 0, "2 fused C, fp32, k_offset 0 (shipped decode case)")


def level3_fp16_offset(N: int, K: int, KO: int) -> None:
    rng = np.random.default_rng(13)
    Wtile = Tensor((rng.standard_normal((N, 4096)) * 0.05).astype(np.float32))
    x = Tensor((rng.standard_normal((1, K)) * 0.3).astype(np.float16), dtype=dtypes.half).contiguous().realize()
    split_vs_single(x, Wtile, N, KO, "3 fused C, fp16, k_offset 4096, stride 9216 (ffn_down)")


def level4_linear(N: int, K: int) -> None:
    class Dom:
        def place(self, size: int) -> str:
            return "ROCKCHIP"

    rng = np.random.default_rng(14)
    lin = nn.Linear(K, N, bias=False)
    lin.weight.assign(Tensor((rng.standard_normal((N, K)) * 0.05).astype(np.float32))).realize()
    x = Tensor((rng.standard_normal((1, K)) * 0.3).astype(np.float32)).contiguous().realize()

    def run(split: bool):
        NL.K_SPLIT_4096 = split
        NL.K_SPLIT_DEPTHS = None
        layer = NL.NPULinear(lin)
        layer.prepare(Dom())
        return layer(x).realize().numpy()

    off = run(False)
    on = run(True)
    NL.K_SPLIT_4096 = False
    check("4 whole NPULinear, split on vs off (2560x9216)", np.array_equal(off.view(np.uint8), on.view(np.uint8)),
          f"max|diff| {np.abs(off - on).max():g}")


def main() -> int:
    level1_raw_planes(2560, 4096, 2048)
    level2_fp32(2560, 4096)
    level3_fp16_offset(2560, 9216, 4096)
    level4_linear(2560, 9216)
    bad = [r for r in RESULTS if not r[1]]
    print(f"\n{len(RESULTS) - len(bad)}/{len(RESULTS)} levels pass")
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
