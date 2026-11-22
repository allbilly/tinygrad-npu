# Stale-claims review — `docs/rknpu/**/*.md` against the current measured record

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Read-only adversarial audit. No file other than this report was written. No NPU run, no benchmark,
no `tinygrad` import. 81 markdown files swept by pattern and by reading the citation-critical ones
in full.

The record this review audits against:

| quantity | current value | artefact |
| --- | --- | --- |
| ours, certified | 158.021 ms/token (3+3) | `results/steady-fused2/report.json` (`median_decode_ms` 158.02084201587303, `valid true`, `problems []`) |
| ours, 7-step | 157.55 ms/token (2+5, 6.3471 tok/s) | `results/steady-7step/report.json` (`median_decode_tokens_per_second` 6.3471) |
| reference, reproduced | 153.451 ms/token (7-step, 6.5167 tok/s) | `results/ref-profile-repro/report.json` (`median_decode_tps` 6.516734996437895) |
| reference, 64-token gated | 157.344 ms/token | `candidate-retime-20261117-qwen35-4b` receipt |
| ours, 64-token | 157.81 ms/token | `results/steady-hot-our/report.json` |
| 153.20 | a 7-step figure (1000/6.5233); **not** a 64-token figure and not the substituted target | `results/target-provenance.md` |
| submits/token, post-fusion | 203 | `results/steady-7step/report.json` `npu_submits[].decode_per_token` |
| submit decomposition | 141.226 ours vs 137.107 reference = **+4.120 ms**; `2560x4096` row **+4.901**; other six rows **−0.780** | `results/decomposition-inmodel.md`; `results/steady-census-submit.log` |
| k=4096 split | **NOT shipped**; 2×176.7 = 353.4 µs vs 403.4 µs; in-model bitwise gate INVALID even at `K_SPLIT_LAYERS={1}`; `K_SPLIT_4096=False` control is GATE OK | `results/k-split-gate.md` |
| probe direction | split==host (max\|diff\| 0), unsplit!=split (0.263119), unsplit!=host → defect in the split's **input** (activation codes/scale), not its GEMM/dequant | `results/k-split-gate.md` §3 |
| `PAYLOAD_REUSE=False` | no-op; `_row_key` returns `None`, excluded nothing (M138) | `results/k-split-gate.md` §2 |
| superseded framing | 283 submits/token, 64 × 9216, 401.4 µs, 353.7 µs ref mean, "4096 row withdrawn", "split is byte-equal" | — |

Severity is damage-if-cited: **HIGH** = a reader would take a wrong state or target from it;
**MED** = an internal contradiction or an unlabelled projection; **LOW** = provenance/labelling.

---

## 1. `results/decode-rea.md` — HIGH, whole-document superseded

The file's thesis is the opposite of the current state. Its abstract, its §0 table, its
decomposition and its ranked plan all describe a 3.22 tok/s tree whose gap is host-side.

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 11 | "**Every millisecond of the decode gap is host-side**" | `decomposition-inmodel.md` §3 closes the host at parity (residual 16.32 vs 16.34 ms) and puts the whole +4.12 ms on the submit side. The opposite conclusion. | Replace the sentence; do not patch it — banner the file. |
| 23 | decode rate "**3.2186 tok/s** (310.7 ms/token)" | current: 158.021 ms/token certified; 157.55 at 7-step | — |
| 23 | reference "**6.5233** (153.3)" | current reference: 153.451 reproduced / 157.344 at 64 tokens | — |
| 24 | "NPU submits/token **307.0**" | current: **203** (post-fusion; `steady-7step` `npu_submits[].decode_per_token = 203.0`) | — |
| 26 | device "**143.0**" vs 137.1 | current: 141.226 vs 137.107 (`steady-census-submit.log`) | — |
| 28 | host "(rate − device) **167.7**" | current: 16.32 | — |
| 114 | "Fraction explained: 152.585 / 153.29 = 99.5%" | 153.29 is the superseded 7-step headline; the current denominator is 153.451 | — |
| 205-207 | "Why 307 rather than 233" decomposition | 307 → 259 → **203** since the qkv and GDN groupings | — |
| 259 | "**4. NPU, +5.9 ms.** At parity; leave it." | current measured NPU delta is **+4.120 ms**, and it is the *only* row left. The sign of the advice is inverted: the device is now the whole gap | — |
| 298 | "The floor is the device: 143 ms/token = 7.0 tok/s" | 7.0 tok/s is not this tree's any more | — |
| 288-297 | ranked improvements worth "up to 110 ms" of dispatch | 110 ms of dispatch no longer exists in a 158 ms/token tree | — |

