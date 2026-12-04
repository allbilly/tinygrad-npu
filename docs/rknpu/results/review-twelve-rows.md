# Adversarial review: the twelve-row table and the DSOCR per-layer claims

Read-only review of two documents against the raw artefacts on disk:

* `docs/rknpu/results/pinned-12-regression.md`
* `docs/rknpu/results/deepseekocr-prefill-layers.md`

Every number in this report was recomputed from the artefacts named beside it. Where an
artefact could not settle a claim, that is stated rather than inferred.

Verdict in one line: **the authoritative twelve-row table reproduces exactly; the defects are all in the
prose around it and in two other sections of the same file, plus one wrong bracket reading in the
DSOCR layer document.**

---

## Check 1 — the twelve-row table against `confirm2-<model>/report.json`

**PASS.** `.venv/bin/python extra/rockchip/pinned_table.py --fresh --prefix confirm2` reproduces the doc
table (lines 177-190) cell for cell. Independently recomputed from each `report.json`
(`statistics.median(ttft_ms)`, `statistics.median(decode_tokens_per_second)`,
`100*(max/min-1)` of `ttft_ms`), against the `REF` constants in `extra/rockchip/pinned_table.py`:

| model | prefill | vs RKLLM | vs oNPU | decode | vs RKLLM | vs oNPU | trials | band | spread | cool_to |
| --- | --: | --: | --: | --: | --: | --: | --: | --- | --: | --: |
| qwen35-4b | 1195.57 | -42.21 % | -5.35 % | 6.7333 | +8.25 % | +3.91 % | 3 | 69.3-78.5 | 0.121 % | 78 |
| qwen35-08b | 332.49 | -43.43 % | -22.31 % | 31.4295 | +16.19 % | +1.58 % | 3 | 75.8-78.5 | 0.060 % | 78 |
| qwen35-2b | 454.58 | -41.49 % | -16.57 % | 14.7826 | +8.78 % | +2.73 % | 3 | 75.8-78.5 | 0.240 % | 78 |
| qwen25-15b | 295.58 | -21.87 % | -16.96 % | 18.0967 | +8.43 % | +3.88 % | 3 | 73.9-76.7 | 0.382 % | 78 |
| gemma2-2b | 453.57 | -24.20 % | -16.50 % | 11.1402 | +7.43 % | +4.31 % | 3 | 72.1-74.8 | 0.212 % | **76** |
| phi3-38b | 650.04 | -36.10 % | -13.15 % | 7.7515 | +4.05 % | +0.93 % | 3 | 70.2-79.5 | 0.242 % | 78 |
| qwen3-vl-2b | 300.97 | -21.54 % | -16.83 % | 16.5175 | +10.26 % | +2.72 % | 3 | 75.8-77.6 | 0.466 % | 78 |
| qwen3-06b | 159.22 | -20.03 % | -13.86 % | 40.8542 | +24.14 % | +0.92 % | 3 | 73.9-75.8 | 0.346 % | 78 |
| qwen2-05b | 117.41 | -19.53 % | -17.10 % | 49.2696 | +18.49 % | +1.00 % | 3 | 73.0-73.9 | 0.085 % | 78 |
| tinyllama | 205.55 | -15.73 % | -12.60 % | 27.2143 | +11.40 % | +0.64 % | 3 | 73.9-75.8 | 0.439 % | 78 |
| gemma4-e2b | 437.11 | -21.33 % | -8.76 % | 11.6197 | +2.20 % | +2.20 % | 3 | 74.8-78.5 | 0.188 % | 78 |
| deepseekocr-3b | 540.87 | -22.87 % | -12.43 % | 38.9167 | +23.15 % | +4.50 % | 3 | 67.5-81.3 | 0.057 % | 78 |

Sub-checks:

* **Medians, percentages, spreads** — all twelve match the doc after rounding. The one rounding edge is
  `qwen3-vl-2b` spread: recomputed 0.466 %, doc says 0.5 % — that is round-half-up, not an error.
* **Trials** — every row is `trials_completed: 3`, `ttft_ms` length 3, `complete: true`, `problems: []`.
* **`cool_to_c`** — `78.0` on eleven rows and `76.0` on `gemma2-2b`, which is what the doc says (line 197).
* **Every row ahead on both axes** — true on the raw values (all four deltas negative prefill / positive
  decode, none equal). `pinned_table.py` itself prints `ahead of RKLLM on both 12/12   ahead of oNPU on both 12/12`.
