# Evidence audit — FINDINGS K-split / certification sections and the 158.021 claim

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Adversarial, read-only audit. HEAD `cab1b9e56`. No NPU benchmark run, no `tinygrad` import, one
file written (this report). Working-tree `extra/rockchip/kernels/npu/npu_linear.py` is dirty
(`K_SPLIT_DEPTHS={9216}`, `PAYLOAD_REUSE=False`) and was read only for what it proves about `HEAD`.

Verdict summary: **the 158.021 number itself reproduces from its committed artefacts and the code
config is what the commit message says. The surrounding evidence chain is not what the documents
claim.** Two items are severe: the K-split's "four levels of byte-equality" and "identical step-1
hash across two deliveries" have no artefact anywhere in the tree, and the K-split section still
says the in-model gate fails while the 158 result was produced with the fused path running the same
code the K-split hook hangs off. The 158 run also has no valid control.

---

## Findings

Severity: **CRITICAL** = a conclusion rests on an unverifiable claim; **HIGH** = a document states
something a committed artefact contradicts; **MEDIUM** = arithmetic or provenance defect that does
not change a conclusion; **LOW** = wording/path/hygiene on an otherwise correct claim.

| # | location | defect | conflicting values | settling artefact | severity |
| --- | --- | --- | --- | --- | --- |
| F1 | `FINDINGS.md:587-596` | **The four-level byte-equality table has no artefact in the tree.** No script, log or JSON produces any of its four rows; the only files that assert them are prose (`FINDINGS.md`, `k-split/gate.md`, `gap-causes.md`). `grep -rln "int32 planes A+B\|byte-equal vs single tile\|max int diff"` returns exactly three `.md` files. There is no `extra/rockchip/` harness for the K-split (`ls extra/rockchip \| grep -i ksplit` is empty). | table asserts "byte-equal, `max|diff| 0`" x4; `k-split/gate.md:8-9` carries the *same* two assertions as an unlabelled code block with no command | none — no log exists; the nearest dated run for the programmatic pair is `ref/fused.json` `created_utc 2026-11-21T09:26:22Z` (kernel level only) | **CRITICAL** |
| F2 | `FINDINGS.md:599` | **"the same step-1 hash (`129ea1d67ba5ba6d`) and abs-sum (379552) for two different deliveries" has no artefact.** `grep -rn 129ea1d` over the whole tree returns **this one line and nothing else** — not a log, not a JSON, not a notebook. Neither `k-split/gate.md` nor `gap-causes.md:73-75` (which repeats the claim as "the same signature across two different deliveries") carries the hash. The gate is the highest-stakes claim in the section and it is cited twice from prose only. | the claim exists in `FINDINGS.md` only; `k-split/gate.md` records the *same* step (`abs-sum 379552 vs 381441, max 19.0205 vs 18.5246`) without any hash, so "two deliveries" is not evidenced even by the section's companion file | `docs/rknpu/results/k-split/gate.md:24` (the one K-split in-model result that exists); `grep -rn 129ea1d` (returns 1 line) | **CRITICAL** |
| F3 | `k-split/gate.md:24-29` | **The "second delivery" failure and the shipped code disagree on what was tested.** `gate.md` records the failure with `K_SPLIT_4096 = True` — i.e. the split driving the whole model — and attributes it to a *second captured program* (`_fused_split_pair` is described as "one C function" at `npu_linear.py:1000` but `gate.md:28` calls the same code "the second program … inside the `@function` capture"). Then `gate.md:29` labels that mechanism "Unverified hypothesis, stated as one", and `gate.md:37` says the follow-up (fold into one PROGRAM) has **not** been done. `FINDINGS.md:594-601` nevertheless reports the fold as a completed byte-equal level and as a *tested delivery*. | `gate.md`: fold **not yet done**, mechanism **unverified** | `FINDINGS.md`: fold **done and byte-equal**, tested as delivery #2 | `k-split/gate.md:35-38` ("## Next … Fold the sum … then re-gate"), mtime 17:34 vs `FINDINGS.md` edit 18:04 | **HIGH** |
| F4 | `FINDINGS.md:598-602` vs `588-589` | **Internal contradiction: split-on is reported as byte-identical to split-off (rows 1-4) and as diverging in-model.** The section concludes "Identical output across deliveries means … it is how the model uses the split path", but if the split path were byte-identical end to end there would be nothing for the model to "use" differently. The missing middle is stated nowhere: rows 1-4 are whole-kernel comparisons at synthetic activations; the in-model run compares a re-wired `ffn_down` (different call sites, different payload reuse, different capture graph). The document presents four passing levels and one failing gate with no mechanism connecting them. | "byte-equal" (levels) vs "GATE INVALID" (in-model) with no intermediate test named | none | `FINDINGS.md:583-607` as a whole | **HIGH** |
| F5 | `FINDINGS.md:592` | **`k_offset=4096, stride 9216` is not exercised by the shipped split path.** At `HEAD:extra/rockchip/kernels/npu/npu_linear.py:1143-1156` the paired path is gated on `part.shape[0] == 1` (decode only), so it pairs `entries[i]` at `k_offset=pk` with `entries[i+1]` at `pk+2048`. A `k_offset=4096` call is the **second** 4096-deep tile of `ffn_down` (shape `2560x9216`, tiles at k=0/4096/1024), not a split. The split's own second half is at `k_offset=2048`, stride 4096. So the row that is claimed as the "fp32/fp16 × k_offset" proof tests a different offset than the code uses. | level-2 offset **4096**, stride **9216** vs shipped split offsets **0/2048**, stride **4096** | `git show HEAD:extra/rockchip/kernels/npu/npu_linear.py \| sed -n '1143,1160p'` | **HIGH** |
| F6 | `FINDINGS.md:593` | **"whole `NPULinear`, split on vs off, 2560x9216 … (3 -> 5 tiles)" cannot be the split's effect.** `K_TILE = 4096` (`npu_linear.py:27`), so `2560x9216` is already **3** k-tiles (4096/4096/1024) unsplit. Splitting only the full 4096-deep tiles gives 2+2+1 = **5**, which matches — but the same test at `HEAD` also inflates submit count for the *whole* model. The row is a tile-count consistency check, not a parity check, and it is not explained as such. | "3 -> 5 tiles" presented as evidence of byte-equality | `npu_linear.py:27` (`K_TILE = 4096`); arithmetic 9216 = 4096+4096+1024 | **MEDIUM** |
| F7 | `FINDINGS.md:604` | **The 4.58 ms arrived by two routes that disagree with each other.** The section now prices the split at "96 calls x 47.7 us = 4.58 ms" (401.4 − 353.7, the call-weighted mean). `gap-causes.md:55` prices the *same* row at "**+4.58** (65×53.5 + 31×35.4)" (401.4 − 347.9 / − 366.0 per reference domain). Two different arithmetic giving the same 4.58 by coincidence. `refuted-levers.md:40,49` and `M133` both say **4.61** (96 × 48), a third value for the same quantity. | **4.58** (×2, different arithmetic) vs **4.61** (×2 documents) | `gap-causes.md:51-55`; `refuted-levers.md:40,49`; `mistake.md:2992` | **HIGH** |
| F8 | `gap-causes.md:94-99` | **The arithmetic-to-153 is now outdated and silently double-counts nothing but states a stale base.** It reads "certified now — **159.295**" and steps down to 153.2. The measured current value is **158.021** (`steady-fused2`), 1.27 ms lower, so the "needs ~0.3 of the lm_head row" line is overstated by exactly the grouping win already banked. `gap-causes.md:17` (header table) also still says `159.295`. The "Measured after the two groupings" table at `gap-causes.md:105-115` *does* carry 158.021, so the file states two current values. | **159.295** (lines 17, 96) vs **158.021** (lines 105-115, `plan.md:4-6`) | `docs/rknpu/results/steady-fused2/report.json` `median_decode_ms 158.0208` | **HIGH** |
| F9 | 158 evidence chain, control arm | **The "same-session control" is invalid and the paired claim depends on it.** `steady-nofuse2` `valid: false`, `trials[0].problems = ["temperature at/over 75 C thermal trip", "temperature outside declared band"]`. The document handles this honestly (`gap-causes.md:109-119` quotes both -1.27 vs 159.295 and -1.72 vs the two clean trials), but no *valid* control exists: `steady-fused` (160.6) is also `valid: False`, and there is **no** `steady-nofuse` directory at all. So the only certified paired comparison for the 158 change has a one-tripped-arm control, and the ABBA whose absence `a35222127` admits ("unmeasured: no ABBA or 3+3 yet") was never replaced by one — `steady-fused2` is a 3+3, not an ABBA. | -1.27 (vs certified, different session) vs -1.72 (vs 2 clean control trials) | `steady-nofuse2/report.json` `valid`, `trials[0].problems`; `ls docs/rknpu/results \| grep steady` | **HIGH** |
| F10 | `steady-fused2` vs code config | **The committed config matches the commit message, and the reports' `head` is behind the reports' own existence.** Both reports say `source_before.head = 5277de787…` (18:11). Commit `d202882f6` (18:23) carries the grouping numbers and `cab1b9e56` (18:42) carries the JSONs, so `HEAD` moved twice after the runs — that is correct and *not* a defect (the reports record the tree they ran). Verified against `git show HEAD:extra/rockchip/kernels/npu/npu_linear.py`: `FUSE_GATE_UP = True` (L981), `FUSE_QKV_GATE_AB = True` (L985), `K_SPLIT_4096 = False` (L993), `PAYLOAD_REUSE = True` (L966). **No mismatch.** The one gap: neither report records the *value* of those four constants — `replay` carries only `built/calls_c/calls_py/fell_back/segments` and `trials[].decode` only submits/tasks/timing. Config identity rests on `source_before.tracked_diff_sha256` plus `head`, i.e. on git, not on the artefact. | commit message "FUSE_GATE_UP/FUSE_QKV_GATE_AB on, K_SPLIT_4096 off, PAYLOAD_REUSE on" vs report body (silent) | `git show HEAD:extra/rockchip/kernels/npu/npu_linear.py` (matches); `steady-fused2/report.json` (does not self-certify) | **MEDIUM** |
| F11 | `.gitignore:73` + `cab1b9e56` | **Only 7/245 JSON evidence files are committed; the 158 claim is 2 of them and is therefore safe, but its comparator set is not.** `git ls-files docs/rknpu/results \| grep '\.json$'` returns exactly `steady-fused2/report.json` and `steady-nofuse2/report.json`; `find docs/rknpu/results -name '*.json' \| wc -l` is **245**; `git ls-files --others --ignored --exclude-standard docs/rknpu/results \| grep -c '\.json$'` is **238**. Uncommitted and ignored: `steady-clean8` (the 159.295 base both the control and the gain are measured against), `steady-clean` (161.435), `steady-fused`, and `k-split/ref/fused.json` (the frozen gate reference). `k-split/ref/fused-decode.npy` *is* tracked while its `.json` metadata is not. | `.gitignore:73 docs/rknpu/results/**/*.json` vs a 245-file tree | `git ls-files` / `git ls-files --others --ignored` (counts above) | **HIGH** |
| F12 | `mistake.md:2986-3001` (M133) + `2986` header | **M133's 4.61 ms is superseded and its lesson is now self-defeating.** M133 says "At the measured 401.4 -> 353.4 us per call the lever is **4.61 ms**, 3.5x the figure quoted". `FINDINGS.md:604` says **4.58**. The same file then reports that 153.20 "cannot come from this item (159.295 − 1.3 = 158.0)" — and **158.021 is now the measured value**, with the split still unimplemented. The coincidence refutes M133's framing: 158.0 arrived from a different lever entirely (the two groupings), so "159.295 − 1.3 = 158.0, therefore not this item" was an invalid inference for a second reason beyond the wrong count. | **4.61** (M133, `refuted-levers.md:40,49`) vs **4.58** (FINDINGS, gap-causes) | `FINDINGS.md:604`, `gap-causes.md:55,99` | **HIGH** |
| F13 | `mistake.md` structure | **The ledger has 133 entries, not 134, and the newest entry does not mention the 158 result.** `grep -c "^### M[0-9]" mistake.md` = **133**; newline-terminated entries end at **M133**. `grep -n 158 mistake.md` returns one line (M133's own "158.0" coincidence). The 158 measurement landed at 18:17-18:23, after the ledger's last edit, so the ledger's most recent entry (M133) predates the session's first wall win and **no entry records what that win corrected**. `mistake.md:3004` also says "The ledger reached 127 entries (132 with M128-M132)" — a third entry count. | claimed **134** (task/framing) vs actual **133**; text says **127/132** | `grep -c` / `grep "^### M[0-9]" \| tail` | **MEDIUM** |
| F14 | `mistake.md:2889-2920` (M128) | **Still accurate and now stale in one direction only.** M128 established that the fused gate/up is `18432` for this model and that prefill runs. That is what `a35222127` implemented (`FUSE_GATE_UP = True`, width 18432) and what `steady-fused2` measures at 128 submits/token fewer. M128's "the lever was rejected twice on a mechanism absent from the code" is confirmed. No defect — but M128 has no follow-up recording that the lever is now shipped, so a reader of the ledger alone would still think it rejected. | n/a | `git show HEAD:extra/rockchip/kernels/npu/npu_linear.py:979-981` | **LOW** |
| F15 | `plan.md:1-10` | **Correction that outlives its own rationale.** `plan.md` correctly headlines 158.021, but describes 159.736 as "a same-session control" without saying it is `valid False`. `gap-causes.md:109` does say so. A reader of `plan.md` alone concludes the control was clean. | plan.md "same-session control" vs `valid: false` | `steady-nofuse2/report.json` | **MEDIUM** |
| F16 | `FINDINGS.md` section title (`:583`) | **The title still names the K-split as the last state of the document.** `### K-split for depth 4096: arithmetic proven, in-model gate still failing` is the file's final section and was last edited at 18:04, before the 158 run. `FINDINGS.md` therefore ends on a failing lever with no section recording that the same code path now runs 158.021 with the fused groupings on. `plan-findings-audit.md` already flagged an earlier version of this shape (A1). | file ends at "in-model gate still failing"; production is 158.021 | mtimes: `FINDINGS.md` 18:04, `steady-fused2` 18:17 | **MEDIUM** |
| F17 | `FINDINGS.md:550-551` | **"NPU-busy 543.9 us/submit" is not derivable from any committed file.** `steady-nofuse2/report.json` gives `submit_ms 8994.1` over `16317` submits = **551.2 us/submit**, and `steady-fused2` gives **698.0 us/submit**. 543.9 may come from the older `steady-census-split.log` shape run, but no JSON in the tree reproduces it. | **543.9** (FINDINGS) vs **551.2** (nofuse2, same 259-submit route) vs **698.0** (fused2, 203-route) | `steady-nofuse2/report.json` `trials[0].decode.submit_ms/submits` | **MEDIUM** |
| F18 | `refuted-levers.md:49` | **K-split still listed under "Re-opened" with an unfinished state, contradicting its own table row 40.** Row 40 says "do not cite this row against that one" and prices 4.61; row 49 says "**proven byte-equal, not yet wired**" and prices 4.61 again, citing M133. Both predate the 4.58 correction and neither records the in-model gate failure (#F2), so a reader of `refuted-levers.md` sees no gate status at all. | **4.61** (x2) vs **4.58** (FINDINGS) | `FINDINGS.md:604` | **MEDIUM** |
| F19 | `decomposition-vs-ref.md:251` | **Still carries the 353.7 mean as the reference rate for a single row.** `\| 2560×4096, 96 calls \| 38.54 (401.4 µs/call) \| 33.96 (353.7 µs/call) \| +5.72 \|`. The arithmetic defect was already recorded by `shape-table-audit.md:29` (`96 × 353.7 = 33.96` holds, `96 × 347.9 = 33.40` does not) and is not fixed; the file has not been touched since. The 5.72 here is a fourth value for the row that FINDINGS/refuted-levers price at 4.58/4.61. | **+5.72** (decomposition) vs **+4.58** (FINDINGS, gap-causes) vs **+4.61** (refuted-levers, M133) | `decomposition-vs-ref.md:251`; `shape-table-audit.md:29` | **MEDIUM** |
| F20 | `FINDINGS.md:557` re-derivation | **The 4.58 itself re-derives, with one caveat.** 65 × 347.9 + 31 × 366.0 = 22.6135 + 11.345 = **33.9585 ms**; ours 96 × 401.4 = **38.5344 ms**; delta **+4.5759 → 4.58**. ✓ The 65/31 split and the 96-call count match the census (`decode-sublimits.md:113` = 96 `2560_4096`; `gap-causes.md:51-54` gives 65/31). The caveat is that 65/31 are *reference* counts across two IOMMU domains and 96 is *ours*; 65+31 = 96 matches the reference's 96 of that shape within its 203 submits, and our 96 is within our 259, so the row is reconciled across two different partitions (see `shape-table-audit.md:41`). The number is arithmetically sound and provenance-sound; it is not a like-for-like gain. | n/a — **claim verified** | `gap-causes.md:51-55`; `decode-sublimits.md:113` | **LOW** |

---

## What verified clean

| item | result |
| --- | --- |
| `git show --stat cab1b9e56` contains both report JSONs | **yes** — `docs/rknpu/results/steady-fused2/report.json` (+7340), `docs/rknpu/results/steady-nofuse2/report.json` (+7297) |
| `HEAD:extra/rockchip/kernels/npu/npu_linear.py` config | **`FUSE_GATE_UP = True`** (L981), **`FUSE_QKV_GATE_AB = True`** (L985), **`K_SPLIT_4096 = False`** (L993), **`PAYLOAD_REUSE = True`** (L966) — the commit message is accurate |
| `steady-fused2` `valid` / `problems` | `valid: true`, `problems: []`, every `trials[i].problems: []`, 3/3 |
| `steady-fused2` submits | 12,789 = 12,789/63 = **203.00** exactly; `--expect-submits 203`; `replay_fallbacks 0` |
| `steady-fused2` trials | 158.021 / 158.140 / 157.860; median **158.0208** |
| `steady-fused2` provenance | `source_before == source_after` (full dict equality, True); `head 5277de787`; `tracked_diff_sha256 e3b0c442…` = sha256 of empty string, i.e. clean tree |
| `steady-nofuse2` | `valid: false`; `trials[0].problems = ["temperature at/over 75 C thermal trip", "temperature outside declared band"]`; 16,317 = **259.00** per token; `--expect-submits 259` |
| 4.58 arithmetic | 65×347.9 + 31×366.0 = 33.9585; 96×401.4 = 38.5344; **Δ = 4.5759** ✓ |
| "32 calls" / "1.0-1.4 ms" / "not bitwise" / "blocked" | **no live document still asserts any of these for the K-split.** `decomposition-vs-ref.md` has no K-split paragraph; `refuted-levers.md:40` explicitly says "do not cite this row"; `plan.md` has no K-split claim; FINDINGS corrected 32 → 96 and 1.3 → 4.58. What *is* stale is the opposite direction — see F3/F16. |
| `mistake.md` M1-M133 numbering | contiguous, 133 entries, no gap |

---

## Ranked work list

1. **Re-run the K-split in-model gate and save the log, or delete `FINDINGS.md:598-602`.**
   The entire "in-model it still fails" conclusion, including the hash `129ea1d67ba5ba6d` and the
   "two deliveries" claim, is prose. Run `decode_gate --route logits --bitwise` against
   `k-split/ref/fused.json` with `K_SPLIT_4096 = True` and `stdbuf -oL … 2>&1 | tee
   docs/rknpu/results/k-split/inmodel-gate.log`, and keep the log whether it passes or fails. Until
   that file exists the section is unchecked. *(F1/F2)*

2. **Record each of the four "byte-equality levels" with the command that produced it, or drop the
   levels that were never run.** Levels 1-2 have a plausible artefact (`ref/fused.json`,
   09:26:22Z); levels 3-4 have none and level 3 cannot be the split's effect as described
   (`3 -> 5 tiles` is `K_TILE = 4096` arithmetic). One table row = one saved log. *(F1/F5/F6)*

3. **Reconcile `k-split/gate.md` with `FINDINGS.md:583-607`.** Today they disagree on whether the
   single-PROGRAM fold happened (`gate.md:35-38` "Next", `FINDINGS.md:594` "byte-equal"). Fix the
   one that is wrong and date-stamp neither — say which artefact settles it. *(F3/F4)*

4. **Give the 158 result a valid control.** Re-run the control arm (`--expect-submits 259`, no
   groupings) with a band that starts below the 75 C trip, or label `steady-fused2` as
   unpaired-but-certified and quote **only** 158.021 ± its own spread, deleting the -1.72 figure.
   The current text quotes both and lets the reader pick. *(F9)*

5. **Unify the K-split's price at one value across four files.** 4.58 (FINDINGS, gap-causes) and
   4.61 (`refuted-levers.md:40,49`, `mistake.md:2992`) and 5.72
   (`decomposition-vs-ref.md:251`) are three prices for one row. Pick the per-domain arithmetic
   (`65×53.5 + 31×35.4 = 4.58`) and propagate, or pick `96×48` and propagate; do not keep both.
   *(F7/F12/F19)*

6. **Update `gap-causes.md`'s "arithmetic to 153" table to start from 158.021.** It states 159.295
   at line 17 *and* 158.021 at line 105. Overwrite the 159.295 base and recompute the lm_head
   residual (`4.82` remaining, not `~0.3`). *(F8)*

7. **Commit the comparator artefacts, or state that the 158 claim is self-contained.** `steady-clean8`
   is the base of the -1.27 gain and is ignored; so are `steady-clean`, `steady-fused` and
   `k-split/ref/fused.json`. Force-add at minimum `steady-clean8/report.json` and
   `k-split/ref/fused.json` (238 JSONs are ignored, 2 tracked). The 158.021 median does not depend
   on any of them; the *gain* does. *(F11)*

8. **Add the missing ledger entry (it would be M134) recording what the 158 run corrected, and
   retract M133's 4.61.** M133's "3.5x the figure quoted" remains right; its 4.61 and its
   "153.20 cannot come from this item" inference are both now wrong, and the latter is wrong for a
   reason M133 does not state (158.0 arrived from the groupings). M128 stays accurate but should
   note the lever is shipped. *(F12/F13/F14)*

9. **Make the report self-certify its config.** `bench_replay_c.py` should write the four
   `FUSE_*` / `K_SPLIT_4096` / `PAYLOAD_REUSE` values into `report.json`. Today the config identity
   rests on `tracked_diff_sha256` + `head` being read by a human against `git show` — which worked
   here, but is the same class of gap as M72's "a driver asserts its own config". *(F10)*

10. **Fix `FINDINGS.md:551`'s 543.9 us/submit.** It does not reproduce from any committed JSON; the
    committed 259-route figure is 551.2 and the 203-route is 698.0. Either cite
    `steady-census-split.log` explicitly with its date, or replace with the value the nearest
    committed report gives. *(F17)*

11. **Make `plan.md`'s status paragraph say the control is `valid False`.** One clause. *(F15)*

12. **Add a closing section to `FINDINGS.md` recording 158.021 and its config.** The file currently
    ends on "in-model gate still failing", which was the state before the run it documents next to.
    *(F16)*

---

## Exact lines quoted

`FINDINGS.md:587-596`
```
Verified byte-identical at four levels:

| level | result |
| --- | --- |
| two `raw_out` plans + numpy sum, 2560x4096 | `max int diff 0`, byte-equal |
| fp32 and fp16 activation, `k_offset=4096`, stride 9216 | byte-equal, `max|diff| 0` |
| whole `NPULinear`, split on vs off, 2560x9216 | byte-equal, `max|diff| 0` (3 -> 5 tiles) |
| single C program (two submits + sum dequant) | byte-equal, `max|diff| 0` |
```

`FINDINGS.md:598-602`
```
**In-model it still fails.** `decode_gate --route logits --bitwise` against the frozen 159 reference
returns `GATE INVALID`, with the same step-1 hash (`129ea1d67ba5ba6d`) and abs-sum (379552) for two
different deliveries (a second captured program, then a single C program). Identical output across
deliveries means the divergence is not delivery or a race: it is how the model uses the split path.
`K_SPLIT_4096 = False` in the shipped tree.
```

`FINDINGS.md:604`
```
Value when it lands: 96 calls x 47.7 us = **4.58 ms**, not the 1.0-1.4 ms previously priced from a
```

`k-split/gate.md:24-29`
```
| `K_SPLIT_4096 = True` | **GATE INVALID** | step 1 abs-sum 379552 vs 381441, max 19.0205 vs 18.5246 |

So the additions are inert when off, the reference is valid, and the mismatch belongs to the split
path. The kernel is bit-exact, therefore the difference is in how the second program is delivered
inside the `@function` capture: the dequant's params block is a raw CPU BUFFER whose content is the
plane addresses, and replay substitutes buffers by slot. Unverified hypothesis, stated as one.
```

`k-split/gate.md:35-38`
```
## Next

Fold the sum into `_fused_source` (one PROGRAM, one params block, two submits) rather than a second
captured program, then re-gate against `ref/fused.json` before any timing.
```

`gap-causes.md:51-55`
```
| ref `ROCKCHIP:…_2560_4096` | 65 | **347.9** | 22.61 |
| ref `ROCKCHIP:1:…_2560_4096` | 31 | **366.0** | 11.35 |
| ref total | **96** | 353.7 (mean) | **33.96** |
| ours | **96** | **401.4** | **38.54** |
| **delta** | | | **+4.58** (65×53.5 + 31×35.4) |
```

`refuted-levers.md:49`
```
| K-split at k=4096, shared scale | **proven byte-equal, not yet wired** | int32 plane sum equals the single tile exactly (max diff 0); the reference runs the same shape at 347.9 us against our 401.4, so 96 calls x 48 us = **4.61 ms** (`mistake.md` M133) |
```

`decomposition-vs-ref.md:251`
```
| **`2560×4096`, 96 calls** | **38.54** (401.4 µs/call) | **33.96** (353.7 µs/call) | **+5.72** |
```

`mistake.md:2992-2997`
```
to all of them. At the measured 401.4 -> 353.4 us per call the lever is **4.61 ms**, 3.5x the figure
quoted, and it is the single largest row in the 6.10 ms gap.

The wrong count was not an isolated slip: it was used in the same breath to conclude that 153.20
"cannot come from this item" (159.295 - 1.3 = 158.0) and to decline building it. One sum over the
census table would have contradicted it.
```

`gap-causes.md:96-99`
```
| certified now | — | **159.295** |
| `2560×4096` split (proven exact, gate pending) | −4.58 | 154.72 |
| gate/up `18432` | −0.71 | 154.01 |
| alpha/beta into `12352` | −0.5 | 153.5 |
```

`steady-nofuse2/report.json` (trial 0)
```
"problems": ["temperature at/over 75 C thermal trip", "temperature outside declared band"]
```

`git show HEAD:extra/rockchip/kernels/npu/npu_linear.py`
```
966:PAYLOAD_REUSE = True
981:FUSE_GATE_UP = True
985:FUSE_QKV_GATE_AB = True
993:K_SPLIT_4096 = False   # see `_fused_split_pair`; the eager bitwise test gates it
```

---

## Provenance legend

* **Measured / verified this session** — read from a file or command listed in the *settling
  artefact* column: `git show`, `git ls-files`, the committed report JSONs, `grep`.
* **Prose-only** — asserted in a document, no artefact in the tree (F1, F2, F5, F6). These are the
  findings that matter; everything else is a wording or arithmetic fix.
* **Not checked** — the four byte-equality levels were *not* re-run (no NPU benchmark, per the
  audit brief) and the in-model gate was *not* re-run. This audit establishes that no artefact for
  them exists; it does not establish that they are false.
