#!/usr/bin/env python3
"""Does the MERGE_SPLIT_K chain preserve the two-submit split exactly, and does it remove one submit?

The change under test: a shared-scale K split (`npu_linear._fused_split_pair`) normally issues TWO
`int8_task_plan` submits, each half writing its own int32 plane, summed by one host dequantise with
one row scale. With `MERGE_SPLIT_K` the two halves ride ONE `int8_task_plan_multi` chain (2 sources
x 3 cores = 6 bodies), `task_b` is None (so params[10] = 0) and the second submit is suppressed in
the emitted C (`submit_b = "" if (SKIP_SUBMIT or not key.split_k or key.split_merged)`).

What this measures, in ONE process, per geometry:
  1. the plan is built by the SAME helper the model calls, `NL._fused_split_pair`, not by
     hand-constructing `_FusedInt8Plan` -- so it cannot pass on a plan the model never builds.
     The `split_k=half` argument (and therefore MERGE_SPLIT_K) lives inside that helper.
  2. `NL.MERGE_SPLIT_K` is set before building each arm, and the two arms are asserted to be
     DIFFERENT plan objects with `split_merged` True/False. `split_merged` is a plan-time discovery,
     not part of `_fused_plan`'s cache key, and the key has no arm flag, so a second arm sharing the
     first arm's buffers would silently get the first arm's plan (measured: it did, before `build`
     forced them apart).
  3. the two fp32 outputs are compared for exact bitwise equality.
  4. submit count per call (`fused_stats[1]` delta) and median device time (`fused_stats[0]` delta),
     20 trials after 3 warm-ups. `fused_stats[0]` is the SUM of the ioctl spans inside one C call,
     so per call the split arm's figure is its two submits' total.

Depths: every NPU call here is k<=4096. The 5632 case is run as the model tiles it, a 4096-deep
tile plus a 1536-deep tail, never as one 5632-deep submit (k=9216-class submits wedge the board).

Usage:
  cd /home/orangepi/pr/tinygrad
  extra/rockchip/bench_guard.sh --wait 300
  DEV=CPU HALF=1 .venv/bin/python extra/rockchip/bench_splitk_merge.py
"""
from __future__ import annotations

import ctypes
import pathlib
import statistics as st
import sys

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2]))

from tinygrad import Tensor  # noqa: E402

from kernels.npu import npu_linear as NL  # noqa: E402

DEV = "ROCKCHIP"
WARMUPS, TRIALS = 3, 20
# (label, n, [(tile_k, k_offset), ...], k_activation): each tile is one `_fused_split_pair` call, the
# same tiling `NPULinear.__call__` produces for a 4096-deep K tile chain.
GEOMETRIES = [
    ("qwen2-0.5b ffn_down tile      | n=896  k=4864", 896, [(4096, 0)], 4864),
    ("ffn_down, 4096 + 1536 tiles    | n=2048 k=5632", 2048, [(4096, 0), (1536, 4096)], 5632),
    ("qwen2-0.5b ffn_down tile      | n=896  k=4096", 896, [(4096, 0)], 4096),
    ("no-name geometry              | n=1024 k=4864", 1024, [(4096, 0)], 4864),
]

# Held for the whole process: the CNA tiles and the activation must stay realized, or the device
# allocations behind their dma addresses move.
_ALIVE: list = []
# The split arm's dump buffer. `dump` is in `_FusedKey` (the merged arm leaves it None), and the
# kernel only ever writes to it, so this changes no arithmetic. See `build`.
_DUMPS = (ctypes.c_float * 8192)(),