The top-level `README.md` already lists this file under "Historical — read for method, not for
numbers". That is not sufficient: it is the *only* document with a per-kernel reference profile
table, so it is the file most likely to be opened for that table and then read for the conclusion.
**Fix:** add an in-file banner naming 158.021 / 157.55 / 153.451 and `decomposition-inmodel.md`.

## 2. `results/abba-same-session.md` — HIGH, conclusion contradicted by a later run

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 19 | "Its **own runner today** measures 5.97-5.99 (166.8-167.4) … i.e. it does not reproduce." | **False as of `ref-profile-repro`.** The reference's verbatim `ref-profile` recipe measures **6.5167 tok/s = 153.451 ms/token** (`results/reproduce-153.md:44`, `ref-profile-repro/report.json`). The 166.8 arm is the *retime child* (`--tokens 64`), not the ref-profile recipe | State that the 166-167 readings are the retime child only, and that the `ref-profile` recipe reproduces at 153.451 |
| 22-25 | "against the reference's live runner in the same session ours is 5.7-6.0% faster … The remaining 0.3-0.7 ms cannot be attributed without a target decision" | The target decision was taken: 153.451 is live and reproduced. Ours is then **behind**, at 157.55 (7-step) / 157.81 (64-token) | Replace the consequence paragraph with the measured gap (+4.10 ms 7-step; +0.47 ms 64-token) |

The ABBA table itself (lines 7-14) remains a valid measurement of the *retime child* arm. Only the
reading that generalises it to "the reference" is wrong.

## 3. `results/target-provenance.md` — HIGH, two mutually exclusive conclusions in one file

The file is the designated answer on *what the target is*, and it states two answers.

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 57 | heading "Reproduction attempt: **the reference does not reproduce 153.3 either**" | contradicted 22 lines later and by `ref-profile-repro` | delete the heading and §57-77, which are about the retime child, or retitle it "the retime child does not reproduce it" |
| 75-77 | "**Conclusion:** 153.3 is a state-dependent number … Neither tree reproduces it … the reference's live runner is ~5.5% slower than ours" | **Retracted in the same file at line 93: "So 153.3 is *not stale*."** and by `ref-profile-repro` 153.451 | overwrite §57-77 with the ref-profile-repro result |
| 96-102 | "NPU device 137.1 vs ours 141.4 = **+4.3 ms** … host −0.1" | 141.4 is a coarse figure; the measured submit totals are **141.226 vs 137.107 = +4.120 ms** (`decomposition-inmodel.md:39`), and host residual is 16.32 vs 16.34 | quote +4.120 and cite `decomposition-inmodel.md` |
| 101-103 | "The `2560x4096` shape is **at parity** (406.4/407.2 vs 409.1/409.6 us), so the +4.3 ms is **not** that shape: it is in the other shapes" | **The opposite of the closed decomposition.** The `2560x4096` row is **+4.901 ms** and the other six rows net **−0.780 ms** (`decomposition-inmodel.md:34,42-43`). The cited 406-409 µs figures are the isolated `shape-pair` probe, not in-model | Delete §101-103; replace with the one-row result |
| 26 | "**153.20 is not a 64-token decode target**" | CURRENT and correct | — |
| 20-22 | ours 157.55 / 157.81 / 158.02, reference 153.30 / 157.34 | CURRENT | — |

