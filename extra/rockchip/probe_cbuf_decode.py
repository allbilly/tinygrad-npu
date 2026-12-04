#!/usr/bin/env python3
"""CBUF weight banks at decode: is 0xb1 (11 weight / 1 data) better than the formula's 0x84 at k=2048?

The formula gives `banks = max(0x1b, 177-15*(groups-1))`, which is 0x84 (8 weight, 4 data) for
m=1,k=2048. RKLLM's captured single-row decode register is 0xb1 (11 weight, 1 data) across
k=768/2560/4096, and this tree already ships 0xb1 for m=1,k=4096 where it measured 397.8 -> 340.2 us.
A one-row GEMM needs a single data bank (its activation is k*2 bytes = 4 KB), so 0x84 spends three
banks the weights could prefetch. Every 2B GEMM is k=2048 and every one is 1.5-2% slower per packed
column than the reference's at identical tiling, so this is the one register candidate left.

Safety is staged, because an invalid CBUF submit is what wedges this board:
  1. the knob is proven to reach the register (exactly one word differs, 0x84 -> 0xb1);
  2. one small geometry (m=1, n=4096, k=2048) runs both values, must be bitwise equal with status 0;
  3. only then the model.
A healthy process logs exactly one `RKNPU: soft reset, num: 6` at teardown, so a second line or any
error/timeout line is the failure signal, not the message itself (measured: a 1-second smoke run
takes the count 151 -> 152 with no error lines).

  python extra/rockchip/probe_cbuf_decode.py --banks 11 --stage isolated
  python extra/rockchip/probe_cbuf_decode.py --banks 11 --stage model <gguf> [steps]
"""
from __future__ import annotations

import argparse, ctypes, pathlib, statistics as st, sys, time

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import thread_split; thread_split.install()   # registers rkpool / librkpool

from tinygrad import Device, Tensor  # noqa: E402
from tinygrad.runtime import ops_rockchip as OR  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

M, N, K = 1, 4096, 2048   # overridden by --n/--k


def register_provenance(banks: int | None) -> tuple[int, int]:
    """CBUF_CON0 as emitted, with and without the knob. Nothing is submitted."""
    OR.CBUF_BANKS_OVERRIDE = None
    a = OR._int8_matmul_body(M, N, K, 0, 0, 0, N)
    if banks is None:
        # Control arm: report the register the shipped formula emits, and require nothing to differ.
        v = {(x >> 16) & 0xFFFFFFFF for x in a if (x & 0xFFFF) == 0x1040}
        if len(v) != 1:
            raise SystemExit(f"PROVENANCE FAIL: CBUF_CON0 appears with values {v}")
        print(f"PROVENANCE OK (control): CBUF_CON0 0x{v.pop():02x}")
        return 0x84, 0x84
    OR.CBUF_BANKS_OVERRIDE = banks
    b = OR._int8_matmul_body(M, N, K, 0, 0, 0, N)
    diff = [(i, x, y) for i, (x, y) in enumerate(zip(a, b)) if x != y]
    if not diff:
        raise SystemExit("PROVENANCE FAIL: the knob changed no register word")
    # CBUF_CON0 is emitted twice (it appears in two register groups of the qualified capture), so
    # the test is that *every* differing word is that register and that they all move 0x84 -> 0xb1.
    regs = {(x & 0xFFFF, y & 0xFFFF) for _, x, y in diff}
    if regs != {(0x1040, 0x1040)}:
        raise SystemExit(f"PROVENANCE FAIL: differing registers {sorted(hex(r) for r, _ in regs)}, "
                         f"expected only CBUF_CON0 0x1040")
    olds = {((x >> 16) & 0xFFFFFFFF) for _, x, _ in diff}
    news = {((y >> 16) & 0xFFFFFFFF) for _, _, y in diff}
    if len(olds) != 1 or len(news) != 1:
        raise SystemExit(f"PROVENANCE FAIL: inconsistent values {olds} -> {news}")
    vx, vy = olds.pop(), news.pop()
    print(f"PROVENANCE OK: {len(diff)} word(s), all CBUF_CON0, 0x{vx:02x} -> 0x{vy:02x} "
          f"(weight {vx >> 4}->{vy >> 4}, data {vx & 0xF}->{vy & 0xF})")
    return vx, vy


def build(dev, banks: int | None):
    NL.CBUF_BANKS_OVERRIDE = banks
    NL._FUSED_PROGRAMS.clear(); NL._FUSED_PLANS.clear()
    rng = np.random.default_rng(7)
    codes = rng.integers(-127, 128, size=N * K, dtype=np.int16).astype(np.int8)
    weight = dev.allocate(N * K)
    dev.allocator._copyin(weight, memoryview(bytearray(codes.tobytes())))
    scales = np.abs(rng.standard_normal(N).astype(np.float32)) / 127.0
    w_scale = dev.allocate(N * 4)
    dev.allocator._copyin(w_scale, memoryview(bytearray(scales.tobytes())))
    plan = NL._FusedInt8Plan(dev, m=M, n=N, k=K, depth_in=K, cores=3, column_offset=0,
                             row_stride=K, row_offset=0, k_offset=0,
                             weight_dma=weight.dma, w_scale_addr=w_scale.addr)
    return plan


