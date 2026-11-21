# Plan — reach 153.20 ms/token on Qwen3.5-4B decode

> **Current state — the status paragraph below is the pre-159 plan and is historical.**
> Certified decode was **159.295 ms/token** (`steady-clean8`); the two bitwise-gated groupings
> (gate/up `18432`, GDN `12352`) now measure **158.021 ms/token** (`steady-fused2`, trials
> 158.02/158.14/157.86, `problems []`, 12,789 = 203x63 submits, `valid True`). A same-session control
> now has a **valid** control: `steady-nofuse4` measured **160.505** (160.50/160.30/161.34,
> `problems []`, cooled start 51.8 C), so the groupings are worth **-2.484 ms (1.0157x)** on a valid
> pair. An earlier control (159.736) was invalid on a thermal trip. **The validated reference is 157.345 ms/token**,
> not 153.20: `candidate-retime-20261117-qwen35-4b` (`timing_validity=PASS`, 1+3, ctx 512,
> `taskset 4-7`) measured 6.3555 tok/s median on the same clock basis. Against it, 158.021 is
> **+0.676 ms (1.0043x)** on our certified 3+3, and **+0.923 ms (1.00586x)** protocol-matched
> (1+3, ctx 512, 128 prompt / 64 gen: ours 6.3184 tok/s, 158.268). Reproducing the reference's own
> recorded argv today gave 5.9992 tok/s, but at 77.6-83.2 C against the artifact's 69.3-76.7 C, so the
> published number is state-dependent (ref-repro/benchmark.json). The temperature-matched pair is
> **157.806 vs 157.344 = +0.462 ms (0.29%)**, which is inside our own run-to-run spread (6.3184 vs
> 6.3369 = 0.29%) and the artifact's own trial spread (0.54%): the two are indistinguishable at this
> protocol. A same-session ABBA confirms the direction: we measure 6.3371/6.3326 tok/s against the
> reference runner's 5.9945/5.9747 (ratios 1.05714/1.05989), so the published 157.344 does not
> reproduce for its own runner today while ours holds 157.8-157.9 at 58-78 C. The paired same-shape test (`results/shape-pair/abba.log`) also has the
> reference runtime at 409.1/409.6 us against our 406.4/407.2, i.e. at parity; the 153.20 figure was
> a headline-table number (mistake.md M134). The causal decomposition, with the
> artefact behind every number, is `docs/rknpu/results/gap-causes.md`. The 175.14 figure quoted
> below is a pre-split capture and is not the current number.

**Status: no decode speedup is banked. The 4-way split of seven 512-context CPU kernels was measured
and then reverted, but its A/B verdict is *invalid*, not refuted: in `results/ab-thread-split.log` the
control arm also fired the transform (`hits {'E_1024_4': 2, 'E_262144_4': 2, 'E_3072_3': 1,
'E_8192_4': 1}` on the base arm), so the run compared two treated arms; the only clean run
(`results/ab-thread-split-3.log`, control `HITS {}`, 5 valid pairs, median 0.932, wins 0/5) was taken
while the `wfe` dispatch stall was live, which is now fixed (`split-bench/FINDINGS.md`). The attention
head split is bitwise exact; its wall A/B is
`results/ab-attn-decode-2.log` — `VERDICT: INCONCLUSIVE, NOT APPLIED` — so the kernel-level change is
measured (2.465 -> 0.898 ms for 8 calls, `decode-kernels-fast3` vs `split3/capture.json`) and the wall
win is not. Decode baseline: **175.14 ms/token** (`decode-kernels-512/capture.json`, the single
baseline this plan quotes; the Status table's 176.38/173.19/174.34 are the warm-up phase of the same
workload, not competing baselines). The oracle-shaped benchmark, thermal A/A harness, strict
correctness gates and per-call source capture are implemented and host-tested, and the fused
`submit / quantise / sync / dequantise` split is now measured on hardware
(`results/decode-kernels-sync/`). No valid noise floor exists yet: the null
runs failed their thermal band, and a second 2.4× CPU state below the trip is instrumented but not
yet qualified.

## What is implemented (host-verified, no NPU run yet)

| piece | file | host check |
| --- | --- | --- |
| oracle workload (140 IDs, 64 outputs, EOS 248046) | `extra/rockchip/oracle-prompt.json` | ID digest and stop set pinned; `test_decode_measure.py` |
| timing boundary `(last − first)/63`, first output in TTFT | `extra/rockchip/decode_measure.py` | 7 unit tests, incl. early stop and ABBA pairing |
| benchmark + pilot + A/A null | `extra/rockchip/bench_llm.py`, `bench_replay_c.py` | CLI stub run end-to-end (no model) |
| strict gate: zeros/stale/wrong-token/bitwise | `extra/rockchip/decode_gate.py` | 50 tests incl. toy model; `--self-test` |
| per-call source + submit/task capture | `extra/rockchip/dump_decode_kernels.py`, `tinygrad/llm/kernels/replay_c.py` | real CPU replay joins transformed source |
| 4-way split of 7 decode kernels | `extra/rockchip/thread_split.py` | **reverted; verdict unproven** (A/B control was contaminated, clean run taken under the `wfe` stall); guard in `test_thread_split_512.py` |
| split parity + A/B harness | `extra/rockchip/ab_thread_split.py` | bitwise logits first, then ABBA with calibration gate |
| disjoint phase report | `extra/rockchip/reconcile_wall.py` | import + arithmetic tests |

Still outstanding on hardware: the pilot/baseline, the frozen strict references, and the NPU
source capture. None of those exists yet, so no target claim is made.

## Finish line

- **Decode ≤153.20 ms/token** in a clean end-to-end median of three measured trials after three
  warm-ups, with all trials reported. Generate 64 real greedy tokens, with the first token counted
  in TTFT and the remaining 63 intervals timed as `(last − first) / 63`, matching oNPU
  `onpu/token_timing.py`. Lock the checkpoint hash, exact templated prompt IDs (the oracle logged
  140), context 512, temperature-zero token selection, and stop policy. Use `bench_replay_c.py
  --oracle-prompt extra/rockchip/oracle-prompt.json`; plain `bench_llm.py --gen 64` still times
  64 additional model calls. The fixture was reconstructed offline with the archived worker tokenizer
  and checkpoint template; the historical log recorded the count, not the raw IDs.
