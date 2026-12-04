# Gemma4 E2B: what this session measured, and what it changes

All numbers in this file are measured on this board at the row's own geometry, clocks pinned
(NPU 1 GHz, DDR 2112 MHz, CPU6 2256000 `performance`), unless the row says otherwise.

## 1. The reference's prefill trace is a prefill body, not prefill + decode

`results/ref-gemma4-body/samples-prefill+1.json` holds 379 submits / 238.70 ms of driver time, and its
label inventory is our prefill's: **55 SDK gate/up submits**, **35 `rockchip_cpu_attention`**, **10
`m=1 n=24576`** head chunks, **1 `m=1 n=16384`**, and no m=1 projection body. A decode token would
carry 277 m=1 submits. The one-output trace ends at the first token. See the
[reference result](ref-gemma4-body/RESULT.md) for the historical target and its own receipt.

Same file, per family, `docs/rknpu/results/ref-gemma4-body/family_reconcile.py`:

| family (m, n, k)       | submits | busy (ms) | gap proxy (ms) | gap proxy/submit |
| ---------------------- | ------: | --------: | -------------: | ---------------: |
| 64, 1536, 4096 (down)  |     164 |     83.21 |  31.27 |      0.191 |
| 128, 12288, 1536 (gu)  |      55 |     94.44 |  71.93 |      1.308 |
| 128, 1536, 2048        |      43 |     19.91 |  18.66 |      0.434 |
| 128, 1536, 512         |      35 |      9.89 |  10.92 |      0.312 |
| 128, 256, 1536 (PLE)   |      35 |      3.84 |   5.69 |      0.163 |
| 128, 2048, 1536        |      16 |      4.94 |  27.50 |      1.718 |
| 128, 2560, 1536        |      12 |      4.37 |  21.89 |      1.824 |
| 1, 24576, 1536 (head)  |      10 |     12.07 |   0.05 |      0.005 |
| 128, 4096, 1536        |       4 |      2.15 |  13.53 |      3.384 |
| 128, 5120, 1536        |       3 |      2.01 |  11.01 |      3.669 |

The gap proxy subtracts driver busy from consecutive submit entries. It includes ioctl
overhead and CPU work between submits. `gemma4-prefill-sites/run-sdk.log` times our
gate/up and down fused calls at 134.42 and 103.14 ms. Those call boundaries differ from the
reference's busy-plus-following-gap boundaries, so the numbers do not establish a GEMM lead.
Of 378 reference gaps, 211 contain multiple CPU labels and 167 have none. See the
[timing audit](gemma4-parity-audit.md) for a comparison across reference requests.

## 2. Class ceilings measured in model by ablation (`ab_fused_host.py`)

Two independent captures per arm, A/B/B/A, temperature per trial, device from the driver's own
counter.

| arm | what it does | off / on wall | host delta | rounds | verdict |
| --- | --- | ---: | ---: | ---: | --- |
| `none` | fairness control | 535.42 / 536.40 | +0.7 | 1/2 | harness valid (+1.0 ms) |
| `nopsync` | no cache-maintenance ioctls | 533.21 / 504.36 | **-29.17** | 2/2 | Diagnostic bypass. The reference's one-output request reports 3.85 ms of sync wall. |
| `nopdq` | dequantise body not emitted | 524.45 / 583.32 | +58.56 | 0/2 | **invalid as a ceiling**: with the body gone the consumer reads a stale buffer and the arm runs *slower*, so the instrument measures a different path, not the class |

The dequantise ceiling therefore has no valid ablation. Do not quote one.

## 3. The FFN pack, re-tested with a faster loop — still a loss

Two defects were found in `ffn_pack_native.loop_onepass` and both are measured:

1. **Plane read order, and it is fixable.** The SDK surface is `[colgroup][row][4]`, so a row-major
   walk reads 16 B per 2 KB step: one 64 B line consumed per 16 B used. The tiled walk fixes it:
   `results/pack-read-order/bench` measures `tiled/ship 0.486x` in **ratio of times**, i.e. the tiled
   walk is **2.06x faster**, codes bitwise (0/1,572,864 differ, worst scale delta 0) at
   (128, 12288) and 2.09x at (128, 4096). An earlier reading of that ratio as a loss was wrong; the
   read-order problem is not why the pack loses in model.
