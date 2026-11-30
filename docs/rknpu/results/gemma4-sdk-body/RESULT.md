# Gemma4-E2B gate/up: the reference's SDK split-row body, ported

**Certified prefill: 496.46 ms** (trials 496.00 / 499.80 / 496.46, 297 submits, 1,302 tasks,
`prefill_npu_ms` 232.5). Previous control 539.46 ms; published oNPU 479.08. Decode 11.38 tok/s
(control 11.352). **-43.00 ms, still +17.38 ms behind 479.08.**

Two certifications exist for this port. `gemma4-sdk-body` read 497.91 with a **scalar** blocked
quantiser; `gemma4-sdk-vec` reads 496.46 after the quantiser was vectorised to the shipped
`qz_row` form (same codes, `check_sdk_linear.py` bitwise again). The vectorisation moved the
prefill harness 494.7 -> 492.2 ms, so the difference is real but small: clang had already
auto-vectorised most of the scalar loop.

## What was ported, and why it was the port

`results/ref-gemma4-body/RESULT.md` measured the reference's prefill body at 239.35 ms against our
278.0. Its native-replay labels (`labels.json`) show the two graphs are the same except for one
family: our 55 gate/up projections are `rockchip_int8_128_12288_1536`, theirs are
`rockchip_int8_128_12288_1536_sdk` - the vendor split-row body, two bodies of 84 and 44 rows per
column part, native 16-channel lhs layout, CBUF allocated from `rows*k`.

| family | ours before | ours after | reference |
| --- | --: | --: | --: |
| 12288 x 1536 (55 calls) | 136.53 ms (2.482/call) | **93.97 ms (1.708/call)** | `_sdk`, 6 tasks |
| total prefill device | 278.0 | **236.5** | 239.35 |

## Gates, in the order they ran

1. **Register stream, offline**: our generator vs the reference's `int8_sdk_bodies` at
   `(128, 4096, 1536)` - **216 of 216 command words equal** (addresses identical in both dumps).
   This gate exists because the first attempt skipped it: it seeded the body from our own
   `_int8_matmul_body` and decoded the words with register and value swapped, producing 31 wrong
   registers of 108. The submit timed out after 6.2 s and the driver logged `RKNPU: soft reset,
   num: 6` (M521). `smoke_matmul.py` printed `max_abs_err=0.0000` afterwards.
2. **Body, bitwise** (`extra/rockchip/check_sdk_body.py`): full chain, 3 shipped bodies against
   6 SDK bodies at `128x12288x1536`, int32 `max|diff| 0`, `n_differ 0`. Same process, same
   buffers. Timing stage: **2.403 ms (ours) vs 1.702 ms (sdk), 0.7085x**, 5 alternating trials
   each, spread <1%.
3. **Wired op, bitwise** (`extra/rockchip/check_sdk_linear.py`): one real `NPULinear(12288, 1536)`
   at 128 rows, SDK arm against shipped arm - `max|diff| 0`.
4. **In model** (`extra/rockchip/prefill_gemma.py`, the row's own 128-token ids): gate/up
   136.53 -> 93.97 ms, total device 278.0 -> 236.5, warmed prefill 546.9 -> 494.7.
5. **Certification**: `bench_replay_c.py --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3`,
   `results/gemma4-sdk-body`.

## The wiring, and the one place it could have been wrong

Three pieces, all gated above:

- `qz_row_pack` in `npu_linear.py`: the same max scan, `1/scale`, round-to-nearest-even and +-127
  clamp as `qz_row`, writing element `(r,c)` at `((c/16)*rows + r)*16 + c%16`. `qz_row` is per-row,
  which is why the blocked layout needed `r`/`rows` (M488).
- `int8_sdk_task_plan` in `ops_rockchip.py`: 3 column parts x (84+44 rows) = 6 tasks on 3 cores.
- the dequantise index: the DPU writes `(n/4, m, 4)` int32 per part, so element `(row, c)` of a
  part sits at `(c/4)*m*4 + row*4 + c%4`, with the part at `offset*m*4`.

`SDK_PREFILL` gates all three and is **True** in this tree; `SDK_PREFILL_PACK` (the older, unused
constant with the same intent) is still False and unused.

## What remains

17.38 ms, all host: 496.46 - 232.5 = 264.0 ms against the reference's 198.0 (the reference figure
comes from its own 437.36 ms request less its 239.35 ms device). The candidate classes
are the ones in `plan-to-parity.md` (dequantise 48.3, attention 57.1 already four-threaded through
librkpool, `E_524288_3` 30.5, quantise 22.7, GELU 17.4). The dequantise pool is measured neutral in
the eager harness (1.0006x on Gemma4, 4 rounds); the replay path has not been A/B'd.