- **Declare the timed thermal band, and do not mix bands.** This board's `thermal_zone0`
  `trip_point_0` is **75 °C** and the `cpufreq-cpu4/cpu6` cooling devices engage there. Measured
  across it: the CPU classes of one decode step run **4× slower** (elementwise 12.94 → 56.28 ms,
  scan 5.39 → 17.85, attention 2.44 → 13.98) while the NPU submit moves 5% (`decode-kernels-512`
  65.6 °C vs `decode-kernels-512b` 75.8 °C). The oracle's measured trials ended at **82.2–84.1 °C**,
  i.e. above the trip, so a like-for-like claim needs the reference re-run at the same declared
  band, or an explicit statement that the two numbers were taken on opposite sides of the trip.
- **No prefill regression.** Freeze a fresh, ABI-correct baseline under the usual 128-input/64-output
  3+3 protocol as well. Prefill keeps the same route, submit/task counts and output; paired TTFT
  must show no slowdown beyond the predeclared A/A noise band. Check the oracle-shaped prefill too.
- **Correctness.** Keep `LOGITS_OUT` on the real `Transformer.forward` for diagnostics; assert the
  expected shape, finiteness, nonzero logits, repeatability and sensitivity to a changed prompt.
  Negative controls must fail: inject all-zero logits, replay a stale result after changing the
  prompt, and force a wrong greedy token. Use fresh paired artifacts, require the comparison to run,
  and require 64/64 greedy token agreement with the frozen correct fused path on the reference
  prompt, plus the existing 16-token stock smoke and a fresh stock prefill cross-check with
  `logits_gate.py`. Exercise the **actual** greedy production route as well as the logits hook;
  the latter uses NumPy argmax and cannot certify a new replay loop by itself. For scheduling-only
  changes require bitwise logits on the same inputs and positions; fused-vs-stock logit distance
  remains diagnostic.
- **Artifacts.** Every timed kernel has exact compiled `.c` source(s), with a per-kernel table
  (calls/token, ms/token, µs/call, submit ms, non-submit ms), class rollup, two-sided per-token
  breakdown and wall reconciliation. File counts come from the trace, not a hard-coded target.

## What the evidence actually supports

| Measurement                 |                        Ours | oNPU reference |      RKLLM |
| --------------------------- | --------------------------: | -------------: | ---------: |
| Oracle-shaped 64 outputs    |        not yet a valid run |    6.525 tok/s |          — |
| Published 128/64 decode     |                           — |     6.48 tok/s | 6.22 tok/s |
| Local matched step, ctx 512 |  175.14 ms (one warm step) |              — |          — |
| Same capture at 75.8 °C     | 287.57 ms (CPU throttled)  |              — |          — |
| Local trial, ctx 512        | 243.99 ms (invalid flag)   |              — |          — |
| Local short probe, ctx 160  |             175.45 ms/token |              — |          — |
| Archived 128/64 3+3, ctx 208 |            197.36 ms/token |              — |          — |

Result paths in this plan are relative to `docs/rknpu/results/`. The short probe
(`step1b/wall-fused.log`) used fixed token IDs at context 160 and logged 142.46 ms of ioctl
wall and 35.71 ms of caller CPU; some caller CPU is inside the ioctl bracket, so those two do
not add to an exclusive bucket. The archived `par-quant` run is 76.7–78.5 °C, 307 submits/token,
with no pinned source or greedy correctness evidence; it is history, not a baseline.

- **Oracle:** `threadsplit/ref-oracle.log`, 1+3, context 512, measured trials ending at 82.2–84.1 °C.
  Its rounded rate converts to about 153.26 ms/token; **153.20 remains the acceptance target**,
  not a more precise reconstruction of the log. The published row is from `~/oNPU/benchmark.md:1179`
  (oNPU adaptive governors, RKLLM published maximum clocks).
- **Matched-shape capture (the usable measurement):** `decode-kernels-512/` — 882 calls, 55 exact
  source joins, attribution **PASS**, prompt 140 IDs, context 512, one warm step at 65.6 °C, NPU
  1 GHz: **wall 175.14 ms**, **submit 142.34 ms** (283 submits, 801 tasks), in-kernel host
  **26.46 ms**, outside the attributed calls **6.34 ms**. The 6.34 is **capture overhead**: with
  `CALL_TRACE` set, `replay_c` reads three device counters twice per call, and a host-only stub of
  that loop costs 3.97–5.64 ms per 882 calls. Shipped glue is 1.45 ms, so the shipped-equivalent
  host is **27.91 ms** and the shipped-equivalent wall ≈ **170.25 ms** in this board state.
- **Host is not at parity.** Against the archived reference profile (`ref-profile/report.json`,
  46 native replay steps, different run): device 142.34 vs 137.11 (**+5.23**), host 27.91 vs
  15.48 (**+12.43**). Same-class table below. The earlier "+2.56 host, near parity" compared our
  one-thread in-kernel wall with their label sum, which includes an 8.52 ms vocabulary row; it is
  withdrawn, as is the "+17.32" that treated the capture's own probe cost as glue.
- **The slow state is the memory path, not contention and not temperature.** `ab-cpu-null.py`
  ran 20 identical arms: wall moved 176 -> 248 ms while **thread CPU moved 36 -> 109 ms in
  lockstep** (spread 36% wall, 123% CPU). A descheduled thread accrues no CPU time, so preemption
  cannot produce that: the same instructions are executing ~3x slower. The cache-resident compute
  probe sees only 1.26x (`cal` 5.4 -> 6.8 ms), which is why it was the wrong gate. A streaming-read
  probe measures the state directly: **17-19 GB/s at idle, 2.4% spread** (best of three), and
  the capture now gates on `>= 15 GB/s` on both sides of the step, recording `mem_gate_gbs` and
  `mem_after_gbs`. Two earlier explanations are withdrawn: the 75 C trip (real, but not required —
  a 59.2 C capture was slow) and host contention/preemption (refuted by the CPU-time ratio).
