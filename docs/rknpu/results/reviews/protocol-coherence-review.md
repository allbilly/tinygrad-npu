# Protocol and provenance coherence review — decode documents

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Read-only adversarial audit of ten decode documents. No file other than this report was written. No
NPU run, no benchmark, no `tinygrad` import. Every number below was re-derived from a named artefact
with a command, not recalled.

Files audited in full: `target-provenance.md`, `reproduce-153.md`, `abba-same-session.md`,
`decomposition-inmodel.md`, `k-split-gate.md`, `compare-ours-vs-ref.md`, `decode-gap.md`,
`gap-analysis.md`, `delta-rows.md`, `PER-KERNEL.md`. Where a finding needed a settling artefact
outside that set, the artefact is named (`decomposition-vs-ref.md`, `gap-causes.md`, `k-split/gate.md`,
`steady-*` reports and census logs, `ref-profile-repro/`, `ab-our-*`, `ab-ref-*`).

The failure mode hunted: a number quoted with the wrong protocol or with no protocol, and two
documents giving different values for the same quantity.

Settling artefacts re-read for this audit:

| artefact | what was taken from it |
| --- | --- |
| `results/ref-profile-repro/report.json` | 2 warm-ups + 5 trials, `generated_ids` length 8 per trial, `decode_submits` 1421, `median_decode_tps` 6.516734996437895, `native_execution.decode.profile` (46 runs) |
| `results/steady-7step/report.json` | `warmups 2`, `runs 5`, `generated_tokens 8`, trials 6.3344/6.3471/6.3496/6.3459/6.3477, `decode_per_token 203.0` |
| `results/steady-fused2/report.json` | `median_decode_ms` 158.02084201587303, `output_tokens 64`, 12,789 submits, `submit_ms/63` = 141.688, `unclassified_ms` 13.891, `thermal_band [55,74]` |
| `results/steady-census-submit.log` | `linear-wall 203 144.03`, submit-only total 141.231, `2560_4096` 96 calls 403.4 us |
| `results/ref-profile/report.json` | device labels 137.1067/token, CPU 14.838, COPY 0.622 |
| `results/ab-our-1/2`, `ab-ref-1/2` | ABBA arms, `warmups 1`, `runs 3`, `generated_ids` 64 (ours) / 64 (ref) |
| `results/decode-kernels-fast3/capture.json`, `decode-kernels-512/capture.json` | pre-fusion submits 283, `2560x4096` 401.4 us |
| `results/k-split-gate.md` §1-§4, `results/k-split/gate.md` | control GATE OK, `{1}` INVALID, probe split==host 0 / unsplit!=split 0.263119 / unsplit!=host, `PAYLOAD_REUSE` no-op |
| `extra/rockchip/bench_llm.py:361,367,376-382` | decode per-token step counts 7 / 63; `partial_decode_wall_per_token` |

Severity is damage-if-cited: **HIGH** = a reader takes a wrong target, a wrong protocol, or a wrong
state from it; **MED** = an internal contradiction, a missing protocol, or an unlabelled projection;
**LOW** = provenance or labelling that would not mislead a careful reader.

---

## 0. Corrections to the task's own premise (flagged so neither is propagated)

Two statements in the audit brief do not match the artefacts. Both are stated here once so that no
finding below repeats them.

| premise as given | measured | consequence |
| --- | --- | --- |
| "153.20 = 1000/6.5233" | `1000/6.5233 = 153.2969`, i.e. **153.30**, not 153.20 | Rule 2 is satisfiable as written only by rounding 153.297 to 153.20 and later re-deriving as 153.29, which is 0.10 apart. `target-provenance.md:6,17,36,47,93` and `decode-rea.md:114` state 153.29/153.30, so the 153.20 in the objective and in `gap-causes.md` has no arithmetic link to 6.5233 at the stated precision. The correct chain is 6.5233 -> 153.30. |
| "7-step with a 7-token loop" | the loop is **8 generated tokens, 7 timed intervals**. `ref-profile-repro` `generated_ids` length is 8 on all 7 trials, `decode_submits` 1421 = 203 x 7; `steady-7step` has `generated_tokens 8`; `target-provenance.md:41` says so explicitly ("ours 7-step: 1,624 = 203 x 8") | The protocol label is "2 warm-ups + 5 trials, 8 generated tokens / 7 intervals". A "7-token loop" label would make every submit count in the chain wrong by one step. |

The rest of the brief's chain reproduces:

| quantity | re-derived | artefact |
| --- | ---: | --- |
| 1000/6.516734996437895 | 153.451 | `ref-profile-repro/report.json` |
| 1000/6.3555 | 157.344 | `candidate-retime-20261117-qwen35-4b` receipt |
| ours 1000/6.3471 | 157.552 | `steady-7step/report.json` |
| ours certified `median_decode_ms` | 158.0208 | `steady-fused2/report.json` |
| 1000/6.3369 (ours, 1+3) | 157.806 | `steady-hot-our/report.json` |
| 1000/6.3284 | 158.013 (doc states 158.02) | `target-provenance.md:22` |
| ref device = sum(ROCKCHIP) / 46 | 137.1067 | `ref-profile/report.json` |
| ref CPU / COPY per token | 14.838 / 0.622 | same |
| 157.552 - 153.451 | 4.101 (+4.10) | arithmetic |
| 141.687929 - 137.1067 | **+4.581**, not +4.120 | `steady-fused2` submit, `ref-profile` device |

The last row is the single most important finding of this audit; see A1.

---

## A. Findings — rule 5 (submit decomposition must be consistent: 141.226 / 137.107 / +4.120, closed against +4.10)

