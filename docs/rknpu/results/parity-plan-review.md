# Review: the four trailing rows in `plan-to-parity.md`

Read-only audit of `docs/rknpu/plan-to-parity.md` as of commit `f3d8c17d4` (last committed copy,
sha256 `0e6c4670…`, 1064 lines) plus `mistake.md` (tail: M370-M388), `extra/rockchip/pinned_table.py`,
and the artefacts each claim names. No benchmark was run; `pinned_table.py` was executed (read-only,
standard output only) to read the table. Nothing in the plan or in any producer was edited.

**Read this first: the working-tree file changed underneath this review.** When the audit began the
working tree showed ` D docs/rknpu/plan-to-parity.md` (deleted); a few minutes later it showed
` M` with a 7,527-byte file, i.e. another process replaced the 1,064-line document while it was being
audited. Everything below is the **committed** text, `git show HEAD:docs/rknpu/plan-to-parity.md`
(sha256 `0e6c4670…`, 1,064 lines), and every line reference is to that copy. I did not inspect or review
the replacement, so the findings may already be moot - check each against the new file before acting, and
treat the line numbers as pointers into `HEAD`, not into whatever is on disk now.

Scope: the four rows the tail of the document calls "the four trailing rows" - `qwen2-05b`,
`tinyllama`, `qwen3-06b`, `gemma4-e2b` - and the claims used to close them.

---

## The four rows as the artefacts actually stand

All values are read from the `report.json` the plan's own SRC table names (`pinned_table.py:42-51`),
median of 3 measured trials after 3 warm-ups, zero clock drift on npu/ddr/cpu6. `step_ms` is recomputed
as `mean(step[1:])` per trial (step 0 excluded), which reproduces `median_decode_tokens_per_second` to
±0.02% for every row - the numbers below are the artefact's own.

| row | our decode tok/s | our step ms | submits/token | our prefill TTFT | oNPU decode | gap | oNPU prefill | prefill delta | band | artefact |
| --- | --: | --: | --: | --: | --: | --: | --: | --: | --- | --- |
| `qwen3-06b` | 40.0728 | 24.9545 | 113 | 181.23 | 40.48 | **-1.01%** | 184.83 | -1.9% | 66-68 C | `qwen3-06b-normfuse-d/report.json` |
| `qwen2-05b` | 47.7086 | 20.9569 | 97 | 138.77 | 48.78 | **-2.20%** | 141.62 | -2.0% | 66-68 C | `qwen2-05b-headchain-cert/report.json` |
| `tinyllama` | 26.4682 | 37.782 | 90 | 230.19 | 27.04 | **-2.11%** | 235.18 | -2.1% | 68-70.2 C | `tinyllama-ktiles/report.json` |
| `gemma4-e2b` | 11.3146 | 88.392 | 297 | 553.02 | 11.37 | **-0.49%** | 479.08 | **+15.4%** | 71-75 C | `gemma4-tile8/report.json` |

Decode gap in ms at our own rate: `qwen3-06b` 0.251, `qwen2-05b` 0.460, `tinyllama` 0.799,
`gemma4-e2b` 0.431.

`pinned_table.py` agrees with every cell above (it printed **rows 12/12, ahead of RKLLM 12/12, ahead of
oNPU 8/12**). So the table is internally consistent with its artefacts; the defects are in the prose that
derives each row's gap and chooses its lever.

---

## P1 - the gemma4-e2b decode row is mis-scored, and its "no lever left" closure is void

