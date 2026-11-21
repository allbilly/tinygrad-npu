# Decode: ours vs the reference, per component and per kernel

Reference: **153.20 ms/token** (`6.525 tok/s`), measured on this board by `extra/rockchip/run_ref.py`
— `docs/rknpu/results/threadsplit/ref-oracle.log`: 140 templated prompt tokens, context 512,
1 warm-up + 3 measured, 79.5–84.1 °C.

Working plan and current status: **`plan.md`**. This file is the evidence record for the numbers.

## 0. Read this before quoting anything below

The fused INT8 path read **fp16 activations as `float *`** (`mistake.md` M99), so it computed garbage
and the model emitted token 0 forever. Every number in this document measured *that* path. They are
valid measurements of the work executed; they are **not** a measurement of correct inference, and the
wall gap they describe was a gap between a working reference and a broken pipeline.

The fix is in and the path is now proven equivalent where it matters — it emits the **same text**:

```
ARM fused  tokens 32  logits 213c356584c3e4ef  abs-sum 656534  finite True  argmax 17933
    repeat 213c356584c3e4ef  other-prompt c053261440054eb5  sensitivity OK
    fused input dtypes: {'dtypes.f16': 192, 'dtypes.f32': 374}
GATE OK

ARM fused  greedy tokens from pos 64: [79733, 913, 303, 6127, 13229, 13, 561, 3712, 314, 279, 17933, 3379, 11690, 440, 79733, 913]
ARM stock  greedy tokens from pos 64: [79733, 913, 303, 6127, 13229, 13, 561, 3712, 314, 279, 17933, 3379, 11690, 440, 79733, 913]
   token parity: 16/16 identical to the other arm
```

192 fp16 arrivals = 2 passes × 24 GDN blocks × 4 projections. Rows below measured on the pre-fix path
say so; rows measured after the fix name the run.

## 1. Wall

| | ms/token | conditions | provenance |
| --- | --: | --- | --- |
| ours, matched workload | **175.14** (one warm step) | oracle prompt 140 IDs, ctx 512, 65.6 °C, NPU 1 GHz, one call per segment | `decode-kernels-512/capture.json` |
| ours, matched workload | 243.99 (trial) | same workload, 66.5 °C, **invalid**: source edited during the run | `oracle-pilot/report.json` |
| ours, matched workload | **287.57** (one step) | same workload, 75.8 °C, **CPU thermally throttled** (trip 75 °C) | `decode-kernels-512b/capture.json` |
| ours, pre-fix short probe | 170.76 | 8 steps, last 4, ctx 160, fixed tokens | `reconcile_wall.py` |
| ours, post-fix short probe | **175.45** | same harness | `step1b/wall-fused.log` |
| reference | **153.20** | 140 prompt tokens, ctx 512, 1+3 | `ref-oracle.log` |

The 512-context rows run the reference's workload shape; the short probes do not (128-token
`"x "` prompt, context 160). The two 512 rows bracket the instrument's spread on identical code
(175.14 vs 243.99), which is why no 512 run is a baseline until the A/A null passes. **Where this
document quotes one decode baseline, it is 175.14 ms/token** — the same value `plan.md` quotes —
and 243.99 has no measured A/A ratio, so it is not used to correct it.

## 2. Ours by component (matched workload, one warm step)

From `decode-kernels-512/capture.json`: every emitted call timed individually and joined to its
exact compiled source, on the oracle's 140-token prompt at context 512.

| component | ms | how |
| --- | --: | --- |
| ioctl wait (`submit_seconds`) | 142.34 | driver accounting, incremented by the fused C call itself |
| in-kernel host (non-submit) | 26.46 | per-call elapsed minus its submit delta |
| outside the attributed calls | 6.34 | capture probe cost (see below), not product glue |
| **wall** | **175.14** | `perf_counter` around one warm T=1 step |

`submit_seconds` is time blocked inside `DRM_IOCTL_RKNPU_SUBMIT`; the fused C call brackets the
ioctl with `clock_gettime`. The two host rows are disjoint elapsed brackets, so they add to the
wall with the device row. Caller `thread_time` is **not** added: it overlaps the submit bracket.
The older "residual −2.69" row was an arithmetic artifact of subtracting two medians and is gone.

### Inside the fused Linear, measured (fast-state baseline)