### A1 — HIGH — the closed decomposition is not the tree's submit total

| | |
| --- | --- |
| file:line | `decomposition-inmodel.md:39,41,60,63`; `decomposition-vs-ref.md:228-231`; `reviews/stale-claims-review.md:18,254` |
| claim | "`total` … **141.226** / **137.107** / **+4.120** … The measured wall gap is **+4.10 ms** (157.55 vs 153.451). The submit-scope decomposition accounts for **+4.12 ms** … the total closes against the measured wall gap." |
| violation | Rule 5 and rule 4. 141.226 is the **census**'s submit total (`steady-census-submit.log:30` "submit-only total: 141.231 ms/token"), which is an *instrumented* one-call-per-segment reading on a run whose own wall is 275.74 ms (the doc says so at `:88-90`). The run the gap is measured on — `steady-fused2`, wall 158.021 — reports a different submit total. |
| correct value | `steady-fused2/report.json`, trial 0, `partial_decode_wall_per_token.phases_ms.submit_ms` = **141.6879 ms/token** (trials 2/3: 141.865 / 141.565; `decode.submits/63` = 203.0). Against the reference's 137.1067 that is **+4.581 ms**, not +4.120. The residual is then `158.0208 - 141.6879 = 16.333`, and `bench_llm.py` reports `unclassified_ms 13.891` separately, so the "host 16.32 / 16.34 at parity" row is a *composite* of 1.2 ms of named host phases and 13.9 ms of unclassified material, not a measured host total. |
| why it matters | The document's central closure ("the 4.1 ms gap is entirely submit-side; there is no host claim to chase") rests on two totals that differ by 0.46 ms and on a residual that hides 13.9 ms of unclassified time. Both protocols give +4.10 (wall) — the submit accounting gives +4.12 (census) or **+4.58** (fused2). Rule 4 requires both totals with the reason they differ; neither document states the fused2 submit figure at all. |

### A2 — HIGH — the per-shape reference column does not match the reference total it is paired with

| | |
| --- | --- |
| file:line | `decomposition-inmodel.md:34-39` |
| claim | `2560x4096` `ref us/call` **352.3**; `2560x1024` **100.2**; total ref **137.107** |
| violation | Rule 5 (consistency). 352.3 is `(1034.576839 + 521.381894) / (2990 + 1426) x 1000` from `ref-profile/report.json` — the **archived** `ref-profile` profile. The total 137.107 is from `ref-profile-repro` (`native_execution.decode.profile`, 46 runs), a **different run** of the same recipe. `ref-profile-repro`'s own 4096 rows sum to 1034.577 + 521.382 ms / 46 = 33.825 ms/token over 96 calls, which is 352.3 us — so that row happens to be the same — but the `2560x1024` row is not: `ref-profile` gives 100.2 us/call, `ref-profile-repro` gives **101.2** (2.203 ms/22 + 1.005/10 = 3.208 ms over 32 calls). |
| correct value | One artefact per column. From `ref-profile-repro`: 18432 48.672, 12352 24.553, `2560x4096` 33.825 (352.3), `24384x2560` 19.678, 10240 6.794, `2560x1024` **3.208** (100.2 us/call over 32), `4480x2560` 0.378. Sum = **137.107**. The `2560x1024` cell is right and the `ref-profile`/`ref-profile-repro` provenance of the 4096 cell is not stated. |

### A3 — MED — the split's submit total is quoted three ways in three files

| | |
| --- | --- |
| file:line | `decomposition-inmodel.md:77-79` (152.75, projected); `k-split-gate.md:3-4` (157.55 -> ~152.7); `target-provenance.md:98` (141.4) |
| claim | after-split wall **152.75 ms** projected / "**-4.8 ms/token** (157.55 -> ~152.7)" / NPU device "ours **141.4**" |
| violation | Rule 4 and rule 5. 152.75 and 152.7 are one quantity at different precision, and one is labelled *projected* while the other is labelled *measured* by adjacency ("measured at 353.4 us"). `target-provenance.md:98` restates our device total as 141.4 in a table whose delta is +4.3, against the canonical 141.226 (+4.120) and the measured 141.688 (+4.581). |
| correct value | Split projection: `141.688 - 4.58 + 16.333 = 153.44` from the measured unfused submit, or `136.43 + 16.32 = 152.75` from the census total; whichever base is chosen must be stated. Quote **one** value, labelled **projected, blocked (gate INVALID, not shipped)**. Device total of the current tree: **141.688** (`steady-fused2`), 141.231 (`steady-census-submit.log`), not 141.4. |

---

## B. Findings — rule 1 (every tok/s or ms/token figure names its protocol)

### B1 — MED — `abba-same-session.md` compares a matched 1+3 pair to an unmatched thermal state

| | |
| --- | --- |
| file:line | `abba-same-session.md:3-5,14,22-25` |
| claim | "Both arms run the same protocol: prompt 128, **64 generated tokens**, context 512 … 203 submits/token" then "**+0.462 ms (0.29%)**" against the published artifact |
| violation | Rule 1 and rule 3. The protocol statement is correct (`ab-our-1/2` and `ab-ref-1/2`, each `warmups 1, runs 3, generated_ids` 64). What is missing is the thermal state per arm, which is not matched: reference 73.9-77.6 C and 77.6 C, ours 73.0-77.6 C and 77.6-81.3 C (`trial_temperature_c`). The "+0.462 (0.29%)" conclusion is taken from `steady-hot-our` (72.1-76.7 C) against the artifact (69.3-76.7 C), not from either ABBA round. |
| correct value | State both arms' start/end bands from `trial_temperature_c`. The ABBA paired ratios (1.05714, 1.05989, ours faster) and the 64-token like-for-like gap (+0.462 ms, 157.806 vs 157.344) are different comparisons and must not be presented as one reading. |