**(a) The decode gap `gemma4-e2b` is chasing does not exist.** The plan uses decode as the blocking
column for this row (`supported-models.md:3574`, `:3590`, `:3596`; the sentence quoted in the plan is
`supported-models.md:3590`, *"4.518 ms … would clear it, but that row is blocked on prefill"*). Measured: ours **11.3146** against oNPU's **11.37**, i.e. **-0.49%**, 0.431 ms at
98.5% of the reference's own rate; `supported-models.md:1735-1755` records the row by the same tree at
11.3515-11.3587 tok/s in two other pinned bands, which brackets 11.37 inside the thermal band rather than
below it. The only column where gemma4 is behind is **prefill, +15.4%**. A plan whose gemma4 section is
`## Phase 3 - gemma4-e2b: a device problem, not a kernel problem` is right about the phase and wrong
about the number it quotes for it (see (c)).

**(b) `## ... already handled in the code` asserts a device time that the census cannot carry.** `:1023-1038`
concludes *"gemma4's prefill is compute-bound at m=128"* from the gate/up row of the `CALL_TRACE` table at
`:849` (55 calls, 3,468 us wall, **2,497 us submit**). That is the one instrument whose own caveat is
*"one op per segment, so absolutes are inflated - shares and per-call values only"* (`:836-837`), and the
arithmetic shows why it cannot price a rate: at m=128, n=12288, k=1536 the call is 4.83 GFLOP, so 2,497 us
is **1.94 GFLOP/s and a 2.42 MB int8 weight stream at 0.97 GB/s** - three orders below the 6 TOPS recipe.
The 2.5 ms is the one-op-per-segment submit, not the device. (The 7.6 GB/s / 24% and 1.9 TFLOP/s figures do
reconcile once you test them against `bytes = 128 x 12288 x 1536` and stop requiring that a MB be 2^20 B,
so they are throughput figures from some source - but that source is not cited, and it is **not** the
census row they are placed on.) The correct provenance for `1.94 TFLOP/s at 7.6 GB/s` is
`supported-models.md:4079-4101` (`probe_our_shape.py`, bare `int8_task_plan`, *"device time from its own
submit counters"*).

**(c) The plan's own prefill gap is the wrong one, and the sentence closing the row rests on it.**
`:67` and `:810` both state the gap as **73.9 ms**. Against the oNPU cell the table uses (479.08) it is
**553.02 - 479.08 = 73.94 ms - but that is a gap between two prefill *times*, and the row's own artefacts
show the device is not where it is.** `prefill_npu_ms` for `gemma4-tile8` is 268.3/267.9/268.6 ms while
`pinned-gemma4-e2b` (`:1735`) reads 277.2/278.0/277.5 at a *slower* TTFT of 592.2 - so ~13% of this row's
TTFT moves with no change in device time at all, and `supported-models.md:1729-1746` documents exactly
that (10.98 -> 11.36 tok/s, 612.3 -> 592.2 ms, same code, 78-81 C vs 73-76 C). The plan never states which
of these three gemma4 artefacts is the row's, and the oNPU cell it compares against was measured with
**adaptive governors** (`supported-models.md:1820-1824`: first trial `dmc 528000000`, `policy4/policy6
408000`), which the plan's own clock table (`:364`) acknowledges for the reference as a whole but not
for this row.

**(d) The closure sentence is false as written.** `:1045`: *"That leaves no lever in this tree that any
measurement supports for the four trailing rows."* Two levers are already measured in-tree and in-model
on this row and neither is refuted by the sentence's own evidence:
`supported-models.md:4069-4074` measures `PREFILL_TILE_W=6144` at 668.5/670.0/669.7 ms (21% worse, closed),
but `:4095-4101` also records the *bare* 2048-wide part shape at **2.28 TFLOP/s against 1.97**, and
`:4085-4088` says the in-model attempt with six 2048-wide tasks was neutral at 591 vs 595. Those two
statements cannot both be the current answer, and the plan picks the pessimistic one without saying that
the other exists. More decisively, **the prefill-attention study is not in the plan at all**:
`supported-models.md:4148-4159`
measures the prefill attention kernel's marginal cost at 144 us/query and states *"there is no cross-query
reuse in the current structure"*, i.e. attention at 93.4 ms is 15% of this row's prefill, the class is
query-tiling-limited, and because the gap is a **prefill** gap that is the only class on the row that is
both measured and large enough to matter. A document that closes the row on device-efficiency grounds
without citing the one measured host-side class above its own gap is not closed.

---

## P2 - the "0.80 ms" tinyllama gap is stale, and one of its two uses contradicts the f32 measurement beside it

**(a) The gap is 0.799 ms against the *current* reference, and 0.945 ms against nothing.** The
artefact (`tinyllama-ktiles`) gives 26.4682 vs 27.04 = 0.799 ms. `:945` ("0.80 ms") matches that; `:58`
("0.945 ms") and `:212`, `:257` do not, and no artefact was found that produces 0.945 (arithmetic on
25.088 vs 27.04 - i.e. qwen3-06b's step against tinyllama's rate - does not reproduce it either). Two of
the document's own gap tables (`:55-63`, `:30-38`) also disagree on qwen3-06b: `:58` says
`qwen3-06b` 0.945, `:30` says 0.385, and the artefact says 0.251. One number per quantity, per the repo
rule.

**(b) The dominant closure rests on a stale baseline that a later run contradicts - and in the direction
that *diminishes* the finding.** `:983-990` reports `ab_attn_decode.py` on tinyllama as *"serial 44.22 ms,
split (shipped) 41.61 ms … 2.86 ms exposed"*, and `:988`, `:1017` then call attention *"3.5x the row's
0.80 ms gap"* and the lever for the row. But `supported-models.md:130-141` (the section that documents the
shipped `SPLIT_DECODE` path this A/B toggles) measures the shipped arm at **1.200 ms of attention for 8
calls**, and `attn-port/FINDINGS.md:150-163` records that the same `SPLIT_DECODE` wall A/B ended
`VERDICT: INCONCLUSIVE, NOT APPLIED` with split arms spanning 175.10-279.76 ms. So the 44.22 -> 41.61 pair
is either a different instrument, a different tree, or a thermal artefact, and the document does not say
which; the f32-parallel *step* it reports is 2.5% of the *step* only if the arms are ~44 ms, which no
other tinyllama artefact shows (steps are 37.55-37.95 ms across every 2026-11-29 report).