- **There is a second CPU state below the trip.** In `oracle-null-c` (every sample 68–72 °C,
  `scaling_cur_freq = 2256000`, `scaling_max = 2256000`, cooling state 0), arms split into two
  groups: one at 186.6 ms/token with quantise 1.57 / sync 1.08 / dequantise 1.72 / unclassified
  39.5 ms, another at 247.1 ms with 4.06 / 1.98 / 3.39 / 93.6 — a **2.4× CPU-side change while
  the NPU submit stayed flat (142.7–144.6)**. The reported clock is the *requested* clock, so no
  sysfs field exposes this state. It is now probed with a compiled, allocation-free dependent-FMA
  loop, whose readings span **5.4–6.8 ms** across capture states, and A/B pairs are accepted only
  when both arms are within **10%** on it. (A first Python-level probe was confounded by allocator
  state — 15.8–29.4 ms under load against 7 ms idle — and is replaced; the 2.4× state is read from
  the phase counters above, not from that probe.)
  The state is the memory path, not host contention: the CPU-time ratio (thread CPU 36 -> 109 ms with
  the wall) rules preemption out.
- **Consequence for the baseline:** 175.14 is a valid measurement *of the fast state*, and the
  null's ~230 is the slow state. Neither is "the" decode time until arms are paired within one
  calibration state. The 175.14 budget below is therefore conditional, and the null must report
  the fast-state pair count before any optimization is read.
- **Attention is not the lever at decode:** `rockchip_attn_1_512` is **2.44 ms for 8 calls**
  (305 µs/call) in the matched `decode-kernels-512` capture, not the 60+ ms a capacity-scaling
  estimate suggested. The generated capture, not subtraction from a noisy wall, is what settles it.
  After the change the same kernel reads 0.898 ms for 8 calls (`decode-kernels-split3/capture.json`).
  Its head split is **bitwise exact**: `ab_attn_decode.py` produced identical prefill+3-step
  digests on serial and split arms (`3b303d4b… 1bd29823… 40a0c10a… 938f0b8d…`), both
  `attn_native` import names resolved to the toggled object, and the emitted guard flipped
  `#if 0` → `#if 1`. **Timing was inconclusive and the split is NOT applied**: split arms read
  175.10–175.32 at cal 5.40 while serial arms read 196.5–279.8, and one round had split *slower*
  at 245.29 vs serial 279.76. A 2.44 ms kernel cannot move the wall 20–105 ms in either
  direction; the spread is arm state from the per-arm cache clears, not the flag. The run's own
  last line is `VERDICT: INCONCLUSIVE, NOT APPLIED` (`ab-attn-decode-2.log`).
- **Correct baseline:** the fused plan key includes the input dtype; fp16 uses `qz_row_h`
  directly. `step1b/gate-fused.log` records nonzero, deterministic, prompt-sensitive logits
  (`213c356584c3e4ef`), and `step1b/greedy-{fused,stock}.log` records 16/16 greedy IDs equal.
  The 405-case host quantizer check passed. Do not redo the cast optimization.
- **Device lead, not attribution:** `n=2560,k=4096` is **+5.72** ms/token across 96 submits
  (`ref-profile`, device 38.54 vs 33.96), ahead of grouped GDN (+1.00) and gate/up (+1.06). Label it
  by **geometry** until call sites are tagged; it is not a demonstrated `ffn_down`-only deficit.
- **Dump:** the old `decode-kernels/MANIFEST.md` is still incomplete (33 rows, 11 links missing).
  The new capture is the artefact; it fails closed on any call without a unique compiled source.

### Host, same classes (one warm step; ours 512, theirs archived 46-step profile)

| class | ours | theirs | delta |
| --- | --: | --: | --: |
| elementwise (theirs incl. swiglu pack) | 12.94 | 8.34 | **+4.60** |
| quantise + dequantise | 3.25 | 1.02 | **+2.23** |
| attention | 2.44 | 0.45 | **+1.99** |
| reduce | 2.34 | 0.79 | **+1.55** |
| GDN scan | 5.39 | 4.16 | **+1.23** |
| between calls, shipped segmentation | 1.45 | ~0.9 | **+0.55** |
| copies | 0.00 | 0.62 | −0.62 |
| **host total** | **27.91** | **15.48** | **+12.43** |

The capture's `outside attributed calls` row is **6.34 ms of measurement overhead, not glue**:
with `CALL_TRACE` set, `replay_c` reads three device counters twice per emitted call, and a
host-only stub of exactly that loop costs **3.97–5.64 ms for 882 calls**. The shipped path
(64 calls per segment, 14 segments) reads none of it and its glue is **1.45 ms** (null arms,
`outside_replay_per_token_ms`). The capture's wall 175.14 therefore contains ~6.3 ms the product
never pays; its per-kernel rows are valid, its wall is not a shipped wall.

The class rows are a mapping, not a second total. Treat +12.43 as the measured host gap and the
rows as candidate buckets; none is banked.

**The quantiser is already vectorised.** `qz_row` uses `vmaxq_f32` / `vcvtnq_s32_f32` with the
NaN-safe abs-max the scalar reference requires, and `qz_row_h` handles fp16 directly. So the
3.25 ms quantise+dequantise row is **per-call cost (283 × 11.5 µs), not missing SIMD**; a NEON
rewrite would change nothing and must not be proposed again. Only fewer calls (grouping) or
moving the work into a fused kernel can reduce it.

## Required budget (planning arithmetic, not predicted savings)