Note the parenthetical at 101 is also an in-model/isolated conflation of exactly the kind
`AGENTS.md` forbids; it should go even if the numbers were right.

## 4. `results/gap-causes.md` — HIGH, headline, Cause 1 and Cause 2 all superseded

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 1 | title "Why the reference reaches **153.20** ms/token and this tree does not (yet)" | 153.20 is not the target; the reproduced reference is **153.451** | retitle to 153.451, or to "why this tree is +4.12 ms behind the reference" |
| 6-13 | abstract: "`2560×4096` row (347.9 us there, **401.4** here) is direct evidence that the programs or their invocation differ … This tree … **259 submits** … and 26.1 GB/s" | 259 → **203**; 401.4 → **403.4** (`steady-census-submit.log`); the abstract asserts the row *is* the evidence while §54 withdraws it and `decomposition-inmodel.md` re-establishes it at +4.901 ms | rewrite the abstract from `decomposition-inmodel.md` |
| 19 | "**reference decode, validated** 157.345 ms/token" | that is the 64-token gated value; the same-protocol reference is **153.451** (7-step) — the table mixes a 7-step job on our side with a 64-token reference | give both, and pair 157.55 with 153.451 |
| 34-44 | "Cause 1 — **56 extra submits** per token", `259` total | lineage `283 → 259 → 203`; the +56 is now 0 | rewrite as "landed: 259 → 203"; the body at 46-52 already says so, so the heading directly contradicts its own section |
| 54-86 | "Cause 2 — **WITHDRAWN**: the `2560×4096` row is at parity", incl. table `ours 96 | **401.4** | **38.54**` and "the +4.58 ms row is withdrawn from the decomposition" | **Re-established by the post-fusion decomposition**: the row is **+4.901 ms** and is the whole gap. The `shape-pair` ABBA that withdrew it was isolated, not in-model | replace with the `decomposition-inmodel.md` row; keep one line "rejected: an isolated shape-pair ABBA read parity, which the in-model submit census refutes" |
| 73-76 | "The remaining +4.82 ms … is **unattributed**; the candidates left are host work" | host is at parity (16.32 vs 16.34); the gap is attributed to one row | — |
| 95-97 | "Our own 2048-deep submit … **176.7 µs for 5.24 MB** … two of them (353.4 µs) land within 1.6 % of 347.9" | 176.7 µs for 5.24 MB is 29.7 GB/s while 347.9 µs for 10.49 MB is 30.2 GB/s — the arithmetic mixes half and whole payloads; the current comparison target is 352.3 µs mean (`decomposition-inmodel.md:34`) | re-derive against 353.4 vs 403.4 |
| 99-102 | "**Ruled out by measurement** … weight placement (2 MB-aligned vs offset, 400–402 vs 394 µs)" | superseded by the submit decomposition | delete |
| 104-109 | "The workaround … proven byte-identical at kernel level … It still fails the in-model bitwise gate; **the defect is in how the model uses the path**" | the probe has since localised the defect: split==host, unsplit!=split, so it is the split's **input** (activation codes/scale), not "how the model uses the path" | point to `k-split-gate.md` §3 |
| 126 | "`2560×4096` | **no** — already identical | 0" | 0 is wrong; the row is +4.901 ms | — |
| 133-137 | arithmetic table starting "certified now **159.295**" and the row "`2560×4096` split (proven exact, **gate pending**) −4.58 → 154.72" | 159.295 is the pre-grouping base; the split is not "gate pending" but **INVALID** and not shipped; and −4.58 is subtracted from a total that already contains the grouping win | replace with the `decomposition-inmodel.md` §4 projection (152.75, labelled **projected, blocked**) |
| 149-150 | "Gain: −1.27 … or −1.72 against the control's two clean trials. The control arm is not fully valid" | the valid same-session control is `steady-nofuse4` 160.505 (`valid True`) giving −2.484; the 159.736 arm is `valid False` | quote −2.484 vs `steady-nofuse4` |
| 154-160 | "no measured mechanism accounts for the remaining **4.82** … the split is no longer a route to 153 … the split … has an unexplained in-model divergence" | four separate stale statements: 4.82 vs 4.12; 153 vs 153.451; the split not being a route; and the divergence now having a located cause | rewrite; `decomposition-inmodel.md` + `k-split-gate.md` |