### B2 — HIGH — `abba-same-session.md` reports a temperature its artefact does not contain

| | |
| --- | --- |
| file:line | `abba-same-session.md:9` |
| claim | "ours (`ab-our-1`) … **58.2 -> 73.9 C**" |
| violation | Rule 3. `ab-our-1/report.json` `trial_temperature_c` is `start [73.0, 74.8, 75.8]`, `end [74.8, 75.8, 77.6]`. 58.2 C appears in no field of that report. |
| correct value | 73.0 -> 77.6 C (`ab-our-1`), 77.6 -> 81.3 C (`ab-our-2`). Both are above the reference arms' start, so the pair is thermally unfavourable to us and the file's claim "ours holds 157.80-157.91 at both 58.2->73.9 C and 77.6->78.5 C, so our arm is the stable one" (`:20`) is unsupported at the cooler end. |

### B3 — HIGH — `abba-same-session.md` calls the retime child "the reference runner"

| | |
| --- | --- |
| file:line | `abba-same-session.md:10-11,19,22-24` |
| claim | "reference runner (`ab-ref-1`) 5.9945 …" / "Its **own runner today** measures 5.97-5.99 (166.8-167.4) … i.e. it does not reproduce" / "the two reference numbers (157.344 published, ~167 live)" |
| violation | Rule 2 and rule 4. The "runner" is one job length (64 tokens, 1+3). The reference's *own recorded 7-step recipe* reproduces today at **6.5167 = 153.451** (`ref-profile-repro/report.json`, `reproduce-153.md:44`), i.e. it does reproduce. The file's conclusion is that the artifact does not reproduce, when only a different-protocol job fails to. |
| correct value | 153.451 (7-step recipe, reproduced today) and 157.344 (64-token gated artifact); the 64-token live arm is 5.97-5.99 = 166.8-167.4 at 73.9-77.6 C. Ours: 157.81 at 64 tokens (1+3), 157.55 at 7 steps. Quote the protocol with each and do not generalise a 64-token live arm to "the reference". |

### B4 — MED — `target-provenance.md` attributes a 64-token arm to the 7-step recipe's own runner

| | |
| --- | --- |
| file:line | `target-provenance.md:59,72` |
| claim | "Its own recorded runner, with `--tokens 7 --warmups 2 --runs 5` … Its 64-token run today was 5.9992 (166.689) at 77.6-83.2 C." |
| violation | Rule 1. The first run is `candidate_timing_child.py --tokens 7` (6 steps via `1,218 = 203 x 6`, §57-69), not `benchmark_inference`. The second (5.9992) is `ref-repro`, the retime child at `--tokens 64`. Neither is `ref-profile`'s runner. |
| correct value | `ref-profile`'s runner is `extra/rockchip/benchmark_inference` (argv in `reproduce-153.md:22-33`), and it reproduces at 6.5167 = 153.451 today. The 6.0152 (166.244) and 5.9992 (166.689) are the retime child at 7 and 64 tokens respectively. |

### B5 — MED — `decode-gap.md` pairs two protocols on one line and its class column mixes two runs

| | |
| --- | --- |
| file:line | `decode-gap.md:197-203,9-10,14` |
| claim | "**total** … 152.59 (archived) / 157.34 (measured tree) … the receipt is the like-for-like one" / "Our numbers are in-model, one warm decode step … The reference column is `ref-profile/report.json` … 46-run profile" |
| violation | Rule 1 and rule 4. `152.59` is the 8-token/7-interval `ref-profile` rate (6.5233), `157.34` the 64-token gated rate; the class column under both is the **46-run** profile (per-token means `ms/46`), which is neither the 8-token nor the 64-token wall. Our side is "one warm decode step" at 199.04/190.97 ms. Three protocols in one row with one label. |
| correct value | Reference device 137.107 per token from the 46-run profile; reference walls 153.30 (7-step) / 157.344 (64-token) / 153.451 (7-step, live). Our side is a pre-fusion one-step dump; the current measured wall is 158.021 (3+3, 64 tokens) and 157.55 (7-step). |

### B6 — MED — `decode-gap.md` quotes an absolute wall with no protocol

| | |
| --- | --- |
| file:line | `decode-gap.md:280-283,305,330` |
| claim | "14 of 16 blocks are 191.9-192.3 ms, so **our decode is ~192 ms at 64.7-70.2 C** … Against the reference's 157.34 ms at 69.3-76.7 C that is a gap of **~+35 ms**" |
| violation | Rule 1 and rule 3. The 192 ms is an **in-process ABBA block** (12 or 16 blocks, one process), not a 3+3 or 1+3 harness trial; the file says "the third run" without naming a protocol. The reference 157.34 is a 1+3 harness number. Comparing them is comparing an A/B block to a harness median. |
| correct value | Label it "in-process A/B/B/A block, one decode step per block, N pairs"; the harness-comparable values are ours 158.021 (3+3) / 157.55 (7-step) against 157.344 (1+3) / 153.451 (7-step). |

### B7 — MED — `PER-KERNEL.md` states a per-token total with no protocol and no submit count

