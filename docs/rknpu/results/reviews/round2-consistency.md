# Round 2 consistency sweep — all markdown under `docs/rknpu/**/*.md`

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Read-only audit. 84 files swept. `docs/rknpu/results/audit/**` and
`docs/rknpu/results/reviews/**` were scanned for the patterns but are **excluded from findings**:
they are prior audit reports that quote stale claims as *claims*, and editing a quote to match the
record would destroy the audit trail. Where an audit row is itself wrong about the record, that is
noted at the end under "audit files".

Canonical record used as authority:

| quantity | value | artefact |
| --- | --: | --- |
| certified decode | 158.021 ms/token | `steady-fused2/report.json` `median_decode_ms` 158.02084, trials 158.02/158.14/157.86, `problems []`, `valid true`, `submits 12789 = 203 x 63`, `submit_ms` 8926.3/8937.5/8918.6 → 141.688 |
| 7-step decode | 157.55 ms/token, 6.3471 tok/s | `steady-7step/report.json` (2+5, 8 generated) |
| reference | 153.451 ms/token, 6.5167 tok/s | `ref-profile-repro/report.json` `median_decode_tps` 6.516734996437895 |
| reference startup | `"k_split_layers": 0, "grouped_split_layers": 0` | `ref-profile-repro/report.json:975-976`, `run.log` |
| 64-token gated reference | 157.344 | `target-provenance.md:20` |
| ours at 64 tokens | 157.81 | `abba-same-session.md:14` |
| submit, 7-step pair | 141.231 vs 137.107 = **+4.124** | `decomposition-inmodel.md` |
| submit, certified pair | 141.688 = +4.58 (own number, not mixed in) | `steady-fused2` |
| `2560x4096` row | +4.90 (403.4 vs 352.3 us); other six −0.78 | `gap-causes.md:24` |
| K-split | NOT shipped; standalone 353.4 vs in-model 403.4; `{1}` INVALID, control OK; "input side" withdrawn | `k-split/gate-split1.log`, `k-split/gate-control.log`, `k-split/probe-payloaddiff.log` |
| 153.20 | 7-step-class figure; 1000/6.5233 = 153.30 | `target-provenance.md` |

Gate-log cross-check done this pass: `gate-control.log` also prints `K_SPLIT_LAYERS: {1}` in its
banner, so the arm names in the prose ("control = `K_SPLIT_4096=False`") refer to the flag, correctly.

---

## Summary by severity

| severity | files still contradicting the record | nature |
| --- | --: | --- |
| HIGH | 6 | live body asserts a superseded number or conclusion as current |
| MED | 8 | stale figure presented without suppression, or arithmetic that does not close |
| LOW | 9 | cosmetic, unit, or provenance-label defects |

The recurring round-2 defect is **banner scoping**: the banner is correct, but it is written as
"the values in this file are historical" while the body keeps one or more sentences that read as a
live verdict (a title, a "Headline:", a conclusion section, a summary table). A skimmer who reads
titles and TL;DRs bypasses the banner. Those are listed first for each file.

---

## HIGH

### `results/decode-sublimits.md` — 3 hits

The banner at `:3-4` states the 307-submit basis is historical. Everything a skimmer reads after
it says the opposite of the current conclusion.

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:1` | "Decode: where **307 submits** and 825 tasks per token come from, and **what merging them is worth**" | STALE | `gap-causes.md:38-42`: the merge landed, 259 → 203, −2.484 ms | Retitle to "…what merging them was worth"; 307 is not the shipped count |
| 2 | `:11-15` | "Headline: the 307 submits … so all 307 of them carry only **10.4 ms of fixed cost per token** … **Merging submits is therefore *not* the lever for decode.** The ~170-220 ms of host work outside the submit ioctl is, and the largest *identified* item there is a GDN-scan fast path" | STALE, and the conclusion is **inverted** | the merged configuration gained 2.484 ms and the remaining gap is submit-side (`2560x4096` +4.901 ms); `decomposition-inmodel.md:71-75` | The "merging is not the lever" verdict and the "GDN-scan is the lever" pointer are both refuted. Replace the headline with the current one, or cut the section |
| 3 | `:181` | "\| every Linear's per-core submits merged into one call \| **307** \| … \| already done: **259** submits carry 3 tasks in 1 ioctl \|" | STALE | shipped is 203 (`steady-fused2` 12,789/63) | 203 |
| 4 | `:79` | "### 1.4 Tasks: 48 single-core + **259** three-core = 825" | STALE (as shipped count) | 203-route: 48 + 155 = 203 | keep 259 only as a labelled pre-fusion row |
| 5 | `:96` | "\| 3-part submits \| **259** \| 3 \| 777 \|" | STALE (as shipped count) | `steady-fused2` 203/token | label the table "259-submit tree" |
| 6 | `:287` | "- **Submits after**: **283**; combined with B, **219**." | STALE | the change exists and ships at 203; 283 is a capture that predates `FUSE_QKV_GATE` (`shape-table-audit.md:178`) | state the landed count |

### `results/delta-rows.md` — 3 hits

Banner `:3-7` is correct and names +4.901 and "not a driver trace". The body below it re-asserts
both superseded quantities.

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:340` | "\| `ffn_down` 2560x4096 \| **+5.72** \| no — … 309 us per submit above the DMA floor **unattributed** \| **driver trace (root)** \|" | STALE — this is the file's own **Summary table**, the last thing read | `decomposition-inmodel.md`: +4.90, attributed to the row by paired submit scope; banner `:5-6` says the next action is *not* a driver trace | +4.901 / attributed / remove the driver-trace action. The summary currently contradicts the banner three lines of table away |
| 2 | `:109-113` | "Per submit the excess over the DMA floor is **309 us (402 vs 103)** … those 309 us per submit are unattributed — more than the reference's whole 245 us above its floor. Localising that needs a **driver trace, which needs root**." | STALE framing; also a **unit error** | `403.4 us` in-model is the current row time; 402 is the pre-fusion `fast3` reading. 403.4 − 103.0 = 300.4, not 309 | 300 us, labelled in-model, and drop the driver-trace conclusion |
| 3 | `:87`, `:92`, `:94` | "per submit **402 vs 354 us**"; "\| per submit, own share of the weight \| **411.8 us** \| 347.9 us \|"; "\| of which blocking ioctl \| **402.2 us** \| 352.9 us \|" | STALE | 403.4 in-model; 352.3 domain-pooled mean | 403.4 / 352.3 throughout, or label the whole table pre-fusion |
| 4 | `:58` | "\| device `ffn_down` 2560x4096 \| 39.68 \| 33.96 \| **+5.72** (pre-fusion; current **+4.901**) \| superseded …" | AMBIGUOUS — compliant row, but the bold delta is the stale one | `decomposition-inmodel.md:39` | bold the current value, not the superseded one |