`results/decode-kernels-fast3/` is the first capture that passed the memory gate on **both** sides
of the step (`mem_gate 18.5 -> mem_after 18.1 GB/s`, `cal 5.38`, wall 176.38 ms, probe 1.79 ms
excluded, `problems=[]`). Slot 5 is live, so the fused wrapper's host cost is fully split:

| component | ms | per call | share |
| --- | --: | --: | --: |
| submit ioctl | 142.506 | 504 us | — |
| quantise | 0.874 | 3.1 us | 26% |
| cache syncs (2 per call) | 0.826 | 2.9 us | 24% |
| dequantise | 1.236 | 4.4 us | 36% |
| unaccounted (ctypes/entry) | 0.489 | 1.7 us | 14% |
| **non-submit total** | **3.425** | 12.1 us | |

The four rows sum to the total exactly. Class rollup for the same step: fused 145.93, elementwise
13.73, GDN scan 5.94, reduce 2.54, attention 2.47, other 0.09; outside the attributed calls 5.68
(instrument loop), wall 176.38.

**State contrast, same code:** `results/decode-kernels-sync/` ran at 69.3 C in the slow memory
state and read quantise 4.202 / syncs 2.302 / dequantise 3.469 / unaccounted 1.800, non-submit
**11.773** — 3.4x the fast state — while its submit moved only 1.6% (144.847 vs 142.506). That is
the memory-path state, and it is why every capture is now gated on streaming-read throughput rather
than on clock or temperature.
## 3. Theirs by component (`ref-profile`, 46 replay steps)

`results/ref-profile/report.json`, `native_execution.decode`, every label's `ms / 46` (per-token mean):

| component | ms |
| --- | --: |
| device (ROCKCHIP labels) | 137.11 |
| CPU (all labels) | 14.86 |
| copies (COPY labels) | 0.62 |
| **sum** | **152.59** |
| their harness wall, *different run* | 153.20 |
| **unexplained** | **+0.61** |

**This document previously used the nine 1,700-label blocks of `ref-calls.jsonl` here (device 136.62,
CPU 26.32, copies 0.59, sum 163.52 against the 153.20 oracle, gap +10.32) and read that gap as a 1.65×
pool concurrency yielding a "16.0 ms host wall". Both readings are withdrawn.** `rockchip_replay.py`
emits the timers around each call **sequentially** in one straight-line C function, so its labels cannot
be pooled; and its blocks are not sampled from the same decode window as the 153.20 ms rate (the
native decode loop accumulates `profile_ns` without emitting rows). Subtracting one run's labels from
another run's wall establishes neither host wall nor pool speedup. That arithmetic is why the
`ref-calls` numbers are gone from this section rather than carried as a second column.

The device row (137.11) is the canonical reference device total for this document, and the same figure
`plan.md` and `delta-rows.md` use. `ref-calls.jsonl` is the other reference artefact: its per-geometry
means and its 136.62 block median are cross-checks at best and enter no table here.

## 4. The comparison, with what is and is not comparable

`extra/rockchip/decompose_classes.py` derives the old two-sided table from the broken-path
manifest, and it is kept only so that artefact stays reproducible. The measurement that replaces
it is `results/decode-kernels-512/`, captured on the matched workload (140-token oracle prompt,
context 512, one warm step, 65.6 °C, NPU 1 GHz, every call joined to its exact compiled source):

| row | ours (measured) | theirs (archived 46-step profile) | delta |
| --- | --: | --: | --: |
| device, ioctl wait | 142.34 | 137.11 | **+5.23** |
| host, all non-submit work | 27.91 | 15.48 | **+12.43** |
| **the two rows added** | **175.14** | **152.59** | |

Ours is one instrumented step, so its wall is not a 64-token median; theirs is the mean of the
`ref-profile` native-replay profiles, a different run from the 153.20 oracle. Both rows are
labelled, and the sums are exact for each artefact.

The earlier version of this table compared our one-thread in-kernel wall (29.43) with their
label sum including `CPU:E_62080_4` at 8.52 ms, concluded "+2.56, host at parity", and then
attributed ~13 ms to space "between the labels". That is withdrawn: on the matched workload the
host gap is **+12.43 ms**, and it is larger than the device gap. The capture's 6.34 ms
`outside attributed calls` row is **instrument cost**: with `CALL_TRACE` set, `replay_c` reads
three device counters twice per emitted call, and a host-only stub of exactly that loop costs
3.97–5.64 ms per 882 calls. The shipped path reads none of it and its glue is **1.45 ms**.

Host, same classes (ours from the capture; theirs from the same archived profile):

