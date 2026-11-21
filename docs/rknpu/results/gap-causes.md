# Why the reference reaches 153.20 ms/token and this tree does not (yet)

Short answer: both trees issue int8 GEMMs on the same driver, but their kernels are **not
identical**: 33 vs 31 decode-geometry C kernels, 3209 vs 3301 instructions, one shared name in 31/36,
and the reference's int8 linear exports as a one-line stub, so it has never been compared. The
same-geometry `2560×4096` row (347.9 us there, 401.4 here) is direct evidence that the programs or
their invocation differ; the "registers byte-identical 31/31" result is within this tree, not
cross-tree. What is documented is that the reference's decoder runtime issues a **fixed per-layer
shape plan**: 203 submits per token, one per GEMM, with gate/up and
qkv+alpha/beta pre-fused, and its `2560×4096` GEMM streaming at ~30 GB/s. This tree derives shapes at
runtime through a generic fused-Linear wrapper: 259 submits, K re-tiled at 4096, and 26.1 GB/s on
that same GEMM. The difference is the orchestration and one command geometry, not the kernel ISA. Every millisecond of the gap is one of those three
specialisations, and all three are userspace.

| | value | source |
| --- | --: | --- |
| **current decode, this tree** | **158.021 ms/token** | `steady-fused2/report.json`, trials 158.02/158.14/157.86, `problems []`, `valid True`, 12,789 submits |
| previous certified base (pre-grouping) | 159.295 ms/token | `steady-clean8/report.json` |
| **reference decode, validated** | **157.345 ms/token** (6.3555 tok/s median) | `candidate-retime-20261117-qwen35-4b/receipt.json` (`timing_validity=PASS`, `COMPLETE`) + `benchmark.json`, 1+3, ctx 512, `taskset 4-7`, NPU 1 GHz / DDR 2112 |
| **gap, protocol-matched (1+3, ctx 512, 128 prompt / 64 gen)** | **+0.923 ms (1.00586x)**: ours **158.268** (6.3184 tok/s) vs 157.345 | `steady-refproto/report.json`; our trials 6.3382/6.3006/6.3184, temps 72.1-76.7 C, 203 submits/token, `problems []` |
| gap, certified 3+3 vs the validated reference | +0.676 ms (1.0043x) | `steady-fused2` (158.021) |
| **matched pair: ours vs the artifact (1+3, ctx 512, 128/64)** | **+0.462 ms (1.00294x, 0.29%)**: ours **157.806** (6.3369 tok/s, trials 6.2879/6.3421/6.3369, 72.1-76.7 C) vs 157.344 (69.3-76.7 C) | `steady-hot-our/report.json` |
| **same-session ABBA** (ours vs the reference runner, 1+3) | ours/ref **1.05714** and **1.05989** (-9.0 / -9.5 ms): our 6.3371/6.3326 tok/s vs the runner's 5.9945/5.9747 | `abba-same-session.md`, `ab-our-1/2`, `ab-ref-1/2` |
| our own repeatability at this protocol | 6.3184 vs 6.3369 median = **0.29% spread**; the artifact's own trials span 0.54% | so a 0.29% gap is inside both arms' repeatability |
| reference tree, recorded argv, reproduced today | **5.9992 tok/s (166.689 ms/token)** | `ref-repro/benchmark.json`: trials 5.9992/6.0005/5.9864, 12,789 submits, rc 0, clocks pinned -- but at **77.6-83.2 C** vs the artifact's 69.3-76.7 C, so it is not a like-for-like target comparison; it shows the number is strongly state-dependent |
| 153.20 (the figure this document previously used) | superseded | a headline-table number; its gated artifact says 157.345 (mistake.md M134) |

The decomposition below uses **one** reference artefact, `results/ref-profile/report.json`
(`native_execution.decode.profile`, per-token means of `ms/calls/46`), and one of ours,
`results/decode-kernels-512/capture.json` plus `results/steady-census-split.log`. Other reference
totals in the tree (136.57, 138.00, 138.66) come from different captures or different sums; they are
not mixed in here.