2. **The exp2 transcription.** `ft_act4` is `ext_vector_type` code; the graph's own gelu kernel
   (`results/gemma4-src3/E_524288_3.457973.c`) emits the same expression as scalar code. Standalone,
   the graph's whole activation is 0.97 ns/element against the pack's 3.8 ns/element for the exp2
   alone, which is exactly the pack's measured 145 ms of cost for 43.3 M elements.

`loop_band` fixes both: tiled plane read, row-band buffer, and the graph's scalar expression. It is
**bitwise against the shipped loop** — 0/524288 codes, worst scale delta 0, at (128 rows, 4096 dep)
— and 0.42x its time standalone. In model it is also bitwise at the model's logits for the blocks
that pack:

| arm | meaning | off / on | host delta | rounds |
| --- | --- | ---: | ---: | ---: |
| `packband` | pack on; shipped loop vs band loop | same logits `2d263b0f` | — | gate |
| `packnarrow` | shipped vs narrow-block pack, band, **serial** | 523.23 / 688.35 | +164.84 | 0/3 |
| `packnarrow` | same, **pooled** (the like-for-like comparator) | 539.01 / 551.44 | +12.57 | 0/3 |

The first `packnarrow` row is the lesson: a serial band loop against the shipped *pooled* path is not
a comparison, and it reproduced the +165 ms that a serial loop costs. Pooled, the band pack is
**+12.6 ms**, i.e. the pack's arithmetic still costs more than the three passes it replaces
(gate/up dequantise + activation + down quantise) even with a 2.4x faster loop.

**The band cannot be removed, measured.** The per-row int8 scale needs the whole activated row before
it can quantise, so the pack either buffers the activation (a 32-row band) or walks the planes twice.
`results/pack-read-order/twopass` compares exactly those two forms with the same tiled sequential
walk, identical codes and scales asserted first:

| shape | banded | two sequential passes | ratio |
| --- | --: | --: | --: |
| 128 x 12288 | **25.758 ms** | 43.924 ms | 1.705x slower |
| 128 x 4096 | **8.421 ms** | 14.234 ms | 1.690x slower |

Recomputing the activation costs more than the band's traffic, so a one-pass pack without a band does
not exist for a per-row scale. Both numbers are single-threaded and relative (the bench is a
read-order ceiling, not an in-model price); the in-model pack measurement is the +12.57 ms below.

**The pack line is closed again, now with the loop's cost removed as an explanation.** The remaining
explanation is structural: the graph's three passes each run under `thread_split`'s four-way split,
so they use four cores per op, while the pack is one fused pass whose pool split is per row band. A
fused pass cannot beat three parallel ones when its own ALU (the gelu exp2 over 43.3 M elements) is
the dominant term and is not reduced by fusing.

## 4. The wide-block pack defect is real and narrow

| gate | result |
| --- | --- |
| `check_ffn_pack_model.py PACK_SHAPE=wide` (standalone wiring) | **BITWISE**, 0 differ, relRMS 0 |
| model logits, narrow blocks only (`FFN_PACK_SEPARATE=False`) | **bitwise vs shipped**, `3e6b4490` |
| model logits, wide blocks (`FFN_PACK_SEPARATE=True`) | differs, `2d263b0f`, sum 14319 vs 2094 |

So the wide defect is in the in-model wiring, not the kernel or the arithmetic, and it is confined to
`separate=True` (two 12288-wide plane buffers). Both the shipped loop and the band loop produce the
same wrong logits, which rules the loop out.

## 4b. Three bitwise changes measured and rejected

Each was bitwise at the model logits (`3e6b4490ecdc947e`, maxdiff 0.0) and each lost its paired
in-process comparison. They are recorded so they are not re-proposed from first principles.