`gap-causes.md` is the single worst file in the tree: it is cited by `plan.md` as the causal
decomposition, and its abstract, its Cause 1 heading, its Cause 2 heading, its arithmetic table and
its conclusion each give a different, all superseded, state.

## 5. `results/decomposition-vs-ref.md` — MED, header and §9 still on the old basis

Sections 5 and 6 are correctly redirected to `decomposition-inmodel.md` (lines 226-236) and are
CURRENT. The rest of the file was not re-based.

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 3 | "Reference: **153.20 ms/token** (`6.525 tok/s`)" | 153.20 is a 7-step figure and not the target; the reproduced 7-step value is 153.451 | state 153.451 (7-step, reproduced) and 157.344 (64-token) |
| 36-41 | baseline table: ours **175.14** (one warm step), reference **153.20** | 175.14 is a pre-fusion one-step capture; current 158.021 / 157.55 | label the whole table pre-fusion and point forward |
| 46 | "Where this document quotes one decode baseline, it is **175.14 ms/token** — the same value `plan.md` quotes" | `plan.md` no longer quotes 175.14 as current | delete the sentence |
| 56, 125 | ioctl wait **142.34**, device delta **+5.23** | current submit total **141.226**, delta **+4.120** | redirect to `decomposition-inmodel.md` §2 |
| 123-131 | "the two rows added 175.14 vs 152.59" with **+12.43** host delta | post-fusion host residual is **16.32 vs 16.34**, i.e. parity | redirect to `decomposition-inmodel.md` §3 |
| 272-276 | "Measured gap at the matched workload: **+22.55 ms**" | post-fusion submit gap is +4.120 ms; the +22.55 is the pre-fusion instrumented step | delete or label pre-fusion |
| 284 | "host quantise + dequantise | +2.23 | 3.25 ms over **283 calls**" | 283 is pre-fusion; current is 203 | label superseded |
| 287 | "submits **283 → 203** | ~0.5 device + host" | landed: 259 → 203 (fused groupings); 283 is a *third*, older lineage | correct the lineage |
| 293 | "Neither side alone **reaches 153.20**; both must move." | the gap is 4.12 ms and is one row; "both must move" is refuted by `decomposition-inmodel.md` §4 | replace |

The §0 note (11-30) corrects an unrelated earlier defect (M99) and remains accurate.

## 6. `results/delta-rows.md` — HIGH as a state document, valid as a pre-fusion capture record

Every "ours" figure is a 283-submit or 259-submit capture. The file never says so in its title or
header, and its summary table reads as the current decomposition.

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 4-6 | "three of them … carry **283 submits** / 801 tasks" | pre-fusion lineage; current 203 | label the whole file pre-fusion in the header |
| 50-57 | summary table: "device `ffn_down` 2560x4096 | **39.68** | 33.96 | **+5.72**" | current: `2560x4096` 38.726 vs 33.825 = **+4.901** | replace with the `decomposition-inmodel.md` row |
| 61 | "## 1. `ffn_down` 2560x4096 — **+5.72 ms**, excess per submit unattributed" | the excess is now attributed to the row and priced at +4.901; the "unattributed" framing is the pre-paired-measurement state | — |
| 18 | "the shipped wall at that level is **167.3 ms** pinned (M118)" | the shipped wall is 158.021 | — |
| 80-88 | "ours 39.68 ms = 19.0 GB/s, theirs 33.96 = 22.2 GB/s; per submit **402 vs 354** us" | 403.4 vs 352.3 | — |
| 104-107 | "those **309 us** per submit are unattributed — more than the reference's whole 245 us above its floor. Localising that needs a driver trace, which needs root." | the row is now priced from the submit census; no driver trace was needed | — |
| 334 | summary: "`ffn_down` 2560x4096 | +5.72 | no — registers identical, 309 us per submit above the DMA floor unattributed | **driver trace (root)**" | not the next action; `decomposition-inmodel.md` §4 is | — |