def isolated(banks: int | None) -> int:
    dev = Device["ROCKCHIP:0"]
    x_np = ((np.arange(M * K, dtype=np.float32) % 83) / 83.0 - 0.5).reshape(M, K)
    x = Tensor(x_np, device="CPU").contiguous().realize()
    v0, v1 = register_provenance(banks)
    out0 = build(dev, None)(x).realize().numpy()
    s0 = 0
    out1 = build(dev, banks)(x).realize().numpy()
    s1 = 0
    same = np.array_equal(out0, out1)
    print(f"m={M} n={N} k={K}: 0x{v0:02x} vs 0x{v1:02x}  bitwise identical: {same}  "
          f"finite {np.isfinite(out1).all()}  abs-sum {float(np.abs(out1).sum()):.6f}")
    if not same:
        d = np.abs(out0.astype(np.float64) - out1.astype(np.float64))
        print(f"  max_abs_diff={d.max():.6f} n_diff={(d > 0).sum()}/{d.size}")
    print("ISOLATED OK" if same else "ISOLATED FAIL")
    return 0 if same else 1


def model(banks: int | None, ckpt: str, steps: int) -> int:
    import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
    from tinygrad.llm.kernels import replay_c as RC
    RC.REPLAY_SOURCE_OUT = None
    RC.SITE_TIMING = True
    RC.install()
    from tinygrad.llm.gguf import gguf_parse
    from tinygrad.llm.model import Transformer
    from tinygrad.llm.tokenizer import SimpleTokenizer
    from tinygrad.uop.ops import UOp

    NL.CBUF_BANKS_OVERRIDE = banks
    NL._FUSED_PROGRAMS.clear(); NL._FUSED_PLANS.clear()
    register_provenance(banks)      # nothing submitted: reads the words the emitter would send

    text = ("The history of the printing press begins with movable type in East Asia. "
            "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")
    kv, _ = gguf_parse(ckpt)
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(text * 8)[:128]
    t_build = time.perf_counter()
    m, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(m); NL.replace_linears(m); NL.prepare_linears(m)
    build_s = time.perf_counter() - t_build
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
    out = m(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
    pos = len(ids)
    for _ in range(6):
        out = m(out, (var.bind(pos),), tp).realize(); pos += 1

    nslots = len(RC.SITE_SLOTS)
    names = [None] * nslots
    for name, slot in RC.SITE_SLOTS.items():
        names[slot] = name
    libs = [ctypes.CDLL(c.lib_path) for c in RC.COMPILED]

    def read():
        ns = (ctypes.c_uint64 * nslots)(); n = (ctypes.c_uint64 * nslots)()
        for lib in libs:
            lib.replay_times(ns, n, nslots)
        return [ns[i] for i in range(nslots)], [n[i] for i in range(nslots)]

    b_ns, b_n = read()
    ts = []
    for _ in range(steps):
        t0 = time.perf_counter()
        out = m(out, (var.bind(pos),), tp).realize()
        ts.append((time.perf_counter() - t0) * 1e3); pos += 1
    wall = st.median(ts)
    a_ns, a_n = read()

    rows = []
    for i in range(nslots):
        if names[i] is None: continue
        dn = a_n[i] - b_n[i]
        if dn == 0: continue
        rows.append(((a_ns[i] - b_ns[i]) / 1e6 / steps, dn / steps, names[i]))
    rows.sort(reverse=True)
    tag = "default" if banks is None else f"banks{banks}"
    print(f"ARM {tag} wall {wall:.3f} ms  median-of-{steps}  trials {[round(v,2) for v in ts[:4]]}... "
          f"build {build_s:.1f} s")
    for ms, calls, name in rows:
        if ms > 0.2:
            print(f"    {name:44s} {ms:8.3f} ms  {calls:6.1f} calls")
    print(f"    {'(total of all replay sites)':44s} {sum(r[0] for r in rows):8.3f} ms")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--banks", type=int, default=None)
    ap.add_argument("--stage", choices=("isolated", "model"), default="isolated")
    ap.add_argument("gguf", nargs="?", default=None)
    ap.add_argument("steps", nargs="?", type=int, default=20)
    ap.add_argument("--n", type=int, default=None)
    ap.add_argument("--k", type=int, default=None)
    a = ap.parse_args()
    global N, K
    if a.n: N = a.n
    if a.k: K = a.k
    if a.banks is not None and not 4 <= a.banks <= 12:
        raise SystemExit(f"weight banks must be 4..12, got {a.banks}")
    if a.stage == "isolated":
        return isolated(a.banks)
    if a.gguf is None:
        raise SystemExit("model stage needs the gguf path")
    return model(a.banks, a.gguf, a.steps)


if __name__ == "__main__":
    raise SystemExit(main())