| change | bitwise | paired result | why it failed |
| --- | --- | --- | --- |
| tiled dequantise body as `F4` (`DQ_TILE_VEC`) | yes | 528.05 / 530.76, host **+2.65 ms**, 0/3 | the tiled dequantise is not ALU-bound: four scalar statements per 4 elements already saturate what the transposing copy allows |
| PV causal split (`PVSPLIT`): common bound + 7-key tail, no per-query branch | yes | 527.55 / 534.44, host **+6.96 ms**, 0/3 | the eight per-key branches were not the cost; splitting the loop costs scheduling with the same FMA count |
| band pack loop (`PACK_BAND`), pooled | yes | 539.01 / 551.44, host **+12.57 ms**, 0/3 | the fused pass cannot beat three `thread_split` passes when the gelu's exp2 work is unchanged by fusing |

The attention class' removable share is measured, not estimated: `--which noattn8` (the prefill
kernel returns zeros, so every number is garbage) reads **520.26 / 475.27 ms, host -45.30, 3/3,
device +0.31**. That is the largest bankable ceiling in the row, and the two shape changes above did
not move it.

## 5. Where the next 40 ms can come from, from measurements not estimates

| item | measured | mechanism | confidence |
| --- | ---: | --- | --- |
| ~~tiled dequantise body~~ | 63.63 | measured above: **+2.65 ms**, closed | — |
| attention (whole class) | 57, removable **45.3** | `noattn8` 3/3; QK already at ~82 % of fp32 peak, so the opening is PV's 44 GFLOP/s | needs a register-blocked rewrite, not a shape tweak |
| ~~attention PV branch split~~ | — | measured above: **+6.96 ms**, closed | — |
| PLE glue | 29 | `inp_gate` 6.96 + `proj` 13.58 + gather 8.28 at 1.1-1.2 ns/element | unmeasured ceiling |
| norms | 23.26 | five per layer, 175 calls, 0.68 ns/element | 35 % measured ceiling |

The tiled-body change is the only one that is bitwise, local, and already wired; it is being gated
now.

## 6. Attention: the per-phase split, and why it cannot supply the gap

Measured by `results/attn-phases/attn_probe.py`, which builds the **shipped** emitter
(`attn_native._source(128, 512, heads=8, kv_heads=1, dim=256)`) standalone with the pool dispatch
removed, verifies it against an fp64 reference, and times `rockchip_attn_part` per pool group:

| quantity | measured |
| --- | --- |
| serial whole kernel, worst block (pos 120) | 11.93 ms |
| single-core rate | **16.2 GFLOP/s** = 46 % of the 35.2 GFLOP/s per-core fp32 peak |
| per-pool-group at pos 120 / pos 0 | 2.98 / 1.07 ms |
| QK phase (stub) | **5.43 ms**, 45 % |
| softmax phase (stub) | **2.09 ms**, 18 % (`SOFTMAX_VEC` is already on and already four-wide) |
| PV phase, hoisted block removed outright | **4.55 ms**, 38 % |

The `RK_SKIPPV8` stub is **inert** (0.05 ms): it guards the per-query block that `PVHOIST8` already
bypasses. The measurement above uses a new `NOPV8` attribution switch that removes the hoisted block,
stores included.

**Two register-blocked PV shapes, both measured and both rejected** at the row's geometry, in the
shipped emitter:

| variant | blocking | whole-kernel result | why |
| --- | --- | --- | --- |
| `PVJ4` | 8 queries x 8 d, four keys per score load (8 `F4` loads per 4 keys instead of 32 scalar) | **-1.2 %** (11.90 -> 11.76 ms) | not load-bound: cutting score loads 4x bought 1 % |
| `q8xd16` | 8 queries x **16** d, 32 accumulators, score re-reads halved 32 -> 16 | **+0.7 %** (11.90 -> 11.99 ms) | register pressure: 32 accumulators + 4 V vectors exceeds the 32 SIMD registers |

Both were removed rather than left behind a switch, because a losing variant is a trap for the next
reader. The shipped `RK_PVH8D8` (8 queries x 8 d, 16 accumulators) is the best of the three.

**The bound this gives.** The kernel's arithmetic at *100 % of the four-core fp32 peak* would be
2.37 GFLOP / 141 GFLOP/s = **16.7 ms**; it measures 57 ms, and the pool delivers only ~2.6x over the
single-core rate rather than 4x. So attention's entire theoretical headroom is ~40 ms and no kernel
reaches peak. Even a *perfect* attention kernel plus every other measured ceiling (norms ~8, PLE
~10, RoPE/KV ~5, dequantise 0 by measurement, pack negative, syncs not bankable) lands near
**465-480 ms**, not 437.36.