| class | ours | theirs | delta |
| --- | --: | --: | --: |
| elementwise (theirs includes `_swiglu_pack`) | 12.94 | 8.34 | +4.60 |
| quantise + dequantise | 3.25 | 1.02 | +2.23 |
| attention | 2.44 | 0.45 | +1.99 |
| reduce | 2.34 | 0.79 | +1.55 |
| GDN scan | 5.39 | 4.16 | +1.23 |
| outside attributed calls (capture probe, not product) | 6.34 | — | excluded |
| copies | 0.00 | 0.62 | −0.62 |

The class rows are a mapping, not a second total: their decode loop runs inside one C function,
so they have no like-for-like "outside calls" row. The measured gap is +12.43; the rows are
candidate buckets and none is banked.

**Attention is not the lever.** A capacity-scaling estimate predicted ~60 ms for the serial
decode attention at context 512; the capture measures `rockchip_attn_1_512` at **2.44 ms for
8 calls**. The pilot's apparent 92.6 ms "unclassified" was the instrument's slow mode: the same
code read 175.14 ms in the capture and 243.99 ms in the pilot trial, and identical short-probe
arms spread 18–33% in `step1c/null-cool.log`. Subtraction from a noisy wall is not an
attribution, which is why the per-call capture was run before acting on it.

### The 4-way split of those kernels: reverted, verdict unproven

The seven 512-context kernels with a provably disjoint split (11.58 ms of the capture's in-kernel
host) were split four ways and compared in one process against an arm meant to be untransformed. That
run's control was not untreated: in `ab-thread-split.log` the **base arm itself reports transform
hits** (`hits {'E_1024_4': 2, 'E_262144_4': 2, 'E_3072_3': 1, 'E_8192_4': 1}` on the parity base arm
and on every base arm), so the comparison was treated against treated and its base/split ratios say
nothing about the split.

The only run with a clean control is `ab-thread-split-3.log` (`HITS {}` on every base arm, parity
`BITWISE EQUAL`, **5 valid pairs, median 0.932, wins 0/5**). It was taken while the `wfe` dispatch
stall was live — a 4-group dispatch cost 150.3 us, now 0.61 us (`split-bench/pool_cost.c`). These
kernels are 60–258 µs and are called 24× per token, so that run measured the dispatcher, not the
split. **The split's in-model effect is unproven, not refuted**; the entries are reverted and
`test_thread_split_512.py` asserts they stay out.

That leaves the host floor at **~161–166** only as a projection from the per-kernel 1.62–1.83x ratios
(`split-bench/bench_kernel.py`) applied to the call counts, not as a measured floor, and not as a
lever that has been closed. Removing the reference's structural fusions is what puts the projection
inside that range.

## 4b. Two CPU states, and why a null was required first

`oracle-null-c` timed 20 identical arms with every sample inside 68–72 °C, the governor at
`performance`, `scaling_cur_freq`/`scaling_max` both 2256000, and cooling state 0. They still
split into two groups:
| arm | decode ms | quantise | sync | dequantise | unclassified | submit |
| --- | --: | --: | --: | --: | --: | --: |
| fastest | 186.6 | 1.57 | 1.08 | 1.72 | 39.5 | 142.7 |
| slowest | 247.1 | 4.06 | 1.98 | 3.39 | 93.6 | 144.1 |

The CPU-side terms move **2.4×** while the NPU submit moves 1%. The only field that reports the
delivered clock is the requested one, so this state is invisible in sysfs. A fixed dependent-FMA
probe measures it: 6.89–7.13 ms across ten samples (**3.5% spread**), against a 2.4× change
between states. Pairs are therefore accepted only when both arms are within 10% on that probe.
That is why only 3 of 10 pairs from that run were valid, and why no baseline from it is quoted.

This also bounds what the 175.14 capture means: it is the fast state, not a universal decode
time. Any optimization must be measured with both arms in one calibration state.

**And the state is the memory path, not host contention and not temperature.** `ab-cpu-null.py` ran
20 identical arms: the wall moved 176 -> 248 ms while **thread CPU moved 36 -> 109 ms in lockstep**
(spread 36% wall, 123% CPU, `plan.md`). A descheduled thread accrues no CPU time, so preemption
cannot produce that: the same instructions execute ~3x slower, and an L2-scan bound on the DTIM may
slow the thread *and* the chip's other memory clients. Temperature is not the trigger either —
`decode-kernels-sync-cool` traced at **59.2 °C** and `-cool2` at **61.9 °C**, both slow, while the
fast capture ran at 65.6 °C. Captures therefore gate on the streaming-read probe, not on the clock or
the temperature: **>= 15 GB/s on both sides of the step**, recording `mem_gate_gbs` and
`mem_after_gbs`; a run that is not `fast` is not a baseline.