### `results/ref-kernels/FINDINGS.md` — 4 hits

Banner `:3-6` is correct. Three body sites still price levers on `153.20` / `401.4` / `353.7`.

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:561-562` | "The reference does the same 96 at 347.9 us x 65 + 366.0 us x 31 = 33.96 ms/token; we do **96 x 401.4** = 38.54, so the row is **+4.58 ms**" | STALE | shipped row is 403.4 in-model; official delta is **+4.90** (`gap-causes.md:24`, `decomposition-inmodel.md:39`); +4.58 is the *certified pair's* submit gap, a different quantity | 403.4 and +4.901; do not use +4.58 for this row |
| 2 | `:451` | "\| vs **153.20** \| **+8.24 ms, 1.0538x** \|" (CLEAN certification, 161.435) | STALE | 153.451 (7-step) is the comparison value; both runs point the same way but the number is not the record | vs 153.451 |
| 3 | `:577` | "\| vs **153.20** \| **+6.10 ms, 1.0398x** \|" (CLEAN certification 2, 159.295) | STALE, and the whole certification is superseded | certified is 158.021 (`steady-fused2`) | vs 153.451, and mark the 159.295 certification pre-grouping |
| 4 | `:85` | "**153.5 ms/token**, i.e. the same performance as **the 153.2 target**" | STALE — calls 153.20 a target | `target-provenance.md:29`: 153.20 is not the target | "against the 153.451 7-step value" |
| 5 | `:440`, `:521`, `:538` | "against the reference's **353.7 us**"; "NPU busy 398.8, overhead 5.5, against the reference's **353.7**" | STALE | reference `2560x4096` is **352.3 us** domain-pooled (65 × 346.0 + 31 × 365.6); 353.7 is a single-domain ancestor of that mean | 352.3, and say "domain-pooled" |
| 6 | `:541`, `:553` | "## Device row attributed: **259 submits** at 543.9 us against 203 at 679.8" … "**1.4-2.1 ms**" | STALE | 259 → 203 is landed: `steady-nofuse2` 160.505 → `steady-fused2` 158.021, −2.484 ms; submit 142.831 → 141.688 | retitle "landed, 259 → 203, −2.484 ms" |

### `results/decode-gap.md` — 2 hits

Banner `:3-5` is correct. The closing plan and the section headings are not.

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:1030` | "This is the remaining ~20 ms and **the only path to 6.48 tok/s**." | STALE — `6.48 tok/s reference` framing plus an inverted next action | 6.5167 is the live reference rate; the +4.12 gap is submit-side, and the host bucket named here cannot carry 4.9 ms (`decomposition-inmodel.md:71-75`) | delete the "only path" claim; point to `decomposition-inmodel.md` |
| 2 | `:1026`, `:1028` | "## Next, in order" appears **twice**, followed by the 3-item plan (staging → borrow → elementwise) | STALE — a live ranked plan for a superseded superstructure; the duplicated heading is also a defect | current plan is K-split's gate (`k-split-gate.md` §4) | remove the duplicated heading and demote the list to "history" |
| 3 | `:142`, `:469`, `:473`, `:486`, `:546`, `:606`, `:631`, `:649`, `:665` | "4.94-5.07 tok/s", "**5.011 tok/s** (4.80/4.91/5.01)" | STALE — the file still carries the `4.57/5.07` family as its rate | 158.021 certified / 157.55 at 7-step | banner covers it, but the file needs a forward pointer on each rate table |

