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
(175.14 vs 243.99), which is why no 512 run is a baseline until the A/A null passes.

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
## 3. Theirs by component (1700-call profile blocks)

Median over the nine 1,700-label decode blocks in `ref-calls.jsonl`:

| component | ms |
| --- | --: |
| device (ROCKCHIP labels) | 136.62 |
| CPU (all labels) | 26.32 |
| copies | 0.59 |
| **sum** | **163.52** |
| their harness wall, *different run* | 153.20 |
| **unexplained** | **+10.32** |

**This document previously called that +10.32 a 1.65× pool concurrency and derived a "16.0 ms host
wall". That is withdrawn.** `rockchip_replay.py` emits the timers around each call **sequentially** in
one straight-line C function, and the JSONL samples are not captured by the same decode window as the
153.20 ms rate (the native decode loop accumulates `profile_ns` without emitting rows). Subtracting one
run's labels from another run's wall establishes neither host wall nor pool speedup. The 10.32 ms is an
**unexplained discrepancy between a profiled run and an unprofiled run**, and no cross-tree host claim
is made from it.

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

### The 4-way split of those kernels was measured and rejected

The seven 512-context kernels with a provably disjoint split (11.58 ms of the capture's in-kernel
host) were split four ways and compared against a genuinely untransformed control in one process.
Parity was exact — prefill+decode digests `BITWISE EQUAL` — but the split lost **7 of 8 pairs,
median base/split ≈ 0.85**. These kernels are 60–258 µs and are called 24× per token, so a
four-way `rkpool` handoff per call costs more than the parallelism returns. The entries were
reverted; `test_thread_split_512.py` keeps the evidence and asserts they stay out.

That removes the cheapest host lever: without the reference's structural fusions the host floor
is ~161–166, not ~158.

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

**And the state is host contention, not temperature.** Four busy host threads move the compiled
probe from **5.37 to 6.76 ms** (ratio 1.259) — and every slow capture recorded **6.73–6.87**.
`decode-kernels-sync-cool` traced at **59.2 °C** and `-cool2` at **61.9 °C**, both slow, while the
fast capture ran at 65.6 °C: temperature is not the trigger. The 4× hit on 60 µs kernels against
a 26% hit on a 5 ms spin loop is preemption — one scheduling gap costs a small kernel its whole
duration. Captures now wait for `cal ≤ 6.0` and record `cal_gate_ms`, `cal_ms` and `cpu_state`;
a run that is not `fast` is not a baseline.


## 5. The one structural delta that stands: submits

283 submits/token against 203. Derived from the same 1,700-label blocks, and it is exact:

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
(ours: `results/decode-kernels-512/capture.json`, the matched 140-token/512 step; theirs: the
median `ROCKCHIP:` label per geometry from `ref-calls.jsonl`, summed across IOMMU domains):

| class | ours | theirs | delta |
| --- | --: | --: | --: |
| **`2560×4096`, 96 calls** | **38.54** (401.4 µs/call) | **33.77** | **+4.77** |
| gate/up, 64 × `9216×2560` vs their 32 × `18432` | 48.59 (759.1 µs) | 48.32 (756 µs) | +0.27 |
| GDN group: 24×`8192` + 24×`4096` + 24×`64` vs 24×`12352` | 25.06 | 24.51 | +0.55 |
| lm_head 10 × `24576` vs `24384` | 20.03 (2003 µs) | 19.61 | +0.42 |
| ssm_out 32 × `2560×1024` | 3.25 (101.6 µs) | 3.22 | +0.03 |
| `10240` × 8 + tail `2560×2560` | 6.87 | 7.14 | −0.27 |
| **device total** | **142.34** | **136.57** | **+5.77** |

The per-class reference column is `ref-calls.jsonl`; the two-row table above uses
`ref-profile` (137.11). Those two reference artefacts differ by **0.54 ms** on device, so the
totals here and there differ by that much. Rows are not added across tables.

So the 80 extra submits are worth about **0.8 ms of device** (0.27 + 0.55). Grouping them is a
*host* lever — one sync pair and one quantise per shared row instead of two or three — and it
cannot be sold as a device win. **83% of the device gap is one shape**: our `2560×4096` is
401.4 µs against their 352 µs at identical geometry, call count and 10.49 MB of weights per call —
**26.1 vs 29.8 GB/s against the 33.79 GB/s ceiling** (310 µs). At 96 calls that is `+49 µs × 96 =
+4.7 ms` per token.

A two-point fit over our own shapes separates the per-call fixed cost from the streaming rate: 2.62 MB
(`2560×1024`) at 128 µs and 62.9 MB (`24576×2560`) at 2082 µs give **≈43 µs fixed + 30.9 GB/s**
(30.9 GB/s = 91% of the bus). The fit is coarse — it under-predicts `2560×4096` by 19 µs (5%) and
`8192×2560` by 78 µs (11%) — so treat the ~43 µs as an order of magnitude, not a measurement. What it
does say is that the streaming rate is already near the bus and every submit carries a fixed cost that
is not bandwidth. That is the quantity `probe_down_cores.py` varies, by running the same
`n=2560, k=4096` GEMM as one task on one core (`n` fits the 4096 per-core limit) instead of three tasks
of 864.