**(c) `:1041-1043` applies M388 to the *other* axis and gets the sign wrong for its own claim.**
`:1041-1042`: *"V-side hoist for nh==8: the K-side equivalent was flat (M388) for a mechanism that applies
identically"* - and then `:1047` is a section reporting the V hoist as a measured **+0.59% (3/3)**. Two
sections, one mechanism, opposite conclusions, in the same file. The document's own answer is `:1047`, and
the logic that the mechanism "applies identically" is the specific inference M388 refutes: a redundancy
visible in the source is not one in the machine, and here it was a real redundancy *only* for V.

---

## P3 - qwen3-06b's "visible-and-rejected" argmax is still described as the plan

`## qwen3-06b's argmax...` (`:874-889`) is the document's most confident section: *"the decode timeline
puts `rockchip_logits_argmax_7_151936` at **0.253 ms** - essentially the whole gap"*, *"Splitting columns
… should take it to ~65-80 us, saving ~175 us"*, *"Even at 65 us it leaves ~85 us short"*. Three problems:

- **That timeline figure was the one used to open the lever, and two later in-model campaigns measured
  the same class flat.** The argmax is on the qwen2-05b row too (`:441`, 129.8 us/call at one-op-per-
  segment) and the census at `:542` prices qwen3-06b's whole non-submit column at 3.02 ms against a
  0.251 ms gap - so 0.253 ms being "essentially the whole gap" requires the argmax to be the one class in
  the residual that is fully exposed, which is exactly the assumption M366 and M386 warn against. The two
  campaigns in question are on the same family of kernels (`mistake.md` M386: a block split "gave the
  identified cost of the argmax" flat, prefill worsened, reverted; M387: rope removal bought 0.12 ms of a
  0.88 ms timeline sum). Neither is cited here, and both are in the tail the plan's method section tells
  the next reader to follow.