### The reference's host split, measured from its own submit timestamps

`extra/rockchip/ref_host_split.py` pairs `ioctl_probe.c`'s per-submit timestamps with
`NativeReplay.labels`. Because each submit blocks, `ts[i] - ts[i-1] - hw[i-1]` is the host work
between submit i-1 and submit i, and the labels in that window name the CPU kernels it contains.
For the reference's prefill request (379 submits, 238.7 ms device, 216.6 ms host):

| CPU kernel | reference ms | ours ms |
| --- | --: | --: |
| `rockchip_int8_gelu_pack` (FFN dequantise+GELU+pack, fused) | 30.9 (+30.9 in the same gap) | dequantise share ~40 + gelu 17.3 + `E_524288_3` 30.4 |
| `rockchip_dequantize` (non-FFN) | 22.2 | in-call, 43.9 total |
| `rockchip_quantize` | 20.0 | 22.8 |
| `rockchip_cpu_attention` | **11.0** | **57.0** |
| `rockchip_cpu_rmsnorm` | 4.6 | fused into `E_32_512_3_4` 13.7 |
| `r_128_384_4` | 8.8 | 9.5 |

Two conclusions, both measured rather than inferred:

- **The FFN host path is the structural difference.** The reference fuses dequantise, GELU and the
  down-input pack into `rockchip_int8_gelu_pack`; we pay them separately. Our own attempt at that
  fusion (`FFN_TAIL_NATIVE`) was bit-exact and lost 38.9 ms net **before** the SDK body existed, so
  its verdict does not automatically carry over - but it is a large, already-written port, not a
  new idea.
- **The dequantise pool is not the lever.** On the certified tree with `PARALLEL_DEQUANT=True` the
  pool records **572 dispatches** and the phase reads 45.4 ms against 43.9 serial: the four helpers
  share the LPDDR bus, and 94 M elements at 8 B is a ~25 ms floor. `PARALLEL_DEQUANT` stays False.

The prefill attention arms were the cheapest untested lever in that class, and both are now
measured on this tree with the SDK body: **QK44 is 521.5 ms against 491.0** (in-process, four
trials per arm, 68.4-73.0 C), so the 4-wide QK dot is rejected. `QK2` was not run after QK44
lost by 30 ms on the same loop.

The attention gap (57.0 against 11.0) is the single largest number, but the even split of a
multi-kernel gap makes that reference figure a lower bound; it is not yet a budget.

Two bounds are measured, and together they are just large enough:

| bound | method | result |
| --- | --- | --- |
| cache syncs | `SKIP_SYNCS=True`, warmed prefill in the same harness | 492.5 -> 483.5 ms, i.e. **9.3 ms** |
| stride-3 elementwise (`E_524288_3`, 30.5 ms) | floor arithmetic in `plan-to-parity.md` | **~10 ms** at best |

Neither is implemented. The sync saving is mostly memory traffic (346 MB of output invalidation
across the 55 gate/up calls), so it is not free simply by skipping the ioctl; the elementwise class
needs a unit-stride rewrite. With both at their measured ceilings the row reads ~477 ms, which is
why they are the named next step rather than one more guess.

Thermal note: this certification ran at 72.1-75.8 C against the control's 68.4-70.2 C. The NPU and
DDR are pinned at 1 GHz / 2112 MHz, so the hotter band costs CPU time, i.e. it works against this
tree, not for it. The three trials span 0.07%.

## The FFN tail, re-measured on the SDK tree (the last >17 ms lever): rejected

