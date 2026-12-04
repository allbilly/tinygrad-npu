# The reference prefill, call by call, and the three classes that hold the gap

The reference's prefill is one compiled C function (`NativeReplay.source`) that runs 2,543 calls and
379 NPU submits for 128 tokens. Until now it could not be inspected: its emitted C was never written
to disk, and `ONPU_REPLAY_PROFILE` is forced to `0` by the checkpoint-selected recipe.

Both are fixed without editing the archive, by an `LD_PRELOAD` shim:

| obstacle | why it blocked | fix |
| --- | --- | --- |
| our probe's `sitecustomize` never ran in the worker | the app builds the worker environment itself and sets `PYTHONPATH=backend:oNPU` | `exec_env_shim.c` rewrites the worker's `PYTHONPATH` at `execve` to prepend the probe directory |
| `ONPU_REPLAY_PROFILE=1` was overwritten | the recipe applies `ONPU_REPLAY_PROFILE=0` to `os.environ` inside the worker | `c_dump_hook` sets it in the `NativeReplay.__init__` wrapper and restores it afterwards |
| the app rejects a profiling replay | `onpu/exact_preparation.py` rejects `native.profiling` in its own admission proof | accept it: the trace is diagnostic, the *load* fails after the captures are built, and the dump is already on disk |

That last row is why the artifacts come from a run that ends in a load error: the reference validates
its own placement and refuses a profiling replay, so the C and the timings exist but no request is
served. Nothing in this document quotes that run as a performance row; it is a schedule and a class
split.

## The schedule

`replay-001.c` is the 128-token prefill: 379 submits, 2,543 calls, 48 distinct kernels. The
timestamps come from `ONPU_REPLAY_CALLS_OUT` and are per call.

| kernel | calls | ms | us/call |
| --- | --: | --: | --: |
| `ROCKCHIP:rockchip_int8_128_12288_1536_sdk` | 55 | 94.705 | 1721.9 |
| `ROCKCHIP:rockchip_int8_64_1536_4096` | 164 | 83.173 | 507.1 |
| `CPU:rockchip_int8_gelu_pack` | 35 | 50.124 | 1432.1 |
| `CPU:rockchip_cpu_attention` | 35 | 41.448 | 1184.2 |
| `ROCKCHIP:rockchip_int8_128_1536_2048` | 43 | 20.005 | 465.2 |
| `COPY:ROCKCHIP->CPU` | 379 | 18.283 | 48.2 |
| `CPU:rockchip_dequantize` | 242 | 12.850 | 53.1 |
| `ROCKCHIP:rockchip_int8_1_24576_1536` | 10 | 12.127 | 1212.7 |
| `CPU:E_32_512_3_4` | 105 | 10.924 | 104.0 |
| `ROCKCHIP:rockchip_int8_128_1536_512` | 35 | 10.015 | 286.1 |
| `CPU:rockchip_quantize` | 159 | 9.562 | 60.1 |
| `CPU:E_8_128_128_2` | 28 | 6.880 | 245.7 |
| `CPU:r_128_384_4` | 105 | 5.556 | 52.9 |
| `ROCKCHIP:rockchip_int8_128_2048_1536` | 16 | 5.010 | 313.2 |
| `ROCKCHIP:rockchip_int8_128_2560_1536` | 12 | 4.418 | 368.1 |
| `ROCKCHIP:rockchip_int8_128_256_1536` | 35 | 4.105 | 117.3 |
| `CPU:rockchip_cpu_gelu_gate` | 35 | 3.872 | 110.6 |
| `COPY:CPU->ROCKCHIP` | 229 | 3.758 | 16.4 |
| `CPU:E_65536_3` | 72 | 3.739 | 51.9 |

Total 429.04 ms of replay-tracked work, of which **239.59 ms is the sum of the `ROCKCHIP:*` labels**
and 189.45 ms is host. The row's TTFT for the same shape is 429.8 ms, so essentially nothing happens
outside the replay: the reference's Python glue is under 1 ms.

`rockchip_int8_gelu_pack` is the FFN activation: it reads the gate/up int32 planes, dequantises,
applies `gelu_tanh`, takes the per-row max, and writes int8 codes plus scales straight into the down
projection's payload. 1.432 ms per layer for 128x12288 is **0.91 ns/element** including the
quantise.

## Our prefill, same labels

From `gemma4-prefill-sites/run-sdk.log` (493.5 ms wall, 238.4 ms device, 2,982 calls). Our fused
Linear folds quantise, submit, dequantise and syncs into one call site, so its label is not the
reference's `ROCKCHIP:` label; it is the submit plus the host work around it.

