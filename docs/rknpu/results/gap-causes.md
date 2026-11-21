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
| certified decode, this tree | **159.295 ms/token** | `steady-clean8/report.json`, trials 159.30/159.35/158.91, `problems []` both levels |
| reference decode | **153.20 ms/token** | reference tree, published |
| gap | **+6.10 ms (1.0398x)**, `target_latency_met False` | |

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
GDN layer. At the measured ~25 µs fixed cost per submit (two-point fit, §5 of
`decomposition-vs-ref.md`), 56 submits are **1.4–2.1 ms**. Both groupings are exact by construction —
one fp32 scale per output row survives concatenation — so copying them is safe, not a numerical
trade.

## Cause 2 — the `2560×4096` GEMM is 26.1 GB/s here, ~30 GB/s there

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
(their 203 = 32+24+96+32+10+9). There is no shape difference to copy here.

**It is not the board.** Our own 2048-deep submit on the same width measures **176.7 µs**, i.e.
29.7 GB/s — two of them (353.4 µs) land within 1.6 % of the reference's 347.9. The rate is reachable
on this silicon and this driver; the 4096-deep command is what loses it.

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

Ours runs ~17 ms of host per token, the reference ~15.6 ms (device 138.66 + CPU 14.95 + copies 0.61
= 154.22, the reference's own decode-step total). Fewer calls means fewer quantise / dequantise /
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
| same-session control (flags off) | 159.736 | 259 | **False** | trials 159.68 / 159.74 / 159.75; the first tripped at 75 C |
| **both groupings on** | **158.021** | **203** | **True** | trials 158.02 / 158.14 / 157.86, `problems []` |

Gain: **-1.27 ms against the certified 159.295**, or **-1.72 ms against the control's two clean
trials**. The control arm is not fully valid (one thermal trip), so the paired figure is 1.3-1.7 ms,
not a single number. Submits fell to 12,789 = 203 x 63, exactly the reference's 203/token, and both
groupings pass the bitwise gate.

The honest bound: **~158.0 measured; ~153.5 with the split; 153.20 only if part of the lm_head row
closes too.** Nothing in any measurement shows 153.20 is unreachable; the
obstacle is that the split — the only mechanism large enough to matter — has an unexplained in-model
divergence.