`ffn_tail_native.py` was re-wired for the SDK plane layout - `ft_plane`'s within-part index becomes
`(col%pw)/4*rows*4 + row*4 + col%4`, the same form the dequantise uses - and gated by a logits digest
rather than by inspection:

| arm | prefill (68.4 C) | in-call dequantise | `logits_sha256_16` |
| --- | --: | --: | --- |
| tail off (shipped) | **496.6 ms** | 44.0 ms | `f3f19fe5f828f827` |
| tail on | 532.7 ms | 15.6 ms | `b5edb7d72c08614b` |

It removes 28.4 ms of dequantise and pays more than that in pack cost, so the wall is **+36 ms
worse**, and the digest says the SDK-layout read is **not exact** either. `FFN_TAIL_NATIVE` stays
False; `blocked` in `ffn_tail_native.ft_plane` must be treated as unverified. The old +38.9 ms
verdict survives its first re-test on a different balance, so the fusion is not the answer in its
current form.

## Attention arms: both existing switches measured and rejected on this tree

| arm | prefill median (4 trials/arm, matched temperature) | verdict |
| --- | --: | --- |
| shipped | 491.5 ms | control |
| `QK44` (4x4 QK block, bitwise) | 521.5 ms | **+30.5 ms, rejected** |
| `QK16` (fp16 QK lanes, numerics-changing) | 497.2 ms | **+5.7 ms, rejected** |

