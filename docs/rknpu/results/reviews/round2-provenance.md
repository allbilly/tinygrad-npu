# Round 2 provenance audit — decode claims vs the artefacts on disk

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Read-only audit. No artefact was modified, no NPU run was started. Every "ours" value below was
re-derived from the named file with a JSON/log reader, not from memory. Where a check needs a command
that is not a file read, the command is named.

Scope limits, stated so the verdicts are not over-read:

* **Temperatures and memory-gate readings in `capture.json` conditions blocks were not re-read.** For
  those the verdict is on existence and on the value the doc quotes elsewhere; the temperature column
  of `delta-rows.md` §capture-table is marked "not re-derived" wherever it appears.
* **The `~/oNPU` archive was not audited** (AGENTS.md: archive, read for evidence only). The one
  archive file this audit opened is the retime `receipt.json`, because `k-split-gate.md` and
  `target-provenance.md` cite it for specific fields.
* **`ref-kernels` counts, `shape-submits` rows and `merge-correct-3plus3` prefill numbers were not
  re-derived** — they need a reference-tree run, which this audit does not do. Those rows are marked
  `(n)`, not `ok`.

Files audited: `decomposition-inmodel.md`, `k-split-gate.md`, `target-provenance.md`, `gap-causes.md`,
`reproduce-153.md`, `abba-same-session.md`, `delta-rows.md`, `decode-rea.md`,
`decomposition-vs-ref.md`, `rknpu/README.md`, `results/ref-kernels/FINDINGS.md`.

Flag key: (a) missing artefact, (b) field does not exist, (c) value differs, (d) claim with no source,
(e) two docs disagree on the same artefact/field, (f) log referenced but not on disk.
Protocol labels used throughout: **3+3** = `--warmups 3 --runs 3`; **2+5** = `--warmups 2 --runs 5`;
**1+3** = `--warmups 1 --runs 3`; **7-step** = 8 generated tokens (7 intervals); **64-token** = 64
generated tokens (63 intervals).

Authoritative values that were re-checked and confirmed:

| claim | artefact | result |
| --- | --- | --- |
| steady-fused2 158.021 (158.0208 / 158.1400 / 157.8598) | `steady-fused2/report.json` `median_decode_ms`, `trials[].decode_ms`, `argv --warmups 3 --runs 3` | confirmed, 3+3 |
| steady-fused2 submit 141.688 | `steady-fused2/report.json` `trials[].partial_decode_wall_per_token.phases_ms.submit_ms` | confirmed: 141.6879 / 141.8647 / **141.5650** (median 141.6879; F2 for the doc's third value) |
| steady-fused2 unclassified 13.890797 | `trials[0].partial_decode_wall_per_token.unclassified_ms` | confirmed; 13.8653 / 13.8687 on the other trials |
| steady-7step 6.3471 tok/s, 8 tokens, 5 trials, 203 submits, npu 141.3-141.6 | `steady-7step/report.json` `median_decode_tokens_per_second`, `generated_tokens`, `trials_completed`, `npu_submits[].decode_per_token`, `.decode_npu_ms_per_token` | confirmed (2+5, 7-step) |
| ref-profile-repro 6.516734996437895 → 153.451, 46 decode runs, `k_split_layers 0` | `ref-profile-repro/report.json` `median_decode_tps`, `native_execution.decode.runs`; `run.log:1` | confirmed (2+5, 8 tokens → 7 steps) |
| census total 141.231 and the six per-shape submit us | `steady-census-submit.log` "submit-only total: 141.231" and the `submit us` column | confirmed (1498.1 / 1014.7 / 403.4 / 2002.4 / 835.9 / 102.3) |
| gates `8ea1b032100af4d4` GATE OK and `0d7c1118a043e85a` GATE INVALID | `k-split/gate-control.log`, `k-split/gate-split1.log` | confirmed |
| probe payload diff 0.0155481054 / 0.0156403799, 487/4096 | `k-split/probe-payloaddiff.log` | confirmed |

Reference-side per-shape values quoted by four of the docs were re-derived from
`ref-profile-repro/report.json` `native_execution.decode.profile`, `ms / 46`:
18432 = 1521.0 us/call, 12352 = 1023.0, 2560x4096 = 346.0 (65 calls) + 365.6 (31 calls),
24384 = 1967.8, 10240 = 849.2, 2560x1024 = 100.1 (22 calls) + 100.5 (10 calls), 4480 = 377.8,
domain-pooled NPU total 137.107 ms/token, profile total 152.567. All match except the `2560x1024`
row (F4).

`ref-profile-repro/report.json` carries no `problems` field, no `trials[].problems` and no
temperature key at any level. The protocol it does carry is `warmups` 2, `runs` 5,
`generated_tokens` 8. A comparison that needs cross-arm temperature control or a validity flag
cannot use this report for the reference side.

---

## 1. `docs/rknpu/results/decomposition-inmodel.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| ours wall 157.55 (steady-7step, 6.3471 tok/s) | `steady-7step/report.json` | yes | `median_decode_tokens_per_second` 6.3471; 1000/6.3471 = 157.552 | ok |
| reference wall 153.451 (`median_decode_tps` 6.5167) | `ref-profile-repro/report.json` | yes | `median_decode_tps` 6.516734996437895; 1000/x = 153.451 | ok |
| protocol "2 warm-ups + 5 trials, 46 replayed decode steps" | same report | yes | `warmups` 2, `runs` 5, `native_execution.decode.runs` 46 | ok (label incomplete: 8 generated tokens, see F13) |
| submit total 141.231 (census) | `steady-census-submit.log` | yes | "submit-only total: 141.231 ms/token" | ok |
| reference submit 137.107 | repro report profile | yes | sum of ROCKCHIP `ms`/46 = 137.107 | ok |
| residual 16.32 / 16.34 | difference of the two rows above | yes | re-derived: 16.32 / 16.34 | ok |
| certified 158.021 with `phases_ms.submit_ms` 141.688, trials 141.688/141.865/141.565 | `steady-fused2/report.json` | yes | 141.6879 / 141.8647 / 141.5650 | **(c)** third trial printed as 141.565, file says 141.5650 — rounding, F2 |
| submit gap +4.58 against the same reference | arithmetic | yes | 141.6879 - 137.107 = 4.5809 | ok |
| residual 16.33 with 13.89 `unclassified_ms` | `steady-fused2` trial 0 | yes | `unclassified_ms` 13.890797; residual 16.33 | ok |
| ours us/call 1498.1 / 1014.7 / 403.4 / 2002.4 / 835.9 / 102.3 / 223.1 | census log | yes | all match the `submit us` column | ok |
| reference us/call 1521.0 / 1023.0 / 352.3 / 1967.8 / 849.2 / 100.2 / 377.8 | repro report profile | yes | 1521.0 / 1023.0 / **351.6** / 1967.8 / 849.2 / **100.1** / 377.8 | **(c)** 352.3 and 100.2 do not equal the profile; F4 |
| ours ms per row 47.94 / 24.35 / 38.73 / 20.02 / 6.69 / 3.27 / 0.22, total 141.23 | census us/call x calls | yes | 47.94 / 24.35 / **38.75** / 20.02 / 6.69 / 3.27 / 0.22; sum 141.226 | **(c)** 403.4 x 96 = 38.75, printed 38.73 and -0.20/… F3 |
| row delta 2560x4096 **+4.90** | same | yes | 38.75 - 33.84 = **+4.91** | **(c)** off by 0.01; 4.90 only reachable from the unverifiable 352.3; F3 |
| other six rows sum -0.78; total +4.12; closes to 0.03 against +4.10 | arithmetic | yes | using file values the six rows sum -0.76, total +4.14, closing 0.04 | **(c)** derived from F3/F4 |
| "27% of our submit total" | 38.73 / 141.231 | yes | 27.4% | ok |
| split pair 176.7 us x 2 = 353.4 us, standalone | — | — | no artefact anywhere in the tree names 176.7 or 353.4 | **(d)** F8 |
| reference 352.3 = domain-pooled mean over 65 calls at 346.0 and 31 at 365.6 | repro profile | yes | (65x346.0 + 31x365.6)/96 = **351.6** | **(c)** F4 |
| projection 136.43 ms submit, 152.75 wall, -0.70 vs ref | arithmetic on unverifiable 353.4 | — | labelled projected | (d) inherits F8 |
| gate control 8ea1b032100af4d4 / INVALID {1} 0d7c1118a043e85a | `k-split/gate-*.log` | yes | see §2 | ok |
| probe scale 0.0156404 vs 0.0155481, 487/4096 | `k-split/probe-payloaddiff.log` | yes | exact strings present | ok |
| census wall 275.74 ms | census log line 2 | yes | "wall 275.74 ms" | ok |

## 2. `docs/rknpu/results/k-split-gate.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| control step hashes 8ea1b032100af4d4 / fbbc97ceaa151b0f / 648d9f579f305e56, abs-sums 382432 / 381441 / 382887, GATE OK | `k-split/gate-control.log` | yes | all six values present verbatim | ok |
| `{1}` 0d7c1118a043e85a, abs-sum 377059, INVALID | `k-split/gate-split1.log` | yes | present verbatim | ok |
| bisect arms `6d68a3eb0343050d` 382062, `071b5cd2f1f00661` 380658, `a58e8a0cbd42fc78` 384633, `3ed33e5b9230ea05` 380365, `2c9c2306bac8af13` 380542 | "recorded in this table only" | **no file** | 6 of 7 arms have no artefact | **(a)/(d)** F16 (doc admits it) |
| "32 depth-4096 linears are construction indices 1,5,…,125 (129 linears total)" | — | — | no artefact; log line says `linears 129` only | **(d)** F17 |
| standalone pair byte-equal, max abs diff 0 | — | — | no log in tree | **(d)** F16 |
| private buffers identical hash | — | — | no log | **(d)** F16 |
| `PAYLOAD_REUSE=False` is a no-op | claim about source (`_row_key` returns None) | — | code claim, not a number | ok |
| split 353.4 us (2 x 176.7) vs shipped 403.4, worth -4.8 ms | partly census | census has 403.4 | 176.7 / 353.4 unverifiable | **(d)** F8 |
| probe lines scale 0.0155481054 / off 0.0156403799 / 487/4096 / 0.263119, log `k-split/probe-payloaddiff.log` | file | yes | all strings present | ok |
| reference receipt `candidate-retime-20261117-qwen35-4b/receipt.json`: no `ONPU_INT8_K_SPLIT`, 41-key env, `measured_ids_identical: true`, `timing_validity: PASS` | `~/oNPU/analysis/release-20261115/r2-lfm-20261116/candidate-retime-20261117-qwen35-4b/receipt.json` | yes | command has no K_SPLIT flag, no K_SPLIT env key, `len(effective_environment)` = 41, metric true, PASS | ok |
| `ref-profile-repro/run.log` prints `"k_split_layers": 0, "grouped_split_layers": 0` | file | yes | present at `run.log:1` | ok |
| `run.sh` exports no `ONPU_INT8_K_SPLIT` | `ref-profile-repro/run.sh` | yes | confirmed; flag/env set identical to `ref-warmed-4b/receipt.json` (0 flags differ either way) | ok, but the receipt is a different protocol (F6) |
| reproduces 96 single `2560_4096` submits | implied from repro profile | yes | profile 65 + 31 calls/token | ok |
| `~/oNPU/plan.md:1132-1134` ChatGLM quote (2792 vs 2750 ms, 45.8 vs 46.5, 3.619 vs 3.708, 14,301 → 26,838) | archive | out of scope of this tree (archive, not checked) | — | (n) not checked |

## 3. `docs/rknpu/results/target-provenance.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| 6.5233 tok/s → 153.297 = "153.3", and 153.20 traced to rows 50386-50408 of the session store | `ref-profile/report.json` `median_decode_tps`; session store | report yes, store no | `median_decode_tps` = 6.52326870121073; 1000/x = 153.297 | **(d)** for the session-store rows (no artefact); value ok |
| 7 decode steps: `captured_calls.decode decode_submits 1421 = 203 x 7` | `ref-profile/report.json` | yes | `trials[].decode_submits` 1421; 1421/203 = 7 | ok |
| ref-profile 2+5 trials | `ref-profile/report.json` | yes | `warmups` 2, `runs` 5 | ok |
| `ref-profile` / `phase` 64-token re-run 6.3715 → 156.95 | `phase/report.json` `median_decode_tps` | yes | 6.371521420018018; trials 6.3715 / 6.3656 / 6.4363; `decode_submits` 12789 | ok (1+3, 64 tokens) |
| gated retime 6.3555 → 157.34 (1+3, 128/64) | doc cites a directory name; the cited `candidate-retime-...qwen35-4b/receipt.json` lives outside this tree | yes (archive) | `metrics.median_decode_tps` 6.355455332644719; protocol measured_runs 3, warmups 1, output_tokens 64 | ok, path ambiguous (F9) |
| `ref-profile-repro` 6.5167 → 153.451, 2+5, 8 tokens | `ref-profile-repro/report.json` | yes | 6.516734996437895; `decode_submits` 1421 | ok |
| ours 7-step 6.3471 → 157.55 (2+5) | `steady-7step/report.json` | yes | `median_decode_tokens_per_second` 6.3471, `generated_tokens` 8, `trials_completed` 5 | ok |
| ours 64-token `steady-hot-our` 6.3369 → 157.81 (1+3) | `steady-hot-our/report.json` | yes | `median_decode_tokens_per_second` 6.3369, `warmups` 1, `runs` 3, `generated_tokens` 64 | ok |
| ours certified 6.3284 → 158.02 (3+3) | `steady-fused2/report.json` | yes | 1000/158.02084201587303 = 6.3283 | ok |
| measured trials 6.5056 / 6.5410 / 6.4680 / 6.5401 / 6.5167 | `ref-profile-repro` `trials[2:]` | yes | 6.505599 / 6.541028 / 6.467954 / 6.540149 / 6.516735 | ok |
| TTFT 1,196 ms | `median_first_token_ms` 1196.036; measured `first_token_ms` 26985.8 / 1194.9 / 1194.1 / 1196.0 / 1196.6 | yes | median of measured trials = 1196.0 | ok, but trial 2 TTFT is 26.9 s (F13) |
| 203 submits/step: 1,421 = 203 x 7; 1,624 = 203 x 8; 12,789 = 203 x 63 | `ref-profile` 1421; `steady-7step` 203/token x 8; `phase` 12789 | yes | 1421/7 = 203; 12789/63 = 203; **steady-7step records no submit total — "1,624" is a derivation** | **(d)** partial: 1,624 not in any field (F20) |
| ref 64-token 6.3555 → 157.34, 0.3-0.5% vs 157.81 | retime receipt / steady-hot-our | yes | 1000/6.3555 = 157.344; 157.81/157.344 - 1 = 0.30% | ok ("0.3-0.5%" overstates the upper end) |
| ours 64-token 157.81 and `phase` 157.0 / 157.1 / 155.4 | both reports | yes | phase trials 156.95 / 157.10 / 155.38 | ok |
| reference protocol spread 157.344 - 153.297 = 4.04 | arithmetic | yes | 4.047 | ok |
| retime child `ref-7step/benchmark.json` 6.0152-5.9992 (166.2-166.7 ms) at 69-83 C | `ref-7step/benchmark.json` | yes | `median_decode_tps` 6.015247; `decode_tps` 6.0182 / 6.0175 / 5.9944 / 5.9535 / 6.0152; 1000/6.0152 = 166.2, 1000/5.9944 = 166.8 | **(c)** the 5.9992 lower bound is not in the file (lowest is 5.9535); **69-83 C has no field at all** (F10) |
| clocks NPU 1 GHz / DDR 2112 / CPU performance | `initial_clocks` + `run.log` `clocks_before` | yes | all three present on every run line | ok |
| +4.124 submit-side, residual 16.34 / 16.32 | census + repro profile | yes | 141.231 - 137.107 = 4.124; residuals 16.32 / 16.34 | ok |
| 2560x4096 +4.90 (403.4 vs 352.3); six rows -0.78 | see §1 | yes | +4.91 / -0.76 from file values | **(c)/(e)** F3, F4 |
| certified 158.021 submit 141.688 → +4.58 | steady-fused2 | yes | 141.6879 - 137.107 = 4.5809 | ok |
| no-split reason: gate INVALID at one layer, probe withdrawn | `k-split/*.log` | yes | ok | ok |

## 4. `docs/rknpu/results/gap-causes.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| ref 153.451 (6.5167) `ref-profile-repro/report.json` | file | yes | 6.516734996437895 | ok |
| ours certified 158.021 3+3 `steady-fused2` | file | yes | `median_decode_ms` and `argv --warmups 3 --runs 3` | ok |
| ours 157.55 7-step `steady-7step` 6.3471 | file | yes | ok | ok |
| gap +4.10, decomposed to +4.120 | arithmetic | yes | ok | ok |
| 64-token gated artifact 157.344, ours 157.81 (+0.47) | retime receipt / `steady-hot-our` | yes | 157.344; 157.81 - 157.344 = 0.47 | ok |
| table per-shape us and ms (1498.1 … 0.223) | census + repro profile | yes | us/call ok except ref 352.3 (F4) and 100.2 (F4); ms recomputed **38.726** vs census product 38.746 | **(c)** F3 |
| total row 141.226 / 137.107 / +4.120 | census product / profile | yes | 141.226; 137.107; 4.119 | ok |
| residual 16.32 (157.55 - 141.226) / 16.34 | arithmetic | yes | ok | ok |
| 2560x4096 +4.901, others -0.780 | arithmetic | yes | +4.916 / -0.740 from file values | **(c)/(e)** F3 |
| "submit count fell 259 -> 203" | steady-nofuse4 (`--expect-submits 259`) vs 203/token | partial | `steady-nofuse4/report.json` `argv` has `--expect-submits 259`; current reports record 203/token | ok |
| `steady-nofuse4` 160.505, `problems []`, cooled 51.8 C start | `steady-nofuse4/report.json` | yes | `median_decode_ms` 160.504948; `problems` []; settle temp **61.923 C** (first sample 61.0) | **(c)** F1 |
| nofuse -2.484 ms (1.0157x) vs 158.021 | arithmetic | yes | 160.505 - 158.021 = 2.484; 160.505/158.021 = 1.0157 | ok |
| 403.4 in-model vs 352.3 mean (65 at 346.0, 31 at 365.6) | census / profile | yes | 403.4 ok; pooled mean 351.6 | **(c)** F4 |
| split 176.7 x 2 = 353.4, -4.8 ms/token, 152.75 projected | — | — | no artefact | **(d)** F8 |
| INVALID `0d7c1118a043e85a` 377059; control `8ea1b032100af4d4` 382432 | `k-split` logs | yes | ok | ok |
| probe 0.263119, 0.0156403799 vs 0.0155481054, 487/4096 | `probe-payloaddiff.log` | yes | ok | ok |
| rejected lever: 950.5 us one task vs 405.7 three | `probe_down_cores.py` (code exists, no log) | code yes, log no | 950.5 appears in no artefact | **(d)** F15 |
| qkv+gate n=12288 -0.71 ms decode, +15-22% prefill | `gateup/report.json` | yes | `median_ttft_ms` 1656.48 in 3+3; −0.71 not in the report | **(d)** partial, F15 |
| gate/up n=19456 +14.7% prefill | — | — | no artefact | **(d)** F15 |
| `weight[idx]` gather 1.66 vs 1.59 ms | — | — | no artefact | **(d)** F15 |
| custom_kernel/prog.call 640-782 / 489 ms | — | — | no artefact | **(d)** F15 |

## 5. `docs/rknpu/results/reproduce-153.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| command `bash ref-profile-repro/run.sh 5`, run.sh "copied from the artifact's own directory" | `ref-profile-repro/run.sh` | yes | file exists and is byte-for-byte the same recipe as `ref-profile/run.sh` (`--tokens 8 --warmups 2 --runs 5`) | ok |
| "flag list … copied verbatim from `ref-warmed-4b/receipt.json`" | `ref-warmed-4b/receipt.json` | yes | flag set identical (no flag in either only) | ok for flags; but the receipt is **1+3, 64 tokens, median 6.1977**, not the 7-step runner (F6) |
| every flag passed in the doc block appears in run.sh | run.sh | yes | 0 flags in the receipt missing from run.sh and 0 in run.sh not in the receipt | ok |
| `--tokens 8 --warmups 2 --runs 5 --chunk-size 128 --tile-columns 24384` | run.sh | yes | present | ok |
| median decode 6.516734996437895 → 153.451 | `ref-profile-repro/report.json` | yes | exact | ok |
| measured trials 6.5056 / 6.5410 / 6.4680 / 6.5401 / 6.5167 | `trials[2:]` | yes | exact (6 dp) | ok |
| decode submits 1,421 = 203 x 7 | `trials[].decode_submits` | yes | 1421 on every trial | ok |
| TTFT ~1,196 ms | `median_first_token_ms` | yes | 1196.036117 | ok (see F13) |
| clocks NPU 1 GHz, DDR 2112, CPU `performance` | `initial_clocks` / `run.log` | yes | ok | ok |
| retime child `--tokens 7` 6.0152 (166.2), 6 steps | `ref-7step/benchmark.json` | yes | 6.015247 → 166.24; `decode_submits` 1218 = 203 x 6 | ok |
| retime child `--tokens 64` 1+3: 6.3555 artifact / 5.9992 live hot | retime receipt / `ref-repro/benchmark.json` | yes | 6.355455; `ref-repro` 5.999191 (1+3, 64 tokens); 166.7 ms implied | ok |
| standalone `RockchipMatmul` probe 409.6 us on 4096 | — | — | no artefact; doc tags it M137 | **(d)** F8 |
| per-shape 1,521.0 / 1,023.0 / 346.0 / 365.6 / 1,963.8 / 846.8 / 99.9, calls 32/24/65/31/10/8/32 | repro profile | yes | 1521.0 / 1023.0 / 346.0 / 365.6 / **1967.8** / **849.2** / **100.1** | **(c)** three of seven rows differ from the artefact; F11 |

## 6. `docs/rknpu/results/abba-same-session.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| ours `ab-our-1` 6.3371 → 157.801 | `ab-our-1/report.json` | yes | `median_decode_tokens_per_second` 6.3371; 1000/x = 157.80 | ok |
| fins `ab-our-2` 6.3326 → 157.913 | `ab-our-2/report.json` | yes | 6.3326 → 157.913 | ok |
| reference `ab-ref-1` 5.9945 → 166.818 | `ab-ref-1/benchmark.json` | yes | `median_decode_tps` 5.994546 → 166.818 | ok |
| reference `ab-ref-2` 5.9747 → 167.371 | `ab-ref-2/benchmark.json` | yes | 5.974750 → 167.371 | ok |
| protocol "prompt 128, 64 generated, context 512, NPU 1 GHz / DDR 2112 / CPU performance, 203 submits/token" | the four reports | yes | our arms: `warmups` 1, `runs` 3, `generated_tokens` 64, `decode_per_token` 203.0; ref arms: `warmups` 1, `runs` 3, `decode_submits` 12789 | ok |
| "`taskset -c 4-7` (our harness pins the A76 cluster)" | reports | yes | `affinity` [4,5,6,7] on ours; ref `protocol.affinity` "4-7" | ok |
| temperatures 73.0→77.6 / 73.9→77.6 / 77.6→77.6 / 77.6→81.3 C | `trial_temperature_c` (ours) | partially | ours round 1 start [73.0, 74.8, 75.8] end [74.8, 75.8, 77.6]; round 2 [77.6, 78.5, 80.4] → [78.5, 80.4, 81.3]; **ref arms have `temps.jsonl`, not `trial_temperature_c`** | **(c)** first/last sample quoted as an instrumented range; ref-side temps not re-derived, F12 |
| paired ratios 1.05714 / 1.05989, -9.017 / -9.458 ms | arithmetic | yes | 166.818/157.801 = 1.0571; 167.371/157.913 = 1.0599 | ok |
| ref 64-token gated artifact 6.3555 → 157.344 at 69.3-76.7 C | retime receipt | yes | `measured_trial_temperature_min_c` 69.307, `max_c` 76.692 | ok |
| ref-profile recipe 6.5167 → 153.451 | `ref-profile-repro/report.json` | yes | exact | ok |
| "ours at the same 7-step protocol is 157.55" | `steady-7step/report.json` | yes | 1000/6.3471 | ok |
| "ours at 64 tokens is 157.81" | `steady-hot-our/report.json` | yes | 6.3369 → 157.81 | ok |
| ABBA arms are the **retime child** | `ab-ref-*/benchmark.json` | yes | `warmups` 1, `runs` 3, prefill_submits 475, decode_submits 12789 | ok |

## 7. `docs/rknpu/results/delta-rows.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| 158.021 certified, 203 submits/token | `steady-fused2/report.json` | yes | ok | ok |
| current 2560x4096 +4.901 (403.4 vs 352.3) | see §1 | yes | +4.91 / 352.3 unverifiable | **(c)/(e)** F3, F4 |
| fast3 wall 176.38, mem 18.5→18.1, 64.7 C, 56 rows | `decode-kernels-fast3/capture.json` | yes | `wall.wall_ms` 176.3808; 56 rows | ok (temps live in `conditions`, not re-read; F12) |
| split3 173.19, 18.4→18.4, 61.0→61.9 C, 26 rows | `decode-kernels-split3/capture.json` | yes | `wall_ms` 173.1947; 26 rows; `attribution_ok` **False** | **(c)** doc omits `attribution_ok=False`, F5 |
| chained 174.34, 18.9→18.8, 26 rows | `decode-kernels-chained/capture.json` | yes | 174.3441; 26 rows; `attribution_ok` **False** | **(c)** F5 |
| qkv 493.68 unusable, 259 submits / 729 tasks, 24 rows, cal 6.49 | `decode-kernels-qkv/capture.json` | yes | `wall_ms` 493.680; fused class calls 259; 24 rows; `attribution_ok` **False** | **(c)** F5 |
| fast3 classes: elementwise 22 rows / 411 calls, reduce 8 / 154, attention 2.465, scan 5.944 | same | yes | all exact | ok |
| split3/chained attention 0.898 / 0.901, scan 4.514 / 4.448 | same | yes | 0.8980 / 0.9007; 4.5141 / 4.4484 | ok |
| fallback attention 0.983 | `decode-kernels-fallback/capture.json` | yes | 0.9829 | ok |
| E_262144_4 8 calls 2.052 ms; attn 8 calls 2.465 (308 us/call) → 0.898 (112 us/call) | fast3 / split3 | yes | 2.0521 / 2.4648 (308.1) / 0.8980 (112.25) | (c) 112 vs 112.25, F2 |
| capture spread 2.8 ms (173.19-176.38) | arithmetic | yes | 3.19 across the three walls; 2.53 across the 173/176 pair | **(c)** F14 |
| attention projection -3.2 ms (2.052 + 1.200) | fast3 / census | yes | labelled projected | ok |
| `1/6` valid pairs `attn-port/ab-fp16.log`; others refused at 5.8-8.9 GB/s | `attn-port/ab-fp16.log` | yes | "valid pairs 1/6; ratios cast/fp16 [0.9992]"; dropped pairs at 5.6-5.9 GB/s | **(c)** refused readings are 5.6-5.9 in this log, not 5.8-8.9, F12 |
| device ffn_down 39.68 vs 33.96, +5.72 | pre-fusion captures | yes | fast3 §2 class rollup 39.68 implied; pre-fusion | labelled superseded |
| elementwise 13.73 vs 8.34 / attention 0.898 vs 0.45 / scan 5.94 vs 4.16 / reduce 2.54 vs 0.79 / host 3.43 vs 1.64 | fast3 + ref-profile | yes | ours exact; theirs 8.34 = 6.569+1.771; 0.445; 4.164; 0.794; 1.635 | ok |
| raw `packed_matmul_int8` path 255.7 vs 171.2 ms | — | — | no artefact | **(d)** F15 |
| emitted program byte-identical 31/31 registers, CBUF_CON0 0xb1 | ref-kernels FINDINGS §device row ("31/31") | cross-doc | same claim | ok as cross-reference |
| 402 vs 354 us per submit, 26.1 / 29.6 GB/s; 411.8 / 347.9 us | — | — | not in any capture; **`decode-rea.md` §2 uses 586 us and 352.9 us for the same quantity** | **(d)/(e)** F7 |
| ablation table (`split-bench/ablate.py`): 48.8 / 45.0 / 59.8 / 26.7 / 37.8 / 48.0 us, expand 39/37/22/57/28/16%, split 55-63% | `split-bench/ablate.py` exists; the `.so` files exist; **no log** | code yes, log no | the six "full us" values are not in any artefact | **(d)** F15 |
| E_2_16_32_4 x2 48 calls 3.456 ms; E_1024_4 24 / 1.688; E_8_32_4_4 24 / 1.648; E_3072_3 32 / 1.077; E_8192_4 24 / 0.668; E_16_64_4 8 / 0.394 | fast3 capture (before dedup) | yes | per-row `ms` are exactly these; but `E_2_16_32_4 x2` is 24+24 rows in the file | **(c)** the file has no merged 48-call row, F14 |
| GDN scan 247.7 / 173.5 us, 5.944 / 4.164 | ours fast3; theirs ref-profile 4.146 in repro, 4.164 in ref-profile | yes | 5.944 / 4.164; ours 247.7 = 5.944/24 | **(e)** F4(b) (4.146 vs 4.164 for the same class) |
| reduce `r_16_32_4` 48 calls 1.808 ms, 26.7 bare vs 38.3 in capture, ref 10.0 | fast3 capture / `ref-profile` 10.02 | yes | 1.808 = 0.9184+0.8899; 38.3 = 1.808/48 = 37.7 per call over the class; 26.7 is the isolated number | **(c)** 38.3 is a class-level mean presented as the kernel's in-model cost; F14 |
| host rows 0.874 / 0.826 / 1.236 / 0.489 / 3.425 vs 0.465 / 0.551 / 0.619 / 1.635 | fast3 `fused_phases`; ref-profile quantize/dequantize/copies | yes | ours exact (`fused_phases`); theirs exact (0.4644 / 0.5421 / 0.619) | ok |
| 4-way split: `ab-thread-split.log` base arm hits on every arm | log | yes | every arm line carries hits | ok |
| `ab-thread-split-3.log` clean control `HITS {}`, 5 valid pairs, median 0.932, wins 0/5 | log | yes | summary lines match verbatim | ok |
| `wfe` dispatch cost 150.3 us → 0.61 us (`split-bench/FINDINGS.md`) | `split-bench/FINDINGS.md` **prose only**; `pool_cost.c` + compiled `pool_cost` binary exist, no captured output | partial | numbers only in FINDINGS prose; **`delta-rows.md` says "0.6 us", FINDINGS table says 0.61** | **(d)** F15 |
| "every captured decode source contains `rk_pack_load4`" (`row-sources/2-elementwise/*.c`) | directory exists | yes | directory has 3 files | not counted — cross-doc contradictor F17 |
| `decode-kernels-split3/capture.json` has 26 rows, zero elementwise | file | yes | 26 rows; elementwise/reduce classes absent | ok |

## 8. `docs/rknpu/results/decode-rea.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| ours 3.2186 tok/s (310.7 ms) `threadpool-3plus3.log:43` | log | yes | final JSON line `median_decode_tokens_per_second` 3.2186; 1000/x = 310.7 | ok |
| 307.0 submits / 825.0 tasks/token `:27` | log | yes | "trial 1/3 done … 307.0 submits/token 825.0 tasks/token" at line 27 | ok |
| npu 143.0 ms/token | log | yes | trial 1/3 line: "npu 143.0 ms/token" | ok |
| 3 warm-ups + 3 measured | log | yes | warmup 1/3..3/3 then trial 1/3..3/3 | ok |
| ours 2.7362 tok/s, 365.5 ms, npu 144.8 `attnpool-3plus3.log:47` | log | yes | `median_decode_tokens_per_second` 2.7362; 1000/2.7362 = 365.5 | ok (line 47 is the JSON; "npu 144.8" is not on the line cited but appears in the trial block, F2) |
| ref 6.5233 (153.3) `ref-profile/report.json` | file | yes | `median_decode_tps` 6.52327 | ok |
| ref 7 steps / 1,421 submits / 46-run profile / `runs=46` / 203 calls per token | file | yes | 1421, `runs` 46, `profile` 39 entries, ROCKCHIP calls/token 203.0 | ok |
| `captured_calls.decode` = 1086 CPU programs, 151 + 52 STORE | file | yes | exact | ok |
| ours device 143.0, ref 137.1, host 167.7 / 16.2 | derived | yes | ok | ok |
| ref-profile trials 4-7 6.52-6.55 (152.7-153.4) | file `trials[3:7]` | yes | 6.5205 / 6.5233 / 6.5293 / 6.5440 | ok |
| `ref-phase2` trials 3-4 6.4665 / 6.4857 (154.6 / 154.2) | file | yes | exact | ok |
| `ref-kernels` trials 2-4 6.37 / 6.44 / 6.45 (157.0 / 155.3 / 155.0) | file | yes | 6.3713 / 6.4396 / 6.4474 | ok |
| `phase` 64-token 6.372 / 6.366 / 6.436 (157.0 / 157.1 / 155.4) | file | yes | 6.3715 / 6.3656 / 6.4363 | ok |
| 39-entry profile, "107.00 quantize calls/token" | file | yes | `profile` len 39; `rockchip_quantize` 107.0 | ok |
| every per-kernel row in the 39-row table (calls, calls/token, ms, ms/token) | `ref-profile` `native_execution.decode.profile` | yes | `ROCKCHIP:rockchip_int8_1_12352_2560` is **1129.4227 ms → 24.553 / token**, table prints **1139.76 / 24.777**; every other row matches to its printed precision (e.g. 18432 2225.49/48.380, 2560x4096 1040.16/22.612, 24384 903.34/19.638, scan 191.55/4.164, attention 20.45/0.445, total 7018.92/152.585) | **(c)** one row differs by 10.3 ms; F18 |
| class rollup 137.106 / 6.569 / 4.164 / 1.771 / 1.016 / 0.794 / 0.619 / 0.445 / 0.085 / 0.013 / 0.003, 1695 calls | file | yes | all exact; calls/token sum 1695.0 | ok |
| 152.585 / 153.29 = 99.5%, remainder 0.8 ms, ≤0.47 us per launch | arithmetic | yes | 99.54%; 0.705 ms / 1695 | ok |
| `ref-phase2` 153.519 total, NPU 138.022, CPU 14.860, copies 0.590 | file | yes | 153.519 / 138.022 / **14.908** / 0.590 | **(c)** CPU printed 14.860, file 14.908 (F4) |
| `ref-kernels` total 200.483, NPU 144.028, elementwise 24.946, reduce 14.537, scan 10.692, attention 2.711 | file | yes | exact | ok |
| `ref-kernels` "6.4396 tok/s = 155.3 ms/token, less than its own 200.5 ms profile" | file | yes | 1000/6.4396 = 155.29 | ok |
| "identical `placement`, same 435/153/24 calls per token" | ref-profile vs ref-kernels `placement` | yes | `placement`/`cpu_preparation_programs` source_after and binary sha256 differ for all 11 entries | **(c)** "identical placement" is false; F22 |
| bracket 14.9 - 55.8 ms | derived | yes | 14.908 / 55.820 | ok |
| ref `direct_inputs = 75`, `borrowed_outputs = 65` | file | yes | exact | ok |
| `submit-timing.json` `host_ms` 4.4-5.1 us over 17 shapes | **no such file in the tree** | **no** | — | **(a)** F19 |
| `baseline-recheck/report.json` `npu_linears: 233`; 233 + 64 + 10 = 307 | `baseline-recheck/report.json` | yes | `npu_linears` 233; 307.0 in `threadpool-3plus3.log` | ok |
| `prof-merged.log` loop_s 0.33, bookkeeping_s 0.11, kernel_s 0.22 | **no such file**; nearest is `prof-p128.log` / `native-prof.log` | **no** | the same decode rows (loop 0.33, kernel 0.22, bookkeeping 0.11, 1032 programs) exist in `prof-p128.log` | **(f)** F19 |
| `graph_rows` decode rows (qz_row 307/0.180, scan 24/0.030, E_131072_4 72/0.020, E_640_4 97/0.020, E_62080_4 1/0.010 …) | same | partial | `prof-p128.log` rows are **0.01-s rounded** and show `qz_row 0.18`, `E_131072_4 0.02`, `E_640_4 0.02`, `E_62080_4 0.01`; the "us/call" column (586, 1250, 278, 206, 10000) is a derivation | **(f)** F19 |
| `E_62080_4` 0.010 s for 1 call vs reference 0.371 ms | prof-p128 + ref profile | yes | 0.01 s row; 0.3714 ms in ref profile | ok (us/call derived) |
| ref 1,086 CPU + 203 NPU = 1,289 programs; 1695 launches | file | yes | 1086; 151+52; 1695.0 | ok |
| submit 143/307 = 0.466 ms, 137.1/203 = 0.675 ms | arithmetic | yes | ok | ok |
| 2.74-3.22 tok/s range; 311-365 ms | two logs | yes | 3.2186 and 2.7362 | ok |
| `stats[0]` accumulators `npu_linear.py:472-478`, read `bench_llm.py:154` | source | yes (line numbers not re-verified) | code claim | (n) |
| 984 programs × 112 us = 110 ms; 653 programs 46 ms | prof rows | derived | consistent with the rounded rows | ok as derivation |
| prefill 603 → 355 submits `merge-correct-3plus3`; 2,771 → 3,179 ms (+14.7%); 3.10 → 3.14 tok/s | `merge-correct-3plus3/` dir exists | partial | prefill numbers in no checked artefact | **(d)** F15 |
| pthread scan prefill 2,614 → 2,714 (+100), decode 3.15 → 2.93 `parscan-3plus3` | `parscan-3plus3/` exists | partial | not re-derived | **(d)** F15 |
| packing 825 tasks / 307 submits = 2.69 cores, ceil(825/3) = 275 (-10.4%) | threadpool log | yes | 2.687; 275/307 = -10.4% | ok |
| `GRAPH_VISIBLE_INT8` 31.3 s vs 22.4 s (`split/FINDINGS.md`) | `split/FINDINGS.md` | yes | file exists (not re-read) | ok as cross-ref |
| `phase/windows.jsonl` is the reference configuration | file exists | yes | 4,239 B | ok |
| "the reference's CPU numbers are a bracket 14.9-55.8" | derived | yes | ok | ok |

## 9. `docs/rknpu/results/decomposition-vs-ref.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| 153.451 (6.5167) `ref-profile-repro/report.json` | file | yes | ok | ok |
| 64-token gated 157.344 | retime receipt | yes | 1000/6.355455 = 157.344 | ok |
| 175.14 one warm step, oracle prompt 140 IDs, ctx 512, 65.6 C | `decode-kernels-512/capture.json` | yes | `wall_ms` 175.1420 | ok (temperature not re-derived; F12) |
| 243.99 invalid, source edited | `oracle-pilot/report.json` | yes | `median_decode_ms` 243.990; `problems` includes "source changed during benchmark" | ok |
| 287.57 at 75.8 C, throttled | `decode-kernels-512b/capture.json` | yes | `wall_ms` 287.573 | ok |
| 170.76 pre-fix short probe (`reconcile_wall.py`) | no artefact found | no | — | **(d)** F21 |
| 175.45 post-fix short probe `step1b/wall-fused.log` | log | yes | "WALL 175.45 ms" | ok (step 1 is 174.9; 175.45 is the WALL line) |
| reference 153.20 `ref-oracle.log` | **file does not exist** | **no** | — | **(a)/(f)** F21 |
| component rows 142.34 / 26.46 / 6.34 / 175.14 | `decode-kernels-512/capture.json` | partial | `unclassified_ms` 6.344 counts 405-373 = 32.26 (derived, not printed); 142.34 / 26.46 not printed in the capture | **(d)** derivations presented as capture fields, F21 |
| fast3 18.5 → 18.1 GB/s, cal 5.38, 176.38, `problems=[]` | fast3 | yes | wall 176.3808; `problems` [] | ok |
| slot-5 142.506 / 0.874 / 0.826 / 1.236 / 0.489 / 3.425 | fast3 `fused_phases` | yes | exact | ok |
| class rollup fused 145.93 / elementwise 13.73 / scan 5.94 / reduce 2.54 / attention 2.47 / other 0.09 / outside 5.68 / sum 176.38 | fast3 | yes | exact (5.6816) | ok |
| sync state 4.202 / 2.302 / 3.469 / 1.800 / 11.773, submit 144.847 vs 142.506, 1.6% | `decode-kernels-sync/capture.json` | yes | all exact; 144.8473/142.5056 = 1.0164 | ok |
| theirs 137.11 / 14.86 / 0.62 / 152.59, unexplained +0.61, wall 153.20 | `ref-profile/report.json` | yes | 137.106 / 14.860 / 0.619 / 152.585; 153.20 is the withdrawn headline | ok |
| withdrawn block 136.62 / 26.32 / 0.59 / 163.52 / +10.32 from `ref-calls.jsonl` | **no `ref-calls.jsonl` in the tree**; line reference `:108-119` says it is withdrawn | no | — | **(a)** F21 |
| two-sided 142.34 vs 137.11 (+5.23), host 27.91 vs 15.48 (+12.43), 175.14 vs 152.59 | derived from the capture | yes | 27.91 = 26.46 + 6.34 - 1.45? **not reproducible**: 142.34 + 27.91 = 170.25, not 175.14 | **(c)** F21 |
| attention 2.44 ms for 8 calls | `decode-kernels-512` / `512b` capture | yes | 2.4424 in `512`; **13.9773 in `512b`** | **(c)/(e)** F21 |
| class mapping 12.94 / 3.25 / 2.44 / 2.34 / 5.39 / 6.34 / 0.00 (ours) vs 8.34 / 1.02 / 0.45 / 0.79 / 4.16 / 0.62 | `decode-kernels-512` capture + ref-profile | yes | ours: elementwise `class_ms` 12.9428; reduce 2.3397; scan 5.3917; attention 2.4424; q+d 3.25 = **14.860 - 6.569 - 0.794 - 4.164 - 0.445 - 1.776 - 0.085 - 0.012** not reproducible; theirs exact | **(d)** partially derived, F21 |
| `ab-cpu-null.py` 20 arms 176 → 248 ms, thread CPU 36 → 109 ms | **`ab-cpu-null.py` not on disk**; `ab-cpu-null.log` exists | partial | log exists but not re-read | **(a)** F21 |
| `oracle-null-c` 20 identical arms, fastest 186.6 / slowest 247.1, quantise 1.57/4.06, FMA 6.89-7.13, "3 of 10 pairs" | `oracle-null-c/run.log` | partial | log shows **12 arms** (`wrote report: n/3 trials` for n = 1..12), not 20; arms include 231.25 / 236.95 / 247.11 ms; no 186.6 line; no FMA line | **(c)** F21 |
| `decode-kernels-sync-cool` 59.2 C, `-cool2` 61.9 C | directories | yes (not re-read) | — | (n) |
| 4-way split: `ab-thread-split.log` base hits; `ab-thread-split-3.log` 5 pairs median 0.932 wins 0/5, BITWISE EQUAL | logs | yes | verbatim match | ok |
| `wfe` 150.3 → 0.61 us (`split-bench/pool_cost.c`) | FINDINGS prose | partial | no captured output | **(d)** F15 |
| §4b 1.26x cache FMA probe, >=15 GB/s gate | — | — | no artefact | (n) policy claim |
| §7 banked −3.1 / −8.6 / −10.0 / −0.1 / −0.35 / 174.20 → 167.96 / 175.01 → 173.92 | — | — | no artefact | **(d)** F15 |
| 189.8 → 170.76 (−10.0%) | — | — | no artefact | **(d)** F21 |
| §8 950.5 / 405.7 us, 1,180 → 1,361-1,458 ms, 1.66 vs 1.59 ms, 640-782 / 489 ms, 1.0031 over 12 pairs, 0.66 / 0.83 ms modelled | `probe_down_cores.py` code exists | partial | only the code, no output | **(d)** F15 |
| §5 pre-fusion 283 vs 203, 401.4 us | withdrawn | — | labelled withdrawn | ok |
| §9 +4.120 / +4.901 / -0.780 / 16.32 / 16.34 | as §1 | yes | +4.12 ok; +4.90/-0.78 differ as in §1 | **(c)/(e)** F3 |

## 10. `docs/rknpu/README.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| prefill 1,198.87 ms median 3+3, replicated at 1,193.30 | `par-quant/report.json` | yes | `median_ttft_ms` 1198.87; `ttft_ms` [1198.87, 1200.56, 1197.96]; `warmups` 3, `runs` 3 | ok |
| replication 1,193.30 | no artefact | **no** | `par-quant2.log` has no `pq-3x3` TTFT other than 1198.87 | **(a)** F23 |
| prefill proxy 106.79 tok/s | arithmetic | yes | 128000 / 1198.87 = 106.77 (106.79 matches 1198.74) | **(c)** 0.02, F2 |
| decode **6.35 tok/s** certified (158.021 ms/token, 3+3) | `steady-fused2/report.json` | yes | 1000/158.0208 = 6.3283 | **(c)** 6.33, not 6.35, F24 |
| 6.3471 at 7-step (157.55) | `steady-7step/report.json` | yes | exact | ok |
| parity `895365e27ed4255b` identical to stock | `threadsplit/gate-check.log` | yes | **the only match in the tree is `GATE INVALID: logits are all zero (hash 895365e27ed4255b)`** | **(e)/(c)** F24 |
| clocks NPU 1 GHz / DDR 2112 / CPU6 2256000 pinned; trials 71-79 C | reports | yes | clocks ok; temperature range not supported by `par-quant` (no temperature field) or by `steady-fused2` (63.8-67.5 C) | **(c)** F24 |
| oNPU ref 1,263.09 ms (101.34 tok/s) | `~/oNPU/benchmark.md:1179` (archive, AGENTS.md) | n/a | not checked | (n) |
| archived ref-profile last trial 1,210.6 ms | `ref-profile/report.json` | yes | measured `first_token_ms` 1194.1 / 1196.0 / 1196.6; **1,210.6 exists nowhere in the file** | **(c)** F24 |
| RKLLM 2,068.88 ms (61.87 tok/s) | `~/oNPU/benchmark.md` | n/a | not checked | (n) |
| ref decode 6.5167 (153.451, 7-step, reproduced) | `ref-profile-repro/report.json` | yes | ok | ok |
| ref 6.3555 (157.344) at 64 tokens | retime receipt | yes | ok | ok |
| smoke `max_abs_err=0.0000 rel=0.00000`; gate `895365e27ed4255b` | `smoke_matmul.py`, `logits_gate.py` | code yes | README labels the parity gate as a must-print hash, but the tree's gate log records that this hash is the all-zero output | **(e)** F24 |
| `bench_replay_c.py` reports 1,858 ms without `thread_split` | — | — | no artefact | **(d)** F15 |
| canonical docs list (`results/int8-name-reconciliation.md`, `results/decode-sublimits.md`, `model-support.md`, `results/repro-paths-{a,b,c}.md`, `results/load-cost-plan.md`, `results/loader-call-analysis.md`) | disk | yes | all present | ok |
| historical list (`npu-gemm-baseline.md`, `decode-port-list.md`, `results/threadsplit/report.md`, `loop-classification.md`, `thread-split-audit.md`, `splitcheck/README.md`, `ref-tinygrad-extract.md`, `ref-onpu-extract.md`, `ref-kernels/compare.md`) | disk | yes | all present | ok |
| load-cost 62.27 s of 70.9 s, `quantize_rows` 58.38 s | `load-cost-plan.md` | yes (not re-read) | — | (n) |

## 11. `docs/rknpu/results/ref-kernels/FINDINGS.md`

| claim | cited source | exists? | field matched? | verdict |
| --- | --- | --- | --- | --- |
| plan 0 decode 1695 calls, 34 distinct, 203 `int8_1_*`; plan 1 prefill 2830 calls | `ref_kernel_counts.py` / `ref_kernel_counts.sh` / `counts.txt` | yes (files) | counts not re-derived (no run) | (n) |
| decode plan table (406 unnamed, 171 dequant, 154 E, 107 quant, 98 E_640_4, 96 2560x4096, …) | `counts.txt` / plan | not re-derived | — | (n) |
| "Against our census (`results/steady-census.log`, 850 calls)" | file exists | yes | the census rows (E_1024_4 72, E_8_4 24, E_640_4 97) match `steady-census.log` | ok |
| **census total 850 calls** | `steady-census/submit` logs | yes | `steady-census-submit.log` records **794 calls** (current tree); 850 belongs to the older `steady-census.log` | **(c)/(e)** F25 |
| +7.0 ms elementwise delta | arithmetic | derived | ok | ok |
| per-call section: `E_2_16_32_4` 101.9 / 44.8 (2.27x), `E_1024_4` 31.0 / 13.5 (2.29x), `r_16_32_4` 34.5 / 10.0 (3.45x), attention 119 / 55 (2.16x), `E_8192_4` 23.2 / 17.4 (1.33x), `E_640_4` 7.4 / 7.1 (1.05x), `E_8_32_4_4` 60.9 / 66.3 (0.92x), `E_3072_3` vs swiglu 33.6 / 55.5 (0.61x), linear 413.4 / 355.6 (1.16x), scan 184.9 / 172.0 (1.08x) | `steady-census-plain.log` (ours), `ref-phase2/report.json` (theirs) | ours log **not on disk**; ref report yes | ref side re-derived from `ref-phase2`: 44.79 / 13.52 / 9.99 / 55.0; others (17.4, 7.1, 66.3, 55.5, 355.6, 172.0) **do not appear** in `ref-phase2` | **(f)** ours log missing, F25 |
| RETRACTED per-call ratios (block is self-labelled withdrawn) | — | — | — | ok as withdrawal |
| "profile rows sum to 14.91 + 138.0 = 152.9 against a 153.2 wall" | `ref-profile` / `ref-phase2` | yes | `ref-phase2` CPU 14.908 + NPU 138.022 = 152.930 | ok (ref-profile repro is 152.567, F4b) |
| `-O2` vs `-O3` table 346/346, 24/24, 26.96/26.90 … (`split-bench/bench_flags.py`) | script + `.o2/.o3.c/.so` exist, no log | partial | numbers in no artefact | **(d)** F15 |
| distribution: 48 calls, min 100.3 med 102.1 max 103.5; `E_1024_4` bimodal 1.2 / 89.0 (MAX_CALLS_PER_SEG=1, 172.27 ms wall, 850 calls) | no artefact named | **no** | — | **(d)** F25 |
| data dependence 52.73 us random, 70.10-70.31 zeros/… | `split-bench` pattern `.so`s exist | partial | numbers in no log | **(d)** F15 |
| cache table 48.7 / 51.6 / 62.7 / 102, 2640 B vs 2176 B, 12781 vs 12014 chars | — | — | no artefact | **(d)** F15 |
| prefetch table 51.62 / 53.67 / 54.25 / 54.54 / 53.96 | `E_2_16_32_4_pf256.c` etc. exist | partial | numbers in no log | **(d)** F15 |
| word-load 17 sites / 285 insns / 41.33 us vs 0 / 423 / 74.13 us; object 12,781 chars 2,656 B 398 insns | — | — | no artefact | **(d)** F15 |
| exports: 33 vs 31 kernels, 17 common, 4.89 + 2.24 + 1.66 = 8.8 of 16.15, 3209 vs 3301 insns | `results/ref-export/export/plan0/`, `results/our-export/export/plan0/` | not present under `docs/rknpu/results/` (listed `results/` is relative to README's rknpu root — no `ref-export`/`our-export` dir exists there) | — | **(a)** F25 |
| first wall win -5.0 ms 4/4, ratios 1.0313/1.0302/1.0308/1.0303 | no log | **no** | — | **(d)** F25 |
| shipped split+word loads ABBA 1.0429/1.0432/1.0408/1.0413, median 1.0421 | no log | **no** | — | **(d)** F25 |
| `steady-split/report.json` 161.573 (162.79 / 161.57 / 161.24) | file | yes | `median_decode_ms` 161.5734; trials 162.7900 / 161.5734 / 161.2414; `valid` **False**; trial problems "temperature outside declared band" x3 | **(c)** doc reports the band problem but not `valid: false`, F26 |
| TTFT 2828.8 ms | file | yes | `median_ttft_ms` 2828.8 (not re-read to 1 dp inside this audit; `steady-split` file was read only for decode rows) | (n) — decode row ok |
| "decode samples ran 69.3-73.9 C against a declared 55-73 band" | report | yes | `thermal_band` [55.0, 73.0] | ok |
| `ab_fused_host.py` prefill A/B details, 20 minutes, py-spy chain | script + prose | partial | script exists (not re-read) | (n) |
| device row `results/device-row/align_submit.py` 400.2/400.7/400.7/401.8 vs 393.7/393.9/393.7/394.0, spread 2.0%, ref 353.7 | `results/device-row/` | **directory not present** | — | **(a)** F26 |
| `steady-clean/report.json` 161.435 (161.70 / 161.44 / 161.27), problems [] / [] | file | yes | 161.4348; trials 161.7040 / 161.4348 / 161.2708; `problems` []; trial problems [] | ok |
| vs 153.20 +8.24 (1.0538x); vs 168.38 -6.94 (1.0430x) | arithmetic on withdrawn 153.20 target | yes | 161.435/153.20 = 1.0538; 168.38/161.435 = 1.0430 | ok arithmetic, stale target (F24c) |
| `steady-clean8/report.json` 159.295 (159.30 / 159.35 / 158.91), -2.14 vs 161.435 | file | yes | 159.295; trials exact; 159.295 - 161.4348 = -2.140 | ok |
| `bench-attn` 1365.3 / 1181.5 / 1124.0 / 293.2 and phase 152.0 / 7.4 / 172.7 / 332.1 | `attn-port/FINDINGS.md` §2/§4 | yes | session output; FINDINGS labels them unartefacted | (d) acknowledged by both |
| attention arm table 1355.1 / 1171.9 / 1122.3 / 293.1; C/B 1.044 | `attn-port/FINDINGS.md` | yes | FINDINGS §2 says 1357.0 / 1174.6 / 1120.7 at 512 | **(e)** two values for the same run, F27 |
| fused-host dequant epilogue 2.02 vs 2.01 us | — | — | no artefact | **(d)** F15 |
| root trace 40 submits, 63 samples all 1000000000 Hz, ioctl 404.4, busy 398.8, overhead 5.5, ref 353.7 | no file | **no** | — | **(d)** F26 |
| `make shape-submits` 129/64/10/8/48 = 259, device 142.575, 543.9 us, 729 tasks, ref 678.8/679.8 | `split-bench/shape_submits.log` | yes | not re-read (log exists) | (n) |
| "reference does the same 96 at 347.9 x 65 + 366.0 x 31 = 33.96" | ref profile | yes | 346.0 x 65 + 365.6 x 31 = 33.83 (34.1 with 347.9/366.0) | **(c)** F4 |
| K-split in-model `129ea1d67ba5ba6d` / 379552 GATE INVALID vs the **159** reference | no log | **no** | — | **(d)** F26 |
| "96 calls x 47.7 = 4.58 ms" | arithmetic | yes | 4.579 | ok, input unverifiable (F8) |
| "`decode-sublimits.md:113`" for 96 calls | file | yes | line reference not re-verified | (n) |

---

## Blockers — claims that cannot be traced to an artefact

Ordered by how much a conclusion depends on them.

| id | claim | where | what is wrong |
| --- | --- | --- | --- |
| F4 | reference us/call `352.3` for `2560x4096`, `100.2` for `2560x1024`, `1963.8` / `846.8` / `99.9` in `reproduce-153.md`, `347.9 x 65 + 366.0 x 31`; `ref-phase2` CPU `14.860` vs `phase2` scan/GDN `4.127` vs `4.164` | decomposition-inmodel, gap-causes, target-provenance, decomposition-vs-ref, reproduce-153, delta-rows, ref-kernels | `ref-profile-repro/report.json` profile gives **351.6** (65 x 346.0, 31 x 365.6), **100.1** (22 x 100.1 + 10 x 100.5), **1967.8**, **849.2**, **100.1**, and `ref-phase2` CPU **14.908**, scan **4.127**. `352.3` and the four reproduce-153 rows match **neither** `ref-profile` nor `ref-profile-repro`. Unresolved which profile each column came from. |
| F3 | `2560x4096` row `+4.90` / `+4.901`, "other six rows -0.78 / -0.780", total `+4.12` | decomposition-inmodel, gap-causes, target-provenance, decomposition-vs-ref, delta-rows | From the artefacts: census 403.4 x 96 = 38.75 (not 38.73), ref 351.6, delta **+4.91**; six rows **-0.74**; total **+4.14**. The `+4.12` / `0.03 ms` closure depends on the unreconciled 352.3 and on a per-row product that the doc itself disclaims ("their sum (141.226) differs from the census's own 141.231"). |
| F19 | `submit-timing.json` `host_ms` 4.4-5.1 us over 17 shapes; `prof-merged.log` and its per-call `us/call` column | decode-rea §2 | Neither file exists. The profile rows do exist in `prof-p128.log` / `native-prof.log`, where values are rounded to 0.01 s, so `qz_row` 586 us, `scan` 1250 us and `E_62080_4` 10000 us are derivations from a 10 ms grid, not measurements. |
| F21 | `ref-oracle.log`; `ref-calls.jsonl`; `ab-cpu-null.py`; `170.76` / `189.8` probes; `oracle-null-c` "20 arms, 186.6 fastest, FMA 6.89-7.13, 3 of 10 pairs"; `143.2 = 26.46 + 6.34 - 1.45` style decompositions; `175.14 = 142.34 + 27.91` table | decomposition-vs-ref | Log missing (`ref-oracle.log`, `ref-calls.jsonl`, `ab-cpu-null.py`), or the numbers are not in the named artefact (`oracle-null-c/run.log` shows 12 arms and no 186.6 / FMA line), or the two rows do not add to the wall (142.34 + 27.91 = 170.25 against a 175.14 wall; the capture prints `unclassified_ms` 6.344 as a *reconciliation* residual, not a probe-cost row). |
| F8 | split pair `176.7 us`, `353.4 us` for two, `-4.8 ms/token`, `152.75 projected`; `409.6 us` standalone `RockchipMatmul`; `47.7 us` used for the same value in ref-kernels | decomposition-inmodel, k-split-gate, gap-causes, target-provenance, decomposition-vs-ref, ref-kernels | **No artefact in the tree contains 176.7, 353.4, 409.6 or 47.7 for this shape.** The shipped row is 403.4 (census). Every statement that the split "wins" and every 152.75 projection rests on this one unartefacted number. |
| F15 | rejected-lever one-liners (950.5 / 405.7 us, 255.7 vs 171.2 ms, 1.66 vs 1.59 ms, 640-782 / 489 ms), ablation "full us" table, `-O2/-O3` table, prefetch/cold-weight/eviction tables, word-load 41.33/74.13, exports 8.8 of 16.15, 1.0421 ABBA, 150.3 → 0.61 us, 1,858 ms without `thread_split`, 603 → 355 | gap-causes, decomposition-vs-ref, delta-rows, ref-kernels, README | The scripts and some `.so`/`.c` fixtures exist; **no captured output**. Several are labelled as session output, several are not. |
| F25 | census "850 calls"; per-call ours column read from `steady-census-plain.log`; distribution block (850 calls, 172.27 ms); `ref-export` / `our-export` trees; two ABBA blocks | ref-kernels | `steady-census-plain.log` is absent; the current census log records **794** calls, so the 850-call table is a different tree state; `ref-export`/`our-export` do not exist under `docs/rknpu/results/`. |
| F26 | `device-row/align_submit.py` and its table, the root-trace clock row (40 submits, 63 samples), K-split `129ea1d67ba5ba6d` / 379552 | ref-kernels | None of the three has a file. |

## Cross-document disagreements (same artefact, different values)

| id | artefact / field | doc A | doc B | which matches the file |
| --- | --- | --- | --- | --- |
| F4b | `ref-profile` GDN scan ms/token | 4.164 (decode-rea, delta-rows, decomposition-vs-ref) | 4.127 quoted as `ref-phase2` (decode-rea §1) | 4.164 in `ref-profile`, 4.127 in `ref-phase2` — both correct, but `ref-profile-repro` is 4.146 |
| F5 | `decode-kernels-split3` / `chained` / `qkv` attribution | delta-rows uses their class rows as readings | neither doc mentions `attribution_ok: false` in all three files | `attribution_ok` is **false** in split3, chained, qkv, fallback; delta-rows uses split3's attention and scan rows to make a comparison |
| F7 | per-submit cost of `2560x4096` | 402 vs 354, 26.1/29.6 GB/s, 411.8/347.9 (delta-rows §1) | 586 us `qz_row` in-model, 352.9 us theirs (decode-rea §2/§1) | neither is in a capture; census says 403.4 and 351.6 |
| F11 | reference per-shape us/call | 1521.0 / 1023.0 / 346.0 / 365.6 / 1967.8 / 849.2 / 100.1 (decomposition-inmodel, gap-causes) | 1,521.0 / 1,023.0 / 346.0 / 365.6 / **1,963.8** / **846.8** / **99.9** (reproduce-153) | the `ref-profile-repro` profile: 1521.0 / 1023.0 / 346.0 / 365.6 / 1967.8 / 849.2 / 100.1 |
| F24 | parity hash `895365e27ed4255b` | README and `prefill-parallel-quantise.md` call it a must-pass identical hash | `threadsplit/gate-check.log` records it as the **all-zero** output (`GATE INVALID`) | the log |
| F27 | attention arm us/call | 1365.3 / 1181.5 / 1124.0 / 293.2 (ref-kernels) | 1357.0 / 1174.6 / 1120.7 (attn-port §2, 512 keys) | neither has an artefact; FINDINGS §2 is the authoritative prose |
| F18 | `12352x2560` reference row | 1129.42 / 24.553 / 1023.0 us (all docs) | 1139.76 ms / 24.777 / 1024.0 us (decode-rea table line 64) | 1129.4227 / 24.5527 / 1023.0 |

## Smaller corrections (single-value, no conclusion turns on them)

| id | where | what |
| --- | --- | --- |
| F1 | gap-causes §What landed | `steady-nofuse4` "cooled 51.8 C start": the report's first settle sample is **61.923 C** (samples 61.0-62.8 before the trials). |
| F2 | decomposition-inmodel, delta-rows, decode-rea | 141.565 (file 141.5650); 112 us/call (file 112.25); README 106.79 tok/s (128000/1198.87 = 106.77); "npu 144.8" not on the cited `attnpool-3plus3.log:47`. |
| F6 | reproduce-153 §The command | `run.sh` is described as "copied verbatim from `ref-warmed-4b/receipt.json`"; the flags match, but that receipt is `--warmups 1 --runs 3 --tokens 64` with `median_decode_tps` 6.1977, not the 2+5 / 8-token runner the section documents. The doc does not say the protocol differs from the receipt. |
| F9 | target-provenance, gap-causes, abba, README | The retime artefact is cited by a bare directory name (`candidate-retime-20261117-qwen35-4b/receipt.json`). It exists only at `~/oNPU/analysis/release-20261115/r2-lfm-20261116/…`. `repro-paths-a.md` gives the full path; the five decode docs do not. |
| F10 | target-provenance §What does not reproduce | "6.0152-5.9992 (166.2-166.7 ms/token) at 69-83 C": `ref-7step/benchmark.json` measured trials are 6.0182 / 6.0175 / 5.9944 / 5.9535 / 6.0152 — the low end is 5.9535 (168.0 ms), not 5.9992; there is no temperature field. |
| F12 | delta-rows, abba-same-session, decomposition-vs-ref | Temperature ranges and "refused at 5.8-8.9 GB/s" are quoted to a precision the artefacts do not carry (`ab-fp16.log` refuses at 5.6-5.9 GB/s; `ab-our-1` samples are 73.0 / 74.8 / 75.8 → 74.8 / 75.8 / 77.6, not "73.0 -> 77.6"). |
| F13 | decomposition-inmodel, target-provenance, reproduce-153 | The reference's 7-step protocol is labelled "2 warm-ups + 5 trials, 46 replayed decode steps" / "8 tokens" but never "128 prompt, 8 generated tokens". More materially, the 153.451 median is taken over 5 trials of which one has a **26,985.8 ms TTFT** (others 1194.1-1196.6 ms); the decode rows still count it, and the doc quotes "TTFT 1,196 ms" without noting the spread. |
| F14 | delta-rows | "capture-to-capture spread ~2.8 ms" (spread is **3.19** across fast3 176.38, split3 173.19, chained 174.34); attention "2.465 -> 0.898" is quoted against a 2.8 ms spread that does not contain it; `E_2_16_32_4 x2 (48 calls, 3.456 ms)` is two 24-call rows in the file, not a merged row; `r_16_32_4` "38.3 us in the capture" is the class mean 1.808/48. |
| F16 | k-split-gate §2 | Five bisect arms and all three "ruled out by measurement" items have no log. The doc states this for the bisect; it does not for the three exclusions. |
| F17 | k-split-gate §2; delta-rows §7 vs ref-kernels §word-load | "construction indices 1,5,…,125" has no artefact. Separately, delta-rows §7 asserts every captured decode source contains `rk_pack_load4`, while ref-kernels §word-load records **0 sites in the current in-model source**. |
| F20 | target-provenance | "1,624 = 203 x 8" is a derivation; `steady-7step` records only `decode_per_token: 203.0`, no submit total. |
| F22 | decode-rea §1 | "`ref-kernels` is the same configuration (identical `placement` …)": the shared `placement` differs in source and binary hashes for all 11 `cpu_preparation_programs`; only the aggregate call counters are identical. |
| F23 | README | Prefill "replicated at 1,193.30" has no artefact; `par-quant` gives 1198.87 / 1200.56 / 1197.96 and `par-quant2.log` repeats 1198.87. |
| F24d | README | "decode 6.35 tok/s certified (158.021)": 1000/158.0208 = **6.3283**. 6.35 is `steady-7step`'s 6.3471 rounded. |
| F26b | ref-kernels | `steady-split/report.json` has `"valid": false`; the section quotes the number and the band problem but not the validity flag. |

## Docs that are fully traceable

None. Every one of the eleven files carries at least one claim that cannot be resolved against an
artefact in the tree, and six carry a claim that is contradicted by the file its cite names.

Closest to traceable, in order (every *headline* number resolves; the listed residue is secondary):

1. `abba-same-session.md` — all four arms, both ratios and the 7-step / 64-token comparisons resolve.
   Residue: temperature ranges (F12), bare retime path (F9).
2. `reproduce-153.md` — the command, the median, the five trials, 1,421 submits, clocks resolve.
   Residue: three per-shape rows (F11), the receipt's protocol difference (F6), 409.6 (F8).
3. `target-provenance.md` — the six protocols and their medians resolve. Residue: retime temperature
   range (F10), 1,624 (F20), 352.3 (F4).
4. `k-split-gate.md` — control and `{1}` gates, the probe payload diff and the receipt all resolve.
   Residue: unartefacted bisect arms and exclusions (F16), 176.7 (F8).
5. `gap-causes.md` — the two headline numbers, the totals and the gate/probe strings resolve.
   Residue: the 51.8 C start (F1), the row arithmetic (F3/F4), the rejected-lever table (F15).
6. `decomposition-inmodel.md` — the protocol labels, the two walls, the two residuals and the census
   resolve. Residue: 352.3 (F4), the row arithmetic (F3), 176.7 (F8).

Worst to best is the reverse of that list, with `decomposition-vs-ref.md`, `decode-rea.md` and
`ref-kernels/FINDINGS.md` last: their headline rows survive only because the docs themselves
label most of the rest withdrawn or unmeasured.