| | |
| --- | --- |
| file:line | `PER-KERNEL.md:3,15,42,69,75,88,94` |
| claim | "## 1-device (**145.931 ms**)" … the six class totals (145.931 / 13.732 / 5.944 / 2.537 / 2.465 / 0.085) |
| violation | Rule 1 and rule 3. The header names the capture (`decode-kernels-fast3`, 140 oracle ids, ctx 512, 61.0 C) but not the submit count, and 283 submits is exactly what makes these rows unusable as a per-token decomposition today (shipped 203). The class total 145.931 is read by a skimmer as our device time per token. |
| correct value | State "**pre-fusion: 283 submits / 801 tasks, one warm decode step**". Current submit total 141.688 (`steady-fused2`) or 141.231 (census, 203 submits). The doc's own `2560_4096` rows repeat eight times at 410-418 us/call and sum to 29 calls x 2 + 21 + 7 + 3 + 3 + 3 + 1 = 96 calls, 39.5 ms — consistent with 283-submit `fast3`, not with the shipped 203-submit tree. |

### B8 — MED — `gap-analysis.md` and `compare-ours-vs-ref.md` carry no tok/s or ms/token figure (checked; no rule-1 violation)

| | |
| --- | --- |
| file:line | `gap-analysis.md:3-6`; `compare-ours-vs-ref.md:5,19` |
| claim | prefill only: baseline 1,410.58 ms, target 1,200 ms, reference 1,199.94 / RKLLM 2,068.88; the stub's 1,198.87 / 1,402.60 / 1,410.58 balances |
| violation | none for rules 1-7. Every prefill figure names its artefact and `3+3`-style protocol ("trials 1410.58 / 1412.68 / 1410.53, `complete: true`"). Recorded here so the canonical sheet's silence on prefill is deliberate. One provenance nit: `gap-analysis.md:27` attributes the 423.5/106.7/49.2 rows to `threadsplit/ioctlprobe/run.log` "on the 1,402.60 tree" while `:3` gives the baseline as 1,410.58 — the doc states the mismatch at `:31-33`, so it is disclosed, not hidden. |

---

## C. Findings — rule 2 (the target chain)

### C1 — HIGH — 153.20 is asserted without its derivation, and the derivation does not produce it

| | |
| --- | --- |
| file:line | `gap-causes.md:1,17,21,74,137,156-158` (referenced by rule 2) |
| claim | "Why the reference reaches **153.20** ms/token…"; "158.021 − 153.20 = +4.82" |
| violation | Rule 2. 1000/6.5233 = 153.297. The 153.20 in this file is a headline figure from `mistake.md` M134, not the 7-step rate, and no arithmetic in the tree produces 153.20 from 6.5233. |
| correct value | 153.30 (= 1000/6.5233, 8 generated tokens / 7 intervals, `ref-profile`) and 153.451 (= 1000/6.5167, same protocol, `ref-profile-repro`). If a target is to be quoted, it is 153.451, and the gap from 158.021 is **+4.57**, not +4.82. |

### C2 — MED — `target-provenance.md` says the 4.82 ms gap is "larger than the reference's own protocol spread (3.7 ms)"; the spread is 4.04 ms

| | |
| --- | --- |
| file:line | `target-provenance.md:32-33` |
| claim | "The 'gap' that drove the session (4.82 ms) is larger than the reference's own protocol-to-protocol spread (3.7 ms)" |
| violation | Rule 2 (wrong chain arithmetic). The reference's protocol spread on the table at `:17-19` is 157.34 - 153.30 = 4.04 (7-step vs gated 64-token) or 157.55 - 153.45 = 4.10 (7-step live vs ours) — not 3.7. |
| correct value | 4.10 ms (153.451 -> 157.344 or the 7-step/64-token delta), and the gap that "drove the session" is 158.021 - 153.30 = 4.72, or 158.021 - 153.451 = 4.57. Neither quantity equals 4.82. |

### C3 — LOW — `target-provenance.md` rounds 153.20 up to 153.30 and calls 158.02 "158.02"

| | |
| --- | --- |
| file:line | `target-provenance.md:22,26-27,36-37` |
| claim | "the 153.20 quoted in the objective is the former, rounded" |
| violation | Rule 2, at the honest-but-imprecise level: 153.30 rounds to 153.30 or 153.3, and 153.20 is a different number 0.10 lower. Stating it as a rounding hides that the objective's figure has no arithmetic source. |
| correct value | "The objective's 153.20 does not equal 1000/6.5233 (153.30); treat 153.30 as the 7-step rate and 153.451 as its live value." |

### C4 — no finding — the docs correctly refuse to substitute 153.20 for the 64-token target

`target-provenance.md:1,26-27,35-37` and `reproduce-153.md:3-5` both state the 7-step/64-token
distinction explicitly and name the protocol per row. No document in the audited set implies 153.20 was
measured at 64 tokens. `readme`-level and `gap-causes.md` usages are covered in C1.

---

## D. Findings — rule 3 (tree/state on every measured figure)

### D1 — MED — `decomposition-inmodel.md` pairs a census submit total with a `steady-7step` wall from a different process

| | |
| --- | --- |
| file:line | `decomposition-inmodel.md:12,18,41,57-64,88-90` |
| claim | The wall column is `157.55 ms/token` from `steady-7step` (2+5) paired with `153.451`; the submit column is from the census, and the census clocks line says "the census log itself prints affinity only" |
| violation | Rule 3. The submit column comes from `steady-census-submit.log` (a `steady_census.py 14 1` run whose own wall is 275.74 ms, `DEV=CPU:CLANG`, one call per segment); the wall column from `steady-7step` (a `bench_llm` run, 2+5, 8 generated tokens). Two processes, two protocols, and the submit column's clocks are not recorded anywhere. The doc admits the clocks are missing but still prints them side by side with a pinned-clock wall. |
| correct value | State: submit = `steady-census-submit.log`, `DEV=CPU:CLANG`, `MAX_CALLS_PER_SEG=1`, clocks not recorded; wall = `steady-7step`, pinned (NPU 1 GHz, DDR 2112, CPU6 2256000 per `clocks_start`), 67.5-71.2 C. The only submit figure measured on a pinned, same-process run is fused2's 141.688. |