* **"parity" rows under 1.5 %** — the four the doc names are tinyllama +0.64 %, phi3-38b +0.93 %,
  qwen3-06b +0.92 %, qwen2-05b +1.00 %. All under 1.5 %. The doc's `+0.6 / +0.9 / +0.9 / +1.0` is right.
* **Frequency-check claim (line 193), "Every row's spread is at or below 0.5 %"** — true on the raw
  values (max 0.466 %).

Protocol drift inside the sweep, not a table error but not stated anywhere:

* every `bench_replay_c.py` row ran `--gen 63`; `deepseekocr-3b` ran `docs/rknpu/results/dsocr-npu/bench_dsocr_npu.py --gen 64`.
  The doc's line 173 says the whole table is one protocol `--gen 63`. See finding M4.
* the DSOCR row's `kind` is `npu-baseline-timing`, the others are `quick-check`.

---

## Check 2 — same-table collisions with other statements in the same file

**FAIL (four collisions, one of them changes a conclusion).** The file holds two different twelve-row
sweeps: the earlier `regress` prefix (lines 8-32) and the authoritative `confirm2` prefix (lines 169-195).
Several statements in the first half use "the sweep / this table" language that now reads as if it
described the authoritative table. All numbers below were recomputed from the artefacts.

### C1 — deepseekocr-3b prefill: 542.0 (line 21) vs 540.9 (line 190)  — measured value is 540.87

| side | value | artefact | recomputed |
| --- | --: | --- | --: |
| line 21 | 542.0 | `dsocr-band/report.json` (gen 8) | median 541.67 |
| line 190 | 540.9 | `confirm2-deepseekocr-3b/report.json` | median 540.87 |

Both artefacts exist and both medians are correct for their own run (`541.67` and `540.87`). The collision is
that the doc calls line 36 "the number to certify this row on is **542 ms**" while the section it introduces as
"the authoritative table" carries 540.9, and the doc never says which supersedes which. Two rows of the same
file therefore certify the same quantity at two values. Severity: **high** — the row's certified prefill
is whichever of 541.67 / 540.87 a reader happens to quote, and the 0.8 ms is larger than the spread
either run has.

### C2 — deepseekocr-3b decode: 38.58 / 38.78 (line 21) — **base cell cannot be re-derived**

Line 21 reports `base decode 38.58`, `decode 38.78`, `delta +0.5 %`. The two DSOCR sweep artefacts on
disk give:

| artefact | decode trials | median |
| --- | --- | --: |
| `regress-deepseekocr-3b/report.json` | 37.027 / 35.416 / 34.230 | **35.416** |
| `confirm2-deepseekocr-3b/report.json` | 38.877 / 38.917 / 38.971 | **38.9167** |

`38.78` is the **median of `dsocr-band`, a `--gen 8` run** (35.782 / 38.785 / 38.894, median 38.785),
i.e. a different protocol from both sweep rows. `38.58` matches no artefact median: it is not
`regress` (35.42), not `confirm2` (38.92), not `dsocr-band` (38.79). Severity: **high** — line 21 is a
measured-looking row whose base cell has no named artefact, and whose "new" cell comes from a gen-8 run
while the arguably-correct sweep value is 38.92 (which the later section quotes correctly at line 42/190).

