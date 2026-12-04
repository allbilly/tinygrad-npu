#!/usr/bin/env python3
"""CPU-only exact gate for wide Gemma4 GELU + down quantise. No model or DRM device.

DEV=CPU .venv/bin/python extra/rockchip/check_wide_gelu_quant.py
"""
from __future__ import annotations

import ctypes
from dataclasses import replace
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

import numpy as np

from tinygrad import Tensor, dtypes
from tinygrad.helpers import round_up
from tinygrad.llm.model import FFNBlock, TransformerConfig
from tinygrad.runtime.ops_rockchip import RockchipBuffer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

from kernels.npu import npu_linear as NL
import thread_split as TS

ROWS, K, N = 128, 4096, 1536
DEPTH, HEADER = 3 * K, ROWS * 4
CAPTURE = Path(__file__).resolve().parents[2] / "docs/rknpu/results/gemma4-src3/E_524288_3.457973.c"


def captured(gate: Tensor, up: Tensor) -> Tensor:
    def program(out, u, g):
        args = (out, u, g)
        sink = UOp.sink(*args, arg=KernelInfo("E_524288_3"))
        renderer = NL._cpu_renderer()
        info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2))
        src = CAPTURE.read_text()
        return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=args),
                   UOp(Ops.SOURCE, arg=src), UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(src))))
    return Tensor.empty(*gate.shape, device="CPU", dtype=dtypes.float).custom_kernel(up, gate, fxn=program)[0].realize()