Rows on elementwise / attention / GDN / reduce (sections 2-6) are per-kernel measurements that do
not depend on the submit count and remain approximately valid; the *totals* they feed do not.

## 7. `results/k-split/gate.md` — MED, superseded by `k-split-gate.md`

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 26-29 | "the kernel is bit-exact, therefore the difference is in **how the second program is delivered inside the `@function` capture** … Unverified hypothesis" | refuted by the probe: the split's own chain is exact against the host and the divergence is in its **input** (activation codes/scale) | replace with the localisation; point to `k-split-gate.md` |
| 31-33 | "`_fused_split_pair` initially bypassed `FUSED_INPUT_DTYPES` … 216/489 vs 240/561" | historical, correct as history | leave, but mark as history |
| 37-38 | "**Next:** Fold the sum into `_fused_source` … then re-gate" | the next step is the payload diff (`k-split-gate.md` §4), not a restructure | update |
| 24 | "`K_SPLIT_4096 = True` → **GATE INVALID**, step 1 abs-sum 379552 vs 381441" | CURRENT (matches `k-split-gate.md` §2 style) | — |

The file is a narrower earlier version of `k-split-gate.md`. It should be banner-marked and its
"Next" section removed, because that hypothesis has been tested and rejected.

## 8. `README.md` (top level) — MED, the decode row of "Current state"

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 10 | "\| decode \| **4.57-5.07 tok/s** (varies run to run) \|" | current: **6.35 tok/s** certified (158.021 ms/token); 6.3471 at 7-step | replace the range |
| 14-16 | "Decode is the one row still behind: **6.48 tok/s reference**" | the reference is **6.5167** reproduced (153.451) / 6.3555 gated (157.344); 6.48 is the archived `ref-profile` reading | state both reference protocols |

The prefill rows (1,198.87 / 1,193.30 / 106.79) were not re-checked against a fresh artefact in this
review and are outside its decode scope.

## 9. `results/decode-gap.md` — MED, pre-fusion superstructure around durable sections

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 1 | title "Decode: **195.06** ms/token vs the reference's **152.59** — where the **42 ms** is" | current 158.021 / 153.451, gap 4.12 | banner |
| 14-21 | class table: fused Linear **146.24**, total **187.14**, "**+42.5**" | pre-fusion | banner |
| 27-28 | "the **device side is ~9 ms from parity**, not the main story" | the device is now the only gap at +4.120 | banner |
| 201-204 | "the receipt is the like-for-like one … gap ~+43 ms against the receipt" | the receipt (157.344) is the 64-token arm; ours at 64 tokens is 157.81, so the like-for-like gap is **~0.47 ms**, not 43 | correct |

The file nonetheless contains the best-recorded retraction set in the tree (the fill, fp16-attention
and parity-hash sections) and its per-kernel methodology sections remain useful. Banner only.

## 10. `results/decode-port-list.md`, `decode-sublimits.md`, `ref-row-sources.md` — MED, mechanism inventories on the 307-submit basis

These are listed by `README.md` as historical, but they are the only documents cataloguing reference
*mechanisms* and the submit-count argument, so they get opened for that.