The doc itself is aware of the distinction at line 42-43 ("that is the number to quote, not the gen-8
figure the 3+3 carried") — but line 21 still reports the gen-8 figure as the sweep's decode.

### C3 — gemma4-e2b device time: 236.2 (lines 29, 219) vs 230.4-230.7 in the confirm2 artefact

Line 29: "**236.2 ms device here against 237.8 in the certified run**". 236.2 is the median
`prefill_npu_ms` of the **`regress-gemma4-e2b`** row (243.8 / 231.6 / 236.2). The confirm2 sweep row
that the same file calls the authoritative one reads **230.4 / 230.5 / 230.7** in
`confirm2-gemma4-e2b/report.json` — 5.7-5.9 ms faster device time, not equal. So the sentence "the
difference is host, not device" is true of the `regress` row it was written for and **false of the
authoritative row**: against confirm2 the certified 426.39 is 10.7 ms of TTFT, of which about 7.1 ms is
device and about 3.6 ms host. Severity: **medium** — the attributed cause ("the whole 16.3 ms is host")
is wrong for the row the section now points at.

### C4 — qwen35-4b: 1200.32 / 6.749 (lines 63, 122, 124, 224) vs 1195.6 / 6.73, +3.9 %, -5.3 % (lines 179, 210)

| side | prefill | decode | artefact |
| --- | --: | --: | --- |
| line 122/224 | 1200.32 ms | 6.749 tok/s | `regress-qwen35-4b/report.json` (1200.32 / 1200.01 / 1200.99; 6.749 / 6.745 / 6.754) |
| line 179 | 1195.6 ms | 6.73 tok/s | `confirm2-qwen35-4b/report.json` (1196.66 / 1195.21 / 1195.57; 6.7325 / 6.7333 / 6.7449) |

Line 224 says "Qwen3.5-4B is the twelfth: 1200.3 ms / 6.75 tok/s, ahead of both engines on both metrics",
directly under the table whose row is 1195.6 / 6.73. Also line 125-126 quotes "ahead of both published
engines" using 1263.09 (oNPU) with no percentage; the table's -5.3 % is the same comparison at the
authoritative value. Severity: **medium** — the doc states the quantity twice with different values and
does not say one is superseded.

### C5 — gemma2-2b "16.4 % ahead of the 543.2 cell" (line 200) is **16.5 %**

`100*(453.57/543.21 - 1) = -16.502 %`. 16.4 is what the `regress` row gives
(`100*(446.65/543.21-1) = -17.8 %` — not 16.4 either). No artefact gives 16.4 %. Severity: **low**
(a 0.1-point cosmetic error), but it is an arithmetic figure that does not match its two stated inputs.

### C6 — "no margin in this table sits inside its own run noise" (line 193) contradicts the DSOCR row

`deepseekocr-3b` spread is 0.057 % (0.31 ms) on `ttft_ms`, and that is what line 193 claims to mean. But
the same document, at lines 36-43 and in `deepseekocr-prefill-layers.md:632`, establishes that the DSOCR
row's own **protocol** spread is 35.5 ms, and its margin against the reference (7.7 ms) is inside it.
Line 193 generalises a trial-spread statement to "no margin … sits inside its own run noise", which
is false for the one row where a second, larger noise term is documented. Severity: **medium** —
misleading; the claim is true only of the three-trial TTFT spread, not of the margin.

---

## Check 3 — `deepseekocr-prefill-layers.md`: (a) interval 0 fix, (b) reference interval 0

### (a) PASS — the probe no longer passes a lazy input

`docs/rknpu/results/dsocr-layers-refprompt.json`:

* `intervals_ms[0]` = **1.933723** — doc line 688/703 says **1.93**. Match.
* `spread_ms[0]` = **0.35962** — doc says **0.36**. Match.
* `temperature_c` = `[75.769, 78.538, 80.384, 81.307, 82.23]` — doc line 718 says "75.8 → 82.2 °C". Match.
* `ids_sha256_16` = **afc4bf647d4ab5f3** — doc line 698 says `afc4bf647d4ab5f3`. Match.
* `trials: 5`, `affinity: [4,5,6,7]` — doc line 718 says "5 trials". Match.

The mechanism is present in `extra/rockchip/dsocr_prefill_layers.py:79`:
`ids = Tensor(ids_list, dtype="int32").reshape(1, 128).contiguous().realize()`, with the comment at
lines 75-78 recording the lazy form as the cause. So the stated cause — lazy input re-realized every
forward — is implemented as described.

Caveat on the "14.11 → 1.93" fall: **14.11 cannot be re-derived from any artefact.** Line 688 says
"instead of 14.11"; the earlier table (line 31) and the later one (line 271) both say 14.38 and 14.21.
See finding L3.

### (b) PASS — reference interval 0 reproduces at 6.8937 ms

Recomputed from `docs/rknpu/results/ref-dsocr-prefill/calls-npu.jsonl.36811` (6,666 calls), splitting
into clusters at end-to-next-start gaps > 2 ms: **387 clusters**. The cluster with **405 calls** is
cluster index **386**, calls **6261-6665**, span **557.02 ms**, call-sum **492.21 ms**.

* first call in cluster: index 6261, `CPU:E_toks`, `t0 = 11746903009044`
* first `CPU:r_toks_320_4_10_32_4`: index **6278**, `t0 = 11746909902786`
* **interval 0 = (11746909902786 − 11746903009044) ns = 6,893,742 ns = 6.8937 ms**

Doc line 703 says **6.89**. Match.

The 12 marker-to-marker intervals recompute to `24.85, 37.29, 37.94, 37.93, 38.18, 37.85, 38.08,
38.09, 37.97, 37.92, 38.23` ms and last-marker-to-cluster-end to `145.79` ms — every cell of the
doc's reference column (lines 704-715). 6.89 + 550.13 = **557.02**, the cluster span. Match.

**Count and identity of the marker:**

* It occurs **exactly 12 times** in cluster 386 — doc line 266 and 694 correct. (132 times in the
  whole ledger, i.e. 11 warmup/compile occurrences plus the 12.) One correction to my own first
  attempt: an initial range check off by one reported 0, which was my error, not the doc's.
* **Identity as `q@k^T` is not verifiable from this checkout.** I searched `~/tinygrad`,
  `~/oNPU` and `~/ref-probe` for a literal `r_toks_320_4_10_32_4` and found none: the label is built at
  runtime as `f'{call.device}:{call.body.src[0].arg.function_name}'`
  (`~/tinygrad/tinygrad/llm/kernels/rockchip_replay.py:196`) from `to_function_name`
  (`helpers.py:157`), so `r_toks_320_4_10_32_4` is a sanitised kernel name whose source I cannot
  locate. The doc's `10 heads x 32 x 320` reading is consistent with the digits, and `attn_native.py`
  in this tree does name its phases `qk / sm / pv`, but the specific kernel is not in any file I can
  read. The **1.26 ms** figure does compute as the call's own `ns` (1,271,649 ns = 1.2716 ms). I
  record the identity as **stated but not re-derived**, not as verified.

---

## Check 4 — the DSOCR certification arithmetic

**FAIL (two of three figures wrong).**

### "12.2 % ahead of the published 617.63 cell" (line 40) — recomputes to **12.43 %**

`100*(540.87/617.63 - 1) = -12.43 %`. Using the doc's own 542.0 gives `-12.25 %`; using 541.67 gives
`-12.30 %`. **12.2 is below every one of those**, including the 542 it names. The exact value is **12.43 %**
on the confirm2 median. Separately, the task brief's "12.12.3 %" does not appear anywhere in the file
(`grep -rn "12\.12\.3" docs/ extra/` is empty) — that string was not found in this checkout.

### "7.7 ms margin" (line 39) — recomputes to **8.8 ms** (and 8.0 on the doc's own 542)

`549.67 − 540.87 = 8.80 ms`. `549.67 − 541.67 = 8.00 ms`. **7.7 is neither.** The line-42 variant
"7.7 ms (1.4 %)" recomputes to 1.45 % on 8.0/549.67 or 1.60 % on 540.87. Severity: **medium** — the
verdict ("on par") does not change, but the number that supports it is wrong by 14 %.

### "35.5 ms trial spread (576.8 / 541.3 / 541.7)" — **PASS**

`576.8 − 541.29 = 35.51 ms`; `100*(576.8/541.29-1) = 6.56 %`. `dsocr-band/report.json` has exactly
`[576.8, 541.29, 541.67]`. The 35.5 figure is right, and 8.8 ms is inside it, so the conclusion holds.

Side note on the same bracket: the 6.56 % spread of `dsocr-band` **exceeds the project's own 5 %
invalid-pair threshold** stated in `AGENTS.md` ("A single-arm spread above ~20 % invalidates the pair" is
for A/B runs; the 3+3 protocol instead requires a stable median). The doc uses the spread as a *floor on
resolvable margin*, which is a legitimate use, but it also quotes this run's median 541.67 as "542 ms"
certification. That is internally consistent only if the spread is treated as noise rather than as
disqualification — worth one explicit sentence. Severity: **low**.

---

## Check 5 — the five defect classes

### D1 — a quantity stated twice with different values

| # | quantity | value A (line) | value B (line) | settles it |
| ---: | --- | --- | --- | --- |
| C1 | DSOCR prefill to certify | 542.0 (`pinned-12-regression.md:21,36`) | 540.9 (`:190`) | two artefacts, `dsocr-band` 541.67 and `confirm2` 540.87 — the doc must pick one |
| C4 | qwen35-4b prefill / decode | 1200.32 / 6.749 (`:63,122,124`) | 1195.6 / 6.73 (`:179`) | `regress-qwen35-4b` vs `confirm2-qwen35-4b` |
| L3 | DSOCR ours interval 0 | 14.11 (`deepseekocr-prefill-layers.md:688`) | 14.38 (`:271`), 14.21 (`:31`) | 14.38 is the five-trial median (line 271/267); 14.21 is the three-trial table (line 31); 14.11 appears once and has no artefact |
| L4 | DSOCR total ours | 605.3 (`deepseekocr-prefill-layers.md:44,73,434,587,605,639`) | 607.5 (`:275`); 543.3 (`:716`) | 605.31 reproduces as `sum(intervals)` of the synthetic-prompt 3-trial table; 607.5 is the 5-trial synthetic sum (line 267 says "5 trials"); 543.3 is the ref-prompt run. Three totals, one label "ours" |

### D2 — a number with no named artefact

| # | claim | tried | result |
| ---: | --- | --- | --- |
| C2 | `38.58` DSOCR base decode (`pinned-12-regression.md:21`) | compared to all three DSOCR reports | no artefact. Closest are 38.785 (`dsocr-band`, gen 8) and 35.416 (`regress`) |
| L3 | `14.11` ours interval 0 (`deepseekocr-prefill-layers.md:688`) | all DSOCR JSONs | no artefact; 14.38 and 14.21 exist |
| C3 | `236.2` device "here" if read against confirm2 | `confirm2-gemma4-e2b` | 230.4-230.7. 236.2 is real but belongs to `regress-gemma4-e2b` |
| L5 | `607.5` ours total (`deepseekocr-prefill-layers.md:275`) | sum of `dsocr-layers-refprompt.json` | 543.27, not 607.5. 607.5 is presumably the 5-trial synthetic sum, not written to a JSON in this tree |

### D3 — stale / superseded markers left next to the old value

| # | location | text | state |
| ---: | --- | --- | --- |
| S1 | `deepseekocr-prefill-layers.md:250` | "one trial (the 1+1 protocol, superseded)" | correct usage — the superseded protocol is named *as* superseded and its result is not reused |
| S2 | `deepseekocr-prefill-layers.md:265` | "The reference's warm prefill is cluster 54 of the timestamped ledger: **404 calls, 578 ms span, 489.5 ms of call sums**" — the correct cluster is **386**, 405 calls, 557.02 ms, 492.21 ms (line 695) | **stale, and it contradicts line 695 of the same file**. "cluster 54" is 0.03 ms in the >2 ms split. Not labelled superseded |
| S3 | `pinned-12-regression.md:8-32` | the `regress`-prefix table | not labelled as a superseded artefact, although lines 169-195 introduce a "This is the authoritative table" |
| S4 | `deepseekocr-prefill-layers.md:639` | "The 605.3 ms this row carries in the twelve-row table was measured at 84-85 C" | the twelve-row table now carries **540.9 at 68-81 C**. Stale pointer to a value the table no longer holds |
| S5 | `deepseekocr-prefill-layers.md:295,396` | "That corrects something this file said earlier", "This corrects the earlier '3x per-core' statement" | these read as retraction footnotes in the body, which the repo rules forbid ("Delete the obsolete number … do not leave retraction footnotes"). The old "3x" and "90 % of ceiling" are still on the page and a reader can pick them up. Severity: **low** (rules violation, not a wrong number) |

### D4 — a projection or protocol caveat not labelled as such

| # | location | issue | severity |
| ---: | --- | --- | --- |
| P1 | `pinned-12-regression.md:173` | "every cell shares … `--gen 63`" — DSOCR ran `--gen 64` | medium |
| P2 | `deepseekocr-prefill-layers.md:692-719` | the reference column is **one measured trial** (`run10.log` 565.27 ms) while the doc's table header and the "gap" column read like paired medians. Line 719 does disclose it — labelled, OK | — |
| P3 | `pinned-12-regression.md:204-208` | the qwen35-4b "before, no ceiling" row 1212.9/1251.7/1402.4 is quoted as the justification, but no artefact name is given. It matches none of `regress-qwen35-4b` (1200.32/1200.01/1200.99) | low |
| P4 | `deepseekocr-prefill-layers.md:25-27` | `dsocr_prefill_layers.py` defaults to **5 trials** (`trials = int(args[0]) if args else 5`), but line 26-27 says "median of 3" for the table whose values (14.21, 8.26, …) are quoted. The ref-prompt JSON is `trials: 5`. The two tables are labelled with different trial counts but neither states the argv | low |

### D5 — arithmetic that implies something impossible or does not match its inputs

| # | location | stated | recomputed | verdict |
| ---: | --- | --: | --: | --- |
| A1 | `pinned-12-regression.md:40` | 12.2 % ahead of 617.63 | **12.43 %** (540.87) / 12.30 % (541.67) / 12.25 % (542.0) | wrong under every input |
| A2 | `pinned-12-regression.md:39,632` | 7.7 ms margin | **8.80 ms** (540.87) / 8.00 ms (541.67) | wrong |
| A3 | `pinned-12-regression.md:200` | 16.4 % ahead of 543.2 | **16.50 %** | wrong by 0.1 |
| A4 | `deepseekocr-prefill-layers.md:75` | "7.3 % behind the reference's best and 2.0 % ahead of its published cell" (605.3 vs 564.2 / 617.6) | `100*(605.3/564.2-1) = +7.29 %` **slower**, and `100*(605.3/617.6-1) = −1.99 %` **behind** | **sign inverted**: 2.0 % "ahead" is really 2.0 % behind; "7.3 % behind" is right in meaning but written without a sign |
| A5 | `pinned-12-regression.md:42` | "38.92 tok/s … (+4.5 % on 37.24, band 68-81 C)" | 38.9167 → **+4.50 %**; band from start 67.5/end 81.3 | right; band label `68-81` is rounded and hides a 3.3 °C overshoot above the 78 ceiling (finding L2) |
| A6 | `pinned-12-regression.md:190` band `68-81C` for DSOCR | — | the `--cool-to 78` control was **violated**: 81.3 / 80.4 / 80.4 °C ends, above any other row. Yet this row is the fastest DSOCR artefact (540.87 vs. 542 at 73-78 in `dsocr-band`), i.e. the ceiling that "made the table clean" did not hold here | not an arithmetic error; recorded as a protocol caveat |
| A7 | `pinned-12-regression.md:122` | "265 prefill submits, 193 decode submits/token, prefill device 428.6 ms" | `regress-qwen35-4b` `npu_submits` = 265 / 193.0 / 428.6 | PASS, reproduces |
| A8 | `pinned-12-regression.md:124` | "load 78.1 s, whole row 174.5 s" | `regress-qwen35-4b`: `load_seconds` 78.65, `total_seconds` 185.1 | **wrong**: 78.1 ≠ 78.65 and 174.5 ≠ 185.1 |

---

## Findings, ordered by severity

### High

1. **`pinned-12-regression.md:21` — DSOCR decode cell `38.58 → 38.78 (+0.5 %)` has no artefact.**
   Base 38.58 matches no report (regress 35.42, confirm2 38.92, dsocr-band 38.79); the "new" cell 38.78 is
   the `--gen 8` median of `dsocr-band`, a different protocol from the sweep the row belongs to.
2. **`pinned-12-regression.md:21,36` vs `:190` — the DSOCR prefill is certified at 542.0 and also
   tabled at 540.9**, with no statement of which supersedes. Both medians are correct for their own
   artefacts. The document must carry one number per quantity (repo rule: "One number per quantity").
3. **`deepseekocr-prefill-layers.md:75` — sign inversion.** "2.0 % ahead of its published cell" is
   `605.3 / 617.6 = 0.980`, i.e. **2.0 % behind**. The same sentence's "7.3 % behind the reference's best"
   is correct. A reader taking "ahead" at face value gets the row's ranking backwards against the very
   cell the project uses as the comparison.
4. **`deepseekocr-prefill-layers.md:265` vs `:695` — the reference's warm-prefill cluster is stated as
   "cluster 54, 404 calls, 578 ms span, 489.5 ms of call sums" in one place and "cluster 386, 405 calls,
   557.0 ms span" in the other.** Recomputed: cluster 54 is a single 0.03 ms call; the 405-call cluster is
   386 with 557.02 ms span and 492.21 ms call sums. The stale figures sit in the section that draws the
   "L0 was behind" conclusion, and are not labelled superseded.

### Medium

5. **`pinned-12-regression.md:29` — "236.2 ms device here against 237.8 … the whole 16.3 ms is host"
   is measured on `regress-gemma4-e2b`, not on the authoritative `confirm2` row.** confirm2's device time is
   230.4-230.7 ms, so against the certified 237.8 the authoritative row is about 7 ms device + 3.6 ms host,
   not 0 device + 16.3 host. The stated cause does not hold for the row the section is about.
6. **`pinned-12-regression.md:39-40` — the DSOCR margin (7.7 ms, should be 8.80) and the
   "12.2 % ahead" (should be 12.43 %).** Conclusion ("on par", inside the 35.5 ms spread) is unaffected;
   the supporting numbers are wrong.
7. **`pinned-12-regression.md:173` — the table is described as one `--gen 63` protocol; the DSOCR row
   ran `--gen 64`** (its `report.json` argv).
8. **`pinned-12-regression.md:124` — qwen35-4b "load 78.1 s, whole row 174.5 s"** against
   `regress-qwen35-4b/report.json` `load_seconds: 78.65`, `total_seconds: 185.1`.
9. **`pinned-12-regression.md:63,122,224` vs `:179` — qwen35-4b carries 1200.32 ms / 6.749 tok/s and
   1195.6 ms / 6.73 tok/s in the same file**, the second being the table the doc calls authoritative.
10. **`pinned-12-regression.md:193` — "no margin in this table sits inside its own run noise"** is a
    trial-spread statement that reads as a resolution claim. For DSOCR the same document's own 35.5 ms
    protocol spread swamps the row's 8.8 ms margin against the reference.
11. **`deepseekocr-prefill-layers.md:688` — "instead of 14.11"** appears once; the two tables in the same
    file say 14.38 and 14.21. 14.11 has no artefact.
12. **`deepseekocr-prefill-layers.md:275` — total "607.5 ours"** is not derivable from
    `dsocr-layers-refprompt.json` (sum 543.27) and is a third "ours" total in a file that also carries
    605.3 and 543.3.

### Low

13. **`pinned-12-regression.md:200` — "16.4 % ahead of 543.2"** recomputes to 16.50 %.
14. **`pinned-12-regression.md:190` — DSOCR band `68-81C`** is the only row whose measured trials end above
    the `--cool-to 78` ceiling it claims to share (81.3 / 80.4 / 80.4 °C). Not an error in the number, but the
    ceiling claim at line 173-174 is inaccurate for this row.
15. **`deepseekocr-prefill-layers.md:639` — points at "the twelve-row table" carrying 605.3 ms at 84-85 °C**;
    that table now carries 540.9 at 68-81 °C (and 541.67 in `dsocr-band`). The pointer is stale.
16. **`deepseekocr-prefill-layers.md:295,396` — retraction footnotes** ("corrects … said earlier") in the body.
    Repo rules forbid leaving the superseded claim on the page; the "3x per-core" figure is still quotable.
17. **`deepseekocr-prefill-layers.md:25-27` — "median of 3" for a probe whose default is 5 trials**, and
    neither DSOCR layer table names its argv.
18. **`pinned-12-regression.md:204-208` — the "before, no ceiling" trial triple 1212.9/1251.7/1402.4**
    has no artefact name; it is not `regress-qwen35-4b`.

---

## What I could not check

* **The marker is `q@k^T`.** No file in `~/tinygrad`, `~/oNPU`, `~/ref-probe` or this checkout contains
  the literal `r_toks_320_4_10_32_4`; the label is built at run time from a sanitised kernel name
  (`rockchip_replay.py:196`, `helpers.py:157`). The `10 × 32 × 320 → 1.27 ms` reading is plausible and its
  duration recomputes, but the identity itself is not re-derivable here.
* **`12.12.3 %`** does not occur in this checkout (`grep -rn "12\.12\.3" docs/ extra/` empty). The closest
  claim is line 40's "12.2 %", which recomputes to 12.43 %.
* **`607.5` and the 5-trial synthetic DSOCR layer run** are not in a JSON under `docs/rknpu/results/`;
  I could not find the artefact that produced 607.5.