| class | ours | reference | delta | note |
| --- | --: | --: | --: | --- |
| projections + all their data movement | 369.31 | 336.64 | **+32.7** | ours: every `rockchip_linear_*` 321.58 + the activation 47.73. ref: `ROCKCHIP:*` 239.59 + `COPY` 22.04 + dequantise 12.85 + quantise 12.04 + pack 50.12 |
| — of which the FFN block | 285.29 | 274.94 | +10.4 | gate/up 134.42 + activation 47.73 + down 103.14, against 94.70 + 50.12 + 83.17 + its share of the data movement |
| — of which the non-FFN projections | 84.02 | 59.82 | +24.2 | 1536x2048, 1536x512, 1x24384, 2048/2560/256/4096/5120 |
| attention | 56.98 | 41.45 | **+15.5** | 35 layers both sides, same geometry |
| elementwise, row prep, norm (excl. the activation) | 58.63 | 53.42 | +5.2 | `E_32_512_3_4`, `r_128_384_4`, rmsnorm, the rest |
| **replay total** | **484.92** | **429.04** | **+55.9** | device 238.4 vs 239.6, i.e. parity |

The `COPY`, `dequantize` and `quantize` labels are shared across both projection families in the
reference and are folded into ours, so they are counted once, in the projections row. That is why
the class rows cannot be read as exclusive per-family costs; the FFN/ non-FFN split is only valid
within the projections row.

So the certified **66.88 ms** wall gap (504.24 vs 437.36) splits into **55.9 ms inside the replay** and the remainder in
the harness envelope. The replay-internal deficit is not one thing:

1. **attention, +15.5 ms.** The reference's kernel is `rockchip_cpu_attention` at 1.184 ms/layer; ours
   is `rockchip_attn_128_512` at 1.628 ms/layer on the same geometry. The reference's own admission
   proof requires an 8-row arm (`row+8<=active_rows`); ours is 4-row.
2. **FFN activation, +10.3 ms for the whole block.** Our activation is 47.70 ms in two kernel shapes
   (`rockchip_gelu_128_6144` 17.33 + `E_524288_3` 30.40) against the reference's single 50.12 ms
   pack, and our fused calls already absorb the dequantise and quantise the reference does
   separately. The block is close; the *structure* is not, and the structural difference is what the
   pack port targets.
3. **spread across small kernels, +30 ms.** No single row: our non-FFN projections cost 20-45% more
   per call than the reference's at identical device time (1536x2048 27.27 vs 20.01, 1536x512 13.58
   vs 10.02), our row preparation 9.53 vs 5.56, and our unnamed `other` + `reduction/norm` classes
   33.15 vs ~12.

That is a different conclusion from the one this document replaces. The earlier statement — "the
whole deficit is the fp32 round trip, closed in five measured directions" — was wrong on both
halves: the fp32 round trip is already *cheaper* than the reference's separate dequantise +
quantise + copy passes (ours is inside the fused calls), and the deficit is a spread with attention
and small-kernel code quality as its largest named items.

## What this changes in the plan

The rewrite is still the right frame, but its first three deliverables are now named by measurement
rather than by inference:

| item | target | method |
| --- | --- | --- |
| attention | 56.98 -> 41.45 | port the eight-row arm; bitwise on the 262,144-value logits |
| FFN pack | unify two kernels into one pass at <= 1.43 ms/layer | built and **refuted in model**: four-row batching with the reference's batched exp2 is +1.93 ms (`abba-pack4`, on/off 1.0037, 0/3 rounds, host +1.73, device +0.17, arm spread 0.1%). The 0.91 ns/element reference kernel is not reproducible by the read order or the exp2 schedule alone; the pack stays off. |
| small kernels | 20-45% per call | per-call census against the reference's us/call column above, largest first |

`ref_schedule.py` regenerates this table from a new trace; `exec_env_shim.c` and `c_dump_hook.py` are
the probe. The emitted C is in `ref-gemma4-schedule/c/` and is the authority for any port that
disagrees with this prose.

## Reproducing the trace

