# Closing the three remaining RK3588 rows

**9/12 rows beat both published oNPU cells; 12/12 beat both RKLLM cells.** Use the reports selected by
`extra/rockchip/pinned_table.py` as controls. A faster live retime does not change the published target.
The required savings below are arithmetic targets from rounded table values, not predicted gains.

| Row        | TTFT ms: ours / oNPU | Decode tok/s: ours / oNPU | Required saving on losing cells       | Control band (rounded) |
| ---------- | -------------------: | ------------------------: | ------------------------------------- | ---------------------: |
| qwen2-05b  |        131.4 / 141.6 |             48.84 / 48.78 | **on par** (+0.1%, spread 0.4%)       |                66–68°C |
| qwen3-06b  |        173.0 / 184.8 |             39.90 / 40.48 | 0.36 ms/token                         |                66–68°C |
| tinyllama  |        222.2 / 235.2 |             26.40 / 27.04 | 0.90 ms/token                         |                68–70°C |
| gemma4-e2b |        539.5 / 479.1 |             11.35 / 11.37 | 60.4 ms prefill **and** 0.16 ms/token |                71–75°C |

## Measured: the reference's own placement names its host-side advantage

The reproduced Qwen2-0.5B cell reports the engine's plan (`results/ref-qwen2/api-repro/report.json`):
`scalar_decode_loop.ready = true` (32 non-stream tokens per frame), `native_replay = true`,
`norm_quantization/ordinary = 48` at **width 896**, `fused_swiglu_decode_blocks = 24`, `cpu_attention_blocks = 24`,
`cpu_norms = 49`, `npu_submissions = 8152`. So the reference's per-token advantage is not a faster kernel: it is
fewer host passes — the norm folded into the quantise, SwiGLU folded into the FFN block, and the whole token inside
one C frame. That is the class our gap sits in (host 3.4 ms of a 21.0 ms step), and it is why the work order starts
with the host classes rather than with GEMM tiling.

Three attempts at the norm half, all recorded (`mistake.md` M389-M391): the gate could never fire (`hidden_dim` is the
FFN width), the fused branch dropped the bias, and passing the rms multiplier as a graph tensor races the attention it
depends on — 1.08 logits apart in model against 0 of 1152 at plan level. `NORM_IN_QUANT` therefore ships **off**; the
wired path is correct up to the in-model dependency, which is the open question.

## Norm fusion: closed — the exact site is worthless and the broken site is the one with headroom

`probe_norm_quant_in_model.py` builds both arms fresh per cached length. Splitting the two call sites
(a temporary switch, reverted) separates the verdicts:

| cached length | both sites | FFN site only |
| --: | --: | --: |
| 8 | 1.433 | 4.8e-06 |
| 10 | 1.027 (argmax flipped) | 2.9e-06 |
| 32 | 0.000 | 1.9e-06 |
| 128 | 3.8e-06 | 1.9e-06 |

So the FFN site is exact and the attention site is the one that is wrong — and at an 8-token prompt in the
certified harness the attention site changes the 4th greedy token (`82579` vs `18484`). Then the FFN site's
wall value, measured the only way that counts (paired, 8/8 valid, one process):

| arm | decode ms/token | pairs |
| -- | --: | --: |
| fused FFN norm | 24.92-25.08 | 2/8 |
| explicit norm | 24.94-25.08 | 6/8 |

**0.9988x** — the FFN site is slightly *slower*, so the dispatch it deletes is not exposed time, the same
result SwiGLU (M380) and argmax (M386) got. Both sites stay off (`NORM_IN_QUANT = False`), and the lever
is closed on correctness **and** on timing (`mistake.md` M393).

## The PPL anomaly is settled: the shipped fp32 attention is correct, the fp16 arm is 1000x less accurate

Checked as pure functions against a double reference (140 sampled lanes, gemma4-e2b (16,4,256), pos=191):

| arm | max rel err vs fp64 |
| -- | --: |
| fp32 (shipped) | **1.566e-06** |
| QK16 (fp16 scores) | **1.527e-03** |

So there is no defect in the certified row: its prefill attention is accurate to fp32. The fp16 form carries
~1.5e-3 relative error, and that extra noise is what moved PPL from 6.7227 to 6.228 at 4096 tokens (ratio 0.926,
matching the 10% at 512) - a smoothing effect, not an improvement. With QK16 also flat in time (1.0014), the
prefill attention arm is closed on both counts (`mistake.md` M410).
## The numerics path, first attempt: fp32 loads are already hot, fp16 scratch is shared

gemma4-e2b's prefill attention is the largest measured line (71.1 ms) and the only place a numerics change was
expected to pay. Two attempts, both gated on ids:

| arm | change | result |
| -- | -- | -- |
| `QK2` | two keys per QK iteration, bitwise | **0.9995 / 1.0011** - flat |
| `QK16` | q pre-rounded to fp16, dot in H8 lanes | segfault (static buffer) -> stack fix -> **1.0014**, PPL 12.6832 -> 11.4572 |

`QK2` was flat for the reason every hoist here has been flat: the q vectors are L1-hot. Its first ABBA was also
invalid - clearing `CG.to_program_cache` recompiled all ~380 prefill kernels, so every arm measured 9.5 s of
compilation against a 574 ms prefill.

`QK16` died on a concrete bug - `static __fp16 qh[MAXG][8][CAP]` shared by the four pool threads that run
`attn_headgroup8` - and the stack fix works: no crash, ids `[101,106,106,106]`, exit 0. It then measures
**1.0014 (5/8)** over 8 valid pairs, i.e. nothing, while shifting PPL from **12.6832 to 11.4572** on 512 tokens.

That shift is not a rounding-scale effect, so the arm is rejected rather than certified: no speed, and an
unexplained 10% behavioural change (baseline reproducible to 4 decimals across two runs). Both flags ship False
with the code wired, and gemma4 verified unchanged afterwards (571.27 ms, ids `[101,101,101,101]`).

## Inside the fused call, all three host classes are exposed - and each is already at its floor

Certified bench, one process per arm, baseline bracketed at both ends (drift **+0.024 ms**):

| arm | step ms | delta | share |
| -- | --: | --: | --: |
| baseline (first) | 20.851 | - | - |
| no cache syncs | 20.630 | **+0.221** | 1.06% |
| no quantise | 20.613 | **+0.238** | 1.14% |
| no dequantise | 20.532 | **+0.319** | 1.53% |
| baseline (last) | 20.875 | - | - |

So the 1.27 ms that `prefill_split` attributes to them is 0.78 ms of *exposed* wall, and the graph-level kernels
(norm, swiglu, argmax, softmax) are the ones that are not exposed - which is exactly why fusing those was flat while
these three have never been attacked. Their sum exceeds the 0.375 ms gap this harness measures.

Each is nevertheless at its own floor: `qz_row` already ships an aarch64 NEON twin whose 2.5 us is call plus payload
header; the dequantise moves its 78 KB at 24 GB/s; and the two syncs are ioctls for buffers that
`RockchipDevice.allocate` creates `RKNPU_MEM_CACHEABLE`, where an uncached mapping would cost more in writes than the
2.3 us it saves (`mistake.md` M405, M406).
## Each decode step is `traffic + 20.5 us x submits + host`, and the host is the whole gap

`probe_submit_cost.py` fits the device from the driver's own counter (`dev.submit_seconds`), on three
shapes with the task array built once per plan: 0.8 MB -> 48.25 us, 8.7 MB -> 298.88, 21.8 MB -> 718.30.
That is **31.3 GB/s and 20.5 us of fixed cost per submit**, so the constant is silicon, not our task
construction — the earlier idea that it might be register-program building is retired. 97 submits is
therefore 1.99 ms of any decode token, and chaining is the only way to reclaim it (the head chain already
did: 5 x 21 us = 0.105 ms measured).

The same subtraction on the certified reports, which record the driver's `decode_npu_ms_per_token`:

| row | weights MB | traffic @31.3 GB/s | submits | submit cost | predicted device | measured device | step | **host** | oNPU step | gap |
| -- | --: | --: | --: | --: | --: | --: | --: | --: | --: | --: |
| qwen2-05b | 494.0 | 15.78 | 97 | 1.99 | 17.77 | 18.05 | 20.47 | **2.42** | 20.47 | 0.01 |
| qwen3-06b | 596.0 | 19.04 | 113 | 2.32 | 21.36 | 21.00 | 24.97 | **3.97** | 24.70 | 0.27 |
| tinyllama | 1034.4 | 33.05 | 90 | 1.85 | 34.90 | 34.10 | 37.78 | **3.68** | 36.98 | 0.80 |

Predicted device agrees with the measured counter to 2% on all three rows, so the decomposition is closed:
the device is at the ceiling, the submit cost is silicon, and **the entire gap is host**. The bound each row
needs to clear is **met on qwen2-05b** (16% of its host removed, 2.91 → 2.42 ms: the swiglu pool gate and
the `nh == 3` attention hoist), 7% on qwen3-06b and 22% on tinyllama — and with the host removed entirely
the rows would read 55.4 / 47.6 / 29.3 tok/s, all ahead of oNPU. So these rows are reachable, but only by
*removing* host work: every fusion tried before the qwen2 pair moved the work into the serial C path
instead (M380, M393), which is why none of them moved the wall.

## The f16 attention arm was broken for two certified rows, and the softmax is not the attention cost

Two results from the first attempt at qwen3-06b's host margin:

1. **The tree could not run qwen3-06b at all.** The V-hoist commit re-indented the generic PV loop, so
   `attn_native.PV_OLD` — the byte-exact pattern the f16 arm substitutes — stopped matching and `_source(f16=True)`
   asserted. qwen3-06b and qwen3-vl-2b both take that arm (2:1 heads, dim 128), so two certified rows were
   unreproducible from `f3d8c17d4` until the pattern was re-indented. Verified repaired: qwen3-06b reads
   `[1817, 2150, 553, 1424]`, identical to `qwen3-06b-normfuse-d` (`mistake.md` M395).
2. **The softmax is not where the 1.49 ms lives.** Rendering the identical exp2 polynomial lane-for-lane as a
   4-wide vector is bitwise (parity over 4 logits rows) and measures **1.0000 (4/8)** decode and 0.9992 (3/8)
   TTFT over 8 valid pairs. The attention cost is the QK/PV key walks, not the exp (`mistake.md` M396).
   `SOFTMAX_VEC` ships False with its guard kept.

## gemma4's prefill host is one class: attention, at 46% of the CPU's fp32 peak

`census_model.py --phase prefill`, per-call timings (`--segs 1`), 982 calls:

| class | calls | ms | ms/call |
| -- | --: | --: | --: |
| `rockchip_attn_128_512` | 35 | **71.1** | 2.03 |
| `E_524288_3` | 20 | 30.5 | 1.53 |
| `rockchip_gelu_128_6144` | 15 | 17.4 | 1.16 |
| `E_32_512_3_4` | 175 | 15.6 | 0.09 |
| `r_128_384_4` | 175 | 10.2 | 0.06 |
| `E_32_35_8_8_4_4` | 1 | 8.3 | 8.32 |
| `E_8_128_128_2` | 28 | 7.5 | 0.27 |
| named total | | **180.4** | |
| wall / submit / non-submit | | 572.0 / 286.9 / **285.1** | |

So the 130 ms that looked unattributed is the quantise/dequantise/sync inside the fused calls plus the elementwise
tail; the largest single line is attention at **71.1 ms**, which is the 73.9 ms gap in one class. It moves 4.73
GFLOP of causal QK+PV at 16 heads and D=256 over 35 layers in 71.1 ms = **66.6 GFLOP/s, 46% of the 4x A76 fp32
peak (144 GFLOP/s)**. The remaining 2x is not reachable bitwise: each dot product is already four independent lane
partial sums, so eight lanes would change the summation order - the same wall qwen3-06b's attention hits.
## The INT8 body is identical to the reference's, so gemma4's gap is host

`~/tinygrad`'s `rockchip_int8.int8_body` and our `_int8_matmul_body` at `(128,4096,1536)`:

```
ref words 109 our words 109
differing words: 0 of 108
```

and the reference **refuses** `n=12288` at `m=128` (`n<=4096 when m>1`), i.e. it splits into the same 4096-wide
parts we do. So the 6 TOPS ceiling is not reachable for this shape by either implementation, and no register word can
explain the deficit.

That leaves the host: ours is ~270 ms of a 553-574 ms TTFT (dequantise 49.3, syncs 32.4, quantise 23.0, residual
186), while the reference's 479.08 ttft with the same device time implies ~193 ms. The row's whole gap is that
difference, and it needs no numerics decision.
## gemma4 is compute-bound at 2.14 TOPS, and the shape knobs are exhausted

`(128,4096,1536)` timed at one, two and three cores, with `(64,4096,1536)` for comparison:

| m | cores=1 | cores=2 | cores=3 |
| --: | --: | --: | --: |
| 128 | 750.8 us | 751.9 | 752.1 |
| 64 | 660.1 us | 529.7 | 381.6 |

At m=64 the split helps; at m=128 it does nothing. But **neither exceeds ~2.1 TFLOP/s**, so the nominal 6 TOPS is
not reached by this body at any shape and the m=64 gain is occupancy, not a core ceiling. The `banks` row-block
term was the one multi-core-relevant difference between the shapes, and removing it changes nothing (751-753 us,
2.14 TFLOP/s before and after). Both bodies are 108 words; only the `m` fields and `banks` differ.

The row's prefill is consistent with that ceiling: ~512 GFLOP at 2.14 TOPS = 239 ms against 285.9 ms measured
device, so the remaining ~270 ms is host and the 73.9 ms gap needs either +30% on the body or -26% on the host.
## The m=128 INT8 task is compute-bound at 2 TOPS, not memory-bound

One task at a time, device time from the driver counter (`probe_task_cost.py`, 30 reps):

| m | n | k | weight MB | device µs | GB/s | TFLOP/s |
| --: | --: | --: | --: | --: | --: | --: |
| 1 | 12288 | 1536 | 18.87 | 621 | 30.4 | 0.06 |
| 128 | 4096 | 1536 | 6.29 | 759 | 8.3 | 2.12 |
| 128 | 8192 | 1536 | 12.58 | 1432 | 8.8 | 2.25 |
| 128 | 12288 | 1536 | 18.87 | 2529 | 7.5 | 1.91 |