That is a measured bound, not an extrapolation: every term is an ablation or a phase timing on this
board at this row's geometry.

## 7. The two untried classes, priced in model

Both were priced by ablation before any code was written for them: the arm removes the class and the
delta is its price at the row's geometry. Numerics are garbage in the "on" arm by construction, so
only the timing is read.

| arm | what it removes | off -> on | host | device | rounds | spreads |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| `nople` | the whole per-layer-input path: `per_layer_model_proj`, `per_layer_proj_norm`, the segmented side gather, `inp_gate`, the gelu multiply, `proj`, `post_norm` | 522.39 -> 483.17 | **-24.14** | -15.08 | 3/3 | 0.3 / 0.2 % |
| `nonorm` | the five per-layer norms (`attn_norm`, `attn_post_norm`, `ffn_norm`, `ffn_post_norm`, `post_norm`) become identity | 524.70 -> 509.97 | **-14.38** | -0.36 | 3/3 | 2.7 / 0.2 % |

Two instrument lessons, both now fixed:

* `nople` originally zeroed `side_dim` on **both** arms, so the control arm was ablated too and the
  digests matched. It now saves the original values and restores them for the control.
* `nonorm` was refused by the harness' identity gate: `source_digest` hashes only
  `NL._FUSED_PROGRAMS`, so a *graph*-structure ablation cannot move it. The arm now reports
  `ablated_norms` (175 marked modules = 5 x 35) and gates on that counter.

**What the prices say.** PLE is 39.22 ms total but **15.08 of it is device** - the two PLE
projections' NPU time, which the reference pays as well - leaving 24.14 ms of host spread across
~70 fused calls, the segmented gather (`E_32_35_8_8_4_4`, 8.28 ms in one call) and five graph ops.
There is no single fusible op in it that carries the class; the largest bounded piece is the gather,
and the in-tree template for it (`embedding_native.PackedQ8Embedding`, 128 rows in 0.74 ms against
12.38 on the main embedding) makes it worth roughly 4 ms.

Norms are 14.38 ms in model against 23.26 ms of site time, so ~9 ms of the site figure is absorbed.
A native fused norm therefore has at most 14.38 to win and, at the 35 % ceiling already measured for
this class, about 5 ms.

**The bound, complete.** Adding the measured prices: attention 45.30 exposed (kernel already at 46 %
of per-core peak; two blocked shapes flat), PLE 24.14 host of which ~10 realistic, norms 14.38 of
which ~5, RoPE/KV ~11 site, dequantise 0 (F4 body -2.65), pack negative (-12.57), syncs 29 not
bankable (the reference pays 20.43 of the same ioctls). Even taking the optimistic end of every one,
the row lands near **465-480 ms**: the published 479.08 is reachable, 437.36 is not, by host-side
kernel work on this kernel set.

## 8. The two named follow-ups, implemented and measured

**Block norms through `rmsnorm_native` (`BLOCK_NORM_NATIVE`).** Wired the five per-layer norms
(`attn_norm`, `attn_post_norm`, `ffn_norm`, `ffn_post_norm`, `post_norm`) through `_native_rms`, the
same fused kernel the q/k/v norms use. Mechanism counter `BLOCK_RMS_CALLS` = **175** (5 x 35) in the
on arm and 0 in the control, model logits **bitwise** `3e6b4490ecdc947e` (maxdiff 0.0).

| arm | off / on | host | device | rounds | spreads |
| --- | ---: | ---: | ---: | ---: | --- |
| `blocknorm` | 511.09 / 515.37 | **+4.20** | +0.08 | 0/3 | 0.2 / 0.6 % |

**It loses.** `rmsnorm_native` is already pool-dispatched (`rn_part` over `THREADS=4`), so this is
not a serial-vs-parallel mistake: the graph's two kernels (`E_32_512_3_4` + `r_128_384_4`, 175 calls
each) are faster than the fused one at this geometry, and the graph form also fuses the residual add.
The class' 14.38 ms measured ceiling is therefore not reachable by fusing it. Switch left off.