```bash
cc -O2 -shared -fPIC extra/rockchip/ref_gemma_probe/ioctl_probe.c \
   -o extra/rockchip/ref_gemma_probe/ioctl_probe.so -ldl
cc -O2 -shared -fPIC extra/rockchip/ref_gemma_probe/exec_env_shim.c \
   -o extra/rockchip/ref_gemma_probe/exec_env_shim.so -ldl
REF_PROFILE=1 PROBE_FORCE_PROFILE=1 \
REF_INJECT_PYTHONPATH=$PWD/extra/rockchip/ref_gemma_probe \
REF_PRELOAD_EXTRA=$PWD/extra/rockchip/ref_gemma_probe/exec_env_shim.so \
REF_DUMP_C=$PWD/docs/rknpu/results/ref-gemma4-schedule/c \
PROBE_CALLS_OUT=$PWD/docs/rknpu/results/ref-gemma4-schedule/run3/calls.jsonl \
.venv/bin/python docs/rknpu/results/ref-gemma4-body/repro_body.py \
  --out-dir docs/rknpu/results/ref-gemma4-schedule/run3
.venv/bin/python extra/rockchip/ref_schedule.py docs/rknpu/results/ref-gemma4-schedule
```

The run ends in `state: error` with "This recipe requires native Gemma4 row, SDK and scalar
execution". That is the reference rejecting its own admission proof for a profiling replay
(`native.profiling`), and it happens after the captures are built, so `c/replay-*.c` and
`calls.jsonl` are complete. The unprofiled `run/` directory is the one that serves requests
(TTFT 429.81 / 429.70 ms, 379 submits); its replay-tracked total is 429.04 ms, so the envelope is
0.7-0.8 ms and the timestamps add no measurable cost.

`check_ffn_pack_batch4.py` gates the three pack loops against each other:

```
band     vs onepass: codes differ 0/524288, worst scale delta 0
batch4   vs onepass: codes differ 0/524288, worst scale delta 0
loop       ms/call  ns/element  vs onepass
onepass      8.168      15.579      1.000x
band         4.453       8.494      0.545x
batch4       5.680      10.835      0.695x
```

## Per-family device attribution, ours

`probe_prefill_sites.py` now prints the per-geometry device counters the fused C already writes
(`npu_linear._SHAPE_IDS`, hw ns at `[16+id]`, calls at `[56+id]`). That separates a family's **device**
time from its site wall, which the class table above could not do.

Two conditions, and they must not be mixed:

* the **hw column** below is from one prefill in `probe_prefill_sites` (wall 511.3 ms, 1063 calls,
  `submit ioctl 240.6 ms`, `NPU-busy 238.2 ms`); it is the device, so it transfers.
* the **site column of the row harness** is `gemma4-prefill-sites/run-sdk.log` (493.5 ms wall, 982
  calls). The probe's own site wall is much higher for the same family (193.44 for gate/up against
  134.42), because that harness runs the whole graph per call rather than the captured segments. Use
  the probe for hw, the row harness for site, and subtract only across those.

| family (n x k) | hw ms (probe) | row-harness site ms | host ms | calls |
| --- | --: | --: | --: | --: |
| 12288 x 1536 (gate/up) | 96.11 | 134.42 | **38.31** | 55 |
| 1536 x 4096 (down) | 79.52 | 103.14 | **23.62** | 82 |
| 1536 x 2048 | 20.59 | 27.27 | 6.68 | 43 |
| 1536 x 512 | 11.52 | 13.58 | 2.06 | 35 |
| 24384 x 1536 | 11.99 | 12.29 | 0.30 | 10 |
| 2048 x 1536 | 5.01 | 7.91 | 2.90 | 16 |
| 2560 x 1536 | 4.45 | 7.03 | 2.58 | 12 |
| 5120 x 1536 | 2.01 | 3.04 | 1.03 | 3 |

Device is at parity family by family: gate/up 96.11 against the reference's 94.70, down 79.52
against 83.17 (we are 3.7 ms ahead there), 1536x2048 20.59 against 20.01. So the family deficits are
host, and the two largest are gate/up 38.31 and down 23.62.

The gate/up **stage** is the biggest single item because the activation is a second kernel on top:

| gate/up stage | ours | reference |
| --- | --: | --: |
| projection call, site | 134.42 | 94.70 |
| activation | 47.70 (`rockchip_gelu_128_6144` + `E_524288_3`) | inside the 50.12 pack |
| **total** | **182.12** | **144.82** |

The reference does dequantise, GELU, row max and quantise in that one 1.432 ms/layer kernel; we spread
the same work over the in-call dequantise plus two activation kernels, 47.70 ms against 50.12 for the
pack — but we pay the dequantise twice in effect, once writing fp32 and once reading it back.