The nominal distance from the measured matched step to the target is **21.94 ms/token**
(175.14 − 153.20); replace it with the qualified baseline's distance once the A/A null passes.
Of that 175.14, ~6.3 ms is the capture's own probe cost, so the shipped-equivalent distance is
**17.05 ms** (170.25 − 153.20). Use same-window wall and exclusive submit intervals to budget
the remaining wall. Do not subtract caller CPU as well as ioctl wall.

| Illustrative scenario                       | Submit ms/token | Outside-submit ms/token allowed |
| ------------------------------------------- | --------------: | ------------------------------: |
| Keep the measured submit bracket            |          142.34 |                           10.86 |
| Recover the full 5.72 `2560x4096` delta     |          136.62 |                           16.58 |
| Match the archived reference profile (137.11) |        137.11 |                           16.09 |

Measured host is **27.91 ms**, so the target needs host to fall by **17.05** with our device, or
by **11.82** if device reached the archived profile's 137.11. Those two numbers are the whole
budget, and the host class table above sums to +12.43 — so **the device rows must also move
(+5.23) even if every measured host bucket were closed**. At our device, the archived reference's
own 15.48 ms host would still give 157.82. Submit grouping alone cannot fund it.

As a physical sanity check, the nominal INT8 weight stream (sum of `n × k × calls`) is
4.205 GB/token. At the 33.79 GB/s theoretical DDR peak this models **124.44 ms/token** of weight
traffic if it all comes from DDR; it is not measured traffic or an achievable device time.
Refresh this from the matched trace and measured bandwidth before a go/no-go decision.

### The 4-way split of the 512-context kernels: reverted, verdict unproven

`THREAD_SPLIT` is keyed by the 128-token kernel names, and no 512-context name is in it now. Seven
512-context names were identified in the capture and each was verified to have a splittable loop: the
loop matches `thread_split._FOR` exactly, its bound is a literal ≥ 8, and **every store to the output
buffer depends on the split loop variable** (aliases expanded). All 11 captured source variants
passed, and all transformed sources compiled.

The A/B run whose numbers follow is **not a comparison of treated against untreated**.
`results/ab-thread-split.log` reports transform hits on **both** arms — the parity base arm fired
`hits {'E_1024_4': 2, 'E_262144_4': 2, 'E_3072_3': 1, 'E_8192_4': 1}` and so did every base arm — so
the control contained the treatment. Its six rounds, kept only to show what that run measured:

| split | base | base/split |
| --: | --: | --: |
| 207.37 | 176.09 | 0.85 |
| 203.71 | 175.91 | 0.86 |
| 185.74 | 196.55 | 1.06 |
| 211.90 | 176.35 | 0.83 |
| 189.08 | 176.19 | 0.93 |
| 267.99 | 176.47 | 0.66 |

That is a treated arm against a treated arm, so it says nothing about the split.

The only clean run is `results/ab-thread-split-3.log`: control `HITS {}` on every base arm, parity
`BITWISE EQUAL`, **5 valid pairs, ratios 0.863 / 0.928 / 0.932 / 0.947 / 0.937, median 0.932, wins
0/5**. It was taken while the `wfe` dispatch stall was live — a 4-group dispatch cost **150.3 us**
against **0.61 us** after the fix (`split-bench/pool_cost.c`) — and these kernels are 60–258 µs, so
that run could not have measured the split either. **The split's in-model effect is therefore
unproven, not refuted.** The seven entries were removed from `THREAD_SPLIT`;
`test_thread_split_512.py` asserts they stay out while keeping the transform/compile evidence
reproducible.

Two facts from the attempt are worth keeping:

- The **parity route works**: prefill+decode digests were `BITWISE EQUAL` on both runs
  (`3b303d4b…`, `1bd29823…`, `40a0c10a…`, `938f0b8d…`), so the transform is exact.
- Only **four** of the seven ever fired at runtime (`E_1024_4`, `E_262144_4`, `E_3072_3`,
  `E_8192_4`, per the HITS records of both runs); `E_2_16_32_4`, `E_8_32_4_4` and `r_16_32_4` never
  did in either run, so even the gross 11.58 ms was not reachable through this route.

What stands for the budget: the split's **~4.7 ms/token is a projection** from per-kernel ratios ×
call counts, and no host lever has been banked. The host floor of **~161–166** is that projection
applied to the host budget — arithmetic, not a measured floor, and it holds only if the split reaches
the kernels, which is unproven.

### Inside the fused INT8 Linear, measured (slot 5 exercised)

`results/decode-kernels-sync/` is the first capture with the sync timer live. One decode step,
283 fused calls, 69.3 °C (the slow CPU state — wall 272.6 ms, so the absolute values are ~2× the
65.6 °C capture; the shares are the measurement):

| component | ms | per call |
| --- | --: | --: |
| submit ioctl | 144.85 | 512 µs |
| quantise | 4.20 | 14.8 µs |
| **cache syncs (2/call)** | **2.30** | 8.1 µs |
| dequantise | 3.47 | 12.3 µs |
| unaccounted in the call (ctypes/entry) | 1.80 | 6.4 µs |
| **fused non-submit total** | **11.77** | 41.6 µs |

`4.20 + 2.30 + 3.47 + 1.80 = 11.77` exactly. So the fused wrapper's host cost is now fully
split: quantise 36%, dequantise 29%, syncs 20%, ctypes/entry 15%. Sync is a real 2.3 ms, not
the unexplained remainder it was; and none of the four is large enough to fund the 22 ms gap.

The capture's class rollup in the same state: elementwise 55.68, GDN scan 18.13, attention
13.68, reduce 8.86 — every CPU class scaled ~4×, which is the same slow-state signature, not a
new finding.

### The Q8_0 kernels: the unpack is NOT the cost (measured, refuted)

`E_80_32_64_4` (1 call, 1.57 ms) and `r_16_32_4` (24 calls, 34 us each) both read a Q8_0-packed
weight (34-byte blocks: fp16 scale + 32 int8) with scalar byte loads. The obvious fix was a
vectorised block reader, so it was built and measured **before** any attempt to wire it in:

```
values bitwise equal: True   max|diff| 0
norms bitwise equal:  True   max|diff| 0
unpack 256 x 2560 (the E_80_32_64_4 shape): scalar 0.27 ms, vector 0.23 ms (1.16x)
```

**A fully scalar byte-at-a-time unpack of the whole shape costs 0.27 ms against the kernel's
1.57 ms.** The unpack is ~17% of the kernel; vectorising it would save ~0.04 ms. The hypothesis is
refuted by direct measurement, and the vectoriser was not wired in.

What the remaining ~1.3 ms is: the **per-element mask/select** — four position comparisons
(`val1 < alu1 + {970,1940,2910,3880}`) and four byte selects per dequantised value — plus the fp16
stores. Replacing that needs a purpose-built kernel (hoist the mask, store with NEON), and that
needs the call site, which is still unattributed (see the three failed attribution methods below).

Method note: this is the same trap as the fills (M88). A component measured in isolation was
0.27 ms; the kernel it "explains" is 1.57 ms. Only the isolated number was ever going to be
available without attribution, and it does not support the change.

### fp16 KV cache: the win was the materialisation, not the dtype

`attn_native.attention` used to cast the whole concrete cache (`kv.float().contiguous()`), which
scheduled `E_262144_4`: 1,048,576 elements, 8 calls/token, **2.05 ms** in the fast capture.

Deleting only the cast measured neutral (`median 0.9771, wins 2/7`, `ab-attn-kv.log`) and was
reverted. The census (`docs/rknpu/results/attn-port/census.py`) shows why: deleting the convert
**replaced it with a copy**. `attention()` receives `assigned_kv = transpose(0,1)` of the
`(2,1,KVH,CAP,D)` buffer, so a flat bind materialises an fp16 copy of the same 1M elements. The
emitted source says which is which — the fp16 arm's `E_262144_4` is a 436-char load/store
(`__fp164 val2 = load; store`), the cast arm's is a 584-char convert, and **both run 8x/token**.
Removing a 2.05 ms convert and adding a ~2.4 ms copy is a null, which is what the wall showed.

The fix is the layout. At B=1, `(2,1,...)` and `(1,2,...)` are the same memory in the same order, so
passing `assigned_kv.transpose(0,1)` to the kernel makes the bind a pure view. One traced step per
candidate, same process (`attn-port/probe_layout.py`):

```
as-is           881 calls, 33 kernels, E_262144_4 x8
transpose back  873 calls, 32 kernels, no cache-element kernel
```

Census per arm, clean passes only (68-71 C, mem 17.5-18.5 GB/s):