### D2 — HIGH — `decode-gap.md` reports a 195 ms-era capture as the tree's shipped state

| | |
| --- | --- |
| file:line | `decode-gap.md:1-5,9-10,183-185` |
| claim | "our numbers are in-model, one warm decode step … 195.06 ms/token"; "Our column is the shipped configuration" |
| violation | Rule 3. The capture is a 283-submit pre-fusion tree with `MAX_CALLS_PER_SEG=1` and a `SKIP_SUBMIT`-based additive model. The shipped configuration at HEAD has 203 submits and 158.021 ms/token. The "dump" and "greedy" columns are both snapshots of superseded trees. |
| correct value | Label the table "pre-fusion (283 submits), instrumented one-step dump". Shipped: 158.021 (3+3), 157.55 (7-step), 141.688 submit/token. |

### D3 — MED — `delta-rows.md` 167.3 ms is presented as "the shipped wall"

| | |
| --- | --- |
| file:line | `delta-rows.md:15-18` |
| claim | "the shipped wall at that level is **167.3 ms** pinned (M118), and the 173-176 totals carry each capture's own instrument loop" |
| violation | Rule 3. 167.3 is a pre-grouping 259-submit wall (M118). The shipped wall at HEAD is 158.021 (`steady-fused2`, 203 submits). |
| correct value | 158.021 ms/token, 3+3, 203 submits/token, `steady-fused2`. The rest of the paragraph (captures 173-176 ms carry instrument cost) is a valid statement about those captures. |

### D4 — LOW — `target-provenance.md`'s device row carries no protocol per number

| | |
| --- | --- |
| file:line | `target-provenance.md:90-99` |
| claim | `NPU device` `137.1` vs `141.4`, delta **+4.3 ms**, with the clocks line supplied for the reference only, and host "~16.2" |
| violation | Rule 3 (weak). "~16.2" host is a subtraction across two protocols, which the file itself condemned at `:11`. |
| correct value | 137.107 (`ref-profile` 46-run profile, `ref-profile-repro`) vs 141.688 (`steady-fused2` submit/token, pinned) = **+4.58**; host residual 16.33 / 16.34. |

---

## E. Findings — rule 6 (split status)

### E1 — MED — the control and the one-layer gate are described with two different reference runs

| | |
| --- | --- |
| file:line | `k-split-gate.md:11-19` vs `:27-38`; `k-split/gate.md:16-24` |
| claim | "`docs/rknpu/results/k-split/ref` was captured from the fused tree … `step 0 8ea1b032100af4d4`" |
| violation | Rule 6 (weak). `k-split/gate.md` records the split arm as "step 1 abs-sum 379552 vs 381441"; `k-split-gate.md:33-38` records the all-32 arm as step-0 abs-sum 382062 and `{1}` as 377059. Two different digest/abs-sum sets are presented as one gate series without saying the `k-split/ref` frozen reference moved between them (`k-split/ref/fused.json` vs `k-split/ref/fused-decode.json` both exist). |
| correct value | State which `ref/fused*.json` each arm was gated against. The invariants that do hold and are quoted correctly: control (`K_SPLIT_4096=False`) **GATE OK** with `max abs diff` 0 on the frozen reference; `{1}` **GATE INVALID**; probe `planes==expected True`, `output==expected True`, `unsplit==split False max abs diff 0.263119`, `unsplit==host False`. |

### E2 — MED — the split's measured cost has no artefact in the tree

| | |
| --- | --- |
| file:line | `k-split-gate.md:3-4`; `decomposition-inmodel.md:71-72` |
| claim | "measured at **353.4 us** (2 x 176.7) against our shipped **403.4 us**" / "the same GEMM as two 2048-deep submits costs **176.7 us** each" |
| violation | Rule 3 (state) and rule 1 (protocol). 176.7 us appears in no capture, report or log in `docs/rknpu/results/`; it is a prose figure. Its arithmetic is 5.24 MB (half the 10.49 MB payload) in 176.7 us = 29.7 GB/s, which is inside the bus but is a **different transfer** from the 10.49 MB the comparison is made against. The in-model measurement that would price the split is the gate, and the gate is INVALID. |
| correct value | "Kernel/isolated measurement, source not recorded" until an artefact exists. The shipped rate is 403.4 us (`steady-census-submit.log:33`); the full-payload comparison row is 401.4 (pre-fusion, `decode-kernels-512`); the reference mean is 352.3. |

### E3 — no finding — the split's shipped status, the gate result and the probe reading are stated consistently

`k-split-gate.md:3-7,25-49,61-85,122-123`, `decomposition-inmodel.md:81-84`,
`decomposition-vs-ref.md:262`, and `reviews/stale-claims-review.md:19-21` all agree:
**measured 353.4 us, NOT shipped (`K_SPLIT_4096 = False`), gate INVALID at one layer
(`K_SPLIT_LAYERS={1}`), control GATE OK, split==host with max abs diff 0, unsplit!=split 0.263119,
`PAYLOAD_REUSE=False` is a no-op because `_row_key` returns `None`.** No audited document presents the
split as shipped or as gate-pending.

---