The probe ranges behind that gate are one set, and they must be quoted as one set:

| probe | reading | range across the sources |
| --- | --- | ---: |
| streaming read, idle/fast state | ~18.5 GB/s, 2.4% spread | **17–19 GB/s** |
| streaming read, slow state | 5.8–8.9 GB/s | **5.8–8.9 GB/s** |
| compiled dependent-FMA | fast 5.4, slow 6.8 ms | **5.4–6.8 ms** |

The cache-resident FMA probe moves only 1.26x between states, which is why it is the pair-acceptance
test (within 10%) and not the state gate; the streaming probe moves ~3x and is the gate.


## 5. The one structural delta that stands: submits

283 submits/token against 203. Their 203 is `STORE:ROCKCHIP` 151 + `STORE:ROCKCHIP:1` 52 in
`results/ref-profile/report.json` (`captured_calls.decode`); ours is `decode-kernels-512/capture.json`.
The split into groups is exact:

| group | ref | ours | delta |
| --- | --: | --: | --: |
| gate/up, one `n=18432` vs two `n=9216` | 32 | 64 | **+32** |
| GDN recurrent group, one `n=12352` vs `8192+4096+64` | 24 | 72 | **+48** |
| ffn-down `n=2560,k=4096` | 96 | 96 | 0 |
| ssm_out `n=2560,k=1024` | 32 | 32 | 0 |
| lm-head `24384` vs `24576` | 10 | 10 | 0 |
| `10240` + tail | 9 | 9 | 0 |
| **total** | **203** | **283** | **+80** |

`12352 = 8192 + 4096 + 32 + 32` exactly, so the reference folds qkv, gate, **and** alpha/beta into one
submit per GDN layer. That is the larger half of the delta and it is one group, not two.

**But the count is not where the device time is.** Summing each class's ioctl time over one token
(ours: `results/decode-kernels-512/capture.json`, the matched 140-token/512 step; theirs:
`results/ref-profile/report.json`, the 46-step native profile, per-token means from `ms / 46`):

| class | ours | theirs | delta |
| --- | --: | --: | --: |
| **`2560×4096`, 96 calls** | **38.54** (401.4 µs/call) | **33.96** (353.7 µs/call) | **+5.72** |
| gate/up, 64 × `9216×2560` vs their 32 × `18432` | 49.44 (772.5 µs) | 48.38 (1511.9 µs) | +1.06 |
| ssm_out 32 × `2560×1024` | 3.47 (108.4 µs) | 3.20 (99.9 µs) | +0.27 |
| lm_head 10 × `24576` vs `24384` | 20.27 (2027.0 µs) | 19.64 (1963.8 µs) | +0.63 |
| `10240` × 8 + tail `2560×2560` | 6.78 (7 + 1 calls) | 7.15 (846.8 µs + `4480` 0.378) | −0.17 |
| **device total** | **142.34** | **137.11** | **+5.23** |

Every class and the total are a **single value recomputed from `ref-profile/report.json`** as
`ms / calls × calls-per-token / 46`. `ref-calls.jsonl` is a per-geometry reconstruction from a
different run: it reads 136.57 ms of device in total, and it does not enter this table. One reference
artefact, one number per row.

The `24576×2560` mean of **1963.8 µs** is the row recorded under `ROCKCHIP:1:` (the 368-call,
10-per-token label); its `ROCKCHIP:` twin is 2990 calls, which over 46 steps is 65 calls/token and is
not this model's 10, so it does not enter the table. `10240` is **846.8 µs** (368 calls / 46 = 8 per
token), from the single `ROCKCHIP:rockchip_int8_1_10240_2560` row.

So the 80 extra submits are worth about **2.1 ms of device** (1.06 + 1.00), more than a third of the
5.23 ms device gap, on the assumption that the reference's wide call is the fast one; if it instead
streams at our narrow call's ~772 us per 1.5 GB submit share, grouping them would cost that much
device. Grouping is otherwise a *host* lever — one sync pair and one quantise per shared row instead of
two or three. `2560×4096` is the largest single device row at **38.54 of 142.34 ms (27%)** and
**+5.72 ms against the reference's 33.96**; it is not 83% of the gap. The row has the same geometry,
call count and 10.49 MB of weights per GEMM, and streams at **26.1 GB/s against a 29.8 GB/s reference
and the 33.79 GB/s ceiling** (310 µs per GEMM). At 96 submits of 3.5 MB each the per-submit excess is
`+53 µs`, a `+5.1 ms` projection against the measured +5.72.