| arm | 1M-element kernels/token | attention ms | instrumented total |
| --- | --: | --: | --: |
| fp16, no copy | **0** | 2.775 | **170.27** |
| fp32 + convert (our frozen path, not the reference's) | 8 (2.119 ms) | 2.446 | 171.87 |

Parity stays **bitwise equal** (prefill + 3 greedy steps, 4 digests; `attn-port/ab-fp16-nocopy.log`):
the copy was an identity operation, so deleting it cannot move a value. Shipped as `attn.c` fp16 K/V
plus `model.py` passing the untransposed cache. The isolated kernel bench (`attn-port/bench.py`)
shows the fp16 kernel is 4.3% *slower* than the fp32 one (335 vs 321 us, session output with no
artefact), so the saving is the removed pass, not the kernel. **The wall value of that saving is
unmeasured**: both `ab-fp16*.log` arms failed or barely passed the memory gate (1/6 valid pairs at
0.9992; the second all at 5.8-5.9 GB/s, its `.why-stopped` records that the gate never passed).

## Status

Decomposition provenance, one line: **our side is per-kernel** (`steady-census-plain.log`: 850 calls,
32 distinct kernels, 167.13 ms attributed of a 172.36 wall, reconciled to 4.33 ms), and the **cross-tree
per-name comparison is retracted** (M122: names do not fix geometry, and `E_2_16_32_4`/`E_1024_4` have no
reference artefact at all), so the reference side is class totals only (CPU 14.91 + NPU 138.0 = 152.9 of a
153.2 wall). Those are two different granularities and are not mixed.

This section and the two below were rebuilt after an edit accidentally truncated the file's tail;
every number is re-derived from the artefacts named here rather than restored from a copy.

Fast-state decomposition, `docs/rknpu/results/decode-kernels-fast3/` (140 oracle ids, ctx 512,
64.7 C, mem gate 18.5 -> 18.1 GB/s, one warm T=1 step, 283 submits / 801 tasks, probe 1.79 ms
excluded). Reference: `docs/rknpu/results/ref-profile/report.json` (46 replay steps, prompt 128,
per-token means; device total **137.106**, the canonical reference device row — the per-geometry
reconstruction from `ref-calls.jsonl` is the other artefact, and `decomposition-vs-ref.md` §5 keeps it
as its own cross-check, against the same 137.106). Target: the 153.20 ms oracle.

| class | ours | ref | delta |
| --- | --: | --: | --: |
| device (submit ioctl) | 142.506 | 137.106 | +5.400 |
| quantise (in fused) | 0.874 | 0.465 | +0.409 |
| cache syncs (2/call) | 0.826 | — | +0.826 |
| dequantise (in fused) | 1.236 | 0.551 | +0.685 |
| ctypes/entry residual | 0.489 | — | +0.489 |
| elementwise | 13.732 | 8.340 | +5.392 |
| GDN scan | 5.944 | 4.164 | +1.780 |
| reduce | 2.537 | 0.794 | +1.743 |
| attention | 0.898 | 0.445 | +0.453 |
| other / sampling | 0.085 | 0.098 | -0.013 |
| copies / embedding | 0.000 | 0.622 | -0.622 |
| **host total** | **27.886** | **15.479** | **+12.407** |
| instrument loop (not product) | 5.680 | — | — |
| **wall** | **176.38** (this capture's own single traced step) | **153.200** | **+23.2** |

`fast3`'s own conditions are 64.7 C with the memory gate 18.5 -> 18.1 GB/s, one warm T=1 step, 283
submits / 801 tasks, probe 1.79 ms excluded (56 rows, all seven classes). `split3` and `chained` each
carry 26 rows — no elementwise and no reduce rows — so the elementwise, reduce and fused-phase rows
are `fast3`'s and cannot be re-derived from the post-change captures. The attention row is the one
measured after the change (`split3`, 0.898), against `fast3`'s 2.465 ms plus the 2.052 ms
`kv.float()`. The kernel-level pair **2.465 -> 0.898 ms for 8 calls** is the one comparison the
captures support; the **-3.2 ms/token is a projection** (2.052 + 1.200), and no wall A/B has passed
the memory gate.

**The shipped configuration, measured on its own path** (`results/steady-bigpin`, 3+3, oracle
protocol, pinned to A76 4-7, 259 submits / 729 tasks per step):

| class | shipped | reference | delta | provenance |
| --- | --: | --: | --: | --- |
| device (`submit_ms`) | **142.85** | 137.106 | +5.74 | 8999.6 ms / 63 steps (259 submits, 729 tasks); reference `ref-profile/report.json` |
| host (residual = wall - device) | **18.59** | 16.09 | **+3.7** | 161.435 - 142.85 at the certified state (the 25.52 row belonged to the pre-split 168.38 run; the split removed 6.9 ms of HOST work, which is what it was). Reference 153.20 - 137.106 |
| **wall** | **159.295** | **153.200** | **+6.10 (1.0398x)** | **clean 3+3** `results/steady-clean8`: trials 159.30 / 159.35 / 158.91, band 55-74, top-level `problems []`, source stable, affinity [4,5,6,7]. Eight-kernel split+word-load shipped, `GATE OK` bitwise, ABBA 1.0547 4/4 |

**Class decomposition at the certified state (2026-11-21, split shipped).** `results/steady-census-split.log`
(post-split, 850 calls, `seg=1`: wall 166.55, attributed 161.52 = 97%, reconcile 161.52 + 0.37 + 0.52 =
162.42, residual 4.13) gives the classes; the device row is the certified run's `submit_ms`. Every
row is a measured quantity and the sum closes the gap:

| class | ours | reference | delta | provenance |
| --- | --: | --: | --: | --- |
| device (259 submits) | 142.85 | 138.0 | **+4.85** | certified `submit_ms`; ref profile NPU rows |
| elementwise + reduce | 10.46 | 9.13 | +1.33 | census `other`, 558 calls (was 16.15 pre-split) |
| GDN scan | 4.55 | 4.16 | +0.39 | census `scan`, 24 calls |
| fused-Linear host | 2.77 | 1.64 | +1.13 | quantise 0.79 + dequantise 1.16 + syncs 0.82 |
| attention | 0.98 | 0.45 | +0.53 | census `attn`, 8 calls |
| argmax | 0.09 | 0.10 | -0.01 | census |
| **sum** | | | **+8.22** | gap 161.435 - 153.20 = **8.24** |

The split's effect is visible in one row: elementwise 16.15 -> **10.46** (E_2_16_32_4 4.89 -> 1.51 ms,
3.2x), which is where the 6.94 ms came from. The remaining gap is **58% device, 42% host**, with no
unattributed millisecond.

**Per-kernel ratios are withdrawn (M122).** An earlier version of this section paired our per-call
times with the reference profile's per-call times *by kernel name* and reported +12.86 ms of the gap
"attributed". That is not a decomposition: the reference's own `r_16_32_4` source, compiled here and
timed on identical buffers, costs **42.3 us** against the profile's **10.0 us** for the same name (the
name fixes the loop bounds, not the data sizes), and `E_2_16_32_4`/`E_1024_4` have **no reference
artefact at all** -- neither a C source nor a prebuilt ELF. What survives is totals and counts:

| quantity | ours | reference | provenance |
| --- | --: | --: | --- |
| calls per decode step | 850 | **1695** | our census / their plan |
| NPU submits per token | 259 | **203** | both measured |
| device ms/token | 142.85 | 137.1 | `submit_ms` / their class table |
| host ms/token | 25.52 | **14.91** | residual / sum of their CPU profile rows |
| wall ms/token | 161.435 | 153.20 | clean 3+3 `steady-clean` / target |

Their profile's rows sum to 14.91 (CPU) + 138.0 (NPU) = 152.9 against a 153.2 wall, so the
reference-side totals are sound; only the per-name split is not comparable. On our side the
distribution also rules one row out: `E_1024_4` is **bimodal** (1.2 us and ~90 us across its 72
calls, 74x apart), so its census average of 31.0 us is an average over two kernels, not a cost
(M123). `E_2_16_32_4` is uniform at ~102 us and `r_16_32_4` at ~34 us. Ours is measured by one
instrument on one source: `E_2_16_32_4` costs 49.1 us isolated and 101.9 in-model, `r_16_32_4` 26.9 and
34.5 -- an in-model penalty of 1.3-2.1x that no per-name cross-tree ratio can resolve.

Host rows behind that 25.52, from `results/steady-census.log` (`RC.CALL_TRACE`, 850 calls, wall
172.36 at `seg=1`, 97% attributed, reconciliation `167.13 calls + 0.37 probe + 0.53 array + 4.33
residual`):

| host row | ours | ref | delta | note |
| --- | --: | --: | --: | --- |
| elementwise + reduce (`E_*` + `r_*`, 558 calls) | **16.15** | 9.13 | **+7.0** | largest open row; 22 kernels, biggest single `E_80_32_64_4` 1.57 ms (Q8 embedding gather, 4 predicated scalar loads/iteration) |
| GDN scan (24 calls) | 4.42 | 4.16 | +0.26 | |
| attention (8 calls) | 0.96 | 0.45 | +0.51 | after the fp16 + 4-way split port |
| argmax / sampling (1 call) | 0.09 | 0.10 | -0.01 | |
| inside the fused Linear (quantise 0.78 + dequantise 1.20 + syncs 0.80 + entry 1.05) | 3.83 | 1.64 | +2.19 | counters from the certified 3+3, not a capture |
| **host total** | **25.52** | **16.09** | **+9.43** | 0.07 unclassified |