## F. Findings — rule 7 (283 / 401.4 / "PAYLOAD_REUSE excluded" as current)

### F1 — HIGH — `delta-rows.md` is entirely on the 283-submit framing without a banner

| | |
| --- | --- |
| file:line | `delta-rows.md:3-6,50-57,61-64,80-88,330-339` |
| claim | "Ours: four gated captures … 283 submits / 801 tasks"; "device `ffn_down` 2560x4096, ours 39.68 vs ref 33.96, **+5.72**"; "per submit **402 vs 354** us" |
| violation | Rule 7 and rule 5. Current is 203 submits; the row's current values are **38.726 vs 33.825 = +4.901** (`decomposition-inmodel.md:34`) or 39.798/39.800 vs 33.825 = +5.97 on the census captures; 401.4/402 is pre-fusion (`decode-kernels-512`/`fast3`), current shipped is **403.4** (`steady-census-submit.log:33`). No sentence in the file marks it pre-fusion. |
| correct value | Banner: "All 'ours' figures are 283-/259-submit captures. Current: 203 submits, `2560x4096` row +4.901 ms, shipped 403.4 us — `decomposition-inmodel.md`." |

### F2 — MED — `decomposition-vs-ref.md` §9 still prices rows on the 283 basis, and §5 says it withdrew that basis

| | |
| --- | --- |
| file:line | `decomposition-vs-ref.md:228-231` vs `:284,287` |
| claim | §5: "The pre-fusion table that stood here (283 vs 203 submits, 401.4 us per `2560x4096`) is **withdrawn and is not a second answer**." §9: "host quantise + dequantise, +2.23, 3.25 ms over **283 calls**"; "submits **283 → 203**, ~0.5 device + host" |
| violation | Rule 7 and rule 4. One file states a basis is withdrawn and then uses it four sections later. Also the submit lineage: 283 -> 203 is not the measured transition; the measured one is **259 -> 203** (`gap-causes.md:146-147`, `steady-nofuse4` vs `steady-fused2`). |
| correct value | 203 calls/token; quantise+dequantise on 203 calls; the measured grouping win is `160.505 -> 158.021` at 259 -> 203 submits (`steady-nofuse4` / `steady-fused2`). |

### F3 — MED — `PAYLOAD_REUSE` is stated as "never tested / no-op" in two files but as a live flag in the audit record