### `results/prefill-parallel-quantise.md` — 2 hits

No banner. This is `README.md:60`'s designated "**the current result**" and it carries the stale
decode row and the `6.48` reference.

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:36` | "\| decode \| **4.57-5.07 tok/s (varies run to run)** \| **6.48 tok/s** \| 6.22 tok/s \| **0.71-0.78x** \| **0.73-0.82x** \|" | STALE (both cells) | ours 6.35 tok/s certified (158.021); reference 6.5167 (153.451, and 6.3555/157.344 at 64 tokens) | 6.35 vs 6.52 (7-step) / 6.36 (64-token), with the ratio recomputed |
| 2 | `:35-36` | comparison table declares `AGENTS canonical values` and then uses non-canonical decode values | AMBIGUOUS — provenance claim is false | canonical table is `AGENTS.md` → 6.48 / 6.22 are the oNPU/RKLLM *published* rows, not ours-vs-ref at today's protocol | relabel the decode row with its protocol, or split it out of the "canonical values" table |

### `docs/rknpu/refuted-levers.md` — 2 hits

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:49` | "\| K-split at k=4096, shared scale \| **proven byte-equal, not yet wired** \| int32 plane sum equals the single tile exactly (max diff 0); the reference runs the same shape at **347.9 us against our 401.4**, so 96 calls x 48 us = **4.61 ms** (`mistake.md` M133) \|" | STALE under "Re-opened" — four separate defects | in-model gate **INVALID** at `{1}` (`k-split/gate-split1.log`); "byte-equal" holds at **kernel level only**; ours is **403.4** not 401.4; ref is **352.3** not 347.9; the price is **−4.8 ms** (353.4 vs 403.4), not 4.61 | "kernel-level byte-equal; in-model INVALID; 353.4 vs 403.4 = −4.8 ms projected" |
| 2 | `:40` | "K-split (the variant measured here) \| +53% \| … the shared-scale int32 variant, which is **byte-equal** (max int diff 0) and costed at **4.58 ms**" | STALE — unqualified "byte-equal" | "byte-equal" without "kernel level only" is the exact phrase the record forbids | add "kernel level only", and note the in-model gate is INVALID |
| 3 | `:68` | "2,532 ms / 3.22 tok/s \| 1,198.87 ms / **4.57-5.07 tok/s** \| pre-INT8, pre-replay" | STALE — the 4.57/5.07 family survives as a *replacement* value | 6.35 tok/s / 158.021 | 6.35 |

---

## MED

### `results/decomposition-vs-ref.md` — 2 hits

Header `:3-5` is correct and §5/§6 are properly redirected. §1-§4 still carry the withdrawn pair.

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:46` | "\| reference \| **153.20** \| 140 prompt tokens, ctx 512, 1+3 \| `ref-oracle.log` \|" | AMBIGUOUS — `153.20` in a Wall table with no protocol label tying it to 7-step | `target-provenance.md:29` | 153.451 (7-step) and 157.344 (64-token), one row each |
| 2 | `:105`, `:109`, `:112`, `:135` | "their harness wall, *different run* \| 153.20"; "sum 163.52 against the **153.20 oracle**, gap +10.32"; "not sampled from the same decode window as the **153.20 ms rate**"; "a different run from the **153.20 oracle**" | STALE as a comparison value; the *method* paragraph is valid | same | replace the comparison value with 153.451; the "do not subtract across runs" argument survives untouched |
| 3 | `:61`, `:130` | "ioctl wait (`submit_seconds`) \| **142.34**"; "device, ioctl wait \| **142.34** \| 137.11 \| **+5.23**" | STALE — `142.34` is the pre-fusion 283-call device row | in-model row is **403.4 us x 96**; submit total 141.231 (7-step) / 141.688 (certified) | banner covers the table; label the +5.23 row "pre-fusion, withdrawn" (already done for §5, not §4) |
| 4 | `:77-95` | "**State contrast, same code** … non-submit **11.773** — 3.4x the fast state — while its submit moved only 1.6%" | AMBIGUOUS — the memory-state gate it depends on was later shown to measure harness churn | banner says the memory-gate label was refuted (see `decode-gap.md:88` area / M116) | add the retraction note |

### `results/ref-mechanisms.md` — 3 hits

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:334-337` | "\| theirs \| 136.44 \| 26.28 \| 0.59 \| **163.31** \| **153.2** \| **-10.11** \|" — refs 153.2 as the wall | STALE | 153.451 | 153.451 |
| 2 | `:106`, `:112`, `:160` | "\| decode \| **181.26 - 181.45 ms** (5.51 tok/s) \| **153.2 ms** (6.525 tok/s) \|"; "~28 ms gap is real"; "their 163.5 ms block total sits ~10 ms above the **153.2 ms** their own harness reports" | STALE rate pair for "ours"; `153.2` as the reference wall | ours 158.021 / 157.55; ref 153.451 | both cells |
| 3 | `:564`, `:605` | "Reaching **153.2** needs a mechanism none of the above identifies"; "Reaching **153.2 ms** means removing **17.6 ms**, i.e. **12% of device time** — no amount of host work can do it" | STALE, and the *conclusion* is inverted | the gap is +4.12 ms and it **is** submit-side (one row); host is at parity 16.32 vs 16.34 (`decomposition-inmodel.md:63-75`) | the "no host work can do it / 12% of device" verdict must go; it is the opposite of the current decomposition |
| 4 | `:588` | "\| device wait (`submit_seconds`) \| **142.34** \| **83.4%** \|" | STALE | 403.4 × 96; submit total 141.231 / 141.688 | label pre-fusion |
| 5 | `:401` | "\| submits/token \| **283** \| **259** \|" | STALE both sides | ours 203; the same table's own lineage should read 259 → 203 | 203 for ours |