| file:line | claim | why stale | fix |
| --- | --- | --- | --- |
| `decode-port-list.md:10` | decode rate "2.74 / 2.80 / 2.56 tok/s" ours | 6.35 | banner |
| `decode-port-list.md:14` | "NPU submits/token **307**" | 203 | — |
| `decode-port-list.md:29` | "The device is **already at parity** (145 vs 138.66)" | 141.226 vs 137.107 = +4.120, and it is the entire gap | — |
| `decode-port-list.md:263` | "device time besides, where we are already at parity (145 vs 138.66)" | same | — |
| `decode-port-list.md:147` | "Gate/up fusion at `m==1` (submit count **307 → ~283**)" | lineage is 259 → 203 for the GDN group and qkv; gate/up at 18432 landed separately | — |
| `decode-sublimits.md:194` | "step **311-365 ms** (2.74-3.22 tok/s) \| 153.4" | 157.55 / 153.451 | — |
| `decode-sublimits.md:197` | "submits/step **307** \| **203**" | ours 203 | — |
| `decode-sublimits.md:284` | "**Submits after: 283**; combined with B, 219" | 203 | — |
| `ref-row-sources.md:28` | "NPU GEMM \| **142.89** \| 137.11 … **ours issues 307**" | 141.226 vs 137.107; 203 | — |
| `ref-row-sources.md:47` | "issuing 203 wide submits **instead of our 307**" | ours is 203 | — |
| `ref-row-sources.md:13` | "the reference's **157.34 ms** comes with a heavily rewritten model" | that is the 64-token arm; the 7-step is 153.451 | — |

## 11. `refuted-levers.md` — LOW/MED, the K-split is understated as "not yet wired"

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 49 | "K-split at k=4096, shared scale \| **proven byte-equal, not yet wired** \| … the reference runs the same shape at **347.9 us** against our **401.4**, so 96 calls x 48 us = **4.61 ms**" | the split **is wired** and fails its in-model gate (INVALID at `{1}`); the comparison is 353.4 vs **403.4**; 401.4 is pre-fusion; and "byte-equal" holds only at kernel level, not in-model | "**wired, in-model gate INVALID**; kernel-level byte-equal; 2×176.7 = 353.4 vs 403.4 µs; defect localised to the split's input (`k-split-gate.md`)" |
| 40 | "the shared-scale int32 variant, which is byte-equal (max int diff 0) and costed at **4.58 ms**" | 4.58 is one of four competing prices; kernel-level byte-equality is not in-model parity | say "kernel-level byte-equal; in-model INVALID" and give no price until the gate passes |

The "Landed" table (10-21) is prefill and is outside this review's decode scope.

## 12. `results/ref-kernels/FINDINGS.md` — MED, the K-split and certification sections

| line | claim | why stale | fix |
| ---: | --- | --- | --- |
| 446 | "\| vs **153.20** \| +8.24 ms, 1.0538x \|" | 153.20 is not the target | vs 153.451 |
| 572 | "\| vs **153.20** \| +6.10 ms, 1.0398x \|" | same; also 159.295 is the pre-grouping base | vs 153.451 from 158.021 |
| 556-557 | "the reference does the same 96 at 347.9 us x 65 + 366.0 us x 31 = 33.96 ms/token; we do 96 x **401.4** = 38.54, so the row is **+4.58 ms**, and our own 2048-deep submit (176.7 us) matches their rate" | post-fusion: 403.4 vs 352.3 mean, **+4.901** | — |
| 583 | section title "K-split for depth 4096: arithmetic proven, in-model gate **still failing**" | accurate but the file ends here; `k-split-gate.md` now has the cause located and the control | add a pointer, do not leave this as the last word |
| 591-594 | "whole `NPULinear`, split on vs off, 2560x9216 \| byte-equal, max\|diff\| 0" | a kernel/NPULinear-level equality; it does **not** survive the in-model gate | label scope |

## 13. `results/audit/*.md` — LOW, findings that were written against the 159.295 state and are now closed