The reference carries the same 7-term exp polynomial in 33 of its kernels, so the elementwise delta is
**not** the maths -- it is call count and fusion (their `r_8_32_4_4_80_32` keeps dequantise, GEMM,
rmsnorm, gate and the fp16 write in one program).

The same step measured with the four-way split absent (10 steps, `MAX_CALLS_PER_SEG=64`, pinned) is
**167.3**, i.e. the split costs 1 ms rather than saving 4.7 -- see the lever table. TTFT on this path
is **2821.56 ms**, which is 2.2x the 1259.09 ms in `results/replay-ab/replay-parity` for the same
prompt; prefill submits went 355 -> 755 there (2.13x) while decode submits fell 307 -> 259, so the
qkv fusion traded prefill for decode. Prefill is **open, not claimed**, and is not part of the
153.20 decode target.

The class table above is `fast3`'s own attribution and its rows sum to its own wall; it is the only
capture with elementwise and reduce rows, and it predates both the attention change and the qkv
fusion (283 submits). The 173-176 captures are the shipped level: each carries its own instrument
loop (`fast3`: 5.680 ms), which is why they sit above the untraced wall (161.57 ms with the split shipped).

The census's post-change row is 1.200 ms for 8 calls with the 4-way split on, no cache-element
kernel, `pool 832 calls, 0 refused` (71 C, 18.3 GB/s, two fp16 passes); the capture's is 0.898. Both
are kernel-level, from different instruments, and neither is a wall.

## Levers measured and closed

| lever | measurement | verdict |
| --- | --- | --- |
| **host cluster placement (EAS)** | one process, same work (259 submits / 729 tasks, NPU 544 us/submit): A76 4-7 **167.3-167.7 ms**, A55 0-3 **233.0-234.5 ms**, scheduler's own pick 171.3 median but 233.9 max | **fixed, shipped**: `decode_measure.pin_big_cores()` pins every thread at import; **-66 ms/token** (M118) |
| **pool dispatch (`rk_run`)** | 4-group dispatch floor **150.3 -> 0.61 us** with a no-op part; 39.4 -> 0.38 at two groups (`split-bench/pool_cost.c`) | **fixed, shipped**: the caller waited on `wfe` and workers never signalled, so it slept to the next timer tick. Now spins with `sev` every 64 ticks, as the reference's `await_exit` does |
| 7-kernel decode THREAD_SPLIT | `ab-thread-split-3.log`: 5 valid pairs, median 0.932, wins 0/5 — taken under the 150 us `wfe` stall above, so it measured the dispatcher, not the split; `ab-thread-split.log` is not a control at all (base arm fired `hits {'E_1024_4': 2, ...}`) | **reverted, verdict unproven** — needs a gated 3+3 with the fixed dispatcher |
| per-kernel decode split | **1.62-1.83x** on `r_16_32_4`, `E_1024_4`, `E_2_16_32_4`, `E_8_32_4_4`, `E_8192_4`, `E_3072_3`, `E_16_64_4`, bitwise, 0.1-9% spread (`split-bench/bench_kernel.py`) | **SHIPPED via `replay_c.build`**: word loads + the four-way split applied to exactly the three kernels the reference splits, `GATE OK` bitwise, ABBA 1.0421 4/4, clean 3+3 168.38 -> 161.435. The earlier "inert, closed" verdict was about the compile hook, which never fires for these programs (M115); the build seam does fire, and the name-keyed cache bug that hid it is M126 |
| decode attention 4-way split | kernel row 2.465 -> **0.898 ms** for 8 calls (`decode-kernels-fast3` vs `decode-kernels-split3`); the per-call 2.93x / 3.16x (110.2 vs 323.1 us, `attn-port/bench.py` arm D) is **session output with no artefact** — `bench.py` writes no log | shipped, bit-exact, `SPLIT_DECODE = True`; **wall A/B `INCONCLUSIVE, NOT APPLIED`** (`ab-attn-decode-2.log`) |
| fp16 KV cache, cast deleted only | neutral 0.9771, 2/7 (`ab-attn-kv.log`) | the convert was replaced by an equal-size copy, so removing it removed nothing; superseded by the layout fix above |
| Q8 block unpack vectoriser | scalar unpack 0.27 ms against the 1.57 ms kernel | rejected (`q8block/check_q8_block.py`) |
| native float4 SwiGLU (`swiglu_native.install()`) | in-process ABBA, pinned: median **0.9983**, 1/4 pairs; the kernel fires (96 calls/arm, `fallback 0`), so the null is reached, not skipped | **rejected**: the `contiguous()` copies on 9216 elements cost what the vectorisation saves |
| float4 q/k placement (reference kernel shape) | 4.3% over the fp16 loop, 1.0e-08 drift | withheld: 13.7 us/call does not pay a numerical gate |

## Open paths, in measured size order

Ranked by the deltas in the shipped tables above (device and host are separate instruments, so they
are not added into one number here):