- **The 0.251 ms gap is now inside the row's own spread.** `qwen3-06b-normfuse-cert` reads
  40.2321/39.3405/40.1885, i.e. 24.82-25.42 ms steps - a 2.2% spread whose width (0.54 ms) is **2.1x the
  gap**. The plan's own rule (`:40-41`) admits that a result "inside that row's 1.5% trial spread" is
  parity-in-band; with 2.2% measured on the current run, 0.251 ms (1.01%) cannot be resolved on this
  protocol without paired ABBA, and the document does not say so.
- **The published reference cell is the one the repo says not to trust.** `:274-288` and
  `supported-models.md:1666` record that *"the published RKLLM table is optimistic by ~3.5% prefill and
  ~5.6% …"*, and for this row `mistake.md` M272 records that the published 40.48 is **faster than every
  arm the reference's own later 3+3 measured (37.68-38.04)**, i.e. our 40.07 is ahead of all five of its
  candidates. The plan uses 40.48 as the gap without that caveat, and `:3` describes the row as
  "reachable" on the strength of it.

---

## P4 - the reference live-run artefacts do not support the reference numbers the plan uses

`:955-976` is built on one probe (`ref-qwen2/prefill-submits/probe.py`) with three trials, and the plan
generalises 127 submits/token and 24 prefill submits to *"the reference"* and then to tinyllama's gap. The
artefacts that actually reproduce the reference engine on this board are **three (five with qwen25-15b
and dsocr): on every one, decode is far below the published cell and submit counts are larger than the
probe's:**

| model | live `api_report.json` decode tok/s (trials) | published cell | live TTFT | live submits/request | artefact |
| --- | --- | --: | --: | --: | --- |
| tinyllama | 25.407 / 25.387 / 25.440 | 27.04 | 212.7 | 7190 | `onpu-tinyllama-live/` |
| qwen3-06b | 21.462 / 21.479 / 21.486 | 40.48 | 248.4 | 5047 (40 tokens) | `onpu-qwen3-06b-live/` |
| gemma4-e2b | 10.987 / 11.150 / 11.088 | 11.37 | 461.7 | 17830 | `onpu-gemma4-live/` |
| qwen2-05b | 48.901 / 48.863 (median of 10) | 48.78 | 103.3 | 8152 | `ref-qwen2/api-repro/` |

Only qwen2-05b reproduces (`:362-378` is correct and is the strongest page in the document). For
tinyllama the live engine is **25.41** against our 26.47 - we are **ahead of the reference as it runs
today on this board**, exactly the situation `:25-26` describes for the published 27.04 and refuses to
resolve, and every gap in the section below `:978` is a gap to a cell the same board does not produce.
For qwen3-06b the live engine is **21.48**, less than half the published 40.48 - which is `mistake.md`
M377's exact pattern (a published cell traced to an HTTP-API run of a different configuration) applied to
a row the plan calls reachable. The plan does not mention or reconcile any of these.

Also unstated: the live runs use `temperature 0.6` and the reference's own sampling (`options` in each
`api_report.json`), the published protocol is `temperature 0`, and the live probe pins nothing on the
probe side. Their decode rates are therefore a different measurement of the engine, not necessarily a
slower engine.

---

## P5 - internal contradictions in the same file (fast fixes, no evidence needed)