`audit/gap-causes-audit.md`, `audit/findings-evidence-audit.md`, `audit/shape-table-audit.md` and
`audit/plan-findings-audit.md` are correct records of the defects they found, but several of their
central "fix this" instructions have since been executed, so a reader following them would re-apply
changes already made.

| file:line | claim | status | fix |
| --- | --- | --- | --- |
| `gap-causes-audit.md:59` | "The headline is superseded inside the same document … 159.295 (+6.10) vs 158.021" | the finding is correct; **the fix was not applied** (see §4 above) | keep, but the target file is still broken — route here only if you say so |
| `gap-causes-audit.md:61` | "`~153.5 with the split` … places a projection inside the arithmetic-to-153 table as if it were booked" | still true of `gap-causes.md:134` | same |
| `gap-causes-audit.md:108` | "must be marked *projected, blocked at `K_SPLIT_4096 = False`, in-model gate INVALID*" | **done** in `decomposition-inmodel.md:77-84` | label as closed |
| `findings-evidence-audit.md:42` | "`decomposition-vs-ref.md:251` Still carries the 353.7 mean" | `:251` is now the §9 table; §5/§6 are redirected but §9 still carries 353.7-family rows | keep, cross-ref §5 of this report |
| `findings-evidence-audit.md:121` | "Add a closing section to `FINDINGS.md` recording 158.021" | not done | keep |
| `shape-table-audit.md:32-33` | "The submit table does not describe the tree that produced the capture … **283 not shipped**" | true of the then-tree; the current shipped count is **203**, not the audit's 259 | add "the shipped count has since moved 259 → 203" |

## 14. `results/PER-KERNEL.md` — LOW, per-kernel rows valid, totals pre-fusion

The rows are the `fast3` capture's own timers, and each is labelled with its artefact, so the file is
internally honest. The section totals feed a 145.931 ms device figure that no longer matches.

| line | claim | status | fix |
| ---: | --- | --- | --- |
| 3 | "Ours: `decode-kernels-fast3`" | named and scoped | CURRENT |
| 15 | "## 1-device (**145.931 ms**)" | pre-fusion; current submit total 141.226 | label "pre-fusion capture; current in `decomposition-inmodel.md`" |
| 19 | `rockchip_linear_1_9216_2560` 58 calls, 44.935 ms | 9216 no longer exists post gate/up fusion (replaced by one 18432) | — |
| 36 | `rockchip_linear_1_64_2560` 21 calls | alpha/beta is now one 64-wide submit per GDN layer inside 12352 | — |

## 15. `results/gap-analysis.md` and `results/compare-ours-vs-ref.md` — CURRENT for their scope

Both are prefill documents (`gap-analysis.md` 1,410.58 → 1,200 ms; `compare-ours-vs-ref.md` a
superseded-notice stub pointing at `prefill-parallel-quantise.md`). No decode claim in either is
stale. `compare-ours-vs-ref.md` is, correctly, a banner-only file.

---

## 16. Conflicts inside the two new documents

Checked line by line against the record in the header table.

### `results/decomposition-inmodel.md` — no conflict found

| check | result |
| --- | --- |
| 203 submits both sides; 141.226 / 137.107 / +4.120 | reproduces from `steady-census-submit.log` (submit-only total 141.231, `2560_4096` 403.4) and `ref-profile` |
| `2560x4096` row +4.901; other six net −0.780 | verified by arithmetic on the table: 4.119 total, −0.782 excluding the row |
| host residual 16.32 / 16.34 | verified: 157.55 − 141.226 = 16.324; 153.451 − 137.107 = 16.344 |
| split projection 152.75 | labelled **projected** at lines 77-79; recomputes to 152.746 |
| split not shipped, gate INVALID, cause in the input | matches `k-split-gate.md` |
| §5 disclaims the census wall (275.74 ms) | matches the log's own `residual to wall 114.87` |

One imprecision, not a conflict: line 41 says the submit decomposition "accounts for **+4.12**"
against a measured "+4.10", which is correct to the rounding it states, but the two numbers should
carry the same precision (4.119 vs 4.099).