## Cause 1 — 56 extra submits per token

| group | reference | ours | extra submits |
| --- | --- | --- | --: |
| gate/up | `18432` × 32 | `9216` × 32 × 2 | **+32** |
| GDN recurrent group | `12352` × 24 | `12288` × 24 **+** `64` × 24 | **+24** |
| ffn_down `2560×4096` | 96 | 96 | 0 |
| ssm_out `2560×1024` | 32 | 32 | 0 |
| lm_head `24384` vs `24576` | 10 | 10 | 0 |
| `10240` + tail | 9 | 9 | 0 |
| **total** | **203** | **259** | **+56** |

`12352 = 8192 + 4096 + 32 + 32`: the reference folds qkv, gate, and alpha/beta into one submit per
GDN layer. **Landed and measured:** both groupings are implemented, bitwise-gated (`GATE OK`, `max|diff| 0`),
and the submit count is now **203/token**, matching the reference exactly (12,789 = 203 x 63 in
`steady-fused2`). The median moved **159.295 -> 158.021** (-1.27 ms against the certified base; the
same-session control is not fully valid, so the paired figure is 1.3-1.7). The earlier 1.4-2.1 ms
projection was therefore high; the measured effect is at its upper bound only if the control's clean
trials (159.74) are used as the base.

## Cause 2 — WITHDRAWN: the `2560×4096` row is at parity under identical conditions

The attribution below (+4.58 ms, "theirs 347.9 us, ours 401.4") does **not** survive a paired
measurement. Under one session and pinned clocks, the reference's own runtime (`~/tinygrad`,
`RockchipMatmul`, built from a 40-byte descriptor for m=1, n=2560, k=4096) and ours were alternated
`ref, our, our, ref`:

| arm | submit median | range | rate |
| --- | --: | --: | --: |
| reference runtime | 409.1 us | 406.9-412.7 | 25.6 GB/s |
| ours | 406.4 us | 404.5-409.8 | 25.8 GB/s |
| ours | 407.2 us | 404.2-410.1 | 25.8 GB/s |
| reference runtime | 409.6 us | 407.2-420.0 | 25.6 GB/s |

Ours is ~0.6% **faster** on the exact submit. The 347.9/366.0 us figures come from a profile taken in
a different state (different capture, adaptive governors), and this board has a documented bimodal
memory state; they are not reproducible today. Artefact: `results/shape-pair/abba.log`,
`extra/rockchip/probe_ref_shape.py`, `probe_our_shape.py`.

**Consequence:** the +4.58 ms row is withdrawn from the decomposition. The remaining +4.82 ms
(158.021 vs 153.20) is **unattributed**; the candidates left are host work (their profile 14.86 ms vs
our ~17) and the possibility that the published 153.20 was taken in a faster state than this board is
in now. The text below is the withdrawn derivation, kept only to show what was believed.

This is the largest row and the one that decides the gap.

| label | calls/token | µs/call | ms/token |
| --- | --: | --: | --: |
| ref `ROCKCHIP:…_2560_4096` | 65 | **347.9** | 22.61 |
| ref `ROCKCHIP:1:…_2560_4096` | 31 | **366.0** | 11.35 |
| ref total | **96** | 353.7 (mean) | **33.96** |
| ours | **96** | **401.4** | **38.54** |
| **delta** | | | **+4.58** (65×53.5 + 31×35.4) |

Each call moves 10.49 MB of weights. Ours streams at 26.1 GB/s; theirs at ~30.

**It is not the shape.** Both trees issue the same `n=2560, k=4096`, 96 times, one submit per call
(their 203 = 32+24+96+32+10+9). There is no shape difference to copy here. Nor is every 4096-deep
call slow: the m=64 prefill rows at that depth are not, so the deficit is specific to
`m=1, n=2560, k=4096`.

**It is not the board.** Our own 2048-deep submit on the same width measures **176.7 µs for
5.24 MB**, i.e. **29.7 GB/s** — two of them (353.4 µs) land within 1.6 % of the reference's 347.9.
The rate is reachable on this silicon and this driver.