### `results/ref-row-sources.md` — 2 hits

Banner `:3-4` correct. The mapping table is the file's purpose and is stale.

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:31` | "Its decode issues **203 submits** … **ours issues 307** at ≤ 9216" | STALE | ours issues 203 on the same widths 18432 / 12352 / 24384 (`gap-causes.md:20-29`) | ours = 203 at the same widths; 307 is pre-fusion |
| 2 | `:50` | "Plus `rockchip_bucketed_int8`/`grouped_int8` issuing 203 wide submits **instead of our 307**" | STALE, and it is the document's *conclusion* | same | rewrite: both sides now issue 203, and ours is 0.98 us/call slower on one row |
| 3 | `:1` | "# Where each row of the **182-vs-152** table lives…" | STALE title — a superseded table name with no current figure in it | current pair is 157.55 vs 153.451 (7-step) or 158.021 certified | retitle by subject, not by a dead pair |
| 4 | `:68-69`, `:281` | "the q/dq row (**+3.7 ms**) is a **live lever at m=1** … the **largest closable row left** and the next thing to port" | AMBIGUOUS — a live "next thing to port" competing with the K-split gate | `decomposition-inmodel.md`: the only row large enough is `2560x4096` | demote: label it historical and point to `decomposition-inmodel.md` |

### `results/reproduce-153.md` — 1 hit

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:3` | "This is the recipe behind the objective's **153.20**." | AMBIGUOUS — true historically, but the file's own title is 153.451 and its body proves 153.20 is not derivable | `target-provenance.md:6-8` (1000/6.5233 = 153.30) | "the recipe behind the objective's 153.20, which is a **rounded** 153.30" — one clause, keeps the body |
| 2 | `:44` (cited by other files) | the file is cited as the location of the 153.451 row; it is at `:47-49` in a 45-line table-free area | LOW — citation drift, not a number | this file | no number change needed |

### `results/k-split-gate.md` — 2 hits

The only materially correct K-split document. Two live-cost statements conflict with the record.

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:1-4` | "# k=4096 split: gate status and what the probe now proves … measured at **353.4 us** (2 x 176.7) against our shipped **403.4 us**, worth **-4.8 ms/token** (157.55 -> ~152.7)" | AMBIGUOUS — 353.4 is standalone-only and is stated in the title line as the split's cost | `decomposition-inmodel.md:81-93`: standalone 353.4, in-model **unknown**, projection blocked by the gate | say "standalone 353.4; in-model unmeasured (gate INVALID)"; the −4.8 is a projection |
| 2 | `:133-134` | "Ours is measured at **353.4 us vs 403.4**, so **it wins on this row** — but only an in-model measurement after the gate passes proves it" | AMBIGUOUS — the qualification is present but "wins on this row" reads as a result | same | "wins standalone; the in-model row is unmeasured" |

Everything else in this file checks out against the logs, including the control (`8ea1b032100af4d4`,
abs-sum 382432), `{1}` INVALID (`0d7c1118a043e85a`, 377059), the payload scales
(0.0155481054 / 0.0156403799, 487/4096), `PAYLOAD_REUSE` no-op, and the reference's
`k_split_layers: 0`.

### `results/ref-onpu-extract.md` — 1 hit

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:26`, `:387` | "\| decode \| **6.48 tok/s** \| `benchmark.md:1329` \|"; "**101.34 tok/s**, decode **6.48 tok/s**, decode step 154.22 ms" | CURRENT **as an archive quote**, STALE if read as the value to beat | this file is explicitly an extract of `~/oNPU`; the live reference is 6.5167 | add the forward pointer: "the reproduced value is 6.5167 / 153.451 — `target-provenance.md`" |

