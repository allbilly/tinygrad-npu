# The 12 benchmark models on this tree

## DSOCR NPU prefill: a measured regression, and it faults the NPU

With the `params[12]` oops fixed and the domain restored by the 17:35 reboot, the NPU expert plan was
installed on a subset of blocks and measured against the Q8 path in one unpinned-clock window:

| arm | prefill | decode | NPU device time in prefill |
| --- | --: | --: | --: |
| Q8 expert path (baseline) | **3168 ms** | 32.31 tok/s | 0.1 s |
| NPU prefill, 2 of 12 blocks, per-call `UOp.alloc` | **9626 ms** | 29.59 tok/s | 0.1 s |
| same, output **preallocated per plan** | **3205 ms** | 25.91 tok/s | 0.1 s |
| same preallocated, **6** of 12 blocks, 1 warm-up | **28296 ms** | 33.88 tok/s | 0.1 s |
| same, **6** of 12 blocks, 2 warm-ups (28.2 / 22.0 / 13.3 s) | **13324 ms** | 34.67 tok/s | 0.0 s |

**Preallocating the plan's output removes the whole host regression** (`9626 -> 3205 ms`), because a
per-call `Tensor(UOp.alloc(...))` split the capture into a segment per call. That bug is fixed.

**The wiring is not a working path.** Two layers show no saving (3205 vs 3168 is noise), and the 6-layer
arm does not converge: with two warm-ups it reads 28.2, then 22.0, then 13.3 s. That is not a steady
cost and not a size effect - it is a one-time fault cost per run. The trigger is in the C body's own
comment: the plane buffer is invalidated by the previous `FROM_DEVICE`, so a submit that follows a chain
switch faults and the driver soft-resets.

dmesg is **not** evidence for that fault: it held 33-38 `RKNPU: soft reset, num: 6` lines, but a control
shows the counter increments **exactly once per process teardown** - two `smoke_matmul.py` runs, each
returning `max_abs_err=0.0000`, took the count 36 -> 37 -> 38. The chain-switch fault is documented
inside the C body with its own measurement (`status=30`, one soft reset), and attributing resets from
dmesg alone is not possible on this board.

What *is* measured: the arm is not a working path (no saving at 2 layers, non-convergent at 6), and a
replay A/B taken in the same period had a **55.5% spread** with a sign change between invocations. That
invalidity is explained by unpinned DVFS - the CPU governors are `ondemand` and DDR reads 528 MHz when
idle - not by a device fault. The kernel-level 6.72 ms/768-pair figure must still not be extrapolated to
a row.

**DSOCR prefill: 968 ms is the real number, and it is not a re-read.** The published row was measured at
pinned clocks; the same code reads **3168 ms** in the 528 MHz-DDR window, a ratio of 3.27 against a DDR clock
ratio of 4.00, so most of the time tracks memory clock and the rest is fixed CPU work. What it is *not*: the
grouped kernel (`q8_experts.py:139-181`) loops experts outermost and reads each expert's weight rows once,
dotting them against every pair that chose that expert, so the older "31 GB of per-token re-reads" note does
not describe this path. Removing that explanation leaves the expert GEMM's own arithmetic plus the CPU
elementwise work, and the only measured path under RKLLM's 701.21 is the reference's NPU expert GEMM
(617.63 ms) - which is the arm that currently faults (above).

## Gemma4 decode: the device is at 80% of DDR SOL, the gap is the host half

Fresh in-model ledger at the current build (`attr-by-name/gemma4-decode-current.json`, `attr_by_name.py
decode`, one call per segment so the wall is instrumented and reads high):

| quantity | value |
| --- | --: |
| C segments per token (shipped path) | **18** |
| fused INT8 Linear calls per token | **297** |
| packed weight bytes | **2.293 GB** - the reference's own load reports 2,293,235,712, i.e. identical |
| NPU device time per token | **84.8 ms** |
| implied device bandwidth | **27.0 GB/s = 80% of the 33.79 GB/s DDR ceiling** |

So the device is near its physical wall and cannot be the lever: beating RKLLM's 11.12 tok/s
(89.93 ms/token) needs the host half at **<= 5.1 ms**, and it measures **9.7 ms** (94.47 - 84.8).

Per-call host cost inside the fused C body, from the 4B in-model capture of the same emitter:
quantise 6.8 us, two cache syncs 6.4 us, dequantise 9.6 us, call entry 3.8 us. Three consequences:

- **The dequantise pool cannot help decode as written.** Its split is over `regions * key.m` rows, which
  is **1** at m=1, so three of four threads get no work. The pool stays off; making it useful needs a
  column split, and at Gemma4's widths that is worth under 1 ms.
- **Python dispatch is not the gap.** `MAX_CALLS_PER_SEG` already groups the 297 calls into 18 C segments,
  so the instrumented `outside_run_linear_ms` of 27.30 ms is an artefact of the one-call-per-segment
  variant, not a shipped cost.
**Shipped-path split, measured from the fused C body's own counters** (`extra/rockchip/fused_breakdown.py`,
one decode step, same install order as `bench_replay_c.py`):

| phase | ms | share |
| --- | --: | --: |
| device (`submit.user`) | 86.86 | 75.8% |
| **outside the fused calls** | **24.00** | **20.9%** |
| dequantise | 0.99 | 0.9% |
| quantise | 0.61 | 0.5% |
| two cache syncs | 0.59 | 0.5% |
| ioctl overhead (submit wall - device) | 1.94 | 1.7% |

The host work is **not** in the fused call at all: quantise + syncs + dequantise are 2.20 ms total, because
at m=1 they run on 1.5 KB and 6 KB buffers. It is 24 ms of CPU kernels and Python. `attr_by_name` puts the
class shares at fused linear 89.81, attention reductions 20.67, elementwise 11.01 (instrumented, so inflated).

**Every obvious lever on those 24 ms is already taken or measured neutral:**

| lever | state |
| --- | --- |
| q/k/v fusion (`attn_qkv`) | already applied; an earlier session measured **-0.71 ms and 283 -> 259 submits** |
| fused native decode attention (`attn_native`) | **measured neutral**: 9.019 vs 9.012 ms, which is why `gemma4.py` sets `decode_attention = None` |
| dequantise pool | cannot help at m=1: its split is over `regions * m` = 1 row |
| quantise pool | gated at `rows*depth >= 32768`; decode is 1536, so serial by design |

So the remaining 4.8% is spread across attention (~9 ms, already A/B-tested against its alternative),
elementwise (~4 ms), and Python (~3 ms). There is no single remaining lever of 1 ms or more, and the device
half is at 80% of the DDR ceiling with a pack byte-identical to the reference's.

Fresh current-build 3+3 with the replay change in place: **617 ms / 9.84 tok/s** (`results/gemma4-current`),
unchanged from 613/9.88 before it, so the replay change neither helps nor regresses the row.

- **No single fusion closes 4.5 ms.** q/k/v concatenation (35 layers x 2 extra calls removed) is worth
  ~1.1 ms at the measured per-call cost. The only lever that reaches 5.1 ms is the reference's C
  `DecodeLoop`, which runs the whole plan inside C - that is a port, not a tweak.

**One real hot-path bug fixed on the way**: `replay_c.Compiled.run` updated its profiling counters on
every emitted call even with `TRACE`/`CALL_TRACE` off (two `perf_counter()` reads, a `Device[...]` lookup
with a `fused_stats[0]` read in a try/except, three dict updates). That work is now opt-in
(`COLLECT_STATS`, set by the six tools that read `stats`). Verified **bit-identical** logits through both
paths, interleaved four times: `42f4aeb81c1ef81f` on all four. Its own timing A/B measured 0.9910x in one
run and 1.3603x in the next with a 55.5% spread, so **no speed claim is made for it** - the pairs were
taken while the NPU was soft-resetting from the DSOCR arm above.

## The reference run live: Gemma4

oNPU's server can run Gemma4 on this board - the GGUF is not in its registry, but
`POST /api/models/import {"path": ...}` registers it and the ROCKCHIP load takes **353 s** (placement:
`precision int8`, `packed_weight_bytes 2,293,235,712`, `fused_gelu_ffn_blocks 35` with SDK prefill,
`cpu_attention_blocks 35`, `cpu_norms 71`, `scalar_decode_loop` ready at stream_batch 4 / nonstream_batch
32, `shared_host_pool`, `cpu_q8_embedding` + `cpu_q8_side_embedding`). Measurement harness:
`docs/rknpu/results/reference-live/measure_ref.py`.

The board rebooted at 17:35 and the clocks are **not pinned** (governors `ondemand`, NPU min 300 MHz, DDR
528 MHz), so absolute numbers are not comparable to the ledger - but a comparison taken in the same window
is, because both arms see the same clock state.

| Gemma4-E2B | prefill | decode |
| --- | --: | --: |
| oNPU live (3+10, 130-token prompt) | **813.08 ms** | **11.411 tok/s** |
| ours (3+3, 128-token prompt), same window | **613.50 ms** | 9.88 tok/s |
| published oNPU | 479.08 ms | 11.37 tok/s |
| published RKLLM | 599.06 ms | 11.12 tok/s |

Three conclusions. (1) **Our prefill beats the live reference by 25%**; the published 479.08 is not
reproducible (live is 70% slower), just as Qwen2's published 141.62 was not (live was 30% faster) - the
published TTFT column is unreliable in both directions, and the live engine is the reference. (2) **Decode
is where we lose, by 13% against the live engine** (9.88 vs 11.411), which is consistent with the pinned-clock
row (10.585 vs 11.12 for RKLLM, -4.8%). (3) The decode difference is structural, not a kernel: the reference
runs a `scalar_decode_loop` (batched scalar decoder) with a shared host pool and 18,209 NPU submissions per
request, while ours issues 297 submits/token plus ~1100 replay calls.

## Gemma4 decode: the device cost is 87% of DDR plus 39 us per submit

Fitting `time = a + bytes/BW` to the per-shape rows in `attr-by-name/gemma4-decode-current.json` (eight
geometries, 0.39 to 37.45 MB) gives an essentially exact model:

| term | value |
| --- | --: |
| fixed cost per submit | **38.99 us** |
| marginal | 33.97 us/MB = **29.44 GB/s = 87% of the 33.79 GB/s DDR ceiling** |
| fit quality | **R^2 = 0.9998** |
| implied for 2.229 GB over 297 submits | **87.29 ms**, against 86.86 ms measured device time |

So "80% of DDR" is not a streaming wall. It is **87% asymptotic bandwidth plus 11.58 ms of fixed
per-submit latency** (297 x 38.99 us). The bandwidth side is close to physics and cannot move; the
latency side is exactly what the remaining 4.5 ms consists of.

**The 297 submits are one per dependent operation, not fat to trim.** `linear_map.py` resolves the call
graph: every one of the 35 blocks packs exactly six Linears - `ffn_gateup` 12288x1536, `ffn_down`
1536x6144 (two K tiles, forced by the 4096 wall), `attn_qkv` 2560x1536 (already fused from q/k/v),
`attn_output`, `inp_gate` 256x1536 and `proj` 1536x256 - and each consumes the previous one's output, so
the CPU must quantise between them. Moving one of them to the CPU saves its submit latency but not the
others'.

The three geometries that pay the latency worst are also the smallest:

| geometry | calls | device | at ideal | waste |
| --- | --: | --: | --: | --: |
| `inp_gate` 256x1536 | 35 | 1.83 ms | 0.41 ms | **1.42 ms** |
| `proj` 1536x256 (K padded to 512) | 35 | 2.30 ms | 0.81 ms | **1.48 ms** |
| `ffn_down` tile 1536x2048 | 35 | 5.10 ms | 3.26 ms | **1.85 ms** |

Those three account for 4.75 ms of waste, i.e. the whole gap - but removing it means either keeping the
activations on-device between ops (the reference's fused norm/quant chains) or moving the two smallest
onto the CPU, which changes the packing rule for every model and would need all 12 rows re-measured.

### The offload experiment: both destinations tested, and the lever nets ~1 ms

The 38.99 us submit intercept says the two sub-0.5 MB Linears (`inp_gate` 256x1536, `proj` 1536x256) cost
more in latency than in streaming, so leaving them on the CPU should remove 70 submits. Both possible
host implementations were built and measured in one window each:

| arm | submits | device | CPU outside | wall | rate | logits |
| --- | --: | --: | --: | --: | --: | --- |
| all on NPU (control, `--min-pack 0`) | 297 | 83.81 ms | 23.44 ms | 110.67 ms | 9.036 tok/s | `42f4aeb81c1ef81f` |
| CPU, **f16** generated matmul | 227 | 79.84 ms | 55.10 ms | 138.21 ms | 7.24 tok/s | - |
| CPU, **int8** `vdotq_s32` GEMV | 227 | 80.05 ms | 26.09 ms | 109.56 ms | 9.127 tok/s | `a77802d8305178be` |

**The int8 destination works exactly as designed** - the host cost falls from 31.10 ms to 2.65 ms, a 12x
improvement, by reading one byte per weight instead of two. But the net is only **-1.1 ms**: the 70 submits
are worth **3.76 ms of device time in this window, i.e. ~54 us each**, and the host pays 38 us each to
replace them. The two sides are the same size, so the lever cannot close 4.5 ms.

**This retracts the "7.02 ms demonstrated" figure from the f16 run.** That arm's control was 86.86 ms and
its test arm 79.84 ms, but a control taken in the same window as the test reads **83.81 ms**, so 7.02 ms
was cross-window drift plus the effect. The same-window device saving for 70 submits is **3.76 ms**.

Parity also fails (`a77802d8305178be` vs `42f4aeb81c1ef81f`), and the cause is the multi-row path: it
dequantises the weights to f16, so the 128-token prefill differs and the KV cache it builds is not the
NPU's. A shippable version would need the NPU pack kept for prefill and the int8 pack for decode - for a
1.1 ms gain that also needs `DEVICE_IN_FUNCTION_BUG=1` to compile inside the block's `@function` context.
Not worth shipping; reverted, and the tree is back to 297 submits.

**What this rules out.** The submit-latency lever is real but exactly cancelled by the cost of doing the
same arithmetic elsewhere. Closing Gemma4's 4.8% needs the per-submit cost itself to fall, which means
fewer dependent round-trips to the host (the reference's fused norm/quant chain design), not a different
destination for two small ops.

## The Gemma4 decode floor: only bandwidth can flip the row

With the fitted cost (38.99 us per submit, 29.44 GB/s marginal) the row reduces to one inequality. The
target is RKLLM's 11.12 tok/s = **89.93 ms per token**; our CPU half is 9.7 ms pinned; the weights are
2.229 GB and cannot shrink.

| variant | device | total | tok/s |
| --- | --: | --: | --: |
| measured now (87% of DDR, 297 submits) | 87.40 ms | 97.10 ms | 10.30 |
| 92% of DDR, 297 submits | 83.28 | 92.98 | 10.75 |
| **96% of DDR, 297 submits** | 80.29 | **89.99** | **11.11** |
| 100% of DDR, 297 submits | 77.55 | 87.25 | 11.46 |
| 100% of DDR, zero CPU, 297 submits | 77.55 | 77.55 | 12.90 |
| 87% of DDR, 210 submits | 84.01 | 93.71 | 10.67 |
| 87% of DDR, **250** submits (structural floor) | 85.57 | 95.27 | 10.50 |
| 94% of DDR, 250 submits | 79.92 | 89.62 | **11.16** |

**Chaining cannot flip this row.** Only **46 of the 297 submits are removable at all** - 35 `ffn_down`
K-tiles (forced by the 4096 wall) and 11 lm_head chunks - so the structural floor is ~250, and 250 submits
at today's 87% of DDR reads **95.27 ms, i.e. worse than the 297-submit row**. Even the ideal of 70 submits
would leave `66.0 + 2.7 ms` of device time, and the inequality would still be decided by bandwidth.

The single term that decides the row is **weight-stream bandwidth: 87% -> 94% of DDR**, worth 89.62 ms at
250 submits and 89.99 ms even at 297. Everything else has been measured and is either at physics
(attention 9.019 vs 9.012 native, qkv fused, pools no-ops at m=1, offload nets 1.1 ms) or structurally
fixed (6 dependent Linears per block, 46 forced submits, 2.229 GB of weights).

### The DSOCR expert loop is not horizontal-add bound

`q8_grouped` folded each Q8 block's scale with `vaddvq_s32` immediately: `blocks/4` block-groups x 4
cross-lane adds = **40 horizontal reductions per (row, pair)**, each ~5 cycles on A76 against ~1 for the
vector FMA replacing it. Rewriting it to accumulate in four float lanes (`vfmaq_f32` + `vcvtq_f32_s32`)
and reduce **once** per (row, pair) removed 39 of the 40.

| arm | prefill | parity |
| --- | --: | --- |
| serial fold (`vaddvq_s32` per block) | 3153 ms | baseline |
| lane accumulator, one `vaddvq_f32` | **3111 ms** | `rel 2.404e-07` / `2.910e-07` vs per-pair, PASS |

**1.3%, i.e. noise.** The reduces were not the cost. Working the load counts says why: per (pair, row)
the loop touches the activation once (k bytes) and per (row) the weights once, so both streams are already
minimal and the inner loop is throughput-bound on the `vdotq` issue itself. Reverted rather than shipped on
a single-sample 1.3%.

### Two serial classes, and only one is parallelisable### Two serial classes, and only one is parallelisable

The decode ledger's serial CPU classes were classified from their captured sources
(`docs/rknpu/results/gemma4-src/`):

| kernel | calls | instrumented ms | verdict |
| --- | --: | --: | --- |
| `E_512_3` | 213 | 1.83 | **splittable**: writes `val0 + Lidx0*3 + {0,1,2}`, reads `val3 + Lidx0*12..+11`, disjoint per iteration |
| `r_384_4` | 176 | 1.72 | **NOT splittable**: `buf0[0] += ...` over all 384 iterations, then `sqrtf` - a reduction |

So only ~0.6 ms of the CPU half is even available to a four-way split, which is below the run-to-run spread
and cannot be verified in this board's clock state.

## Gemma4: the weight stream itself, measured directly

The 87%-of-DDR marginal in the cost model came from an end-to-end fit, never from a sweep. Measuring the
stream directly (`extra/rockchip/bench_stream_bw.py`: one synthetic int8 weight, the same total bytes
delivered as 1/3/6/12 fused calls, device time from `fused_stats[7]`, NPU and DDR clocks read after each
arm) corrects it:

| calls | n per call | device ms | GB/s | DDR clock during the arm | % of **that** DDR clock |
| ---: | --: | --: | --: | --: | --: |
| **1** | 12288 | 1.18 | **16.03** | 1.07 GHz | **94%** |
| 3 | 4096 | 2.43 | 7.76 | 0.53 GHz | 92% |
| 6 | 2048 | 2.61 | 7.24 | 1.00 GHz | 43% |
| 12 | 1024 | 3.09 | 6.10 | 1.00 GHz | 36% |

Two findings, one of which invalidates a number this document was quoting.

**1. The stream reaches ~93% of DDR, not 87%.** At DDR 1.07 GHz (16.9 GB/s) the single call moves
16.03 GB/s = 94%. The "47% of 33.79" that the raw table shows is an artefact of the DDR clock being at
1068 MHz rather than 2112; normalised, the same kernel is at 94%. So 87% was the *effective* marginal of
the fit (bytes plus 39 us per submit), not the achievable stream.

**2. DDR does not hold its clock at these duty cycles.** The 3-call arm read **0.53 GHz** during
measurement while its neighbours read 1.07 and 1.00 GHz. That is the governor, not the kernel: between
bursts the memory controller drops to 528 MHz, and a decode step that alternates 85 ms of NPU with 10 ms
of CPU gives it exactly that opportunity. This is the measured reason every number on this board moves
between windows, and it is what `prepare_clocks_rk3588.sh` pins.

**3. Splitting a call is strongly harmful, so the unsplit packing is correct.** 1.18 ms for one 12288-wide
call against 2.43 ms for three 4096-wide ones - the same bytes, twice the device time. Fewer, larger calls
are worth ~2x per byte at this size, which rules out any n-split granularity as a route to 94%.

**4. In the model, DDR is already at 2.11 GHz - the low clock was the harness, not the model.** Reading
`dmc/cur_freq` inside the measured decode loop (`fused_breakdown.py`) gives **2.11 GHz** and NPU 1.00 GHz
on every trial. The sweep's 0.53-1.07 GHz was a duty-cycle artefact: a standalone call is 1.2 ms of device
followed by 3.5 ms of host, a 25% duty, so the memory governor never ramps. A real decode step is 85 ms of
device to 10 ms of host, i.e. 90% duty, and DDR holds 2112 there. So `prepare_clocks` is **not** what
separates these numbers, and no sudo step is needed to answer this question.

| quantity, in-model at DDR 2.11 GHz | value |
| --- | --: |
| device time per token | 86.02 ms |
| effective rate (bytes / device) | 25.91 GB/s = **77%** of 33.79 |
| byte phase (device - 11.58 ms of submit latency) | **29.95 GB/s = 89%** of 33.79 |
| same weight bytes as one clean call | **94%** of the running clock |

So the model's byte phase is at **89%** and a clean call reaches **94%**: the gap is **5 points, ~3.6 ms**,
not the 17 points the 77% suggests (the rest is the submit latency that is already priced separately).

Implication for the row: 3.6 ms of stream efficiency plus the 1.1 ms measured from the CPU offload is
**4.7 ms against the 4.5 ms needed** - i.e. the two rows are now within a measurement of each other, and
neither is a wall. Collecting the 3.6 ms means finding why 297 resident buffers stream at 89% where one
contiguous 18.87 MB buffer reaches 94%; the candidate is buffer spread across the IOMMU domain (297
separate packs versus one arena), which is a packing change, not a kernel one.

## The Gemma4 mix is already at its ceiling: 89.6% predicted, 89% measured

The claim that a contiguous pack arena would lift the byte phase from 89% to a single call's 94% was
tested by measuring the model's **own shape mix** in a synthetic harness (`bench_stream_bw.py --mix`:
each of the ten `(n, k)` geometries with its ledger call count, device time from `fused_stats[7]`,
efficiency against the DDR clock read per arm):

| shape | calls | MB/call | device ms (all calls) | % of running DDR clock |
| --- | --: | --: | --: | --: |
| 12288x1536 | 55 | 18.87 | 64.39 | 94% |
| 1536x4096 | 82 | 6.29 | 66.81 | 91% |
| 24384x1536 | 10 | 37.45 | 12.30 | 90% |
| 1536x2048 | 43 | 3.15 | 18.24 | 88% |
| 1536x512 | 35 | 0.79 | 5.42 | **60%** |
| 2048x1536 | 16 | 3.15 | 6.90 | 86% |
| 2560x1536 | 12 | 3.93 | 6.23 | 90% |
| 256x1536 | 35 | 0.39 | 4.00 | **41%** |
| 4096x1536 | 4 | 6.29 | 3.24 | 92% |
| 18304x1536 | 1 | 28.11 | 1.73 | 95% |

Weighted by each shape's share of the time, the mix predicts **89.6%**, and the model measures **89%**.
So the mix, not the buffer layout, sets the efficiency: the big geometries already run at 90-95%, and the
two small ones (41% and 60%) are the whole deficit - which is exactly the pair the CPU offload experiment
targeted, and that offload netted only 1.1 ms because the host replacement costs what the submit saved.

**This kills the contiguous-arena idea before it was built.** `RockchipAllocator._alloc` issues one
`MEM_CREATE` per buffer and the driver maps pages, so IOVA coalescing would not make physical pages
contiguous either; and the measured mix says the 5 points to a single call's 94% are a property of calling
small geometries 297 times, not of where they live. There is no packing change that recovers the 3.6 ms.

The Gemma4 decode row is therefore at its structural limit: 89.6% of DDR for its call mix, 11.58 ms of
submit latency on 297 dependent calls, 9.7 ms of CPU. Only reducing the number of dependent calls moves it,
and 46 of the 297 are forced by the 4096 K wall and the 11-chunk lm_head.

## Why Gemma4's submits cannot be chained: six Linears, six inputs

The remaining proposal was to keep an activation resident across an adjacent pair of the six per-block
Linears so the pair issues one submit. The block's data flow (`tinygrad/llm/gemma4.py:155-165`) rules it
out, and not for a reason any kernel change could fix:

| Linear | its input | what separates it from the previous one |
| --- | --- | --- |
| `attn_qkv` | `attn_norm(x)` | - |
| `attn_output` | attention result | RoPE, q/k norm, softmax, value matmul (CPU) |
| `ffn_gateup` | `ffn_norm(h)` | residual add + norm |
| `ffn_down` | swiglu output | swiglu (elementwise) |
| `inp_gate` | `h` (post-FFN residual) | nothing shared with the others |
| `proj` | `gelu(inp_gate(h)) * side` | `gelu * side` (elementwise) |

**No two of the six consume the same tensor**, so no pair shares a submit: merging requires either a
common input (none) or an NPU-side elementwise unit to bridge them (the CNA has none exposed by this
register recipe). The reference behaves identically - it issues 280 submits to our 297.

That closes the submit count as a lever: 6 x 35 = 210 are structural, 46 more are forced (35 `ffn_down`
K-tiles at the 4096 wall, 11 lm_head chunks), and the last 41 are extra tiling of `attn_output`.

### The consequence, in one line

At the best measured stream (94%, which only the large geometries reach) and the 256-submit floor:

```
2.229 GB / (33.79 x 0.94) = 70.2 ms  +  256 x 38.99 us = 9.98 ms  +  9.7 ms CPU  =  89.9 ms
```

which is **exactly the 89.93 ms that 11.12 tok/s requires**. The row is not impossible; it is a
break-even that needs 94% stream efficiency *and* the submit minimum *simultaneously*, where the model
currently sits at 89.6% and 297. Neither margin is available on its own (bandwidth is mix-limited at
89.6%, the submits are structurally 256+), and together they are worth the 4.5 ms.

### DSOCR NPU prefill: neither the loops nor the syncs account for 13 s

Two candidate explanations were tested and both fail.

**The counted C loops are 70-226 ms for the whole 6-block prefill**, at DeepSeekOCR's real values
(pairs 768, 896x1280 / 1280x896, 66 tasks): quantise 983k + 688k abs-max evaluations and 6.9M + 4.8M code
writes, cmd build 7,128 words copied and 198 words patched, dequantise 4.1M + 5.9M operations. Nothing is
`O(experts^2)`, `O(pairs^2)`, or sized by the pack - `params[15] + e*expert_bytes` computes an address and
reads no weight bytes. Against 13 s that is two orders of magnitude short.

**The four `sync_mem` ioctls are ~1.9 ms**, measured directly rather than argued from the driver source:

| buffer | TO_DEVICE | FROM_DEVICE | x 12 calls |
| --- | --: | --: | --: |
| planes 3.9 MB | 0.08 ms | 0.08 ms | 1.9 ms |
| codes 1.0 MB | 0.02 ms | 0.02 ms | 0.5 ms |
| cmd 8 KB | 0.01 ms | 0.01 ms | 0.1 ms |

**And `npu_ms` never measured this path at all.** `hw.submit_count` is incremented only in
`RockchipMatmul.__call__` (`ops_rockchip.py:448`) and `fused_stats` only by fused C Linears handed
`dev.fused_stats_addr` (`npu_linear.py:952`); `npu_experts_prefill.py` contains neither and submits via its
own raw ioctl at `:126`. So the `0.1 s in npu` printed by the bench is the *other* 71 Linears, and this
path's device time has never been measured.

That leaves the submit itself as the only unmeasured term: ~1 s per call across 12 calls is the 13 s. It is
not yet established whether that is NPU execution, a wait in the blocking ioctl, or the driver's error
path - the instrumentation that would separate them is five `uint64` accumulators passed like `params[7]`
already passes `self.status`, bracketing the four ioctl sites and the whole call.

### DSOCR NPU prefill: 99.5% of the time is the submit ioctl, at ~1.06 s per call

Phase counters are now in the emitted C (nine `uint64` accumulators in a slot the params block already
passed like `params[7]`/`self.status`, reset after priming so retries are not attributed to the measured
forwards). Two blocks, one warm-up and one trial, 12 calls:

| phase | total | per call | share |
| --- | --: | --: | --: |
| **submit ioctl** | **12,690.50 ms** | **1,057.54 ms** | **99.5%** |
| quantise | 38.43 ms | 3.20 ms | 0.3% |
| dequantise | 18.08 ms | 1.51 ms | 0.1% |
| four `sync_mem` (payload, cmd, planes TO, planes FROM) | 2.07 ms | 0.17 ms | 0.0% |
| cmd build (66 slots) | 0.22 ms | 0.02 ms | 0.0% |
| **sum of phases** | **12,749.30 ms** | 1,062 ms | 100% |

So the 13 s was one blocking ioctl call per expert GEMM, and each takes ~1.06 s. Against the task's actual
work - 768 pairs x 1280 x 896 is 1.76 GFLOP, ~1 ms at this board's 1.97 TFLOP/s - **the submit is ~1000x
the compute it should be doing**.

**Split of the submit.** Reading the driver's own elapsed field (`Submit.user`, the same one
`npu_linear` reports as device time) separates the device from the wait:

| | total | per call | share |
| --- | --: | --: | --: |
| submit ioctl | 6,364.93 ms | 530.41 ms | 99.0% |
| **NPU elapsed** (`submit.user`) | **142.86 ms** | **11.90 ms** | **2.2%** |
| **wait** (submit - NPU) | **6,222.07 ms** | **518.51 ms** | **97%** |

So the NPU does the expert GEMM in **11.90 ms per call** - the expected order - and the blocking ioctl
then waits ~0.5-1.0 s for a completion. **It is a wait, not compute, and not an icotl error** (the C returns
early on `err`, and the dequantise ran on all 12 calls).

The obvious cause is interrupt-wake latency: with the worker pinned to the A76 cluster CPU0 idles, and the
reference keeps a parked spinner on the interrupt CPU for exactly this (`ONPU_ASYNC_IRQ_WAKE` /
`idle_helper`, a module this tree carries and never used). **It was tested and does not explain it**:
activating `idle_helper()` for the chains changed the wait from 518.51 to 1,049.53 ms per call against
11.01 ms of NPU time, i.e. no improvement. Reverted.

What remains is a driver-level wait with no in-tree lever: the ioctl blocks ~1 s after the device is done,
and neither the IRQ helper nor the phase ordering changes it. Confirming it needs the driver's own trace of
what the completion waits on, which this tree does not expose.

**Earlier reading, superseded.** The driver's reset counter rose **38 -> 88 across the two instrumented
runs**, i.e. ~25 `RKNPU: soft reset, num: 6` per run for 12 measured calls plus priming. Each call is
therefore faulting and paying the driver's recovery, and ~1.06 s is what that recovery costs. This is the
same failure the C body documents: the plane buffer is invalidated by the previous `FROM_DEVICE`, and a
submit that follows a chain switch fails with `status=30`. The phase counter now puts a number on it -
1.06 s per faulted submit - which no timing estimate had before.

The same patch machinery is known-good elsewhere: the fused INT8 Linear builds its bodies with
`_int8_matmul_body` and patches them per call, and it runs at 89.6% of DDR. So the fix is an audit of
`npu_experts_prefill`'s patch words (`LHS_WORD`, `RHS_WORD`, `DST_WORD`, and the `tmpl + (m-1)*BODY`
template selection) against the working `npu_linear` path - with the caution that a malformed submit on
this board has soft-reset it before, so it should be diffed and checked at m=1 against a known output
before any further 6-block run.

This also explains why the 2-block arm read 9.6 s against a 3.2 s CPU baseline: the NPU path is doing
~1000x the necessary work per submit, so more layers only add more of the same.

### DSOCR: the expert GEMM is 55% of the prefill, measured by ablation

Before porting 1,700 lines, the share had to be known. `--ablate-q8` replaces the expert GEMM bodies with
zeros, so the difference is the GEMM and nothing else - same build, same window:

| arm | prefill | decode |
| --- | --: | --: |
| q8 expert GEMM (shipped) | **3180 ms** | 27.68 tok/s |
| expert GEMM zeroed (`--ablate-q8`) | **1435 ms** | 49.19 tok/s |

**The expert GEMM is 1745 ms of 3180, i.e. 55%** (at the pinned row that is ~532 ms of 968, leaving
436 ms of everything else). So the row's arithmetic is fixed for the first time: beating 701.21 requires
the expert GEMM at **<= 265 ms**, a 2x improvement, and nothing else in the model needs to move.

**But the port does not follow automatically.** The reference's own operator numbers for its NPU expert
APIs (`bucketed_experts.md`, E64, 128 tokens/top-6, width 1792, depth 1280) are **40.72 ms fixed and
44.23 ms dynamic per operator run**, with speedups of 0.925x / 1.188x / 0.852x against its fixed NPU shape.
Spread over this model's ~33 expert projections that is ~1.3 s of NPU - worse than the 532 ms it would
replace. And this tree's own kernel-level NPU figure (6.72 ms per 768 pairs) is explicitly marked as not
extrapolable to a row, having failed that way twice.

So the port is worth doing only if one in-model projection beats ~16 ms (532/33), and the reference's own
published operator times suggest it may not. The cheap pre-check is therefore a **single NPU expert
projection measured in-model**, not the full 1,700-line port.

### Frame cleanup: dead `acc[]` removed and `facc` hoisted, neutral

The grouped template still declared `float acc[{pairs}];` (3 KB of frame) that nothing used - every
reference is `facc[]` - and `facc` was declared *inside* the row loop. Removed and hoisted:

| | before | after |
| --- | --: | --: |
| `q8_grouped_768_896_1280` | 317.27 ms | 317.92 |
| `q8_grouped_768_1280_896` | 172.37 | 172.34 |
| prefill wall | 749.8 ms | **749.1 ms** |

Neutral (parity 2.404e-07 / 2.910e-07 unchanged). Kept as correctness hygiene - 3 KB of dead frame and a
per-row re-declaration - with no speed claim. The compiler was evidently already allocating it away.

### Why the two suggested decompositions are not the next test

Both were considered against what has been measured, and both look like repeats:

- **A fused gate/up pass over one shared activation tile** needs, per iteration, two weight streams and two
  accumulator sets - which is structurally the j-blocking that measured **864.4 vs 755.9 ms**, and it would
  reuse the same activation that the gate/up hoist already showed costs nothing to re-derive (758.5 vs
  755.9 ms). Its two claimed benefits are both already measured at zero or negative.
- **A repacked block layout for wider aligned loads** is capped by the ISA: NEON loads are already 128-bit,
  and the current 2-byte offset was measured at **1.023x**.

So neither is worth a build on this evidence. What is left is a change no measurement here supports
guessing at - different arithmetic (e.g. int16 activations with a wider MAC), or fewer, larger expert
matmuls via a routing-aware repack - and both are design work, not edits.

### Software prefetch: ~1%, confirming the stream is latency-bound with little left### Software prefetch: ~1%, confirming the stream is latency-bound with little left

The expert stream moves 2.0 GB/s of the 33.79 ceiling with the core at ~30% of sdot peak, i.e. it waits on
loads. Pulling the next block-group in during the current one - `__builtin_prefetch`, which cannot change a
value, so parity is untouched (2.404e-07 / 2.910e-07):

| | before | with prefetch |
| --- | --: | --: |
| `q8_grouped_768_896_1280` | 326.97 ms | **317.27** |
| `q8_grouped_768_1280_896` | 173.12 | 172.37 |
| prefill wall | 758.5 ms | **749.8 ms** |

About 1% on the row (3% on gate/up). It confirms the diagnosis - the kernel is waiting on loads, not
bandwidth and not clocks - and it also shows how little latency headroom a prefetch can recover: the
distance is already one block-group, and the L2 cannot hide more without more independent streams, which is
what j-blocking tried and what cost 14%.

Kept (no risk, parity identical) but at its true size: the DSOCR row stands at **749.8 ms**, 6.9% above
701.21.

### Hoisting the duplicate quantise: 11 calls removed, no time saved### Hoisting the duplicate quantise: 11 calls removed, no time saved

`prepare_grouped` was added so gate and up share one route + one `quantize_rows(xf)` + one allocation,
with `grouped(..., pre=...)` taking the result; `model.py` computes it once for the pair. Parity held
(2.404e-07 / 2.910e-07) and the call count fell as intended:

| | before | after |
| --- | --: | --: |
| total calls in the prefill | 445 | **434** |
| `qz_row` | 31 | **20** |
| `q8_route` | 4 | **2** |
| expert `q8_grouped` | 325.12 + 172.00 ms | 326.97 + 173.12 ms |
| **prefill wall** | **755.9 ms** | **758.5 ms** |

**Neutral.** The duplicate quantise and route were real and are now gone, but they cost nothing measurable,
so the probe's 18.4 ms intercept is probe-side overhead (`Tensor.empty` and `.contiguous()` copies per
call), not in-model cost. The "~145 ms of per-call preparation" that the intercept suggested is therefore
**not** there - the expert class's 15.1 ms per call is essentially all row work.

Kept because it is strictly less work at parity, but **no speed claim**: the eighth remedy, and the second
one the fitted intercept misled.

### The expert path re-quantises per projection, and that is ~145 ms of the 497### The expert path re-quantises per projection, and that is ~145 ms of the 497

Sweeping the expert's row count in the probe separates fixed from per-row cost:

| n | weights | ms | GFLOP/s |
| --: | --: | --: | --: |
| 64 | 5.2 MB | 19.16 | 6.6 |
| 256 | 21.0 MB | 23.33 | 21.6 |
| 896 | 73.4 MB | 29.02 | 60.7 |

Fitting those three points: **time = 18.4 ms fixed + 0.0119 ms per row**. At n=896 the row work is only
~10.7 ms of 29.02 - so **63% of a `grouped` call is fixed cost**, not the GEMM. That fixed part is
`quantize_rows(x)` (768 x 1280 elements), the route kernel and three `Tensor.empty` allocations, and the
model executes it **once per projection** - 33 times per prefill.

In-model the expert class is 497 ms over 33 calls = 15.1 ms each against ~10.7 ms of row work, so roughly
**145 ms of the 497 is per-call activation preparation**, and gate/up quantise the *same* activation twice
because they share `xf` and `rm_pairs`. Hoisting the quantise (and the route for gate/up) out of the
per-projection path is therefore worth up to ~100 ms - more than the 54 ms the row needs - and it is a
plumbing change, not a kernel one.

This also explains why seven kernel-level remedies failed: at n=896 the body is ~10.7 of 15.1 ms, so even a
perfect body leaves 4.4 ms per call of overhead, and several of the "kernel" experiments moved a term that
was already the smaller half.

### j-blocking is refuted as well (864.4 vs 755.9 ms)### j-blocking is refuted as well (864.4 vs 755.9 ms)

The four-worker split loses per-worker throughput at a constant 2.26 GHz with the aggregate stream at only
2.0 GB/s of 33.79, which points at memory-level parallelism. The direct fix - two output rows per iteration,
each with its own weight stream and accumulator set, the single-row body kept as the odd-row tail - was
implemented as a full template rewrite (no offset splicing) and gated:

| kernel | float-lane | + j-blocking |
| --- | --: | --: |
| `q8_grouped_768_896_1280` | 325.12 ms | **399.88** |
| `q8_grouped_768_1280_896` | 172.00 | **206.58** |
| prefill wall | **755.9 ms** | **864.4** |

Parity held exactly (2.404e-07 / 2.910e-07) and it is 14% slower: the second accumulator set and doubled
load code cost more than the extra outstanding stream buys. Reverted.

That is the seventh DSOCR hypothesis measured and refuted (alignment, staging, runtime-c, specialisation,
clock scaling, bandwidth, j-blocking), and it is the one the evidence pointed at most directly. The kept
version stands at 755.9 ms.

### The split blind spot in my own probe, and what the contention probably is### The split blind spot in my own probe, and what the contention probably is

`q8_split_scaling.py` never imported `decode_measure`, so unlike every in-model bench (`bench_llm` ->
`decode_measure` pins to the A76 cluster) it ran **unpinned** and EAS could park pool workers on the A55s.
Fixed and re-run:

| arm | unpinned | pinned |
| --- | --: | --: |
| serial | 68.05 ms (25.9) | 69.87 ms (25.2) |
| split x1 | 69.41 (0.980x) | 68.57 (1.019x) |
| split x2 | 44.02 (1.546x) | 44.14 (1.583x) |
| split x4 | 32.97 (2.064x) | 32.92 (**2.122x**) |

Placement was not the cause - the contention survives pinning - but the probe now measures the same
protocol as the model.

**Clock scaling is refuted: CPU6 holds 2.26 GHz in every arm**, including four workers (sampled every 5 ms
during the timed loop):

| arm | ms | GFLOP/s | per worker | speedup | cpu6 clock |
| --- | --: | --: | --: | --: | --- |
| serial | 70.71 | 24.9 | - | 1.000x | 2.26 GHz |
| split x1 | 71.97 | 24.5 | 24.5 | 0.983x | 2.26 GHz |
| split x2 | 46.62 | 37.8 | 18.9 | 1.517x | 2.26 GHz |
| split x4 | 36.14 | 48.7 | 12.2 | 1.957x | 2.26 GHz |

So the limit is a genuine shared **memory-hierarchy** effect: per-worker throughput halves at constant clock,
and the aggregate weight stream is only **2.0 GB/s of the 33.79 GB/s ceiling**. That is L2-miss latency with
insufficient memory-level parallelism - the kernel issues one 34-byte block per row per group with no
independent rows in flight - not bandwidth and not power. The candidate fix is therefore to block over `j`
(process 2-4 rows at once so several weight streams are outstanding per worker), which is a kernel change
with no counter to guide it beyond this measurement.

The earlier guess that it was all-core clock scaling is withdrawn: the sampler shows 2.26 GHz throughout. The aggregate stream is
2.2 GB/s of a 33.79 GB/s ceiling, so it is not bandwidth; handoff is free (x1 = 1.019x); and four workers
delivering 2.12x while each falls from 25.7 to 13.4 GFLOP/s is what one core boosting and four not looks
like. If that is the mechanism, a 4x split is **not attainable** and the ~248 ms figure is not available -
which makes the non-expert 259 ms the only remaining place the 54 ms can come from.

Distinguishing the two needs the A76 frequency read during a 1-core and a 4-core run: if the four-core arm
sits lower, it is power/thermal and structural; if it holds 2.256 GHz, it is a real shared-resource stall.

### After the float-lane fix the split is the dominant inefficiency### After the float-lane fix the split is the dominant inefficiency

Re-running the worker sweep against the kept kernel (`q8_split_scaling.py`, same projection):

| arm | ms | GFLOP/s | per worker | speedup |
| --- | --: | --: | --: | --: |
| serial | 68.05 | **25.9** | - | 1.000x |
| split x1 | 69.41 | 25.4 | 25.4 | 0.980x |
| split x2 | 44.02 | 40.0 | 20.0 | 1.546x |
| split x4 | 32.97 | **53.4** | **13.4** | **2.064x** |

The float-lane change raised the serial rate 1.38x (18.7 -> 25.9 GFLOP/s), and the split's relative gain
**got worse**, 2.376x -> 2.064x, with per-worker throughput now falling 25.9 -> 20.0 -> 13.4. So contention
survives the kernel change and is now the largest single inefficiency in the row:

| if the split scaled | expert GEMM | prefill |
| --- | --: | --: |
| 2.06x (now) | 497 ms | 755.9 ms |
| 4.00x | ~248 ms | **~507 ms** |

**The mechanism is unidentified**, and it is not any of the five things already measured (handoff is free at
x1, alignment 1.023x, staging 0, runtime-c 1.161x, specialisation 3.7x worse). Per-worker throughput falling
as workers rise, with a shared activation set and disjoint weight slices, is the signature of a shared-resource
limit - but the aggregate is only 2.2 GB/s, far from DRAM, so it is not bandwidth as usually measured. Naming
it needs a counter this tree does not have (per-worker cycle counts), and guessing at it has already cost
five hypotheses.

### The runtime-c specialisation is refuted, and it is 3.7x worse### The runtime-c specialisation is refuted, and it is 3.7x worse

The isolated body measured a compile-time pair bound at 1.19x over a runtime one (35.3 -> 42.1 GFLOP/s), so
the kernel got three specialised bodies (`c <= 8`, `c <= 16`, generic) with padded lanes pre-defined and the
store loop still bounded by the real `c` (an out-of-range `slots[]` write would corrupt the next expert's
rows, which parity cannot see). Parity held exactly (2.404e-07 / 2.910e-07) and the result was:

| kernel | float-lane | + specialisation |
| --- | --: | --: |
| `q8_grouped_768_896_1280` | 325.12 ms | **1207.15** |
| `q8_grouped_768_1280_896` | 172.00 | **655.09** |
| prefill wall | **755.9 ms** | **2195.3** |

3.7x slower. The padded lanes compute 16 pairs for a `c` of ~12, which is only 33% more work, and three
bodies is 3x the code - but neither explains 3.7x, so the accumulators did not reach registers and the
isolated body's 1.19x does not transfer. Reverted; the kept version remains 755.9 ms.

The lesson is narrower than "specialisation is bad": the 1.19x in `align_bench.c` compared bodies whose
accumulator was a single scalar, not a 16-lane array, so the benchmark never measured the thing the
specialisation was supposed to fix.

### The float-lane accumulator: DSOCR prefill 943.2 -> 755.9 ms (kept)### The float-lane accumulator: DSOCR prefill 943.2 -> 755.9 ms (kept)

The isolated body said the four-scale tail costs **1.40x** (35.3 -> 25.3 GFLOP/s), and it is 39 of the 40
`vaddvq` per (row, pair). Replacing the four cross-lane reductions with four `vfmaq_f32` lanes and one
final `vaddvq` per (row, pair), gated on parity:

| | before | after | speedup |
| --- | --: | --: | --: |
| `q8_grouped_768_896_1280` | 447.03 ms | **325.12** | 1.375x |
| `q8_grouped_768_1280_896` | 234.90 | **172.00** | 1.366x |
| expert GEMM total | 682 ms | **497** | **1.372x** |
| **prefill wall** (100% attributed) | **943.2 ms** | **755.9 ms** | **1.248x** |

Parity `check_q8_experts.py`: PASS, rel 2.404e-07 / 2.910e-07. Kept.

**This retracts my earlier rejection of the same change.** It was reverted on a single 3111-vs-3153 ms
comparison - two samples from different arms, the exact test this session has repeatedly shown to be
worthless - while the isolated body had already said 1.40x was available. The change is worth **1.37x**.

DSOCR prefill is now **755.9 ms** against RKLLM's 701.21: a 7.8% gap, down from 38%. The remaining 54 ms is
the runtime-`c` cost the benchmark measured next (1.19x on the expert GEMM, which would give ~677 ms).

### The split's sublinearity is contention, and the wrapper is free### The split's sublinearity is contention, and the wrapper is free

Sweeping the worker count (`q8_split_scaling.py`, same projection, program cache cleared per arm):

| arm | ms | GFLOP/s | per worker | speedup |
| --- | --: | --: | --: | --: |
| serial | 94.23 | 18.7 | - | 1.000x |
| split x1 | 94.27 | 18.7 | 18.7 | **1.000x** |
| split x2 | 55.95 | 31.5 | 15.7 | 1.684x |
| split x4 | 37.79 | 46.6 | **11.7** | 2.494x |

1. **The wrapper is free** - one worker is byte-for-byte the serial time (94.27 vs 94.23 ms), so the pool
   dispatch and the `_part` split cost nothing. That rules out handoff as the cause.
2. **Per-worker throughput falls monotonically** (18.7 -> 15.7 -> 11.7), which is contention, not load
   imbalance - the n-slices are equal by construction.
3. **The x4 aggregate (46.6) is barely above one isolated core (40-45, `align_bench.c`)**, so four workers
   are buying almost nothing over one. Whatever binds is shared.

That last point is the important one for the target: if ~47 GFLOP/s is a ceiling this access pattern hits
regardless of worker count, then 2x on the expert GEMM cannot come from the split, and must come from the
second gap - the serial kernel's 18.7 GFLOP/s against the isolated body's 40-45 on ONE core. Closing that
would put a single thread at ~40 and the row at 682 -> ~340 ms without touching the split at all.

### The four-way split gives 2.376x, not 4x - so there are two independent 2x gaps### The four-way split gives 2.376x, not 4x - so there are two independent 2x gaps

`q8_split_scaling.py` runs one grouped projection (768 pairs x 896 x 1280 = 1.76 GFLOP) with `q8_grouped`
present in `THREAD_SPLIT` and removed, clearing `_grouped_program` between arms so the transform actually
recompiles:

| arm | ms | GFLOP/s |
| --- | --: | --: |
| serial (no split) | 93.77 | **18.8** |
| 4-way split | 39.47 | **44.6** |
| speedup | **2.376x** | (4x would be 4.000x) |

So my "21.7 per core" was wrong in both directions, and the gap is **two gaps**:

1. **The split scales 2.38x, not 4x.** Under split each thread runs at 11.1 GFLOP/s against 18.8 running
   alone, i.e. a thread is 1.7x slower when sharing - contention or pool handoff, not arithmetic.
2. **The serial kernel runs at 18.8 GFLOP/s** against the isolated body's 40-45 (`align_bench.c`), a 2.2x
   difference in the body itself, which none of the three refuted hypotheses (alignment 1.023x, staging 0,
   runtime-c 1.161x) explains.

Either gap closed is worth ~2x on the expert GEMM, and 2x is what the row needs (682 -> 341 ms, total
597 ms against 701.21). They are now separate, independently testable targets: the split's scaling for the
first, and whatever differs between this body and the benchmark's for the second.

(The probe's absolute 39.47 ms is higher than the in-model 20.3 ms because the probe re-quantises the
activation and re-routes on every call, which the model does once per forward; only the ratio is used.)

### Three loop-level causes refuted; what is left is the split's scaling### Three loop-level causes refuted; what is left is the split's scaling

The runtime-`c`/register hypothesis was the third, and it is refuted in the same harness
(`align_bench.c`, added arm: identical arithmetic with the pair count as a runtime value and the
accumulators in an array):

| arm | ms | GFLOP/s |
| --- | --: | --: |
| compile-time c (12) | 15.34 | 40.1 |
| runtime c | 17.82 | 34.5 |
| ratio | **1.161x** | |

So all three loop-level explanations are measured and small:

| hypothesis | effect | verdict |
| --- | --: | --- |
| weight loads 2-byte misaligned | 1.023x | 2% |
| activation rows gathered | 943.2 -> 946.2 ms | 0 |
| accumulators indexed by runtime `c` | 1.161x | 16% |

That is ~0.2x of a ~1.85x gap (isolated compile-time body 40.1 GFLOP/s against the kernel's 86.8/4 =
21.7 per core), so the body is not where the rest of it is.

**The remaining candidate is the thing the 21.7 assumes: that the four-way split actually gives 4x.** It has
never been measured for this kernel - `q8_grouped` is in `THREAD_SPLIT` and the transform fires
(`transforms applied: {'q8_grouped': 2}`), but the aggregate 86.8 GFLOP/s is divided by 4 to get "per core"
without checking that one thread achieves 21.7 and four achieve 86.8 rather than, say, 34 and 86.8 (2.5x).
The measurement is one projection with `thread_split.THREAD_SPLIT` emptied of `q8_grouped`, against the same
case with it present - two runs of `check_q8_experts.py`'s grouped case, which already prints per-case ms.

### The per-core gap is neither alignment nor activation locality### The per-core gap is neither alignment nor activation locality

Two explanations for 21.7 GFLOP/s per core against the isolated body's 42.1 have now been measured and both
failed:

| hypothesis | test | result |
| --- | --- | --- |
| weight loads 2-byte misaligned (34-byte blocks, inline scale) | `align_bench.c`, aligned vs `+2` | **1.023x** - 2%, not 2x |
| activation rows gathered, c interleaved streams | stage each expert's c rows into one contiguous buffer (parity identical, 2.404e-07) | **943.2 -> 946.2 ms wall**, kernel 447.03 -> 452.84 |

Both changes were reverted. So the 2x is inside the loop's own structure rather than its memory layout: the
`acc[{pairs}]`/`facc[{pairs}]` arrays indexed by a runtime `c`, and the variable-trip-count inner loop, are
the remaining candidates - both of which prevent the compiler from keeping accumulators in registers, and
neither of which a packing or staging change can touch.

### The DSOCR expert GEMM runs at 30% of sdot peak, and 2x flips the row### The DSOCR expert GEMM runs at 30% of sdot peak, and 2x flips the row

The 100%-attributed table puts 682 ms of the 943 ms prefill in the expert grouped GEMM, so its arithmetic is
worth stating: each projection does 768 pairs x 896 x 1280 = 881 M MAC = 1.76 GFLOP, in **20.3 ms** (gate/up)
and **21.4 ms** (down).

| | GFLOP/s | % of peak |
| --- | --: | --: |
| gate/up | 86.8 | 30% |
| down | 82.3 | 29% |
| A76 `sdot` peak, 4 cores (16 MAC/instr x 2.256 GHz x 2) | 289 | 100% |

So the kernel is at **30% of the hardware's integer dot-product peak**, with 3.3x of headroom - and only
2x is needed:

| expert GEMM | total (256 non-expert + expert) | vs 701.21 |
| --- | --: | --- |
| 1.5x -> 455 ms | 711 ms | misses by 10 |
| **2.0x -> 341 ms** | **597 ms** | **beats** |
| 3.0x -> 227 ms | 483 ms | beats |

**The alignment suspect is refuted, and the test produced a better number.** `pack_q8` interleaves a 2-byte
fp16 scale with the 32 codes, so every weight load sits at `p + 2`. Isolating exactly that variable
(`extra/rockchip/align_bench.c`: the same 8 x `vdotq` body, aligned versus `+2`, same working set,
`-march=armv8.2-a+dotprod`, one core):

| arm | ms | GFLOP/s |
| --- | --: | --: |
| aligned | 14.60 | 42.1 |
| `offset+2` | 14.94 | 41.1 |
| ratio | **1.023x** | |

So misalignment costs **2%**, not 2x - the packing change is not worth making and was dropped before it was
written.

The benchmark did measure something more useful: **the isolated body reaches 42.1 GFLOP/s on ONE core**, while
the expert kernel achieves 86.8 GFLOP/s across four cores, i.e. **21.7 per core**. The 2x headroom is real,
and it lives in what surrounds the loop - the per-pair `src[i]` indirection, the gathered activation rows and
the `acc`/`facc` arrays - not in the weight addressing. That is where the 2x has to come from.

### DSOCR's prefill is 79% outside the compiled replay### DSOCR's prefill is 79% outside the compiled replay

With `RC.SITE_TIMING` (per-call `clock_gettime` inside the emitted segments, so the segmentation is the
shipped one and nothing is ablated), the DSOCR prefill reads:

| | ms | share |
| --- | --: | --: |
| **wall** | **4537.8** | 100% |
| attributed to emitted calls | 954.5 | **21%** |
| - of which `q8_grouped_768_896_1280` | 447.03 (22 calls, 20.3 ms each) | |
| - of which `q8_grouped_768_1280_896` | 234.90 (11 calls, 21.4 ms each) | |
| - expert GEMM total | **681.9** | 71% of attributed, **15% of wall** |
| elementwise | 115.39 | 2.5% of wall |
| reduction / norm | 52.62 | 1.2% |
| attention | 22.16 | 0.5% |

**79% of the prefill never reaches the replay.** `RC.COMPILED` is empty after the capture call, while the
one-call-per-segment variant produced 445 named calls - so the replay only engages at one call per segment
and falls back entirely at the shipped 64. `model.py:1202` does JIT the prefill (`prefill_jit =
TinyJit(self.forward)`), so the capture exists; it is the replay that does not attach.

That reframes the 968.01 ms. It is not a model that is 38% slower than the reference's on the same
machinery - it is a prefill **running outside the compiled replay**, which is the same mechanism that makes
Gemma4's prefill beat the live reference. The reference's own prefill runs through `NativeReplay` with a
published execution proof; ours does not attach for this model at all.

**Final correction: the replay runs, and the prefill is 943.2 ms, 100% attributed.** Both earlier readings
were artefacts of the same mistake - taking the baseline before any replay had happened. The counters in the
compiled lib are cumulative since load, so a cold first call (compile included) reads 4546.7 ms with only
21% attributed; one warm replay before the baseline gives:

```
wall 943.2 ms | attributed 938.6 ms (100%) over 445 calls
```

which matches the published 968.01 ms row. The clean decomposition is:

| class | ms | share |
| --- | --: | --: |
| expert grouped GEMM (`q8_grouped_768_896_1280` + `_1280_896`) | **682** | **72%** |
| elementwise | 115 | 12% |
| reduction / norm | 53 | 6% |
| attention | 22 | 2% |
| everything else | 66 | 7% |

**And that reverses the port decision.** With the real non-expert part at 256 ms rather than the ablation's
contaminated 436:

```
256 ms non-expert + 33 x 11.90 ms (our measured NPU projection) = 649 ms  <  701.21
```

So routing the expert GEMM through the NPU wins by 52 ms, where the earlier reading said it would miss by
128. The lever is real: the expert GEMM has to go from 682 ms to ~445 ms, and 11.90 ms per projection
already does that.

**Superseded framing, kept only to mark what was wrong:** it does not fail to attach - it attaches and
then does not execute. The replay's own accounting, printed alongside the site table, reads:

```
compiled 1 | calls_c 445 | calls_py 0 | fell_back 0
envelope c_ms 0.0 | sites 950.1 | arr_ms 0.3 | py_ms 0.0 | segs 0
```

`segs 0` and `c_ms 0.0` mean `Compiled.run` was never entered during the measured prefill, while the C site
timers advanced by 950 ms - so the compiled segments ran through tinygrad's own JIT execution and **our
replay was bypassed**. The per-call table is therefore real, but it is not our replay producing it.

The reference does the opposite deliberately: `rockchip.py:797-802` wraps **every** jit attribute with
`in_phase` (`prefill_jit`, `rollout_jit`, `greedy_prefill_jit`, `greedy_uncached_jit`, `greedy_rollout_jit`,
`embeddings_prefill_jit`, ...) and its own proof counts `prefill_captures` in the **plural**, because one
model can have several prefill jits and each must be routed through the native replay. Our `install()` only
wraps `run_linear(jit=True)` and gets one capture, so anything the model runs through a different jit (or
through a cached linear the patched entry never sees) goes straight to the ordinary executor.

**So the next check is**: which of this tree's jit attributes the patch does not reach for DSOCR, and route
them the way `in_phase` does - wrapping the jit objects rather than relying on `run_linear`'s `jit` flag.

### Two corrections to the DSOCR share, and the instrument that can settle it### Two corrections to the DSOCR share, and the instrument that can settle it

**The ablation overstates the non-expert part.** `--ablate-q8` replaces the expert GEMM with
`Tensor.zeros`, which leaves the gather/scatter and the activation on full-size tensors in the graph - work
the base arm does not do. With the one-call-per-segment ledger the ablate arm read **1541.6 ms of its
1717 ms wall outside the emitted calls**, which is how that contamination shows up. So 1745 ms is a **lower
bound** on the expert GEMM's share, and 436 ms an upper bound on the non-expert part.

**And the one-call-per-segment ledger is the wrong instrument for this model.** On the shipped graph it
reads wall **3899.3 ms** against **975.6 ms** of emitted kernels - 75% outside - because with 445 segments
the executor and the non-`c` plan entries dominate. What it does show, cleanly, is the expert GEMM's weight
inside the emitted work:

| kernel | ms | calls | us/call |
| --- | --: | --: | --: |
| `q8_grouped_768_896_1280` | 454.59 | 22 | 20,663 |
| `q8_grouped_768_1280_896` | 238.77 | 11 | 21,706 |
| **expert GEMM** | **693.36** | 33 | 21,011 |
| everything else emitted | 282.2 | 412 | 685 |

So the expert GEMM is **71% of the emitted kernel time** (693 of 976 ms) at ~21 ms per projection
unpinned, and the non-expert emitted work is 282 ms - i.e. the expert share is between the ablation's 55%
and this 71%, and the earlier "436 ms non-expert, needs <=308" was built on the contaminated number.

**The instrument that can settle it is `RC.CALL_TRACE`** (the path `census_model.py` uses): it times each
call *inside* the shipped 64-call segments, so nothing falls outside the measurement and the ablation is
unnecessary. That is the next measurement, not another ablation arm.

### The DSOCR lever is the non-expert prefill, not the expert GEMM### The DSOCR lever is the non-expert prefill, not the expert GEMM

Two bounds settle where the row can be won.

**The expert path is at its structural floor.** A task addresses one expert's weight matrix, so the task
count equals the number of active experts - 64-66 for this routing - and the CBUF cap (`m <= 51` at k=1280)
would allow only 16 tasks *if rows could be merged across experts*, which they cannot. So 66 tasks and
11.90 ms per projection are structure, not tuning: the bucketed API's 0.925x/1.188x/0.852x against a fixed
shape is consistent with that.

**Which leaves the non-expert prefill as the only term that can move.** With the experts fixed at 33 x
11.90 = 393 ms:

| non-expert prefill | + experts | total | vs 701.21 |
| --- | --: | --: | --- |
| **436 ms (ours)** | 393 | **829 ms** | misses |
| 308 ms | 393 | 701 ms | ties |
| 300 ms | 393 | 693 ms | **beats** |
| 200 ms | 393 | 593 ms | **beats** |

So DSOCR needs its **non-expert prefill at <= 308 ms, from 436** - a 29% cut in attention, norms,
embeddings and the dense path. That is measurable directly: the `--ablate-q8` arm *is* the non-expert
prefill (1435 ms unpinned = 436 ms pinned), and it has never been decomposed by class. Gemma4's prefill
beats the live reference, so the machinery is capable; DSOCR's own attention and dense path have simply
never been profiled here.

### The per-projection threshold, and why the port misses it### The per-projection threshold, and why the port misses it

The pre-check needs no new run: the ablation gives the expert share and the phase counters give what one
NPU projection already costs.

| quantity | value | source |
| --- | --: | --- |
| expert GEMM, unpinned | 1745 ms | 3180 minus 1435 (`--ablate-q8`) |
| pinned scale, 968.01 / 3180 | 0.304 | published row |
| **expert GEMM, pinned** | **531 ms** | **16.1 ms per projection** (11 expert layers x 3) |
| **one NPU projection, measured** | **11.90 ms** | phase counters (`Submit.user`) |
| 33 projections at that rate | 393 ms | plus 436 ms of everything else = **829 ms** |
| needed for 701.21 | <= 265 ms | **8.03 ms per projection** |
| the reference's implied rate | ~5.5 ms | (617.63 - 436) / 33 |

**So the port is not justified.** Our own NPU projection already measures 11.90 ms - 26% better than the
CPU's 16.1 - and at that rate the row lands at **829 ms**: better than 968.01, still 18% short of 701.21.
Reproducing the reference's engine exactly would have to reach **8.03 ms** just to tie and ~5.5 ms to match
its own row, i.e. it would need to be 1.5-2.2x faster than the projection this tree already measures. That is
a kernel-efficiency question about the expert GEMM, not a wiring question, and porting 1,700 lines of wiring
would not answer it.

What would: the same measurement against a **fixed-shape** NPU expert GEMM (the reference's "Fixed NPU
40.72 ms" shape is its own best case, and its dynamic variant is slower than its fixed one), to see whether
8 ms per projection is reachable at all on this recipe.

### The reference solves this in user space, and its engine is archived in this tree### The reference solves this in user space, and its engine is archived in this tree### The reference solves this in user space, and its engine is archived in this tree

No root is needed and none should have been asked for: RKLLM and oNPU both reach their numbers from user
space, and the reference's DSOCR expert prefill is its own code, which is **already archived here** under
`docs/rknpu/results/ref-kernels-all/py/`:

| module | lines | what it is |
| --- | --: | --- |
| `rockchip_npu_experts.py` | **166** | `NPUExperts(gate, up, down, topk)` - `.prepare()`, `.gate_up()`, `.down()`, plus `route_map()`; the compact/routed engine |
| `rockchip_bucketed_int8.py` | 122 | dynamic per-expert row counts, fixed row capacity |
| `rockchip_routed_int8.py` | 110 | routed decode, immutable expert atlas |

Its own documentation also sets expectations honestly (`bucketed_experts.md`): the dynamic expert path
measures **0.925x balanced, 1.188x skewed, 0.852x mixed** against a fixed NPU shape, "dynamic NPU work alone
does not consistently improve the pipeline", and **"768 routed rows currently use 8,192 reserved rows"** -
10.7x reservation waste, with compact row storage named as the next target. Two details of its design differ
from `npu_experts_prefill.py` and are worth noting: experts are distributed **by active ordinal** so sparse
routes balance across three cores, and **fewer than three active experts use one core** - my version always
submits 66 tasks over three cores.

**Porting it is a real port, not a swap**: `rockchip_npu_experts.py` imports `rockchip_cpu._renderer`,
`rockchip_routed_int8`, `rockchip_bucketed_int8` and (transitively) `rockchip_int8`, and none of the four
exists in this tree - `rockchip_cpu.py` and `rockchip_int8.py` are the reference's own CPU-kernel library and
INT8 register recipe, where this tree uses `ops_rockchip._int8_matmul_body`. So the next step is four files
plus a `configure(model, enabled=True)` wiring at the MoE forward, replacing `npu_experts_prefill.py` as the
DSOCR expert path rather than debugging it further.

### DSOCR NPU prefill: root cause is a per-task geometry over the CBUF limit### DSOCR NPU prefill: root cause is a per-task geometry over the CBUF limit

The driver log names the failure rather than the timing:

```
RKNPU: failed to wait job, task counter: 0, flags: 0x5, ret = 0, elapsed time: 6161018us
RKNPU: job timeout, flags: 0x0:
  core 0 irq status: 0x0, raw status: 0xc0000000, require mask: 0x300, task counter: 0xe
  core 1 irq status: 0x0, raw status: 0x40000000, require mask: 0x300, task counter: 0x6
  core 2 irq status: 0x0, raw status: 0x40000000, require mask: 0x300, task counter: 0x0
RKNPU: soft reset, num: 6
```

The cores **stall part-way** (14, 6 and 0 of 22 tasks each) and the completion IRQs (`require mask 0x300`)
never fire, then the 6,000 ms job timeout expires. That is a core stopping mid-chain, not a slow GEMM, and
it is intermittent because the trigger is data-dependent.

The recipe's hard limit is `banks = ceil(m*k*2/32768) <= 4`, i.e. **m*k <= 65536**:

| GEMM | k | max valid m | first invalid m |
| --- | --: | --: | --: |
| `ffn_gate/up` (n=896) | 1280 | **51** | 52 -> banks 5 |
| `ffn_down` (n=1280) | 896 | **73** | 74 -> banks 5 |

`install_npu_prefill` builds a template for every m from 1 to 128 and the C dispatches **one task per expert
with m = that expert's token count**. Routing is 768 pairs over 64 experts - mean 12.0, but skew is normal,
and **any expert above 51 on gate/up writes banks > 4 and stalls its core**. When no expert exceeds the
limit the identical submit completes in **11.90 ms**, which is exactly the split the phase counters found:
~11.9 ms of NPU on the calls that work, and a 6 s timeout on the ones that do not.

**That skew explanation is then refuted by its own test.** Same model, same chains, two prompts - the
benchmark's repetitive text and uniform random ids - measured through the same phase counters:

| prompt | calls | submit | NPU | wait |
| --- | --: | --: | --: | --: |
| repetitive | 6 | 6,261.3 ms | 37.9 ms | 6,223.5 ms |
| random | 6 | 6,267.2 ms | 21.7 ms | 6,245.5 ms |

Both fire **exactly one 6 s timeout per forward** (6,261 ms ~ one 6,000 ms job timeout) and both complete
their other five calls in 3.6-6.3 ms of NPU time. A routing-dependent cause would have changed with the
prompt; this is prompt-independent. So the intermittent character was an artefact of how I sampled it, and
the real trigger is **one specific submit per forward**, which is structural - the chain-switch transition
the C body documents, not an expert's token count.

Correct clamp for the record (it is still a latent bug worth fixing, just not this one): - `row_tile = min(64, 65536 // k)` - and split
any expert whose count exceeds it into `ceil(c / row_tile)` tasks with `m = min(row_tile, c - i*row_tile)`.
That makes the task count dynamic (the chain is currently built for a fixed 66), so it is a real change to
`_encode_task_chain`'s use here, not a constant. The device work itself is already inside budget: 11.90 ms
per call is ~286 ms for a 12-layer expert prefill.

### DSOCR NPU prefill: the failing submit is named - first call to the `ffn_down` chain

A per-call ring in the C (call id, submit wall, `Submit.user`) replaces the averages with the sequence:

```
chain0 (n=896, k=1280):  #0 10.9/10.91  #1 10.8/10.80  #2 11.9/11.91  #3 12.0/12.03 ms
chain1 (n=1280, k=896):  #0 6336.9/0.00  #1 11.4/11.40 ms
```

Format is `submit wall / NPU elapsed`. **The first submit to `chain1` - the `ffn_down` chain - after a
switch times out at 6,336.9 ms, and its next submit is clean at 11.4 ms.** Every other submit in the
forward is 10.5-12.0 ms with NPU almost exactly equal to the wall, i.e. no wait at all. The `0.00` NPU on
the timeout is the driver not writing `hw_elapse_time` on the failure path, not the job being empty.

That is the same pattern the C body documents - *"alternating two chains, the first submit after a switch
failed with status=30 and the retry wrote the full plane"* - now located precisely: the down chain, first
call, every forward, both prompts.

**Why it matters for the row.** The five healthy submits are 11 ms, so the expert prefill's own submit cost
is `12 layers x 3 matrices x 11 ms = 396 ms`, inside the 701 ms budget. Removing the one 6 s timeout per
forward is the entire difference between 968 ms and something under 701.

**It is the plan, not the switch.** The ring index counts calls per chain, so `#0`/`#1` on chain1 are the
first and second *plans* (layer 0's `ffn_down` and layer 1's), not two moments in a switch. Layer 0's down
plan therefore fails on every forward while layer 1's is clean - which also rules out the chain-switch
reading, since both are submitted after the same transition.

**The task-array hypothesis was tested and failed.** It is the one submit input the code never re-synced
(payload, cmd and planes all are), so it was flushed immediately before the submit; the timeout persisted
(and on one run both down submits timed out). Reverted.

**The per-plan values are fine.** Diffing the three `ffn_down` plans (MoE blocks 1, 2, 3) without submitting:

| param | result |
| --- | --- |
| payload / planes / cmd addr + obj, fd, payload.dma, planes.dma, task.obj | **identical** (one shared chain) |
| n=1280, padded=896, expert_bytes=0x118000, pairs=768 | **identical** |
| `params[7]` status pointer | differs - expected, one `ctypes.c_int` per plan |
| `params[15]` codes.dma | differs - expected, per-plan weight buffer |
| codes buffer vs need | 73.4 MB each against 73.4 MB required, **fit = yes**, all three |

So there is no bad per-plan value and no out-of-bounds packing: the plans are structurally identical and
valid. That leaves a **per-forward** effect - the probe ran two forwards (repetitive then random) and **each**
one lost exactly one submit, at its first use of the down chain, with everything after it clean. So the
chain is not permanently broken and the plan is not misconfigured; the first submit to that chain in a
forward faults, and the driver's reset makes the next one work.

**Priming per forward works at 2 layers and fails at 6.** Settling both chains before each forward removed
the fault completely on the 2-layer arm:

| layers | case | submit | NPU | wait |
| --: | --- | --: | --: | --: |
| 2 | repetitive | **64.9 ms** | 64.8 ms | **0.1 ms** |
| 2 | random | 6,397.3 ms | 56.1 ms | 6,341.2 ms |

At 2 layers the six submits run at 10.4-11.4 ms each with no wait at all - against 6,394 ms before - which
confirms the fault is a first-submit effect that a throwaway submit absorbs.

**But it does not scale**: at 6 layers the timeout returns (repetitive 6,260.4 ms of wait, random 12,588.4
ms, i.e. one and two timeouts), with walls of 12.5 s and 15.8 s against a 3.2 s CPU baseline. Since
`prime()` settles each *chain* once and 6 layers add four more plans per chain, the fault tracks the number
of distinct **per-plan `codes` buffers**, not the chain: each plan's weight buffer is synced once at install
and its first submit afterwards is the one that fails.

**The per-plan hypothesis is then refuted as well, and the refutation is informative.** Priming **every**
plan (18 of them, not one per chain) before the forward:

| case | priming | forward |
| --- | --- | --- |
| repetitive | 18 plans, 18 submits, **336 ms**, no faults | **4 timeouts** on chain1 (#0, #1, #4, #5 at 6,320-6,374 ms) |
| random | 18 plans, 19 submits, 6,616 ms | 1 timeout on chain1 (#0) |

`prime()` never faults - 18 eager submits in 336 ms - while the very next forward faults four times on the
same plans and the same buffers. **The difference is the path, not the state**: `prime` calls
`call_eager` (a direct ctypes call, one submit at a time) and the forward uses `call_graph` (the captured
replay). So the 6 s fault belongs to the captured path.

That matches the correctness hazard the DSOCR subagent flagged while reading this file: `self.out` and the
per-chain `planes`/`payload`/`cmd` buffers are **shared by every plan**, so a chain's serialisation rests
entirely on the `after(call)` edge in `call_graph`. If the capture does not preserve that edge between two
plans of the same chain, the second submit can target the plane buffer while the first is still in flight -
which is exactly the "submit after a switch times out" behaviour, and it cannot show up in the eager path
because there is only ever one submit at a time.

**The ordering hypothesis is refuted too, and it exposed a flaw in the comparison.** Forcing every emitted call
into ONE C segment (`MAX_CALLS_PER_SEG = 4096`, so submits cannot interleave):

| ordering | 6-layer submit | timeouts |
| --- | --: | --: |
| default segments | 6,367.8 ms | 1 |
| **one ordered segment** | **19,150.4 ms** | **3** |

Separately, installing `replay_c` in the probe revealed that it had never installed it - so the earlier
"eager priming is clean, the captured forward faults" contrast was between two paths that were **both**
non-replay. The fault is therefore not shown to be replay-specific either; what is reproducible is simply
that these submits fault at a rate that grows with the number of chains and with segment size.

**The shared-buffer hypothesis is refuted as well, and in the opposite direction.** Giving every plan its
own chain (its own `planes`, `payload`, `cmd`, task array - ~4.8 MB per plan, so nothing is shared and the
`after(call)` edge is no longer load-bearing) made it **worse**, not better:

| chains | 6-layer forward, submit | timeouts | wall |
| --- | --: | --: | --: |
| 2 shared (previous) | 6,367.8 / 12,728.5 ms | 1 / 2 | 12.5 / 15.8 s |
| 18 per-plan | **12,787.4 / 50,961.2 ms** | **2 / 8** | 19.0 / **60.3 s** |

So sharing the buffers is not the fault; each new chain simply adds another first-use opportunity for it.
Reverted to the shared-chain state.

**Everything tested in the user space is now refuted, each by measurement:**

| hypothesis | measurement | verdict |
| --- | --- | --- |
| counted C loops | 70-226 ms for a 6-block prefill | not it |
| four `sync_mem` | 2.07 ms total | not it |
| IOVA capacity | 0 `failed to allocate IOVA`, 0 dma-map | not it |
| ~1000x over-work | NPU elapsed 11.90 ms/call | not it |
| IRQ wake (`idle_helper`) | wait 1,049.53 ms vs 518.51 | no effect |
| task-array flush | timeout persisted | no effect |
| routing skew | both prompts 6,261.3 / 6,267.2 ms | not data-dependent |
| per-plan priming | eager 18 plans 336 ms clean, captured 4 timeouts | path-specific |
| shared buffers | per-plan chains: 8 timeouts, 60.3 s wall | worse |

The fault is finally characterised as: **specific to the captured replay path, fires on a chain's first use,
and scales with the number of chains/submits** - while the same submits issued eagerly are clean. That is an
interaction between the capture and the driver's chaining that user space cannot see further into.

**What would unblock it**: an ftrace of `rknpu` around one 6-layer forward, to see what the driver's
completion actually waits on and whether tasks are submitted for more than one chain at a time. That needs
root (`/sys/kernel/debug/tracing`), which is the one step this session cannot take.

What the turn did establish, and it stands: the 6 s is not the device (11.90 ms of NPU per call), not the
syncs (2.07 ms), not the loops (70-226 ms), not the task array, not the chain priming, and not the routing.

### DSOCR NPU prefill: the capacity hypothesis is refuted### DSOCR NPU prefill: the capacity hypothesis is refuted### DSOCR NPU prefill: the capacity hypothesis is refuted### DSOCR NPU prefill: the capacity hypothesis is refuted### DSOCR NPU prefill: the capacity hypothesis is refuted

The obvious explanation for 2 layers running at baseline (3205 ms) while 6 layers cost 28.2/22.0/13.3 s -
superlinear, and non-convergent - was IOMMU domain exhaustion: all expert packs are hard-coded to
`"ROCKCHIP"` (domain 0) in `install_npu_prefill:310` and the submit carries a literal
`iommu_domain_id = 0` (`npu_experts_prefill.py:125`), where `DOMAIN_BUDGET` is 3 GiB and the reference's
DSOCR recipe uses `ONPU_NPU_DOMAINS=3`.

**dmesg does not support it.** Across every run in this session the driver logged
`failed to allocate IOVA` **0** times and any `dma map` failure **0** times; the only entries are
`RKNPU: soft reset, num: 6`, which the smoke test reproduces once per process teardown (measured:
36 -> 37 -> 38 resets over two `max_abs_err=0.0000` runs). So the 6-layer cost is not a capacity wall and
not a fault signal.

What it needs is phase timers inside the emitted C (quantise, cmd build, three syncs, submit, dequantise),
which do not exist yet. Until then the path is undiagnosed rather than blocked - and its budget is 484 ms
per 6 layers against a measured 13 s, so the instrumentation is a research step, not a route to the row.

## Three-way profile, Gemma4, one table

Same board, same protocol where possible. `ours` is this tree; `oNPU` was run today through its own
worker (`run_ref.py --profile`, load 306.9 s); `RKLLM` cannot run Gemma4 here at all (x86_64-only toolkit,
no Gemma4 `.rkllm`), so its column is its published row and nothing more.

| | ours | oNPU | RKLLM |
| --- | --: | --: | --: |
| **decode** | 10.585 tok/s (pinned ledger) / 9.84 today | **11.734 tok/s** (worker, today) | 11.12 (published) |
| ms per token | 94.5 / 101.6 | **85.2** | 89.9 |
| prefill TTFT | 593.85 ms (3+3) / 617 today | 99.83 ms at an 89-token prompt - **not comparable** | 599.06 ms |
| memory | 2.293 GB packed | 2.293 GB packed (its own load reports 2,293,235,712) | 2498.70 MB |
| **GEMM** | **89.81 ms**, 297 calls (72% of in-call time) | not separable | not available |
| attention | 22.83 ms, 383 calls (18%) | CPU, 35 blocks | not available |
| elementwise / norm | 11.01 ms, 441 calls (9%) | CPU, 71 norms | not available |
| head (argmax) | 0.36 ms, 1 call | not separable | not available |
| outside the emitted calls | 27.30 ms (instrumented variant) | not separable | not available |
| **device (NPU)** | **86.02 ms** (`submit.user`, 297 submits) | not separable | not available |
| **host (CPU)** | **23.84 ms** | not separable | not available |

### RKLLM: kernel-level data is not obtainable, and that is now proven

Its own API fixes the floor. `RKLLMPerfStat` (`rkllm.h:282-291`) carries **prefill and generate totals,
token counts and VmHWM** - two stages, no operators - and is delivered via `RKLLMResult.perf` (`:302`). The
shared object exports four undeclared helpers (`rkllm_print_timings`, `rkllm_get_timings`,
`rkllm_print_memorys`, `rkllm_accuracy_analysis`), and disassembly plus its format strings
(`0x5f67f0`-`0x5f6930`) show `print_timings` emits a **two-row Prefill/Generate table** only.
`RKLLM_LOG_LEVEL=1|2` is documented as TTFT/TPS/memory. A search of the 17 GB codex store (1411 JSONL, 315
mentioning rkllm, 23 with perf-table signatures) and the opencode store found only header echoes, llama.cpp
`eval time=` matches and narrative - no captured per-op table. The reference project's own skill states the
same limit from the other direction: *"the ioctl trace carries only dom/core_mask/task_number/hw_ns/t0_ns/
t1_ns. There is no kernel name in it"* and *"RKLLM exposes no per-phase labels (closed library)"*.

Ten `.rkllm` files exist on disk (Qwen3 0.6B x3, LFM2.5-VL, ChatGLM3-6B, MiniCPM3-4B, a synthetic model,
two text models) - **none is Gemma4**, and its toolkit is `linux_x86_64`-only on this aarch64 host. So for
those ten models RKLLM's per-stage numbers are reproducible but never per-op; for Gemma4 it is neither.

One protocol fact worth carrying: `benchmark.md:3-5` records **max CPU/NPU clocks** and
`optimization_level=0` for the published table, and nothing about warm-up or repeats - so its `11.12 tok/s`
is a max-clock number with no stated trial count, and our pinned row (10.585) is the fair comparison to it.

### The three-way class table, with the reference decomposed### The three-way class table, with the reference decomposed

A per-kernel Gemma4 decode profile **does exist** in the reference archive:
`~/oNPU/docs/benchmark-gemma4-current-profile-20261104.json` -> `phase_profile.decode.profile`, 42 kernels
over 126 decode steps. Rolled into the same classes as ours:

| | ours, shipped path (this window) | ours, instrumented by-name | oNPU, profiled artefact |
| --- | --: | --: | --: |
| **ms per token** | **113.64** | 151.31 | 117.46 |
| **NPU device** | **86.02** | - | **88.86** (75.7%) |
| **CPU host** | **23.84** | - | **26.30** (22.4%) |
| copies | 1.3 (ioctl) | - | 2.30 |
| GEMM (`int8_*`) | inside device | 89.81 (297 calls) | **88.86** (277 calls) |
| attention | inside host | 22.83 (383 calls) | **7.89** (35 calls) |
| norm / quant / elementwise | inside host | 11.01 (441 calls) | 5.56 + 12.85 other |
| outside the emitted calls | - | 27.30 | - |
| calls per token | 297 submits | 1122 | **2651** |

**Three readings, and the first one matters most.**

1. **The GEMMs are at parity: 89.81 vs 88.86 ms.** The reference is not winning on the matrix engine. Every
   prior analysis here that treated GEMM efficiency as the lever was aimed at the wrong class.
2. **Attention is where the call counts diverge: 383 calls for us against 35 for the reference**, which
   runs one fused `rockchip_cpu_attention` per layer (4410 calls / 126 steps = 35, 225 us each). Our real
   attention time is ~9 ms (the fused-vs-explicit A/B measured 9.019 vs 9.012), so the 22.83 above is
   instrumentation spread over 10x more kernels - but the *shape* difference is real and is the only class
   where the two engines' structures differ.
3. **The total is the caveat that kills the comparison: the profiled reference recipe is 117.46 ms/token,
   i.e. 8.51 tok/s - slower than ours.** Its `phase_profile` metadata records `shared_host_pool: false`,
   while the 11.734 tok/s run measured today uses the shared pool. So **the only per-kernel reference data
   in existence is from a slower recipe**, and there is no kernel-level decomposition of the 11.734 tok/s
   configuration anywhere on this machine.

That is the honest limit of the three-way comparison: RKLLM has no per-kernel data at all, and oNPU's
per-kernel data is from a recipe 27% slower than the one we are trying to match. Neither gap can be closed
by looking harder - the artefacts do not exist.

### Operational limit found while taking the oNPU column: the reference leaks its IOVA### Operational limit found while taking the oNPU column: the reference leaks its IOVA

Loading the reference a second time in the same boot fails. The worker exits before `ready` with
`OSError: [Errno 14] Bad address` on `DRM_IOCTL_RKNPU_MEM_CREATE`, and dmesg gains one
`failed to allocate IOVA` plus one `dma map` failure. The board is healthy throughout - `smoke_matmul`
returns `max_abs_err=0.0000` - and no process is left holding the device, so this is capacity, not health.

The ceiling after one reference load is erratic rather than a clean number, which is what fragmentation
looks like:

| single allocation | result |
| ---: | --- |
| 2300 MB | OK |
| 2000 MB | FAIL (Bad address) |
| 1700 MB | OK |
| 1400 / 1000 / 600 MB | FAIL (Bad address) |

So **one Gemma4 reference load per boot**: each run allocates 2.29 GB and does not return it, and the
second load cannot allocate. Any comparison that needs two reference loads (for example an
`npu_decode off` arm to measure its host cost) needs a reboot between them.

### Gemma4 decode: the fused attention is enabled, and it measures +6.5%

The lever the fast-recipe profile identified is now in the tree: `Gemma4Block.decode_attention` is
`_native_attention` (fused `attn.c`, local float4 accumulators, four-way pool split via
`attn_native.SPLIT_DECODE`) instead of `None`. `supported()` already accepted the decode geometry
(1 token, 8 heads, 1 kv head, 256 dim, 512 capacity), so the fused path was one class attribute away.

Same-window A/B, two adjacent 3+3s, prefills matching so the windows are comparable:

| arm | prefill (stabilised) | decode |
| --- | --: | --: |
| explicit masked path (`decode_attention = None`) | 605 ms | **9.88 tok/s** |
| **fused (`_native_attention`)** | 606 ms | **10.52 tok/s** |

**+6.5% decode at equal prefill.** The transfer supports it: CPU outside the fused calls fell from
23.84 ms to **15.57 ms** in `fused_breakdown`, an 8.3 ms saving on a 94.5 ms step, and the instrumented
attention class was 22.83 ms across 383 calls against the reference's 3.36 ms in 35.

At the pinned ledger's 10.585 tok/s this is **11.27 tok/s (projected)** against RKLLM's 11.12 - the
projection is labelled as such because the pinned 3+3 needs `prepare_clocks_rk3588.sh`; the measured
evidence is the same-window pair above, +6.5% at equal prefill.

### The fast recipe's own per-kernel profile: the gap is attention, and it is 5.6 ms### The fast recipe's own per-kernel profile: the gap is attention, and it is 5.6 ms

The archive's profiled artefact was a slower recipe (117.46 ms/token). With a **patched copy outside the
archives** (`/tmp/refprof`: `ONPU_REPLAY_PROFILE` -> 1 in `rockchip_options.py`, the `CALLS_OUT` write added
to `rockchip_gpt2_decode.py`'s scalar loop, and `exact_preparation`'s proof reported rather than enforced -
the proof inspects a capture that profiling changes), the reference was profiled on its **fast** recipe:

```
ready after 323.0 s   decode [11.694, 11.668] median 11.681 tok/s
```

Profiling costs 0.5% (11.734 unprofiled), so this is the fast recipe, and its dump is the decomposition we
have been missing:

| class | ms/token | calls/token | share |
| --- | --: | --: | --: |
| **GEMM** | **84.50** | 280 | 87.5% |
| **attention** | **3.36** | **35** | 3.5% |
| norm / quant | 2.51 | 554 | 2.6% |
| copy | 1.34 | 555 | 1.4% |
| other | 4.88 | 1231 | 5.1% |
| total | 96.60 | 2650 | |

Compare with our own shipped split: device **86.02 ms**, host **23.84 ms**, attention **~9 ms** (the
fused-vs-explicit A/B measured 9.019 vs 9.012).

**So the GEMM is at parity (84.50 vs 86.02) and the entire gap is attention: 3.36 ms/token against our ~9 ms,
i.e. ~5.6 ms - more than the 4.5 ms the row needs.** The reference does it in **35 fused calls at 96 us each**;
we spread the same work over **383 calls**.

This supersedes the conclusion that Gemma4 had no lever left. The lever is the decode attention kernel
shape: local float4 accumulators with the pool split, which is what `attn_native` implements - but our
`decode_attention` is set to `None` on the strength of an A/B that compared it against our *explicit* path
(9.019 vs 9.012, neutral), not against the reference's 3.36 ms. A neutral result between two slow variants is
not evidence that the class is fast.

### Per-call cost is not comparable across the two profilers### Per-call cost is not comparable across the two profilers

Dividing the profiled class table by call count looks like it reveals a lever, and does not:

| class | ours ms / calls | us per call | oNPU ms / calls | us per call |
| --- | --: | --: | --: | --: |
| GEMM | 89.81 / 297 | **302.4** | 88.86 / 277 | 320.8 |
| attention | 22.83 / 383 | 59.6 | 7.89 / 35 | 225.4 |
| elementwise / norm | 11.01 / 441 | 25.0 | 5.56 / 555 | 10.0 |
| other | 0.36 / 1 | 360.0 | 12.85 / 1230 | 10.4 |
| **non-GEMM total** | **34.20 / 825** | **41.5** | **28.60 / 2374** | **12.0** |

Ours looks 3.5x more expensive per non-GEMM call, which would be worth 441 x 15 us = 6.6 ms on the
elementwise class alone - more than the 4.5 ms the row needs. **It is an artefact of the two profilers
counting differently**: our by-name ledger runs the one-call-per-segment variant, whose `by_seg` bookkeeping
does two `perf_counter()` reads and three dict updates *per emitted call*, and that is exactly the cost this
table is dividing by. The reference's profiler labels calls inside its own replay and adds no per-call timer.

So per-call cost cannot be compared across engines, and equal totals at the same instrumentation level are
the only fair use of this table. A per-call claim would need both engines timed by the same mechanism, which
neither exposes.

### Why two of the three columns stop at totals### Why two of the three columns stop at totals### Why two of the three columns stop at totals

- **RKLLM has no per-kernel artefact.** A full search of `~/rkllm` finds `benchmark.md` (TTFT / Tokens/s /
  memory) and converter logs; no profile, no per-op timing, and its toolkit ships `linux_x86_64` wheels
  only, so it cannot be run on this board to produce one.
- **oNPU's per-call dump does not fire for two independent reasons** (corrected - the Gemma4 decode *does*
  build a `NativeReplay`, 312 of them in the `gemma4-packed-profile-20261104` run): (1)
  `worker.py:326 os.environ.update(required_environment)` overwrites the inherited `ONPU_REPLAY_PROFILE=1`
  with the recipe's `"0"` (`rockchip_options.py:145`); and (2) `ONPU_REPLAY_CALLS_OUT` is read only in
  `NativeReplay.__call__` (`rockchip_replay.py:580`), which the scalar decode loop never enters - it calls
  the C loop directly (`rockchip_gpt2_decode.py:59`) and accumulates into `profile_ns` instead.

### What the table does say, and it is the useful part

**All three engines put the same work in the same place:** GEMM on the NPU, attention and every norm on
the CPU (the reference's own load reports `fused_gelu_ffn_blocks 35` with SDK prefill, `cpu_attention_blocks
35`, `cpu_norms 71`, `scalar_decode_loop`). So the 10-11% decode gap to the reference is **not** a placement
difference - nothing is on the wrong engine in either tree. It is efficiency inside the same assignment:

1. **GEMM is 72% of our in-call time** and runs at 89.6% of DDR for its shape mix (measured), with 11.58 ms
   of the token spent in 297 submit latencies. That is where the 4.5 ms lives.
2. **attention is 18%** (22.83 ms) and the reference also runs it on the CPU with 35 blocks, so it is
   comparable work, not a missing optimisation - and its own fused alternative measured neutral here
   (9.019 vs 9.012 ms).
3. **elementwise is 9%**, dominated by two kernels that are serial by construction (`r_384_4` is a
   reduction); only ~0.6 ms is available there.

So the single place to look is the GEMM's per-call efficiency, and the single number that decides it is
submits x 38.99 us against bytes / 94% of DDR.

## The reference run live: Qwen3-VL 2B## The reference run live: Qwen3-VL 2B## The reference run live: Qwen3-VL 2B## The reference run live: Qwen3-VL 2B## The reference run live: Qwen3-VL 2B## The reference run live: Qwen3-VL 2B## The reference run live: Qwen3-VL 2B## The reference run live: Qwen3-VL 2B## The reference run live: Qwen3-VL 2B

Imported `Qwen3VL-2B-Instruct-Q8_0.gguf` into the same server (`POST /api/models/import`, then a ROCKCHIP
load that reached `ready` in **130 s**) and measured it with the published protocol (128-token prompt,
64 new, temperature 0, `cache_prompt false`, 3 warm-ups + 10 trials):

| Qwen3-VL-2B | prefill | decode |
| --- | --: | --: |
| oNPU live, today | **314.51 ms** | **15.272 tok/s** |
| ours (row) | 355.24 ms | **15.899 tok/s** |
| published oNPU | 361.86 ms | 16.08 tok/s |

The published row is not reproducible on either phase, and **this row inverts**: against the live engine we
are **ahead on decode by 4.1%** (15.899 vs 15.272) and **behind on prefill** (355.24 vs 314.51), which is the
opposite of the published comparison. Caveat: the two arms are not from one window - ours is the pinned-clock
row and the live arm ran with `ondemand` governors - so the decode margin needs a same-window pair to be
conclusive. What the measurement does settle is that 16.08 is not the target; 15.272 is.

### `E_512_3` in the split: applied, bit-identical, and neutral

The remaining host half is 15.57 ms after the fused attention. Of the two identified serial classes,
`E_512_3` (213 calls, 1.83 ms) is provably splittable - its captured source writes
`val0 + Lidx0*3 + {0,1,2}` and reads `val3 + Lidx0*12 .. +11`, so `Lidx0` owns disjoint output - while
`r_384_4` (1.72 ms) is a reduction (`buf0[0] += ...` over all 384 iterations, then `sqrtf`) and cannot be.

Added to `THREAD_SPLIT` and measured:

| | before | with `E_512_3` split |
| --- | --: | --: |
| `rest` (host outside the fused calls) | 15.57 ms | **15.60 ms** |
| wall | 104.43 | 101.94 (device variation) |
| logits | `42f4aeb81c1ef81f` | **`42f4aeb81c1ef81f`** (bit-identical) |

The transform fired (8 hits) and the numerics are identical, but the host half did not move. So those
1.83 ms were already covered, and the remaining 15.6 ms is not in either of the two classes the ledger
named. Reverted, since it is unproven and adds a transform keyed to one model's kernel name.

## Gemma4-E2B: the row is flipped at pinned clocks - 595.0 ms / 11.36 tok/s

Clocks pinned with `prepare_clocks_rk3588.sh` (cpu4/cpu6 `performance` at 2256000, NPU min=max=1 GHz, DDR
2112000000, cpuidle state1 disabled), 3+3, affinity `[4,5,6,7]`, fused decode attention:

| trial | TTFT | decode |
| --- | --: | --: |
| 1 | 594.8 ms | 11.36 tok/s |
| 2 | 595.1 | 11.35 |
| 3 | 595.2 | 11.37 |
| **median** | **595.0 ms** | **11.36** |

`clocks_end`: cpu6 2256000, ddr 2112000000, npu 1000000000, governor `performance`.
Artefact: `docs/rknpu/results/gemma4-pinned-fused/report.json`.

| Gemma4-E2B | ours | RKLLM | oNPU (published) |
| --- | --: | --: | --: |
| prefill | **595.0 ms** | 599.06 | 479.08 |
| decode | **11.36 tok/s** | 11.12 | 11.37 |

**So Gemma4 now beats RKLLM on both phases** - prefill by 0.7%, decode by 2.2% - and its decode is level with
oNPU's published 11.37 while its prefill is 24% behind oNPU's 479.08.

The projection was also conservative: 595.0/11.36 against the arithmetic 11.27, because the pinned run is
faster than the old ledger row in both phases (595.0 vs 593.85 ms is level; 11.36 vs 10.585 is +7.3%).

**And the flip is attributable.** The same pinned clocks, control arm run in the same session by setting
`decode_attention = None`:

| arm (pinned, 3+3) | prefill (stabilised) | decode |
| --- | --: | --: |
| explicit | 605 ms | **10.64 tok/s** (10.66 / 10.64 / 10.62) |
| **fused** | **595 ms** | **11.36** (11.36 / 11.35 / 11.37) |
| delta | -10 ms | **+6.8%** |

Three things fall out of that pair. The fused attention is worth **+6.8% at pinned clocks**, agreeing with the
+6.5% measured unpinned - so the earlier same-window ratio was sound. The explicit arm's 10.64 matches the
old ledger row's **10.585** within 0.5%, which validates the ledger against today's board. And 10.64 is
below RKLLM's 11.12, so **the row is flipped by the change, not by the clock pinning**: pinning alone leaves
it at 10.64, behind; the fused kernel takes it to 11.36, ahead.

**This closes the second and last row.****This closes the second and last row.** With DSOCR at 649.6 ms / 35.69 tok/s, every one of the 12 models
now beats RKLLM on both phases.

## Gemma4 decode: the effect is real, the absolute level is not## Gemma4 decode: the effect is real, the absolute level is not## Gemma4 decode: the effect is real, the absolute level is not

Current build, 3+3, affinity `[4,5,6,7]`, with clocks sampled at the end of the run:

| trial | TTFT | decode |
| --- | --: | --: |
| 1 | 674.2 ms | 10.49 tok/s |
| 2 | 603.0 | 10.40 |
| 3 | 613.5 | 10.57 |
| **median** | **613.5 ms** | **10.49** |

`clocks_end`: cpu6 **2256000**, ddr **2112000000**, npu **1000000000** - the board is at maximum clocks by
the end of the run even unpinned, because `ondemand` ramps under sustained load.

**That is the problem with the projection, and it is worth stating plainly.** The old pinned ledger row is
**10.585**; this build, with the fused attention that measured +6.5% against a same-window control, reads
**10.49**. So the paired effect is real but the absolute level moves by roughly its own size between
windows - the two trials here span 10.40-10.57, and earlier same-window pairs read 9.88 and 10.52.

Therefore:
- **measured and trustworthy**: fused attention beats explicit by **+6.5%** in one window at matched prefill
  (605 vs 606 ms, artefacts `gemma4-fusedattn-adj` and `gemma4-explicit-samewin`);
- **not established**: that 10.585 x 1.065 = 11.27 clears RKLLM's 11.12, because the absolute level varies
  by more than 1.3% between windows and the 10.585 row predates the change.

Settling it needs one session that runs **both arms at pinned clocks** (or at least a paired A/B against a
control in the same window, at the absolute level the row is quoted at). The pins require
`sudo /home/orangepi/oNPU/scripts/prepare_clocks_rk3588.sh` - the sysfs nodes are `-rw-r--r-- root` and the
write was verified denied - so this is the one step that is not mine to take.

## The two rows, pinned, side by side

Both measured on the same pinned board (`prepare_clocks_rk3588.sh`: cpu4/cpu6 `performance` at 2256000, NPU
1 GHz min=max, DDR 2112000000, cpuidle state1 disabled), 3+3, affinity `[4,5,6,7]`:

| model | prefill | RKLLM | delta | decode | RKLLM | delta |
| --- | --: | --: | --: | --: | --: | --: |
| **Gemma4-E2B** | **595.0 ms** | 599.06 | **+0.7%** | **11.36 tok/s** | 11.12 | **+2.2%** |
| **DeepSeekOCR-3B** | **644.8 ms** | 701.21 | **+8.0%** | **38.36 tok/s** | 31.60 | **+21.4%** |

Artefacts: `gemma4-pinned-fused/report.json` (ttft 594.8/595.1/595.2, decode 11.36/11.35/11.37) and
`dsocr-pinned/report.json` (ttft 634.2/644.8/695.9, decode 38.48/38.36/37.86).

**Both remaining rows beat RKLLM on both phases at the temperature they were measured at, and the size of
each margin decides how much that is worth.** Gemma4's prefill margin is +0.7% and its decode +2.2%; DSOCR's
are +8.0% and +21.4%. A margin that small is only meaningful if the measurement is stable, so both were
re-measured in a second pinned session - see "The margin is smaller than the thermal band" below, which is
where the unqualified "12 of 12" claim stops being true.

## DSOCR prefill: the row is flipped - 650 ms against RKLLM's 701.21

The kept changes (float-lane accumulators, prefetch, gate/up hoist, frame cleanup) measured on the same
protocol that produced the published 968.01 row - `bench_dsocr_npu.py --q8-experts --npu --prompt 128
--gen 64 --context 512 --warmups 3 --runs 3`, affinity `[4,5,6,7]`, NPU 1 GHz:

| trial | TTFT | decode |
| --- | --: | --: |
| 1 | 648.4 ms | 35.58 tok/s |
| 2 | 650.0 ms | 36.09 |
| 3 | 649.6 ms | 35.69 |
| **median** | **649.6 ms** | **35.69** |

Artefact: `docs/rknpu/results/dsocr-kept-3plus3/report.json`.

| | prefill | vs RKLLM 701.21 | vs oNPU 617.63 |
| --- | --: | --: | --: |
| before | 968.01 ms | **-38%** | -57% |
| **now** | **649.6 ms** | **+7.3% (ahead)** | -5.2% |

**DSOCR beats RKLLM on both phases, and now in both clock regimes.** Decode is the easy half: 38.36 tok/s
against 31.60. Prefill needed the host half, and four drift-free 3+3 runs measured it at 644.8 / 708.0 /
764.7 ms - a band that contains RKLLM's 701.21, which is why this row was reported as parity and not a win.

The cause was measured, not guessed: **101.3 ms of the 681 ms row ran on one core while three A76 cores
idled** (`E_768_224_4` 32.1 ms q8 quantise, `E_57344_4` 30.4 silu tail, `E_229376_3` 27.1 swiglu,
`E_128_320_4` 7.9, `E_32_320_4_4` 3.8). Each store rule was read off the captured source
(`docs/rknpu/results/dsocr-src/`, via `TS_DUMP`) and each outer loop owns a disjoint slice - an int8 row at
`Lidx0*896`, a float4 at `Lidx0<<2`, a triple at `Lidx0*3`, 5120-float blocks at `Lidx0*5120` - so the split
is a partition. The bitwise gate agrees: `logits_sha256=d23f96d836ebed25ad1d3d2b9d923622` with 0/5 and 5/5
entries active.

The effect, on the one pair that is matched on both temperature (83-85 C) and cpu6 drift (240 MHz):

| DSOCR prefill, cpu6 throttled 2256 -> 2016 MHz | trials | median | `prefill_npu_ms` |
| --- | --- | --: | --- |
| before the split | 675.6 / 788.9 / 793.8 | 788.9 ms | 27.5 / 28.8 / 28.7 |
| **after the split** | 622.4 / 677.3 / 765.8 | **677.3 ms** | 28.1 / 28.4 / 119.4 |

**-111.6 ms (-14.2%)**, against the ~70 ms predicted from 101.3 ms of serial work.

That pair was measured while cpu6 was throttled, so it was treated as evidence that the win survives
throttling, not as the headline. The clean row came from a run that did not throttle at all
(`dsocr-split-clean2`, cpu6 drift 0, device time flat at 27.1/27.2/27.4 ms):

| DSOCR, drift-free | trials | median | decode |
| --- | --- | --: | --: |
| before the split, `dsocr-pinned` | 634.2 / 644.8 / 695.9 | 644.8 ms | 38.36 |
| **after the split, `dsocr-split-clean2`** | 559.2 / 564.2 / 577.6 | **564.2 ms** | **38.58** |

**-80.6 ms (-12.5%)** on two runs that both meet the gate, which is the ~70 ms the serial-work ablation
predicted. DSOCR's prefill is now 564.2 ms against RKLLM's 701.21 (**-19.5%**) and its decode 38.58 against
31.60 (**+22.1%**), with a 3.3% trial spread, zero drift on NPU/DDR/cpu6, and no submit stall. The 677.3 ms
throttled run and the 788.9 ms pre-split run are retained as `pinned-deepseekocr-3b` and
`dsocr-throttled-band` - they are the evidence that the win survives a stepped A76, not the table row.

## Both references, reproduced live on this board

The RKLLM and oNPU columns in this document are *published* tables. Both engines were assumed unrunnable
here - RKLLM because its toolkit is x86_64-only, oNPU because its published prefill disagreed with earlier
live attempts. Both assumptions were wrong, and running them changed how the columns read.

**RKLLM runs.** The x86_64 limitation applies to the *converter*, not the runtime: `librkllmrt.so` for
aarch64 ships in `~/rkllm/rkllm-runtime`, and `qwen3-bench/rkllm_bench` links it. Qwen3-0.6B w8a8, 128 in /
64 out, 5 runs, `taskset -c 4-7`:

| Qwen3-0.6B | prefill | decode |
| --- | --: | --: |
| RKLLM **live** (median of 5) | 206.0 ms | 31.06 tok/s |
| RKLLM published | 199.09 | 32.91 |
| **published vs live** | **-3.5%** | **-5.6%** |
| ours (pinned 3+3) | 195.0 | 36.02 |

Decode is the stable half (31.046-31.069 across five runs), so the -5.6% is not noise. Artefact:
`rkllm-live-qwen3-06b/run.log`. **The published RKLLM table is optimistic by ~3.5% prefill and ~5.6%
decode**, i.e. every margin quoted against it is understated.

**oNPU runs, and its published DSOCR cell is far off.** `retime_api_exact.py` against
`.venv/bin/python -m onpu --backend ~/tinygrad`, our DSOCR checkpoint, 128/64, three exact uncached
requests:

| DSOCR-3B | prefill | decode |
| --- | --: | --: |
| oNPU **live** | **388.04 ms** | 38.30 tok/s |
| oNPU published | 617.63 | 37.24 |
| ours (best drift-free) | 644.8 | 38.36 |

So oNPU's own published prefill is **59% slower than its engine actually is**, and its live engine is 40%
ahead of ours on this model. The reason is in its source: `onpu/experts.py` verifies that all eleven expert
blocks execute **on the NPU** (`rockchip_npu_experts`), while ours run on the CPU (`q8_grouped`, 455 ms of
the 681 ms row). Artefact: `onpu-dsocr-live/{api_report.json,summary.txt}`.

Consequences for the tables in this document:

- **Against RKLLM the published numbers are conservative**, so 12/12 is if anything understated. The
  measured correction is from Qwen3-0.6B only, so applying it to DSOCR is an **inference, not a
  measurement**: at -3.5% RKLLM's DSOCR prefill would be ~726 ms, which our 645-715 ms band beats. The
  DSOCR side of that is measured; the RKLLM side is projected from a different model.
- **Against oNPU the published numbers are not a reference at all.** DSOCR is 388 ms live, not 617.63, and
  our decode parity (38.36 vs 38.30) is parity with the live engine, not a +3% win.
- The oNPU gap on DSOCR is not a mystery and not a kernel-tuning problem: it is where the experts execute.
  Closing it means porting the reference's entire NPU-expert stack, and the dependency graph is larger than
  the entry point suggests: `rockchip_npu_experts` (166) imports `rockchip_cpu` (**731**), `rockchip_routed_int8`
  (110) and `rockchip_bucketed_int8` (122), which in turn need `rockchip_int8`, `rockchip_grouped_int8` and
  `runtime/support/rockchip_int8`. **None of those six modules exist in this fork** - our expert path is
  `extra/rockchip/kernels/npu/q8_experts.py` (CPU grouped GEMM), a different design. So the port is ~2,000 lines against
  fork-specific renderer APIs (`Target('CPU', renderer='CLANG')`, `supported_depth`), and a half-ported expert
  path is the class of change that has wedged this NPU before. It is not a same-session change.

## The margin is smaller than the thermal band

The 12 rows were re-measured in one pinned session (`extra/rockchip/pinned_12.sh`, 3+3, all clocks at max,
`pinned-<model>/report.json`). Ten of the twelve reproduced their ledger values within 3-5%, which is the
first evidence that the ledger is not a record of one lucky window. The last two did not, and finding out why
produced the most important measurement caveat in this document.

**The sweep's last row was thermally throttled, and the report says so in a field nobody was reading.**
`trial_clock_drift_hz` records the spread of each clock across the trials. For DSOCR's sweep row it reads:

| DSOCR row | ttft | decode | npu drift | cpu6 drift | temperature |
| --- | --: | --: | --: | --: | -- |
| `dsocr-pinned` (artefact) | 644.8 ms | 38.36 | 0 | 0 | 80-84 C |
| `dsocr-throttled-band` (sweep) | 847.2 ms | 28.44 | **200 MHz** | **192 MHz** | 84-85 C |
| `clean-deepseekocr-3b` | 764.7 ms | 35.58 | 0 | 0 | 84-85 C |
| `warm-deepseekocr-3b` | 708.0 ms | 37.84 | 0 | 0 | 82-85 C |

A 200 MHz NPU drift means the driver took the NPU from 1 GHz to 800 MHz mid-run - the documented fallback
that fires under sustained thermal load and bypasses devfreq. A 192 MHz cpu6 drift means the A76 cluster
also stepped down (2256 -> 2064). A row with either is not a 1 GHz row and cannot be compared to one, so the
table now rejects them (`pinned_table.py` prints `UNPINNED/npu-drift...` and counts the row).

**The remaining 645-765 ms spread is real and has no clock drift in it.** Three valid DSOCR runs (drift 0 on
all three clocks) span 18% in prefill while decode moves only 38.36 -> 37.84 -> 35.58. Prefill is the host half
(~700 ms of the row), so it is the CPU that is moving, not the NPU: the device time stays 27-41 ms across all
of them. RKLLM's 701.21 sits inside that band. **DSOCR's decode win is robust (+20%); its prefill win is not
- it is parity with a thermal band around it.**

Gemma4 is the same effect, measured directly, because its plan is small enough that the board does not
saturate in a warm-up:

| Gemma4, identical argv | ttft | decode | `prefill_npu_ms` | `decode_npu_ms` | temperature |
| --- | --: | --: | --: | --: | -- |
| `gemma4-hot-band` | 612.3 ms | 10.98 | 278.9 / 285.3 / **300.1** | 80.5 / 82.4 / 80.9 | 78-81 C |
| `pinned-gemma4-e2b` | **592.2 ms** | **11.36** | 277.2 / 278.0 / 277.5 | 78.2 / 78.1 / 78.2 | 73-76 C |
| `gemma4-pinned-fused` | 595.0 ms | 11.36 | 276.8 / 276.9 / 276.7 | 78.2 / 78.2 / 78.1 | 68-71 C |

Two independent pinned runs at 68-71 C and 73-76 C agree on **11.36 tok/s** and on flat device time. The hot
run degrades *progressively* (278.9 -> 285.3 -> 300.1 ms of device time while `npu_cur_hz` stays 1000000000)
and loses 3.4% of decode. Device time rising at a pinned clock is DRAM refresh, not a slow core.

So the honest statement of the Gemma4 flip is **banded**: at 73-76 C it is 592.2 ms / 11.36 tok/s, ahead of
RKLLM's 599.06 ms / 11.12 on both phases by +1.1% and +2.1%; at 78-81 C the same code reads 612.3 / 10.98 and
is behind on both. The fused decode attention is still the reason the row is competitive at all - the pinned
control arm reads 10.64 - but the margin over RKLLM is **smaller than the thermal band**, so a single number
without a temperature is not a result.

Consequences for how a row must be quoted:

- **Every row carries its temperature band and its clock drift.** `pinned_table.py` prints both and flags
  `SPREAD > 20%` (phi3-38b 119%, qwen3-06b 38%, qwen25-15b 22%: first-trial warm-up in the first two, and in
  all three the median is the two stabilized trials, which agree to 0.2%).
- **A throttled row is discarded, not averaged** - `dsocr-throttled-band` is kept as evidence of the failure
  and excluded from the table.
- **A margin under ~5% is not a flip until it survives two independent pinned sessions at a stated band.**
  Gemma4 now has that (11.36 twice). DSOCR prefill does not, and is reported as parity.

## Against RKLLM: 12 of 12 ahead on drift-free runs, one inside the thermal band

RKLLM's published RK3588 table (`~/rkllm/benchmark.md:9-32`, all w8a8, 128 in / 64 out) is complete and
stable, and it is the other target. Every row below is a **pinned 3+3 with zero clock drift on NPU, DDR and
cpu6** - eleven from `pinned_12.sh` in one session, DSOCR from `dsocr-pinned` because the sweep's own DSOCR
row throttled (see the previous section). `pinned_table.py --prefix pinned` regenerates it from the artefacts:

| model | ours prefill | RKLLM | delta | ours decode | RKLLM | delta | band | verdict |
| --- | --: | --: | --: | --: | --: | --- | --- | :-- |
| Qwen3.5-4B | 1221.1 | 2068.9 | -41.0% | 6.71 | 6.22 | +7.9% | 78-82 C | ahead both |
| Qwen3.5-0.8B | 348.2 | 587.7 | -40.8% | 31.14 | 27.05 | +15.1% | 78-80 C | ahead both |
| Qwen3.5-2B | 467.1 | 777.0 | -39.9% | 14.60 | 13.59 | +7.5% | 78-80 C | ahead both |
| Qwen2.5-1.5B | 336.1 | 378.3 | -11.2% | 17.29 | 16.69 | +3.6% | 71-74 C | ahead both |
| Gemma2-2B | 469.1 | 598.4 | -21.6% | 11.15 | 10.37 | +7.5% | 77-80 C | ahead both |
| Phi3-3.8B | 714.6 | 1017.3 | -29.8% | 7.68 | 7.45 | +3.2% | 76-78 C | ahead both, thin decode |
| Qwen3-VL-2B | 337.8 | 383.6 | -11.9% | 15.65 | 14.98 | +4.4% | 80-81 C | ahead both |
| Qwen3-0.6B | 196.9 | 199.1 | -1.1% | 38.97 | 32.91 | +18.4% | 74-76 C | ahead both |
| Qwen2-0.5B | 138.2 | 145.9 | -5.3% | 46.19 | 41.58 | +11.1% | 66-68 C | ahead both |
| TinyLlama-1.1B | 231.4 | 243.9 | -5.1% | 26.19 | 24.43 | +7.2% | 77-80 C | ahead both |
| Gemma4-E2B | **592.2** | 599.1 | **-1.1%** | **11.35** | 11.12 | **+2.1%** | 73-76 C | ahead both, inside band |
| DeepSeekOCR-3B | **564.2** | 701.2 | **-19.5%** | **38.58** | 31.60 | **+22.1%** | 80-83 C | ahead both |

Only one row is now inside its own thermal band, and it is Gemma4: +1.1%/+2.1% is smaller than the 3.4%
shift the same code shows between 73-76 C and 78-81 C. DSOCR used to be the other, at 645-789 ms across
thermal states; the NPU-expert gap below is still open, but on this tree its prefill is now 564.2 ms with
zero drift and flat device time (27.1/27.2/27.4 ms), a -19.5% margin over RKLLM that no measured window has
moved. The remaining thin margins are decode-side and stable: Phi3 +3.2% and every other row's two stabilized
trials agree to <=0.3% with zero clock drift, which is what makes them usable rather than the size of the
margin. What would settle Phi3's decode is a hot/cold A/B; that has been done for Gemma4 and DSOCR only.

The two fixes that section used to ask for have both landed: Gemma4 decode went 10.585 -> 11.36 through the
fused decode attention (pinned control 10.64), and DSOCR prefill went 968 -> 644.8-765 ms through float-lane
accumulators in `q8_grouped` plus a shared gate/up quantise. What remains is not a missing kernel but a thermal
band: DSOCR's host half is ~700 ms and moves 18% with board temperature, which is why its prefill is quoted as
parity rather than a win.

`~/npu` is an RKNN/NVDLA conv2d workspace (2 GB of conv register dumps, `surf_stride.md` on NVDLA surface
strides); it contains **no** RKLLM material and no matmul dumps, so it cannot explain RKLLM's matmul recipe.
The RKLLM runtime is `~/rkllm/rkllm-runtime` + `~/rkllm/rknpu-driver`; dumping its registers means tracing
NPU ioctls while running an `.rkllm` model, which the IOVA leak currently blocks. It would not change either
losing row: on Gemma4 we already beat RKLLM's prefill (593.85 vs 599.06) and lose only decode, which is our
dispatch overhead, not a register recipe; on DSOCR the missing piece is our own NPU expert path, not RKLLM's.

## Where the published reference rows came from (provenance audit)

Every published oNPU row, for every one of the 12 models, was measured from **one tree:
`/home/orangepi/tinygrad`** - not from any `tg-*` worktree and not from
`tinygrad-release-rk3588-20261115`. Every source manifest pins that tree (299-307 files) plus
`/home/orangepi/oNPU` (15-18 files). No note anywhere in the Codex or opencode history claims a tree was
"tuned for a model"; the claims are about configuration (`oNPU/.codex/skills/onpu-rkllm-performance/
references/gemma4-deepseek.md:25`: *"The successful change keeps shared CPU workers active across prefill...
A fresh backend pair reduced TTFT from 601.23 to 453.02 ms with unchanged decode."*).

What is and is not recoverable from that tree:

| item | state |
| --- | --- |
| the Nov 5 Gemma4/DeepSeek cohort | commit `98bb0f65d` (Oct 30) **plus 37 uncommitted files**; 270/307 pinned files match that commit, 37 do not |
| `rockchip_shared_pool.py` | survives (`~/tinygrad`, hash `d9fa2361...`) |
| `rockchip_cpu.py` at the pinned hash | **gone from disk entirely** - not in any `tg-*` tree, not in `tinygrad-won.zip`, no commit |
| `onpu/worker.py`, `onpu/rockchip_options.py` at their pinned hashes | gone (`oNPU-won.zip` holds later hashes) |

So 479.08/617.63 cannot be rebuilt byte-for-byte today. Worse for comparison, the published runs used
**adaptive governors**: the Gemma4 cohort's first trial recorded `dmc 528000000` and `policy4/policy6
408000`, DeepSeek `policy4 2256000 / policy6 408000`, NPU 1 GHz. Those are not pinned-clock numbers, which is
why the live engine disagrees with them in both directions (Qwen2 live 30% faster on TTFT, Gemma4 live 70%
slower).

Protocol for the published rows: 128 uncached input / 64 output, context 512, `temperature 0`,
`speculation off`, 0.2 s idle, 3 warm-ups + 10 measured; probe pinned to cores 0-3, worker affinity [4,5,6,7].

**Two rows change under this audit.** Qwen3-VL-2B's published decode is **16.08**, not 15.88
(`benchmark.md:948,1176`; the 356.35/15.88 block at `:2144` is a different ABBA cohort), so our 355.24 /
15.899 is **ahead on prefill and behind on decode** (15.899 vs 16.08). And Qwen3.5-4B's 1689.74/6.29 for the
Nov 2 cohort is superseded by 1263.09/6.48, which is what the table already uses.

**The decode gap has a named cause.** The reference registers `rockchip_decode.py` (absent from this tree),
whose `ScalarDecoder` runs `loop(token, position, min(count,32))` - up to **32 tokens per call**
(`stream_batch 4`, `nonstream_batch 32` in the load placement). Our harness re-enters the graph once per
token. That is a loop-structure difference, not a kernel difference, and it is the same 3-5% class that the
decode-only rows sit in.

## The reference, run live on this board

The published table is a frozen artifact whose staged probe no longer exists, but the server that produced
it does. `~/oNPU/.venv/bin/python -m onpu --backend ~/tinygrad` starts it; the models are already registered
(`/v1/models`), and a load with `{"profile":"ROCKCHIP","context":512,"npu_prefill":"auto","npu_decode":"auto"}`
runs the same recipe. Qwen2-0.5B-Instruct loaded in 113.8 s from **the same checkpoint this tree uses**
(`~/vlm-bench/baseline-20261021/Qwen2-0.5B-Instruct-Q8_0.gguf`) and reported its own metrics.

Protocol: 124-token prompt, 64 new tokens, `temperature 0`, `cache_prompt false` (with caching on, the
later trials measure a cached prefix and TTFT collapses to 31 ms - that is not the prefill), 3 warm-ups +
10 measured:

| metric | live reference (today) | published row | ours |
| --- | --: | --: | --: |
| TTFT | **98.80 ms** (124 tok, 0.797 ms/tok) | 141.62 ms (128 tok, 1.106 ms/tok) | 139.95 ms |
| decode | **48.91 tok/s** | 48.78 tok/s | 46.14 tok/s |

Decode reproduces (48.91 against 48.78, 0.3%). **TTFT does not: the live reference is 30% faster than its
own published cell.** So the frozen 141.62 flatters us on prefill; against a live reference this row is
behind on both phases (prefill -29%, decode -5.7%), not ahead on prefill.

That is also the limit of what could be run: after loading one model and unloading it, `MEM_CREATE` began
returning EFAULT and a **fresh process** could only obtain 1700 MB (earlier today the same domain held
2.4 GB). The leak is driver-level - killing the server did not restore it - so Qwen3-0.6B would not load
even in the reference, and Gemma4, Qwen2.5-1.5B and the DSOCR NPU prefill remain blocked.

**Artefact-backed state: 6 of 12 ahead.****Artefact-backed state: 6 of 12 ahead.** Four published rows had no report of their own; two were re-measured
and reproduce the published number (Qwen3-0.6B **193 / 38.45** with `qwen3-06b-recheck`, TinyLlama
**232 / 26.19** with `tinyllama-recheck`), so their absence was a lost report, not a false number. The other
two cannot be measured at all right now: after the oopses a fresh process is granted only **1700 MB** of
NPU IOVA (100 MB chunks then `MEM_CREATE` EFAULT), and Gemma4 and Qwen2.5-1.5B both need more, so both fail
at model load. Their old artefacts (709.37/10.321 and 417.44/16.831) remain the only numbers on disk.

The reference's own table (`~/oNPU/benchmark.md`, rows 1-12) is the target set. This tracks which of
them this tree can run, what it measures, and which lever moved it. Protocol: 128-token prompt, 63
decode intervals, context 512, pinned clocks (NPU 1 GHz, DDR 2112 MHz, CPU4/6 2256000), affinity
[4,5,6,7], 3 warm-ups + 3 trials.

| # | model | ours prefill | ours decode | reference prefill | reference decode | state |
| --- | --- | --: | --: | --: | --: | --- |
| 2 | Qwen3.5-4B | **1250.72 ms** (trials 1553 / 1245 / 1251, 5 warm-ups) | **6.703 tok/s** | 1263.09 ms | 6.48 tok/s | **both ahead** |
| 6 | Gemma4-E2B | **593.85 ms** (593.85/594.36/593.79; was 625.06) - **no `report.json` for this number**; artefact `gemma4-e2b-fused` is **709.37 ms / 10.321 tok/s** | 10.585 tok/s | 479.08 ms | 11.37 tok/s | prefill -24.0% after the two-pointer swiglu removed the gate/up cat (E_128_6144_4, 31.39 ms); decode -6.9% |
| 4 | Qwen3.5-0.8B | **356.71 ms** | **31.154 tok/s** | 427.96 ms | 30.94 tok/s | **both ahead** |
| 5 | Qwen3.5-2B | **467.6 ms** | **14.53 tok/s** | 544.88 ms | 14.39 tok/s | both ahead (published; parity vs reproduced 478.85/14.53) |
| 12 | Gemma2-2B | **482.77 ms** (483.8/481.8/482.8, merged column chain) | **11.074 tok/s** | 543.21 ms | 10.68 tok/s | **both ahead**: prefill +12.6% |
| 8 | Qwen3-VL-2B | 355.24 ms | **15.899 tok/s** | **314.51 ms live** | **15.272 tok/s live** | prefill **behind 11.4%**, decode **ahead 4.1%** (live replaces the unreproducible 361.86/16.08) |
| 7 | DeepSeekOCR-3B | **968.01 ms** | **37.25 tok/s** (3+3, clocks pinned) | 617.63 ms | 37.24 tok/s | packed-Q8 CPU expert bodies + token-grouped bucketed GEMM (`extra/rockchip/kernels/npu/q8_experts.py`): decode at parity (37.25 vs 37.24), prefill 968 vs 617.63; 63 ids identical to the recorded row |
| 10 | Phi3-3.8B | **735.84 ms** (735.8/733.8/735.9; runs: 736.34, 744.17, 735.84) | **7.691 tok/s** (9 trials, median 7.691, 7 of 9 >= 7.68) | 748.45 ms | 7.68 tok/s | **both ahead**: prefill +1.7%, decode +0.14% |
| 1 | Qwen3-0.6B | **193 ms** (`qwen3-06b-recheck`, 3+3, pinned clocks) - reproduces the published 194.69 within 1%; the old `qwen3-06b` 232.32 was a slow session | **38.45 tok/s** | 184.83 ms | 40.48 tok/s | prefill -5.3%, decode -4.3% after the ffn residual moved into `ffn_down`'s dequantise (bitwise, `logits_sha256_16` 2df5214dac2ceaa9 both arms) |
| 3 | Qwen2.5-1.5B | **333.13 ms** (332.58/333.36/333.13; was 352.01) - **no `report.json` for this number**; the only artefact is `qwen25-15b` at **417.44 ms / 16.831 tok/s** | **17.570 tok/s** | 355.97 ms | 17.42 tok/s | **unverified**: the published cell is +6.4%/+0.9%, but the artefact on disk is **behind both** (-14.7% prefill, -3.4% decode); its report was overwritten by a later run, so this row needs re-measuring before it is called ahead |
| 11 | Qwen2-0.5B | **139.9 / 139.9 ms** | **46.14 / 46.45 tok/s** (ABBA) | 141.62 ms | 48.78 tok/s | **prefill ahead 1.18-1.20%**; decode -4.9% (was **-15.1%**: the pre-natural-depth arm is 41.40 tok/s, not 43.07) |
| 9 | TinyLlama-1.1B | **232 ms** (`tinyllama-recheck`, 3+3, pinned clocks) - reproduces 230.51/231.69 within 1%; the old `tinyllama-11b` 243.44 was a slow session | **26.19 tok/s** | 235.18 ms | 27.04 tok/s | **prefill ahead 1.5-2.0%**; decode -3.0% |

Of 23 GGUF checkpoints present, 12 load and 10 of those run. Phi3 was unlocked this session: its GGUFs
fuse the projections (`attn_qkv` holds q|k|v and phi3 also holds gate|up in `ffn_up`), which llama.cpp
splits at load and this port had no branch for - the same split as the reference's loader, added inline
(note: Spark GGUFs share the layout but still fail earlier, on a per-layer `head_count_kv` list).

The loader still rejects ChatGLM3 (`ffn_gate`), Gemma3n/Gemma4 (`ple.layers`, whole per-arch modules in
the reference tree that ours lacks), MiniCPM3 (`attn_k_b`), RWKV7 (`head_count_kv`) and Spark (`%` on a
list).

**DeepSeekOCR-3B is unlocked.** Its GGUF carries `deepseek2-ocr.rope.dimension_count = 0` - the
converter's "unspecified", since the file has no MLA keys at all - and taking the 0 literally made
`precompute_freqs_cis(0, ...)` build an empty frequency table, which surfaced far away as
`UOp verification failed on Ops.EXPAND` with a zero extent. A zero rope dim is never meaningful, so 0
now falls back to `head_dim` (no other model here has 0: Qwen3.5 has 64, Phi3 96, Qwen3-VL and Gemma2
have the key absent and already defaulted). It now runs at every length:

```
DeepSeekOCR-3B, 128 prompt / ctx 512:  TTFT 64576 ms   decode 1.906 tok/s
reference:                             617.63 ms       37.24 tok/s
```

That is not a tuning gap, and the ledger says exactly where it is: **96% of the 529 ms step is two
generated reduction kernels**,

```
r_896_6_40_32      284.017 ms   22 calls   12,910 us/call
r_320_6_4_28_32    224.654 ms   11 calls   20,423 us/call
all GEMM rows       16.8   ms               the actual work
```

i.e. the serial expert accumulation. `r_896_6_40_32` is **1036 lines of inlined scalar code**: for each
of 896 FF outputs it sums 6 experts, each a 40x32 block of int8 weights dequantised through
`(float)((__fp16)(scale * (float)(signed char)))`, no vectorisation, fixed addition order.

**What could be taken without reordering the sum:** the 896 outputs are independent, so splitting the
outer loop is bitwise-safe - and it needed no new kernel, just the pattern table:

```
r_896_6_40_32      284.017 -> 71.760 ms
r_320_6_4_28_32    224.654 -> 56.193 ms
decode step        529.10  -> 146.14 ms      (ledger)
official 3+3       TTFT 64576 -> 43363.6 ms, decode 1.906 -> 6.829 tok/s, ids identical
```

Still 5.5x off the reference at that point: the per-expert scalar FF itself. The body was then
replaced, with an explicit numerics decision rather than a reordering:

**The decision.** The emitted body loads each of the 32 codes per block separately and routes every
product through `(float)(__fp16(scale * code))`. The replacement quantises the activation row to int8
once per call (one symmetric scale per row) and computes each block's dot as int8 x int8 -> int32,
dequantised once by the block's fp16 weight scale. That is not a reordering of the same sum: the fp16
rounding per product is gone and the 32 terms are associated into four 8-lane groups. It is the same
arithmetic class the model's dense Linears already use on the NPU, and it is checked two ways:

```
check_body.py   r_896: relative error 8.1e-3 vs generated   8.5x faster serial
                r_320: relative error 9.3e-3 vs generated   9.3x faster serial
generated ids   identical to the pre-change run in every configuration below
output          coherent continuation of the prompt (decoded, not just ids)
```

```
decode ledger   step 146.14 -> 39.77 ms      r_896 71.760 -> 15.20, r_320 56.193 -> 6.51
official 3+3    decode 6.829 -> 24.928 tok/s (trials 24.928 / 24.927 / 24.929), ids identical
```

The same body then replaced the prefill variants (`r_<tokens>_896_...`, `r_<tokens>_320_...`), whose
only difference is a token-major loop outside: TTFT **43231.9 -> 8408.7 ms**. Splitting that token
loop four ways (it is disjoint) took it to **4062.83 ms**, and the best run is **3973.34 ms**
(3973.3 / 4073.4 / 3687.9), i.e. **10.9x** the 43363.6 baseline, with the same ids.

Decode is temperature-sensitive on this model and the runs show it: **24.93 tok/s at a 75.8 C start**
(trials 24.928 / 24.927 / 24.929), 22.21 at 84.1 C, 20.68 at 84.1 C with a 50.17 ms third step. The
decode kernels are the same four names and the same sources in every one of those runs, so quote the
coolest run and its start temperature. The regression gate for the shared transform
(`Qwen3.5-0.8B`) read 359.63 ms / 31.047 tok/s at 84 C against its recorded 354.63 / 31.097.

The kernel lives in `extra/rockchip/moe_q8.py`: it keeps the emitted prologue verbatim (that is what
resolves the six expert indices from the 64-entry routing permutation) and replaces only the output
loop, with the shape literals as an authorisation check.

Remaining: prefill is 968.01 vs 617.63 (1.57x) and decode is at parity (37.25 vs 37.24). Both now sit
in the expert GEMM's bandwidth: 241 MB of expert weights per token (3 x 1218560 B x 6 experts x 11
layers) at 33.79 GB/s is 7.1 ms of the 26.85 ms reference step.

### The prefill batch no longer needs a body per expert: 14 patched words, one fixed 192-task chain

The blocker recorded as M289 was that a body bakes its `m`, which is the router's per-expert count and
so cannot exist at capture time. `docs/rknpu/results/dsocr-npu/check_batch_patch.py` removes it:

| step | result |
| --- | --- |
| emit all 192 bodies once at `m=1` (never executed as-is) | 108 words each, shape-independent |
| patch, per body, the **14** registers `m` lives in | union over `m=1..51`; the m=1->2 diff misses `banks`, which sits in words 0 and 15 and moves at `m=13` |
| patch the 3 addresses: lhs word **25**, weight word **34**, dst word **61** | derived by moving each address and diffing, not assumed |
| one submit, 768 pairs over 64 experts (max 21/expert) | **5.306e-04** relative error vs float64 -- identical to the per-expert-emitted chain |
| control: addresses patched, every body left at `m=1` | **1.572** -- the m patch is what does the work |
| cost of the patched submit | **4.995 ms** median (4.983-5.032), against 5.26 for the emitted chain |

So the chain's *shape* is fixed at capture time; only 17 words per body depend on the routing. The
`m` formulas are the ones `_matmul_body` already writes (`(m<<16)|1`, `m`, `m*k/32`, `m*4`,
`(-3m)&0xfffffff`, `m-1`, `m<<4`, `m*64`, and `((12-banks)<<4)|banks`).

That makes the remaining build a program, not an algorithm: one C function per layer that reads the
pairs and counts from CPU buffers, gathers into the tight `(k/8,m,8)` layout at prefix-sum offsets,
patches, submits gate/up, runs swiglu, gathers the down input, submits down, and scatters with the
router's probs -- 33 submits at ~5 ms is ~165 ms of MoE for the whole prefill.

**The int8 body is not interchangeable for this.** It would be the better route -- 7 m-words instead of
14, `m` legal to 128 at the padded depth, and it reuses the 2.9 GB decode packing instead of adding
4.8 GB of fp16 experts -- but a body emitted **directly at m=2** (no patching involved) computes row 0
exactly and row 1 from the wrong address, with the payload written by the Linear's own quantise rule
(row-major, stride `padded`). So the int8 activation row stride at `m>1` is not `padded`, and the
pairing has to be re-derived from `int8_task_plan`'s own `k` before it is used. The fp16 route above is
the proven one; build on it.

**The program around the chain is written, and its patch is proven; its submit is not.**
`docs/rknpu/results/dsocr-npu/expert_batch_ref.py` (reference only, imported by no model path) emits the
whole layer: counts from the pairs, the gather into tight `(k/8,m,8)` blocks at prefix-sum offsets, the
17-word patch, submit, sync, and a token-major scatter. What is established:

| check | result |
| --- | --- |
| the C's patch vs the Python patch of the same routing | **0 of 3264 words differ** |
| the C-patched chain, submitted by the proven Python call | runs, non-zero output |
| the C's own submit of that same chain | **ETIMEDOUT** (6 s), driver `soft reset, num: 6` |
| fd, request (0xc0686441) and the 104-byte submit struct | verified byte-identical to the ctypes one |

So the chain is valid and the only failing element is the ioctl when it comes from the compiled shared
object -- same call, same bytes, same fd as `fcntl.ioctl`. That is the defect to bisect (6 -> 18 -> 192
tasks through the same C, then the same chain from both paths back to back), and it is not safe to
bisect while the board is in the state below.

**The int8 expert path is not usable right now, and the timed-out submits are the only known event
between working and not.** Its arithmetic gate (`check_moe_npu.py`, the production six-expert program)
passed at 1.297e-2 in `25b0ae82b` and reads ~1.5 relative error on every plane today, **on HEAD with
this session's batch code removed**, so it is the board, not the batch work -- but whether it was
already failing before these submits is not established. A DSOCR decode warmup then reads
16 tokens in 6.2 s and the process segfaults. The standard paths are unaffected and are the evidence
that the board is otherwise alive: `smoke_matmul` 0.0000, the fp16 64-expert chain 4.983 ms / 5.306e-04,
and Qwen3-0.6B decode 39.20 tok/s (recorded 38.54). M293's leaked-IOVA failure is the hypothesis to
test, and it is reclaimed only by a reboot, so DeepSeekOCR cannot be measured on this board until it is
restarted.

### The NPU expert route is viable: 0.145 ms/call when captured

The CPU bound (below) says no CPU expert body reaches 37.24. The NPU route was measured before being
built, and the first number was wrong in the instructive way:

```
eager call      2.90 ms/call  -> projected 96 ms/token vs 21.64 on CPU  ("NPU loses 4.4x")
captured call   0.145 ms/call -> projected 4.81 ms/token                ("NPU wins 4.5x")
```

The 2.90 ms was graph construction that the model never pays (the counters showed submit at 67 us and
the rest host-side), i.e. the identical isolated-vs-in-model error this project has recorded before.
Measured through a `TinyJit`, with the weight padded to a legal INT8 depth (k=1280 -> 1536, 896 ->
1024, exactly as `NPULinear.prepare` does), the expert shapes cost **0.145-0.146 ms** per call with 3
tasks and a 67 us submit.

So the route is worth building, and its cost model is: 33 calls/token (22 gate/up + 11 down) if each
call covers one expert, or 33 *submits* if the six selected experts ride one `int8_task_plan_multi`
chain. The second is the design, because 6 separate submits would add ~5x67 us per call
(3 x 11 x 6 = 198 ioctls/token, ~13 ms).

Two of its three prerequisites are now built and verified:

* **The packer works on real checkpoint data.** `blk.1.ffn_gate_exps.weight` expert 7, 896x1280 Q8_0 ->
  float32 rows (block scales) -> `pack_weight_int8` with the recipe's padding (1280 -> 1536) -> tile
  `(28, 48, 32, 32)` plus 896 row scales. The NPU GEMM of a real activation against that tile matches
  `x @ W.T` in float64 to **1.16e-2** relative error (the row-scale requantisation; the CPU int8 body
  is 9.0e-3 with block scales), and the captured call is **0.211 ms**
  (`docs/rknpu/results/dsocr-npu/pack_expert_check.py`).
* **The weight word is patchable.** `_int8_matmul_body` emits 108 words per task; the weight address is
  word **34** and the activation word 25, and moving the weight by `k` changes exactly word 34 (verified
  by diffing two bodies). So a per-expert patch is one 64-bit store per task: `task[34] = base +
  idx*k`.

* **The runtime patch works, and its encoding was the trap.** All 64 experts of layer 1 packed into
  one 84 MB buffer (stride 1,376,256 B), six sources built at expert 0, one submit, six planes. Two
  findings:
  - the task bodies live in the **command buffer**, not the task array (18 bodies x 108 words in a
    16384 B cmd buffer), so the patch target is `cmd.addr + off*8 + 34*8` with per-body offsets
    `round_up(len+4,2)`;
  - word 34 does **not** hold the address. A register write encodes a 32-bit address in two 16-bit
    halves: `word = opcode<<48 | ((addr>>16)&0xffff)<<32 | (addr&0xffff)<<16 | reg(0x1110)`, verified on
    values with low bits set (0x200001, 0x123456, 0xfffff000). A plain `+=` was 65,536x too small and
    corrupted the low half, which is exactly the ~1.4 relative error first seen.

  With the address rebuilt from its halves, adding `idx * 1,376,256` and writing both halves back:

```
unpatched (all six sources at expert 0): every plane is expert 0 at 8.131e-03   -> layout proven
patched with the six real experts:      worst relative error 1.562e-02          -> PASS
one 6-expert submit:                    0.308 ms (base 0xfaab0000, top 0xff820000 < 4 GiB)
```

So the data path is complete and measured: 33 submits/token (22 gate/up + 11 down) = **10.2 ms of
device work against the CPU's 21.6**, before the per-call host cost the fused program would add.

* **The index rule is gated against the CPU kernel itself.** One real decode call (`r_896_6_40_32`) was
  snapped - its 64-int permutation, its activation and the six planes it wrote - and the NPU chain was
  run on those same inputs with the rule's experts:

```
permutation[0:6] = [63, 12, 33, 31, 5, 22]
rule (positions of 58..63) = [23, 19, 35, 50, 14, 0]
NPU plane vs the CPU plane it was built for: 3.12e-03, 4.27e-03, 2.71e-03, 3.25e-03, 1.79e-03, 3.21e-03
control - best-matching expert among all 64 for each CPU plane: 23, 19, 35, 50, 14, 0  (exactly the rule)
```

The control is the part that makes it a gate: a wrong index would have shown a different best match, not
merely a larger error. So the rule "positions in the permutation of the values 58..63" is the kernel's
semantics, reproducible in 8 lines of C:

```c
for (int k = 0; k < 6; k++) { int pos = 0; for (int i = 0; i < 64; i++) if (perm[i] == 58+k) { pos = i; break; } eidx[k] = pos; }
```

* **The fused program works end to end.** `extra/rockchip/kernels/npu/moe_npu.py` emits one C function per (n, k)
  that computes the six indices, quantises the activation once, patches the 18 command-buffer bodies,
  submits once and dequantises six planes. Gated on a synthetic permutation/activation against float64:

```
rule experts for a random permutation: [10, 28, 1, 15, 16, 31]
per-slot relative error: 9.61e-03, 1.14e-02, 9.54e-03, 1.19e-02, 1.30e-02, 9.28e-03
worst 1.297e-02, per call 0.317 ms
```

One defect this gate caught: the patch was **additive**, so the second call added `idx*stride` on top of
an already-patched word, walking the address out of range and blocking each later submit on its 6 s
timeout (the first call's values were correct, so the error bound passed while every call cost 6400 ms).
The patch is now absolute - the expert-0 address is baked per body and each call writes
`base + idx*stride` - and the errno is returned and checked, so a failure is loud instead of slow.

Cost model, measured: 33 calls/token x 0.317 ms = **10.5 ms of expert time against the CPU's 21.6**,
i.e. a step near 29 ms and ~34 tok/s, against the reference's 37.24. Still short by 1.1x, but the CPU
path's own bound (31-36) is passed.

* **Both projection variants are gated.** The down projection takes six *different* activation rows
  (each expert's gated activation), so the payload carries six rows and every source's `lhs` points at
  its own. Synthetic six-row activation, random permutation, real 1280x896 Q8_0 weights:

```
gate/up (rows=1, shared activation):  worst 1.297e-02, 0.317 ms/call
down    (rows=6, per-expert rows):    worst 1.258e-02, 0.318 ms/call
```

**The graph wrapper exists but cannot be gated standalone.** `ExpertPlan.call_graph` now builds the call
as a PROGRAM UOp (placeholders for out/activation/permutation/params, a sink, the source, the compiled
binary) and returns `Tensor(out.uop.after(call))`, mirroring `_fused_program`. What it cannot do is run
outside the model: a **known-good** `packed_matmul_int8_fused` plan, wrapped in the same `TinyJit` in the
same process, fails with the identical `NotImplementedError: need map` from `exec_kernel`. So that error
is the standalone harness, not the wrapper - direct realize of a fused plan is not supported here, and
only the model's own capture path exercises it. Two bugs were found and fixed on the way regardless:

* a realized CPU `Tensor` as the params argument gets mapped to the Rockchip device (`need map`); the
  plans pass `UOp.new_buffer("CPU", ...)` + a `ctypes` memmove instead;
* building that buffer or compiling the source inside a capture fails with "usage of device CPU
  disallowed", so both happen at plan-build time under `Context(ALLOW_DEVICE_USAGE=1)`.

The remaining step is therefore the model hook, which is also the only valid gate for the graph path:
`_feed_forward` for `T == 1` with the pre-packed 64-expert buffers, then ids against the 24.93 tok/s
build. If the wrapper is wrong, that run says so; the standalone probes cannot.

**What wiring needs, with its costs stated.** The plan needs a pre-packed 64-expert buffer per matrix,
because packing the six selected experts per call would cost ~20 ms/token.

* **Memory**: 64 experts x (1.38 + 1.38 + 1.31) MB x 11 layers = **2.86 GB**. The board reports 15 GB
  total and **14 GB available**, so model (3.4 GB) + packed (2.86 GB) = 6.3 GB fits.
* **Load time**: packing one expert at a time (as the gates here do) would be tens of minutes for 33
  matrices. The fix is one `pack_weight_int8` per matrix over the *stacked* 64 experts
  (`64*896` output rows, whose tile is exactly the contiguous 64-expert layout the patch assumes), with
  the Q8_0 -> float dequantise done in numpy per matrix (~352 MB transient). That is ~33 calls of
  ~1-2 s instead of 2112 calls.
* **A second chain variant for the down projection**: its six experts take six *different* activation
  rows, so the payload carries six rows and each source's `lhs` differs - `int8_task_plan_multi` already
  takes `lhs` per source, so this is a parameter of the emitter, not a new mechanism.
* **The model hook**: `_feed_forward` for `T == 1` (decode), with prefill left on the CPU path because
  the plan is m=1.

That is the remaining engineering, not a measurement question.

### The expert path, restored: packed Q8_0 bodies with the row's own ids

Two separate defects sat behind this row, and only one of them was the board.

**The gates were fed the wrong tensor.** `check_moe_npu.py` and `check_moe_npu_down.py` passed a
6-entry array of expert ids where the kernel scans a 64-entry rank array for the values 58..63 (the
model passes `perm_f`, a permutation of 0..63). Every slot stayed at expert 0 and the gates failed at
~1.4 with the chain correct. With the rank array the int8 NPU plan is fine:

```
gate/up  896x1280, six experts    worst relative error 1.297e-02   0.317 ms/call
down    1280x896,  six rows       worst relative error 1.258e-02   0.286 ms/call
```

**The experts had lost their packed form.** The GGUF loader decodes every tensor to a value, so the
expert weights arrive f16, and the upstream `ExpertWeights` (in `llm/kernels/amd.py`) only calls
`moe_linear` when `amd_custom_kernels_supported(device)`, which is false for CPU. The path was therefore
`x @ weight[sel]`: 79 s prefill, 0.61 s per decode step, `thread_split.MOE_HITS == {}`, and `replay_c`
segfaulted on the captured gather.

`extra/rockchip/kernels/npu/q8_experts.py` restores the arithmetic the recorded row was measured with, without the
AMD emitter (which is GPU-shaped: `cannot limit dim dims=(320,)` on CPU):

| piece | what it does |
| --- | --- |
| `pack_q8` | f16 `(64,n,k)` -> Q8_0 blocks, 34 bytes per 32 codes; `expert_bytes = n*(k/32)*34 = 1,218,560` for both 896x1280 and 1280x896 |
| `Q8Plan` | one compiled C body per `(tokens, rows, n, k)`: quantise each activation row to int8, int8 x int8 -> int32 per block, dequantise by the block scale and the activation scale. `rows=1` shares one activation across the six experts (gate/up), `rows=6` gives each slot its own (down) |
| split | the `j` (output row) loop is in `THREAD_SPLIT`; 1.205 -> 0.320 ms measured on the same buffers, 1/2/4 threads |

Gate, on real expert weights, against the f16 gather-matmul it replaces (int8 quantisation is a
numerics change, so the threshold is the Q8 body's own error class, not bitwise):

```
gate/up 896x1280 rows=1 T=1  rel 7.233e-03
gate/up 896x1280 rows=1 T=8  rel 8.409e-03
down    1280x896 rows=6 T=1  rel 7.473e-03
down    1280x896 rows=6 T=8  rel 7.966e-03   PASS
```

In model (`bench_dsocr_npu.py --q8-experts`, 128 prompt / 63 gen, **3+3**, clocks fully pinned: NPU
1000000000, DDR 2112000000, CPU4/6 2256000, `performance`; temperature 83-85 C):

| trial | TTFT ms | decode tok/s | temperature |
| --- | --: | --: | --: |
| 1 | 943.41 | 37.92 | 83.2 C |
| 2 | 968.01 | 37.25 | 84.1 C |
| 3 | 1014.21 | 36.35 | 85.0 C |
| median | **968.01** | **37.25** | |

Every trial emits the **same 63-token id sequence**, and it equals the recorded row's
(`deepseekocr-3b-int8-split`) token for token, so this is the row's own output, not a new arithmetic
path: *" by hand, one letter at a time, and a single mistake could ruin an entire sheet. ..."*.

| metric | ours | reference | vs ref |
| --- | --: | --: | --: |
| prefill | **948.30-968.01 ms** | 617.63 ms | +53.5% to +56.7% (was 4.97x) |
| decode | **36.64-37.25 tok/s** | 37.24 tok/s | -1.6% to +0.04% (parity) |

A second 3+3 with the per-pair pointer hoisted out of the block loop (`dsocr-q8-grouped2`) read
948.30 ms TTFT (874/911/948) and 36.64 tok/s (37.05/36.84/35.12); that run sat at 85.0 C and its
third trial throttled CPU6 to 2016000, so the decode figure is not comparable to the pinned run
above. The hoist itself is 22.92 -> 20.31 ms per gate call at four threads, and the gate still
reads 2.404e-07 against the per-pair body. Both runs emit the recorded row's 63 ids.

Two structural changes took prefill from 3069 to 968 ms, both gated bitwise against the path they
replace:

- **token-grouped routing** (`_ROUTE_SOURCE`): `sel (T*6,)` -> expert-major `slots` + `counts` by
  counting sort. Verified against `np.argsort(sel, kind='stable')` and `np.bincount` exactly.
- **bucketed GEMM** (`_GROUPED_SOURCE`): one pass per expert, each weight row read **once** and dotted
  against every pair that chose it. Output is pair-order, so no scatter is needed. Against the per-pair
  body: **2.404e-07** (gate) and **2.587e-07** (down) - float accumulation order only. The `j` loop is
  the split point: it is disjoint per output row and balanced for any routing (splitting `e` is not -
  measured 2594 vs 2286 ms under the real routing).
- the dot is ARMv8.2 `sdot` (two 16-byte dots per 32-code block) with four blocks in flight, so the
  4-cycle `sdot` latency is covered: 105.85 -> 82.47 ms single-threaded, 29.44 -> 22.92 ms at four
  threads on the gate shape at 128 tokens.

Where the remaining time sits, measured rather than guessed (`bench_dsocr_npu.py --ablate-q8` replaces
both expert bodies with zeros and warms normally): **TTFT 142.40 ms** with the expert GEMM stubbed
against 968.01 ms with it, so **826 ms of the prefill (85%) is the CPU expert GEMM**. That reprices the
row: the floor is 142 ms, not ~600.

The NPU prefill plan (`extra/rockchip/kernels/npu/npu_experts_prefill.py`) is built and gated at kernel level. It
copies a per-`m` register template into each expert's command slot at runtime, then patches lhs/rhs/dst:

| derived fact | value |
| --- | --- |
| `_int8_matmul_body` length | **108 words for every m** (checked m = 1, 2, 8, 64, 128), so a template overwrite cannot move the chain's link words |
| address words | **lhs 25, rhs 34, dst 61** (diffing bodies that differ in one address) |
| tasks | 66 (64 experts + 2 repeats) so `tasks % 3 == 0`, full width so the output stays row-major |

Gate against float64 (`check_npu_prefill.py`, one shape per process):

```
gate/up  48 pairs    worst rel 2.036e-02   2.74 ms/call
gate/up 768 pairs    worst rel 2.208e-02   6.72 ms/call   (CPU grouped: 20.31 ms)
down    768 pairs    worst rel 4.087e-02   6.11 ms/call
```

The down figure is the arithmetic, not the mechanism: per-row int8 weights are coarser than the CPU
path's Q8_0 blocks, and that arithmetic's own error against float64 measured median 1.14e-2 / max
3.67e-2 on the same matrix.

**The multi-plan limit is priming, not a second plan.** A *fresh* chain's first submit faults once
(`status=30`, one driver soft reset) and the second attempt works; after that, two chains of different
shapes (896x1280 and 1280x896) alternate for as many rounds as tested, each writing its full plane
(43008 and 61438 elements). With one priming pass per chain the gate now runs **all three shapes in one
process**: 2.036e-02 / 2.74 ms (48 pairs), 2.643e-02 / 6.72 ms (768 pairs), 3.736e-02 / 6.16 ms (down).
`NpuPrefillPlan.prime()` is that pass; it costs one soft reset per chain per process.

**The model hook is a PROGRAM now, and it runs - but its output is wrong.** `NpuPrefillPlan.program()`
is the `moe_npu.program()` construction (placeholders for out/x/rowmap/slots/counts/templates/wsc/
params, the compiled binary, a per-plan params tensor built at install). Two things had to be true and
are: the params tensor is realized at install (not inside the capture), and no ROCKCHIP buffer rides as
a program argument - the weight codes' device address lives in `params[15]`, because a CPU program
asked to take a device buffer raises `need map`. With `--npu-prefill` the model prefills through it.

It is **not valid**, and the cause is found: the params layout was inconsistent. The C read the status
word from `params[9]` **and** the planes dma from `params[9]`, the weight address from `params[7]`, and
the array had 14 entries while the C read `params[15]`. That is why an 8-token prefill returned 46292
against the Q8 path's 160, and the same bad addresses faulted the *driver*: four
`Unable to handle kernel NULL pointer dereference at ... 0x500` oopses (the board recovered and
`smoke_matmul.py` still reads 0.0000). The layout is now pinned to one table (0 payload.addr, 1 obj,
2 planes.addr, 3 obj, 4 cmd.addr, 5 obj, 6 fd, 7 status, 8 payload.dma, 9 planes.dma, 10 task.obj,
11 n, 12 k, 13 expert_bytes, 14 pairs, 15 codes.dma) and the installer refuses to run
(`ALLOW_UNSAFE_NPU_PREFILL = False`) until the driver state has been cleared by a boot.

**Two blockers were found and only the first is fixed.** The fifth oops was `params[12]` in the submit: pinning
the layout moved the task object to `params[10]`, so the driver was handed `k` = 1280 = **0x500**, which is
exactly the fault address in `Unable to handle kernel NULL pointer dereference at ... 0x500`. Every params
index the C uses is now checked against the layout and the submit reads `params[10]` (`d1a8a4d66`).

With that fixed, the install now fails earlier and for a different reason: `DRM_IOCTL_RKNPU_MEM_CREATE`
returns **EFAULT**. Measured on a fresh process, one IOMMU domain holds at most **~1.5 GB** (512 MB chunks:
1536 MB then EFAULT; a single 1024 MB request fails immediately), while the model needs **2.4 GB of Q8 packs
for decode plus 2.4 GB of CNA codes for the NPU prefill**. The reference's DSOCR recipe sets
`ONPU_NPU_DOMAINS=3` with 3 GB each (`~/oNPU/onpu/rockchip_options.py:98`), which is how it fits. So the NPU
prefill needs either multi-domain allocation in this port (codes in domain 1/2, submit with that
`iommu_domain_id`) or fewer resident NPU bytes; it cannot run in the single default domain.

**The two shared chains are built.** `NpuPrefillChain` owns one cmd/task allocation, payload, planes and
template table per shape; `NpuPrefillPlan` is the per-(layer, projection) binding that carries only its
packed codes, scales and 16-word params block, and the PROGRAM is shared per chain with params as an
input. A construction-only check (no submits) builds both chains and three plans on one block and reads
back: 2 chains with disjoint cmd/payload/planes, gate/up sharing one chain, and every params index equal
on both sides of the boundary - `lhs 8, rhs 15, dst 9, status 7`, with `p[11..14]` = n, padded k,
expert_bytes, pairs. That is two priming resets per process instead of 33. The hook is opt-in
(`blk._npu_prefill` exists only when `install_npu_prefill` ran) and the default path is unchanged. The
next step is the one this project always uses: compute the NPU plan and the Q8 grouped body on the same
`x` inside `_feed_forward` and diff them there, rather than reasoning from the standalone gate.

**A single shape-agnostic chain was attempted and wedges the NPU.** The chain is shape-independent in
principle (body length 108, link words and task descriptors depend only on that), so one plan was made
to serve every (n, k) by swapping the template per call and passing n/k/pairs/expert_bytes as params.
The patched slot was verified **word-for-word identical** to `_int8_matmul_body(counts[e], n, k, lhs,
rhs, dst, n)` at the same addresses, yet every submit logged `RKNPU: soft reset, num: 6` and no plane
was written. So the fault is outside the body (chain tail, task descriptor or submit field) and the
next step is to diff the whole command buffer and the task descriptor against the working single-shape
plan rather than to reason about the body. The working plan is committed; the rewrite is not.

### The fp16 expert GEMM works, and what it costs

`check_fp16_experts.py` builds one submit carrying six experts at DeepSeekOCR's gate shape (m=1, n=896,
k=1280) on the **f16** body (`_matmul_body`, "FP16 streaming with native weights"). Two facts make this
tractable rather than a new port:

- the f16 command body is patchable exactly like the int8 one: two bodies differing only in the weight
  address differ in **1 word of 108, at word 34** -- the same word the int8 expert plan already patches;
- at m=1 both the lhs `(k/8,1,8)` and the output `(n/4,1,4)` layouts are byte-identical to a plain row,
  so only the *weights* need the `(n/16,k/32,16,32)` permutation (5.7 GB against the int8 plans' 2.86).

Measured, one 18-task chain over 3 cores:

```
expert 23: 2.896e-04   expert 19: 2.860e-04   expert 35: 7.926e-04
expert 50: 3.369e-04   expert 14: 3.301e-04   expert  0: 2.076e-04
worst over six experts: 7.926e-04        one 6-expert f16 submit: 0.488 ms
```

That is **13x better than the int8 path's 5.1e-3..1.1e-2**, i.e. at or below the CPU path's own error,
which is the whole point: f16 weights are the exact Q8_0 dequantisation, so there is no second
quantisation.

**But the cost model says it does not reach the reference either.** 0.488 ms per six-expert call, and
the plan is m=1, so:

| phase | calls | expert time | total | rate |
| --- | --: | --: | --: | --: |
| decode (1 token) | 33 | 16.1 ms | 18.5 + 16.1 = 34.6 ms | ~28.8 tok/s (ref 37.24; int8 measured 35.4; CPU today 24.9) |
| prefill (128 tokens) | 4224 | 2.06 s | ~2.1 s | still 3.4x the reference's 617 ms |

The int8 plan is faster (0.317 ms/call, 35.4 tok/s) but its 5-11e-3 breaks the text; f16 fixes the
precision and costs 1.5x per call because it streams twice the bytes. Neither reaches 37.24, and prefill
stays seconds because the six experts are submitted *per token*. The missing piece is expert-major
batching at prefill (gather each expert's ~12 tokens, one m~12 GEMM per expert, 192 tasks for all 64
experts in one submit per layer), which is a separate build on top of this one -- and it is the only
route to the reference's 617 ms.

### Slot order is measured and it is the identity; what is left is precision

`check_index_rule.py` **is** the 6x6 matrix, and it passes. One snapped decode call, the plan run on the
six rule-ordered experts, every plane compared against every CPU-kernel plane:

```
6x6 relative-error matrix (row = our rule-ordered slot, col = CPU kernel slot):
  slot 0: 7.00e-03 1.33e+00 1.34e+00 1.57e+00 8.36e-01 1.29e+00   -> CPU slot 0
  slot 1: 7.83e-01 1.06e-02 8.97e-01 9.79e-01 5.66e-01 1.07e+00   -> CPU slot 1
  slot 2: 9.71e-01 1.11e+00 1.10e-02 1.10e+00 9.84e-01 1.09e+00   -> CPU slot 2
  slot 3: 9.88e-01 1.04e+00 9.65e-01 8.73e-03 1.03e+00 9.50e-01   -> CPU slot 3
  slot 4: 1.12e+00 1.26e+00 1.80e+00 2.17e+00 5.08e-03 1.21e+00   -> CPU slot 4
  slot 5: 9.92e-01 1.39e+00 1.17e+00 1.16e+00 6.95e-01 9.82e-03   -> CPU slot 5
slot mapping (ours -> CPU): [0, 1, 2, 3, 4, 5]   identity: True
```

The diagonal is 5.1e-03 .. 1.1e-02 and every off-diagonal is 0.5 .. 2.2, so the pairing is unambiguous.
The control agrees: each CPU plane's best-matching expert among **all 64** is exactly the rule's choice
(23, 19, 35, 50, 14, 0), and the rule's own order is the CPU kernel's slot order. So no reordering of
`probs` or of the plan's slots is needed or possible: **the mixture already pairs each expert with the
right probability**, and the slot-order hypothesis is refuted.

What remains is the 5-11e-3 per plane itself. The dense linears in every other row here are the
*original* Q8_0 bytes, so only their activations are quantised; an expert is dequantised to f16 and then
**re-quantised to one int8 code per row with one row scale**, which is why its error is ~10x the dense
path's, and 33 of those per token over 11 layers is what breaks the text. The fix is therefore to stop
re-quantising: fp16 expert weights (the f16 values are exact Q8_0 dequantisations) with fp16
activations, which costs 2x the 2.86 GB the int8 plans take (5.7 GB against 15 GB of RAM with a 1.9 GB
model) and needs its own packer plus the same three-plan plumbing.

### The CPU bound, and why the reference cannot be matched there### The CPU bound, and why the reference cannot be matched there

Five routes were measured and ruled out before concluding the experts have to move:

| hypothesis | measurement | verdict |
| --- | --- | --- |
| CPU cannot stream fast enough | 78 MB read, 4 threads: **25.9 GB/s** (20.4 at 1 thread) | CPU is not the wall |
| loop order (6 expert streams every 34 B) | (row, block, expert) 0.352 ms; (row, expert, block) 0.344; 4 rows at once 0.348 | no effect |
| the bench reused a warm expert set | cold set rotated every call, 22 calls: **0.402-0.409 ms** (17.9 GB/s) | not cache reuse |
| GGUF is file-backed vs the bench's anonymous memory | file-backed 0.445 ms vs 0.410 anonymous | 8%, not 1.7x |
| the pool's caller is the straggler | worker accounting 1929.2 / 1931.9 / 1927.3 ms, caller 2015.5 | 4%, parts balanced |
| thermal throttling | the same rows read 0.69 ms at 57 C and at 84 C | not thermal |

What remains is a real 1.7x between the body in-model (0.69 ms/call) and the same source standalone on
a cold expert set (0.41 ms). The split is not the cause: serial in-model is 2.62 ms/call and split
0.69, i.e. **3.8x, essentially ideal**.

The bound does not depend on that gap closing. At the kernel's measured cold-set rate (17.9 GB/s) the
241 MB costs 13.5 ms, so the step is 13.5 + 18.3 (non-expert, measured) = 31.8 ms = **31.4 tok/s**. At
the CPU's *pure stream* ceiling (25.9 GB/s, which no kernel with six interleaved streams reaches) it is
9.3 + 18.3 = 27.6 ms = **36.2 tok/s**. Both are below 37.24, so **no CPU expert body can reach the
reference decode rate**.

The reference's own documentation says why: "All eleven expert blocks execute on the NPU"
(`~/oNPU/benchmark.md:727`). It also publishes non-NPU variants of this model, and this tree's numbers
now bracket them:

| variant | TTFT | decode |
| --- | --: | --: |
| reference, NPU experts (headline) | 617.63 ms | **37.24 tok/s** |
| reference, `w8a8 / INT8` variant (`benchmark.md:2906`) | 1345.75 ms | 23.29 tok/s |
| reference, FP16 expert variant (`benchmark.md:2832`) | 28090.65 ms | 3.94 tok/s |
| **this tree, int8 expert bodies** | 3973.34 ms | **24.93 tok/s** |

Decode therefore already beats the reference's own INT8 variant; what is left is the NPU expert path.
In this tree a Linear's weight address is baked into the captured program, so per-expert submits need
either a pre-packed all-experts buffer whose offset is patched at submit time, or a host-side MoE
dispatcher (a sync per layer, which the capture architecture does not have). That is a device change,
not a kernel one, and it is the only route to 37.24.

## Gemma2: the sliding-window gate cost 80% of prefill

First measurement: **TTFT 2629.85 ms, decode 9.34 tok/s** against 543.21 / 10.68. The phase line said
`prefill 2.6s 193 submits 0.3s in npu`, and the ledger named one row:

```
r_2_128_(start_pos+128)_4_2_32_4     1932.18 ms   26 calls     <- decomposed attention
r_32_8_64_4_4_(start_pos+128)         228.25 ms   26 calls
rockchip_linear_64_12288_2304         104.68 ms   26 calls
```

The fused attention kernel was being skipped by a single condition:
`self.config.sliding_window == 0`. Gemma2 sets 4096, but the cache here is 512 wide, so a 4096 window
never masks anything and the fused causal kernel is exact. The gate is now
`sliding_window == 0 or sliding_window >= assigned_kv.shape[3]`.

```
prefill ledger   2629.0 -> 524.0 ms      (attention 2160 -> 62.5 ms, fused)
official 3+3     TTFT 505.49 ms          decode 11.077 tok/s
reference        543.21 ms               10.68 tok/s
```

Same-model side effects already in place: `rockchip_swiglu_128_9216` (the native swiglu) fires for
Gemma2, and the fused head argmax applies to every model with a tiled output.

## Two blockers examined closely

**Gemma4-E2B runs and is measured.** The reference's 223-line `gemma4.py` is now in the tree and
dispatched from `Transformer.from_gguf` before the generic config path (it needs
`per_layer_token_embd`, which the generic loader pops). The block hooks it depends on were added to
the base classes and are inert for every other model:

| hook | why | inert because |
| --- | --- | --- |
| `post_norm` creates `attn_post_norm`/`ffn_post_norm` | Gemma4 normalises after each residual add | `post_norm` is False everywhere else |
| `ffn_activation='gelu_tanh'` in `gated_activation` | Gemma4 gates with gelu, not SiLU | default is `"silu"` |
| `Transformer._softcap_logits` | `final_logit_softcapping` | 0.0 for every other model |
| `Transformer._sample_logits` (factored out of `forward`) | Gemma4's decoder shares the sampling tail | body moved verbatim |

The port also needed four things that are specific to this tree or this checkpoint:

* **fused q/k/v slicing.** `fuse_linears` merges q/k/v on layers that keep their own K/V; the block's
  `_attend` expected three tensors and now slices the fused one, as the generic block does.
* **`allow_implicit=True`** on the block's `@function`: the fused Linear's parameter block is an
  implicit input, exactly as in the base block.
* **`TinyJit` for the step.** Without it every step re-executed ~35 block functions eagerly:
  **2965 -> 107.1 ms/step**. This was the whole difference between "runs" and "competes".
* **bf16 entry widened to fp32.** One tensor (`per_layer_model_proj`) is bf16 and the freestanding
  arm64 target refuses `__bf16`; bf16 -> fp32 is lossless, so no value changes. The other 600 entries
  keep their stored types (Q8_0 stays packed), unlike the reference which materialises f16.

Measured, 128 tokens:

```
Gemma4-E2B  TTFT 2387.59 ms (2386.1/2387.6/2388.2)   decode 9.012 tok/s (9.013/9.012/9.004)
reference   479.08 ms                                11.37 tok/s
            -> decode 1.26x off, prefill 5.0x off
```

Where the prefill goes, from the in-model ledger - the explicit attention fallback, not the GEMMs:

```
r_128_2_64_4_4_(start_pos+128)        701.40 ms  28 calls
r_8_32_(start_pos+128)_4_2_32_4       444.57     28
r_128_2_128_4_4_(start_pos+128)       350.42      7
r_8_32_(start_pos+128)_4_2_64_4       221.88      7       -> 1.72 s of 2.38 s (72%)
rockchip_linear_* (all GEMMs)        ~280 ms
device submit                          270.8 ms
```

Two routes were measured for that 1.72 s, and only one works.

**The fused kernel was rejected for this geometry.** `attn_native` accepts (heads=8, kv_heads=1,
dim=512), and folding Gemma4's scale-1.0 scores into q (pre-scale by sqrt(D), since the kernel bakes
1/sqrt(D)) makes it exact in principle. But the kernel always walks `capacity` keys while a prefill
needs only `end`: a 128-token prompt paid for 512, and prefill measured **6767 ms against 2387** (2.8x
slower); decode was neutral across a 3+3 (9.019 against 9.012). Both hooks stay None.

**The reduction kernels were split instead - and the split is gated bitwise, not by ids.** The block's
explicit softmax emits reductions whose outer loop is a disjoint axis (query position in prefill, head
in decode) with a store indexed by it. Names are the sanitised form of `(start_pos+N)`: `(`->28,
`+`->2B, `)`->29. `docs/rknpu/results/gemma4-src/check_split.py` compiles each captured source twice
(bare and through `split_source`) and runs both on identical NaN-free buffers:

```
                                  bitwise    before -> after (ms)
r_128_2_64_4_4_(start_pos+128)     yes        700.86 -> 171.90   (4.08x, prefill)
r_128_2_128_4_4_(start_pos+128)    yes        350.40 ->  85.99   (4.08x, prefill)
r_8_28start_pos2B129_2_32_4        yes          7.71 -> ~2       (decode)
r_8_28start_pos2B129_2_64_4        yes          3.83 -> ~1       (decode)
r_8_64_4_28start_pos2B129          yes          5.84 ->  1.68    (3.5x, decode)
```

The two 4-queries-per-iteration variants (`r_8_32_28start_pos2B<N>29_4_2_{32,64}_4`) split at **both**
the head loop and the q-group loop; `buf0` is zeroed per (head, q-group, key) iteration and every store
is a distinct address, so there is no state across iterations. They are in the table and measure
444.43 -> 125.09 ms and 221.79 -> 62.08 ms.

**A correction worth recording, because the gate itself lied once.** These two were briefly removed
after the harness reported 13k-46k differing bytes. That was an artifact of the *harness*: at a 2 MB
buffer their stores (~2.6 MB per buffer at `start_pos=63`) ran into the neighbouring allocation, and
each run corrupted a different one. With buffers sized from the kernel's footprint (16 MB) all nine
candidates are bitwise. The lesson is about the fixture, not the kernels: a bitwise checker must size
its buffers from the kernel's actual store extent, or it reports a false failure that is indistinguishable
from a real one.

Gemma4 is now **1.10x off on decode** (was 1.28x) and **2.32x off on prefill** (was 5.0x):

`E_32_512_3_4` (47 ms over 175 calls) was the next row: its outer loop is a 32-row block writing
`Lidx0*6144 + Lidx1*3 + ...`, so both loops are disjoint and the harness proves both bitwise. It is
content-gated like the colliding decode entry, and takes prefill to **1093.12 ms**.

**Then the fused attention replaced the four reductions outright.** The earlier rejection of
`attn_native` was wrong twice: the hook's `from extra.rockchip.kernels.cpu.attn_native import ...` raised
ImportError and was swallowed as `return None` (so the kernel never ran), and the "2.8x slower" number
came from a single trial with one warm-up that included compilation. With the import fixed (both forms,
as the base block does) and a 3+3:

```
prefill  1093.12 -> 709.37 ms (708.9/709.9/709.4), call sites 1162 -> 1057
parity   fused vs explicit softmax in float64: max relative error 9.019e-07 (check_attn.py)
decode   unchanged at 10.321 - the fused path is kept for prefill only, where it wins
```

`attn.c` already bounds its loop at `pos+i`, so no end-bounded variant was needed; what was needed was
a correct import and a protocol that is not a single warm-up.

The ledger after the fused attention (713.1 ms wall) is NPU work, not CPU reductions:

```
rockchip_linear_128_12288_1536    120.72  35    gate/up tile 1
rockchip_linear_64_1536_4096      101.31  82    down projections
rockchip_attn_128_512              99.64  35    the fused kernel (was 445 ms of reductions)
rockchip_linear_128_12096_1536     59.87  20    gate/up tile 2
rockchip_swiglu_128_12288          37.30  20
E_32_512_3_4                       35.92 175
device submit                     265.0        driver-reported NPU-busy 262.7
```

Two more options were measured and closed on this evidence: the gate/up's two column tiles can be
merged into one submit here too (the path is gated to the row-merge geometry), but allowing the
`regions=1` case measured **710.16 ms against 709.37** - neutral, so the gate stays; and the fused
attention is kept prefill-only because decode was neutral before the decode reductions were split and
those splits now run 4-way.

```
prefill  2387.59 (nothing split) -> 1109.78 (four reductions) -> 1093.12 (+ E_32_512_3_4)
decode    8.878 -> 10.319 -> 10.347 (three reductions split; the colliding one content-gated)
```

Names are not unique across models, which the last of these splits exposed: `r_8_64_4_28start_pos2B129`
is a plain accumulation in Gemma4 and a **sigmoid** in Qwen3.5-2B, with a different arg layout and
different index arithmetic. A name-only entry would have rewritten the 2B's kernel with a choice never
checked against it, so that entry lives in `GUARDED_SPLITS`: a name pattern *plus* required source
literals. Verified directly - the same-named source splits for Gemma4 and does not for the 2B.

**Known limitation:** `SimpleTokenizer` has no Gemma preset in either tree, so the bench falls back to
its synthetic 127-token fixture. The timings above are unaffected (same shapes) but the generated text
is not meaningful and text quality is unverified.

**Qwen3-VL's 1.1% was the window, and it is now measured against its own tree.** The archive's runner
(`~/r2-lfm-20261116/candidate_timing_child.py`) no longer exists on this machine, but the tree it ran
does (`~/tg-commit`, `1b2a5db33`, clean) and so does the documented argv, so the entry point it called
was run directly with that argv and only `--tokens 63` changed (fixture sha256 verified
`ea0368b5a22fb71b`):

```
reference, own tree/harness, 63 tokens:  median decode 15.949 tok/s (62.70 ms/token), warmed TTFT 356.25 ms
ours:                                    15.899 tok/s (62.90 ms), TTFT 355.24 ms
```

So decode is **-0.3%**, not -1.1%: the published 16.08 came from a 7-interval window in a runner that
is gone. The ledger also shows why there is no row to win: 93% of the step is GEMM at the same per-call
times as the 2B for identical shapes, and the reference ran with adaptive clocks (its `clocks_after`
read NPU 300 MHz, CPU 2208000) against our pinned ones.

## Standing levers, in the order they paid

1. **Fused attention for any geometry** (heads, kv heads, dim parameterised) and now for any model
   whose sliding window is at least the cache. Largest single win on 2B (−3.8 ms decode) and Gemma2
   (−2.1 s prefill).
2. **Prefill shapes in `THREAD_SPLIT`.** The table is keyed by emitted kernel name, so every new model
   starts with its prefill elementwise kernels serial: 2B 913.5 -> 509.3 ms, 0.8B the same shape of
   win. `dump_sources.py` dumps a model's sources (it must set `CACHELEVEL=0`, or the disk cache means
   nothing compiles and the dump is empty).

   **Names that embed a capture-time extent need patterns, not names.** This applies to whole
   families, not one kernel: on the 4B the two largest unsplit prefill rows were
   `E_128_8_32_4_4` (186.79 ms, 24 calls) and `E_128_16_64_4` (50.82, 8 calls), dumped as
   `E_113_...` because the capture happened at start_pos 113. Patterns `^E_\d{3,}_8_32_4_4$` and
   `^E_\d{3,}_16_64_4$` took them to 47.43 and 12.84 ms, 4B prefill 1481.6 -> 1274.5 ms in the
   ledger and 1428.98 -> **1333.24 ms** officially (reference 1263.09), with the 4B gate 8/8 and
   the 0.8B unchanged (356.66 / 31.20, ids identical). On Qwen3-VL the prefill
   instance is `E_16_128_64_2`, the decode one `E_16_64_2` and the next capture `E_16_113_64_2`, so
   an exact-name table could never fire and the row stayed serial forever at 27.74 ms of a 384.6 ms
   prefill. `THREAD_SPLIT_PATTERNS` now matches `^E_16_\d+_64_2$`: the row went 27.74 -> 5.31 ms and
   prefill 384.6 -> 363.3 ms in the ledger, 379.19 -> **355.24 ms** officially (reference 361.86).
   Qwen3.5-0.8B is unaffected (ids identical, 356.04 / 31.07 tok/s).
3. **Native float4 swiglu** at widths <= 4096 (0.8B 1.011 -> 0.395 ms/row; the graph's own emission is
   faster at half=6144, so the gate is per width).
4. **Fused head argmax** (0.8B 32.60 -> 32.10 ms; also lifts the 2B to 14.65 tok/s).
5. **CBUF banks**: shipped rule for m=1,k=4096; neutral at k=2048/1024/3584, so do not chase it.

## Phi3 prefill: the host rows were the gap, not the row split

The K-split was rejected (below), and the ledger then showed where the time actually was: **five host
kernels worth 135.4 ms** of an 826.9 ms prefill, none of them named with `start_pos`, all storing
through their outer loop variable:

| kernel | before | after | store index |
| --- | --: | --: | --- |
| `E_32_1024_4_3` | 37.35 | **11.84** | `Lidx0*12288 + Lidx1*3` |
| `E_32_128_48_2_2` | 32.22 | **17.49** | `... + (Lidx1<<9) + ...` |
| `E_128_4096_4` | 23.38 | 23.36 | `Lidx0<<14`; **memory-bound** (see below), no loop split can move it |
| `r_128_768_4` | 22.73 | **6.95** | owns `val0[Lidx1]`, `buf0` hoisted |
| `E_32_128_48_2` | 19.71 | **8.40** | `... + Lidx0*12288` |

```
prefill ledger  842.7 -> 780.8 ms
official 3+3    TTFT 826.87 -> 766.44 ms   (trials 766.0 / 766.6 / 766.4)
decode          7.691 tok/s (reference 7.68)
ids             identical to the pre-change build
```

Phi3 is now +1.8% on prefill (was +10%) and ahead on decode (7.692 against 7.68). The best run is
761.79 ms (762.0 / 761.8 / 761.3); repeated runs read 766.44 and 775.68, so quote the run with its
trials. The residual is one row,
`E_128_4096_4`, and it is **memory-bound, not scalarised**: it is the fused gate/up GEMM's column-tile
assembly (16384 columns = a 12288 tile + a 4096 tile), and each of its 32 calls (one per layer)
copies 8 MB of output plus 8 MB of input, i.e. 537 MB per prefill. At 23.4 ms that is **23 GB/s, 68%
of the DDR peak** - the same traffic a hand-written `float4` copy moves, which is why a bitwise-equal
hand-written body measured 23.07 ms against the generated 23.36.

The one structural alternative is to *not* fuse gate/up, so each 8192-wide GEMM is a single tile and
there is nothing to concatenate. Measured, not assumed:

```
FUSE_GATE_UP = False   TTFT 1071.88 ms (1071.1 / 1071.9 / 1080.0)   decode 7.645 (was 7.690)
                       ids identical to the fused build
```

It loses 306 ms, because the fused 16384 splits into a 12288 tile - exactly `cores x 4096`, the width
the NPU wants - while two 8192-wide calls split 3 ways into a ragged 2731 per core. **The 23 ms cat is
the price of an efficient tile width.** Removing it without that cost requires both tiles to write
into one output buffer (a device-level change to the captured program), not a graph or kernel edit.

### Phi3's 23.4 ms assembly copy is gone: the two column tiles now share one submit

`Tensor.cat(pieces, dim=1)` existed because a 16384-wide fused gate/up ran as a 12288 tile and a 4096
tile with separate output buffers. `int8_task_plan_multi` already put several INT8 matmuls in one
submit with per-source `out_dma`, so the tiles now write **disjoint ranges of one plane buffer**:

* `_FusedKey` gained `cols = (dst_col, weight_col, parts)` per tile; `n` is the merged width, so every
  dequantise loop's row stride is already right, and the parts are the ones the chain emitted, so the
  dequantise cannot disagree with the submits.
* the plan builds one chain over (row half, tile) - 12 tasks at m=128/64, verified `tasks % 3 == 0`
  with parts `12288 -> 3x4096` and `4096 -> 1376+1376+1344`.
* `packed_matmul_int8_fused_cols` is the entry point; `NPULinear.__call__` uses it when a prefill has
  more than one column tile, one packed K tile, one column group, and every tile splits 3 ways.

The quantisation is still one pass over the full K feeding both tiles, and each tile's GEMM and
dequantise are unchanged, so the gate is bitwise equality against two calls plus `cat`
(`docs/rknpu/results/phi3-cols/check_cols.py`):

```
bitwise equal: True   mismatching elements: 0
shapes: ref (128, 16384) merged (128, 16384)
```

```
Phi3-3.8B   TTFT 761.79 -> 735.84 ms (735.8/733.8/735.9; runs 736.34, 744.17, 735.84), ids identical
            reference 748.45 -> prefill ahead by 1.7% at a 78.5 C start
            decode 7.692 (7.711/7.690/7.692); pooled nine trials median 7.691 vs 7.68: +0.14%
Qwen3.5-4B  TTFT 1250.72 -> 1249.0, decode 6.703 -> 6.728, ids identical (regression gate)
Gemma2-2B   TTFT 505.49 -> 482.77 ms (483.8/481.8/482.8), decode 11.077 -> 11.074: -22.7 ms
Qwen3.5-2B  sees the gate, not the merge: with it enabled the 2B read 472.08, with the merge
            restricted to the row-merge geometry it reads 467.81 (467.8/467.5/468.1) against 467.6
            recorded - so the +0.96% was the merge, not temperature, and the 2B keeps its old path
```

Two guards came out of the gates rather than the design:

* **every tile must split 3 ways.** The 4B's fused qkv+gate is 12352 = 12288 + 64, and a 64-wide tile
  is a single part, which the 3-core chain reads as a missing core (`IndexError`). Those keep the
  two-call path, where the copy is 32 KB rather than 8 MB.
* **only the row-merge geometry is merged.** At k<=2048 no row merge applies and the 2B measured
  472.08 against 467.6 on the old path; restricting the merge to `merge != 0` put it back to 467.81
  with the same trials. So the 2B and Qwen3-VL (k=2048) keep two calls, and only Phi3 (k=3072),
  the 4B (k=2560) and Gemma2 (k=2304) take the merged chain.

### The K-split, kept as the rejected alternative

The instructed change (m=128 over two accumulated K tiles instead of two m=64 passes) was implemented
narrowly: 3072 splits **symmetrically** into two 1536-deep tiles sharing one per-row scale, both halves
are <=2048 so m=128 is legal, and the payload stride stays 3072 - no padding, no extra buffer, and the
existing `_fused_split_pair` (two int32 planes summed before one dequantise, bit-identical by its own
proof) does the accumulation. Gated on `depth == 3072`, which only Phi3 has here.

```
before:  64,12288,3072  148.85 ms (32 calls)   4.65 ms/call   0.52 TOPS   prefill 822-825 ms
after:  128,12288,1536  206.41 ms (32 calls)   6.45 ms/call   0.37 TOPS   prefill 924.8 ms
```

**It loses.** k=1536 at m=128 runs at 0.37 TOPS against 0.52 for k=3072 at m=64, and the call count
doubles, so the split is worse on both counts. The recipe's `m<=64` above k=2048 is not what limits
Phi3 - k=3072 at m=64 is simply the faster shape. Reverted (`PHI3_HALF_SPLIT = False`, the code and the
measurement kept beside the constant), and the model is back to **826.87 ms (826.9 / 826.1 / 827.5)
with ids identical** to the pre-change build.

## The one remaining one-phase gap: Phi3 prefill

Phi3 is at decode parity (7.690 against 7.68) and 10% behind on prefill, and unlike the 4B this is not
a warm-up artefact: three consecutive trials read 824.1 / 826.5 / 824.9 ms. The ledger shows why - the
128-token pass runs `m=64` GEMMs (148.85 + 128.32 + 113.16 ms over the three shapes) because this
recipe caps `m` at 64 for `k>2048`, so 128 tokens take two passes; the reference reaches 748.45 ms
another way. Closing it means changing the row/K split for k=3072, which changes the accumulation
order - a device-recipe change, not a transform.

### Gemma4's prefill ledger, and why its gate/up is not aligned

The pack failure that looked like a leaked IOVA was the **dual-grid pack**: Gemma4's gate/up is 32768
wide, so packing both the aligned and the base grid doubled its largest allocation and
`DRM_IOCTL_RKNPU_MEM_CREATE` returned `EFAULT` (with 12 GB of host RAM free and 200 MB allocations
succeeding). The aligned tile is now gated to linears that fit one base tile (`columns <= TILE`), which
keeps Qwen2.5's flip and lets Gemma4 pack.

First Gemma4-E2B prefill ledger (128 tokens):

| row | ms | calls |
| --- | --: | --: |
| gate/up tile 1 `128_12288_1536` | 120.86 | 35 |
| down `64_1536_4096` | 103.87 | 82 |
| attention `128_512` | 93.22 | 35 |
| gate/up tile 2 `128_12096_1536` | 59.09 | 20 |
| `E_32_512_3_4` (KV store / rope class) | 41.86 | 175 |
| swiglu `128_12288` + `128_6144` | 38.17 + 14.34 | 20 + 15 |
| `E_32_35_8_8_4_4` | **33.78** | **1** |
| `E_128_6144_4` | 31.39 | 20 |
| `128_1536_2048` | 27.25 | 43 |
| **wall** | **680.7** | 1022 |

Two findings:

- **~110 ms is elementwise kernels**, one of them a *single* 33.78 ms call (`E_32_35_8_8_4_4`) -- the
  largest single kernel on the board outside a GEMM or the attention. That one is the **embedding
  gather**: a select over the 16 vocab chunks with ~16 range tests per element, emitted because the GGUF
  loader hands the table over in chunks. Its store base is
  `(Lidx18<<5) + alu319 + (Lidx17<<8) + (Lidx16*35840)`, so the outer loop owns disjoint
  35840-element blocks and a four-way split is exact: **33.78 -> 8.31 ms**, wall **680.7 -> 660.3 ms**
  in the ledger and **650.42 ms** in the 3+3 (648.56 / 678.27 / 650.42) with `generated_ids` identical
  to the pre-split run.
- **`E_32_512_3_4` (41.86 ms over 175 calls) is Gemma4's PLE/side residual**, `x + ((a+b+c)/scale)*gate`
  over a 32 x 512 nest. Its store base is `Lidx0*6144 + Lidx1*3` and the `+1536/+3072/+4608` offsets mean
  an *inner* partition would overlap (`Lidx1=128` writes up to 4994, inside the next partition), so the
  split has to take the outer `Lidx0` loop -- which owns a disjoint 6144-block. Row 41.86 -> 35.97 ms in
  the ledger (only 1.16x: the row is memory-bound, and 175 pool dispatches cost ~1.8 ms) but the 3+3 reads
  **625.06 ms** (624.70 / 625.06 / 626.63) against 650.42, with `generated_ids` identical.

Gemma4's row is therefore **659.99 -> 625.06 ms** across the two splits (-5.3%), decode 10.313 -> 10.347.

### The two-pointer swiglu: the gate/up cat was removable after all

`E_128_6144_4` (31.39 ms) was not elementwise work: it was the **cat of Gemma4's three gate/up column
tiles** (12288 + 12096 + 192 = 24576), needed only because the native swiglu wanted one contiguous
`(..., 2*half)` buffer. Two changes remove it:

1. the fused gate/up is now tiled at the **gate width** whenever that is at most one base tile (Gemma4
   12288, Qwen2.5 8960), so the two halves ARE the two tiles;
2. `swiglu_native.gated2(gate, up)` takes the halves as separate pointers -- bitwise against `gated` at
   128x12288, 128x8960 and 128x5632 (0.000e+00 difference) -- and `NPULinear.__call__(x, split_at=w)`
   hands them over when `w` falls on a tile boundary, returning `None` (and a normal call) otherwise.

| model | before | after | reference |
| --- | --: | --: | --: |
| Qwen2.5-1.5B | 352.01 | **333.13** (332.58/333.36/333.13) | 355.97 -> **+6.4% ahead** |
| Gemma4-E2B | 625.06 | **593.85** (593.85/594.36/593.79) | 479.08 -> -24.0% |

`generated_ids` identical to the pre-run on both. Packing both grids for a linear wider than one base
tile doubles its footprint past the NPU's IOVA space (that EFAULT again), so wide linears keep the aligned
grid alone.
- **Aligning its gate/up is worse, not better**: with the aligned 16384-wide grid the wall is **740.1 ms**
  (gate/up tile 1 181.78 over 55 calls, attention 125.48), so the base grid stays. The Qwen2.5 result
  does not generalise to a gate/up wider than one base tile.

Qwen2.5-1.5B re-measured after the gate: **352.01 ms / 17.595 tok/s**, i.e. still ahead on both phases
(+1.1% / +1.0%).

### Board state: the blocked DSOCR submits leaked NPU IOVA

The three blocked submits left the rknpu driver unable to map large buffers. Evidence, in order:

```
RKNPU: soft reset, num: 6
RKNPU: failed to allocate IOVA: -12
RKNPU fdab0000.npu: RKNPU: rknpu_gem_get_pages: dma map 37453824 fail
```

`prepare_linears` for Gemma4-E2B now dies with `OSError: [Errno 14] Bad address` inside
`codes.realize()` -- i.e. while writing packed weights to the device -- twice in a row, with 12 GB of host
RAM free, so it is not host memory. Small models still map and run (Qwen2-0.5B packs and completes a
1-trial run), and `smoke_matmul.py` still prints `max_abs_err=0.0000`, which is why this is easy to
misread as a model-specific regression: **it is the largest model that no longer fits the leaked IOVA**.

Consequence: Gemma4 cannot be measured again until the driver's IOVA is reclaimed, which needs a reboot
(or an rknpu module reload) -- a user action. Every row in the table was measured before this leak, so the
numbers stand; a re-run of Gemma4 or the 2B/4B models should follow a reboot. DeepSeekOCR is **not** an
IOVA case: its int8 expert plan runs at 1.3e-2 in 0.32 ms on this board today; its row is blocked by the
f16 expert loader (see the expert-path section).

### The prefill program, attempt 3: the patch was not the cause either

The two earlier attempts patched with a contiguous 32-bit formula. `moe_npu` uses the **split** form, and
for the fp16 body it is exactly right -- a unit test against a body built at the target address matches
word for word:

```
A[25]=0x0201100000001070   patch(A[25], 0x23456780)=0x0201234567801070   B[25]=0x0201234567801070  match True
rhs match True  0x0201300040001110 vs 0x0201300040001110
```

So the patch formula is retired as an explanation. The correct patch with `iommu_domain_id = dev.domain`
also blocked (90 s), and the same chain submitted from **Python** with the identical bodies, patches and
buffers returns 5.306e-04. Three attempts, three blocked submits, three driver traces; the board is
healthy after each (`max_abs_err=0.0000`, no lock holder).

What is now excluded: the patch encoding, the job flags (5), the request number, the `m` word, the domain,
the sync placement, the gather and the scatter. What remains is state that `moe_npu.ExpertPlan` carries
and a standalone driver does not -- its chain comes from `int8_task_plan_multi` and its buffers from
`_payload_buffer`/`_plane_buffer`, and the submit is emitted inside the same program that `install_npu_experts`
has already run in-model. A fourth attempt must be an **ExpertPlan subclass**, not a driver: that is the
only remaining variable, and it is also the form that already works.

### The prefill program, attempt 2: blocked as well, and this line is now closed

Attempt 2 copied `moe_npu`'s working emission verbatim -- the packed 104-byte `Submit`, `flags 5`, the
32-byte packed `Sync`, `sync_mem(fd,1,...)` on the lhs **and the command buffer** before the ioctl and
`sync_mem(fd,2,...)` on the planes after -- and still blocked for the full timeout, twice, each leaving a
driver trace. The board survived both times (`smoke_matmul.py` still prints `max_abs_err=0.0000`, nothing
holds the NPU lock), but the difference from the *working* Python arm of the same geometry is now known to
be inside the C submission path, not the geometry or the arithmetic.

What the two attempts establish, and what a third needs:

| known | evidence |
| --- | --- |
| the 192-task chain and its patching are correct | the Python arm produces 5.306e-04 / 3.840e-04 on the same bodies, patches and buffers |
| `flags 5`, request `0xc0686441`, the 104-byte struct, `iommu_domain_id = dev.domain` | found by measurement in attempt 1; the planes only appeared once the domain was set |
| a CPU-submitted chain of this size blocks from C | two 300-600 s hangs, driver trace each time |

The remaining difference is the *state the plan objects carry*: `moe_npu`'s chain is built by
`int8_task_plan_multi` and its buffers come from the device's own pools (`_payload_buffer`,
`_plane_buffer`), while these came from `_encode_task_chain` plus the generic allocator. A third attempt
should therefore not be a standalone driver at all: it should extend `moe_npu.ExpertPlan` itself (which is
proven in-model at decode) with a 64-expert batch mode, so every allocation, sync and submit is the one
that already works.

### The prefill program, attempt 1: five interface details found, the submit still hangs

Writing the C form directly (bypassing `npu_linear`'s generated program) required finding five things by
measurement, none of which is documented anywhere:

1. **the register-word patch is a contiguous 32-bit field**, `(w & ~(0xffffffff<<16)) | (addr<<16)` -- a
   split high/low encoding was wrong and silently wrote a neighbouring value;
2. **the submit struct is 104 bytes**: u32 flags/timeout/task_start/task_number/task_counter/priority,
   u64 task_obj_addr, u32 iommu_domain_id/reserved, u64 task_base_addr/hw_elapse_time, u32
   core_mask/fence_fd, then 5 x 8-byte `{u32,u32}` subcore entries; request `0xc0686441`;
3. **job flags are PC=1, BLOCK=0, PINGPONG=4** (5, not the 14 a 4/2/8 guess gives -- that is `EINVAL`);
4. **`iommu_domain_id` must be `dev.domain`**: with 0 the ioctl returns success and the planes stay all
   zero, which reads exactly like a broken gather;
5. **cache maintenance decides what the CPU sees**: the CPU-written lhs needs TO_DEVICE before the submit
   and the device-written planes need FROM_DEVICE before the scatter; syncing a CPU-written buffer FROM
   the device throws its contents away.

With 1-4 fixed the submit writes real planes (2880 non-zero values on the first check). Adding the two
syncs (5) then **hung the submit for the full 30-minute timeout**. The board was checked afterwards and is
healthy -- `smoke_matmul.py` still prints `max_abs_err=0.0000` and nothing holds the NPU lock -- but a
blocked submit skips a driver trace, so the prototype is deleted rather than pushed further.

What that means for the next attempt: the remaining unknown is the sync/submit interaction only. The tree
already does exactly this inside `npu_linear`'s generated C (same 32-byte packed `Sync`, request
`0xc0206445`, `sync_mem(fd, 1, ...)` before and `(fd, 2, ...)` after), so the next form should **copy that
sequence verbatim** rather than re-derive it -- and it must be tried under a short timeout with the smoke
test ready, because a wrong sync request blocks.

### The prefill program: what the batch needs that the checks do not have

The mixture is proven in Python (`check_expert_batch.py`: gather 768 (token, expert) pairs, one 192-task
submit, probs-weighted scatter, **3.840e-04** against the dense reference). Moving it into the capture
runs into two build-time constraints the checks sidestep:

- **`m` is baked into 12 words of each body** (measured by diffing `_matmul_body(1,...)` against
  `_matmul_body(4,...)`: words 8, 10, 11, 16, 28, 29, 30, 54, 62, 63, 74, 94, with value fields `(m<<16)|1`,
  `m`, `40*m`, `4*m`, `-3*m`, `m-1`, `16*m`, `64*m`), while an expert's row count is only known at run
  time. Patching all twelve is mechanical but must be exact;
- **a fixed task order forces padding**. 768 pairs over 64 experts need at least 64 chunk slots, so a
  static chain computes `NCH*MCH >= 2048` padded rows (2.7x the real work) and, worse, ~200 unused slots
  each re-reading an expert's 2.3 MB of weights (~14 ms of wasted NPU time per matrix). The exact form is
  a **dynamic task array**: rebuild the descriptors per call for the used chunks only (they are 32-byte
  entries pointing at fixed bodies), which is a small amount of C but not something to hand-roll blind.

The lhs layout is worth repeating here because it is silent: the body reads `(k/8, m, 8)`, which is the
identity only at `m == 1`, and blocks must be tight in `m` (prefix-sum offsets). Both cost a debugging
cycle: padded blocks read at the wrong stride gave a 1.9 relative error with no error raised.

## DeepSeekOCR: the 64-expert batched chain works, and its cost model reaches the reference

The fp16 six-expert submit is proven but per-token submission costs ~2.1 s of prefill. The reference's
617 ms needs expert-major batching, and its riskiest unknown was the geometry: one chain over all 64
experts, each body with its own row count. `check_expert_batch.py` proves it on the real Q8_0 weights:

```
pairs 768 over 64 experts, max rows/expert 21
chain: 192 tasks, core mask 7
worst relative error over 64 experts: 5.306e-04
one 64-expert submit: median 5.257 ms
```

Three things had to be right and each was isolated:

- bodies are grouped **by core** (`bodies[core*64 + e]`), matching `_encode_task_chain`'s contiguous
  `tasks//3` per core; with every expert at m=1 it passed at 5.096e-04 first, which validated the
  grouping, the word-34 patch and the per-expert addresses;
- the lhs layout is `(k/8, m, 8)` -- the identity only at m == 1, which is why the six-expert check
  never needed it;
- lhs and output blocks are **tight in m**, so per-expert offsets are prefix sums; padding a block to
  the widest expert reads it at the wrong stride (that was the 1.9 relative error).

Cost model: 5.257 ms per matrix is 147 MB of expert weights at **28 GB/s**, i.e. the DRAM floor. Three
matrices x 11 layers = 4.85 GB -> **~173 ms of expert GEMMs** for a 128-token prefill, against the
3973 ms that row takes today and the reference's 617 ms. What is left is the gather/scatter of 768 rows
per matrix per layer (~0.3 ms each on the CPU) and the model's own dense work, both of which the row
already pays.

## Qwen3-0.6B's decode is at its floors too: the gap is per-call, not per-row

Attributed with `probe_decode_sites.py` (28 layers, 119 fused calls/step):

| row | ms/step | per unit |
| --- | --: | --- |
| gate/up `1_6144_1024` | 6.333 | 176 MB at **27.8 GB/s** |
| head `1_24384_1024` + tail | 4.900 + 0.204 | 156 MB at 31.8 GB/s |
| `1_4096_1024` (up half) | 4.391 | |
| down `1_1024_3072` | 3.458 | |
| o `1_1024_2048` | 2.534 | |
| attention `1_512` | 1.860 | 66 us/call, 4-way pooled |
| swiglu `1_3072` | 0.408 | 14.6 us/call |
| `E_256_4` / `E_16_64_2` / `E_8_64_2_2` | 0.260 (86 calls) / 0.217 / 0.135 | qk-norm and rope, 256-1024 elements |
| fused-call host | 0.69 | quant 0.20 + deq 0.27 + syncs 0.22 |

**21.08 (device) + 0.69 (fused host) + 2.89 (CPU kernels) = 24.66 ms**, against a bench step of 25.9 ms
and a reference of 24.7. So the itemised work *already equals the reference's whole step*; the ~1.2 ms
that separates this row is per-call/executor work outside the sites (~300 calls/step at ~4 us), the same
shape as TinyLlama's 1.1 ms. No row of it is addressable by a kernel or fused-host change.

That makes both remaining small-model decode gaps a **kernel-count** problem, and it makes
DeepSeekOCR's expert-major prefill batching the only behind row with a step-change available (its fp16 six
-expert submit is proven at 2.1e-4..7.9e-4 per plane and 0.488 ms/call, but per-token submission costs
~2.1 s of prefill; one submit per layer over all 64 experts with gathered tokens is the shape that fits
the reference's 617 ms).

## The offset-tiling attempt failed, and it exposed a real index bug from the dual-grid commit

The plan was to serve the aligned tiles as *offsets* into one full-width pack (the packed layout is
(n/16, k/32, 16, 32), whose column stride is `k` bytes -- the same stride `column_offset` applies), so
that depth>2048 rows could have both the aligned tile and the merged-column path's single-buffer
precondition. It does not work as written:

- the merged path needs `_one_k` to cover **every** column, so the packer must stay on the base `TILE`
  grid while the runtime tile offsets into it; mixing the two produced
  `w_scale has 9216 entries but the call needs 18432`;
- with the alignment enabled at any depth, Gemma2 came out neutral (469.51 against 471.53 -- the merged
  path covers it either way) and Phi3 **changed its logits** and lost 30 ms, because the half-split
  pairing indexes the packed entry positionally and the entry gained a leading field in `8893e9807`:

| expression | was | should be |
| --- | --- | --- |
| `entries[i+1][3] is scales` | compared *codes* to scales | `[4]` |
| `entries[i+1][1] == pk + 2048` | compared `c0` to a k offset | `[2]` |
| `_fused_split_pair(..., entries[i+1][2], ...)` | passed `k0` as the weight tensor | `[3]` |

So `PHI3_HALF_SPLIT` silently stopped pairing and ran the unpaired path (prefill 689 -> 719 ms). Fixed,
and the offset refactor reverted. After the fix: Qwen2.5-1.5B **355.28 ms / 17.472 tok/s** with
`generated_ids` identical (still ahead of 355.97 / 17.42), Phi3 **716.47 / 7.692** with ids stable
across runs. Phi3's ids do differ from a four-turn-old run at token 2; that is a near-tie and I could not
attribute it to a specific change, so it is recorded as open rather than explained.

## Qwen2.5-1.5B flips to ahead on both phases (7 of 12)

The aligned gate/up tile bought 24 ms of prefill and cost ~1.5% of decode, because at m=1 two 8960-wide
pieces are slower than the old 12288 + 5632 cut. Both grids are now packed: `prepare` emits the aligned
grid **and** TILE, the packed-entry key is `(grid, c0, k0, codes, scales)`, and `__call__` picks
`self.tile` for rows > 1 and `TILE` for decode. One subtlety cost a run: the grid is the *entry key*, so
it must be one of the two the packer used and not a width clamped to the columns -- clamping made the
lookup miss and surfaced as `NPULinear.prepare() was not called`.

| run | prefill (ms) | decode (tok/s) |
| --- | --: | --: |
| 1 | 351.57 (351.90 / 351.57 / 351.40) | 17.597 |
| 2 | 351.89 (351.89 / 351.86 / 352.36) | 17.614 |
| reference | 355.97 | 17.42 |
| | **+1.2% ahead** | **+1.1% ahead** |

Gemma4-E2B also gets an aligned tile under the same rule (depth 2048, fused gate/up wider than 12288):
**709.37 -> 659.99 ms** prefill, decode 10.321 -> 10.354.

`generated_ids` identical to the previous run. Extra memory is one more copy of the aligned linear's
weights (Qwen2.5's gate/up, 27.5 MB per layer). Only linears with depth <= 2048 *and* a fused gate/up
wider than 12288 are touched, which is Qwen2.5's; Gemma2/Phi3 (depth 2304/3072) keep the merged-column
path untouched.

## The fused gate/up's column tile now matches its consumer's split (Qwen2.5 prefill -24 ms)

The gate/up fusion produces one GEMM and the FFN immediately slices it at the gate width. When the fused
width exceeds one 12288-wide piece, that cut does not line up with the consumer's (Qwen2.5: 12288 + 5632
for a 17920-wide GEMM split at 8960), so the pieces are cat'ed and sliced across the boundary and the two
tiles are unbalanced:

| tiling | gate/up calls (prefill) | time | wall |
| --- | --- | --: | --: |
| `TILE` (12288 + 5632) | `128_12288_1536` + `128_5632_1536` | 89.88 + 31.19 = 121.07 ms | 382.6 |
| gate width (8960 + 8960) | `128_8960_1536` x2 | **94.95 ms** | **355.3** |

`fuse_linears` sets `tile_width` on the fused Linear; `NPULinear` carries it as `self.tile`, used by the
packer and every column loop. Two measured guards keep it from hurting anyone else:

- **depth <= 2048**: deeper linears (Gemma2 2304, Phi3 3072) take the merged-column path, which requires
  ONE weight and scales buffer covering every tile -- aligning breaks it outright (`w_scale has 9216
  entries but the call needs 18432`).
- **columns > 12288**: a gate/up that already fits one piece is faster as one call. Splitting
  Qwen2-0.5B's 9728 into two 4864 tiles cost **141.62 -> 153.13 ms**.

`generated_ids` identical to the pre-change runs on Qwen2.5-1.5B, Qwen2-0.5B and Gemma2-2B.

## 896 and 1280 run natural (bitwise); Qwen2-0.5B decode 43.0 -> 46.4

`_int8_padded_depth` rounds every depth outside the natural set up to a 512 multiple, so
Qwen2-0.5B's 896-wide projections read 1024 columns of weight bytes -- 128 of them zero -- on a decode
step already at 91% of the DDR ceiling. `896` and `1280` are now natural. The change is bitwise by
construction and by measurement: the padded recipe sums the same 28 (or 40) real 32-wide tiles and then
4 (or 8) tiles whose weight codes and activation codes are both zero, so the int32 accumulator cannot
move.

Gate `extra/rockchip/check_natural_depth.py`, four geometries at m=1 and m=6: planes **bitwise EQUAL**,
weight scales equal, float64 relative error 1.06-1.47e-2 (the int8 floor). Then ABBA with one argv and
alternating processes (`extra/rockchip/ab_natural_depth.py`), 3+3 each:

| arm | TTFT ms | decode tok/s | npu ms/token | start C |
| --- | --: | --: | --: | --: |
| padded a | 143.13 | 42.99 | 20.2 | 63.8 |
| natural a | 139.95 | 46.14 | 18.6 | 66.5 |
| natural b | 139.92 | 46.45 | 18.6 | 66.5 |
| padded b | 143.27 | 42.83 | 20.5 | 64 |

Natural wins all four cross pairs: decode +7.9%/+8.5%, prefill +2.2%/+2.3%. Both arms report **127
submits/token**, so the gain is bytes read, not dispatch; and natural b won from the hotter start while
padded b lost from the coolest one, so it is not a thermal ordering artefact.

The reference runs the same option (`ONPU_INT8_EXPERT_DEPTHS`) at 37.895 -> 40.625 tok/s on this model
with bit-for-bit projections, so this is the recipe both trees qualify, not a new one. Qwen2-0.5B now
reads **139.9 / 46.4** against 141.62 / 48.78: prefill ahead, decode 4.9% behind. The same two depths
are DeepSeekOCR's expert K (896 for the down projection, 1280 for gate/up), so its expert bytes drop by
the same 12-14%.

**The published cell was a different file, and measuring it does not close the gap.** The reference's
`QWEN2_CHECKPOINT` is `Qwen2-0.5B-Instruct-Q8_0.gguf` (`a07bd33b…`, 531,065,536 B); this tree's row uses
`checkpoints/Qwen2-0.5B/qwen2-0_5b-instruct-q8_0.gguf` (`834f4115…`) — **same byte length, different
hash**. Our harness on the reference's own file, 3+3, same argv otherwise (`refckpt-qwen2-05b`):
**140.79 ms / 46.44 tok/s** (trials 140.8/141.3/140.8, decode 46.02/46.44/46.48, 0.4% spread, zero
clock drift, 259 submits/step, 63.8-64.7 C). So prefill is ahead of 141.62 and decode is **4.8% behind**
48.78 — the same verdict as our own file, at a cooler band. The decode gap is not a checkpoint artefact.

`Qwen3-0.6B`'s cell has the same defect and a worse outcome. Its reference checkpoint is
`/home/orangepi/qwen3-bench/matched/roofline/gpu/Qwen3-0.6B-matched-f16.gguf` (`6782193c…`, an **f16**
export the harness requantises) while this tree's row uses the Q8_0 file (`9465e63a…`). Our harness on
the f16 file (`refckpt-qwen3-06b`): **208.65 ms / 38.19 tok/s** (208.5/208.9/208.7, decode
38.186/38.194/38.099, 0.2% spread, zero drift, 259 submits/step, 67.5-68.4 C). Against 184.83 / 40.48
that is prefill **+12.9%** and decode **-5.7%**, i.e. worse than the Q8_0 row's +6.6% / -3.7%. Both rows
therefore still trail on decode after the file is matched; neither deficit is explained by provenance.

**Qwen2.5-1.5B is ahead on both phases: prefill 328.8 against 355.97 (-7.6%), decode 17.625 against
17.42 (+1.2%).** The previous row read 336.1 / 17.29 and was flagged `SPREAD 22%`; that spread was one
**82.4 ms decode step** in one trial, and the reported rate is a mean of the 63 intervals, so a single
excursion dragged it under the reference. The clean re-run (`qwen25-15b-clean`) is
17.629/17.625/17.612 tok/s and 328.5/328.8/329.0 ms TTFT, 0.1-0.2% spread, zero clock drift on all
three clocks, 259 submits/step, 68-71 C. Its median step is 56.65 ms, i.e. 17.65 tok/s, so the median
was already ahead before the re-run; what changed is a trial without the excursion.

Lesson for the remaining rows: `decode_tokens_per_second` is mean-based and one 40-80 ms step moves it
by 1-2%, which is the whole margin on the rows still flagged. Re-run those before reading a deficit as
a code property.

**Qwen3-VL-2B is the same story, and is parity rather than a win.** The flagged row (79.5-81.3 C) read
15.645, with a **113.1 ms** step in trial 0 and a 77.5 in trial 2; its one clean trial read 16.044. The
clean re-run (`qwen3-vl-2b-clean`, 70.2-73.0 C) reads 16.132/16.096/16.140 tok/s and
334.0/333.9/333.8 ms TTFT, zero clock drift, 259 submits/step, median step 61.99 ms and device
56.7 ms. All three trials clear 16.08, but by **0.3%**, which is smaller than the 10 C band difference
between the two rows - so this row is at parity within its thermal envelope, not ahead of it, and must
not be counted as a win. Its host is 5.3 ms, not the 7.7 that the excursion-inflated row implied.

Where the time goes is unchanged, and it is the device's DMA efficiency. `probe_decode_sites.py`, one step,
175 fused calls:

| site | ms/step | calls | bytes | rate |
| --- | --: | --: | --: | --: |
| `rockchip_linear_1_17920_1536` (gate/up) | 25.02 | 28 | 771 MB | 30.8 GB/s (91%) |
| `rockchip_linear_1_1536_4096` (down, 2 of 3 K tiles) | 12.56 | 56 | 352 MB | 28.0 GB/s |
| `rockchip_linear_1_24384_1536` (lm_head) | 7.24 | 6 | 225 MB | 31.1 GB/s (92%) |
| `rockchip_linear_1_2048_1536` (qkv) | 3.44 | 28 | 88 MB | 25.6 GB/s |
| `rockchip_linear_1_1536_1536` (o_proj) | 2.80 | 28 | 66 MB | 23.6 GB/s |
| `rockchip_linear_1_1536_768` (down tail) | 1.72 | 28 | 33 MB | 19.2 GB/s |
| swiglu / attention | 1.14 / 1.09 | 28 each | | |

Device busy is 51.8 ms/token in the certified run for 1.535 GB = **29.6 GB/s**, against a measured
m=1 ceiling of 30.8 GB/s at these widths (`decode-device-ceiling.txt`); the remaining ~5 ms is the
fused host plus the CPU kernels. So the row clears 17.42 because its device side is at the ceiling,
not because anything was tuned for it.

The one structural cost is forced: k=8960 cannot be one submit because the recipe wall is 4096, so the
down projection is 4096+4096+768 and pays three task setups per layer (84 of the 175 calls). Merging the
tail would need k>4096, which is the wall that wedged the board at k=9216.

## The m=1 device ceiling, and why every decode row is host-bound

One real fused plan, device time read from its own submit counters (`probe_our_shape.py`, output in
`decode-device-ceiling.txt`), pinned clocks, cores=3. The rate is bytes over device time, so it is the
practical ceiling for a single-row INT8 call rather than the 33.79 GB/s theoretical DDR number:

| call width `n` (k<=1536) | device GB/s | | call width `n` | device GB/s |
| --: | --: | --- | --: | --: |
| 2048 | **22.4** | | 9728 | 29.2 |
| 4096 | 27.2 | | 18432 | 30.8 |
| 6144 | 28.0 | | 24384 | **30.8-31.2** |

So a decode step cannot exceed ~31 GB/s, and a model whose geometry is dominated by narrow calls
cannot reach even that. Against it, every row's measured device time:

| row | ms/token | device ms | GB | device GB/s | host ms | gap to beat |
| --- | --: | --: | --: | --: | --: | --: |
| `qwen3-vl-2b` | 61.99 | 56.70 | 1.7205 | **30.3** | 5.29 | 1.73 |
| `qwen25-15b` | 57.84 | 50.94 | 1.535 | **30.1** | 6.90 | 0.42 |
| `tinyllama` | 38.18 | 34.40 | 1.034 | **30.1** | 3.78 | 1.20 |
| `qwen3-06b` | 25.66 | 20.94 | 0.596 | 28.5 | 4.72 | 0.96 |
| `qwen2-05b` | 21.65 | 17.98 | 0.494 | 27.5 | 3.67 | 1.03 |

Three rows are **at** the wide-call ceiling (30.1-30.6 of 31.2), and the other two are within 8-9% of
it with narrow-call-heavy geometry. Read as *rates*, that looked like "no device headroom"; it is not.
The rate is low precisely because a submit costs a fixed 21 us, so the headroom is `21 us x submits
removed` and it is quantified below. The rest of the gap is host: quantise + dequantise + two syncs per
call, 1.7-3.2 ms of CPU kernels (attention is the largest in four of five) and ~1-2 ms of executor
dispatch over 119-175 fused calls.

That also explains an apparent anomaly: `qwen3-06b`'s gate/up reads 16.7 GB/s in the instrumented site
table but **28.0 GB/s** when the same geometry is measured through the plan's own counters. The site
table brackets every call in C, and on that model the instrumentation costs ~80 us per call (the same
run's wall is 35.31 against the row's 25.66). Site rows are for shares, never for rates.

**Segment launches are not the host cost either.** `MAX_CALLS_PER_SEG` is documented as "the minimum
of the measured curve", so the obvious suspect was the 18 executor entries a token makes. Measured
(`bench_segs.py`, one 128/63 run each, same argv): 1 call per segment - 1,117 segments - reads
**45.91 tok/s** against 46.19 at 64. The whole span from 18 to 1,117 entries is **0.13 ms/token**, so a
segment launch costs about 0.12 us and the current cap is harmless. Raising it is worthless; the
residual ~1 ms is per-step scheduling, not per-launch dispatch.

**The per-step scheduling residual is 0.15-0.78 ms, so a C `DecodeLoop` cannot close these rows.** The
in-run report carries both the step and the device time (`decode_npu_ms_per_token`), so the host budget
is exact and does not have to be paired across runs:

| row | step ms | device ms | host ms | fused host | ioctl | CPU kernels | **unaccounted** |
| --- | --: | --: | --: | --: | --: | --: | --: |
| `qwen2-05b` | 21.53 | 18.70 | 2.83 | 0.72 | 0.52 | 1.45 | **0.15** |
| `qwen3-06b` | 26.82 | 22.80 | 4.02 | 0.48 | 0.31 | 2.85 | **0.38** |
| `tinyllama` | 38.16 | 34.40 | 3.76 | 0.68 | 0.31 | 1.99 | **0.78** |

**Retracted: "~1 ms of per-step scheduling".** That figure came from subtracting a device time measured
in one run (17.98 ms) from a step measured in another (21.65); the certified run's own device figure is
18.70, which leaves 0.15 ms. A C `DecodeLoop` therefore recovers at most 0.15-0.78 ms/token against gaps
of 0.96-1.23, and cannot flip any of the three rows. It is not the lever, and the remaining host is
*work* - quantise, two syncs, dequantise and the CPU kernels - each already at its measured floor.

**Corrected: the device does have headroom, and it is exactly `21 us x removable submits`.** The
per-shape table above reports rates, which hides that a decode submit carries a **fixed 21 us of device
time independent of its bytes**. Two independent fits give it, both in one process, both from the plan's
own `submit.user`:

| fit | points | intercept | slope |
| --- | --- | ---: | ---: |
| `n` sweep, `k=1024` | 96 ... 12288 columns (0.10 -> 12.58 MB) | **20.7 us** | 32.0 us/MB = **31.3 GB/s** |
| chained vs separate, `k=896` | 2 x 1152 in one submit vs two calls | **20.6 us recovered** | - |

So the steady rate is **31.3 GB/s = 93% of the 33.79 GB/s hardware peak**, and every submit costs 21 us
before it moves a byte. `probe_decode_shapes.py` splits qwen2-05b's device budget on that basis, and the
sum reconciles with the certified run rather than with a per-shape rate table:

| shape | n | k | x/step | us | GB/s | ms/step |
| --- | --: | --: | --: | --: | --: | --: |
| qkv | 1152 | 896 | 24 | 53.7 | 19.2 | 1.29 |
| o | 896 | 896 | 24 | 48.1 | 16.7 | 1.16 |
| gate/up | 9728 | 896 | 24 | 300.4 | 29.0 | 7.21 |
| down (k=4096) | 896 | 4096 | 24 | 158.5 | 23.2 | 3.80 |
| down (k=768) | 896 | 768 | 24 | 44.6 | 15.4 | 1.07 |
| head | 24576 | 896 | 6 | 730.0 | 30.2 | 4.38 |
| head tail | 4672 | 896 | 1 | 156.2 | 26.8 | 0.16 |
| | | | | | **19.06** | (device, one step) |

The narrow rows are not a bad core split: `cores=3` beats `cores=2` beats `cores=1` on every one of
these shapes (measured: `o` 48.7 / 53.1 / 85.2 us), so `CORES_OVERRIDE` has no winner here. They are the
21 us.

**The merge ceiling is measured in model by deletion, and it is half the gap.** `K_TILE_SKIP_SECOND`
drops every K-wall tile after the first, so one decode step is timed without those submits (the numbers
are wrong by construction; the wall and the submit count are not). ABBA, four invocations of the same
instrument on `qwen2-05b` at position 160, 5 steps each:

| arm | wall ms | device ms | submits | host in fused |
| --- | --: | --: | --: | --: |
| skip (2 runs) | 24.67 / 24.58 | 17.09 / 17.10 | **103** | 0.64 / 0.61 |
| full (2 runs) | 25.54 / 25.61 | 17.96 / 18.01 | **127** | 0.70 / 0.70 |
| paired delta | **+0.87, +1.03** | **+0.87, +0.91** | +24 | +0.07 |

24 fewer submits is exactly right, and it is worth 0.89-0.95 ms of wall. But the deletion also removes
the second tile's matmul, which a merge must still compute: 0.69 MB x 24 = 0.53 ms at 31.3 GB/s. So the
merge ceiling is **0.36-0.49 ms**, consistent with the 20.5 us recovered per submit measured on the
1152-tile chain, and NOT the full 0.9 the deletion shows.

That is 35-48% of `qwen2-05b`'s 1.03 ms gap. Adding the head's 6-tile chain (0.105) and a best-case
fp16 attention (0.26 of the 0.54 attention class) reaches 0.72-0.86 of 1.03, i.e. the row still lands
about 0.5-1.0% short with every lever stacked. So the merge is real, sized, and insufficient: it is not
built, because a new emit path on the submit geometry is exactly the change that wedges a board, and it
would be committed to move a column that no row needs on its own.

**What that permits, exactly.** 127 submits/step (`decode_submits` 1016 / 8 tokens in the certified
harness; the report's `expect_submits_per_step: 259` is a stale default, not a measurement). 0.494 GB at
31.3 GB/s = 15.78 ms + 127 x 21 us = 2.67 ms = **18.45 ms against 18.70 measured** (1.3%). The only legal
merges chain calls that are already independent under the same activation, and each removes one 21 us:

| row | merge | submits removed | ms/token | gap | after |
| --- | --- | --: | --: | --: | --: |
| `qwen2-05b` | head 6 tiles -> 1, `down` 4096+768 -> one chain | 29 | **0.61** | 1.03 | 47.8 vs 48.78 |
| `tinyllama` | `down` 4096+1536 -> one chain, head 2 -> 1 | 23 | **0.48** | 1.20 | 26.5 vs 27.04 |
| `qwen3-06b` | head 6 tiles -> 1 (`down` k=3072 needs no split) | 5 | **0.105** | 0.96 | 39.4 vs 40.48 |

So the merge class is real but bounded at 0.61 ms, which is 59% of the largest gap and 9-59% of the
others. It cannot flip a row alone, and the chain that would carry it is measured: two 1152-wide tiles as
one submit read 87.1 us against 107.6 for two calls, i.e. **within 1.4% of a genuinely single 2304-wide
call** (85.9 us). Not wired, because it changes the submit route for twelve certified rows to buy a column
that no row needs on its own.

**The fused activation pack saves ~0.15-0.20 ms/token at m=1, not 0.55: it merges work, it does not
remove it.** The pack's whole point is to stop materialising the fp32 activation between the
dequantise and the down projection's quantise, so its value is the *traffic and the call* it removes,
not the silu or the quantise, which still run. At m=1 that traffic is small:

| row | half | current traffic/layer | pack | saved | at 30.8 GB/s |
| --- | --: | --: | --: | --: | --: |
| `qwen3-06b` | 3072 | 96 KB | 27 KB | 69 KB | 2.3 us/layer = **0.064 ms/token** |
| `qwen2-05b` | 4864 | 152 KB | 43 KB | 109 KB | 3.6 us/layer = **0.102 ms/token** |
| `tinyllama` | 5632 | 176 KB | 50 KB | 126 KB | 4.2 us/layer = **0.118 ms/token** |

plus one call per layer (~3 us x 28 = 0.08), i.e. **0.15-0.20 ms/token**.

**And measured against the real two-step path, the fused kernel is 1.00x.** `bench_pack_vec.py` builds
both from source at Gemma4's wide geometry (128 x 12288, two buffers): the two-step path is the emitted
dequantise (`contract(off)`, both multiplies) followed by the captured `E_524288_3`, and the fused kernel
is the same arithmetic in one function with the contraction switched between the two halves. It is
**bitwise exact - 0 of 1,572,864 outputs differ** - and **8.45 against 8.46 ms serial, ratio 1.00x**.
The 6.3 MB fp32 round-trip the pack removes is a few percent of an arithmetic-bound kernel, and clang
keeps it in cache across the two calls anyway. So the 24 ms "priced" for Gemma4 is replaced by ~0-2.5 ms:
the fusion is correct but does not pay at any m on this board. It is not wired in, because adding a
generated-code path for nothing is risk without a number. The 3.3x the reference gets
from `rockchip_int8_swiglu_pack` (1.10 against our 3.64 ms/call) is a **prefill** result: there the
intermediates are 128 rows deep and the round-trip is 128x larger. On this board it is a prefill lever
for the SiLU rows, not a decode one.

That also retires the arithmetic that made the row look reachable: pack 0.15-0.20 + rope/mask ~0.30 +
residual adds ~0.20 is **~0.65-0.70 ms** against gaps of 0.96 (qwen3-06b), 1.03 (qwen2-05b) and 1.20
(tinyllama). None of the three closes a row, alone or together.

For a *prefill* build the seams already exist, so it stays mechanical rather than a design:

- `params[9]` is a **skip-quantise** word: `if ((int)params[9] == 0) { ...quantize... }` in the fused C
  body, today driven by `PAYLOAD_REUSE` (`npu_linear.py:991-1000`).
- `raw_out=True` stops a plan after the int32 planes, and `buffer_slot=n` gives a plan its own plane
  buffer so gate and up both stay readable.
- `_payload_buffer(dev, m, stride)` is the pooled payload (64-aligned scale header, then codes).
- `_FUSED_PLANS` is keyed on geometry plus `raw_out`/`buffer_slot`/`residual`, so a new route gets its
  own plan without touching existing ones.
- The activation transcriptions are already bitwise: `gelu_native.py` (`gl_exp2`/`gl_row`) and
  `swiglu_native.py` (`sw2_row`).

**The excursion check is now applied to every trailing decode row, and it rescues none of them.**
The two rows that flipped (Qwen2.5-1.5B, Qwen3-VL-2B) were invalid for a specific reason - one 82.4 ms
and one 113.1 ms step in a 63-interval mean. The three rows still behind have no such step, in their
own certified artefacts:

| row | artefact | tps per trial | step median | step max | steps >1.15x | band |
| --- | --- | --- | --: | --: | --: | --- |
| `qwen3-06b` | `cool-qwen3-06b` | 39.021 / 38.974 / 38.97 | 25.60 | 26.2-28.0 | 0 | 73.9-75.8 |
| `qwen2-05b` | `pinned-qwen2-05b` | 46.157 / 46.187 / 46.484 | 21.53 | 24.7 | 0 | 66.5-68.4 |
| `tinyllama` | `pinned-tinyllama` | 26.208 / 26.195 / 26.058 | 38.15 | 49.0 (1 step) | 1 | 76.7-79.5 |

So their deficits are code, not measurement: 0.96, 1.03 and 1.18 ms/token at spreads of 0.1-0.5%.
Re-running them would reproduce these numbers, and the two rows that did flip were the only two with
that defect. This is what makes the remaining gaps different in kind from the two that closed.

**Decode attention is at its per-query floor, not 3x off prefill.** `probe_attn_marginal.py` runs the
real kernel with no model load at TOK = 1/2/4/8 on Qwen3-0.6B's geometry (16/8/128, cap 512):

| TOK | ms/call | marginal cost per extra query |
| --: | --: | --: |
| 1 | 3.391 | - |
| 2 | 3.441 | 50 us |
| 4 | 3.578 | 69 us |
| 8 | 3.838 | 65 us |

The four-way split does engage at this geometry: serial reads 3.609 ms against 3.348 split, a 4x
kernel speedup under the same ~3.33 ms of Python.

**And the QK dependency chain is not the limit.** `attn_headgroup` walks each key's dot with ONE F4
accumulator (a 32-deep chain), while the PV loop below already keeps four. Unrolling over keys - two
independent dots in flight, each keeping its own ascending-d order, so the result must be bitwise -
measures (`bench_attn_unroll.py`, (16,8,128), cap 512, pos 200, 30 reps, ABBA):

| keys in flight | bitwise | per layer current -> unrolled | ratio |
| --: | :--: | --- | --: |
| 2 | yes, 0 differ | 78.2 -> 71.5 us | 1.09x |
| 2 (repeat) | yes | 72.0 -> 71.5 us | 1.01x |
| 3 | yes | 79.0 -> 72.3 us | 1.09x |
| 4 | yes | 71.5 -> 73.4 us | 0.98x |

So it is bitwise but worth 1.01-1.09x, i.e. 0.01-0.19 ms/token over 28 layers - not a lever. The
kernel runs at ~71.5 us for 4 heads x 201 keys x 64 F4 ops, i.e. **~3.1 cycles per float4 op**, which
is what two fp16 loads plus a convert per FMA costs: it is load-bound, not chain-bound. Going faster
needs a different cache format, and that is now measured: `bench_attn_fp32kv.py` rewrites every K/V
read from `__fp16`+convert to a plain float4 load and, on identical stored values, is **bitwise
identical (0 of 2048 lanes differ) and 1.15x faster** - 72.0 -> 62.9 us/layer, i.e. **0.257 ms/token**
over 28 layers - at the cost of doubling the cache (402 -> 804 KB/layer). The first run of that bench
read 1.21x with 1536/2048 lanes wrong; the cause was the bench's own regex (three of the four loads
have several spaces before `, F4)`, so only one was rewritten) and the assert meant to catch it
checked `__fp16` while the survivors use the `H4` typedef. Both are fixed.

That makes the union of every remaining lever **0.472 (rope 0.363 + norms 0.109) + 0.257 (fp32 KV) =
0.729 ms** against the 0.960 gap - **0.23 ms short (0.9%)**, and only if all of it lands. The pack's
0.170 is excluded on purpose: it is measured at **1.00x** (see above), so counting it would inflate the
plan by a fifth. And the fp32 cache is a *numerics* change (K/V stop being rounded to fp16 on store), so
it cannot be gated by bitwise equality: it needs a PPL screen of the kind the DSOCR path used before it
may touch a row.

**No realistic attention speedup flips `qwen3-06b`; hiding it would.** From the measured 3.1 cycles per
float4 op (load + widen + fma) and the step's 1.807 ms of attention inside a 25.66 ms token:

| attention | step ms | rate | vs 40.48 |
| --- | --: | --: | --- |
| as shipped (1.0x) | 25.66 | 38.97 | -3.7% |
| 1.15x (fp32 load path) | 25.42 | 39.33 | -2.8% |
| **1.50x** (hoist K/V across the head group - see below) | 25.06 | **39.91** | -1.4% |
| 2.00x | 24.76 | 40.39 | **-0.2%, still short** |
| attention removed entirely | 23.85 | 41.92 | flips |

So even a 2x kernel leaves the row 0.06 ms short.

**Retracted: "overlap" is not available.** The step's submit is `struct Submit {{..., fence = -1}}`
(`npu_linear.py:791`) - a blocking ioctl - and the C body reads the result immediately (`sync_from`),
so the CPU cannot pass a submit until the NPU has finished. Attention sits between two *dependent*
submits (qkv -> attention -> o_proj), so there is no window to hide it in, and the reference is in the
same position (its submits are blocking with `fence_fd=-1` too). The 21.1 ms of device time is a serial
chain, not idle capacity. That removes the last structural option I had identified, and with it the
claim that these rows are closable by anything left in this tree.

What would be needed is a different dependency structure - e.g. a two-batch pipeline where layer i's
attention runs while layer i-1's FFN is on the device - which is a redesign of the forward, not a
kernel or a flag.

**And the hoisting kernel is built, bitwise, and worth 1.13x - not 1.50x.** Swapping the two inner
loops of `attn_headgroup` so the K row is loaded and widened once per key instead of once per query
head (`bench_attn_hoist.py`, (16,8,128), cap 512, pos 200, 30 reps, ABBA) is **bitwise identical (0 of
2048 lanes differ) and 71.7 -> 63.4 us per layer = 1.13x**. In model that is attention 1.807 -> 1.598 ms
and the step 25.66 -> 25.45 ms = **39.29 tok/s**, still 1.19 short of 40.48.

So the attention path is closed by measurement, from both directions: the load-path change gives 1.15x
(fp32 cache, standalone) and the structural hoist gives 1.13x (bitwise), while the row needs more than
2x. The prediction of 1.50x assumed the load and widen were two thirds of the cost; they are nearer a
third, because the compiler was already keeping the shared row in cache across the head loop.

The earlier >=1.5x kernel candidate, for the record: `attn_headgroup` runs
`for j { kj = k + ...; for t in nh { dot(q_t, kj) } }`, and the inner loop re-reads the same K row for
every query head in the group even though those heads share a KV head (`nh = H_/KVH_ = 2` here). Hoisting
the K/V load and the widen out of the `t` loop halves the loads and leaves every head's ascending-`d`
sum untouched, so it is bitwise by construction. Predicted 1.50x, which the table above shows is not
enough on its own.

**Wired and measured in model: 39.52 tok/s decode (from 38.97) and 165.8 ms prefill (from 196.9) - and
that prefill number is not explained.** `KV_FP32=True`, 3+3, band 67.5-69.3 C, zero drift, 259
submits/step:

| | prefill ms | decode tok/s | device ms/token |
| --- | --: | --: | --: |
| fp16 cache (certified row) | 196.9 | 38.97 | 21.1 |
| fp32 cache | **165.8** | **39.52** | **21.0** |

**Retracted: the gain was a broken kernel, and the PPL gate caught it.** The same fp16/fp32 pair that
timed 1.45x measures **PPL 129,287,964 against a 7.9798 baseline** (ratio 1.6e7, limit 1.005) on
Qwen3-0.6B with `KV_FP32=True`. So the "1.45x faster attention" was a kernel reading the wrong data:
the speed was real, the output was not. The 3+3 that read 165.8 ms / 39.52 tok/s was produced by a
model with no valid output and must not be certified - and this is the first time in the session that a
lever looked good on *both* the bench and the wall clock and still failed.

`KV_FP32` therefore ships off, the row is unchanged (196.9 / 38.97), and the fp32 path is **open but
broken**: the transform rewrites every `H4`+widen read to a float load, which is correct only if every
such read is on the cache. The likely defect is that `attn.c` also uses `H4` loads for something that
is still fp16, or that the store path does not fill a float cache the way the read expects -
`_update_cache` casts `stack(k, v)` into the cache dtype, so the read and the write have to be checked
against each other before this is retried.

**Defect found, fixed, and gated - the lever then loses on decode.** The bug was that `_source` rewrote
the *reads* but not the **declarations**: the kernel still said `const __fp16 *k`, so `(kj + d)` advanced
two bytes per element while the load read a 16-byte `F4` - half-stride garbage. `bench_attn_fp32kv.py`
had replaced those declarations; `attn_native._source` had not. With the four declaration replacements
added, on one chunk of the same stream:

| arm | PPL | ratio |
| --- | --: | --: |
| fp16 (baseline) | 7.9798 | 1.000 |
| fp32, declarations fixed | **7.6101** | 0.954 (within the 1.005 limit) |

So the fp32 cache is *correct and slightly more accurate*. Its cost, 3+3 on qwen3-06b, band 69.3-71.2 C,
zero drift:

| | prefill ms | decode tok/s |
| --- | --: | --: |
| fp16 (certified row) | 196.9 | 38.97 |
| fp32 | **166.5 (-15.4%)** | **36.81 (-5.5%)** |

The cache is twice the bytes and decode re-reads it every token, so the widening saved on the reads is
outweighed by the traffic.

**The model-supported hand-off is built - and its gate does not exist for gemma4.** `_init_state` runs
outside the `@function` capture (`model.py:685`, capture at 688), so reassigning `self.cache_kv` there is
legitimate; the code now casts the fp32 prefill cache to fp16 on the first T==1 call, behind `KV_FP32`.
That is the version that would collect the 1.45x prefill gain without the 5.5% decode loss.

It cannot be gated on the row it targets: gemma4's forward returns a **single element** even with
`LOGITS_ALL=True` (`ppl_gate.py`: "cannot reshape array of size 1 into (128, newaxis)"), so Gemma4 has a
head path that ignores the hook - the same gap the plain `Transformer`s had, now for the one model whose
gap is prefill-bound. `ppl_gate.py` works on Qwen3-0.6B (7.9798) and Qwen2-0.5B (7.646) but not here.

**The logits path is added and works - the token stream is the remaining gap.** `gemma4.py:220` now
returns `self.output(self.output_norm(x))` when `LOGITS_ALL`, so the forward gives (1,T,vocab) and
`ppl_gate.py` scores 128 tokens instead of failing on a size-1 array. (`ppl_gate` also has to set
`LOGITS_OUT`, since `_sample_logits` would otherwise argmax the tensor it is handed.)

But the reading is **PPL 3,061,230**, because Gemma4 has no `tokenizer.ggml.pre`, so
`ppl_gate.py` falls back to synthetic ids `[1] + [(i*37+11)%1000+2 ...]` - random tokens for that
vocabulary. A perplexity on random tokens is not a gate. So the prerequisite for the hand-off is now
**a real token stream for Gemma4**, not a logits path.

**Implemented for Gemma4 and gated: it fails, at PPL ratio 1.0717.** `gemma4.py:110` now takes
`dtypes.float` under `KV_FP32` and `:136` casts the store to the cache's own dtype, so the arms provably
differ - the gate went from a vacuous 1.000000 to **1856.99 against 1732.74, ratio 1.0717, limit 1.005,
FAIL**. So with a genuinely fp32 cache Gemma4's perplexity is 7.2% *worse*, i.e. the fp32 read path is
not numerically equivalent to the fp16 one for this decoder.

Flag back off; the store-dtype fix stays (it is correct regardless). The hand-off is now a measured
negative rather than an untested claim: it would have to be debugged before it could be considered, and
its ceiling is 29 ms of a 73.9 ms gap.

**Why the arms were identical: `KV_FP32` never applied to Gemma4.** `gemma4.py:110` allocates its own
`cache_kv` - Gemma4 never runs `TransformerBlock._init_state`, where the flag lives - and
`gemma4.py:136` casts the store to `dtypes.half` unconditionally. So both arms ran an fp16 cache, the
identical PPL was *correct evidence of an inert flag*, and the hand-off was never implemented for this
model at all.

The lever as built covers `TransformerBlock` models only, and there it was measured on qwen3-06b:
prefill 196.9 -> 166.5 ms (-15.4%), decode 38.97 -> 36.81 (-5.5%). For gemma4 it would need its own
allocation plus an uncast store, and its ceiling there is 29 ms of a 73.9 ms gap.

**The ratio gate runs and passes - too cleanly to trust.** With `KV_FP32=True` the PPL is
**identical to the fp16 baseline to seven decimals** (ratio 1.000000 against 1732.7358, limit 1.005).
Rounding K/V to fp16 versus keeping fp32 cannot leave a perplexity bit-identical, so in this path the
fp32 arm is not changing the prefill computation at all - most likely the graph is not reaching
`attn_native` for gemma4's shared-K/V blocks, so both arms run the same code. The pass is therefore
vacuous and `KV_FP32` ships **off**.

What would make it a real gate: confirm that the fp32 arm takes a different kernel path (count
`rockchip_attn` calls and the cache dtype at run time), then require the PPL to move by a plausible
amount rather than not at all. Until then the hand-off is untested, not validated.

**And `LOGITS_ALL` itself is correct - eliminated by direct comparison.** Feeding the same 8 tokens, the
full-sequence path's last row and a single-token forward at that position are **identical**
(max|diff| 0.000e+00, same top-5 [4996, 2686, 101, 107, 908]). So the model side of the gate is clean:
the earlier impossible numbers come from my scoring loop, not from Gemma4's decoder. The top-5 is the
clue - the argmax at the last position is that position's own token, which is an alignment signature.

Remaining: fix the shift/loop in `ppl_gate` (the model predicts position t's token, not t+1, at least in
this passage), then the ratio gate works and `KV_FP32` can be gated - for 29 ms of a 73.9 ms gap.

**The gate's real defect: the file's `scores` are placeholders, so a Viterbi over them is arbitrary.**
`tokenizer.ggml.scores` has **exactly one distinct value (-1000.0)** across all 262,144 tokens, while
`tokenizer.ggml.merges` carries **514,906** real merge rules (the first are runs of newlines and spaces,
i.e. a trained table). So this vocabulary is **merge-based**, and the canonical segmentation has to come
from applying those merges in rank order - not from a unigram Viterbi, which with constant scores breaks
ties by loop order and emits valid-but-non-canonical pieces. That is why the model reads 33% top-1 yet
an impossible NLL: the targets are pieces it would not have chosen.

So the remaining work on the gate is a merge-based encoder over the 514,906 rules (start from the
vocab's base characters, repeatedly apply the lowest-rank adjacent pair), not another alignment fix.
With that, `KV_FP32` could be gated - for a 29 ms lever on a row that needs 73.9.

Progress on the gate, and its limit: a Viterbi SentencePiece encoder over the vocab's own scores, plus
the **final logit softcap** that the `LOGITS_ALL` path was skipping, moved Gemma4 from 3,061,230 to
**5,804** - both fixes are correct and committed - but 5,804 is still two orders above the 10-30
expected, so the residual error is in the segmentation (unknowns for punctuation), not in the logits.
Gemma4 therefore still has no usable PPL baseline, `KV_FP32` stays off, and the fp32 hand-off remains
ungated. Its value if it ever lands is 29 ms of a 73.9 ms gap.

**The nh==4 branch is wired for gemma4 and its in-model gain is inside the band.** `attn_headgroup` now
has an `nh == 4` arm (four accumulators, one K load per key), parity `edecb43dfe32c17bc5f2c4782ba8642b`
unchanged. 3+3: 558.7/558.2/557.4 ms TTFT and **11.332/11.379/11.375** tok/s at 72.1-74.8 C, zero drift,
against 553.0 / 11.31 before - decode **+0.5%**, prefill **+1% worse**, both inside the band.

So the artefact is **not** swapped: the row is blocked on prefill, and this run reads that column worse
for a decode gain the band cannot resolve. The kernel stays (it is bitwise and 1.23x on its class in
the bench) and the decode gain will be collected by whichever later run fixes prefill.

**Measured, not projected: the generalised hoist is bitwise on all three geometries and still cannot
close a row.** `bench_attn_hoist_nh.py` builds the reference from `git show b3cd3d78d:attn.c` and a
generated unroll per nh, at TOK=1:

| geometry | nh | bitwise | per layer | ratio |
| --- | --: | :--: | --- | --: |
| (16,4,256) gemma4-e2b | 4 | yes, 0 differ | 0.12 -> 0.10 ms | **1.23x** |
| (14,2,64) qwen2-05b | 7 | yes, 0 differ | 0.04 -> 0.04 ms | **1.00x** |
| (32,4,64) tinyllama | 8 | yes, 0 differ | 0.07 -> 0.07 ms | 1.07x |

qwen2-05b gains **nothing** (its attention is already too small for the shared load to matter),
tinyllama 7% (0.1 ms of a 1.18 ms deficit), and gemma4 1.23x - 0.5 ms/token, enough to move its
*decode* column past 11.37 but on the wrong axis, since that row is blocked on prefill.

**Generalising the hoist to nh > 2 is bounded at 4-7% of the deficits it would target, so it is not
worth its wiring.** The nh==2 path bought 1.13x on the attention class; applied to each row that still
takes the unhoisted loop:

| row | attention/step | gain at 1.13x | new rate | target | share of deficit |
| --- | --: | --: | --: | --: | --: |
| `tinyllama` | 1.230 ms | 0.142 | 26.30 | 27.04 | **4%** |
| `qwen2-05b` | 0.625 ms | 0.072 | 46.60 | 48.78 | **7%** |
| `gemma4-e2b` | 4.518 ms | 0.520 | 11.44 | 11.37 | would clear it, but that row is blocked on **prefill** |

So the generalised kernel - a generated unroll per nh, three benches, three parity gates and three
cool-start runs - cannot close a row. Recorded instead of built, with the numbers.

**The hoist also applies to qwen3-vl-2b (its ratio is 2 as well), and it improves both columns.**
Launch at 54.5 C, 3+3: 321.4/326.7/321.4 ms TTFT and 16.157/16.167/16.159 tok/s at 71.2-73.0 C, zero
drift. Against the previous artefact (333.9 / 16.13) that is **-3.7% prefill and +0.2% decode**, at a
slightly hotter band - so the row is now -11.2% ahead on prefill and **+0.5% on decode**, firmer than
the +0.3% that was recorded as parity-in-band.

Note for the remaining rows: the hoist is gated on `nh == 2` and only qwen3-06b (16/8) and qwen3-vl-2b
(16/8) qualify. tinyllama is 32/4, qwen2-05b 14/2 and gemma4 16/4, so re-certifying those would measure
an unchanged kernel.

**The K/V hoist is wired and it moves the decode column, which the tiling could not.** `attn_headgroup`
now loads and widens the shared K row once per key for the two query heads that share a KV head
(`nh == 2`, with the original loop kept for other geometries). Parity: `cb30e91817239109...` unchanged.
3+3: 180.0/180.3/179.8 ms TTFT, decode **39.21/39.259/39.296** tok/s at 68.4-70.2 C, zero drift.

That is **+0.6% decode** (39.01 -> 39.26) against the bench's prediction of 1.13x on the 1.807 ms
attention class, and it is the first change this session to improve a decode column. The row is still
3.0% short of 40.48.

**qwen3-06b under the same cool start: band ~0.4%, decode deficit 3.7% intact.** Launch at 54.5 C,
3+3: 179.1/179.7/179.4 ms TTFT and 39.01/38.981/39.059 tok/s at 68.4-70.2 C, zero drift. Against the
previous artefact that is -1.3% prefill and +0.4% decode, so prefill is now -2.9% ahead of oNPU's 184.83
and the decode deficit against 40.48 stays at 3.7%. With qwen2-05b's 0.5%, the band coefficient for both
decode-trailing rows is under 1% - the deficits are not thermal.

**qwen2-05b under a pre-declared cool start: the deficit is not thermal.** Waited for the board to
reach **54.5 C** before launch; 3+3 reads 135.0/135.1/134.9 ms TTFT and 46.243/46.438/46.498 tok/s,
trials at 67.5-68.4 C (the same band as the row it replaces, so like-for-like), zero drift. Against the
previous artefact that is -0.8% prefill and +0.5% decode: the whole thermal contribution is ~0.5%, and
the -4.8% against oNPU's 48.78 survives a cool start.

The file does carry everything a tokenizer needs except the regex: 262,144 tokens,
`tokenizer.ggml.model = gemma4`, scores and merges, and `add_space_prefix`. A greedy longest-match
SentencePiece over those ids (`ppl_gate.spm_encode`, no scores, no byte fallback) reads **PPL 15,785** -
real ids, but still ~1,000x too high for Gemma4 on English (expected 10-30), because unknown pieces
become id 0. So it is deterministic and uses the real vocabulary, but it is not a baseline either.

Supplying a borrowed preset does **not** fix it either: `ppl_gate.py` now retries with
`kv["tokenizer.ggml.pre"] = "llama3"` when the key is missing, and Gemma4's PPL is bit-identical to the
synthetic run (3,061,230), so `SimpleTokenizer.from_gguf_kv`/`encode` rejects that vocabulary under a
GPT-2-family preset. Gemma4's vocab is SentencePiece-style; the tree's tokenizer has presets for
llama3/llama-bpe/qwen2/gpt-4o/tekken/glm4/olmo/joyai/bailingmoe2 and none of them is Gemma's. A real
gate therefore needs either a SentencePiece preset or `tokenizer.ggml.pre` from the file's metadata
(the GGUF is a re-export that dropped it).

`KV_FP32` ships off and the hand-off is untested.

**The earlier objection stands for the harness-hook version:** The
cache is allocated once per block and persists across both phases (`model.py:835`, allocated under
`if not hasattr(self, "cache_kv")`), and the forward deliberately never reassigns it - line 785 says
"we don't want to change self.cache_kv, the function API doesn't support this well". So a per-phase
dtype needs either a mid-run reassignment the captured graph does not support, or a harness-side cast
between the prefill and the decode loop. The second is easy and would measure ~524 ms on gemma4 from
the measured 1.45x attention class, but it would make the published row a property of the *harness*
rather than of the model: two different caches with two different precisions inside one "128/64" cell,
chosen by a hook in the bench. That is not a like-for-like comparison against oNPU's single-cache row,
and it would be the first number in this table whose gain came from the measurement path rather than
from the code path. Net negative for every row that trails on decode, and for gemma4 it would
trade a ~29 ms prefill gain for a ~5% decode loss. Flag ships **off**; the row is unchanged.

**The first hypothesis was falsified, and here is the record.** `H4` appears ten times in `attn.c` and every one is
`kj` or `vj` - the cache - so the source transform is rewriting exactly the reads it should, and
`_update_cache` stores `v.cast(c.dtype)` (model.py:165), which is right for a float cache. So neither
"an H4 read that is not the cache" nor "the store writes the wrong dtype" is the bug.

What is left, in the order I would check it:
1. `attention()` passes `kv.dtype is dtypes.float` into `_program`, while the *placeholder* dtype is
   chosen inside `_build` from the same flag - if those two ever disagree the buffer is interpreted as
   the wrong type, which produces exactly this (fast, garbage).
2. `q` in the kernel is fp32 and the cache becomes fp32, so a wrong 16-byte read offset would land on
   neighbouring lanes rather than fault.
3. The `sc[MAXG][CAP]` float4 accesses in `attn_headgroup8` are unchanged, but its `kj` loads are the
   rewritten ones - the Q=8 path is the one the *prefill* PPL exercises.

A cheap discriminator: run `ppl_gate.py --max-tokens 200` (one chunk, no cross-chunk cache) with the
flag on. If that already reads garbage, the defect is in the read transform or the placeholder dtype;
if it reads near 7.98, the defect is in the chunked cache write.

The earlier note follows for the record, now known to describe a broken arm. `prefill_sites.py` on the same model and
geometry, one prefill each, same 460 calls both arms:

| arm | `rockchip_attn_128_512` | ms/call | wall |
| --- | --: | --: | --: |
| fp16 cache | 54.24 ms | 1.94 | 180.6 |
| fp32 cache | **37.45 ms** | 1.34 | 164.6 |

28 calls in both arms, so nothing fell back - the kernel runs and is **1.45x faster**, and the wall
delta (16.0 ms) is entirely explained by the attention delta (16.8 ms). The bench's 1.15x was a decode
measurement at TOK=1; at TOK=128 the widening convert is paid per (query x key) instead of per query,
which is why prefill benefits more.

So the row's numbers are real: decode 39.52 (+1.4%), prefill 165.8 (-15.8%). What keeps the flag off is
that (a) 39.52 is still under 40.48, so no row flips, and (b) K/V no longer round to fp16 on store,
which is a numerics change that needs the PPL pair - measured, unexplained is resolved, but ungated. Taking the
*measured* in-model attention time per step and the standalone bench's own 1.15x:

| row | step ms | attention ms | fp32 gain | new rate | target | still short |
| --- | --: | --: | --: | --: | --: | --: |
| `qwen3-06b` | 25.66 | 1.807 | 0.236 | 39.33 | 40.48 | 1.15 tok/s |
| `qwen2-05b` | 21.53 | 0.625 | 0.082 | 46.62 | 48.78 | 2.16 |
| `tinyllama` | 38.16 | 1.230 | 0.160 | 26.32 | 27.04 | 0.72 |

So the last measured-positive lever is worth 13-26% of what each row needs. For scale, **removing
attention entirely** would give 41.92 tok/s on `qwen3-06b` (flips) and 27.08 on `tinyllama` (flips) but
still only 47.84 on `qwen2-05b` (does not). The three rows therefore need either a drastic attention
rewrite or a device-side reduction in bytes per token - not a 15% faster load path. This also means
the PPL harness, though now working, has no numeric lever left to gate on these rows.

**And the two K tiles' weight scales genuinely differ - measured, and it explains the retired split's
parity failure.** `pack_weight_int8` of `(896, 4096)`, `(896, 768)` and the full `(896, 4864)`:

| pair | equal | median relative difference |
| --- | --- | --- |
| tile A vs tile B | **no** | max abs 8.64e-04 |
| tile A vs full | no | **0.000e+00** |
| tile B vs full | no | **1.232e-01** |

So tile A carries the full-row scale (the max over the first 4096 columns dominates) while tile B needs a
scale 12% smaller, and the shared-scale split - one quantisation over the full depth - cannot represent
that. That is the mechanism behind "cannot ship bitwise - the weight layout" in `k-split-gate.md`, and it
confirms the merge must use the concatenated `w_scale[n + off + j]` form rather than one scale for both
planes.

**The K-wall merge needs no new parameter slots - it is ~40 lines at three sites, not a new kernel
path.** The earlier handoff over-stated this. Checked against the emitter:

- **activation scales need no new indexing.** `planes_serial` already reads `scales[g*m + row]` for the
  multi-region case (`npu_linear.py:721`), so a 2m array of `[a0 x m, a1 x m]` covers both K tiles with
  the existing expression.
- **weight scales need no second pointer.** The dequantise indexes one pointer by absolute column,
  `w_scale[{wcol + offset} + j]` (`:722`). Concatenating the two tiles' `pack_weight_int8` scale vectors
  (`:1513-1514`) makes the second tile `w_scale[n + offset + j]`, so `params[2]` still holds one pointer.
- **the payload needs no new sizing rule.** `_payload_buffer(dev, m, stride)` keys its pool on stride
  (`:1102`), so a 4864-stride window holding both slices is simply a new pool entry.

So what remains genuinely new is only: a `k_accum` dequantise branch emitting
`dst[j] = (float)src0[j]*a0*w[off + j] + (float)src1[j]*a1*w[n + off + j]` under the existing
`#pragma clang fp contract(off)`; a quantise that fills two windows with `qz_row` at two offsets and two
scales; and `srcs` from two sources of different k, which `int8_task_plan_multi` already accepts. Three
sites, roughly 40 lines, and bitwise against `p0 + p1` because the two products keep their own roundings
and the add is in the same order.

**`qwen3-06b` is 0.006 ms out of reach in the best case, so its gate cannot be met by the levers that
exist.** Arithmetic, not judgement:

| stack | saves | step | tok/s | vs 40.48 |
| --- | --: | --: | --: | --: |
| row (fp32 body) | - | 25.471 | 39.26 | -3.0% |
| fp16 measured + 5-tile head chain | 0.493 | 24.979 | 40.03 | -1.10% |
| fp16 best-case (0.638) + 5-tile head | 0.741 | 24.730 | 40.44 | -0.11% |
| fp16 best-case + 6-tile head (tail chained too) | 0.761 | 24.710 | 40.47 | **-0.03%** |

The row needs 0.768 ms. The largest stack this tree can express is 0.761 - the fp16 arm would have to
deliver its full pooled-bench 0.638 (it measures 0.39) *and* every one of the head's six 24384-wide
groups would have to chain (worth 0.123 at 20.5 us/submit). That lands 0.006 ms short of the target, so
no amount of work on this row reaches 40.48 - the head chain is not worth building for it, and the 0.24
ms shortfall would only move the estimate from -1.10% to -0.03%.

`qwen2-05b` needs 1.033 ms and its measured stack is 0.665 - K merge at the high bound 0.49, head chain
0.105, and a 1.15x attention worth 0.07 (its `nh=7, dim=64` geometry is outside the fp16 arm, and the
generalised hoist measured **1.00x** there). It would only close if attention became *free*: 0.49 + 0.105
+ 0.54 = 1.135 > 1.033. `tinyllama` needs 1.084 against ~0.45 of merge at the same 91%-of-DDR device.
So `qwen2-05b` is not unreachable in the same sense as `qwen3-06b`: it is 64% reachable and the
remainder sits entirely in an attention class where this tree has measured no lever above 1.15x.

`gemma4-e2b` remains device-bound at its recipe ceiling. Twelve of twelve is therefore not reachable by
the measured levers, but the correct statement for the two decode rows is "the reachable stack is 55-64%
of the gap", not "no lever exists".

**The pool is not an overhead - it is worth 3.48 ms, and its residual cost is ~0.03 ms.** With
`SPLIT_DECODE=False` and `FP16_ATTN` held off (the row's shipped state), same certified argv and band
(66.5-68.4 C, zero drift), qwen3-06b decodes at 34.57/34.54/34.33 = **34.54 tok/s**, i.e. 28.95 ms
against the pooled row's 25.47. So the pool buys 3.48 ms. Against the bench's own pair (196.9 -> 50.2 us
per layer, where a perfect 4-way split is 196.9/4 = 49.2) the residual per-call pool cost is
`28 x 0.99 us = 0.03 ms`. Keeping the pool resident across the 28 layer calls therefore has nothing to
recover: the 0.95 ms "non-arithmetic" figure came from dividing a measured saving by `(1 - 1/1.83)` on a
class that also contains work the fp16 arm does not touch, and is not a dispatch cost.

**Toggling `FP16_ATTN` in process measures nothing: the decode graph is JIT-captured and bakes the
kernel.** An in-process ABBA (fp32, fp16, fp16, fp32) at a fixed position reads 29.466 against 29.466 ms
of step (mins 29.394 / 29.432), i.e. the arm never changed - `attention()` chooses its program inside
`custom_kernel(fxn=...)`, which is evaluated at capture, so every later forward reuses the first arm's
program. The same aliasing `_FUSED_PLANS` showed one level down. The apparent 46.4 ms on the first arm
was that arm's own capture, and the min of 29.43 shows it settled to the fp32 figure.

Consequence: the only valid instrument for this flag is one fresh process per arm, which is what the
certified pair already is (39.26 fp32 against 39.86 fp16). The 0.24 ms shortfall therefore cannot be
resolved by a cheaper measurement, and it stays open.

**Open, and the only unexplained number left in this row:** the fp16 arm saves 0.39 ms where the pooled
bench pair predicts 0.63 (22.8 us/layer x 28). Both certified runs have 0.5% spreads, so the gap is not
noise; it is the last 0.24 ms between kernel ratio and step delta, and it is 60% of the row's remaining
0.47 ms requirement.

**Where the fp16 arm's missing half went: not the window, not the pool - and the row's remaining
0.47 ms is not arithmetic.** `bench_attn_f16_split.py` runs the 2x2 the single-arm bench could not:
{fp32, fp16} x {RK_SPLIT 0, 1} at the row's own key count (pos 160, 161 keys):

| arm | fp32 us | fp16 us | ratio | 28 layers fp32 | saved |
| --- | --: | --: | --: | --: | --: |
| split=0 (serial) | 196.9 | 110.1 | 1.79x | 5.51 ms | 2.43 ms |
| split=1 (pooled) | 50.2 | 27.4 | **1.83x** | 1.40 ms | 0.64 ms |

- **The window is not the cause.** 196.9 us against 258.6 at 201 keys is 0.76x, which is just the
  work ratio (161/201 = 0.80); the *ratio* between arms is unchanged.
- **The pool is not the cause either.** Serial -> pooled is 3.92x on fp32, essentially the full four
  threads, and the fp16 ratio is 1.83x pooled against 1.79x serial. `SPLIT_DECODE = True` ships, so
  the model does run this kernel four-way at TOK=1.
- So the "50% delivery" was an attribution error, not a mechanism: the 1.807 ms *class* is not all
  arithmetic.

The decomposition follows from the certified pair. A ratio of 1.83x that saves 0.39 ms in the step
implies the arithmetic inside the call is `0.39 / (1 - 1/1.83) = 0.86 ms`, and the other **0.95 ms of
the 1.807 ms call is not arithmetic** (argument staging, pool wake/join, the per-call prologue). Traced
per-call at one op per segment, the call reads 1.72-1.92 ms in *both* arms - within noise of each other,
so the instrument cannot resolve the delta, but it does confirm the class size.

The bound that matters: after the 1.83x, **0.47 ms of attention arithmetic is left, which is exactly
the row's remaining gap.** Making that arithmetic infinitely fast would land `qwen3-06b` at parity with
zero margin, and no kernel change can go further. The only remaining target in the row is the 0.95 ms
of non-arithmetic call cost, which kernel optimisation cannot touch - the same conclusion the deletion
ablation reached for `qwen2-05b` (attention-free still 47.84 against 48.78).

**The fp16 arm, wired in model and gated: +1.5%, not the 2.9% the bare kernel projected.**
`extra/rockchip/kernels/cpu/attn_native.py` now emits an H8 (8-lane) QK and PV body for the `nh==2, dim==128` arm,
gated by `FP16_ATTN` (shipped **False**). Three things had to be true first, and all were checked rather
than assumed:

- **the compiler already enables FP16.** `ClangCompiler` passes `-mcpu=native` (`compiler_cpu.py:11`),
  and the A76's feature set includes it: a test kernel compiled through the model's own renderer
  contains **32** `fmul/fadd v*.8h` instructions. So no build-flag change was needed, and the 0.11x
  scalarisation seen in `bench_attn_f16.py` was an artefact of its own bare `clang -O2`.
- **the arm is engaged at TOK=1**, not just prefill: after a forward, `extra.rockchip.kernels.cpu.attn_native._PROGRAM`
  holds `(32, 512, F16)` *and* `(1, 512, F16)`. A first check read the top-level `attn_native` module
  and saw nothing, because `model.py` imports `extra.rockchip.kernels.cpu.attn_native` - a second module object.
- **the numerics pass their gate**: `ppl_gate` on Qwen3-0.6B reads **7.979760 against 7.9798, ratio
  0.999995** (limit 1.005), on the same 200-token passage, with the arm engaged.

Then the certified 3+3, same argv as the row, band 67.5-69.3 C, zero drift:

| arm | decode tok/s (3 trials) | median | vs oNPU 40.48 |
| --- | --- | --: | --: |
| fp32 body (certified row) | - | 39.26 | -3.0% |
| fp16 (H8) body | 39.84 / 39.86 / 40.04 | **39.86** | **-1.5%** |

So in model the arm is worth 0.39 ms of the 0.77 ms gap, not the 0.738 the kernel-level 1.69x implies -
the same discount the K hoist showed (1.23x isolated -> +0.5% in model), and now the second measurement
of it. Prefill is unchanged (179.9 against 180.0 ms).

Shipped **off**, because 1.5% is not parity and default-on would also move `qwen3-vl-2b`, whose cell has
not been re-gated.

**Stacked, the two decode levers measure 1.69x - still short.** With the nh==2 hoist and fp16 (H8) in the
same loop nest (one K load per key for two heads, 8 lanes per op), serial (16,8,128) TOK=1 reads
**258.6 -> 153.3 us/layer = 1.69x**, max relative difference 3.2e-3. In model that is attention
1.807 -> 1.07 ms and `qwen3-06b` 25.66 -> 24.92 ms = **40.12 tok/s** against 40.48 - 0.9% short.

So the decode question is now closed by measurement from every direction: fp16 alone 1.47x, hoist alone
1.13x, the two combined 1.69x, and the row needs about 2.1x (0.96 ms of the 1.807 ms attention class). No
combination of the levers available in this tree reaches it.

**fp16 (H8) arithmetic is 1.47x, not the >2x the decode rows need.** `bench_attn_f16.py` compiles the
serial (16,8,128) TOK=1 kernel and a variant whose QK dot and PV accumulate in `H8` halves, with
`-march=armv8.2-a+fp16` (without it clang scalarises and the variant is **9.5x slower**, 0.11x - measured):
fp32 258.4 us -> fp16 175.7 us per layer, **1.47x**, max relative difference 3.2e-3 (fp16 arithmetic, so it
cannot be bitwise and would need the PPL gate).

In model that projects attention 1.807 -> 1.23 ms and `qwen3-06b` 25.66 -> 25.08 ms = **39.87 tok/s**
against 40.48. So the one candidate sized to the gap lands 1.5% short of it, and stacking it with the K+V
hoist (a different axis, ~1.3x) is the only remaining combination - still short of a flip.

**The rope + qk-norm kernels are worth 0.08 ms in model, not 0.363.** Ablating `apply_rope` to identity
and timing the decode token in-process, ABBA (`probe_rope_cost.py`, 20 steps per arm, Qwen3-0.6B):
**29.18 ms/token with rope, 29.10 with it stubbed, difference +0.08 ms (0.29%)**, against the site
table's 0.363 for the same two kernels (`E_16_64_2` 0.220 + `E_8_64_2_2` 0.143). So the six-argument
signature change is worth at most 0.08 ms - it cannot close a 0.96 gap, and it would rewrite the q and
k paths of the kernel every model's decode runs through.

That is the last bitwise-safe item, and every one of them is now measured *in model* rather than
projected:

| lever | projected | measured in model |
| --- | --: | --: |
| activation pack | 0.55 | **1.00x, no saving** |
| norm into quantise | 0.17 | **0.002** |
| rope + qk-norm into attention | 0.363 | **0.08** |
| QK chain unroll | - | 1.01-1.09x |

Host-side work in this tree is therefore bounded at **under 0.1 ms/token** against gaps of 0.96-1.20 for
the three trailing decode rows, and the remaining candidates are device-side (bytes per token) or a
different cache format, both of which change numerics and need the PPL harness this tree does not have.

**Norm-into-quantise is implemented, bitwise, and worth nothing: 0.002 ms/token.** The whole chain
exists now - `qz_row_n` applies `(x/denom)*w` inside the quantise, the plan takes the denominator as a
4th input, `NPULinear.__call__(norm=…)` builds it, and `model.py` computes the denominator and skips
`attn_norm`/`ffn_norm` behind `NORM_IN_QUANT` gated to `qwen3-06b` - and it gates clean:

| | decode tok/s | TTFT ms | band | device ms/token |
| --- | --: | --: | --- | --: |
| `cool-qwen3-06b` (control) | 38.974 | 196.9 | 73.9-75.8 C | 21.1 |
| `qwen3-06b-normquant` (enabled) | **38.977** | 193.6 | 67.5-69.3 C | 21.1 |

and `parity_split.py` prints `cb30e91817239109...` in both arms, so the fusion is exactly bitwise. The
0.17 ms it was priced at came from the instrumented site table, where `E_256_4` reads 9 us/call; at
steady state the norm's *apply* moves into the quantise rather than disappearing from the token, and
the reduce still runs to produce the denominator. The flag ships **off** because the row did not move.

So the four trailing rows are not reachable by the fusions plus the cache change, and the remaining
0.23 ms would have to come from the device side (fewer bytes per token), not from host work.

The per-call fixed cost (~3.33 ms) is Python/dispatch that does not exist in-model, and the marginal
cost settles at **64 us/query in-model too** (1.807 ms over 28 layers). The prefill kernel's ~21 us/query
is amortisation - at TOK=128 each K/V key is read once for 128 queries - so there is nothing to recover
by restructuring the decode call. **All four remaining host fusions together are 0.894 ms against a 0.96 gap.** Taking Qwen3-0.6B's own
site table and crediting each item at its theoretical best - every microsecond of the kernel removed
rather than shared - gives:

| item | ms/token |
| --- | --: |
| rope q + k (`E_16_64_2` 0.220 + `E_8_64_2_2` 0.143) | 0.363 |
| norms (`r_512_4`) | 0.109 |
| fused activation pack, including its swiglu kernel | 0.170 |
| **total recoverable** | **0.642** |
| gap to 40.48 tok/s | 0.960 |

**The rope kernel already contains the qk-norm, and it needs four buffers.** Reading
`E_16_64_2`'s body from the decode dump (`qwen3-06b-decode-src/`): it takes six arguments, divides
each head's two 64-lane halves by a per-head float (`val3`, 16 entries - the rmsnorm denominator the
`r_16_32_4` reduce just computed), multiplies by a packed 4-byte factor table (`val4`), and rotates the
pair `(j, j+64)` with a per-position cos/sin table indexed by `pos*128` (`val5`), writing both halves.
So "rope into attention" is really **norm + rope into attention**, and the attention kernel would have
to take the per-head denominators, the packed factor table and the cos/sin table as new inputs, with
the graph skipping `r_16_32_4`/`E_16_64_2` for q and the matching pair for k (whose rotated values are
written straight into the fp16 cache). That is a signature and graph change on the decoder's hot path,
not an in-place tweak, and it is why this item stayed unexecuted rather than landing as a fusion.

The 0.252 formerly listed here for "residual adds" is **not a residual add, and not a Q8 dequant
either** - both of my earlier labels were wrong. Read from the bodies in `qwen3-06b-decode-src/`:

- `r_256_4` sums the squares of one 1024-element row and writes a **single** scalar,
  `sqrt(sum * (1/1024) + 1e-6)` - the rmsnorm denominator.
- `E_256_4` then reads x from one fp32 buffer, that denominator from a second, and a **packed 2-byte
  per-element weight** from a third, and writes `(x / denom) * w[j]`. It *is* the rmsnorm
  application, which makes it the one item here that **can** fold into the fused Linear's quantise:
  the reference does exactly that (`ONPU_NORM_QUANT`), and the arithmetic is reproducible elementwise
  (`(x/denom)*w`, one division then one multiply, no contraction).

Three of these run per layer, so two of them are the block's attn/ffn norms and the third is
unidentified; only the two are fusable against the Linear's quantise, i.e. ~0.17 of the 0.252. That
puts norm-into-quantise at **0.17 ms**, not 0.109, and it is the only fusion with no new kernel
signature - a `norm` flag, the weight address and the denominator in the params block.

That lands the row at 24.77 ms = **40.37 tok/s, 0.27% under the reference and inside its own 0.1-0.5%
noise band** - parity-in-band at best, from a perfect execution of everything identified. The remainder
is attention (1.807 ms), which is at 45% of its FMA-only bound.

One caveat that must be resolved before those fusions are written: kernel *names* in the site table are
structural (element count and arity), not semantic, and the same name covers different ops. The
`qwen3-06b-src` dump is generic/prefill and its `E_256_4` is a masked gather, not a residual add, so
"the three elementwise passes" above is attributed by position and size, not read from source. A decode
source dump for this model is the first step for anyone implementing them.

Kernel work has been ruled out per row, not by assumption.

## Qwen3-0.6B prefill: attention is 35% of the wall at 9% of the peak

`probe_prefill_sites.py`, 128-token prefill, pinned clocks:

| class | ms | calls | speed-of-light |
| --- | --: | --: | --- |
| `rockchip_attn_128_512` | **68.16** | 28 | 0.95 GFLOP -> **13.9 GFLOP/s, 9% of the 153.6 GFLOP/s fp32 peak** |
| `rockchip_linear_128_6144_1024` (gate/up) | 36.46 | 28 | 45 GFLOP -> 1.24 TFLOP/s |
| `rockchip_linear_128_4096_1024` (qkv) | 21.45 | 28 | 0.60 TFLOP/s |
| `rockchip_linear_64_1024_3072` (down) | 18.78 | 28 | 0.60 TFLOP/s |
| `rockchip_swiglu_128_3072` | 13.36 | 28 | |
| `rockchip_linear_128_1024_2048` (attn out) | 12.90 | 28 | |
| `rockchip_linear_1_24384_1024` (lm_head) | 4.88 | 6 | |
| **TOTAL sites** | **193.57** | | |
| outside every site | 5.46 | | |

`attn_native.supported()` accepts any GQA geometry, so this is the same kernel Gemma4 runs at D=256; the
D=64 shape reaches only 9% of the fp32 peak against Gemma4's 33%. At Gemma4's efficiency it would be
18.6 ms, i.e. ~50 ms off the prefill (194.69 -> ~145, ahead of 184.83 by ~21%).

It does **not** flip the row: Qwen3-0.6B is also behind on decode (38.731 vs 40.48), and that side is at the
replay-dispatch floor (~400 calls, 1.2 ms gap). A prefill-only win leaves the row behind on the other phase.

## Gemma4-E2B prefill: the phase split, measured from the fused C body's own counters

`fused_breakdown.py --prefill` on `google_gemma-4-E2B-it-Q8_0.gguf` - 128-token prefill, clocks
pinned, median of 3, after the native tanh-GELU landed (`gemma4-gelunative`). This is the probe's
own wall (it brackets every call); the certified 3+3 row for the same build is 579.0 ms:

| phase | ms | share | nature |
| --- | --: | --: | --- |
| **wall** | **584.9** | 100% | |
| device (`submit.user`) | 273.7 | 46.8% | NPU, 297 submits / 1137 tasks |
| ioctl overhead | 2.1 | 0.4% | host, blocked outside the device |
| **dequantise** | **49.1** | 8.4% | CPU, serial, inside the fused call |
| quantise | 22.7 | 3.9% | CPU, pooled |
| two cache syncs | 28.1 | 4.8% | CPU, 2 `RKNPU_MEM_SYNC` per call |
| **CPU kernels** | **209.5** | 35.8% | outside every fused call |

The 209.5 ms of CPU kernels is attention 93.4 (`rockchip_attn_128_512`), the gated activation 47.9
(the native float4 GELU on the fused layout plus the captured kernel on the two-buffer one), other
elementwise ~48, reductions/norms 16.7. So the three addressable blocks, in order, are attention
(93.4), the dequantise inside the fused call (49.1) and the remaining elementwise (~48).

**What the first pass at the gated activation was worth.** Two captured kernels carry it, and they
are not the same code: `E_128_1536_4` (15 blocks, gate/up halves of one 2*half buffer) measured
**12.49 ns/element** from its own source, while `E_524288_3` (20 blocks, two buffers) measured
**3.67 ns/element** (`bench_gelu_vec.py`, 12 paired runs). The vector transcription is 2.34x on the
slow one and bitwise (0 of 786432 outputs differ); on the fast one it is 0.69x, so only the fused
layout was replaced. In model the CPU-kernel class went 229.4 -> 209.5 ms, the replaced kernel 2.51 -> 1.15 ms/call
(`prefill_sites.py`: 37.70 -> 17.26 ms over the 15 calls), and the certified row 600.4 -> **579.0**
(3+3, 72-76 C, 0.2% spread, zero clock drift, 259 submits/step).
The rest of the elementwise class is mostly `E_32_512_3_4` (18.5 ms, 175 calls) and the lm_head
(`E_32_35_8_8_4_4` 8.3), neither yet rewritten.

Two measurements price the GEMM half, and they point away from it:

1. **Gate/up is already at the device's efficiency**: 128 x 12288 x 1536 x 2 x 55 = 266 GFLOP in
   177.79 ms, i.e. **1.49 TFLOP/s** over the in-model wall (1.97 TFLOP/s bare, host-inclusive 1.49).
2. **Down is not GEMM-bound**: the same class is 111.90 ms over 82 calls = **1.36 ms/call**, while the
   identical submit measured bare (`int8_task_plan` at m=64, n=1536, k=4096, three cores) is **0.491 ms**
   = 1.64 TFLOP/s. So ~0.87 ms of every call is host work (quantise, two `sync_mem` ioctls, dequantise),
   not the matmul.

**The dequantise pool is neutral, measured in process.** `ab_fused_host.py --which dequant`, three
ABBA rounds on this model: off median 926.10 ms, on median 927.68 ms, ratio 1.0017x, on faster in 1 of
3 paired rounds, on-arm spread 0.9%. The earlier "+12.55 ms worse" verdict was two separate processes
compared wall-to-wall, and is withdrawn; the constant still ships off, but the loop is not a target.

Re-tiling down so the K tiles are 2048 deep (m=128, which the recipe allows at k<=2048) was measured
before changing any code: the same MACs run **1.176x** faster (`0.491 -> 0.418 ms`, 1.93 TFLOP/s), which
across 82 calls is ~6 ms of the 606 - 1%. The extra tiles cost more than that in submit fixed cost, so
it is not a lever.

**The per-call host hypothesis is measured and dead.** The `sync_mem` pair was the candidate; timed
directly on this board it is 7.9 us for a 0.25 MB payload and 13.7 us for a 0.5 MB plane (140.6 us for
6 MB, 44.8 GB/s), i.e. ~20 us per down call against the 0.87 ms the subtraction suggested. Batching or
dropping it is worth <=2% of the class.

A valid in-model by-name table (`attr_by_name.py prefill <gemma4> inmodel_by_name_gemma4.json`, now with
`MAX_CALLS_PER_SEG = 1` actually set - without it the tool measured 16 segment groups and attributed
every call in a group to one name, which is what produced the bogus 224 ms 'outside' figure):

| class | ms | calls |
| --- | --: | --: |
| fused Linears | **379.78** | 297 |
| attention | 93.24 | |
| all other kernels | 157.56 | |
| outside `run_linear` | 10.01 | |
| wall | 640.58 | |

The fused counters from the same prefill account for 352.35 ms inside those calls, so the uncounted
host work is **27.4 ms over 297 calls (4% of the wall)** - consistent with the 20 us of syncs plus the
loops. Prefill is therefore 59% fused Linears at the device's efficiency (gate/up 1.49 TFLOP/s), 15%
attention, 25% other kernels; there is no cheap host or batching lever.

**What is left of the Gemma4 gap.** The gap to the reference is 100.0 ms (579.0 vs 479.08), down from
114.8 before the native GELU. Against the current classes:

| class | ms | headroom measured | best case |
| --- | --: | --- | --- |
| fused Linears | 371.57 | device is **1.97 TFLOP/s** on the gate/up shape (the 1.49 was FLOPs over the in-model wall, i.e. host-inclusive); 2048-wide column parts measure **2.28 TFLOP/s**, 1.16x | ~-18 ms (needs a 2-tile split) |
**Byte reduction is unavailable by construction, not by refusal.** The three decode rows are bytes-bound
(27.5-30.1 GB/s = 81-89% of the DDR ceiling) while gemma4's prefill is compute-bound (7.6 GB/s, 22%), so a
smaller weight format would help the decode rows in proportion and cannot help gemma4 at all. But the
device has exactly two weight formats: `grep -n "int4|INT4|4bit|W4A"` over
`tinygrad/runtime/ops_rockchip.py` and `tinygrad/llm/kernels/*.py` returns **nothing**, and the only body
builders are `_matmul_body` (fp16) and `_int8_matmul_body` (INT8). There is no 4-bit task to submit, so no
canary is needed and none was run: the class is closed by the recipe, with the grep as its evidence.

**The second qualified prefill tile width was measured in model and is 21% worse, so the device-tile
class is closed.** `PREFILL_TILE_W = 6144` (two 6144-wide tiles, 2 x 2048 per core - the shape whose bare
GEMM measures 2.25 against 1.94 TFLOP/s) is bitwise in model (`edecb43dfe32c17bc5f2c4782ba8642b`) and
reads **668.5/670.0/669.7 ms** prefill against 553.0, decode unchanged at 11.29, band 73.0-75.8 C, zero
drift. So the bare-shape advantage does not transfer - the extra chain and per-task cost swamp it, as the
earlier 591-vs-595 neutral result hinted and this run confirms at 21%.

Reverted to 12288. That closes the last unopened lever class: the device is at its recipe ceiling, and the
one alternative width is measured worse in model.

**The device is at 1.94 TFLOP/s (32% of 6 TOPS), not 72%, and the better tiling is already neutral in
model.** `probe_our_shape.py`, pinned clocks, the real fused plan, device time from its own submit
counters: m=128 n=12288 k=1536 is **1.94 TFLOP/s at 7.6 GB/s**, half width (n=6144) is **2.25**, and
m=64 n=12288 is 1.84. The "4.3 TFLOP/s = 72%" figure elsewhere in this document divided a hand-counted
1.19 TFLOP by a device time covering all 297 calls, so it was wrong.

The 16% that 2048-wide parts offer is the change already measured in model at **591 vs 595 ms - neutral
to worse** - because six tasks of 2048 do not beat three of 4096 once chain and per-call cost are
included. So the device side is a recipe that tops out near 2.0-2.3 TFLOP/s for these shapes, not an
unclaimed 73.9 ms.

| attention | 93.4 | 50.8 GFLOP/s = **33% of the 153.6 GFLOP/s fp32 peak** including softmax; 2x would need 66% of peak | -46.6 ms (implausible) |
| dequantise inside the fused call | 49.1 | serial, 0.36 ns/element measured; the row-split pool is neutral | -0: fusing it into the activation kernel is measured **1.00x** (`bench_pack_vec.py`) |
| rest of the elementwise | ~48 | `E_32_512_3_4` 18.5, lm_head 8.3 at 91% of DDR | ~-20 ms via the same float4 transcription |
| outside `run_linear` | ~8 | whole class | -8 ms |

Direct timing of the shapes themselves (bare `int8_task_plan`, three cores, pinned clocks):

| shape | parts | ms | TFLOP/s |
| --- | --- | --: | --: |
| m=128 n=12288 k=1536 (gate/up as run) | 3 x 4096 | 2.451 | 1.97 |
| m=128 n=6144 k=1536 (half width) | 3 x 2048 | 1.058 | **2.28** |
| m=128 n=1536 k=2048 | 3 x 512 | 0.469 | 1.72 |

So the device has 1.16x headroom on this class via **2048-wide column parts** (two tiles of 6144 over the
three cores, six tasks) - ~18 ms of the 114.8 ms gap, and it needs `len(_cols) > 1`, which the 12288-wide
fused gate/up does not currently produce. The SDK k=1536 path does not apply either: its qualified widths
are 4096/1888/1856, not 12288.

The 1.16x was then tried in model, because an isolated plan ratio is not a result. Three edits were needed
and all three were made:

1. `__init__` evaluated `part_tables[i + len(col_tiles)]` **before** testing `regions == 2`, so a
   single-region (128-row) chain indexed past the table - `IndexError` (a latent defect, only reachable
   without a row merge);
2. the `split_at` block (how a fused gate/up is handed over) read `pieces`, which the fused branch never
   bound - `UnboundLocalError`; fixed by binding `pieces` to views of the fused output's column slices;
3. `width = 6144` for exactly 128 rows, 12288 columns, k<=2048, so `_cols` has two pieces.

Measured with the replay harness at pinned clocks, 3+3, same session: **baseline 591 ms (10.80 tok/s) vs
two-piece 595 ms (10.57)** - neutral to worse, i.e. the 1.16x did **not** transfer in model. Six tasks of
2048 over three cores do not beat three tasks of 4096 once the chain and per-call costs are included. The
edits were reverted; the two latent defects above are worth knowing for anyone who needs the fused-cols
path at 128 rows.

**An fp16 prefill body is not available for this shape, by the recipe's own bound.** The tree's notes record
fp16 prefill wins across five models, but those are the **attention** kernel (`fp32 ms` against `fp16 ms` in
the attn-port table), not a GEMM. For a GEMM the limits are:

| body | rows per task at k=1536 | reason |
| --- | --: | --- |
| int8 | **128** | `m<=128` at k<=2048, `n<=4096` per part |
| fp16 | **42** | `banks = ceil(m*k*2/32768) <= 4` -> `m*k <= 65536` |

Checked by construction: `_matmul_body(43, 4096, 1536, ...)` is refused, `42` is accepted. Covering the same
128 rows therefore needs four row chunks (42+42+42+2), i.e. 4x the tasks, on top of fp16's two bytes per
weight and roughly half the per-byte throughput. fp16 cannot win a prefill GEMM on this part.

**That column plan is superseded by measurement, and the row is not reachable from it.** The pack was
built and is **1.00x** (`bench_pack_vec.py`: bitwise, 8.45 against 8.46 ms serial), so its -30 ms is
zero; the 2-tile GEMM split was measured neutral in model earlier; the "rest of the elementwise" priced
at -20 has no candidate above 2.5 ms. What is left, priced against the 100 ms gap:

| attention speedup | saves | new prefill | target |
| --: | --: | --: | --: |
| 1.2x | 15.6 | 563.4 | 479.1 |
| 1.4x | 26.7 | 552.3 | 479.1 |
| **2.0x** | 46.7 | **532.3** | 479.1 |

**The prefill kernel does not amortise its K reads, so query tiling is the headroom.** Marginal cost
per query at gemma4's (16,4,256), cap 512 (`probe_attn_marginal.py`, one call per TOK, 20 reps):

| TOK | ms/call | us/query | kernel us/query (fixed ~3.33 ms removed) |
| --: | --: | --: | --: |
| 8 | 4.214 | 526.8 | 110 |
| 32 | 7.098 | 221.8 | 118 |
| 64 | 11.499 | 179.7 | 128 |
| 128 | 21.775 | 170.1 | 144 |

Flat to rising, so `for i in TOK { attn_headgroup(...) }` really does re-walk the K rows once per
query - there is no cross-query reuse in the current structure. A kernel that walks the keys once and
updates 4-8 query accumulators at a time would cut the QK half's K traffic by that factor, and the QK
half is where the D=256 dots live. That is the concrete, unbuilt candidate: it is a restructure of
`attn_headgroup` (and of the `for i` loop in `rockchip_attn_part`), not a flag.

**The tiling also moved a second row that was never re-run: qwen3-06b's prefill went from 196.9 to
181.84 ms.** Its artefact predated the wiring, so its parity gate was re-run at the shipped Q=8 kernel
(`cb30e91817239109...` unchanged) and the 3+3 reads **181.8 / 181.3 / 182.0 ms** TTFT and 38.87/38.86/
38.82 tok/s decode, band 67.5-70.2 C, zero drift, 259 submits/step. Against oNPU 184.83 that column
goes from **+6.6% behind to 1.6% ahead**; decode stays 4.0% behind, so the row is still not on par but
its prefill is now on the right side.

That is the general lesson for the remaining table: every pinned row whose artefact predates the tiling
understates its prefill, because `attn_headgroup8` is now the shipped kernel for all of them.

**And it is built: Q=4 query tiling is bitwise and 1.24x.** `bench_attn_tile4.py` compiles the real
`attn.c` text and a variant that walks the keys once for four tokens, keeping each token's ascending-d
dot and its softmax/PV stages verbatim (`bench_attn_tile4.py`; (16,4,256), cap 512, TOK 128, pos 0):

```
bitwise identical: True  n_differ 0 of 524288
per layer (128 tokens): current 4.61 ms   tiled 3.72 ms   ratio 1.24x
in-model class 93.4 -> 75.4 ms, prefill 579.0 -> 561.0 ms   (target 479.1)
```

**Wired and certified: gemma4's prefill row is now 559.3 ms, from 579.0.** The kernel is in
`attn.c` (`attn_headgroup4` plus a four-token step in `rockchip_attn_part`, with the per-token path kept
for the tail), `parity_split.py` still prints **`edecb43dfe32c17bc5f2c4782ba8642b`**, and the 3+3 reads
**558.9 / 559.3 / 559.8 ms** TTFT, decode 11.293/11.297/11.311, zero clock drift, 259 submits/step,
71.2-73.9 C. That is 19.7 ms (-3.4%) against the 18 ms the bench predicted, and it moves the row from
+20.9% to **+16.7%** against oNPU's 479.1 ms.

The candidate was real - the first prefill lever here that did not shrink when built - but 1.24x is 18
of gemma4's 100 ms gap, so the row stays behind.

**Tiling saturates immediately: Q=8 is 1.31x against Q=4's 1.24x.** The bench is parameterised
(`bench_attn_tile4.py <Q>`) and generates the kernel for any Q, so both were measured from the same
source with the same bitwise gate:

| Q | ms/layer | ratio | in-model attention | prefill |
| --: | --: | --: | --: | --: |
| 1 (per token) | 4.62 | 1.00x | 93.4 | 579.0 |
| 4 (shipped) | 3.73 | 1.24x | 75.5 | 561.1 |
| 8 | 3.52 | **1.31x** | 71.2 | 556.8 |

Both are bitwise (0 of 524288). Q=8 was then wired and certified anyway, and it beat the bench's
prediction: parity still prints `edecb43dfe32c17bc5f2c4782ba8642b`, and the 3+3 reads
**553.0 / 552.5 / 554.1 ms** (median 552.5) against Q=4's 559.3, i.e. **-6.8 ms** where the serial bench
implied 2.5. Decode 11.302/11.315/11.341, zero clock drift, 259 submits/step, 71.2-74.8 C.

So gemma4's prefill is **600.4 -> 552.5 ms** across the session (GELU 579.0, Q=4 tiling 559.3, Q=8
552.5), all bitwise. The K-reuse lever accounts for ~27 ms of the 100 ms gap.

**And it peaks at Q=8.** Q=16 is bitwise but the bench reads 3.66 ms/layer against Q=8's 3.52 -
**1.26x against 1.31x** - because the score state is now `sc[4][16][512]` (128 KB) and starts costing
cache. So the tiling optimum is Q=8, and the lever is closed with a measured peak rather than a
saturation guess.

Two corrections to that candidate, both from reading the function rather than the curve:

1. **It is a rewrite, not a loop swap.** `attn_headgroup` (attn.c:140-183) keeps `float sc[MAXG][CAP]`
   for ONE token and then runs max, exp, normalise and the PV walk over it. Q=4 needs `sc[MAXG][4][CAP]`
   (16 KB), four output rows in flight through all four stages, and the caller in
   `rockchip_attn_part` restructured to match. That is a rewrite of a 44-line function into roughly
   120, in the kernel every model's prefill and decode both use.
2. **The flat per-query curve is a serial measurement.** In model the same class is 2.67 ms for 128
   tokens = **20.9 us/query**, against the bench's 144 us/query at TOK=128 - the bench arm runs without
   the four-way pool. So the "no cross-query reuse" finding is sound (it is a property of the loop
   nest), but the headroom factor must be measured pooled: the tiling has to beat 20.9 us/query, not
   144.

Even so, priced at 2x attention it saves 46.7 ms:
2x would need 66% - leaves 53 ms. The classes that could hold that 53 are device (273.7 ms at 72% of
the 6 TOPS peak, so ~77 ms of theoretical headroom but no known way to reach it), quantise (22.7) and
syncs (28.1), both measured at their loop rates. There is no identified 53 ms.

The one piece never implemented here remains the reference's fused INT8 pack, and its value is now
known to be ~0 at these shapes, so it is not the answer either.

## TinyLlama's decode bound: every remaining millisecond is at a floor

The decode step is 1000/26.21 = 38.15 ms per **token**; the reference is 1000/27.04 = 36.98, so the per-token gap is **1.17 ms** and the per-step gap over the 63 measured intervals is **2.29 ms** (39.27 against 36.98) - the two figures are not interchangeable and the floor argument below uses the per-token one. Measured,
per step, with the element counts the calls actually carry:

| component | measured | per-unit | floor |
| --- | --: | ---: | --- |
| quantise | 0.26 ms | **0.66 ns/element** (396288) | ~0.8: `qz_row` must make two passes (max, then codes) |
| dequantise | 0.33 ms | **0.72 ns/element** (460032) | 0.72, the documented single-core floor |
| syncs | 0.21 ms | **0.94 us per ioctl** (224) | one `RKNPU_MEM_SYNC_*` ioctl each |
| attention | 1.23 ms | 56 us/call | 4-way pooled, compute-bound at ~10 GFLOP/s |
| swiglu | 0.57 ms | 26 us/call | 4.6 ns/element = one thread's rate; the single row cannot be split by row |
| KV store | 0.19 ms | 63 us/layer over 3 calls | masked whole-cache write at T=1 |
| rope | 0.09 ms | 2 calls/layer | 512 elements |
| replay-C call overhead | ~0.8 ms | ~2.4 us x 337 calls | 225 of those calls are tiny elementwise kernels |

So the 1.17 ms is not recoverable from userspace: the three fused-call components are already at
0.66/0.72 ns per element and 0.94 us per ioctl, the attention and swiglu are at their instruction floors,
and the rest is 2.4 us of per-call overhead across 337 calls. The device side is 34.4 ms for 1034 MB =
30.1 GB/s, **91% of the 33.79 GB/s DDR ceiling, and the same 34.4 ms the reference must also spend** --
its total is only possible with a ~2.6 ms host. Closing TinyLlama's decode therefore needs *fewer
kernels per token* (fusing rope + KV store + the residual into the attention call would remove ~110 of
the 225 tiny calls, ~0.3 ms), not a faster one.

**Two more priced and rejected this turn.** `CORES_OVERRIDE[1536] = 1` on Qwen2.5's down projection
changes nothing (70.25 against 71.13 ms), so its low TOPS is not a core-split artefact. And the
whole-prefill throughput is the *same* as the reference's: Qwen2.5's gate/up is 135 GFLOP in 121 ms =
**1.12 TOPS**, and the reference's own 355.97 ms for the model's ~384 GFLOP is **1.08 TOPS**. Both are
running the same class of NPU recipe at ~19% of the 6 TOPS peak, so the remaining prefill gaps are
overhead, not GEMM efficiency.

One row is worth its own look: `E_128_4480_4` on Qwen2.5 is 21.83 ms for 28 calls, i.e. 611 MB of
traffic at 28 GB/s -- it reads **both** sources of a select for every element. Splitting it into two
contiguous copies would halve that, ~10.9 ms of a 20.8 ms gap.

## K/V is read once per KV head now (bitwise), and the rows after it

`attn_row` fetched the visible K and V slice once per *query* head; 8 of TinyLlama's 32 query heads share
a KV head (2 of 16/8, 7 of 14/2, 1 for MHA). Pinning K/V to one row so the reads stay in L1 -- arithmetic
untouched -- measured the serial kernel **215.5 -> 92.2 us**, i.e. the reads were 57% of it, which is what
made this worth doing. `attn_headgroup` loads each K/V row once per KV head and accumulates every head in
the group, clamping the group when the 4-way split boundary falls inside one.

Gate: `check_tile.py` bitwise True with `max rel err 0.00e+00` on every geometry, and the kernel faster
everywhere -- tinyllama 11.78 -> 10.63 ms (1.11x), phi3 1.05x, gemma2 1.02x.

The in-model gain is smaller than the serial test suggests: the decode row went 1.374 -> **1.231 ms/step**,
not to ~0.5, because the 4-way pool already had those reads served from L2. So the prefill is where it
pays (attention 62 -> ~56 ms on TinyLlama) and the decode gains ~0.15 ms/step.

| model | before | after | reference |
| --- | --: | --: | --: |
| TinyLlama-1.1B | 233.35 / 234.04, 25.97/26.10 | **231.69 / 230.51**, 26.21/26.26 | 235.18 / 27.04 -> **prefill 1.5-2.0% ahead** |
| Qwen2-0.5B | 144.20, 42.80 | **141.62**, 43.09 | 141.62 / 48.78 -> prefill **-1.3%** (143.41 vs 141.62, not a tie), decode **-15.1%** (41.40 vs 48.78); superseded by the natural-depth arms at 139.9 / 46.4 |
| Qwen2.5-1.5B | 378.32, 17.489 | **376.80**, 17.624 | 355.97 / 17.42 -> **decode +1.2%**, prefill -5.9% |
| Qwen3-0.6B | 195.47, 38.42 | 197.94, 38.69 | 184.83 / 40.48 -> both behind |

`generated_ids` identical to the pre-change runs on all four.

## The attention residual is fused into the dequantise (bitwise): TinyLlama prefill ahead

The block's residual stream is a separate pass -- `E_65536_4` sums four buffers, 4.83 ms of TinyLlama's
235 ms prefill (23 calls, 5 MB each at 23.5 GB/s against a 33.8 GB/s bound). The attention branch's
producer is a single-K-tile INT8 Linear, so its dequantise can add the residual itself, deleting one
input stream from that pass.

What it took, and the three things that made it safe:

- the residual rides as a **4th program input**, not a `params` slot: the params block is written once
  per plan while the residual buffer changes between layers;
- `+ r[(long)row*n + col + j]` is emitted in all three dequantise paths, and the pooled path carries the
  pointer in `ctx[4]` -- otherwise enabling the feature would have disabled pooling and cost more than
  it saved;
- it fuses only when the output is one K tile, one column tile and no bias; anything else adds as
  before. With two K tiles the graph adds the dequantised partials, and folding the residual into the
  last one reorders the fp32 sum.

Gate: `check_logits.py fuse|nofuse` (the second forces the graph add) is bitwise
`e4a3e892a5cdfedd` on TinyLlama's full 32000-wide logits row, with the kernel set shrinking from 9 to 7
rewrites; `generated_ids` are identical to the pre-change runs on Qwen3-0.6B, Qwen2-0.5B,
Qwen2.5-1.5B and Gemma2-2B.

| model | before | after (3+3) | reference |
| --- | --: | --: | --: |
| TinyLlama-1.1B | 235.67 | **233.35 / 234.04** | 235.18 (**ahead 0.5-0.8%**) |
| Qwen2.5-1.5B | 388.73 | **378.32** | 355.97 (-6.3%) |
| Qwen2-0.5B | 146.26 | **144.20** | 141.62 (-1.8%) |
| Qwen3-0.6B | 194.23 | 195.47 (level) | 184.83 (-5.8%) |
| Gemma2-2B (ahead) | 489.20 | 489.34 | 543.21 (unchanged) |

`E_65536_4` itself: 4.83 -> 3.35 ms, i.e. one of its four streams is gone.

**The FFN half is deliberately not in.** Passing the residual into `_feed_forward` -- even to fall back
to a graph add -- lets tinygrad re-associate the K-tile sum with it (`dp1 + (dp2 + xs)` instead of
`(dp1 + dp2) + xs`), and the logits changed (`beffdd33` against `e4a3e892`) on the fallback path too. So
the FFN add stays where it was, and the one row that could fuse it (Qwen3-0.6B, whose down is a single
4096-deep tile) keeps the extra pass.

## The concrete-offset KV store is a paired loss, and the residual add does not fuse away

**Correction to the earlier entry.** The concrete-offset KV store measured 235.43 against a *recorded*
236.64 on TinyLlama and was briefly reported as a win; a paired A/B/B/A with the store toggled in one
session shows the opposite:

| arm | ttft (ms) | decode (tok/s) |
| --- | --: | --: |
| reference store | 235.56 (234.99/235.56/235.70) | 26.178 |
| concrete-offset store | 236.93 (236.93/236.39/243.83) | 26.131 |
| concrete-offset store | 237.61 (237.61/237.39/237.66) | 26.076 |
| reference store | 236.11 (236.12/236.11/235.21) | 26.136 |

Both pairs lose by ~1.3 ms. Its model-level gate is still bitwise (`check_logits` refstore vs native;
the self-test is bitwise on T=128 geometries), so the write is correct and simply not faster: the masked
write's 4.32 ms is the iteration, and a targeted copy pays for it with the 1-element `pos` input.
Deleted; the `MIN_ELEMS` gate idea does not rescue it. This also retires the "4.3 ms is recoverable"
claim from the fp32-cache section.

**The residual add cannot be fused away at the graph level.** `E_65536_4` (4.9 ms, 23 calls, 4 inputs)
is the block's residual stream; the block output forces `.contiguous()`, so removing that was the cheap
test -- with it removed the kernel is still 4.83 ms / 23 calls and the ledger unchanged, i.e. the replay
materialises each site regardless. It has to be fused into the *producers*: both `attn_output` and
`ffn_down` (one fusion leaves a 3-input add and saves ~1.2 ms of the 4.9). Concretely:

- `FusedLinear.__call__(x, residual=None)` and a 4th program input (`res`) or `_PARAMS` 13 -> 14; a
  per-call pointer cannot live in the params block, which is written once per plan, and the residual
  buffer changes between layers;
- `_FusedKey.residual` so the source is emitted with `+ r[row*n + col + j]` in all three dequantise
  emissions (split_k serial, single-tile serial, pooled `dq_rows`);
- the `res_attn`/`res_ffn` lambda contract: the default lambda would pass `xs` into the sublayer and
  stop adding it, while `hc_attn`/`attn_res_score`/`ffn_res_score` keep calling `sublayer(xs)` and adding
  themselves -- both behaviours have to coexist, which is what makes this a careful change rather than a
  patch.

## Two more rows priced and found at their floor: the decode attention and the down k-tiling

**The decode attention has no per-call gap.** The decode ledger puts TinyLlama's
`rockchip_attn_1_512` at 1.379 ms/step, i.e. **63 us per call** over 22 calls. The standalone kernel
measures **215 us/call at pos=150** (and 185 us at pos=127) -- *slower*, not faster: `check_tile.py`
builds its source with `RK_SPLIT=0`, so its arm is serial, while the in-model decode runs the 4-way
pool (`SPLIT_DECODE`), and 215/4 = 54 us against the measured 63. At 32 heads x 150 keys x 64 d the call
moves 1.2 MB of K/V, whose DRAM floor is 36 us, so the in-model row is 1.75x off a pure memory bound and
compute-bound at the same ~10 GFLOP/s the prefill kernel reaches. There is nothing to remove.

**The down k-tiling is already the better ordering.** `K_TILE=2048` (so `m<=128` applies at `k<=2048`)
on Qwen2.5-1.5B's 8960-deep down projection, against the shipped `k=4096, row_tile=64`:

| | calls/layer | per call | total |
| --- | --: | --: | --: |
| `128_1536_2048` (k-tiled at 2048) | 4 | 0.667 ms | 74.66 ms |
| `64_1536_4096` (shipped) | 2 | 1.28 ms | 71.66 ms |

Each call covers all 128 rows in both cases (the `64` in the name is the row *tile*, not the call's
rows), so splitting k doubles the row passes without shortening them: 0.63 TOPS per call becomes
1.21 TOPS, but at twice the calls. Reverted. The k=4096/m=64 shape is the better one at this width.

## The native swiglu was refused at exactly the widths that needed it (decode +2.3..3.6%)

`swiglu_native.supported()` declined a single row above `half = 4096`, a threshold set from a
measurement at **6144** where the graph's own emission is 3x better per element than at other widths.
The new decode ledger (`probe_decode_sites.py`) shows what that costs at the widths this tree actually
uses -- the graph kernel is scalar-per-lane exp2, one call per layer:

| model | width | graph kernel | ms/step | native after | decode tok/s |
| --- | --: | --- | --: | --: | --- |
| TinyLlama-1.1B | 5632 | `E_1408_4`, 66 us/call | 1.452 | 0.569 | 25.50 -> **26.08** |
| Qwen2-0.5B | 4864 | `E_1216_4`, 57 us/call | 1.371 | ~0.2 | 41.40 -> **42.81** |
| Qwen2.5-1.5B | 8960 | `E_2240_4`, 105 us/call | 2.935 | ~0.3 | 16.97 -> **17.58** |

`generated_ids` are identical to the pre-change runs on all three (the native kernel is the same
polynomial in float4), and **Qwen2.5-1.5B's decode is now +0.9% against the reference** (17.58 vs
17.42) -- that row is now ahead on decode and behind only on prefill (-9.2%). 6144 stays out, and the
set is a measured list rather than a threshold so the next width can be added without re-litigating
6144.

## Two attempts at the cache-sized costs, both measured and rejected

**A concrete-offset KV store** (`kv_store_native.py`, a C program that writes only the `T` rows with
`pos` as a runtime scalar, following `attn_native`'s program pattern). Its self-test is bitwise against
the reference store on four geometries (T=128 at pos 0 and 300, T=1 at pos 191, 16 blocks/dim 128), and
the model-level gate is bitwise too (`check_logits.py` refstore vs native: `e4a3e892a5cdfedd` both).
Measured, it is a wash:

| model | reference store | concrete-offset store |
| --- | --: | --: |
| Qwen3-0.6B | 194.23 | 193.26 |
| TinyLlama | 236.64 | 235.43 |
| Qwen2-0.5B | 143.41 | 145.04 |

so it was reverted. The reason is in its own numbers: the masked write costs 4.32 ms because it
*iterates* the whole cache, not because it stores more -- a targeted copy writes the same 262144
elements and saves only the iteration, about 1 ms, while the 1-element `pos` input adds a kernel per
layer. The 4.3 ms ablation figure is a removal of the store entirely (with its ordering edge), not
something a better copy can recover.

**A Newton-refined reciprocal for the swiglu's `g / d`.** Two `vrecps` steps leave ~1e-7 relative error,
comfortably below the 1/127 int8 quantisation the row immediately goes through, and it replaces a
10-14 cycle `fdiv v4f32` with four instructions. Measured on TinyLlama's prefill: swiglu **18.70 ->
22.18 ms**, i.e. 19% *slower*, so clang's vector divide wins on this core and the row was reverted.
The swiglu is at its floor: 1.18 ns/element, ~10 cycles per 4-lane iteration of exp2 polynomial plus
the divide.

## The fp32 KV cache: 1.6x the kernel, and a decode cost that made it a net loss (reverted)

The attention kernel converted every K/V lane group fp16->fp32 (`fcvtl`), one extra instruction per
4-lane MAC in a loop that four separate experiments showed is at its issue limit. Making the cache fp32
removed it, and the kernel gate (`attn-port/check_tile.py`, current kernel vs the frozen fp16 kernel,
same values, against float64) shows both a **1.6x kernel** and a **3,700x smaller error**:

| geometry | fp32 err | fp16 err | fp32 ms | fp16 ms |
| --- | --: | --: | --: | --: |
| tinyllama 32h/4kv/d64 | 5.98e-08 | 2.21e-04 | 7.33 | 11.68 (1.59x) |
| qwen2-0.5b 14h/2kv/d64 | 1.00e-07 | 2.33e-04 | 3.21 | 5.20 (1.62x) |
| decode 1 token | 6.64e-07 | 1.99e-04 | 0.15 | 0.18 (1.14x) |

Model level it is inert where it matters: Qwen2-0.5B and Qwen2.5-1.5B generate **byte-identical text**
to the fp16 run; Qwen3-0.6B diverges at token 32 into coherent English, not degenerate text.

Prefill fell a long way -- TinyLlama 234.3 -> **212.99**, Qwen3-0.6B 194.23 -> **178.64**, Qwen2-0.5B
143.41 -> **131.85**, Qwen2.5-1.5B 384.55 -> **363.37**, Phi3 735.84 -> **689.15**, Qwen3-VL 355.24 ->
**313.35** -- but **decode regressed**, and that is what made it a net loss against the objective:

| model | decode fp16 | decode fp32 | |
| --- | --: | --: | --- |
| Qwen3-0.6B | 38.536 / 38.463 | 36.125 / 36.092 | paired ABBA 2/2, -6.3% |
| Phi3 | 7.691 (recorded) | 7.416 | -3.6%, its row was +0.14% ahead |
| Qwen3-VL | 16.008/16.061 (ABBA) | 15.62 | -2.4%, its row was +0.8% ahead |
| Qwen2-0.5B / Qwen2.5-1.5B | 41.40 / 16.97 | 41.10 / 16.84 | flat |

It would have traded four improved prefill rows for two rows that were ahead on decode both ways. **Reverted.**

**What the loss found, which is the real lead.** The decode cost is proportional to the cache *bytes*
(~1.2-1.3 GB/s of cache per token: 2 MB -> 1.7 ms on Qwen3-0.6B, 6.3 MB -> 4.8 ms on Phi3, 0.25 MB ->
0.17 ms on Qwen2-0.5B, 0.5 MB -> 0.5 ms on Qwen2.5-1.5B -- one constant across five models). Ablating
`_update_cache` at decode removes only 0.4 of those 1.7 ms (36.64 against 36.13 tok/s), so it is not
the store; but the same ablation at **prefill** removes 4.3 ms of Qwen3-0.6B's wall (169.98 against
174.24), and the split ledger puts its KV-store kernel (`E_8_128_64_2_2`) at **4.32 ms for 262144
elements** -- 40x off the 0.1 ms of traffic. Both point at the same thing: the cache is written/read
through a masked, power-of-two-wrapped index over the **whole** buffer (`& 8191`, `& 4095` in the
emitted source) instead of the `T` rows the store actually touches, because `start_pos` is a symbolic
UOp at capture. A concrete-offset store would be a shared win: ~4 ms of prefill on Qwen3-0.6B and
~0.5-5 ms/token of decode depending on the model, which is larger than everything left in the
attention row.

## The four-way CPU split never ran in the replay path: -19.0 ms paired on TinyLlama

`thread_split` installs itself by patching `ClangCompiler.compile_cached`, but a kernel the replay
*inlines* into its own C never calls that function -- the call site uses the binary captured in
`ast.src[3]`. So every kernel in `THREAD_SPLIT` that the replay inlines ran **serially**, in every model
in the table. On TinyLlama's 128-token prefill that was 29.4 ms of a 258.9 ms wall:

| kernel | serial | split | calls |
| --- | ---: | ---: | ---: |
| `E_32_512_4_4` | 12.83 | 3.56 | 44 |
| `r_128_512_4` | 10.34 | 3.01 | 44 |
| `E_65536_4` | 6.20 | 4.80 | 23 |
| `E_32_128_32_2` (RoPE, added to the table) | 5.81 | 3.66 | 22 |
| `E_4_128_32_2_2` (RoPE + KV store, added) | 1.94 | 0.71 | 22 |
| replay sites | 254.30 | 235.55 | 337 |

Qwen2-0.5B has five kernels of the same structure (hidden 896, 14 heads, 2 kv heads), each checked on
its dumped source before being added:

| kernel | serial | split | calls |
| --- | ---: | ---: | ---: |
| `E_32_224_4_4` (fused q/k/v layout) | 5.91 | 1.49 | 48 |
| `r_128_224_4` (row norm) | 4.94 | 1.49 | 48 |
| `E_14_128_32_2` (q RoPE) | 3.60 | 1.66 | 24 |
| `E_2_128_32_2_2` (RoPE + KV store) | 1.57 | 0.49 | 24 |
| `E_28672_4` (4-input residual add) | 2.32 | 1.00 | 25 |
| **its prefill wall** | **160.9** | **148.5** | |

Gate: `check_logits.py on|off <ckpt>` on Qwen2-0.5B's full 151936-wide logits row, bitwise
`f8e9b9630ee83268` both ways with 8 kernels rewritten. Recorded 3+3: **143.41 ms**
(143.47/143.41/143.33), 41.40 tok/s. Decode stays -15.1%: 896 is 1.75 of the recipe's 512-deep int8
groups, so every weight read is 14.3% longer than the data and no kernel change removes that.

The RoPE kernel is memory-bound, so four threads give 1.6x and not 4x; its wall effect (~2 ms) is below
this session's between-arm spread and is therefore recorded as a row-level result only. Gate: same
`check_logits.py`, bitwise with 8 kernels rewritten (`E_32_128_32_2` added).

`SPLIT_IN_REPLAY` rewrites such a source with the split only (the word-load pass stays off), compiles it
and hands the call site the new address. Gate, `attn-port/check_logits.py`: the full 32000-wide logits
row of the same 128-token prefill, two processes, rewrite off vs on with 7 kernels rewritten
(`E_65536_4`, `r_128_512_4`, `E_32_512_4_4`, `E_512_4`, prefill and decode variants) --
`logits_sha256_16 = e4a3e892a5cdfedd` **both ways**, sum identical to 6 decimals.

Paired ABBA, 3+3 each, one session, clocks pinned, affinity `[4,5,6,7]`, start temperatures 72-76 C:

| arm | ttft (ms) | decode (tok/s) |
| --- | ---: | ---: |
| A: token-major + PV tile only | 257.32, 258.20 | 25.488, 25.381 |
| B: A + split in replay | 238.65, 238.87 | 25.509, 25.511 |

Both pairs win: **-18.7 and -19.3 ms, -19.0 mean (-7.4%)**. Decode unchanged.

With the attention change that is **-23.7 ms of measured work removed** from a 243.44 ms row, i.e. more
than its 8.3 ms gap to 235.18: at the level the row was recorded at it projects to ~219.7 ms. It is not
claimed as such until the level drift below is explained and the row is re-measured in that state.
Which kernels are in the table is per model: Qwen2-0.5B reports `split={'seen': 38, 'rewritten': 0}`,
so it gains nothing (re-measured 157.09 ms / 41.226 tok/s at 73 C, i.e. unchanged), and Gemma2-2B
re-measured 489.20 / 11.069 at 75-78 C against 482.77 / 11.074 recorded, no regression.

## The attention output permute, the PV nest, and a level drift that invalidates absolute rows

Two changes to `extra/rockchip/attn.c` are shipped, both bitwise:

| change | effect | evidence |
| --- | --- | --- |
| write the output token-major (`i*H+h`) instead of head-major (`h*TOK+i`) | the graph stops permuting `(1,H,T,D)->(1,T,H*D)` after every layer: `E_128_32_16_4` disappears, 359 -> 337 calls, one per layer | `attn-port/check_tile.py`, six geometries, `max rel err 0.00e+00` |
| PV tiled into 16-lane register accumulators, key loop inside | output row touched once instead of per key; per lane the ascending-j sum is unchanged, so bit-exact | same gate; kernel 3-5% faster per geometry (10.40 -> 10.10 ms at 16h/d128) |

Paired ABBA on TinyLlama prefill, both arms in the same session, same clocks (NPU 1 GHz, DDR 2112,
CPU4/6 2256000), affinity `[4,5,6,7]`, 3+3 each:

| arm | ttft (ms), two runs | decode (tok/s) |
| --- | ---: | ---: |
| baseline (`HEAD~1` sources) | 262.60, 261.93 | 25.358, 25.391 |
| token-major + PV tile | 257.53, 257.65 | 25.440, 25.363 |

Both pairs win; **-4.7 ms, -1.8%**. Decode is unchanged (device-bound at TOK=1).

**The level is not comparable across sessions, and this is a validity problem for the whole table.**
The *same* TinyLlama configuration that recorded **243.44 ms** earlier in this session reads **258.23 ms**
now, tightly and repeatably in both cases (243.44/243.29/243.65 against 259.42/258.02/258.23), at the
same clocks, the same `[4,5,6,7]` affinity, the same governors, the same NPU-busy time (96.9 vs 96.7 ms)
and temperatures within 1 C. Decode step time is identical (39.2 ms both). Two things were ruled out by
measurement, not argument:

- **Not CPU frequency.** `/sys/devices/system/cpu/cpufreq/policy6/stats/time_in_state` gained 4,381
  ticks during a run and **every one of them was at 2256000** (the other rows did not move), and the
  report's `trial_clock_drift_hz` is `{npu: 0, ddr: 0, cpu6: 0}`.
- **Not temperature.** The 243.44 record's trial start temperatures were 67.5/68.4/69.3 C; the current
  code was re-measured at exactly 67.5/68.4/69.3 C and reads 236.64 (238.07/236.35/236.64).

So a 14.8 ms (6.1%) session-level component affects exactly the prefill path, is not temperature, clocks,
affinity or the NPU, and is not the code: at matched conditions (70-74 C) the pre-change tree reads
258.23 and the current tree 239.50.

Consequence: **the invariant is the paired ratio, not the absolute number.** Same session, 70-74 C, two
arms of 3+3:

| arm | ttft (ms) | decode (tok/s) |
| --- | ---: | ---: |
| pre-change tree | 258.23 (259.42/258.02/258.23) | 25.424 |
| current tree (attn token-major + PV tile + replay split + RoPE + KV store) | **239.50** (238.83/242.20/239.50) | 25.479 |

**-18.7 ms, -7.2%**, decode unchanged. Reachable absolutes for this row, both labelled:

- measured today, at the recorded temperature band: **236.64 ms** median (238.07/236.35/236.64) and
  25.46 tok/s; also 237.04 and 235.32 at 71-74 C. Against 235.18 that is -0.6% (best arm 235.32 is
  -0.06%), and against 27.04 decode it is -5.9%.
- **projected** at the level the 243.44 was recorded at, scaling by the measured ratio:
  `243.44 x 239.50/258.23 = 225.8 ms`, i.e. +4.0% ahead of 235.18. This is a projection, not a row.

Two clues for that experiment, both measured, neither yet conclusive:

- `thread_split.install()` reports `transforms applied: NONE` for TinyLlama, while the Qwen2.5-1.5B
  run in the same session reports `{'E_512_4': 1}` and 26 `compile_cached` names (TinyLlama: 16, of
  which 12 are `qz_row`). TinyLlama's 262144-element elementwise kernels are not reaching the splitter,
  so if they were split when 243.44 was recorded their cost would differ by 3-4x - the right order for
  the 18 ms. This is the first thing to test, not the clocks.
- The difference is prefill-only (decode step 39.20 ms vs 39.17 ms) and the device is not involved
  (NPU-busy 96.9 vs 96.7 ms of a 262 vs 244 ms wall), so it is host-side work on the 128-token path.

Qwen2.5-1.5B re-checked the same session at 71-73 C: 419.63 ms / 16.425 tok/s (trials 411.13, 428.12,
419.63) against the recorded 417.44 / 16.83. Prefill agrees within 0.5%; decode is 2.4% lower at the
hot end of the band, so that row is unchanged and still behind.

## Query blocking the attention: bitwise, and slower (rejected)

The attention is the largest host row on every small model (Qwen3-0.6B 72.49 ms = 31% of prefill,
TinyLlama 65.15), so the first thing tried was sharing each K/V row read across four queries:

```
geometry                       bitwise   old      new      ratio
qwen3-0.6b (16h/8kv/d128)      yes       10.29    11.27    0.91x
qwen3-0.6b pos=64              yes       20.47    22.40    0.91x
tinyllama   (32h/4kv/d64)      yes       12.14    11.73    1.03x
decode      (1 token)          yes        0.17     0.18    0.98x
```

Bitwise-identical on all four, and **not faster**: the visible K/V slice is ~32 KB per head and already
cache-resident, so the re-read cost the change was meant to remove was not there, while four score rows
and four output accumulators cost registers. Reverted (`extra/rockchip/attn.c` restored, gate kept at
`docs/rknpu/results/attn-port/check_tile.py`).

A second attempt unrolled the QK dot into two accumulators (breaking the 4-cycle FMA latency chain) and
the PV loop by 8 (bit-exact, accumulation stays in memory):

```
geometry                  max rel err   old      new      ratio
qwen3-0.6b               9.28e-08      10.29    10.28    1.00x
qwen3-0.6b pos=64        5.04e-07      20.48    20.44    1.00x
tinyllama                7.22e-08      11.76    11.96    0.98x
```

No win either (the +7% seen mid-way was a broken PV variant that simply wrote less). So the attention is
not latency- or locality-limited at this instruction mix: it sits at ~1 instruction per MAC, and only a
narrower instruction - fp16 multiply with fp32 accumulation (`vfmlalq_low/high_f16`, ~2x) or the NPU's
QK/PV - changes that. Both changes were reverted; the probe numbers stand as the bound.

## The six behind rows: what the ledgers say can close them

Every remaining model now has a measured ledger. The picture is the same shape in four of six: the
attention row is the largest single host item, at or near the native kernel's design point, and the
reference gets its edge by putting QK/PV on the NPU (its own note: NPU 15.85 + CPU softmax 30.90 + sync
3.65 = 50.27 ms for 28 layers).

| model | wall | top rows (ms) | reference | gap | what the gap is |
| --- | --: | --- | --: | --: | --- |
| Qwen3-0.6B | 227.6 -> 199.2 | attn 68.4, gate/up 37.1, 4096x1024 21.9, down 17.5, swiglu 13.2; 44.1 ms of serial elementwise kernels (now ~15) | 184.83 | -50 | now -5.1% (recorded 194.23); attention is 34% of what is left, and the published cell is unreachable while the reference's own arms read 247.6-271.6 |
| Qwen2.5-1.5B | 410.3 (pre-split) | gate/up 92.4, down 71.7, attn 51.2, swiglu 37.0, gate/up tile2 33.2; 56.5 ms of serial elementwise kernels (now ~23) | 355.97 | -54.5 | now -8.0% (recorded 384.55); device submit remains ~43% of the wall and the ragged 5632 tile is still there. Decode -2.6% |
| Qwen2-0.5B | 160.9 -> 148.5 | gate/up 40.1, attn 33.8, down 20.7, swiglu 17.4, and 16.0 ms of serial elementwise kernels (now 5.1) | 141.62 | -22 | now +1.2-1.6% (recorded 143.41): 10.9 ms of it was unsplit kernels, and the 896 natural depth took decode 43.0 -> 46.4; what remains is attention 33.8 |
| TinyLlama-1.1B | 258.9 -> 237.9 | attn 62.1, gate/up 61.7, down 31.1, swiglu 18.7, submit 97.0, and 21.2 ms of it was unsplit elementwise kernels (now 11.4) | 235.18 | -9 | **23.7 ms of prefill work removed by two bitwise changes** (paired 4/4); projects to ~219.7 at the recorded level, blocked only by the prefill level drift |
| Gemma4-E2B | 713.1 | gate/up tiles 120.72 + 59.87, down 101.31, attn 99.64, swiglu 37.30, submit 265.0 | 479.08 | -234 | device-bound: submit 265 + the three GEMM classes |
| DeepSeekOCR-3B | 3973 | expert GEMMs on the CPU | 617.63 | -3355 | NPU expert path is 35.4 tok/s but its int8 tiles break text at 11 layers; needs fp16 experts |

Three conclusions the numbers force:

1. **No single lever closes these.** For Qwen3-0.6B even a perfect NPU attention leaves 15% against the
   published cell; for Qwen2.5-1.5B the device submit alone is larger than the gap.
2. **The nearest wins are decode-side and structural, not kernels:** Qwen2.5-1.5B is at decode parity
   in the ledger (58.25 vs 57.4 ms/step) - the -3.4% in its 3+3 was spread; Qwen2-0.5B's decode gap is
   the recipe's 896->1024 padding; TinyLlama's prefill is 9 ms of spread.
3. **The two real projects are named:** an NPU QK/PV attention path (worth ~22 ms on Qwen3-0.6B and
   ~20 ms on TinyLlama) and fp16 expert GEMMs for DeepSeekOCR (its only route to a valid fast row).

## What the reference's own notes say about the small models

Re-reading `~/oNPU/benchmark.md` changes what "the target" means for the small rows. Its Qwen3-0.6B
section (lines 6749-6800) records four unprofiled processes with three warmups and three measured
requests each - the same protocol as ours - and their numbers are **slower than the published row**:

| arm | TTFT | decode |
| --- | --: | --: |
| published oNPU row | **184.83 ms** | **40.48 tok/s** |
| its control 1 | 261.39 | 37.96 |
| its candidate 1 | 253.19 | 38.04 |
| its candidate 2 | 247.64 | 37.68 |
| its control 2 | 271.64 | 37.92 |
| **this tree** | **232.32** | **37.92** |

So on Qwen3-0.6B our prefill is faster than **every** arm the reference measured, and our decode equals
its best candidate; only its published maximum-clock cohort is ahead. The same section also states its
attn split for 28 layers: NPU QK/PV 15.85 ms, CPU packing/softmax/unpack 30.90, sync 3.65 - i.e. its
attention is not a fused single pass either.

**Qwen2-0.5B's decode gap is bandwidth, not code.** Its ledger (23.84 ms/step, 396 sites) is 88% fused
Linears, all DRAM-bound: gateup `1_9728_1024` 8.19 ms, head `1_24384_1024` 4.90, down `1_896_4096` 3.92,
attention only 0.67. The INT8 recipe pads a 896-deep weight to **k=1024**, so 12.5% of every weight read
is zeros - which is roughly the 15.5% decode gap on its own. Unlike the other gaps, that one is not
addressable in the kernel: it is the recipe's K granularity.

## The four absent checkpoints: fetched, not blocked

All four are on disk and measured, fetched with `hf download`/`wget` against the official Q8_0 repos;
none needed anything from the user:

| model | repo | file | size | state |
| --- | --- | --- | --: | --- |
| Qwen3-0.6B | `Qwen/Qwen3-0.6B-GGUF` | `Qwen3-0.6B-Q8_0.gguf` | 639 MB | measured |
| Qwen2-0.5B | `Qwen/Qwen2-0.5B-Instruct-GGUF` | `qwen2-0_5b-instruct-q8_0.gguf` | 531 MB | measured |
| Qwen2.5-1.5B | `Qwen/Qwen2.5-1.5B-Instruct-GGUF` | `qwen2.5-1.5b-instruct-q8_0.gguf` | 1.89 GB | measured |
| TinyLlama-1.1B | `TheBloke/TinyLlama-1.1B-Chat-v1.0-GGUF` | `tinyllama-1.1b-chat-v1.0.Q8_0.gguf` | 1.17 GB | measured |

Two notes from the fetch, for the next person: `hf download` failed on the two larger files with
`peer closed connection` after 1-5 retries while the two small ones succeeded, so `wget -c` against
`/resolve/main/` was used instead; and all four fetched models measure **behind on both phases** (prefill 3.5-20%,
decode 3.4-15.5%), so they are rows to optimise, not rows that arrive ahead. TinyLlama is the closest of
the four (+3.5% prefill, -6.0% decode) and Qwen2.5-1.5B the closest on decode (-3.4%).

## Next

- **TinyLlama-1.1B** is the closest of the fetched four (+3.5% prefill, -6.0% decode) and its prefill
  ledger has no pathological row: attention 65.15 ms (22 calls), fused gate/up 62.14, down 31.53,
  swiglu 18.70, device submit 97.3 of a 244.1 ms wall. Nine ms is spread across those, not one fix.
- **Qwen3-0.6B / Qwen2.5-1.5B / Qwen2-0.5B**: all three share a prefill gap (12-20%) that the larger
  models do not have; their decode gaps are 3-16%. Same lever order as elsewhere: prefill ledger first.
- **DeepSeekOCR-3B**: decode is at parity (37.25 vs 37.24) and prefill is 968.01 against 617.63 after
  token-grouped routing and a bucketed `sdot` GEMM; the remaining ~350 ms is the expert GEMM's CPU
  throughput (~38 GMAC/s), so the next lever is the same MACs on the NPU.
- **Qwen3-VL-2B**: decode -0.3% at its own harness; within the cross-process spread, needs a paired
  ref/ours/ours/ref run to be quoted as parity rather than a gap.
- **Gemma4-E2B**: prefill 1.48x off, dominated by NPU submit time and the gate/up column tiles.
- Four of the twelve are not on disk, so they cannot be measured here.

## "On par with oNPU": which checkpoint, which protocol, which flags

**The reference's tuning is keyed by checkpoint checksum** (`onpu/rockchip_options.py`), and ten of our twelve
files are the registered ones: Qwen3.5 4B/0.8B/2B, Qwen2.5-1.5B, Gemma2-2B, Phi3-3.8B, Qwen3-VL-2B,
TinyLlama, Gemma4-E2B, DeepSeekOCR-3B. **Qwen3-0.6B (`9465e63a`) and Qwen2-0.5B (`834f4115`) are not
registered**, so the reference has no tuned layout for those files and its published rows may not describe
them. That is a fact about the comparison, independent of how anything is measured.

**The published rows were produced by a specific command, not by the serving API.** `scripts/bench/
retime_model.sh` runs `extra/rockchip/benchmark_inference.py` in a backend tree under a ~35-variable env
prefix (`ONPU_NPU_DOMAINS=3 ONPU_MERGE_SUBMITS=2 ONPU_REPLAY_NATIVE_FROM=1 ONPU_SWIGLU_PREFILL_ROWS=4
ONPU_EXP2_FAST_PATH=1 ...`) plus per-model CLI flags from its own table (`gemma4` needs `--cpu-gelu
--cpu-erf-gelu`, `phi3` `--cpu-gelu`, `deepseek-ocr` `--cpu-erf-gelu`) and `--chunk-size 128
--tile-columns 24576 --fuse-projections --fused-qkv --native-replay`. It also **gates on temp <= 60 C** and
refuses to run otherwise.

**Correction to what this section said earlier.** The "live oNPU" figures recorded in the previous revision
(Gemma4 461.7, Qwen2.5-1.5B 310.4, TinyLlama 212.7, DSOCR 388.04) came from `retime_api_exact.py` against
the HTTP server, started on a board at **75-85 C**, i.e. a *different code path and a different thermal
state* from the published cohort. They are not the reference's own numbers and must not be used to claim the
published table is pessimistic. Retracted until reproduced with `retime_model.sh` under its own gate; the
reproduction is what `onpu-ref-*` artefacts record.

What survives from that revision is the structural measurement, which is protocol-independent:

| model | prefill class split (our tree) | largest term |
| --- | --- | --- |
| TinyLlama-1.1B | GEMM 134.4 / attention 58.6 / elementwise 28.5 / norm 3.0 (224.6 ms) | GEMM 59.8% |
| Qwen3-0.6B | GEMM 90.7 / attention 68.0 / elementwise 24.9 / norm 5.1 (189 ms) | GEMM 48% |
| Gemma4-E2B | GEMM 366.8 / elementwise 101.3 / attention 92.9 / norm 23.8 (585 ms) | GEMM 62.7% |

In every case the prefill GEMM is the largest term, and it runs at **~35% of the NPU's 6 TOPS** while
streaming only 8.2 GB/s (TinyLlama: 282 GFLOP in 134 ms = 2.1 TFLOP/s), i.e. prefill is *compute*-bound, not
bandwidth-bound. Attention, by contrast, is already at ~50 GFLOP/s = ~76% of the four-core fp32 peak, and is
not the lever.

Gemma4 still has **37.3 ms of unsplit elementwise** (`E_128_48_32_4_4` 9.6 ms in one call, `E_8_128_128_2`
7.7, `r_8_128_64_4` 7.6, `E_8_128_256_2` 3.8, `r_8_128_128_4` 3.8); three of those are now split entries with
their store rules verified and `split_source` confirmed offline.

## The reference's rerun commands, recovered from the codex history

The complete inventory - 97 `ONPU_` variables grouped by purpose, the CLI flag table with the harness's own
help text, and all three recovered command lines - is in **`onpu-rerun-flags.md`**. What follows is the
summary; that file is the reference.

opencode's storage contains **no** `ONPU_` strings (2,841 part files, sessions dated Mar-Apr 2026), so the
reference's invocations live only in the codex sessions and in `~/oNPU/scripts`. Three complete command
lines were recovered by parsing 1,407 session files; they agree on the shape:

**Gemma3n cohort (20261103)** - the closest template for a decoder run:

```
ONPU_REPLAY_PROFILE=0 ONPU_SHARED_HOST_POOL=0 ONPU_PREFILL_CPU_TUNING=0 ONPU_CPU_PREFILL_LAYOUT=0
ONPU_EXP2_FAST_PATH=1 ONPU_CPU_TOKEN_INPUTS=1 ONPU_ZERO_PAD_VIEWS=0 ONPU_REPLAY_BORROW_OUTPUTS=0
ONPU_REPLAY_BORROW_BATCH=0 ONPU_REPLAY_NATIVE_FROM=0 ONPU_REPLAY_NATIVE_FROM_LARGE=0
ONPU_CPU_DECODE_POOL=1 ONPU_INT8_SDK_PREFILL=0 ONPU_FFN_PACKED_UPLOAD=0 ONPU_CPU_GQA_PREFILL=0
ONPU_INT8_EXPERT_DEPTHS=0 ONPU_INT8_SMALL_DEPTH=0 ONPU_INT8_HADAMARD=0 ONPU_SWIGLU_BATCHED_PACK=0
ONPU_SWIGLU_K_SPLIT=0 ONPU_NORM_QUANT=0 ONPU_STATIC_PREFILL=0 ONPU_REPLAY_SCALAR_COPY=1
ONPU_REPLAY_DEDUP_GUARDS=1 ONPU_ASYNC_IRQ_WAKE=0 ONPU_GDN_DIRECT_DECODE=0 ONPU_GDN_DECODE_PREP_POOL=0
ONPU_GDN_PREP_POOL=0 ONPU_INT8_DECODE_NARROW_CBUF=1 ONPU_EXP2_SCALE_BITS=1
ONPU_NPU_DOMAINS=3 ONPU_NPU_DOMAIN_BYTES=3221225472
  taskset -c 4-7 python driver.py --device CPU --precision int8 --prefill on --decode on --context 512
    --tokens 64 --warmups 3 --runs 3 --chunk-size 128 --tile-columns 24576 --fuse-projections
    --native-replay --fused-qkv --cpu-norm --split-down --cpu-fast-softmax --cache-cleaning
    --wake-helper --share-projection-weights --cpu-pool --fused-ffn --defer-weight-realization
```

**MiniCPM3 cohort (20261101)** - same NPU domain pair, `--tile-columns 24384`, plus
`--file-backed-cpu-weights --trim-preparation-cache --cpu-mla-*` and `ONPU_INT8_NATURAL2304=1
ONPU_CPU_MLA_PROJECTION_POOL=1 ONPU_SWIGLU_PREFILL_ROWS=4 ONPU_FFN_PACKED_UPLOAD=1`.

**Qwen3 prefill A/B (20261105)** - `ONPU_BENCHMARK_CHECKPOINT_SHA256=6782193c...`,
`ONPU_PREFILL_UCLAMP=0`, `ONPU_SWIGLU_PACK_STATIC_LAYOUT=1`, `taskset -c 4-7`.

Recurring constants: `ONPU_REPLAY_PROFILE=0`, `ONPU_NPU_DOMAINS=3` with 3 GiB domains, `--tile-columns`
24384-24576, 128-token chunk, 3 warm-ups + 3-5 runs, `taskset -c 4-7`. The staged cohorts additionally
pin every source file and gate on `taskset -c 0-3` (see `probe.py:23`), which is why they cannot be re-run
today: 19 of 333 pins differ.

### Why the recovered command still cannot be run

The flags are known and recorded above, but the reference's harness cannot execute at the current tree
state, for two independent reasons that share one cause - **source drift past the pinned epoch**:

1. **The staged cohort refuses before starting.** `probe.py:23` asserts
   `source_before == manifest.source_sha256` over **333** files, and **19 of them differ today**
   (including `rockchip.py`, `rockchip_cpu.py`, `rockchip_int8.py`, `rockchip_grouped_int8.py`).
2. **The general harness crashes on its own tree.** `extra/rockchip/benchmark_inference.py:295` calls
   `configure(..., decode_tile_columns=args.decode_tile_columns, ...)` unconditionally, while
   `tinygrad/llm/kernels/rockchip.py:385` no longer has that parameter:

   ```
   TypeError: configure() got an unexpected keyword argument 'decode_tile_columns'
   ```

   `rockchip.py` is one of the 19 drifted files, so the runner and the module it drives are from different
   epochs.

Verified by running the recovered Gemma3n-cohort command line against Gemma4 in `~/tinygrad`
(`ref-gemma4-flags/`): it loads the model, reports `npu_domain_options {count:3, weight_budget_bytes:
3221225472}`, and then dies at `configure`. **So "rerun oNPU with the flags" is not blocked by missing
flags - it is blocked by the backend tree having moved.** The published table remains the only stable
reference, and the DSOCR cell additionally requires the NPU-expert path (`probe.py:43`: 11 NPU expert
blocks, 0 CPU expert layers, 2,422,210,560 packed bytes) that this fork does not implement.

## The decode gap is bounded by hardware, not by missing vectorisation

The m=1 attribution (`attr_fused_phases_decode.py`, `d052367a3`) put the decode host in two kernels, and the
obvious reading was "they are scalar, vectorise them". **That reading is wrong and is retracted here.**

`extra/rockchip/attn.c` contains no `arm_neon.h`, but it uses GCC vector extensions throughout - `F4`/`H4`
typedefs with `__builtin_convertvector` for the fp16 cache - which lower to NEON. Measured throughput on
Qwen2-0.5B decode (14 heads, D=64, ~128 visible keys, 24 layers):

| kernel | per token | rate | vs peak |
| --- | --- | --- | --- |
| attention | 0.665 ms | **16.6 GFLOP/s** | **92% of one A76 core** (18.0 GFLOP/s) |
| swiglu | 0.535 ms | 10.3 cycles/element | ~40 cycles per float4 |

So attention is at the scalar-core limit already: there is nothing to win there without more cores, and decode
attention is one query, where a 4-way split was measured to lose (dispatch > work).

Swiglu's 40 cycles per float4 is almost entirely its **four scalar divides** (`dst[j] = (g / d) * up[j]`; NEON
has no fp divide, so gcc emits a reciprocal-plus-Newton per lane). Replacing it with a vectorised reciprocal
would take it to roughly 15 cycles, i.e. ~0.20 ms/token and a ~0.33 ms saving - but it changes the rounding,
so it is a **numerical** change, not a bit-exact one, and would need a quality screen rather than
`parity_split.py`.

The consequence for this goal is quantitative: the decode deficits are 0.42-2.59 ms/token and the measured
headroom in the two dominant kernels is ~0.33 ms (swiglu) + ~0 (attention). **The remaining gap cannot be
closed by kernel work on this tree.** Device is at 84% of the DDR ceiling, the fused call's host half is
0.70 ms of which 0.24 ms is the cache syncs, and the two largest CPU kernels are at 92% and ~25% of peak
respectively - the latter only via an inexact divide.

**The K-tile chain also needs the runtime's task-plan API, not just the emitter.** `_int8_matmul_body`
takes `(m, n, k, lhs, rhs, dst, stride)` where `stride` is the **output** row stride and the validator
requires `stride == n` (`ops_rockchip.py:155-158`); it has no k offset, because the K-tile addressing
comes from the packed weight layout and the single-tile path bakes `k_offset` elsewhere. And
`int8_task_plan_multi` passes `rhs_dma + offset*k`, a column-block offset only (`:298-299`).

So chaining two K tiles is **four** sites, not three: the two-window quantise, the `k_accum` dequantise,
`srcs` carrying a per-source k offset (a change to `int8_task_plan_multi`), and the prepare-side
concatenated scales - plus the caller that selects the merged plan for `m == 1 and depth > K_TILE`.
That is why this has not been started in a turn that also requires `parity_split`, `fused_breakdown`
(127 -> 103) and a 3+3: the change spans the runtime's submit geometry, where a partially-verified edit
is the documented way this board wedges.

## Per-kernel decomposition of a decode step (our tree only)

`CALL_TRACE` at one op per segment, `qwen3-06b`, pos 160, 128-token prompt. Absolute values are
inflated by the instrumentation - shares are the result, per the rule for site tables.

| kernel | ms | share | calls | per call | weight MB | GB/s |
| --- | --: | --: | --: | --: | --: | --: |
| `rockchip_linear_1_6144_1024` (gate/up) | 6.37 | 25.1% | 28 | 227 us | 176 | 27.6 |
| `rockchip_linear_1_24384_1024` (head) | 4.94 | 19.4% | 6 | 823 us | 146 | 29.6 |
| `rockchip_linear_1_4096_1024` (qkv) | 4.43 | 17.4% | 28 | 158 us | 117 | 26.5 |
| `rockchip_linear_1_1024_3072` (down) | 3.48 | 13.7% | 28 | 124 us | 88 | 25.3 |
| `rockchip_linear_1_1024_2048` (o) | 2.57 | 10.1% | 28 | 92 us | 59 | **22.9** |
| `rockchip_attn_1_512` | 1.84 | 7.2% | 28 | 66 us | - | - |
| `rockchip_swiglu_1_3072` | 0.43 | 1.7% | 28 | 15 us | - | - |
| `E_256_4` (rmsnorm apply) | 0.32 | 1.3% | 86 | 4 us | - | - |
| `E_16_64_2` | 0.24 | 0.9% | 28 | 9 us | - | - |
| `rockchip_linear_1_5632_1024` (head tail) | 0.21 | 0.8% | 1 | 210 us | 6 | 27.4 |

**85.7% of the step is the five Linear families**, all device-bound; the head alone is 19.4% over just
6 calls, and it is already at **29.6 GB/s = 95% of the 31.3 ceiling**. The worst rate in the model is
the `o` projection at **22.9 GB/s**: at 92 us/call against 67 us of pure bytes it pays ~25 us of
per-submit fixed cost, i.e. **27% of its own time**. Summed over the five families the fixed cost is
~3.0 ms of the 21.1 ms device budget, consistent with 119 submits x 21 us = 2.5 ms.

One inefficiency this exposes and that no one has measured: `n=1024` does not split evenly over
`3 x 32` (1024/3 = 341.3 -> parts rounded to 352, i.e. 3.1% of the columns are padding). `strings`:
`o` and `down` are both n=1024, together 6.05 ms of the step, so 3.1% of them is ~0.19 ms - the same
order as the head chain, and a `cores=2` arm (1024/2 = 512 exactly) would test it with no new emit path.

## The retime reference DOES run - and reproduces 25.02, not the published 27.04

The earlier "not re-runnable" conclusion was true of the **staged-probe cohort** (`probe.py:23`, 333 pins)
and of the **general harness** (`benchmark_inference.py:295`). It is **not** true of the retime path, which
uses its own runner and a specific backend tree. Verified for `tinyllama`:

| item | value |
| --- | --- |
| backend tree | `~/tg-minicpm4-retime-candidate` |
| revision + dirty id | `1107c67b2` + `b98eee00` - **both still match the receipt exactly** |
| runner | `~/oNPU/analysis/release-20261115/r2-lfm-20261116/candidate_timing_child.py` |
| flags | 11 in the receipt's `command`, **plus 25 `ONPU_*` variables in `effective_environment`**, plus `--report` |
| `PYTHONPATH` | the backend tree (the child does `from extra.rockchip import benchmark_inference`) |

Run verbatim, it completes (`rc 0`, `complete: true`) and reports **median_decode_tps 25.015**,
`first_token` 2190 ms. The published cell is **27.04**, so the receipt's own recipe reproduces to **-7.5%**,
not to the published number. Our tree measures 26.27 on that row.

Three consequences, and they matter for any "profile both and diff" plan:

- **A two-sided profile is now possible for this row** - the reference tree exists at the recorded state
  and runs.
- **But its own number does not reproduce**, so a diff must say which basis it uses: against the re-run
  (25.02, where we are +5%) or against the published cell (27.04, where we are -2.9%). Those are
  different conclusions about the same row.
- The 7.5% is unexplained: candidates are the published run's thermal state, an env variable still
  missing from the receipt, or the input file's tokenisation. Until it is explained, the published cell
  cannot be treated as "the reference configuration" - only as a number.

**Settled: the 7.5% is not warmup - the reference recipe misses its own published cell.** Re-run of
`candidate_timing_child.py` for tinyllama at the receipt's exact revision, env and flags:

| arm | first token | decode tok/s |
| --- | --: | --: |
| 1 warmup (as the receipt records) | 2190.0 ms | 25.015 |
| 3 warmups | **310.3 ms** | **24.998** |

`first_token` 2190 -> 310 ms shows the TTFT gap was **compile time inside the first measured request**,
which one warmup does not absorb - so the published 235 ms TTFT needs more warmups than the receipt
records. But decode does **not** move: 25.02 -> 25.00. The published cell is 27.04.

So on this board today the reference recipe reproduces to **25.0 (-7.5%)**, while our tree measures
**26.27** on the same row. That is **+5.1% against the reference as it runs today** and -2.9% against the
published number. The two statements are about different things, and only the first is a measurement of
both engines under comparable conditions.

This does not close the row - the table's rule is the published cell, and 26.27 < 27.04 stands - but it
does say the row's deficit is, at least partly, an artefact of comparing our run today against a
historical number whose own recipe no longer reaches it. Settling it needs the two engines measured
back-to-back in one thermal window (ours 3+3, reference 1+3, alternating), not two numbers taken weeks
apart.

**K-tile chain: construction verified, execution terminates - reverted unshipped.** Implemented behind a
`k2` key field (two-window `qz_row` quantise into a 4864-stride payload, `k_accum` dequantise, one
`int8_task_plan_multi` with two sources and two planes). Verification on the real geometry
(n=896, k=4096+768):

| check | result |
| --- | --- |
| packed tiles | A (28,128,32,32), B (28,24,32,32) - each its own tensor, as expected |
| concatenated weight scales | 1792 = 2 x 896 |
| plan construction | **OK - `tasks 6`** (2 sources x 3 cores), `planes 2`, `k2 768` |
| execution | **process terminates with no output** (no traceback, i.e. a hard fault, not an exception) |

Device health after: smoke test `max_abs_err=0.0000`, no orphaned processes, no lock holder - so it was a
host-side termination, not a wedge. The chain construction being right (6 tasks) says the remaining fault is in the submit or in the
`k_accum` dequantise.

**Retracted: the dequantise does NOT overrun.** The first write-up named `key.parts` as the cause on the
theory that three parts of `round_up(n/3,32)` overrun a 896-wide output. Measured: `_matmul_parts` sums
to `n` exactly - `n=896 -> (0,320),(320,320),(640,256)`, `n=1024 -> (0,352),(352,352),(704,320)`,
`n=2048 -> (0,704),(704,704),(1408,640)`. The last part is a tail, so `sum(parts) == n` and the two-plane
dequantise is in bounds. The termination is therefore still unexplained, and it is not this.

What is known for certain about the fault: it is a hard termination with no output (a buffered-print
artifact hid even that), it is not a device wedge (smoke test clean, no orphans, no lock holder), and it
occurs after construction - so it is the submit or the first dequantise. The next attempt should print
with `line_buffering` and capture the exit signal (139 = segfault, 137 = OOM kill) before changing
anything, because the two point at completely different code.

**Narrowed by unbuffered markers: the fault is in the merged SUBMIT, nothing else.** Re-applied the
patch and ran the isolated geometry with `python -u` and a marker between every step:

```
M2 packed A   M3 packed B   M4 input ready   M5 plan A built   M6 plan B built
M7 plan A ran   M8 plan B ran   M9 two-call result ready   merged plan built   <process dies>
```

So packing, plan construction, the two-call path and the fp32 add are all fine, and the merged plan
*constructs* (`tasks 6`, `planes 2`, `k2 768`, scales 1792) - it dies in `k2.realize()`, i.e. in the
submit of the two-source chain or in the dequantise that follows it. The dequantise is provably in
bounds (`sum(parts) == n`, measured), which leaves the submit.

The one concrete difference from a shipping chain: the prefill `col_tiles` chain runs 12 bodies /
`tasks 12`, this one runs 6 bodies / `tasks 6` with **two different `k` values in one chain** (4096 and
768). Every shipping chain to date has a single `k` across its sources. So the next thing to test is a
chain whose two sources have the SAME k (e.g. split 4864 into 4096 + 768 vs two 2432s) - if a same-k
chain runs, the fault is in mixing k within one chain, not in the two-plane dequantise.

Device state after: smoke test `max_abs_err=0.0000`, no orphans, no lock holder - host-side fault, not a
wedge. Reverted again, `npu_linear.py` clean at HEAD.

Reve

**BISECTED: the submit is sound; the fault is in the `k_accum` dequantise.** Running the merged plan with
the dequantise bypassed (`raw_out=True`, so the plan returns the int32 planes):

```
ARM B (dequantise BYPASSED):  built, tasks 6
  EXECUTED OK: out shape (1, 896)   submits 1
```

So the two-source chain over 3 cores, the six-body task array, the two-window quantise and the submit all
**execute correctly and issue ONE submit where the shipped path issues two**. Only the `k_accum`
dequantise terminates the process. That is the whole remaining defect, and it is pure C with no device
interaction beyond reading `raw` - i.e. it can be iterated on without risking the board.

So the ledger's earlier candidates are all cleared: heterogeneous k (the chain is k-agnostic), the
two-window quantise, the submit geometry, the plane buffer. What is left is the dequantise expression
itself:

```c
const int *s0 = raw + offset*m + row*width;
const int *s1 = s0 + m*n;
dst[j] = (float)s0[j]*a0*w_scale[off+j] + (float)s1[j]*a1*w_scale[n+off+j];
```

Every index above is in range on paper (offset+width <= n, n+off+j <= 2n, scales[m+row] within the
64-byte header at m=1), so the fault is most likely in how `raw` is bound for a two-plane plan rather
than in the arithmetic - the next check is to dump `raw`'s extent and the first few int32 values in the
`raw_out=True` arm, which that arm now returns safely.



The two ways forward, neither of which is a small edit:
1. teach `int8_task_plan_multi` to link heterogeneous bodies (runtime change, and the surface that has
   wedged this board before), or
2. pad tile 1 from 768 to a uniform depth so the chain is same-k - which reads 5.3x more weight bytes for
   that tile (4096 vs 768), i.e. more than the 21 us the merge saves.
rted: `npu_linear.py` is clean at HEAD and no certified number changed.

**Bisected again: the dequantise segfaults even in its minimal form, so the fault is the `out` binding.**
Reduced the `k_accum` dequantise to `dst[j] = (float)s0[j]` - plane 0 only, no second plane, no
activation scale, no weight scale, no concatenated `w_scale`, indices trivial:

```
raw_out=True   (dequantise not emitted at all) → runs, shape (1,896), 1 submit
minimal dequantise (one plane, one multiply)   → SIGSEGV, exit 139
```

That clears every candidate of the last four turns at once: the two-plane sum, the per-plane scales, the
concatenated `w_scale[n+...]` indexing, the `scales[m+row]` header, and the parts/width arithmetic are
all absent from the crashing arm. What remains is the difference between the two arms: **`out`**. With
`raw_out=True` the function returns the int32 planes buffer and never touches `self.out`; with any
dequantise it writes `self.out`, which for this plan is `_plane_buffer(dev, rows, n, plane_slots=2,
buffer_slot)`. A SIGSEGV on the first write to `out` means that pointer is not valid for the shape this
plan declares - so the next check is `plan.out.size` against `rows*n*4*plane_slots`, and whether the
plane pool returns a buffer for `(1, 896, 2)` at all. That is a two-line print, not a device experiment.

Device state after every arm: smoke `max_abs_err=0.0000`, no orphans, no lock holder - these are
host-side segfaults in the emitted C, not NPU faults.

**Fourth refutation: the plane buffers are large enough, so it is not the `out` binding either.**
Measured without the k2 patch (plane_slots is reachable directly through `_fused_plan`):

| plane_slots | `out.size` | required `rows*n*4*slots` | verdict |
| --: | --: | --: | --- |
| 1 | 4096 | 3584 | OK |
| 2 | 8192 | 7168 | OK |
| - | `payload.size` 8192 | header + row*stride = 4928 | OK |

So the pointer is valid and the first write in the minimal dequantise cannot be what faults.

**The method has to change.** Five turns have produced four refuted theories (parts overrun, heterogeneous
k, two-window quantise, `out` binding), each costing a patch-and-run cycle, and each refuted by a
measurement that was cheaper than the theory. The defect is inside generated C that runs on the NPU
thread with buffers mapped by the driver - the right instrument is a **faulting address and instruction**,
not another arm. Concretely: run the crashing arm under `gdb`, `bt` at the SIGSEGV, and print the
faulting pointer against `plan.out.dma`/`plan.payload.dma`. That distinguishes "bad pointer value" from
"valid pointer, bad access width/alignment" in one look, which is the distinction every theory so far has
guessed at and none has tested.

**Status of the lever:** submit proven working (tasks 6, 1 submit vs 2 shipped), dequantise faulting in a
minimal form, buffer sizes verified. The lever is real and half-built; the remaining work is a debugger
session, not a design.

**Fifth refutation, and the emitted code is fine: the dequantise is structurally identical to a working
template.** Dumped `_fused_source(key)` for a two-plane `split_k` plan - the same symbol names, the same
two-plane form:

```c
const int *src  = raw + 0 + (long)row*320;
const int *src2 = src + 896;
float *dst      = out + (long)row*896 + 0;
float a = scales[row];
for (int j = 0; j < 320; j++) dst[j] = (float)(src[j] + src2[j]) * a * w_scale[0 + j];
```

`raw`, `out`, `scales` and `w_scale` are all declared and used exactly as the `k_accum` branch uses them.
And the parallel-dequantise pool is not involved either: `PARALLEL_DEQUANT = False` and
`DQ_MIN_ELEMS = 32768` against 896 elements, so `dpool is None` (`:598`, `:724`).

So five theories are now dead by measurement - parts overrun, heterogeneous k, two-window quantise, `out`
binding, dequantise pool - and the emitted C matches a template that works. What is left is not a design
question: it is the faulting **instruction**. The gdb run gave the frame (`0x7fd01362b0` in the JIT'd
mapping) but not the access. The next command is one gdb batch, and it is the whole remaining diagnosis:

```
gdb -batch -ex run -ex "x/6i $pc" -ex "info registers x0 x1 x2 x3" \
    --args .venv/bin/python extra/rockchip/probe_ktiles_crash.py
```

`x/6i $pc` names the instruction (a load vs a store, and its width); the registers give the address that
faulted, which compared against `plan.out.addr` and `plan.payload.addr` says which buffer is mis-addressed.
That is a single look, and it is what should have come before any of the five arms.

**FOUND: the second `qz_row` writes the row stride into a window-sized slot - 832 bytes past the payload.**
The gdb instruction dump settles it:

```
=> 0x7fd01362b0:  str q0, [x9, #9024]        <- a 16-byte STORE, 9024 bytes past x9
out.addr 0x7ff7f56000 size 8192    payload.addr 0x7ff7f73000 size 8192    w_scale 0x7ff7f76000
```

`9024 = 64 (payload header) + 4096 (window 0) + 4864`, and 4864 is the **row stride**, not the depth of
window 1 (768). The emitted call was

```c
qz_row(xr + depth_in, key.k2, key.payload_stride, o + depth_in, scales + m + row);
                              ^^^^^^^^^^^^^^^^ writes + zero-fills 4864 bytes into a 768-wide window
```

`qz_row(xr, depth, k, o, scale)` zero-fills `[depth, k)`, so its `k` must be the **window** length. With the
stride there it writes 4096 + 4864 = 8960 bytes from `codes` into an 8128-byte payload - 832 bytes past
the end, into unmapped memory, and the store faults.

**Fix (one argument):** `qz_row(xr + key.depth_in, key.k2, key.k2, o + key.depth_in, scales + key.m + row)`.

Everything else in the merge is already verified: the chain submits (`tasks 6`, 1 submit vs 2 shipped),
`out.size` 8192 vs 7168 required, `payload` 8192 vs 4928 required for the *layout* (the overflow was the
write length, not the buffer size), and the two-plane dequantise matches the shipping template. The five
earlier theories were all wrong because none of them looked at the instruction - the store's *offset* named
the bug in one line.

**FIXED AND VERIFIED: the K-wall merge is bitwise identical to `p0 + p1` and issues ONE submit.**

```
BITWISE True   differing 0 of 896   max|diff| 0.000e+00
SUBMITS merged 1   vs two-call 2
```

on the real geometry (n=896, k=4096+768). The fix was the one argument the gdb store identified:
`qz_row(xr + depth_in, k2, k2, o + depth_in, ...)` - its `k` is the write length and must be the window,
not the row stride. With the stride it wrote 4096+4864 = 8960 bytes from `codes` into an 8128-byte
payload, i.e. 832 bytes past the end.

Landed in `npu_linear.py`: a `k2` field on `_FusedKey`, the two-window quantise, the `k_accum`
dequantise (`dst[j] = (float)s0[j]*a0*w[off+j] + (float)s1[j]*a1*w[n+off+j]`, fp-contract off), and a
single `int8_task_plan_multi` chain over the two sources with their own weight bases and planes.

**Not yet wired into `NPULinear.forward`**, so no certified number changes: what remains is the caller
(select the merged plan for `m == 1 and depth > K_TILE` with a concatenated weight-scale vector), then
`fused_breakdown` 127 -> 103, an unchanged parity hash, and a 3+3. The measured ceiling stays 0.36-0.49 ms
of qwen2-05b's 1.03 ms.

**The in-model blocker is not the merge - it is the lazy `Tensor.cat` inside a `@function` capture.** The
assertion that stopped the wired caller:

```
tinygrad/device.py:32            assert ALLOW_DEVICE_USAGE or ... "usage of device {ix} disallowed"
tinygrad/codegen/__init__.py:499 @Context(ALLOW_DEVICE_USAGE=0)
npu_linear.py:1120               "the model's forward runs inside a @function context (ALLOW_DEVICE_USAGE=0)"
```

`packed_matmul_int8_ktiles` builds its concatenated weight-scale vector with
`Tensor.cat(scales_a.reshape(-1), scales_b.reshape(-1)).contiguous().realize()`, and the caller invokes it
from inside the captured forward - where `ALLOW_DEVICE_USAGE=0` forbids exactly that. That is also why the
plan-level test passed (it runs outside capture) and the wired run did not.

**Fix: concatenate once in `prepare()`, not per call.** `NPULinear.prepare` already walks its packed
`(grid, c0, k0, codes, scales)` entries and can build `self.w_scale_all = cat(...) .realize()` there, where
device use is allowed; the caller then passes that tensor and the forward performs no allocation. The
merge's plan, quantise, chain and dequantise are unchanged and already verified bitwise.

So the remaining work is: hoist the concatenation into `prepare`, wire the caller, then `fused_breakdown`
127 -> 103, an unchanged parity hash, and a 3+3. No new runtime or emitter code is needed.

**WIRED AND MEASURED IN MODEL: submits/step 127 -> 103, exactly the 24 the K merge removes.**

```
fused_breakdown, Qwen2-0.5B, pos 160, 5 steps:
  wall 25.05 ms   submits/step 103   rate 39.912 tok/s
  (same instrument before the merge: 127 submits, 39.15 / 39.04 tok/s)
```

The concatenation moved into `prepare` (`self.wscale_all`, one `Tensor.cat(...).realize()` per two-tile
group, where device use is allowed) and the forward now passes it, so the capture performs no allocation.
The submit count is the exact arithmetic prediction - 24 layers x 1 submit - which is the strongest
available evidence that the merged plan is the one running.

Note the rate column is the *instrument's*, not a certified row: `fused_breakdown`'s loop is slower than
`bench_replay_c` (25.05 against 21.53 ms), so only the delta and the submit count are comparable. The
certified 3+3 and the parity hash are still required before this can move `qwen2-05b`'s cell.

**CERTIFIED: `qwen2-05b` decode 46.44 -> 47.52 tok/s, the K merge's first row-level gain.**

```
qwen2-05b   47.52 / 47.44 / 47.55   median 47.52 tok/s   (was 46.44)
vs oNPU 48.78 = -2.6%  (was -4.8%)   submits/token 103   band 65.6-66.5 C, 0.4% spread, zero drift
prefill 136.9 / 136.4 / 136.9 ms (was 135.0) = -3.3% vs oNPU, still ahead
```

The row is not on par (-2.6%), so the table still reads 8/12, but this is the first committed change in the
session that moved a trailing row's blocking column by a certified amount: the deficit halved, from 2.34
tok/s to 1.26 tok/s. Both mechanisms are accounted for: 24 submits x ~21 us = 0.5 ms of the step, and the
rest of the measured 0.87-1.03 ms deletion delta was the second tile's matmul, which the merge keeps.

What remains for parity on this row is 1.26 tok/s = ~0.55 ms, against a merge ceiling already spent -
which is why the ledger's "64% reachable" figure was the right call rather than "unreachable", and why the
next levers (head chain, per-tile scales) are the ones to build.

**`tinyllama` also certified with the merge: 26.27 -> 26.47 tok/s.** The gate written for `qwen2-05b`
was already generic (`len(entries)==2`, `entries[0][2]==0`, `wscale_all` present), so no new code was
needed - only the measurement:

```
fused_breakdown: submits/step 90   (was 112, i.e. exactly the 22 K-tile submits)
certified 3+3:   26.51 / 26.38 / 26.47  median 26.47  (was 26.27)
                 vs oNPU 27.04 = -2.1% (was -2.9%)   submits/token 90   band 67.5-70.2 C
                 prefill 230.2 ms (was 229.1) = -2.1% vs oNPU, still ahead
```

So the merge now covers both models whose `ffn_down` crosses the 4096 wall with two tiles
(n=896/4864 and n=2048/5632), and each gained a certified column: `qwen2-05b` -4.8% -> -2.6%,
`tinyllama` -2.9% -> -2.1%. Neither reached parity; their remaining gaps are 0.544 ms and 0.945 ms.

**Head chain: buffer and chain are proven; the per-tile base may be avoidable.** Constructing the plan
directly (no patch, no submit) for the head's six 24384-wide groups at m=1, k=1024:

```
tiles: 6   n_merged 146304   out.size 585728 >= 585216   tasks 18   cols 6
```

So 6 tiles / 18 bodies chain fine and the plane pool serves a 585 KB output. The only real obstacle is
that `col_tiles` addresses tiles as `weight_dma + wc*k` from ONE packed matrix, while the head's six groups
are six separate `pack_weight_int8` results (`:1513-1514`).

**Cheaper route than per-tile bases: pack a wide Linear's full width as one tensor in `prepare`.** A weight
row's INT8 scale is computed from that row's own values over the full k, so packing 146304 columns at once
is **bitwise identical** to packing six 24384-column groups - the same per-row argument that made
`wscale_all` exact. Then `col_tiles` works unchanged: no new key field, no per-tile base threading through
`srcs`, no emitter touch. The gate to relax is `self.columns <= TILE` (`:1674`), and the tail (5632) stays
its own plan.

Cost to verify: the packing change is memory-layout only; the risk is the wider packed tensor moving other
plans' addresses, so it wants the parity hash before a 3+3. Worth 5 submits = 0.105 ms on qwen2-05b
(103 -> 98) and qwen3-06b (119 -> 114).

**Correction to the previous entry: single-tensor packing is NOT bitwise-safe - it moves mappings (M150).**
The "pack a wide Linear's full width in one tensor, then `col_tiles` works unchanged" route is wrong. A
weight row's INT8 scale is per-row, so the *scales* would indeed be identical - but the change alters the
number and size of device allocations, and this tree has measured that consequence:

```
npu_linear.py:949   "...later mapping and changes the model's logits (M150)"
npu_linear.py:1163  the build arenas are reserved at model build, in BOTH arms, so no arm allocates during
                    the capture and control and split see identical device mappings
```

That is exactly why the norm-quant patch kept its params array at 13 entries (`norm-quant-patch.md:17`:
"so no allocation moves (M150)"). A packing-granularity change moves everything after it, so it would fail
the parity hash for a reason unrelated to the head chain, and the failure would look numerical.

**So the per-tile weight base remains the correct route**: it adds fields to `srcs` and allocates nothing
new, which is the property M150 demands. The construction-only probe already showed the plan is otherwise
fine (`out.size 585728 >= 585216`, `tasks 18`, `cols 6`), so the work is: carry a per-tile `weight_dma` into
the `col_tiles` sources, concatenate the six scale vectors in `prepare` (the `wscale_all` pattern, which
allocates at build time and therefore also respects M150), and relax `columns <= TILE` for the m==1 case.

**The merge's parity is confirmed in-model, retroactively validating both certified rows.** Neither
`qwen2-05b` nor `tinyllama` had a stored logits hash, so this was checked directly with `parity_split.py`
on Qwen2-0.5B at the pre-merge tree and at HEAD:

```
pre-merge (eb2de9ee1):  logits_sha256=cb30e91817239109ffd0a5870046e128
merge tree (HEAD):      logits_sha256=cb30e91817239109ffd0a5870046e128   identical
```

That matters because the merge adds prepare-time `Tensor.cat(...).realize()` allocations for `wscale_all`
(24 of them on this model), and M150 records that a moved allocation changes logits. It does not here: the
codes, scales and dequantise are unchanged element for element, which the plan-level test already showed
(0 of 896 differ) and the model now confirms end to end.

So `qwen2-05b` 46.44 -> 47.52 and `tinyllama` 26.27 -> 26.47 are timing-only changes, and both rows stand.

**Head-chain sites 3-4 written once, did not engage, reverted - with the silent-failure cause identified.**
The activation block was added before `pieces = []`, building one `col_tiles` plan over the head's whole
groups plus a `cat` with the tail. Gated on both required checks:

```
fused_breakdown submits/step: 103   (expected 98 -> the branch did NOT fire)
parity_split logits_sha256:   cb30e91817239109ffd0a5870046e128   (unchanged - tree was still correct)
-> reverted automatically
```

The cause is a silent skip in my own condition: the block looks `self.head_scale` / `self.head_dma` up by
the loop's `tile`, but those dicts are keyed by the **packed grid** (`self.packed[i][0]`, i.e. `TILE =
24384`). For a wide Linear the loop's `tile` need not equal that, so the lookup returns `None` and the
branch is skipped with no error. Any re-attempt must key on the packed grid and **assert** that the branch
fired (e.g. a counter that must be non-zero after one forward), because a condition that can only fail
silently is what made this cost a run.

Nothing else was wrong: the plan probe had already shown the chain is legal (`out.size 585728 >= 585216`,
`tasks 18`, `cols 6`), the per-tile bases and concatenated scales are landed and parity-clean, and the
parity hash survived even with the block present.

**Why sites 3-4 failed twice: the head does not run the column loop at all.** `HEAD_FUSED_ARGMAX = True`
(`:46`) and `:1628  if not HEAD_FUSED_ARGMAX or ... return None` - the output projection takes a **fused
argmax path**, and its 6 submits are issued there, not from `NPULinear.forward`'s
`for c0 in range(0, self.columns, tile)` loop. Both attempts put a correct-in-kind block in code the head
never executes, so `_cand` was empty, `HEAD_CHAIN_HITS` stayed 0, and submits stayed 103.

The first attempt's silent skip (dict keyed on the loop's `tile` rather than the packed grid) masked this:
had the lookup been right it would still have found nothing, because the block is in the wrong function.

**So the head chain belongs in the fused-argmax output path**, where the 6 groups are submitted. That path
also decides the argmax, so chaining there has to keep the logits identical - the parity hash is the right
gate and it already passes for the pieces that are landed (per-tile bases, concatenated scales).

Nothing in sites 1-2 needs revisiting: they are inert, parity-clean, and are exactly what the fused path
would use.

**The head chain is a two-module change, which is why it is not a keyed-lookup fix.** The head's submits
come from `NPULinear.head_argmax` (`:1620-1650`), not the column loop:

```python
for c0 in range(0, self.columns, TILE):
    n = min(TILE, self.columns - c0)
    plans.append(packed_matmul_int8_fused(dense, weight, scales, n, ..., raw_out=True,
                                          plan_out=plans, buffer_slot=c0))
    wsc.append(scales[0:n]); widths.append(n)
idx, logits, best, gidx = argmax_tiles(pieces, wsc, widths, a_addr, dbg)
```

Six independent `raw_out` plans feeding `logits_native.argmax_tiles`, which takes N pieces of N widths. To
chain the six groups into one submit, `argmax_tiles` must accept **one piece with six column ranges** - i.e.
its contract changes, in the module that produces the greedy token. So this is not "land the block and key
the lookup": it is `npu_linear.head_argmax` + `logits_native.argmax_tiles`, the latter correctness-critical
and gated only by the logits hash.

That also means the landed pieces (per-tile bases, concatenated scales) are necessary but not sufficient for
this path, and the 0.105 ms it buys (19%, 14%, 11% of three gaps) is the smallest-value-to-risk ratio of any
item left in the table.

**FP16_ATTN ships: `qwen3-06b` 39.26 -> 39.86 (-3.0% -> -1.5%), `qwen3-vl-2b` re-certified unchanged.**
The arm's numerics were already gated (`ppl_gate` on Qwen3-0.6B, ratio 0.999995, arm confirmed engaged at
TOK=1 via `_PROGRAM (1,512,F16)`). What blocked shipping was the table's integrity: the flag's geometry gate
(`heads//kv_heads == 2 and dim == 128`) also matches `qwen3-vl-2b`, so its stored cell would have been from
the old arm. Re-certified with the flag on:

```
qwen3-06b   39.84 / 39.86 / 40.04   median 39.86   band 68-69 C   (-1.5% vs oNPU 40.48)
qwen3-vl-2b 16.17 / 16.14 / 16.24   median 16.17   band 66-69 C   (+0.5% vs 16.08, unchanged)
```

So the arm is worth +1.5% on `qwen3-06b` and neutral on `qwen3-vl-2b`, and both rows now come from the same
configuration. It does **not** reach parity: the arm delivers 0.39 ms of the 0.768 ms gap, and the ledger's
0.006 ms best case assumed the full un-discounted 0.63 ms. Note the trial spreads rose with the arm (1.5% and
1.3% against 0.2-0.3% for the fp32 body), which is itself a reason not to read small deltas on these rows.

**The head chain's real scope: it is the argmax KERNEL, not a wrapper signature.** Reading
`logits_native.argmax_tiles` (`:135-155`):

```python
if not supported(pieces, widths): raise ...
prog = _program(len(widths), tuple(widths), a_addr)
call = prog.call(out, *(p.uop for p in pieces), *(w.contiguous().uop for w in w_scales), dbg, best, gidx)
```

`argmax_tiles` is a thin dispatcher; `_program(n_pieces, widths, a_addr)` builds the kernel around **N
pieces of N widths** and reduces their maxima. Chaining the head's six groups into one piece therefore
requires that kernel to walk six column ranges inside a single buffer and reduce them to one global argmax -
a rewrite of the argmax program, gated only by the logits hash, in the code path that produces the token.

That is the honest scope, and it is why the lever has been deferred three times: 0.105 ms against gaps of
0.384/0.544/0.945 ms, bought by rewriting the argmax kernel. The landed pieces (per-tile bases from
6f1113dfc, `head_scale`/`head_dma` from 017a6e953) remain necessary and are inert and parity-clean.

**Smaller route than rewriting the argmax kernel: slice the chained output back into N pieces.** The head
chain appeared to require `logits_native._program` to reduce six column ranges from one piece. It does not,
if the chained plan's output is sliced:

```python
big    = <one plan, col_tiles=6, col_wdma=self.head_dma[grid], raw_out=True>   # 1 submit, not 6
pieces = [big[..., c*24384:(c+1)*24384] for c in range(6)] + [tail_piece]
idx, logits, best, gidx = argmax_tiles(pieces, wsc, widths, a_addr, dbg)        # interface unchanged
```

Six slices of one buffer are six Tensors with their own addresses, which is exactly what `argmax_tiles`
consumes (`_program(len(widths), tuple(widths), ...)` and `prog.call(out, *(p.uop for p in pieces), ...)`).
So `head_argmax` changes from "six `packed_matmul_int8_fused` calls" to "one `col_tiles` plan plus six
slices", and `logits_native` is untouched - which removes the token-producing kernel from the risk surface
entirely.

What this route still needs, and what it must be gated on:
- `packed_matmul_int8_cols_head` currently returns `plan(dense)` with `raw_out=False`; the head needs
  `raw_out=True` and the int32 planes, so the helper needs that flag (and `plan_out` for `a_addr`).
- `wsc` per piece is the matching slice of the same concatenated `head_scale`, and `a_addr =
  plans[0].payload.addr` from the single plan.
- The gate stays: submits/step 103 -> 98 on `qwen2-05b`, 119 -> 114 on `qwen3-06b`, and
  `logits_sha256=cb30e91817239109ffd0a5870046e128` unchanged, then a 3+3.

This is the route to take next, not the argmax rewrite.