The one-pass pack built to match it measured neutral (`abba-pack4`, +1.93 ms). Three codegen defects
were then found and fixed in the emitted C, each measured standalone at (128 rows, 4096 dep, SDK
plane, `check_ffn_pack_batch4.py`):

| version | ms/call | ns/element | vs `onepass` |
| --- | --: | --: | --: |
| scalar `loop_onepass` (shipped) | 8.82 | 16.8 | 1.000x |
| `loop_band` (tiled, scalar exp2) | 4.50 | 8.58 | 0.510x |
| four-row + batched exp2 | 5.68 | 10.8 | 0.695x |
| + vector absmax, vector quantise, `fcvtns` | 5.29 | 10.1 | 0.634x |
| + lanes unrolled in Python (no `v[lane]` array) | 4.93 | 9.41 | 0.559x |

The three defects, all of them invisible from the source:

1. **`__builtin_convertvector(float4, int4)` is `fptosi`, i.e. truncation.** The graph's quantiser rounds
   to nearest even, so the first vector version changed **244,604 of 524,288** codes while every scale
   stayed identical. A plain cast is not `nearbyintf`; the round-to-nearest form needs inline asm
   (`fcvtns %0.4s, %1.4s`). With that the loop is bitwise, 0/524288.
2. **A dynamically indexed vector array cannot live in registers.** `for (lane) { v[lane]; mx[lane];
   slot[lane]; }` compiled to 218 instructions per 16 elements, about a third of them `mov v.16b`
   register shuffles. The reference never has this because `for lane in range(batch)` is a *Python*
   loop that emits four named vectors; doing the same here cost nothing and took 5.39 -> 4.93 ms.
3. **`malloc` for the scratch was not the problem** (stack array: 5.39 vs 5.29, noise), and neither is
   alignment (`aligned(1)` and `aligned(16)` build byte-identical: 52 `fmla v*.4s`, 33 `fmul v*.4s`,
   16 `ldr q`). The arithmetic *is* vectorised; what it is not is short.

Two more measurements changed the picture, both bitwise-gated:

| variant (128 x 4096, SDK plane) | ms/call | ns/element | vs `onepass` |
| --- | --: | --: | --: |
| four-row + batched exp2 + vector quantise + unrolled lanes | 5.181 | 9.88 | 0.575x |
| **+ one prefetch per plane, 16 columns ahead** | **2.927** | **5.58** | **0.337x** |
| the same, on row-major planes (`BLOCKED=0`, diagnostic) | 2.327 | 4.44 | 0.336x |

The blocked SDK gather cost **2x** the arithmetic on contiguous planes, and one prefetch per plane
recovers almost all of it: the plane is `[colgroup][row][4]`, so four adjacent rows of one column
group are the 64 bytes of a single cache line, and one prefetch covers all four lanes. The reference
does exactly this (`ONPU_SWIGLU_C4_PREFETCH=16`). Without it the pack was never going to compete; with
it the arithmetic is 5.58 ns/element single-thread, i.e. ~1.4 ns/element across four pool threads,
against the ~1 ns/element of each of the three passes it replaces.

At 9.4 ns/element the emitted pack is still ~2.6x the reference's single-thread equivalent (0.91
ns/element is pooled over its four host threads, so ~3.6 single-thread), and it is behind the tiled
scalar `loop_band`. That is why the in-model arm stays neutral: the pack replaces three passes at
~1 ns/element each with one pass at ~2.4 ns/element once the pool divides it. Closing this needs the
pack's inner loop at the reference's instruction count, not another reordering.

### The wide pack, and why the FFN stage is at its floor here