Same for `docs/rknpu/reference-qwen35-4b.md:57` ("The published archive row is **1,263.09 ms /
6.48 tok/s**") and `results/ref-tinygrad-extract.md:804` ("The 4B decode rate (6.48 tok/s)") — both
are correct archive attributions; neither claims to be the current target. Listed as CURRENT.

### `docs/rknpu/results/audit-lever.md` — 1 hit

| # | line | quoted claim | status | settling artefact | fix |
| --: | --- | --- | --- | --- | --- |
| 1 | `:43` | "at 3.4616 vs 6.523 tok/s the step gap is **135.6 ms total** (288.9 - 153.3), and the ratio is **1.88x**" | CURRENT as arithmetic on superseded rates; the row's *recommendation* ("restate: 135.6 ms/step, ~130 ms is host") is STALE | the current step gap is +4.12 ms and it is submit-side | the fix column recommends a conclusion the record refutes |

---

## LOW

| file:line | quoted claim | status | fix |
| --- | --- | --- | --- |
| `results/gap-causes.md:6-7` | "The gap is **+4.10 ms**, and it is now decomposed to **+4.120 ms** at submit scope." | AMBIGUOUS — two values, one sentence, no sign that 4.10 is the wall and 4.12 the submit scope | one clause: "wall +4.10, submit scope +4.120" |
| `results/gap-causes.md:29` | "\| **total** \| **203** \| \| \| **141.226** \| **137.107** \| **+4.120** \|" | AMBIGUOUS — the total row is 141.226 (+4.119) while the record's 7-step submit total is **141.231** (+4.124) | label which sum the total row is: row-sum or census full precision |
| `results/gap-causes.md:48` | "costs **176.7 us each = 353.4 us**, **measured**, against 403.4" | AMBIGUOUS — "measured" without "standalone" | "measured standalone" |
| `results/delta-rows.md:24` | "the shipped wall at that level is **167.3 ms** pinned (M118)" | STALE | shipped is 158.021 |
| `results/delta-rows.md:3` | banner: "pre-fusion captures (283/259 submits, **173-176 ms** instrumented walls)" | CURRENT — correctly framed | — |
| `results/decode-port-list.md:151` | "### 3.4 Gate/up fusion at `m==1` (submit count **307 → ~283**)" | STALE lineage | 259 → 203 is the measured merge; gate/up at 18432 landed separately |
| `results/decode-port-list.md:9-15` | budget table: "**307**" submits, "357-391 (median 365)" ms, "2.74/2.80/2.56 tok/s" | STALE, banner-scoped | fine under banner `:3-5` |
| `results/target-provenance.md:12-13` | "The 137.1 device figure … comes from that artefact's **46-run** profile, so the host figure (153.3 − 137.1 = 16.2) was a subtraction across two protocols." | CURRENT (a retraction, correctly stated) | — |
| `results/target-provenance.md:1` | "# Where **153.20** came from: a 7-step figure, and what is live" | CURRENT — title names it as a provenance question, not a target | — |
| `results/decomposition-vs-ref.md:109` | "sum 163.52 against the 153.20 oracle, gap +10.32" | STALE comparison value inside a *retraction* paragraph | retractions should not re-inject the number they retire |
| `results/ref-kernels/per-call.md:11-12` | "25 decode tokens totalling 153.5 ms/token -- the **153.2 run**" | AMBIGUOUS — 153.5 and 153.2 in one sentence as if equal | say 153.5 is the profile total of the 7-step-class run |
| `results/k-split/gate.md:1-5` | "Superseded by `k-split-gate.md` … Its 'Next' hypothesis … was tested and rejected" | CURRENT banner; body correctly contains the payload-diff retraction | — |
| `results/k-split/gate.md:21` | "\| `K_SPLIT_4096 = True` \| **GATE INVALID** \| step 1 abs-sum 379552 vs 381441, max 19.0205 vs 18.5246 \|" | AMBIGUOUS — the `{1}` arm logs step-0 377059 / 18.2525, not step-1 379552 / 19.0205 | cite `gate-split1.log`, or label these as the all-layers bisect arm |
| `docs/rknpu/results/abba-same-session.md:22-26` | "\| order \| arm \| tok/s \| ms/token \|" ABBA table reads ref 166.818/167.371 vs ours 157.801/157.913 | AMBIGUOUS — a skimmer reads this as "we beat the reference by 9 ms" | the interpretation is correct and present at `:20-21`, but the table needs a caption row saying these arms are the **retime child only** |
| `results/ref-kernels/FINDINGS.md:156` | "The census is the current tree (259 submits)" | STALE | 203 |
| `results/ref-kernels/FINDINGS.md:604` | "Value when it lands: 96 calls x 47.7 us = **4.58 ms**, not the 1.0-1.4 ms previously priced" | STALE | −4.8 ms (353.4 vs 403.4); and "when it lands" is now conditional on a passing gate |
| `docs/rknpu/README.md:60` | "\| `results/decode-sublimits.md` \| **why decode is submit-count-bound**, and the traps \|" | STALE — the file's headline conclusion is "merging submits is not the lever", and the README repeats it as the entry's subject | "the 307-submit derivation and the merge arithmetic" |
| `docs/rknpu/README.md:71` | "`results/decode-rea.md`, `decode-port-list.md` \| the reference's 39-row decode profile and the mechanism inventory" | CURRENT (profile still valid per its banner) | — |
| `docs/rknpu/README.md:44-47` | "decode \| **6.35 tok/s** certified (158.021 …)"; "**6.5167 tok/s** (153.451 …)"; "**6.3555** (157.344) at 64 tokens" | CURRENT | — |
| `docs/rknpu/reference-run.md:99` | "\| archived `ref-profile` (this board, earlier session) \| **1,201.41 ms** \| ~101 \| **6.48** \|" | CURRENT — explicitly an archived prefill row | — |

---

## Banner-marked files: skimmer test, result by file

Checked what a reader who reads only the title, banner, bolded first sentence, headings and summary
table would carry away.

| file | banner correct? | does the title/headline/headings/summary still assert a superseded headline? | verdict |
| --- | --- | --- | --- |
| `results/decode-rea.md` | yes (`:3-8`, names 158.021 / 157.55 / 153.451 / 203 / +4.120) | **NO** — title is subject-only ("the 311 ms per token, line by line"), `:16-19` explicitly retires the host-side conclusion ("**that conclusion no longer holds**"), the ranked-fix list is called "history, not a plan" | **clear** |
| `results/gap-causes.md` | n/a (no banner; it is the current document) | **NO** — title "+4.12 ms behind … why 153 is not delivered", `:3-12` all current, `:63` "input side" **withdrawn**, `:78` PAYLOAD_REUSE no-op, table `:20-29` current | **clear** (two LOW ambiguities above) |
| `results/delta-rows.md` | yes (`:3-7`) | **YES** — Summary table `:340` is +5.72 / "unattributed" / "driver trace (root)"; §1 heading is "pre-fusion +5.72" | **fails** |
| `results/decode-gap.md` | yes (`:3-5`) | **YES** — duplicated "## Next, in order" (`:1026`, `:1028`) plus "the only path to 6.48 tok/s" reads as the live plan | **fails** |
| `results/decode-port-list.md` | yes (`:3-5`) | **NO** — §0 budget is stale but banner-scoped; §3.4's "307 → ~283" is a lineage slip, not a headline | **nearly clear** (one LOW) |
| `results/decode-sublimits.md` | yes (`:3-4`) | **YES** — title ("what merging them is worth"), `:11-15` Headline ("merging submits is **not** the lever"), and the GDN pointer | **fails** |
| `results/ref-row-sources.md` | yes (`:3-4`) | **YES** — title is "the **182-vs-152** table", and the closing "What the mapping says" says the reference issues 203 "instead of our **307**" | **fails** |
| `results/k-split/gate.md` | yes (`:3-5`, and the body's "Next" is correctly retired) | **NO** — every section is a retraction and the closing paragraph withdraws the payload comparison | **clear** |
| `results/target-provenance.md` | n/a (it *is* the provenance document) | **NO** — title frames 153.20 as history; `:29` "153.20 is not a 64-token decode target"; `:39` "does not reproduce" is correctly scoped to the retime child and followed by "the `ref-profile` recipe **does** reproduce" | **clear** |

---

## Patterns from the brief: every hit

| pattern | hits (excluding `audit/` and `reviews/`) | state |
| --- | --- | --- |
| `153.20` as target | `ref-kernels/FINDINGS.md:451,577`; `decomposition-vs-ref.md:46,105,109,112,135`; `ref-mechanisms.md:334`; `reproduce-153.md:3`; `target-provenance.md:1,3`; `gap-causes.md:9,90` | STALE in FINDINGS and ref-mechanisms; AMBIGUOUS in decomposition-vs-ref; CURRENT where framed as provenance |
| `4.57` / `5.07 tok/s` | `refuted-levers.md:68`; `prefill-parallel-quantise.md:36`; `decode-gap.md` ×9 (`:8,142,469,473,486,546,606,631,649,665`) | STALE |
| `283` / `259` submits | `decode-sublimits.md:79,96,181,287`; `decode-port-list.md:151`; `ref-mechanisms.md:401`; `ref-row-sources.md:31,50`; `delta-rows.md:10,11,19,39`; `ref-kernels/FINDINGS.md:156,541,553`; `delta-rows.md` banner (correctly scoped) | STALE except banner-scoped |
| `401.4` | `refuted-levers.md:49`; `ref-kernels/FINDINGS.md:561`; `decomposition-vs-ref.md:235` (in a withdrawal sentence — acceptable) | STALE |
| `353.7` | `ref-kernels/FINDINGS.md:440,521,538` | STALE (ref mean is 352.3) |
| `+5.72` | `delta-rows.md:6,58,67,340` | banner-correct at `:6`; STALE at `:340` (summary) and `:67` (heading) |
| `4096 at parity` | **none** | gone |
| `split byte-equal` without "kernel level only" | `refuted-levers.md:40,49`; `ref-kernels/FINDINGS.md:590-600` (four "byte-equal" rows, all kernel/standalone level, unqualified) | STALE |
| `input side` as established | **none** — `gap-causes.md:63` and `k-split-gate.md:86` both say **withdrawn** | gone; both retractions present |
| "the reference does not reproduce" | **none** — `target-provenance.md:52` is followed by the reproduction proof; `abba-same-session.md:20-23` says it does reproduce | gone |
| `6.48 tok/s reference` | `prefill-parallel-quantise.md:36`; `decode-gap.md:1030`; `ref-onpu-extract.md:26,387`; `ref-tinygrad-extract.md:804`; `reference-qwen35-4b.md:57` | STALE in prefill-parallel-quantise and decode-gap; CURRENT as archive quotes elsewhere |
| `142.34` | `decomposition-vs-ref.md:61,130`; `ref-mechanisms.md:588`; `audit-lever.md` row 20 | STALE as an in-model device row |
| `136.57` | **none** | gone |
| `unattributed` | `delta-rows.md:112,340`; `gap-analysis.md:231`; `ref-mechanisms.md:329,342,597`; `npu-gemm-baseline.md:465` | STALE in delta-rows (the row is attributed); CURRENT in ref-mechanisms (it *withdraws* the unattributed 7.8 ms) and gap-analysis (prefill) |
| `driver trace (root)` | `delta-rows.md:340` (summary table); `ref-kernels/FINDINGS.md:445` ("only a root trace … can confirm") | STALE |

---

## Not found this pass (previous round's hits are resolved)

- `4096 at parity` — no occurrence under `docs/rknpu/`.
- `136.57` — no occurrence.
- `"input side"` asserted as established — both surviving mentions are explicit withdrawals
  (`gap-causes.md:63`, `k-split-gate.md:86`).
- `"the reference does not reproduce"` as a conclusion — absent.
- `283/259` in any file's banner — all banners state 203.

## Where the record itself is thinner than a claim needs

These are not doc contradictions but places where a document asserts more than an artefact proves,
and the gap is what keeps a stale number alive:

1. **`176.7 us` standalone is cited by four files and has no artefact.** `grep -rn "176.7"`
   across `docs/rknpu/` finds only prose (`gap-causes.md:48`, `ref-kernels/FINDINGS.md:562`,
   `k-split-gate.md:4`, `decomposition-inmodel.md:81`). No `.log` or `.json` under `results/`
   contains it. `decomposition-inmodel.md:89` labels it "measured" — it is un-re-derivable here.
2. **`352.3 us` spans two artefacts.** `reviews/protocol-coherence-review.md:83` records that the
   pooled `2560x4096` numerator comes from `ref-profile` while the 137.107 total comes from
   `ref-profile-repro`. The row happens to agree, but the table does not say it is cross-run.
3. **`68.7 tok/s` "decode" in `ref-onpu-extract.md:52` and `target-provenance.md:20`** — the retime
   `timing_review.json` decode median 6.3555 is the *gated 64-token* number and is labelled as such
   in both files; no defect, noted so a later reader does not "fix" it to 6.5167.

## Audit files (excluded from fixes — do not edit)

`results/audit/**` and `results/reviews/**` quote stale claims as claims. Three of their own rows are
now wrong about the record and should not be cited forward:

| file:line | issue |
| --- | --- |
| `audit/findings-evidence-audit.md:43` | F20 re-derives +4.58 from `96 x 401.4` and calls it "provenance-sound"; the in-model row is 403.4 / +4.901 |
| `audit/gap-causes-audit.md:47` | `158.021 − 153.20 = +4.821` presented as a live gap; the 7-step gap is +4.124 and 153.20 is not the reference |
| `reviews/protocol-coherence-review.md:174-181` | C1 says "1000/6.5233 = 153.297 … no arithmetic in the tree produces 153.20" — correct — but `:181` then recommends "if a target is to be quoted, it is 153.451", which is now satisfied; the finding is closed, not open |
| `reviews/stale-claims-review.md:73` | "**153.20 is not a 64-token decode target**" — CURRENT, still true |

---

## Files still needing edits

Ordered by what a skimmer is most likely to carry away.

1. `docs/rknpu/results/decode-sublimits.md` — title, headline `:11-15`, shipped-count rows
2. `docs/rknpu/results/delta-rows.md` — summary table `:340`, `:109-113`, `:87-94`, `:67` heading
3. `docs/rknpu/refuted-levers.md` — `:40`, `:49`, `:68`
4. `docs/rknpu/results/ref-kernels/FINDINGS.md` — `:85`, `:156`, `:440/521/538`, `:451`, `:541/553`, `:561`, `:577`, `:604`
5. `docs/rknpu/results/decode-gap.md` — duplicated "Next" `:1026/1028`, `:1030`
6. `docs/rknpu/results/prefill-parallel-quantise.md` — `:36` (README calls this file "the current result")
7. `docs/rknpu/results/ref-row-sources.md` — title `:1`, `:31`, `:50`, q/dq "next thing to port" `:68-69`
8. `docs/rknpu/results/ref-mechanisms.md` — `:106/112`, `:334-337`, `:401`, `:564`, `:588`, `:605`
9. `docs/rknpu/results/decomposition-vs-ref.md` — `:46`, `:105-135`, `:61/130`
10. `docs/rknpu/results/k-split-gate.md` — title `:1-4`, `:133-134` ("standalone")
11. `docs/rknpu/results/decode-port-list.md` — `:151`
12. `docs/rknpu/results/gap-causes.md` — `:7`, `:29`, `:48` (LOW)
13. `docs/rknpu/results/target-provenance.md` — no defects; listed only because it is the provenance hub others must cite
14. `docs/rknpu/README.md` — `:60` decode-sublimits entry description
15. `docs/rknpu/results/k-split/gate.md` — `:21` arm labelling
16. `docs/rknpu/results/abba-same-session.md` — table caption (LOW)
17. `docs/rknpu/results/ref-kernels/per-call.md` — `:11-12` (LOW)
18. `docs/rknpu/results/ref-onpu-extract.md` — forward pointer on `:26`, `:387` (LOW)
19. `docs/rknpu/results/reproduce-153.md` — `:3` one clause (LOW)
20. `docs/rknpu/results/audit-lever.md` — `:43` fix column recommends a refuted conclusion

## Files fully current (no contradiction with the record found)

Verified statement-by-statement against the canonical record and/or the artefacts named in them.

| file | basis |
| --- | --- |
| `docs/rknpu/results/decode-rea.md` | banner + retraction at `:16-19`; profile table is reference-side only and remains valid |
| `docs/rknpu/results/decomposition-inmodel.md` | submit 141.231 vs 137.107, +4.124, certified 141.688 / +4.58 kept separate, 203 submits, K-split INVALID + withdrawn input-side |
| `docs/rknpu/results/target-provenance.md` | every protocol row matches its artefact, including 153.451, 157.344, 157.81 and 153.297 − 157.344 = 4.047 |
| `docs/rknpu/results/abba-same-session.md` | 157.801/157.913 ours, retime child correctly disclaimed, both comparisons quoted with protocol |
| `docs/rknpu/results/k-split/gate.md` | correctly self-superseded; body is all retraction |
| `docs/rknpu/results/reproduce-153.md` | recipe and result correct (LOW `:3` only) |
| `docs/rknpu/results/ref-kernels/compare.md` | prefill-only, reference-side |
| `docs/rknpu/results/ref-kernels/per-call.md` | LOW label only |
| `docs/rknpu/results/ref-sources-generated/FINDINGS.md` | no decode-rate claims |
| `docs/rknpu/results/int8-name-reconciliation.md` | prefill 457.4793 GMAC reconciliation; §4+ correctly replaced by "What superseded everything below this point" |
| `docs/rknpu/results/gap-analysis.md` | prefill only (1,410.58 → target 1,200); `unattributed` at `:231` is prefill and correctly qualified |
| `docs/rknpu/results/three-way-decomposition.md` | no decode-rate or submit claims |
| `docs/rknpu/results/audit-lever.md` | historical audit except row 25 (MED above) |
| `docs/rknpu/results/mistake-declaration-review.md` | `:157` "283 submits/token" is a quoted `--quick` smoke under its own heading |
| `docs/rknpu/results/decode-kernels*/MANIFEST.md` (16 files) | all open with "Instrumented one-call segments; not the shipped benchmark"; none cites a decode rate |
| `docs/rknpu/results/decode-kernels-selftest/**` | synthetic prototype, says so |
| `docs/rknpu/results/superseded/decode-kernels-prefix/*` | superseded directory, self-labelled |
| `docs/rknpu/results/attn-port/FINDINGS.md` | kernel-level only, explicitly "neither log is a timing gate" |
| `docs/rknpu/results/split-bench/FINDINGS.md` | kernel-level, control arms disclosed |
| `docs/rknpu/results/split-bench/vector-exp2.md` | kernel-level |
| `docs/rknpu/results/splitcheck/README.md` | per-kernel parity method |
| `docs/rknpu/results/threadsplit/{README,report,loop-classification}.md` | prefill; no decode rate |
| `docs/rknpu/results/prof/README.md` | prefill residual 155.1 ms, prefill-labelled |
| `docs/rknpu/results/thread-split-audit.md` | compiler-path audit, no decode numbers |
| `docs/rknpu/results/loader-call-analysis.md`, `load-cost-plan.md`, `lever2-merge-plan.md` | load-time, unaffected |
| `docs/rknpu/results/ref-tinygrad-extract.md`, `ref-onpu-extract.md` | archive extracts; 6.48 correctly attributed to `benchmark.md:1329` |
| `docs/rknpu/results/ref-kernels-all/ALL-49-KERNELS.md` | reference kernel inventory |
| `docs/rknpu/results/neonqz-3plus3/INVALID.md` | self-declared invalid |
| `docs/rknpu/results/history-shell-codex.md` | session history, no current claims |
| `docs/rknpu/results/mistake-declaration-review.md` (except `:157`) | review of mistake declarations |
| `docs/rknpu/reference-qwen35-4b.md` | banner `:1-3`, "ours" column correctly historical, 6.48 attributed to the archive |
| `docs/rknpu/reference-run.md` | prefill only; 6.48 labelled archived |
| `docs/rknpu/npu-gemm-baseline.md` | 9-model generic baseline, self-declared historical by README |
| `docs/rknpu/model-support.md` | model selection, PASS/FAIL only |
| `docs/rknpu/results/repro-paths-{a,b,c}.md` | archive provenance, per-probe gates |