Two things follow. The memory path is healthy: the same 18.87 MB streams at 30.4 GB/s (97% of the ceiling) when m=1.
And at m=128 the time is **linear in total weight columns at ~2 TFLOP/s**, i.e. the MAC array runs at a third of the
6 TOPS recipe while the bus sits at a quarter of its rate. That is the whole of gemma4's 268.0 ms device time against
a 79.4 ms floor: not a tiling choice (both axes measured worse) and not host (16 segments, 982 C calls, 0 fallbacks).

A `cores=1/2/3` sweep looked identical but proves nothing: this path takes its parts from `round_up_parts(n, ...)`, so
the knob never changed the task layout.

## qwen2-05b: fp16 PV is worth -0.25 ms and passes every gate, but cannot be banked today

Extending the fp16 H8 PV to `D_ % 8 == 0 && nh <= 4` (qwen2's 7:1 / dim-64 parts get nh=3 or 4):

| arm | step ms |
| -- | --: |
| off | 20.795 (64.7 C) |
| **on** | **20.691** (66.5 C) |
| **on** | **20.738** (67.5 C) |
| off | 21.126 (67.5 C) |

**-0.25 ms paired**, ids `[1817, 2150, 553]` unchanged, `ppl_gate` ratio **1.000000** on 512 tokens. Two 3+3 runs
read decode **48.1213** and **48.2081** against the certified 47.7086, but both started at 70.2 C against the row's
66-68 C band and their TTFT read 141.48 / 145.33 where the certified c-ool run read 138.77. Repointing would trade a
valid prefill cell for a thermal artefact, so the row is left on `qwen2-05b-headchain-cert` until the board idles
back into band (`mistake.md` M424).
## qwen2-05b: the exposed attention is call overhead, not arithmetic

| arm | step ms | ids |
| -- | --: | -- |
| base | 20.847 / 20.803 | [1817, 2150, 553] |
| no QK | 20.731 | [86746, 144328, ...] |
| no softmax | 20.692 | [81436, ...] |
| no whole call | **20.125** | fired |

QK 0.11 ms + softmax 0.13 ms = **0.24 ms of arithmetic**, so **PV is the remaining ~0.55 ms** - it was never stubbed
on the decode kernel. Turning the split off (one call per layer, 24/token) is **1.0 ms slower** (21.954/21.955 vs
20.918/21.889), so the four-way split pays and there is no per-call overhead to reclaim; the earlier '96 calls x 8.2 us'
reading is withdrawn.
per-call overhead: **96 part-calls per token** (4 pool groups x 24 layers) at 8.2 us each, of which 2.5 us is the
arithmetic, and each call rebuilds an 8 KB `sc` frame and recomputes its group bounds. That is why the PV hoist,
QK2 and QK44 were all flat here, and it names the lever: fewer or bigger attention calls, not a faster inner loop
(`mistake.md` M423).
## qwen2-05b: its decode attention is 0.79 ms of exposed wall - the row's whole gap

| arm | step ms | ids |
| -- | --: | -- |
| base | 20.788 (65.6 C) | [1817, 2150, 553] |
| base | 20.911 (67.5 C) | [1817, 2150, 553] |
| no decode attention | **20.125 (67.5 C)** | [111489, 51211, 82476] (fired) |

**0.786 ms exposed** against a certified gap of 0.46 ms. The class differs by model because the path does: qwen3-06b
runs the fp16 H8 two-head arm (0.06 ms exposed of 1.49), qwen2 the **fp32** 3/4-head path. So 'decode attention is
not exposed' was a qwen3 fact, not a law.

Hoisting V across a 4-head group - the transformation that paid on prefill - is bitwise here too and **flat**:
20.837 / 20.798 / 20.813 / 20.818 ms. Decode V is 16 KB per kv head and hot, so PV is not the cost; what remains
of the 0.79 ms is the fp32 QK dot and the softmax (`mistake.md` M421, M422).

**Resolved, and the call-count conclusion was wrong.** Keeping the call count at 24, hoisting the shared K widen
for the `nh == 3` group (qwen2's pool split gives 3 or 4 heads per call; `nh == 2` and `nh == 4` already hoisted,
`nh == 3` re-widened the same K row per head) moved `48.6321 -> 48.8419` tok/s, **−0.088 ms/step**, and the
shipped `attn.c` is bitwise against the previous commit at `(h=14, kvh=2, D=64, tok=1)`. So the QK dot diagnosis
above was right and "fewer or bigger attention calls, not a faster inner loop" (M423) did not generalise: the
inner loop was worth 0.088 ms on the branch that had never been hoisted. The larger share of the row came from
elsewhere — the swiglu pool gate, **−0.294 ms/step** — for −0.382 ms total against a 0.46 ms gap.
## Phase split, then the first prefill gain: PV hoisted across the eight queries

In-model phase stubs on `attn_headgroup8` at m=128 (bracket drift 1.25 ms):

| arm | TTFT ms | phase |
| -- | --: | --: |
| base | 574.29 | - |
| no QK | 550.39 | **QK 23.3** |
| no softmax | 561.04 | **softmax 12.6** |
| no PV | 527.52 | **PV 46.2** |
| base | 573.04 | - |

PV dominates, and it was re-reading and re-widening V for each of the eight queries. One load per key per 4-lane
block feeding eight accumulators is bitwise and measures 570.31 / **559.38** / **561.51** / 574.68 ms - both hoisted
arms below both baselines, **-12.05 ms paired** against a 4.37 ms drift.

Certified 3+3: **552.01 ms** (551.87 / 552.89 / 552.01, spread 0.2%), ids `[101,101,101]`, 297 submits. The row
moves 553.0 -> **552.0 ms** prefill and its decode cell now reads 11.4597 against oNPU's 11.37 - **the row's decode
column is ahead**. Only the prefill 12 ms is attributable; the same kernel is prefill-only (`TOK>=8`), so the
decode cell is a fresh measurement of unchanged code (`mistake.md` M419, M420).
## The prefill QK does not respond to load blocking either - and its drift is 11 ms

Four queries x four keys, fully unrolled so all 16 accumulators are registers (the dynamic-indexed first version
spilled and read 581-595 ms):

| arm | TTFT ms | temp |
| -- | --: | --: |
| QK44 off | 576.01 | 70.2 |
| QK44 on | 574.75 | 70.2 |
| QK44 on | 576.87 | 70.2 |
| QK44 off | 564.94 | 70.2 |

Bitwise (ids unchanged) and flat: the two arms of the **same** configuration differ by **11.07 ms**, and the effect
(-5.3 ms) is inside that. So gemma4's prefill carries ~2% run-to-run drift and only the 69.5 ms attention ablation
was well outside it. The kernel also does not respond to load blocking (QK2, QK44), lane width (QK16) or V hoisting,
which means its 66.6 GFLOP/s at 46% of peak is not bound by any of those (`mistake.md` M418).
## gemma4 prefill attention IS exposed: 69.5 ms, unlike the decode rows

| arm | TTFT ms | ids |
| -- | --: | -- |
| base | 571.87 | [101, 106] |
| no `attn_headgroup8` | **502.33** | [16635, 1083] (ablation fired) |
| base | 568.57 | drift -3.30 |

**69.5 ms exposed**, 94% of the 71.1 ms the census attributes to it and 94% of the row's 74 ms published gap. The
census-to-exposure ratio is class-dependent: decode attention hides behind submits (0.06 of 1.49 ms), prefill
attention sits *between* submits and does not. Its three restructures were still flat - two-key unroll 1.0011,
fp16 lanes 1.0014 at 1.5e-03 error, both V hoists - because the kernel is **load-bound at ~1.1 loads per FMA**:
eight q vectors are re-read for every key. The remaining 2x is a tiling problem (q held in registers across a
d-block), not a lane-width one (`mistake.md` M417).
## gemma4 prefill: the syncs are 16 ms of wall, the dequantise is not exposed

Bracketed certified-bench ablation at m=128 (`run_host_arm.py`, one process per arm):

| arm | TTFT ms | delta vs base |
| -- | --: | --: |
| base (first) | 567.49 | - |
| no cache syncs | **551.42** | **-16.07** |
| no quantise | 563.13 | -4.36 |
| no dequantise | 573.26 | **+5.77** |
| base (last) | 564.30 | drift -3.19 |

So the syncs are 5.0x the drift and the dequantise is in the *wrong* direction: the 1.06 GB it moves is overlapped,
and the byte budget predicted nothing about exposure. The syncs are themselves at the bus - 531.8 MB in 16.07 ms =
**33.1 GB/s** - so they cannot be shrunk by moving fewer bytes; an uncached output mapping would just move the cost
into the dequantise's reads. Of gemma4's 73.9 ms gap this accounts for 16 ms, and it is a bandwidth floor, not a
dispatch or call-count artefact (`mistake.md` M416).
## One C frame per token is not faster than six

`MAX_CALLS_PER_SEG` is the only thing cutting a token's 342 inlined calls into segments (there are no fallbacks),
so the cap decides the frame count. Bracketed certified bench on qwen2-05b:

| arm | step ms |
| -- | --: |
| cap 64 (6 frames) | 20.822 |
| cap 512 (1 frame) | 20.822 |
| cap 512 (1 frame) | 20.729 |
| cap 64 (6 frames) | 20.753 |

**-0.02 ms against a 0.069 ms drift** - nothing. Per-frame cost is not a term. The host sits *inside* the frames:
20.39 ms of segment time against 17.99 ms of NPU leaves ~2.4 ms there, which is the quantise/dequantise/sync trio
(0.78 ms exposed) plus the CPU kernels. The earlier '4.77 ms between segments' was a TRACE artefact, since tracing
disables the fast path and inflates the step to 25.16 ms (`mistake.md` M415).
## Speculation has no slot to fill, and the cell it must beat is ordinary decode

Decoding qwen2-05b while a second thread submits an independent `1x896x896` GEMM:

| arm | ms/step |
| -- | --: |
| solo decode | 25.45 |
| with an intruder thread | **35.29** |
| intruder submits per step | 7.4 |
| their own device time (46 us each) | 0.34 |

**+9.83 ms for 0.34 ms of work** - 1.3 ms per competing submit, 28x its own cost. Submission serialises and the
decode pipeline loses far more than the intruder gains, so the device has no cheap idle slot for a speculative
token to occupy.

The protocol question is separate and settled by the published cell itself: the reproduced report reads
`generation_mode: ordinary`, `speculation_routing.requested: off`, `selected: ordinary`, `decode_timing_basis:
generated_tokens`. A lookahead row would be a different measurement from the one the table compares against
(`mistake.md` M414).
## Submit chaining: the mechanism works, the pairs do not exist

`int8_task_plan_multi` accepts two sources with independent lhs/rhs/out (`tasks 6, cores 7, parts 2`), and
chaining already ships twice: the head chain (6 tiles, one submit, +0.105 ms for 5 fewer) and `down`'s K split.
The decode rows cannot use it further, for a structural reason and a measured one:

- between `o` and `gate/up` there is attention, and between `gate/up` and `down` there is swiglu, both on the CPU,
  so task B cannot be enqueued before the CPU has produced its activation;
- the reference runs **127 submits per token against our 97** and still wins by ~0.8 ms, so submits are not where
  its advantage lives.

Removing submits therefore needs either batching (a different measurement) or a two-token lookahead (a different
dependency graph). Neither is a change to this tree's decode path.
## gemma4-e2b: the prefill device runs at 8.6 GB/s, a third of the ceiling

The row is reproducible again after the `materialize_norms` repair (M400): TTFT 573.95 ms, decode 11.4575 tok/s,
297 prefill submits against the certified 553.0 / 11.3146 / 297.

Its prefill splits as **268.0 ms device + ~285 ms host** of a 553-573 ms TTFT, and the device is the surprise:

| quantity | value |
| -- | --: |
| packed weight bytes | 2293.2 MB |
| traffic floor at 31.3 GB/s | 73.3 ms |
| 297 submits x 20.5 us | 6.1 ms |
| predicted device | **79.4 ms** |
| measured device | **268.0 ms** |
| effective rate | 8.6 GB/s |

So the row that looked like a CPU/geometry problem is **3.4x off the memory ceiling on the device**, in the `m=128`
linears, and that is where 189 ms sits — larger than the 73.9 ms the table needs. The host side is already fully
inlined: one 128-token prefill builds **16 segments holding 982 C calls with 0 fallbacks**, so it is not dispatch.
Both earlier tiling axes (`PREFILL_TILE_W=6144` -21%, `FORCE_MROWS64` 561->601) attacked the right class and lost,
which means the next attempt has to change how the `m=128` task feeds weights, not how it is split.

## The attention loads are not the attention cost

The `nh==2` V hoist — one V load per key feeding both heads that share a KV head — renders behind
`RK_F16 && RK_VHOIST2` (source shas `ac0698e5` / `28ddad53`), is bitwise (certified ids unchanged), and measures
**0.9989 (3/8)** decode, 1.0015 (5/8) TTFT over 8 valid pairs.

Together with the K hoist (M388), the `nh==8` V hoist (M392) and the 4-wide softmax (M396), that is every
structural rewrite of this kernel measured and flat: the loads are L1/L2-hot and the exp is negligible. What is left
inside the 0.7-0.9 ms is the arithmetic itself — the per-key `(__fp16)s[j]` broadcast and the fp16 H8 multiply-add
chain — and that cannot be reordered without changing the summation order, i.e. without leaving bitwise.

## Attention is 0.7-0.9 ms in model, and the replay was never inactive

Two corrections that re-open the last lever and close a wrong conclusion.

**The ablation has to be driven through the certified harness.** Patching `attn_native.QK_NEW`/`PV_NEW` inside an
in-process harness reported 0.05 ms of a 28.5 ms step; the same ablation driven through `bench_replay_c` changes the
tokens (`[1817, 2150, 553, 1424]` -> `[14939, 62626, 492, 103661]`) and moves the step 24.34 -> 23.40 ms. One
4-token run per half: QK 24.07, PV 23.90, full 24.34 — **PV is the larger half, attention ~0.7-0.9 ms of 24.3**
(attribution only; 4 tokens is not a measurement). qwen3-06b needs 0.27 ms, so halving the PV walk would clear it.

**`segs 0` did not mean the replay was idle.** A qwen2-05b decode step builds **6 segments holding 342 inlined C
calls** (`built 1`, `calls_c 342`); `stats["segs"]` is incremented only in the traced path, and the shipped fast path
calls one ctypes entry per segment without touching it. So the earlier "~270 executor dispatches, 1.65 ms of Python,
one C frame would fix it" is wrong: the token already runs as six C frames, and the 2.6-3.3 ms of host is the work
*inside* them — quantise, dequantise, syncs and the CPU kernels. That is why fusing a kernel into the C path never
paid (the work moved, it did not leave) and why the attention ablation does pay (it removes work from inside the
frame).

## int4 weights: the vendor's own API refuses int8 x int4

Measured with `rknpu2`'s `rknn_matmul_api_demo` on this board at our decode shape (1,896,9728):

| matmul type | result |
| -- | -- |
| `RKNN_INT8_MM_INT8_TO_INT32` (2) | **0.79 ms/call**, result validated |
| `RKNN_INT8_MM_INT4_TO_INT32` (11) | `rknn_matmul_create fail! ret=-5` |
| `RKNN_FLOAT16_MM_INT4_TO_FLOAT32` (7) | `rknn_matmul_create fail! ret=-5` |
| `RKNN_INT4_MM_INT4_TO_INT16` (10) | plan builds (A 448 B, B 4 358 144 B), run aborts (exit 134) |

So int8 activations x int4 weights - exactly our recipe - is unsupported by the vendor's own runtime, which is
consistent with no `int4` string existing in either tree's int8 path. The vendor's int8 API is also **2.7x slower**
than our fused task for the same matmul (0.79 ms against 0.29 ms device), so copying its recipe is not a route
either. The 493.96 MB/token traffic term is fixed at int8 (`mistake.md` M413).
## Ceiling, with every term measured

qwen2-05b, per decode token, every class measured:

| term | ms | status |
| -- | --: | -- |
| **device** (measured) | **18.05** | `dev.submit_seconds` / bench `npu ms/token` (18.1) |
| — of which weight traffic (493.96 MB) | 15.78 | at 92-97% of the 31.3 GB/s ceiling; the bytes are the model's int8 size |
| — of which 97 submits x 20.5 us | 1.99 | silicon, fitted exactly (`probe_submit_cost.py`) |
| — of which above the 17.77 prediction | 0.28 | the fitted constant is not exact at this shape |
| in-call host (syncs/qz/dq) | 0.81 | each at its own floor (M405/M406) |
| attention | 0.70 | 0.784 census, −0.088 from the `nh == 3` K hoist |
| swiglu | 0.17 | 0.555 census, −0.294 from the pool gate |
| elementwise + argmax + embed | 0.63 | site counters |
| unaccounted (census/bench device reading) | 0.12 | - |
| **step** | **20.47** | certified 48.84 tok/s; oNPU 20.47 (48.78 published, 48.86 reproduced) |

That table used to claim attention was "~0.1 ms, ablated in model (M397)". The census measures it at **0.784 ms**
and an in-model ablation agrees — the 0.1 figure was wrong, and it is what made the row look unreachable by host
work. It was the second-largest host item, not a rounding term.

4-bit weights would halve the first row and are not available: neither this tree nor the reference's int8 module
contains any 4-bit path, and `REG_DPU_DATA_FORMAT` has no second datatype word to copy (`mistake.md` M412). The
remaining two routes are a new device format from vendor documentation, or batching/a protocol change - neither is
an optimisation of the path this tree implements.
## Work order and decisions

1. **Qwen2 — explain the decode difference against the reproduced route.** `results/ref-qwen2/api-repro/report.json`
   gives 48.863 tok/s and 8,152 submissions per request (published: 48.78 and 8,152; API, 3 warm-ups + 10
   requests). Its 103.30 ms TTFT does not reproduce the published 141.62 ms. The phase probe in
   `results/ref-qwen2/prefill-submits/` counts 127 submits per additional decode token on that reference.
   Start with the shipped head chain enabled. Compare blocking submit, cache sync, quantise/dequantise and
   CPU dispatch per token on the two routes; verify that instrumentation preserves the submit fingerprint.
   More reference submits alongside faster decode makes submit count alone a poor choice of optimization target.
   If host transitions account for the difference, test eliminating one identified transition and measure the
   wall delta. Do not budget `21 µs × number of submits` as recoverable time. If attention is larger instead,
   instrument its actual groups: `rockchip_attn_part` in `extra/rockchip/attn.c` divides 14 query heads and
   two KV heads into **3, 4, 3, 4** heads across workers. An `nh == 7` arm would miss the split workload.

2. **Qwen3 — settle the checkpoint per phase, then target the 0.25 ms decode gap.** Recover the published
   receipt, per-checksum options, counters and protocol; verify decode separately from the f16 prefill
   checkpoint (`Qwen3-0.6B-matched-f16.gguf`, SHA prefix `6782193c`). Our control uses Q8_0; label the
   prefill comparison accordingly until a matched run is available. Use the shipped split two-head attention
   and decode-only norm-into-quantise as control. Compare host residual and device time to the matched
   reference. Ablate the largest unexplained class in model before implementing a fusion. Argmax, rope and
   SwiGLU experiments did not justify booking their profiler durations as savings (`mistake.md`, M380, M386–387).
   If a class cannot cover the gap alone, report its measured contribution rather than extrapolating.

3. **TinyLlama — the V hoist is flat, so stop spending on its kernel.** `extra/rockchip/ab_vhoist.py`
   renders both arms in one process (source shas `8250f066` / `e22fb25d`), gates on 4 bitwise logits digests,
   and reports 8 valid pairs: decode ratio serial/hoist **1.0001 (4/8)**, TTFT **0.9998 (3/8)**, band
   63.8-69.3 °C. The earlier 26.6256 / 26.6330 against 26.4682 was cross-run drift, and the 245-250 ms TTFT
   that looked like a prefill regression was the same drift (`mistake.md` M392). `V_HOIST` is False. The row
   stays at 26.47 (-2.1%) and its next lever is the host class: 3.52 ms of non-submit time per token against
   a 0.80 ms gap, with submits already at 89-90 per token (22 layers x 4 + 2).

4. **Gemma4 — locate the prefill delta, then test decode separately.** Recover the published 479.1 ms
   prefill recipe and 11.37 tok/s decode recipe. Compare the warmed prefill schedule by shape, call count,
   submit time and host time. Our `census_model.py --phase prefill` trace identifies 55 gate/up calls at
   `m=128,n=12288,k=1536`; `prefill_split.py --prefill-warm 2` also shows substantial host work.
   Neither a large local kernel nor its distance from peak proves where the reference saves 73.9 ms.
   If the matched reference gains time on these submits, compare the working INT8 register recipe and
   packing for that shape; if it gains on host work, ablate the largest measured host difference instead.
   Keep tested geometry within this recipe's limits. Narrower output tiles and 64-row subdivisions already
   regressed. A four-head change in the single-token attention function cannot test 128-token prefill.
   Profile decode independently and check it on the same candidate: fixing prefill alone cannot flip this row.

## Evidence and promotion

- **Reference first.** Trace each published cell through `~/oNPU/benchmark.md` to its report, recorded argv,
  checkpoint hash, backend tree/dirty diff, options and warm-up protocol. Search Codex/OpenCode history if
  receipts are missing. Compare the submission fingerprint where available. If provenance is incomplete,
  label the reproduction unresolved; keep the published target and leave unknown class deltas blank.
- **Attribute in model.** Use `extra/rockchip/{census_model,host_split,prefill_split}.py` with `DEV=CPU`.
  For each losing phase record `class | ours | reference | delta | provenance` in ms/request or ms/token,
  including device submit, quantisation, sync, CPU kernels, dispatch and outer glue without double-counting.
  Keep traced totals separate from clean replay totals. Use kernel traces to choose an ablation, not to
  predict its wall saving. Retired experiments and reasons are in `mistake.md`; detailed historical traces
  and analysis are accessible with `git show f3d8c17d4:docs/rknpu/plan-to-parity.md`.
- **Compare before certifying.** Prepare clocks with the canonical root script. Record actual NPU/DDR/CPU
  clocks, affinity, tree, flags, checkpoints and temperature per trial; record the reference's own clock
  basis. Run A,B,B,A in one process, invalidating generated program/plan caches between variants, with the
  same prompt and decode workload. Report paired ratios, win count and spread. Verify the intended kernel
  executed. For exact changes compare deterministic output and greedy IDs plus expected submits; for
  numerics-changing changes use a deterministic logits check or `ppl_gate` ratio ≤1.005.
- **Publish one complete row.** After a paired benefit, certify 3 warm-ups + 3 measured, 128 prompt tokens,
  63 generated, context 512, in the control's actual band. Record every trial, TTFT, decode tok/s and
  decode NPU ms/token. Promote only if the same report clears both published cells with margins larger
  than trial spread, retaining the RKLLM comparison. Otherwise report the column gain or unresolved
  result, leave the table source alone, and choose the next experiment from the remaining class delta.