def make_tile(rng, n: int, k: int) -> tuple[Tensor, Tensor, Tensor]:
    """The packed pair `_fused_split_pair` takes: two k/2-deep CNA tiles sharing ONE row scale."""
    W = Tensor((rng.standard_normal((n, k)) * 0.05).astype(np.float32))
    tiles = NL.pack_weight_int8_ktiles(W, DEV, k // 2)
    if len(tiles) != 2:
        raise RuntimeError(f"k={k} did not split into two halves: {[t[0] for t in tiles]}")
    (_, a, sa), (_, b, sb) = tiles
    if sb is not sa:
        raise RuntimeError("the two halves must share one scale object, else this is not the split path")
    return a.realize(), b.realize(), sa.realize()


def param(plan, slot: int) -> int:
    """`params[slot]`, read out of the plan's CPU parameter block."""
    return ctypes.c_uint64.from_address(plan.params.buffer._buf + slot * 8).value


def build(x_t: Tensor, n: int, tiles: list, weights: dict, merge: bool) -> list:
    """One plan per K tile, built by the model's own helper with MERGE_SPLIT_K set first.

    `_fused_plan`'s cache key has no arm flag -- `split_merged` is only discovered while building --
    so two arms differing in MERGE_SPLIT_K but sharing buffers would return the FIRST arm's plan and
    the second arm would silently measure the first. `private` IS in the key and nothing else has to
    differ, but a private plan carves from the build arena instead of the shipped payload/plane
    pools, so the split arm instead takes a per-arm dump buffer (also in the key, and write-only).
    The merged arm is built exactly as the model builds it: private=False, dump_buf=None.
    """
    NL.MERGE_SPLIT_K = merge
    plans = []
    for tile_k, k0 in tiles:
        wA, wB, scales = weights[tile_k]
        plans.append(NL._fused_split_pair(x_t, wA, wB, scales, n, DEV, 1, k_offset=k0,
                                          private=not merge,
                                          dump_buf=None if merge else _DUMPS[0], build_only=True))
    return plans


def run(x_t: Tensor, plans: list) -> np.ndarray:
    # Two K tiles are summed in fp32 by the graph, exactly as NPULinear does (`acc + piece`).
    outs = [p(x_t).realize() for p in plans]
    return (outs[0] if len(outs) == 1 else outs[0] + outs[1]).numpy()


def measure(dev, x_t: Tensor, plans: list) -> tuple[float, float]:
    """(submits per model call, median device us per model call)."""
    for _ in range(WARMUPS):
        run(x_t, plans)
    subs, us = [], []
    for _ in range(TRIALS):
        s0, c0 = int(dev.hw.fused_stats[0]), int(dev.hw.fused_stats[1])
        run(x_t, plans)
        nsub = int(dev.hw.fused_stats[1]) - c0
        ns = int(dev.hw.fused_stats[0]) - s0
        subs.append(nsub / len(plans))
        us.append(ns / 1e3 / len(plans))
    if len(set(subs)) != 1:
        raise RuntimeError(f"submit count per call varies across trials: {sorted(set(subs))}")
    return subs[0], st.median(us)


def main() -> int:
    dev = NL._device(DEV)
    rng = np.random.default_rng(7)
    rows: list[tuple] = []
    for label, n, tiles, k_act in GEOMETRIES:
        print(f"\n=== {label} ===", flush=True)
        # k_act is the ACTIVATION's depth. `_fused_split_pair` takes the tile depth from the weight
        # (`k = 2 * wA.shape[1]*32`), so a 4864-wide Linear quantises over 4096. Only tiles are
        # weights, and only tiles are submitted.
        if any(tile_k > 4096 for tile_k, _ in tiles):
            raise RuntimeError(f"refusing an NPU call deeper than 4096 ({tiles}, activation k={k_act})")
        if sum(tile_k for tile_k, _ in tiles) > k_act:
            raise RuntimeError(f"tiles {tiles} are deeper than the activation {k_act}")
        x_t = Tensor((rng.standard_normal((1, k_act)) * 0.3).astype(np.float32)).contiguous().realize()
        weights = {tile_k: make_tile(rng, n, tile_k) for tile_k, _ in tiles}
        _ALIVE.extend((x_t, *weights.values()))

        merged = build(x_t, n, tiles, weights, True)
        split = build(x_t, n, tiles, weights, False)
        if any(a is b for a, b in zip(merged, split)):
            raise RuntimeError("the two arms share a plan object: the plan cache returned the first "
                               "arm's plan, so the second arm would not measure MERGE_SPLIT_K")
        km, ks = merged[0].key, split[0].key
        print(f"  key merged: split_k={km.split_k} split_merged={km.split_merged} tasks={km.tasks}"
              f" | split: split_k={ks.split_k} split_merged={ks.split_merged} tasks={ks.tasks}", flush=True)
        if not (km.split_merged and not ks.split_merged):
            raise RuntimeError("MERGE_SPLIT_K did not select the intended plans: "
                               f"merged.split_merged={km.split_merged} split.split_merged={ks.split_merged}")
        if km.tasks != 2 * ks.tasks:
            raise RuntimeError(f"merged chain has {km.tasks} tasks, split chain {ks.tasks}: not 2x")
        for plan, tag in ((merged[0], "merged"), (split[0], "split")):
            if (p10 := param(plan, 10)) != (0 if tag == "merged" else p10 or -1):
                raise RuntimeError(f"{tag} plan params[10] = {p10:#x}, expected "
                                   f"{'0 (no second chain)' if tag == 'merged' else 'a task address'}")
            print(f"  params[10] {tag}: {p10:#x}", flush=True)

        # A/B/B/A on the values first: both orders must agree with each other, or nothing is a gate.
        out_m, out_s = run(x_t, merged), run(x_t, split)
        out_m2, out_s2 = run(x_t, merged), run(x_t, split)
        for o, tag in ((out_m2, "merged#2"), (out_s2, "split#2")):
            if not np.array_equal(o.view(np.uint8), out_s.view(np.uint8)):
                raise RuntimeError(f"{tag} differs from split#1 -- the runs are not reproducible, so the "
                                   "comparison below would be meaningless")
        eq = np.array_equal(out_m.view(np.uint8), out_s.view(np.uint8))
        nbad = int((out_m.view(np.uint8) != out_s.view(np.uint8)).reshape(4, -1).any(axis=0).sum())
        maxd = float(np.abs(out_m.astype(np.float64) - out_s.astype(np.float64)).max())

        times_m, times_s = [], []
        for _ in range(2):  # ABBA, twice: the pair ratio cancels the thermal drift
            times_m.append(measure(dev, x_t, merged)[1])
            times_s.append(measure(dev, x_t, split)[1])
            times_s.append(measure(dev, x_t, split)[1])
            times_m.append(measure(dev, x_t, merged)[1])
        sub_m, sub_s = measure(dev, x_t, merged)[0], measure(dev, x_t, split)[0]
        med_m, med_s = st.median(times_m), st.median(times_s)
        print(f"  bitwise={eq} differing={nbad} max|diff|={maxd:g}"
              f" | submits/call {sub_m:g} vs {sub_s:g}"
              f" | device {med_m:.1f} vs {med_s:.1f} us/call | ratio {med_m/med_s:.4f}"
              f" | spread merged {min(times_m):.1f}-{max(times_m):.1f}"
              f" split {min(times_s):.1f}-{max(times_s):.1f}", flush=True)
        rows.append((label, eq, nbad, maxd, sub_m, sub_s, med_m, med_s, med_m / med_s))

    print("\n| geometry | bitwise equal? | differing elements | max abs diff | submits/call merged vs split"
          " | device us/call merged vs split | ratio |")
    print("| --- | --- | --- | --- | --- | --- | --- |")
    for label, eq, nbad, maxd, sm, ss, um, us_, r in rows:
        print(f"| {label} | {'YES' if eq else 'NO'} | {nbad} | {maxd:g} | {sm:g} vs {ss:g}"
              f" | {um:.1f} vs {us_:.1f} | {r:.4f} |")
    bad = [r for r in rows if not r[1] or r[5] - r[4] != 1]
    print(f"\n{len(rows) - len(bad)}/{len(rows)} geometries: bitwise-equal, exactly one submit removed")
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