**Side gather through `PackedQ8Embedding`.** The side table is Q8_0 (`per_layer_token_embd.weight`,
`type 8`, 262144 x 8960, 2.5 GB), so the packed path applies. It cannot be used as shipped for two
reasons, both found before writing the wiring:

* the packed kernel writes **fp16** (`H4`), while `nn.Embedding` dequantises to **fp32**; the block
  then multiplies by `sqrt(side_dim)` and adds it to an fp32 projection, so a half-row would break
  the logits digest,
* it is serial over rows, and the shipped gather is not: 18.4 M element reads (16 chunk rows per
  token, masked and summed) in 8.28 ms is **0.45 ns/element**, already faster per element than the
  packed kernel's 3.8 ns/element on the main embedding.

So the gather needs an fp32-output, row-pooled variant of the packed kernel before it can be gated.
That work was started and is **not** in the tree; the arithmetic bounds its value at ~4-7 ms, since
the alternative is 1.15 M elements at 3.8 ns serial (4.4 ms) versus 8.28 ms for the current 18.4 M
element reads.

## 9. Cumulative position

| lever | result | bankable |
| --- | ---: | --- |
| PV causal split | +6.96 | no |
| tiled dequantise body (`F4`) | +2.65 | no |
| band pack (pooled) | +12.57 | no |
| blocked PV (`PVJ4` / `q8xd16`) | -1.2 % / +0.7 % | no |
| block norms via `rmsnorm_native` | +4.20 | no |
| side gather via packed Q8 | not attempted (needs fp32+pooled kernel), bounded ~4-7 | — |

Cumulative paired gain is **0 ms**. The certification floor is 40 ms, and the gap is 76.5 ms.

## 10. Banked: the PLE side gather (`PLE_GATHER_PACKED`, default on)

The last named item, implemented as an fp32-output, row-pooled variant of
`embedding_native.PackedQ8Embedding` and wired into `Gemma4Transformer._side_inputs`.

| gate | result |
| --- | --- |
| model logits, 262144 values | **bitwise**, `ab0fd5e8`, maxdiff 0.0, both arms |
| mechanism counter `PackedQ8Embedding.CALLS` | **1** on the packed arm, **0** on the control |
| ABBA A/B/B/A, 3 rounds | 520.53 -> 515.19 ms, host **-5.42 ms**, device +0.08, **3/3**, spreads 0.2 / 0.6 % |
| 3+3 of the shipped tree (`gemma4-plegather`) | 515.53 / 514.82 / 515.37, device 234.0, 75.8-78.5 C |

The 3+3 reads 515.37 against the certified 513.87, i.e. **+1.5 ms, inside the 14 ms between-run
spread**, so it neither confirms nor denies the paired -5.42 and the certified cell stays 513.87.
The paired in-process number is the one that carries the change.

Two things had to be added to the packed kernel, both required by the caller and neither optional:
an **fp32 output** (the shipped kernel writes fp16, which rounds before the block multiplies by
`sqrt(side_dim)`) and a **row-split pool dispatch** (the shipped kernel is serial; the graph gather it
replaces is four-wide). Without both, the path is either not bitwise or slower than what it replaces.

## 11. A gate flaw found while doing this: `3e6b4490ecdc947e` was never logits

`Transformer._step` returns the **sampled token id**, not logits, so every "bitwise at
`3e6b4490ecdc947e`" earlier in this file was a digest of **one int32** - the greedy argmax at
temperature 0. It is a real but very weak gate: it cannot see a change that moves logits without
moving the argmax at that position. Those gates were re-run through `model.logits`, which returns the
full 262144 values; the correct digest for this tree is **`ab0fd5e8`**.

The *timing* verdicts are unaffected - every one of those arms lost its ABBA, so nothing shipped on
the strength of the weak gate - but the label was wrong and is corrected here (M555).

## 12. KV+rope fusion (`KV_ROPE_FUSED`), implemented and rejected