def run(fused, pooled, gate, up, activation, raw, wk, residual):
    stats = np.zeros(64, dtype=np.uint64)
    payloads: list[np.ndarray] = []
    parts: list[np.ndarray] = []
    owned: list[np.ndarray] = []

    def buffer(a, dma):
        owned.append(a)
        return RockchipBuffer(a.ctypes.data, dma, a.nbytes, SimpleNamespace(obj_addr=dma))

    def payload(_dev, m, k):
        assert (m, k) == (ROWS, K)
        a = np.full(round_up(HEADER + m * k, 4096), 0xA5, dtype=np.uint8)
        payloads.append(a)
        return buffer(a, 0x01000000)

    def plane(_dev, m, n, slots, slot):
        assert (m, n, slots, slot) == (ROWS, N, 1, 0)
        a = raw[len(parts)].reshape(2, 64, 3, 512).transpose(0, 2, 1, 3).copy()
        parts.append(a)
        return buffer(a, 0x02000000)

    def allocate(size, _flags=0):
        return buffer(np.zeros(size, dtype=np.uint8), 0x04000000 + len(owned) * 4096)

    dev = SimpleNamespace(domain=0, fd=SimpleNamespace(fd=(1 << 64) - 1), fused_stats_addr=stats.ctypes.data,
                          allocate=allocate, sync=lambda _buf, _flags: None)
    lin = NL.NPULinear(SimpleNamespace(weight=SimpleNamespace(shape=(N, DEPTH)), bias=None))
    for i, w in enumerate(wk):
        fake_weight = SimpleNamespace(shape=(N, K // 32),
            uop=SimpleNamespace(buffer=SimpleNamespace(_buf=SimpleNamespace(dma=0x10000000 + i * N * K))))
        lin.packed.append((lin.tile, 0, i * K, fake_weight, Tensor(w, device="CPU").realize()))

    NL._FUSED_PROGRAMS.clear()
    NL._FUSED_PLANS.clear()
    with patch.multiple(NL, _device=lambda _name: dev, _payload_buffer=payload, _plane_buffer=plane,
                        SKIP_SYNCS=True, SKIP_SUBMIT=True, PARALLEL_QUANT=pooled, PARALLEL_DEQUANT=pooled,
                        FFN_GELU_QUANT=fused):
        out = lin.ffn_gelu_down(gate, up, residual)
        assert (out is not None) == fused
        if out is None: out = lin(activation, residual=residual)
        result = out.numpy()
        plans = sorted(NL._FUSED_PLANS.values(), key=lambda plan: plan.key.k_offset)
        assert len(plans) == 3 and len(payloads) == 3
        assert (stats[1], stats[2], stats[3], stats[13]) == (0, 0, 3 if pooled else 0, 3 if pooled else 0), stats[:14]
        chains = []
        for i, (plan, p) in enumerate(zip(plans, payloads)):
            key = plan.key
            assert (key.m, key.m_rows, key.k, key.k_offset, key.tasks, key.sdk, key.gelu_up) == (64, ROWS, K, i*K, 6, False, fused)
            assert "err = ioctl(" not in plan.program.src[2].arg
            np.testing.assert_array_equal(p[HEADER + ROWS * K:], 0xA5)
            chains.append((replace(key, gelu_up=False), *(ctypes.string_at(buf.addr, buf.size) for buf in plan.owned[:2])))

    scales = [p[:HEADER].view(np.float32) for p in payloads]
    codes = [p[HEADER:HEADER + ROWS * K].reshape(ROWS, K) for p in payloads]
    want_out = sum(r.astype(np.float32) * a[:, None] * w for r, a, w in zip(raw, scales, wk))
    np.testing.assert_array_equal(result.view(np.uint32), (want_out + residual.numpy()).view(np.uint32))
    return result.view(np.uint32), scales, codes, chains


def check_dense_fallback():
    cfg = TransformerConfig(num_blocks=1, dim=8, hidden_dim=16, n_heads=2, n_kv_heads=2, norm_eps=1e-5,
                            vocab_size=32, head_dim=4, v_head_dim=4, rope_dim=4, rope_theta=10000,
                            max_context=8, ffn_activation="gelu_tanh")
    block = FFNBlock(cfg)
    x = Tensor(np.arange(16, dtype=np.float32).reshape(1, 2, 8) / 16, device="CPU")
    res = Tensor.ones_like(x)
    down = block.ffn_down
    want = down(block.ffn_up(x) * block.ffn_gate(x).gelu(approximate="tanh"))
    np.testing.assert_array_equal(block._feed_forward(x).numpy(), want.numpy())
    np.testing.assert_array_equal(block._feed_forward(x, residual=res).numpy(), (want + res).numpy())

    class ResidualOnly:
        accepts_residual = True

        def __call__(self, t, *, residual):
            return down(t) + residual

    with patch.object(block, "ffn_down", ResidualOnly()):
        np.testing.assert_array_equal(block._feed_forward(x, residual=res).numpy(), (want + res).numpy())
    print("CPU dense FFN fallback exact: plain Linear, explicit residual, residual-only projection")


def main():
    check_dense_fallback()
    TS.install()
    rng = np.random.default_rng(793)
    g, u = (rng.standard_normal((1, ROWS, DEPTH), dtype=np.float32) for _ in range(2))
    for row in (0, 64):
        for k0 in range(0, DEPTH, K):
            g[0, row, k0:k0 + K] = -0.0
            g[0, row + 1, k0:k0 + 6] = [32, 32, 32, 32, 90, -120]
            u[0, row + 1, k0:k0 + 6] = [127/32, 0.5/32, 1.5/32, -2.5/32, 0, 1]
    raw = rng.integers(-999999, 999999, size=(3, ROWS, N), dtype=np.int32)
    wk = rng.uniform(0.001, 0.04, size=(3, N)).astype(np.float32)
    residual = Tensor(rng.standard_normal((1, ROWS, N), dtype=np.float32), device="CPU").realize()
    gate, up = (Tensor(x, device="CPU").realize() for x in (g, u))
    activation = captured(gate, up)
    assert TS.HITS.get("E_524288_3") == 1
    for pooled in (False, True):
        args = pooled, gate, up, activation, raw, wk, residual
        out0, scales0, codes0, cmds0 = run(False, *args)
        out1, scales1, codes1, cmds1 = run(True, *args)
        assert cmds0 == cmds1, "changed submit chain"
        for i in range(3):
            for lo in (0, 64):
                rows = slice(lo, lo + 64)
                np.testing.assert_array_equal(scales0[i][rows].view(np.uint32), scales1[i][rows].view(np.uint32))
                np.testing.assert_array_equal(codes0[i][rows], codes1[i][rows])
                print(f"{'pool' if pooled else 'serial'} K={i*K:4d} rows={lo:2d}:{lo+64:3d}  FP32 scales and INT8 codes bitwise")
        np.testing.assert_array_equal(out0, out1)
        print(f"  merged output bitwise ({out1.size} floats), 3 identical 6-task chains")

    with patch.object(NL, "_GELU_ROW", NL._GELU_ROW.replace("contract(on)", "contract(off)")):
        out_bad, scales_bad, codes_bad, _ = run(True, *args)
    counts = (sum(np.count_nonzero(a.view(np.uint32) != b.view(np.uint32)) for a, b in zip(scales0, scales_bad)),
              sum(np.count_nonzero(a != b) for a, b in zip(codes0, codes_bad)), np.count_nonzero(out0 != out_bad))
    assert counts[0] > 0 and counts[2] > 0, counts
    print(f"contract(off) control differs: scales={counts[0]} codes={counts[1]} output={counts[2]}")

    out_bad, scales_bad, codes_bad, _ = run(True, True, up, gate, activation, raw, wk, residual)
    counts = (sum(np.count_nonzero(a.view(np.uint32) != b.view(np.uint32)) for a, b in zip(scales0, scales_bad)),
              sum(np.count_nonzero(a != b) for a, b in zip(codes0, codes_bad)), np.count_nonzero(out0 != out_bad))
    assert all(n > 0 for n in counts), counts
    print(f"swapped gate/up control differs: scales={counts[0]} codes={counts[1]} output={counts[2]}")
    print("BITWISE (CPU payload and synthetic-plane output; no DRM submits)")


if __name__ == "__main__":
    main()