| | |
| --- | --- |
| file:line | `decomposition-vs-ref.md:262`; `k-split-gate.md:48-49` |
| claim | "`PAYLOAD_REUSE`, **never tested** — the flag guarded `_row_key`, which returns `None` unconditionally (M100)" / "`PAYLOAD_REUSE=False`: **no-op** — `_row_key` returns `None` unconditionally, so this switch never executed and excluded nothing (M138)" |
| violation | Rule 7 (the brief's "PAYLOAD_REUSE excluded" framing must not be current). The two sentences are consistent with each other and with the current finding, **but** `findings-evidence-audit.md:52` records `PAYLOAD_REUSE = True` at `HEAD:extra/rockchip/kernels/npu/npu_linear.py:966`, i.e. the constant is live and set True, while the code path it guards is dead. As written, "never tested" reads as "not measured yet" rather than "the experiment was a no-op by construction". |
| correct value | "`PAYLOAD_REUSE` is `True` at HEAD (`npu_linear.py:966`) but guards nothing: `_row_key` returns `None` unconditionally, so the `False` arm was byte-identical to the `True` arm. The option participates in no measurement and neither moves nor excludes the `2560x4096` row (M138)." |

### F4 — MED — the definition of `PAYLOAD_REUSE`'s flag line is not the one the current commit message uses

Cross-reference only: `findings-evidence-audit.md:52` cites `npu_linear.py:966` for `PAYLOAD_REUSE`,
`k-split-gate.md` cites no line. Not a rule violation in the audited set; recorded so the canonical
sheet's entry can name the line once.

---

## G. Cross-document contradictions on one quantity (summary)

| quantity | values seen | where | canonical |
| --- | ---: | --- | ---: |
| ours, submit/token | 141.226 / 141.231 / 141.4 / 141.688 / 142.34 / 142.89 / 145.931 | `decomposition-inmodel.md:39`; `steady-census-submit.log:30`; `target-provenance.md:98`; `steady-fused2`; `decomposition-vs-ref.md:56,125`; `decode-gap.md:189`; `PER-KERNEL.md:15` | **141.688** (`steady-fused2`, wall-matched) / 141.231 (census) |
| submit delta vs reference | +4.120 / +4.58 / +4.3 / +5.23 / +5.8 | `decomposition-inmodel.md:39`; derived; `target-provenance.md:98`; `decomposition-vs-ref.md:125`; `decode-gap.md:189` | **+4.58** (fused2 submit 141.688 − 137.107) |
| ours, wall | 157.55 (7-step) / 157.806 (1+3) / 157.913 (`ab-our-2`) / 158.021 (3+3) / 158.268 (`steady-refproto`, 1+3) / 159.295 (pre-grouping) / 166.8-167.4 (`abba`, 1+3 at 73.9-81.3 C) | `target-provenance.md:20-22`; `gap-causes.md:20-24`; `abba-same-session.md` | **158.021** certified (3+3, 64 tokens); 157.55 (7-step); 157.806 (1+3) |
| reference wall | 152.59 / 153.20 / 153.30 / 153.451 / 156.95 / 157.344 / 166.8-167.4 | `decode-gap.md:21`; `decomposition-vs-ref.md:3`; `target-provenance.md:17`; `reproduce-153.md:44`; `target-provenance.md:18`; `gap-causes.md:19`; `abba-same-session.md:19` | 153.451 (7-step, live) / 157.344 (64-token gated) |
| `2560x4096` ours us/call | 401.4 / 402 / 403.4 / 403.4 (census) / 411.8-418.3 (fast3 rows) / 413.3 / 414.6 | `delta-rows.md:81`; `decomposition-inmodel.md:34`; `steady-census-submit.log:33`; `PER-KERNEL.md:22-33` | **403.4** (shipped 203), 401.4 (pre-fusion 283) |
| `2560x4096` ref us/call | 347.9 (d0) / 352.3 (mean) / 353.7 / 366.0 (d1) | `gap-causes.md:82-84`; `decomposition-inmodel.md:34` | **352.3** (mean, `ref-profile-repro`) |
| `2560x4096` delta | +4.58 / +4.61 / +4.901 / +5.72 / +5.97 | `gap-causes.md:86`; `refuted-levers.md:49`; `decomposition-inmodel.md:34`; `delta-rows.md:52`; census | **+4.901** (`decomposition-inmodel.md:34`) |
| `2560x1024` ref us/call | 100.2 / 101.2 | `decomposition-inmodel.md:37`; `ref-profile-repro` | **100.2** (3.208 ms / 32 calls) |
| ours host residual | 16.1 / 16.32 / ~16.2 / 60.2 | `target-provenance.md:99`; `decomposition-inmodel.md:61`; `decode-gap.md:295` | **16.33** = 158.021 − 141.688, of which 13.891 is `unclassified_ms` |
| submits/token ours | 203 / 259 / 283 / 307 | `decomposition-inmodel.md`; `delta-rows.md:4`; `decode-gap.md:139` | **203** (`steady-fused2` 12,789/63) |
| protocol label for 153.20 | "7-step" / "7-token loop" / "2 warm-ups + 5 measured trials" | brief; `target-provenance.md:8` | 2 warm-ups + 5 trials, 128 prompt, **8 generated / 7 intervals**, 203x7 submits |

---

## (a) Canonical value sheet

Every decode document should reproduce this sheet or defer to the file named in the last column.
Protocol is part of the value.

| # | quantity | value | protocol | artefact |
| --: | --- | ---: | --- | --- |
| 1 | reference, 7-step (8 generated / 7 intervals) | **153.451 ms/token** (6.5167 tok/s) | 2 warm-ups + 5 trials, 128 prompt, ctx 512, taskset 4-7, pinned NPU 1 GHz / DDR 2112 / CPU6 2256000 | `results/ref-profile-repro/report.json` |
| 2 | reference, 7-step, archived artifact | **153.30 ms/token** (6.5233 tok/s) | same recipe, earlier capture; trial temperatures not recorded | `results/ref-profile/report.json` `median_decode_tps` |
| 3 | "153.20" in the objective | **not a derivation of 6.5233** (which gives 153.30); no arithmetic source in the tree | — | `gap-causes.md:1,17`; `mistake.md` M134 |
| 4 | reference, 64-token gated | **157.344 ms/token** (6.3555 tok/s) | 1 warm-up + 3 measured, 128/64, ctx 512 | `candidate-retime-20261117-qwen35-4b` receipt |
| 5 | reference, own runner today at 64 tokens | 166.8-167.4 ms/token (5.97-5.99 tok/s) | 1+3, 128/64, ctx 512, 73.9-83.2 C | `ab-ref-1/benchmark.json`, `ab-ref-2/benchmark.json`, `ref-repro/benchmark.json` |
| 6 | ours, certified | **158.021 ms/token** | 3 warm-ups + 3 measured, 64 generated, ctx 512, band 55-74 C, `problems []`, `valid true` | `results/steady-fused2/report.json` |
| 7 | ours, 1+3, 64 tokens | **157.806 ms/token** (6.3369) / 6.3371 (`ab-our-1`) / 6.3326 (`ab-our-2`) | 1 warm-up + 3 measured, 128/64 | `steady-hot-our`, `ab-our-1/2` |
| 8 | ours, 7-step | **157.552 ms/token** (6.3471) | 2 warm-ups + 5 trials, 8 generated / 7 intervals | `results/steady-7step/report.json` |
| 9 | ours, 64-token gated comparison | **+0.462 ms (0.29%)** vs 157.344 | 1+3 both sides | `steady-hot-our` vs receipt |
| 10 | ours, 7-step comparison | **+4.10 ms** vs 153.451 (4.101) | 153.451 vs 157.552 | arithmetic |
| 11 | submits/token, ours and reference | **203 / 203** | post-fusion; ours 12,789 = 203 x 63 | `steady-fused2`; `ref-profile-repro` `STORE:ROCKCHIP` 151 + `ROCKCHIP:1` 52 |
| 12 | reference device (ROCKCHIP labels) | **137.1067 ms/token** | 46-run native profile, `ms/46` | `ref-profile/report.json` (identical in `ref-profile-repro`) |
| 13 | reference CPU / COPY | **14.838 / 0.622 ms/token** | same | same |
| 14 | reference label sum | **152.567 ms/token** | same; not a wall | same |
| 15 | ours submit, wall-matched | **141.688 ms/token** (trials 141.688 / 141.865 / 141.565) | `steady-fused2`, 64 generated, `partial_decode_wall_per_token.phases_ms.submit_ms` | `results/steady-fused2/report.json` |
| 16 | ours submit, census | **141.231 ms/token**, `linear-wall 144.03`, `2560x4096` 96 calls 403.4 us | `steady_census.py 14 1`, `DEV=CPU:CLANG`, one call per segment; wall 275.74 ms is not a decode wall | `results/steady-census-submit.log` |
| 17 | submit delta | **+4.58 ms** (141.688 − 137.107); census form +4.12 (141.226 − 137.107) | both must appear with which artefact each is from | arithmetic |
| 18 | ours host residual | **16.333 ms** (158.021 − 141.688); of which named quantise 0.638 + sync 0.665 + dequant 1.139 and **13.891 `unclassified_ms`** | `steady-fused2` | `partial_decode_wall_per_token` |
| 19 | `2560x4096` row, ours / ref / delta | **403.4 us (census) or 414.6 us (instrumented line)** / **352.3 us** / **+4.901 ms** | submit scope, 96 calls/token, 10.49 MB per call | `decomposition-inmodel.md:34` |
| 20 | `2560x1024` row, ref | **100.2 us/call** (3.208 ms over 32 calls, two domains) | submit scope | `ref-profile-repro` |
| 21 | k=4096 split | measured **353.4 us** (2 x 176.7, source not in the tree); **NOT shipped**, `K_SPLIT_4096 = False`; **gate INVALID** at `K_SPLIT_LAYERS={1}`; control **GATE OK** | `decode_gate.py --route logits --bitwise --tokens 128 --steps 3 --context 139` | `results/k-split-gate.md` |
| 22 | split probe | `planes==expected True` with max abs diff 0; `output==expected True` with max abs diff 0; `unsplit==split False` with max abs diff **0.263119**; `unsplit==host False` → defect on the split's **input** | `DEV=CPU:CLANG run_split_probe.py`, `K_SPLIT_LAYERS={1}` | `results/k-split-gate.md` §3 |
| 23 | `PAYLOAD_REUSE=False` | no-op; `_row_key` returns `None`; flag is `True` at HEAD | — | `k-split-gate.md` §2; `findings-evidence-audit.md:52` |
| 24 | submits lineage | **259 -> 203** measured (`steady-nofuse4` 160.505 -> `steady-fused2` 158.021, −2.484); 283 and 307 are pre-fusion captures | — | `gap-causes.md:146-147` |
| 25 | pre-fusion captures | 283 submits, `2560x4096` 401.4 us, `fast3` device class 145.931 ms | one warm decode step, one call per segment | `decode-kernels-512`, `decode-kernels-fast3`, `PER-KERNEL.md` |

---

## (b) Files that contradict the sheet

Row numbers refer to the canonical sheet above.

| file | contradicts row(s) | nature |
| --- | --- | --- |
| `results/decomposition-inmodel.md` | 15, 17, 18, 20 | submit total 141.226 (census) presented as closing the wall gap (+4.120 against +4.10) when the wall-matched submit is 141.688 (+4.581); host 16.32 called a measured residual with 13.891 unclassified; `2560x1024` ref cell sourced from a different artefact than the total |
| `results/target-provenance.md` | 3, 15, 17, 12 | 153.20 asserted as 153.30 rounded; device "141.4" and "+4.3"; §57-77 "does not reproduce 153.3" and §79 "153.3 is not stale" in one file; protocol spread stated 3.7 instead of 4.04 |
| `results/abba-same-session.md` | 3, 5, 6, 7 | "the same protocol" is correct but the conclusion generalises a 64-token live arm to "the reference does not reproduce" (153.451 does reproduce); temperature 58.2 C not in the artefact; thermal bands not matched; ratios quoted against a superseded conclusion |
| `results/gap-causes.md` | 3, 15, 17, 19, 24 | title and gap built on 153.20; Cause 1 table at 259 submits; withdrawn Cause 2 table retained in the body; 4.58/4.61/5.72 prices coexist |
| `results/decomposition-vs-ref.md` | 15, 17, 24, 19 | header "153.20 … 6.525 tok/s" (`1000/6.525 = 153.26`); submit delta +5.23 on 142.34; §9 uses the 283 basis §5 withdrew; "283 -> 203" lineage |
| `results/delta-rows.md` | 11, 19, 25 | whole file on 283 submits with no pre-fusion banner; `2560x4096` +5.72 on 39.68/33.96; "shipped wall 167.3"; pre-fusion `2560x4096` 401.4 given as the current figure |
| `results/decode-gap.md` | 1, 4, 11, 15 | mixes 152.59 / 157.34 / our 192-202 ms blocks; pre-fusion "shipped configuration" label; 307 submits; additive device=138.9/host=60.2 model |
| `results/PER-KERNEL.md` | 11, 15, 25 | per-token class total 145.931 with no submit count, which is 283-submit `fast3` |
| `results/k-split-gate.md` | 21, 19 | "measured at 353.4 us" and "worth -4.8 ms" where the projection is 153.44 from the measured base, not 152.7; 176.7 us source not in the tree |
| `results/decode-rea.md` (referenced) | 1, 6, 15 | 3.2186 tok/s, 307 submits, 143.0 device, "152.585 / **153.29** = 99.5%" (153.29 is the archived 7-step rate, not the live 153.451) |
| `results/reviews/stale-claims-review.md` (referenced) | 15, 17 | rows 18 and 254 certify 141.226 / +4.120 / host 16.32 as reproducing, which they do — against the census — but the sheet's wall-matched value is 141.688 / +4.58 |

Files that do **not** contradict the sheet within their scope: `results/reproduce-153.md`
(rows 1, 11, 14 — verbatim recipe, 203 x 7, 153.451), `results/compare-ours-vs-ref.md` and
`results/gap-analysis.md` (prefill only, no decode figure).