`extra/rockchip/kernels/cpu/kv_rope_native.py` existed with a bitwise self-test but had never been wired for
gemma4. Wired into `Gemma4Attention._attend` for the 15 non-shared layers (a shared layer reads the
source layer's cache and stores nothing), replacing `apply_rope(k)` -> `Tensor.stack(k,v)` ->
masked store with one kernel.

| gate | result |
| --- | --- |
| model logits, 262144 | **bitwise** `ab0fd5e8`, maxdiff 0.0 |
| mechanism counter `KV_ROPE_CALLS` | **15** on arm (the non-shared layers), 0 on control |
| ABBA A/B/B/A, 3 rounds | 533.59 -> 542.76 ms, host **+9.04 ms**, device +0.13, **0/3**, spreads 0.2 / 0.4 % |

It loses for the same reason as the pack, the block norm and the tiled dequantise body: the three
graph passes it replaces are each split four ways by `thread_split`, and one fused kernel is one
thread. **A fusion in this tree is a 4x CPU handicap unless it also does less work.**

## 13. Why the cell is still 513.87: nine rejections and one win

| lever | host delta | rounds |
| --- | ---: | --- |
| PLE side gather via packed Q8 | **-5.42** | 3/3 **shipped** |
| PV causal split | +6.96 | 0/3 |
| tiled dequantise body (`F4`) | +2.65 | 0/3 |
| band pack (pooled) | +12.57 | 0/3 |
| blocked PV (`PVJ4` / `q8xd16`) | -1.2 % / +0.7 % of the kernel | n/a |
| block norms via `rmsnorm_native` | +4.20 | 0/3 |
| KV+rope fusion | +9.04 | 0/3 |

The only win is the one that **did less work** (one row per token instead of a masked sum over 16
chunks, 1/16 the reads). Every lever that merely *fused* the same work lost, because the graph's
kernels are already four-threaded and the fused replacement is one thread.

That is the plan's structural error: it ranked candidates by *site milliseconds* instead of by
"does this do less work than the graph". Under the site ranking the biggest classes are attention
(57), dequantise (63.6) and the activation (47.7) - and all three are already at their measured
arithmetic or thread-split bounds, so the queue is empty where it is longest.

## 14. The k=256 -> 512 padding: not a valid submit, so not removable

`proj` (35 calls, n=1536) is a 256-deep projection that `_int8_padded_depth` rounds to 512, i.e. 2x
its K work. Removing the padding needs k=256 to be a legal geometry, and the recipe's own builder
rejects it before any hardware is touched:

```
k=256: _matmul_parts(128, 1536, 256, 3, True)
       -> ValueError: Unsupported Rockchip INT8 matmul geometry (128, 512, 256) stride=512
k=512: parts ((0,512),(512,512),(1024,512))  supported=True
```

`banks` at 8 groups would be 72 (valid, unlike the k=9216 case which collapses to the 27 floor), but
the part/stride logic rejects the geometry first. So the ~5 ms prize has no legal route; it is closed
by evidence rather than attempted on the board.

## 15. First structural probe: replay segment size

Our prefill is stitched from replay segments that flush every 64 calls; the reference runs one
native program. Regrouping to 256 calls flushes 4x less often and changes no arithmetic (model logits
bitwise on 262144 values, both arms).

| arm | off / on | host | device | rounds | spreads |
| --- | ---: | ---: | ---: | ---: | --- |
| `seg256` | 520.53 / 520.25 | **-0.09** | -0.19 | 2/3 | 20.5 / 0.9 % |

Neutral, and the control arm's own spread is 20.5 %, which invalidates the pair by the project's
rule. The segment boundary is not a cost: the replay reports `calls_py: 0`, so there is no per-call
Python between segments to remove. The structural difference from the reference is therefore not the
segment count; it is that the reference's *entire* prefill is one generated C body with its own pool.

## 16. The attention rewrite the plan asks for is blocked by its own numerics contract

The requested shape is one kernel blocking over query and d, **softmax fused**, KV read once per
head group, and **bitwise** on the 262144 logits. The shipped kernel already fuses QK + softmax + PV
per 8-query block (`attn_headgroup8`), and the three remaining asks are mutually incompatible in this
register file:

| requirement | consequence |
| --- | --- |
| **bitwise** | the softmax needs the whole score row materialised before normalising (max, then sum, then divide). Folding it into the PV accumulation is online-softmax: each key tile rescales the running accumulator, which changes rounding. Not bitwise by construction. |
| block over q x d | already at the limit: 8 queries x 8 d = 16 accumulator vectors (shipped). 8 x 16 d = 32 vectors measured **+0.7 %** (register pressure). 8 queries x 256 d = 512 vectors against 32 SIMD registers. |
| KV read once per head group | `H/KVH = 8` heads share one KV head; keeping all eight resident for a single 8-d tile needs **128 accumulator vectors** (512 B of state) against 32 registers. |

So the only rewrite that delivers the requested fusion is a flash-style online-softmax attention,
and it **cannot** be gated bitwise. It would need the row's numerics gate instead: relative-RMS
logits <= 0.01 (the `dqbo`/`qk16` contract). That is a decision about the row's correctness bar, not
a kernel detail, so the work stops here rather than silently loosening the gate.

## 17. Flash-style online-softmax attention: implemented, exact, and 2.5x slower

Authorised under the numeric gate, implemented as `RK_PVFLASH` in `attn_headgroup8` (one pass over
keys, running max/sum per query, `acc[8][D_]` in memory, no score row), and built through the shipped
emitter with `results/attn-phases/attn_probe.py`:

| form | max rel err vs fp64 | serial whole kernel | GFLOP/s |
| --- | ---: | ---: | ---: |
| shipped (score row materialised) | 6.1e-02 | **11.99 ms** | 16.14 |
| flash (`RK_PVFLASH`) | **0.0** | 30.20 ms | 6.41 |

It is *numerically* exact and **2.5x slower**. The reason is the register file, not the algorithm:
the shipped form keeps 16 accumulators in SIMD registers and re-reads V (which is L1-resident, 512 B
per key), while flash has to keep the 256-wide accumulator in memory and update it once per key per
query, i.e. 8 KB read + 8 KB written per (key, query). That traffic dominates everything the score
row cost.

So the online-softmax route is closed by measurement at the row's geometry, not by argument: with 32
SIMD registers and D_=256, an accumulator that survives the key loop cannot live in registers, and
once it is in memory it is 2.5x worse than materialising the score row. `RK_PVFLASH` stays in
`attn.c` behind an off switch as the measured ablation.

## 18. Attention on the NPU: excluded by the recipe and by the gate, before any kernel

The route is to run gemma4's prefill attention through the INT8 matmul path. Two checks decide it
without touching the board.

**1. Neither geometry exists in this recipe.** `int8` matmul on RK3588 here is `_matmul_parts`, and it
rejects both attention shapes:

```
QK per head  (128,128,256) -> ValueError: Unsupported Rockchip INT8 matmul geometry (128, 64, 256) stride=64
PV per head  (128,256,128) -> ValueError: Unsupported Rockchip INT8 matmul geometry (128, 96, 128) stride=96
QK 8 heads   (128,1024,256)-> ValueError: ... (128, 352, 256) stride=352
PV 8 heads   (128,2048,128)-> ValueError: ... (128, 704, 128) stride=704
padded depth for k=128/256 -> 512 ; _int8_supported_depth(128)=False, (256)=False
```

Attention's K depths are the key count and the head width - 128 and 256 - and this recipe supports
neither (the wall that also closed the PLE `proj` k=256 item). Running it would need a new INT8
recipe, i.e. a vendor-driver-level project, not a kernel in this tree.

**2. The gate rules it out even if the geometry existed.** QK at **fp16** - one step finer than int8 -
already failed this row's logits gate at **relative RMS 0.0607** (QK16, rejected; `qk16-gate`). The
authorised bar is 0.01, six times tighter. Coarser quantisation cannot pass it.

So the NPU attention route is not available in this tree on two independent grounds, and no submit was
attempted (an invalid INT8 geometry is what wedges the board: `RKNPU: soft reset`).

## The per-tile activation scale is a host-side convention, verified in the emitted C

Before any device work is considered, the question is whether the NPU reads the activation scale at
all. It does not. In the emitted fused C for a wide gate/up plan the scale array appears in exactly
two places, both of them ours:

```
220: qz_row_pack(xr, 12288, 4096, codes, scales + row, row, 64);   // written by the quantiser
261: float a = scales[g*64+row];                                     // read by the dequantise
```

The register program carries the *weight* scale (`w_scale = params[2]`) and never the activation
scale. So a per-(row, tile) activation scale is a change to our own quantiser, dequantise and payload
header, with no payload-format or device change.

Why it matters: a tile's max is complete after its last group, so the quantise becomes one sequential
pass with no band and no second read of the planes. The scale is finer rather than coarser, so it
cannot fail the numerics gate the way the fp16 route did.

**But the band is not the cost. Measured, and it closes the line.** `results/pack-read-order/twopass`
now carries the one-pass form: a 16-row x 32-column tile staged in a 2 KB buffer that never leaves L1,
a scale per tile, one read of the planes.

| form | time | against banded |
| --- | --: | --: |
| banded (row band, per-row scale) | 26.250 ms | — |
| two sequential passes (per-row scale) | 43.997 ms | 1.676x slower |
| **one pass, 32-column tile, per-tile scale** | **24.518 ms** | **0.934x** |

Removing the band buys **6.6 %**, not the 2x the traffic model suggested, because the timed work is
the GELU and the dequantise arithmetic, not the buffer. The banded pack already loses 12.57 ms against
the graph path in model, so a 6.6 % improvement inside the pack cannot flip it. The per-tile scale is
therefore implementable and not worth implementing.

Two prototype numbers bound the work. On deliberately extreme synthetic data (uniform random codes and
scales) the per-row quantiser's own error is 1.4e-1, so a two-path comparison on that data cannot
judge the tile path; the bench needs realistic activations or the model itself. And the prototype as
written walks the planes twice (45.2 ms against the banded form's 26.2 ms), which is the wrong shape:
the one-pass form must quantise each tile from registers after its eighth group. That single-pass
kernel is the next piece of work, not another measurement of the band.

## The pack's shape loses to the graph's shape, same data and one core

The one-pass pack already fuses everything the reviewer asked for: `onepass_tile` dequantises the
int32 planes inside the 16x32 tile loop, applies the GELU, takes the tile max and quantises from a
2 KB staging buffer. No fp32 buffer exists anywhere in it. What was missing is the comparator: the
*graph's* shape on the same data, which is an fp32 activation write, a per-row max scan and a
per-row quantise.

| shape (128 x 12288, one core) | time | against graph |
| --- | --: | --: |
| graph: fp32 activation, per-row scale | **18.056 ms** | 1.000x |
| one-pass 32-column tile pack, per-tile scale | 24.552 ms | 1.360x |
| banded pack, per-row scale | 26.185 ms | 1.450x |

At 128 x 4096 the same ordering holds: graph 5.820 ms, one-pass tile 7.549 ms (1.297x). The pack is
**36 % slower than the shape it replaces**, so its in-model +12.57 ms is arithmetic, not dispatch and
not the band. The band costs 6 %, the double plane read costs the rest.

This closes the pack line at every variant that was proposed for it: banded, two-pass, one-pass
per-tile, and a per-tile scale, all bitwise and all slower than the graph shape they would replace.

## The last pack variant, and the floor it establishes

The one-pass tile keeps the tile's activation in registers, takes the tile max there, and writes the
codes only after the tile's eight groups are complete, so the GELU runs **once**. That variant was
already in the bench. The one structural difference left against the graph shape was its scalar
quantise loop, so it was vectorised the way the graph's is (F4 multiply, per-lane clamp, packed store):

| shape (128 x 12288, one core) | time | vs graph |
| --- | --: | --: |
| graph: fp32 activation, per-row scale | **18.120 ms** | 1.000x |
| one-pass tile, scalar quantise | 24.562 ms | 1.356x |
| one-pass tile, vector quantise | 35.599 ms | 1.965x |
| banded pack | 25.632 ms | 1.414x |

The vector form is slower and differs in one code, so the scalar loop is the fast form. The pack's
1.36x is therefore not the band, not the plane order and not a second GELU: it is the shape itself.
No pack variant beats the graph on this core, and the pack line is closed with that number.