## 6. Per kernel, where the same shape exists in both trees

| shape | ours (matched 512 step) | theirs | note |
| --- | --: | --: | --- |
| `2560×4096` | **401.4 µs submit** (96 calls, 38.54 ms) | **352 µs** (33.77) | **+4.77 ms**, 83% of the device gap |
| `9216×2560` × 64 | 759.1 µs | 756 µs (`18432` × 32) | different width; totals 48.59 vs 48.32 |
| GDN `8192`×24, `4096`×24, `64`×24 | 672.1 / 345.5 / 26.7 µs | 1032 µs (`12352`×24) | totals 25.06 vs 24.51; theirs is one submit per layer |
| `24576×2560` × 10 | 2003 µs | 1964 µs (`24384`) | 20.03 vs 19.61 |
| `2560×1024` × 32 | 101.6 µs | 99.9 µs | 3.25 vs 3.22 |
| `10240×2560` × 8 | 831.7 µs | 847 µs | 6.65 vs 6.76 |
| `rockchip_attn_1_512` × 8 | **305 µs/call, 2.44 ms total** | 34 µs/call, 0.45 ms | not like-for-like: our label includes the reduce they split out |
| `rockchip_scan_simd_1_32_1_128_128_1` × 24 | 224.7 µs/call, 5.39 ms | 4.16 ms total | GDN scan |
| `E_62080_4` × 1 | 405 µs | 8524 µs | theirs pays a vocabulary-wide sampler here; ours is faster |

The fused-call wall and the submit bracket are different quantities: the wall contains host work, the
bracket only the blocked ioctl. Quote whichever the claim is about.

**These rows come from `results/decode-kernels-512/capture.json`** (one warm step, one call per
segment, 65.6 °C, NPU 1 GHz, every call joined to its exact compiled source). The older
`results/superseded/decode-kernels-prefix/MANIFEST.md` is history: its timing column came from a
different, contaminated run and is not used.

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
| one task instead of three for `2560×4096` | **refuted**: same GEMM as 1 task on 1 core is **950.5 µs submit** (11.0 GB/s) against **405.7 µs** as 3 tasks (25.8 GB/s) — 2.34× slower, so the column split is *required* to reach the bus, not the cause of the 402 vs 352 µs gap. `probe_down_cores.py`, 60 reps |
| qkv+gate at `n=12288` | −0.71 ms decode for **+15–22% prefill** (1,180 → 1,361–1,458 ms, 4 ABBA runs) |
| gate/up at 128 rows (`n=19456`) | **+14.7% prefill**; a 12,288-wide call at m=128 is 14% slower than two calls |
| `PAYLOAD_REUSE` | **never tested** — the flag guarded `_row_key`, which returns `None` unconditionally (M100) |
| `WORD_LOAD` as the cause of zero logits | both arms zero; the cause was the fp16 ABI (M99) |
| `weight[idx]` as a capture-safe gather | in-model it emits the same O(vocab) mask, 1.66 vs 1.59 ms |
| `custom_kernel` / `prog.call` for the embedding gather | 640–782 / 489 ms per token: the graph root defeats capture (M96, M97) |
| four-way split of elementwise kernels | ratio 1.0031 over 12 pairs — 8–97 µs gathers do not scale |
| norm+quantise fusion | 0.66 ms modelled (0.39% of the wall), below the 1.5–4.6% instrument floor |
| swiglu→quantise fusion | 0.83 ms modelled; `gated_activation` is already one fused kernel |

## 9. Open

Measured gap at the matched workload: **+22.55 ms** (175.14 vs 152.59 archived profile).
Every row below is a candidate bucket, not a banked win.

| item | size | next measurement |
| --- | --: | --- |
| device `2560×4096` (96 calls) | +4.77 | per-call envelope vs theirs on identical inputs; one-core and register hypotheses are already refuted |
| host elementwise chain | +4.60 | in-model ablation of the 24-block chain; norm+quantise fusion is the reference's shape |
| host between calls (shipped glue) | +0.55 | `replay_c` glue is 1.45 ms; a native token loop is a structural change, not this row |
| thermal control | 4× CPU | any timed sample at/over 74 °C is rejected; the trip is 75 °C with cpufreq cooling devices |
| host quantise + dequantise | +2.23 | 3.25 ms over 283 calls (~11.5 µs/call); fewer or grouped calls |
| host attention | +1.99 | 305 vs 34 µs/call; `attn.c` already has a 4-way head split behind `SPLIT_DECODE`, needs a paired A/B |
| host reduce | +1.55 | per-kernel rows in the capture |
| submits 283 → 203 | ~0.8 device + host | decode-only grouping; prefill measured +15–22% for the `n=12288` variant (section 8) |
| baseline validity at 512 | — | A/A null, five ABBA rounds, valid pairs inside one NPU bucket |

**Bound:** closing every measured host row (+12.43) still leaves ~4.6 ms of device against the
target, and closing every device row still leaves ~16.7 ms of host. Neither side alone reaches
153.20; both must move.