So the 57.0 ms attention class has no switch left: beating the reference's attention figure needs a
new kernel, not a flag. The remaining host budget is now bounded by measured items only: syncs
9.3 ms (`SKIP_SYNCS`), the packed-embedding gather 8.28 ms in one call (`E_32_35_8_8_4_4`, the
reference's packed lookup is 0.74 ms), and the FFN pack, which costs more than the 44 ms of
dequantise it replaces (+36 ms measured).

## The attention class is not 57 ms: phase stubs say QK 21 ms, PV 1.4 ms

The 57.07 ms in `gemma4-prefill-sites/run.log` is the sum of 35 `rockchip_attn_128_512` entries over a
profiled prefill, and it was being used as the attention budget. Stubbing the phases of
`attn_headgroup8` (`extra/rockchip/ab_attn_phase.py`, garbage results, wall only) reads:

| arm | prefill median (3 trials) |
| --- | --: |
| none (control) | 499.9 ms |
| PV stubbed | 498.5 ms (**PV ~1.4 ms**) |
| QK stubbed | 478.8 ms (**QK ~21 ms**) |

So the class is ~22 ms of work in this harness, not 57, and the reference's 11.0 ms is the same
lower-bound artefact (a shared-gap split), not a target. A 30% attention win was never available:
the kernel is at ~82 GFLOPS across four A76 cores, at their fp32 NEON ceiling.

**Nothing in the host budget can now reach 17.38 ms by itself.** The one remaining structural item
with a measured floor is the in-call dequantise: 44 ms against ~25 ms of unavoidable traffic
(94 M elements, int32 in + fp32 out). Its blocked-layout read visits 16 B of every 2 KB per row and
re-touches the same cache lines four times, so a 4-row × 64-column tiling is the next change - it is
bitwise by construction, but it edits the shared fused-source generator and needs the full gate.

## The dequantise is not losing to cache-line re-fetch (tiled read measured, neutral)

The SDK plane stores element (row, col) at `((col/4)*m + row)*4 + col%4`, so one 64 B line holds
rows row..row+3 of one 4-column group and the row-major read touches each line four times. A
4-row x 4-column tiling that consumes each line once was implemented and gated:

| arm | dequantise phase | prefill wall (69.3 C) | `logits_sha256_16` |
| --- | --: | --: | --- |
| row-major (shipped) | 43.70 ms | 492.7 ms | `f3f19fe5f828f827` |
| 4x4 tiled | 43.66 ms | 492.6 ms | `f3f19fe5f828f827` |

Bitwise at columns 0/4096/8192 (`max|diff| 0`) and **neutral**, so the line reuse was already being
captured and 44 ms is closer to this kernel's real floor than the raw-traffic estimate implied. The
tiling was reverted rather than kept as dead complexity. With that, every host item above is
measured and none reaches 17.38 ms.

## The reference's CPU attention is the same algorithm as ours

`~/tinygrad/tinygrad/llm/kernels/rockchip_cpu.py::_attention_rows` is the source of the
`rockchip_cpu_attention` label. Read in full, its blocking is what `attn_headgroup8` already does:
`block` queries share one converted `half4` key load per key (`a{i}=a{i}+q{i}[c]*key`), one
`float4` accumulator per query, then a shared-V PV pass with a `channel_tile` of 1/2/4 and
token-major stores. Its only extra is `block=16` against our 8, which halves the key loads but not
the FMA count, and our QK phase is 21 ms of FMAs at the four-core NEON ceiling.

So the 11.0 ms attributed to that label is the same lower-bound artefact as the 57 ms site figure:
a shared-gap split, not a target. **A rewritten attention kernel cannot deliver 17.38 ms**, which
is what a port of this file would be.

## Where a genuinely different algorithm does exist

`~/tinygrad/tinygrad/llm/kernels/rockchip_gelu_ffn.py` (643 lines) is the source of
`rockchip_int8_gelu_pack` (61.8 ms fused for all 35 blocks). It dequantises, applies the gated
activation **and** quantises the down-projection input to int8 in one pass, then shares one packed
upload across the down projection's K groups (`shared_input`, `payload_offset=begin`). Our FFN pays
three passes - in-call dequantise ~40 ms of the 43.7, GELU 17.3, swiglu `E_524288_3` 30.4 - about
91 ms, and our own `ffn_tail_native.py` is a 205-line subset whose pack alone costs 73 ms.

That 643-line pipeline is the remaining 17.38 ms, and it is a port, not a switch.

## Localisation: the tail's digest flip is the GELU arrangement, not the plane read

Three checks, in order, on the SDK plane read:

1. **Offset mapping, by arithmetic.** With the part step `pw*rows*4`, `ft_plane` computes
   `(col/pw)*pw*rows*4 + (col%pw)/4*rows*4 + row*4 + col%4`, which is exactly the fused
   dequantise's `(offset)*m*4 + ((j>>2)*m + row)*4 + (j&3)` for `j = col%pw`. The two readers agree
   element for element, so the blocked read is not the divergence.
2. **The 4x part step changed nothing.** Re-running the tail with `pw*rows*4` left
   `logits_sha256_16` at `b5edb7d72c08614b` and the wall at +28 ms, consistent with (1).
3. **The activation differs in rounding.** The tail computes `x / (1 + exp2(-2.302208...*(x +
   0.044715x^3)))`; the graph lowers `up * gate.gelu(approximate="tanh")` as
   `0.5x(1 + tanh(c(x + 0.044715x^3)))`. Over 2,000,001 points in [-12, 12] the two fp32 forms
   differ in **940,503 elements, max |diff| 4.77e-7** (about 1 ULP at |g| = 1).

**Consequence for the FFN pack plan.** The fused pack cannot be gated by
`logits_sha256_16 == f3f19fe5f828f827`: any kernel that applies the gated activation itself rounds
it differently from the graph's own lowering, so the digest will change by construction. The
correct gate for that port is the project's numerics-changing one - relative-RMS logits <= 0.01
against the control - and the tail's +28 ms wall rejection stands independently of it.

The same applies to any future attempt to fold the activation into the dequantise: it is a numerics
change, not a layout change, and the plan should stop demanding bitwise logits for it.

## CORRECTION: the 496.46 ms cell was measured on numerically broken prefill

Three defects in the adopted path made every m>1 fused Linear wrong. None of them was visible to
any gate in the tree, and the certified number above is therefore a *timing* of the wrong model.
The SDK body itself is sound - it is bitwise against the standard body once these are fixed.

| # | defect | evidence |
| --- | --- | --- |
| 1 | `sdk = False` after the branch chain reset the flag the SDK arm had just set. 55 gate/up plans ran the 6-task blocked-layout chain and the row-major dequantise. | With `SDK_PREFILL=0` vs `1`, the last-token logits differed by **relative RMS 4.28** (max abs 39.4; argmax 236764 vs 110844). A rounding change is 1e-7. |
| 2 | `planes_serial` (the serial dequantise, i.e. the shipped path while `PARALLEL_DEQUANT=False`) had no `+ (long)row*width`, so every m>1 Linear dequantised **row 0 into all rows**. | `(128,1536,4096)`: fused vs numpy `relative RMS 1.40`; decode at m=1 stayed correct (row 0), which is why the row's decode numbers looked right. |
| 3 | `rockchip_linear_qz` (the pooled quantise helper, engaged by default) ignored `key.sdk` and always emitted `qz_row`, so the SDK body received a row-major lhs where it expects the blocked form. | The blocked read in the SDK dequantise then read a row-major buffer: at the same geometry, the SDK arm differed from the standard arm by relative RMS 1.43. |

### The gates, after the fix

| gate | result |
| --- | --- |
| `check_sdk_linear.py`, rebuilt as a real A/B (clears `_FUSED_PLANS` per arm, keeps both arms' packed weights alive, asserts the keys are `(False, 3)` and `(True, 6)`) | **BITWISE**, `max abs diff 0`, `n_differ 0` |
| `check_sdk_body.py` (standalone bodies, unchanged) | **BITWISE** at 128x12288x1536, 0.70x device time |
| model logits, `SDK_PREFILL` off vs on, two processes, `LOGITS_OUT=True` | **bitwise identical**, 262144 of 262144 values, argmax 2094 in both |

### What the previous gates could not see, and why

* `check_sdk_linear.py` reported BITWISE because its second arm reused the first arm's cached plan:
  the arms' weights were created in sequence and the second landed on the first's freed addresses,
  while the plan cache key carried no SDK flag. A "bitwise" that compares a configuration with
  itself is not a gate (M523).
* `logits_sha256_16` is the **argmax token**, not logits: `GREEDY_SAMPLING` returns
  `head_argmax`/`_sample_logits`, so the digest is 4-8 bytes of one integer. It cannot see a 1e-7
  rounding change and it did not see a relative-RMS-4.28 error either, because nothing compared it
  against anything.
* The prefill timing protocol cannot see numerics at all. A wrong prefill still measures.

### Consequence for the numbers in this document

* device time (232.5 ms) and the SDK body's 0.70x advantage: **still valid**, they are the same
  work on the same planes, and the body is bitwise against the standard chain.
* the 496.46 ms cell and every host class derived from it: **invalid as a certified cell**. The
  corrected tree is re-certified twice, and the second one is the new control:

| run | TTFT trials | median | device | notes |
| --- | --- | --: | --: | --- |
| `results/gemma4-sdkfixed/` | 718.08 / 718.13 / 718.88 | 718.13 | 239.7 | serial dequantise |
| `results/gemma4-sdkfixed-pool/` | 507.10 / 506.03 / 507.27 | *withdrawn* | 237.0 | pooled, but its dequantise had **no SDK branch**: row-major read of a blocked plane |
| `results/gemma4-sdkfixed-pool2/` | 580.06 / 581.22 / 581.24 | **581.22** | 238.0 | pooled with the blocked read, bitwise at 4 geometries |

**Why the pooled run is 137 ms faster than serial, and why that is not a new optimisation:** the
serial dequantise was *broken*, not fast. With the row term restored it streams `128 x n` int32 per
plan and costs 276.0 ms of the prefill's host half; the four-way pool over the same loops is
bitwise and takes the wall from 718.13 to 581.22. The earlier "PARALLEL_DEQUANT is neutral /
bandwidth-bound" verdict was measured against that broken serial arm (M524) and is retracted in
`npu_linear.py`.

The withdrawn 507.10 is the cost of reading the SDK plane **row-major** instead of blocked: 74 ms.
That is the price of the SDK layout's stride (`(j/4)*m*4 + row*4 + j%4`) in this scalar loop, and
it is the first place a wider or restructured dequantise could win.

Against the reference measured on this board (437.36 ms, device 238.7, host ~198.7) the corrected
cell is **+143.9 ms, all host** (343.2 vs ~198.7). The SDK body itself is at parity: 238.0 vs 238.7.