| # | location | claim A | claim B | measured/derivable |
| --: | --- | --- | --- | --- |
| 1 | `:1041-1043` vs `:1047-1059` | V hoist for nh==8 is closed by the K hoist's flat mechanism | V hoist is +0.59%, 3/3 | B is the measurement; A must go |
| 2 | `:58` vs `:30` vs `:212` | tinyllama 0.945, qwen3-06b 0.945 | qwen3-06b 0.385 | 0.799 and 0.251 |
| 3 | `:3` | state is 8/12 at `dd0e04d79` | three later commits landed (`f3d8c17d4` is the V hoist) | the header is 7 commits stale; also `:3` says "no row closed" while `:1047` says the V hoist does not flip the row - consistent, but the state line should say so |
| 4 | `:67` vs `:796-872` | "device at 1.94 TFLOP/s against a 6 TOPS recipe ceiling" | `supported-models.md:4079` "32% of 6 TOPS" | same number, two different denominators (a TOPS and a TFLOP/s are not interchangeable at 1:1) |
| 5 | `:1017` | attention is ">= 2.86 ms exposed against a 0.80 ms gap" | `supported-models.md:130` attention is 1.20 ms/8 calls in the shipped arm | 2.86 is an *A/B delta*, 1.20 is an *in-model cost*; the plan uses the delta as if it were the cost |
| 6 | `:67` | prefill gap 73.9 ms, "the only paths that move it are structural" | `supported-models.md:4148` attention is 15% of prefill and has no cross-query reuse | attention is a path that moves it and is not mentioned |
| 7 | `:90-91` | "Enumerate every artifact directory matching a model before saying a cell cannot be reproduced" | `:16` says qwen3-06b "cannot be settled from the archive" while `onpu-qwen3-06b-live/` exists | the rule is stated and then not followed one section above |

---

## P6 - provenance: numbers in these rows whose artefact I could not find

| claim | where | what I checked | status |
| --- | --- | --- | --- |
| `qwen3-06b` "step 25.088, 39.86 tok/s" | `:30-34`, `:3` | `qwen3-06b-headchain` = 25.0588/39.9068; `qwen3-06b-normfuse-d` = 24.9545/40.0728 | **neither matches**; 39.86 and 25.088 are not in any report on disk |
| `qwen2-05b` "46.44 -> 47.52" | `:4` | `qwen2-05b-headchain` = 47.6166, `qwen2-05b-headchain-cert` = 47.7086; the 46.44 baseline is in `supported-models.md:5205-5209` | 47.52 is **superseded** by 47.71; the plan quotes the older certified value |
| `qwen3-06b` "fp16 arm's unrecovered shortfall 0.240 ms; saves 0.39 where the pooled bench predicts 0.63" | `:36`, `:48` | no artefact named, no file found | **unprojected and unreproducible** as written; it is one of the three terms summing to the row's gap |
| `gemma4-e2b` "m=128 n=12288 k=1536 is 1.94 TFLOP/s at 7.6 GB/s" | `:67`, `:865`, `:1037` | `supported-models.md:4079-4101` | real, but the document must cite `probe_our_shape.py` rather than the `CALL_TRACE` table it sits next to |
| `tinyllama` "attention 2.86 ms exposed" | `:987`, `:1017` | `supported-models.md:130`, `attn-port/FINDINGS.md:150-163` | contradicted by an in-tree measurement of the same class; needs the arm/tree/temperature stated |
| `tinyllama` "22 x 21 us = 0.46 ms" | `:903` | `:974` kills it in the same document, `:940-953` kills it earlier | a **retracted** projection still used as a term in a live gap budget at `:903` |
| `tinyllama` "submit floor 89" vs 90 submits/token measured | `:891` | `tinyllama-ktiles`: `npu_linears` 89, `decode_per_token` **90** (head + 89 Linears) | the "floor" is one short; harmless to the conclusion but it is the kind of count M283/M288 warns about |
| `gemma4-e2b` generated ids | any parity use | `gemma4-tile8`: all 3 trials `[101] x 63` | degenerate fixture; M247/M249 says the id gate proves nothing on beta-toggle, though gemma4-e2b is not beta - still, do not cite "ids identical" for this row |

---

## Prioritized corrections

Ordered by how much of the plan's conclusion changes.