1. **Elementwise + reduce host: +7.0 ms** (16.15 against 9.13, 558 calls at 29 us). The largest open
   row. **`-O3` is refuted** (`results/ref-kernels/FINDINGS.md`): the same captured source at `-O2`
   and `-O3` gives 346/346 instructions and 24/24 vector ops (`r_16_32_4`), 357/357 and 33/33
   (`E_2_16_32_4`), byte-equal outputs, time ratios 1.002/0.996. The valid finding from that harness
   was **our own in-model penalty**, and it is **still unexplained** (M124). Replaying the captured
   `E_2_16_32_4` on the model's own argument bytes gives 62.7 us hot; evicting 64 MB before every call
   moves it only 48.7 -> 51.6 (+6%), so a first "cache-cold latency" reading of 78.2 us was withdrawn
   -- it came from a different bare arm and included page faults on fresh copies. The in-model object
   is only 21% larger than the captured build (2640 vs 2176 B), so it is not a 2x program either.
   102 us in-model against 62.7 on the same bytes stands as an open 1.6x. A cross-tree per-name
   comparison remains **withdrawn** (M122). The question that used to sit here -- "does our 4-way split reach these kernels?" -- is
   answered: **it does not**, and the cause is now located precisely. A decode program carries its
   ELF bytes already (`TinyELF.from_program`), so `ClangCompiler.compile_cached`/`compile` never see
   its source: a whole 3+3 makes **90** compile_cached calls and none matches a decode `E_*` kernel,
   which is why the count in the log is 90 and `transforms applied` is `NONE`. Applying the split
   *after* the fact is not possible either: `to_program` renders the **sink**, and the PROGRAM UOp
   does not retain it, so rendering the PROGRAM yields a different kernel -- measured as a segfault
   on the second decode step. The prerequisite is therefore named: **retain the sink/source beside
   the PROGRAM** (or apply the transform inside `to_program`), which unlocks the 1.62-1.83x measured
   on 12.4 ms of these kernels (est. -5 ms).

   **What the reference kernel actually is.** `r_8_32_4_4_80_32__42155a30782d.c` reads a Q8 weight
   (11,141,120 B = 4352 x 2560) and its block scales, does the GEMM, and writes **only** `data0`:
   `data0 = (dot / scale) * silu(...)`, in **fp16** (`__fp16` constants, 4 lanes per store).
   `data1_4096` and `data3_512` are inputs -- every reference to them is a read: data1 is loaded as
   `val698..val701` and multiplied in, data3 is read 17 times as the Q8 block scales. So the kernel
   is a fused **SwiGLU**: dequantise, gate GEMM, rmsnorm scale, silu, multiply by the up-projection
   input, write fp16. No int8 quantise, and no output other than `data0`.

   **Our `E_2_16_32_4` is not that op.** Its captured source computes
   `alu4 = w0*v0 + w1*v1 + w2*v2 + w3*v3` (a **4-tap** dot), `alu5 = alu4 * -1.442695` (exp2 of
   -x), then `(alu4 / (1 + exp(-alu4))) / val4 * 0.0078125`: a short convolution, then silu, then the
   1/128 input quantise. That is `short_conv(...).silu()` from `model.py:136` feeding the next
   Linear's payload -- a GDN conv, not a GEMM epilogue. So the epilogue **cannot** remove those 48
   calls (4.89 ms).

   The epilogue's real ceiling here is `E_8_32_4_4` (24 calls, 1.46 ms, 20 sigmoid sites in its
   source), the MLP gated activation on a GEMM output: about 0.6 ms at the measured 1.62x. The
   dominant part of the row is GDN itself -- `E_2_16_32_4` 4.89 (conv+silu+quantise) and
   `E_1024_4` 2.24 (4-way dot + sigmoid).

   **That question is now answered from both trees and the answer is "neither".** The reference's own
   conv+silu+quantise (`c-model/r_2_16_32_4_32_4__5db3400ec95d.c`) is the same 4-tap dot, the same
   `*-1.4426950216293335f` exp2, the same `/(1+exp)`, and **fp32** -- it does not use fp16 and does
   not fold into its scan.

   **The missing denominator is now measured** (`results/ref-kernels/FINDINGS.md`): the reference's
   decode plan is **1695 calls / 34 distinct kernels**, and the kernels that make up our row are
   called the **same number of times** in both trees -- `E_2_16_32_4` 48 vs 48, `E_640_4` 98 vs 97,
   `r_16_32_4` 48 vs 48, `E_8_32_4_4` 24 vs 24, `E_8192_4`/`E_8192_3` 24 vs 24, `E_16_64_4` 8 vs 8.
   So the +7.0 ms is **per-call cost on the same kernels**, with identical fp32 arithmetic, not call
   count -- and the reference runs twice as many calls in total (1695 vs 850). The table also exposes
   their `rockchip_int8_swiglu_pack` (32 calls, SwiGLU fused into the int8 path) and 278 separate
   quantise/dequantise calls where ours are inside the fused Linear.
2. **`ffn_down` 2560x4096 device row: +5.72 ms** (96 submits, 413 vs 354 us) with byte-identical
   registers (31/31 equal, CBUF_CON0 0xb1 both). The program is not the difference; the submit
   envelope, weight address/stride or where the weight pages live is. No code explanation exists yet,
   so this is the one device row worth a driver instrument (root).
3. **Inside the fused Linear: +2.19 ms** (quantise 0.78 + dequantise 1.20 + syncs 0.80 + entry 1.05,
   measured by the counters). Single-threaded by construction; parallelising dequantise is the
   cheapest piece, and the earlier `par-dq` attempt was neutral only because it was compared across
   processes (AGENTS: an A/B needs an in-process ABBA).
4. **Attention: +0.51 ms** (0.96 for 8 calls, 120 us/call, against 0.45). Dtype and materialisation
   are settled; what is left is the reference's `fast_softmax`/grouped-head reduction and its `expf`
   route.
5. **GDN scan: +0.26 ms** with a byte-identical 491-line `recurrent.c` and the same 4-group pooled
   entry. At this size it is a last-row item, not the +1.78 this list previously carried.

## Method rules in force

- Every wall measurement carries its memory state: `mem_calibration()` >= 15 GB/s on both sides of
  the step, plus `cal` and temperature. A capture that cannot meet it is refused, not reported.
- Comparisons are paired and interleaved inside one process (ABBA), reported as pair ratios and win
  counts, never as two separate medians.
- A change ships on a measured paired win. A scheduling-only change must be bitwise; a numerical
  change is gated by `decode_gate.py --greedy` (16/16) with logit distance as diagnostic.
- Never submit `k=9216`: it wedges the NPU and can reboot the board.