**Ruled out by measurement**, so it cannot be the cause: NPU clock (1 GHz under load, 63/63 samples),
weight placement (2 MB-aligned vs offset, 400–402 vs 394 µs), registers (byte-identical, 31/31),
ioctl overhead (1.4 %), IOMMU domains (capacity-only). The reference's int8 linear exports as a
one-line stub, so its command descriptor is the one thing the export does not contain.

**The workaround that does not need the descriptor:** split each 4096 tile into two 2048 submits that
share one full-depth scale, sum the int32 planes, dequantise once. Proven byte-identical at kernel
level, at fp32 and fp16, with `k_offset=4096`, and for a whole `NPULinear` on vs off
(`max|diff| 0`). It still fails the in-model bitwise gate; the failure has the same signature across
two different deliveries, so the defect is in how the model uses the path, not in the arithmetic.
Until that is fixed, the 4.58 ms is not delivered.

## Cause 3 — host work scales with the call count

Ours runs ~17 ms of host per token. From the one reference artefact this document uses,
`ref-profile/report.json`: device 137.106 + CPU 14.860 + copies 0.619 = **152.585 ms/token**. (The
138.66 / 14.95 / 0.61 / 154.22 figures belong to a different capture family and are not mixed in
here.) Fewer calls means fewer quantise / dequantise /
cache-sync pairs. This is a consequence of Cause 1, not an independent defect, which is why the two
must not be added twice.

## What copying the reference's shapes can and cannot fix

| reference choice | copyable? | value |
| --- | --- | --- |
| gate/up `18432` | **yes** — one concat, exact | ~0.2 device, ~0.7 with host |
| qkv+gate+alpha/beta `12352` | **yes** — one concat, exact | ~0.7, mostly host |
| `2560×4096` | **no** — already identical | 0; the difference is inside the command |
| lm_head `24384 + 4480` vs `24576×10` | yes, minor | ~0.4–0.6 at matched rate |

## The arithmetic to 153

| step | delta | total |
| --- | --: | --: |
| certified now | — | **159.295** |
| `2560×4096` split (proven exact, gate pending) | −4.58 | 154.72 |
| gate/up `18432` | −0.71 | 154.01 |
| alpha/beta into `12352` | −0.5 | 153.5 |
| exactly 153.20 | needs ~0.3 of the lm_head row (+0.63, no mechanism) | 153.2 |

## Measured after the two groupings (first win since certification)

| arm | median | submits/token | valid | notes |
| --- | --: | --: | --- | --- |
| certified baseline | 159.295 | 259 | True | `steady-clean8` |
| same-session control (flags off), **valid** | **160.505** | 259 | **True** | `steady-nofuse4`: 160.50 / 160.30 / 161.34, `problems []`, cooled start 51.8 C |
| same-session control (flags off), earlier, invalid | 159.736 | 259 | False | 159.68 / 159.74 / 159.75; first trial tripped at 75 C |
| **groupings vs the valid control** | **-2.484 ms (1.0157x)** | 203 vs 259 | | fused 158.021 (valid) vs control 160.505 (valid), same protocol and band |
| **both groupings on** | **158.021** | **203** | **True** | trials 158.02 / 158.14 / 157.86, `problems []` |

Gain: **-1.27 ms against the certified 159.295**, or **-1.72 ms against the control's two clean
trials**. The control arm is not fully valid (one thermal trip), so the paired figure is 1.3-1.7 ms,
not a single number. Submits fell to 12,789 = 203 x 63, exactly the reference's 203/token, and both
groupings pass the bitwise gate.

The honest bound: **158.021 measured, and no measured mechanism accounts for the remaining 4.82.**
The split would still be worth ~4.6 ms *if the row were slow* — but the paired measurement says it is
not, so the split is no longer a route to 153 on this evidence. 153.20 may be a state-dependent
number from another harness; the only way to settle that is a full reference run under our protocol,
not more optimization. Nothing in any measurement shows 153.20 is unreachable; the
obstacle is that the split — the only mechanism large enough to matter — has an unexplained in-model
divergence.