A two-point fit over our own shapes separates the per-submit fixed cost from the streaming rate, using
the same `decode-kernels-512` rows: 5.24 MB of weights per submit (`2560×1024`) at 108.6 µs and
125.83 MB per submit (`24576×2560`) at 2027.0 µs give **≈25 µs fixed + 62.9 GB/s**. The implied rate is
above the 33.79 GB/s bus, so the two-point model is not physical at these weights: a per-submit
streaming rate near the bus leaves the long `24576` submit unmoved, and the same model puts
`2560×4096` at 359 µs against the measured 402 µs and over-predicts `8192×2560` (693 vs 687),
`9216×2560` (776 vs 772) and `10240×2560` (859 vs 847). Only `2560×4096` sits clearly above the line,
by ~44 µs. Treat the ~25 µs as an order of magnitude, not a measurement. What the fit does say is that
every submit carries a fixed cost that is not bandwidth, and that `2560×4096` is the one shape with
an excess on top of it. That is the quantity `probe_down_cores.py` varies, by running the same
`n=2560, k=4096` GEMM as one task on one core (`n` fits the 4096 per-core limit) instead of three tasks
of 864.

## 6. Per kernel, where the same shape exists in both trees

| shape | ours (matched 512 step) | theirs (`ref-profile`, `ms / calls`) | note |
| --- | --: | --: | --- |
| `2560×4096` | **401.4 µs submit** (96 calls, 38.54 ms) | **347.9 µs** (33.96) | **+5.72 ms**, the largest device row (27% of our 142.34) |
| `9216×2560` × 64 | 759.1 µs | 756.4 µs (`18432` × 32 total 48.38 ms) | different width and 1 call vs 2; totals 48.59 vs 48.38 |
| GDN `8192`×24, `4096`×24, `64`×24 | 672.1 / 345.5 / 26.7 µs | 1032.4 µs (`12352`×24) | totals 25.06 vs 24.78; theirs is one submit per layer |
| `24576×2560` × 10 | 2027.0 µs | 1963.8 µs (`24384`) | ours 20.27 ms vs theirs 19.64 |
| `2560×1024` × 32 | 108.6 µs | 99.9 µs | ours 3.47 ms vs theirs 3.20 (both rows summed) |
| `10240×2560` × 8 (7 + 1) | 846.9 / 848.4 µs | 846.8 µs | ours 6.78 ms vs theirs 6.77; the two rows summed, one size |
| `rockchip_attn_1_512` × 8 | **305 µs/call, 2.44 ms total** | 55.6 µs/call, 0.45 ms | not like-for-like: our label includes the reduce they split out |
| `rockchip_scan_simd_1_32_1_128_128_1` × 24 | 224.7 µs/call, 5.39 ms | 173.5 µs/call, 4.16 ms | GDN scan |
| `E_62080_4` × 1 | 404.8 µs | 371.2 µs | they split the vocabulary-wide sampler across labels; ours is one kernel |

The fused-call wall and the submit bracket are different quantities: the wall contains host work, the
bracket only the blocked ioctl. Quote whichever the claim is about.