### `results/k-split-gate.md` — one arithmetic overstatement

| line | claim | issue |
| ---: | --- | --- |
| 3-4 | "measured at **353.4 us** (2 x 176.7) against our shipped **403.4 us**, worth **-4.8 ms/token** (157.55 -> ~152.7)" | CURRENT against the record, and the two endpoints are consistent. But "**measured**" covers only the 176.7 µs per-submit reading; the −4.8 ms is a projection over 96 calls. `decomposition-inmodel.md` labels the same quantity **projected** (152.75). The two files therefore give 152.7 and 152.75 for one quantity, one labelled measured and one projected. |
| 45-49 | "standalone `_fused_split_pair` … **byte-equal**, fp16 and fp32, `max\|diff\| 0`" | correct **at kernel level**, and line 46 says "standalone". Line 79-80 correctly says the split is *not* equal to the unsplit in-model. A reader skimming §2 can still carry "byte-equal" as an in-model result — which is exactly the superseded framing. Add "kernel level only; in-model INVALID". |

`k-split-gate.md` otherwise matches the record exactly: control GATE OK at `K_SPLIT_4096=False`,
`{1}` INVALID, probe split==host max|diff| 0, unsplit!=split 0.263119, unsplit!=host, `PAYLOAD_REUSE`
a no-op (M138).

---

## Files that are fully current (decode scope)

| file | note |
| --- | --- |
| `results/decomposition-inmodel.md` | the authoritative submit decomposition; one precision nit |
| `results/compare-ours-vs-ref.md` | prefill-only; correctly a superseded-notice stub |
| `results/gap-analysis.md` | prefill-only (1,410.58 → 1,200); no decode claim |
| `results/reproduce-153.md` | 153.451, verbatim recipe, 203×7 — matches `ref-profile-repro` |
| `results/prefill-parallel-quantise.md` | not re-derived here; no decode claim |
| `results/k-split-gate.md` | matches the record; needs the "kernel level only" qualifier and a projected label |

## Files that should be banner-marked superseded

| file | banner text |
| --- | --- |
| `results/decode-rea.md` | "Numbers and conclusion superseded: 3.22 tok/s and 'every millisecond is host-side'. Current 158.021 / 157.55 vs 153.451; the gap is submit-side — `decomposition-inmodel.md`. Reference per-kernel profile remains valid." |
| `results/gap-causes.md` | "Superseded in its headline, Cause 1, Cause 2 and its arithmetic-to-153 table. Current: `decomposition-inmodel.md`, `k-split-gate.md`." |
| `results/abba-same-session.md` | "Conclusion superseded: the reference's `ref-profile` recipe does reproduce at 153.451 (`reproduce-153.md`). The 166-167 arms are the retime child." |
| `results/target-provenance.md` | "Contains two mutually exclusive conclusions (§57-77 vs §79-103); §79-103 is current, §101-103 ('2560x4096 at parity') is refuted by `decomposition-inmodel.md`." |
| `results/delta-rows.md` | "All 'ours' figures are pre-fusion (283/259 submits). The `ffn_down` row is +4.901 ms, not +5.72 — `decomposition-inmodel.md`." |
| `results/k-split/gate.md` | "Superseded by `k-split-gate.md`; the §'Next' hypothesis (delivery in the capture) was tested and rejected." |
| `results/decode-gap.md` | "Superstructure (195.06 vs 152.59, +42 ms, 'device ~9 ms from parity') is pre-fusion. Method and retractions remain valid." |
| `results/decode-port-list.md`, `results/decode-sublimits.md`, `results/ref-row-sources.md` | "307-submit and 152.59/153.4 bases; current is 203 and 141.226 vs 137.107." |
| `README.md` | not a full banner; the "Current state" decode row (4.57-5.07 tok/s) and the "\~6.48 reference" line must be replaced |