1. **Rewrite the gemma4-e2b section for the column that is actually behind.** Delete the decode-gap
   framing (`supported-models.md:3574`, `:3590`, `:3596`); state decode is -0.49% (11.3146 vs 11.37,
   resolution 0.431 ms)
   and the row's only gap is prefill. Provenance: `gemma4-tile8/report.json`,
   `pinned_table.py` output, `supported-models.md:1735-1755`.
2. **Delete `:1045`** ("no lever ... for the four trailing rows") and **`:1041-1043`** (V hoist closed).
   Replace with: prefill attention (93.4 ms, 15%, 144 us/query, no cross-query reuse) is the one measured
   prefill class on the row and it is unopened; cite `supported-models.md:4148-4159`.
3. **Re-provenance the 1.94 TFLOP/s / 7.6 GB/s** to `supported-models.md:4079-4101`
   (`probe_our_shape.py`), and delete the inference that the `CALL_TRACE` submit column (2,497 us) is a
   device time - it is 1.94 GFLOP/s if taken literally.
4. **Reconcile the reference basis per row.** For tinyllama and qwen3-06b, the live engine on this board
   reads 25.41 and 21.48 tok/s; the published cells are 27.04 and 40.48. Until the plan says which cell it
   is chasing and why, `:978-1018` and `:874-889` are sizing levers against unverified targets
   (`mistake.md` M272, M377).
5. **One gap number per row.** tinyllama 0.799, qwen3-06b 0.251, qwen2-05b 0.460, gemma4-e2b 0.431 (ms);
   delete 0.945, 0.385, 0.544 and every derivation built on them (`:212`, `:257`, `:550`, `:604`).
6. **Re-state qwen3-06b's status as parity-in-band, not "reachable".** 0.251 ms is 1.01% and the row's own
   current run spreads 2.2% (`qwen3-06b-normfuse-cert`, 39.34-40.23 tok/s). Either run the paired ABBA or
   call it in-band; `:3`, `:28`, `:40-41` currently say both things at once.
7. **Fix the qwen2-05b certified value and its baseline.** `:4` quotes 47.52; the artefact is 47.71. And
   `:15` still says qwen2-05b "not yet run" while `:362-378` reports the reproduction - the Phase 0 table
   is stale relative to the body.
8. **Remove the retracted 0.46 ms from the tinyllama gap budget** at `:903`, which `:974` already
   retracts in the same file. Per the repo rule, delete the superseded text rather than leave both.
9. **State the temperature band with every gap.** tinyllama's rows live in 68-70.2 C while the certified
   band is 67.5-70.2 C and the V-hoist run reads 67.5-69.3 C; gemma4 has three pinned artefacts
   (592.2 / 595.0 / 553.0 ms) spanning 39 ms of prefill at identical argv, so its gap cannot be quoted to
   0.1 ms without the band. The plan quotes `pinned_table.py` bands nowhere.
10. **Re-point the code/docs cite at the file that is now authoritative.** `extra/rockchip/bench_llm.py:302`
    says "see plan-to-parity.md", and the file's content has been replaced; if the replacement no longer
    carries the decode-timeline note the comment refers to, fix the comment. A cite that resolves to a
    document with different content is the stale-note failure in its purest form.

---

## What is right and should not be touched

- `:362-378` (qwen2-05b reproduction): submit count 8152 matching exactly, 48.863 vs 48.78, is the best
  provenance in the document and the only row whose published cell the board reproduces.
- `:307-328` (the manifest does not reproduce) and `:346-360` (checkpoint difference is metadata only,
  0.0021% of bytes) are correct and well-evidenced.
- `:891-938` (tinyllama submit floor, and the 0.08 ms ceiling of a standalone pack kernel) is the
  document's cleanest negative result: it prices the alternative before building it and M380 confirms it.
- `:1023-1038`'s *conclusion about the recipe* (m=128 at k<=2048 is intended, `banks = 12` legal) is
  correct; it is the device-time premise attached to it that is not.