**Theirs is `ref-profile/report.json`**, per-token means of `ms / calls / 46`; our rows come from
`results/decode-kernels-512/capture.json` (one warm step, one call per segment, 65.6 °C, NPU 1 GHz,
every call joined to its exact compiled source). `ref-calls.jsonl` is not used in this table: its
per-geometry means differ (2082 us for `24576` against the row's 1963.8) and its device total is
136.57 against 137.11. The older `results/superseded/decode-kernels-prefix/MANIFEST.md` is history:
its timing column came from a different, contaminated run and is not used.

**An isolated attention estimate was wrong by ~25×.** `CAP` scaling predicted ~60 ms for the
serial decode attention at context 512; the capture measures 2.44 ms. The prediction came from
subtracting a noisy wall, which is exactly the error `mistake.md` M69 warns about.

## 7. Banked, by timing (pre-fix path)

189.8 → 170.76 ms (−10.0%):

| change | gain | evidence |
| --- | --: | --- |
| word-load rewrite | −3.1 | 25/28 ABBA pairs |
| skip the never-selected zero pad | −8.6 | 21/28 ABBA pairs |
| greedy sampling at temperature 0 | −10.0 | CPU 186.07 → 175.11, structural |
| SIMD argmax | −0.1 | same index as the reference kernel |
| `ssm_alpha`+`ssm_beta` fusion | −0.35 | 48 → 24 submits |
| `cpu_profile` bypass | CPU only | 174.20 → 167.96 |
| args-buffer reuse | CPU only | 175.01 → 173.92 |

None of these was numerically verified at the time: the gate hashed zeros (`mistake.md` M98). They are
timing results and must be re-checked against the working gate.

## 8. Rejected, with the measurement that rejected it

| lever | verdict |
| --- | --- |
| one task instead of three for `2560×4096` | **refuted**: same GEMM as 1 task on 1 core is **950.5 µs submit** (11.0 GB/s) against **405.7 µs** as 3 tasks (25.8 GB/s) — 2.34× slower, so the column split is *required* to reach the bus, and is not the cause of the 402 vs 348 µs per-submit gap. `probe_down_cores.py`, 60 reps |
| qkv+gate at `n=12288` | −0.71 ms decode for **+15–22% prefill** (1,180 → 1,361–1,458 ms, 4 ABBA runs) |
| gate/up at 128 rows (`n=19456`) | **+14.7% prefill**; a 12,288-wide call at m=128 is 14% slower than two calls |
| `PAYLOAD_REUSE` | **never tested** — the flag guarded `_row_key`, which returns `None` unconditionally (M100) |
| `WORD_LOAD` as the cause of zero logits | both arms zero; the cause was the fp16 ABI (M99) |
| `weight[idx]` as a capture-safe gather | in-model it emits the same O(vocab) mask, 1.66 vs 1.59 ms |
| `custom_kernel` / `prog.call` for the embedding gather | 640–782 / 489 ms per token: the graph root defeats capture (M96, M97) |
| four-way split of elementwise kernels | ratio 1.0031 over 12 pairs — 8–97 µs gathers do not scale. (This is the 128-token-name family, not the seven 512-context kernels of §4, whose A/B is unproven rather than refuted) |
| norm+quantise fusion | 0.66 ms modelled (0.39% of the wall), below the 1.5–4.6% instrument floor |
| swiglu→quantise fusion | 0.83 ms modelled; `gated_activation` is already one fused kernel |

## 9. Open

Measured gap at the matched workload: **+22.55 ms** (175.14 vs 152.59 archived profile). (Replacing
the capture's *kernel-level* attention row with the post-change 0.898 gives a **+16.1** gap —
142.34 + 26.36 vs 152.59 — but that mixes a `split3` row into the `decode-kernels-512` capture and
is an arithmetic exercise, not a measurement.) Every row below is a candidate bucket, not a banked
win.

| item | size | next measurement |
| --- | --: | --- |
| device `2560×4096` (96 submits) | +5.72 | per-submit envelope vs theirs on identical inputs; one-core and register hypotheses are already refuted |
| host elementwise chain | +4.60 | in-model ablation of the 24-block chain; norm+quantise fusion is the reference's shape |
| host between calls (shipped glue) | +0.55 | `replay_c` glue is 1.45 ms; a native token loop is a structural change, not this row |
| thermal control | 4× CPU | any timed sample at/over 74 °C is rejected; the trip is 75 °C with cpufreq cooling devices |
| host quantise + dequantise | +2.23 | 3.25 ms over 283 calls (~11.5 µs/call); fewer or grouped calls |
| host attention | +1.99 | 305 vs 55.6 µs/call; the kernel is 0.898 ms post-change (`split3`), but the split's wall A/B is `INCONCLUSIVE, NOT APPLIED` (`ab-attn-decode-2.log`) |
| host reduce | +1.55 | per-kernel rows in the capture |
| submits 283 → 203 | ~0.5 device + host | decode-only grouping; prefill measured +15–22% for the `n=12288` variant (section 8) |
| baseline validity at 512 | — | A/A null, five ABBA rounds, valid pairs inside one NPU bucket |

**Bound:** closing every measured host row (+12.43) leaves **16.11 ms** — the device rows (+5.23),
plus quantise/sync/dequantise (+1.92), which are host CPU inside a fused call and also uncovered,
plus ~9 ms the class table does not cover. Closing every device row and every host bucket still
leaves ~7.2 ms. Neither side alone reaches 153.20; both must move.