`check_ffn_pack_model.py` (the in-path gate, real plans, the model's own geometry) reports the pack
bitwise against the shipped path for both block shapes:

```
narrow: packed vs shipped: bitwise=True max|diff|=0 n_differ=0 relRMS=0   groups filled [(0,4096),(4096,2048)]
wide  : packed vs shipped: bitwise=True max|diff|=0 n_differ=0 relRMS=0   groups filled [(0,4096),(4096,4096),(8192,4096)]
```

The wide kernel is 9.586 ms at 128x12288 against 28.513 for the shipped scalar loop (0.336x, 6.1
ns/element). In the model, however, the arm is +6.01 ms host and the logits digest is `a698022c`
against `ab0fd5e8`, relative RMS 0.0396. A per-tensor diff **inside the model**
(`probe_pack_payload.py`: one prefill per arm, every down plan's payload keyed by geometry) locates
it in the pack after all. The first version of that diff compared two scales and eight codes and
concluded the payload was identical; the full-scale dump shows the opposite:

```
packed groups 30
  all 128 row scales identical : 0/30
  first 64 codes identical     : 30/30
differing row indices across the 30 groups: [16, 17, 47, 86, 93, 98]
of the differing scales, 0 are within 1e-7 relative; worst relative delta 4.843%
with PACK_POOL=0: packed 30, all row scales identical 0/30
```

So six rows per group carry a different activation max, by up to 4.8% - not rounding, and not the
pool slicing (`PACK_POOL=0` is the same). The first sixty-four codes matching is consistent: the
blocked payload's first `rows*16` bytes are columns 0-15 of every row, so the sample covered rows
0-3 at the start of the row, where the values agree.

That makes the pack's activation, not the quantiser, the 0.0396 source, and names the rows to trace.
It also means the earlier "numerics exonerated" line was an artefact of too small a sample (M573).

Two further measurements narrow it:

* the differing sets are **not** the same in both K groups of a layer: group 0 (columns 0-4095)
  differs on rows {16, 17, 93, 98} in all 15 narrow blocks, group 1 (columns 4096-6143) on
  {16, 17, 47, 86}. A wrong `gs[row]` would move the same rows in both groups, so it is not the
  per-row scale;
* disabling the fast exp2 path (`rk_exp2_batch4` always taking `rk_exp2_checked`) changes nothing -
  same rows, same 3.6%/4.8% deltas - so it is not the exponent fast-path bound.

One real defect was found and fixed on the way: `rk_exp2_checked` wrapped `rk_exp2_unchecked`,
whose single integer-exponent add is only valid while the exponent field stays non-negative. For
|z| > 125 it wraps, so the "checked" path returned **1.06e-32 where the graph returns -1056.6**
(g=10.4, u=-101.6): 2040 of 1,040,400 grid points differed. The slow path now uses the graph's
two-factor scaling (`q1 = q>>1`, two exact power-of-two multiplies), and the same grid is **0
differences**. A residual remains: the vector guard makes a lane's result depend on whether *another*
lane in the same 4-row vector exceeds 125, and the mixed-vector results differ from `ft_exp2` in the
last bit (400 of 600 sampled lanes, all at subnormal magnitudes). That is a 1-ulp effect and it does
**not** explain the six rows - after the fix the payload probe still reports 0/30 groups identical,
same rows, same 3.6%/4.8% deltas.

The in-path fixture was then driven to the model's magnitudes (`check_ffn_pack_model.py`,
`EXTREME=1`: x scaled to 0.03 with 2% of entries x40, which is what puts `|z| > 125`). It does
reproduce a divergence, but a small one:

```
EXTREME=0  packed vs shipped: bitwise=True  max|diff|=0          n_differ=0      relRMS=0
EXTREME=1  packed vs shipped: bitwise=False max|diff|=1.49e-08   n_differ=6466   relRMS=1.8e-08
EXTREME=1 wide:               bitwise=False max|diff|=1.49e-08   n_differ=6238   relRMS=1.81e-08
```

That is a rounding-level divergence - codes differing by +-1 on 3.3% of the down outputs - and it is
consistent with the mixed-lane 1-ulp effect measured above. It is **not** the model's 3-4.8% per-row
scale difference, which remains larger and unexplained. The exp2 was then **eliminated entirely** as a suspect: `rk_exp2_batch4` now calls the graph's own
`ft_exp2` for every lane (no fast path, no guard, no transcription), and `EXTREME=1` is unchanged -
`n_differ=6466, max|diff|=1.49e-08` at `TAIL=40` and `n_differ=871, max|diff|=1.19e-07` at `TAIL=200`.
So the divergence is **not** in the exponent: it is a +-1 code flip on 3.3% of the down outputs, which
puts it in the dequantise (`pk_dq4` against the tail's `_DEQ`) or in the quantiser's rounding
(`rk_cvtns` + int clamp against `qz_row_pack`'s `nearbyintf` + float clamp).

The cost of that correctness-first form is measured: `batch4` is 7.118 ns/element against 5.58 with
the batched guard, still 0.428x of `onepass`. Every arithmetic component was then compared in isolation and **all of them match**:

| component | comparison | result |
| --- | --- | --- |
| exp2 | pack uses the graph's `ft_exp2` for every lane | `EXTREME=1` unchanged |
| activation expression | pack calls `ft_act4` itself, no inline copy | `EXTREME=1` unchanged |
| dequantise | `pk_dq4` vs `ft_dq4` grid, 4080 cases, contraction switched | **0 differ** |
| quantiser | `cvtns`+int clamp vs `nearbyintf`+float clamp, 800,001 values | **0 differ** |
| per-row scale (max scan) | pack's payload header vs the shipped plan's, 128 rows x 2 groups | **0 differ** |

And yet the codes differ:

```
group 0: row scales differing 0/128
group 1: row scales differing 0/128
packed vs shipped: bitwise=False max|diff|=1.49012e-08 n_differ=6466 relRMS=1.8e-08
```

That conclusion was wrong, and the defect was in the **gate**, not the pack: the checker decoded the
shipped payload as the blocked `qz_row_pack` order while the plan is built with `sdk=False`, which
writes row-major `qz_row`. Decoding each plan by its own `key.sdk` turns the comparison into:

```
group 0: row scales differing 0/128
group 1: row scales differing 0/128
group 0: differing codes 0/524288
group 1: differing codes 0/262144
group 0: plan-key differences {'pack': (None, (128, 6144, 4096, True, False))}
```

So the pack's payload - scales **and** codes - is bitwise with the shipped path at `EXTREME=1`, and the
plan keys differ only by the `pack` field. What still differs is the **down projection's output**, by
1.49e-08 on 6466 of 196608 values, with identical payloads, weights and keys. That is a 1-ulp
difference in the submit, not in the pack, and it does not explain the model's 3-4.8% per-row scale
difference, which the fixture still cannot reproduce.

The fixture remains a gate in its own right:
`EXTREME=1` must be BITWISE before the pack can be re-gated in the model, and it currently is not.

The pattern that fits is a column range read from the wrong address in one of the two groups: a wrong
value only changes a row's *max* when it exceeds the true maximum, which is why a handful of rows move
and the sets differ per column group. That is where the trace stops for now; rows 16/17 are the shared
cases to start from.

The same stage has now been attacked three ways, all measured:

| route | bitwise at logits | cost |
| --- | --- | --- |
| `FFN_TAIL_NATIVE` (dequantise + GELU, fp32 out) | **yes, 0/262144** | **+38.9 ms** |
| `FFN_PACK_NATIVE` narrow (payload fill, quantise skipped) | pack payload bitwise; logits differ in a graph side effect | +6.01 ms |
| wide pack (one scale per row, 12288 columns) | same graph side effect | kernel 0.336x, arm +6.01 |

All three lose to the passes they replace because the emitted C runs at 2.4-6 ns/element while the
graph's Tinygrad-rendered kernels run at ~1 ns/element. The stage is therefore at this design's floor;
moving it needs the pack rendered through the graph compiler rather than hand-emitted, or the
reference-shaped prefill.

### The per-block dump probe, and where it stopped

`probe_pack_block_max.py` dumps one packed block from a model prefill (the pack's per-row scales, the
gate/up plan's input scales, and the int32 plane) and recomputes `max|up*gelu(gate)|/127` in numpy to
say which arm's scale is right. It reached the scales but **not** the plane:

```
dumped block: rows 128 dep 4096 k0 0 half 6144 pw 4096 blocked True separate False plane_n 12288
              pack scales[16:18] [0.03338892 0.02159593]
plane ints 1572864 nonzero 0 max abs 0
```

The plane buffer read after the run is all zeros, so `gp.out.addr` taken post-run is not the buffer
the pack consumed - the plans' allocations are pooled and the address must be captured at build time
(the pack's own `gate_plane_addr`, which `ffn_gateup_activation` already records). The scale values
are real (they match the model's six-row values), so the probe is one address away from the
comparison; nothing about the six rows is concluded from this run.

The address was captured at build time on the next attempt and the plane is real:

```
dumped block: rows 128 dep 4096 k0 0 half 6144 pw 4096 blocked True separate False plane_n 12288
              pack scales[16:18] [0.03338892 0.02159593]
plane ints 1572864 nonzero 1572772 max abs 70831
```

but the numpy recomputation is still not arbitrating: `max|up*gelu(gate)|/127` comes out ~25 where the
arm reports 0.022, i.e. three orders out, so at least one of the three factors in
`raw * a * w` is not the tensor this probe assumes (`a_gate` is the gate plan's payload header and
`gate_w` is the pack's weight-scale tensor; one of them is evidently not a per-unit multiplier).
The check is therefore **not** a verdict on either arm yet, and the six rows remain unattributed.

### The six rows: the codes differ, not just the scale

Row-level comparison from the model's two payloads (row 16, group `(64,1536,4096,0,0)`; shipped/pack
scale ratio 0.9655):

```
shipped row16 codes  [1, 0, 0, 255, 255, 0, 255, 255, 2, 0, 0, 0, 255, 4, 0, 8, ... 254]
pack    row16 codes  [0, 0, 0, 255, 255, 0, 255,   0, 2, 0, 0, 0, 255, 4, 0, 6, ... 255]
shipped*ratio rows   [1, 0, 0, 246, 246, 0, 246, 246, ...]     -> 19/32 match after rescaling
```

Rescaling the shipped codes by the scale ratio does **not** reproduce the pack's, so the two
activations differ in **value**, not only in the max. That also rules out the "same values, different
max" reading of the earlier probe.

The important consequence: `check_ffn_pack_model.py` is bitwise because its reference is
`ffn_tail_native.activation`, while the **model's shipped path uses the graph's own kernels**
(`rockchip_gelu_128_6144` for the 15 narrow blocks and `E_524288_3` for the 20 wide ones). So the
pack and the tail agree, and the graph differs from both on these rows. The next probe must use the
graph's kernels as the reference - that is a different comparison from every one run so far.

### The "wrong reference" theory is also refuted

The last hypothesis was that `ffn_tail_native`'s activation differs from the graph's kernels, which
would explain why every gate was bitwise while the model was not. Compiled side by side
(`ft_act4` against `gelu_native`'s `gl_act4`, both over the full model-like value grid):

```
ft_act4 vs graph gl_act4: 1040400 cases, 0 differ, worst rel 0
```

So the tail and the graph agree exactly; the pack and the tail agree exactly; the graph and the pack
still disagree in the model on six rows. With the expression, the dequantise (`pk_dq4` vs `ft_dq4`,
0/4080), the quantiser (0/800001) and the plan geometry all matching, every *computable* component has
been excluded, which leaves the **planes themselves** - the int32 buffers the pack reads and the fused
call's dequantise reads - as the only remaining difference. That is a five-instrument dead end within
this session's budget, and the pack stays closed.

### Aliasing excluded; the model's defect is still unreproduced

The last structural hypothesis was buffer lifetime: the plane the pack reads might have been overwritten
between the gate/up submit and the pack. The in-path gate now inserts an unrelated down plan (group 1)
between the two, which exercises the pooled payload buffers:

```
baseline                                        n_differ=6466  max|diff|=1.49e-08  MISMATCH
with an unrelated plan between submit and pack  n_differ=6466  max|diff|=1.49e-08  MISMATCH
```

Identical. So aliasing, like every expression-level component, is excluded.

What remains is a **magnitude mismatch between the two observations**: the checker's residual is
1.49e-08 on the down output, while the model's is relative RMS 0.0396 on the logits and 3-4.8% on six
per-row activation scales. Those cannot be the same phenomenon, and no fixture built so far reproduces
the model's version. Six instruments have now failed to name it: payload probe, in-path gate, EXTREME
fixture, rendered Program, block recomputation, lifetime probe.

### The six-row numerics: what is established and what was retracted

Four in-model readings of the pack's `vals` were wrong, each for a different reason: a blocked-vs-row-major
decode, a pooled post-run plane address, a buffer reused from warm-up, and `params[12]`/`params[11]`
confusion. Every conclusion drawn from them - "scale is not the max on two rows", "the model's header
overflows", "rows 0-23 fail" - was retracted as soon as the next measurement showed the instrument was
reading the wrong bytes. A sentinel written into the dump buffer after warm-up settled it: **all 128 rows
were untouched by the measured prefill**, so the in-model dump never measured the run it claimed.

What survives, and is measured: the kernel itself is consistent. A standalone fixture with a private
`vals` pointer satisfies `scale == max|vals|/127` on every row and `codes == rint(vals/scale)` on every
element, for all three wide windows and the narrow group. The model's pack payload has never been shown
to satisfy the same invariants, and the pack arm is closed on that basis rather than on a named defect.

### Where the invariant holds and where it fails

The verified dump (`params[11]`, values are the kernel's `vals`) fails `scale == max|vals|/127` on all
128 model rows. The same kernel in the in-path checker satisfies it: there the pack's per-row scales are
identical to the shipped path's (0/128), and the shipped path's scale is `max/127` by construction.

So the fault is **not the max fold**: one kernel, two wirings, and only the model's wiring produces a
header that disagrees with the values it quantised. The checker builds its plan with `plan_out=` and
reads `pl.key.header`/`pl.key.k` for the payload; the model's plan is built inside
`ffn_gateup_activation` with a `Pack` whose `hdr`/`codes` are the down plan's payload, and the two can
disagree when the plan's `header`/`k` do not match the geometry the pack used (the pack's geometry is
`(128, 6144, 4096, ...)` while the plan's key is `m=64, m_rows=128`). That mismatch - a `m=64` plan
payload written with 128-row offsets - is the one thing the checker never exercises, because it builds
a `m=128` plan.

The next check is therefore a comparison of `key.m`/`key.m_rows` and the payload stride between the
model's pack plan and the pack's row offsets, not another dump.

### The in-model dump never measured the measured run

Sentinel in the probe's own buffer after the two warm-ups, then the measured prefill:

```
rows untouched by the measured run: [0..127] (128), partially written: 0
row16 vals[0:4] [12345. 12345. 12345. 12345.]
```

**Every row is untouched.** The pack kernel does not write the probe's dump buffer in the measured
run at all — so the earlier in-model "vals" (8.37156, the 104/128 invariant, the 0-23 prefix) were
whatever the buffer held, not the measured execution's values. The instrument never measured what it
claimed, which also means the "rows 0-23 fail / 24-127 pass" result from the previous turn is void.

The likely cause is the capture: `dump_buf` is attached by the probe's wrapper on the first packed
call, but the measured run executes a captured program whose plan was built on a call without the
buffer, so `PACK_VALS_DUMP` is null in the compiled code (the guard is `if (PACK_VALS_DUMP)`).

What survives this: the **standalone fixture** (gate 1: 128/128 rows, 524288/524288 elements) and the
**in-model ABBA** (host -9.57 ms, 3/3 rounds), both of which are independent of this dump. The model's
six-row numerics are, once again, unmeasured rather than explained.

### The Pack-owned dump works; the scale half is missing from the pooled variant

Making the dump part of the `Pack`'s contract (allocated where the `Pack` is built, so it exists at
capture) fixed the M594 failure: the measured run now writes the values.

```
row16 vals[0:4] [-0.20154727 -0.11072696 0.37722978 0.6690804]  max|vals16| 7.82282
scale at the tail index: 12345 (the sentinel) -> the scale half was NOT written
```

So `vals` is written by the measured run and the **scale dump is not**. The emitted source has one
`PACK_VALS_DUMP[... + r0 + lane] = sc;` write, but with `PACK_POOL=True` the executed path is
`rockchip_linear_dq`'s pooled variant, and the scale write is evidently not in it (the values dump is,
because both come from `loop_batch4` but only the value writes are in the pooled copy).

That is a mechanical gap, not a kernel question: the pooled call site must pass `dump` and carry both
writes. Until it does, the same-execution invariant cannot be computed, and the six rows stay
unmeasured.

### Both halves are emitted; the probe reads the tail at the wrong offset

The pooled call now forwards `dump`, and because `rockchip_linear_dq` has no `params` in scope the
dump forces the inline path (`PACK_POOL and not key.dump`). Emission is clean - `clang rc 0`, 4 value
writes, 1 scale write - and the measured run writes the values. The scale tail is still the sentinel:

```
row16 vals[0:4] [-0.20154727 -0.11072696 0.37722978 0.6690804]  scale 12345  max|vals16| 7.82282
```

The likely cause is an offset mismatch, not a missing write: the kernel writes the scale tail at
`rows * key.k` of the group it is filling, while the probe reads at `rows * dep` where `dep` comes from
the *first packed plan* - and a block has groups with different `k` (4096 and 2048). Reading the tail
at the wrong multiple leaves the sentinel intact even though the write happened.

Fix: take `dep` from the same group that wrote the buffer (store it on the `Pack` when it fills, or
match the plan by `pack.fills`), then compute the invariant.

## Shared-payload wiring: kernel parameters verified

`_PAYLOAD_POOL` keys on `(rows, stride)`, so the three K-group plans of a wide block already return one
payload address (`0x7f9003e000` for k_offset 0 / 4096 / 8192 at stride 4096). The one-pack-per-block
form therefore needs only a shared stride and one full-row write, and `loop_batch4` now takes
`codes_stride`/`codes_at`:

```
defaults identical to the current emission: True      (no behaviour change for the shipped path)
single pack:   codes stride 12288 present: True
window write:  stride 12288 + at 4096: True
```

What is still missing is one plan variant per block that emits no pack and only sets `skip_qz`, so
groups 1-2 read the payload group 0 wrote. That variant needs a distinct plan key ("packed already");
it is the next edit, and the fixture already accepts every window it will produce.
