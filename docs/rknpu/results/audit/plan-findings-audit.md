# Audit: `plan.md` and `docs/rknpu/results/ref-kernels/FINDINGS.md`

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Read-only, adversarial audit. No NPU benchmark was run, `tinygrad` was not imported, and no
source-of-truth file was edited. Every figure below was re-derived from an artefact in the tree; where
a figure is not derivable from a named artefact, the finding says so.

Targets: `plan.md` (560 lines) and `docs/rknpu/results/ref-kernels/FINDINGS.md` (599 lines).
Artefacts consulted: `results/steady-clean8/report.json`, `results/steady-census-split.log`,
`results/steady-census.log`, `results/decomposition-vs-ref.md`, `results/steady-clean/report.json`,
`results/steady-bigpin/report.json`, `results/steady-split/report.json`,
`results/ref-profile/report.json`, `results/ref-kernels/report.json`,
`results/ref-kernels/per-call.md`, `results/threadsplit/ref-oracle.log`,
`extra/rockchip/kernels/npu/npu_linear.py`, `tinygrad/llm/kernels/replay_c.py`, `extra/rockchip/thread_split.py`,
`extra/rockchip/bench_llm.py`, `extra/rockchip/decode_measure.py`.

Tree state at audit time: `HEAD = 2d45afe3` (matches the report's `head`), **18 modified tracked
files**, tree-wide `git diff HEAD` piped to `sha256sum` = `5ab8dfc1…`, while the report records
`tracked_diff_sha256 = 14125e0e…`. `plan.md` itself is untracked.

Severity: **HIGH** = changes a conclusion or a decision; **MED** = misleads a reader or an optimiser;
**LOW** = citation/format defect that costs a reader time.

---

## 0. Certification integrity — what the artefact actually says

Verified directly from `results/steady-clean8/report.json`:

| field | value |
| --- | --- |
| `median_decode_ms` | `159.29513188888887` |
| trial `decode_ms` | `159.29513188888887` / `159.35003387301586` / `158.9100031904762` (159.30 / 159.35 / 158.91) |
| trial `problems` | `[]`, `[]`, `[]` |
| top-level `problems` | `[]` |
| `source_before` vs `source_after` | **identical dicts**; keys `head`, `python`, `backend`, `tracked_diff_sha256`, `untracked_sha256` (75 entries) |
| `head` | `2d45afe3bfc393de74411762da2e641fda292f58` |
| `tracked_diff_sha256` | `14125e0e108d65ae349f6cc04a37efcd2cea026de8c7f7e7377af0159301c899` |
| `thread_split_hits` | `{"E_8192_4": 1, "r_16_32_4": 2, "E_1024_4": 3, "E_8192_3": 2, "E_2_16_32_4": 2, "E_8_32_4_4": 1, "E_3072_3": 1, "E_16_64_4": 1}` — all eight |
| `settles` | recorded for trials 1–3 at 62.846 / 61.923 / 61.923 °C |

What `source_before == source_after` proves: **the tree did not change during the run**. What it
cannot prove: that the tree is unchanged *since*. Verified since:

- 15 of the 18 tracked files were last written **before** the report (mtime 16:07:55).
- `extra/rockchip/kernels/npu/npu_linear.py` was written at **17:11:09** and `mistake.md` at **17:08:35** — after
  the report. The `npu_linear.py` delta adds `pack_weight_int8_ktiles`, `_dequant_sum_source` /
  `_dequantize_sum`, `TASK_PARTS`, `_task_parts`, `payload_stride`/`payload_offset` plumbing,
  per-shape submit slots (`stats[8..12]`) and `stats[7]` (hw elapse). All are inert at their defaults
  (`TASK_PARTS = None`) and the emitted fused engine is unchanged, but the file hash is no longer
  `14125e0e…`.
- **The untracked set is not comparable.** The run recorded **75** untracked entries; the tree now has
  **1,348** (`git ls-files --others --exclude-standard`), `removed = 0`, `added = 1273` — all evidence
  output under `docs/rknpu/results/`, plus `plan.md` itself.

**Verdict on "the certified run describes the current tree":** true for the *shipped decode path*,
which was not touched; false as a whole-tree identity claim. Both documents imply the stronger claim
(A14, A45).

---

## Findings

| # | location | defect | conflicting values | settling artefact | severity |
| -- | --- | --- | --- | --- | --- |
| A1 | `FINDINGS.md:558-561` vs `FINDINGS.md:581-598` | **STALENESS — the K-split is marked "fix blocked" one paragraph above the section that proves it is not.** Line 558: *"~1.4 ms is the 2560x4096 tile at 26.3 vs 29.6 GB/s (**fix blocked: the K-split is not bitwise, measured 0.233**)"*. Line 581 heads *"K-split for depth 4096: **byte-equality PROVEN**, wiring outstanding"*; line 592 says the 0.233 *"was entirely the per-tile scale"*. The code carries the same contradiction: `npu_linear.py:1088-1093` reads `REJECTED: … NOT bit-identical: max ABS diff 0.233 … K_TILE stays`, while `npu_linear.py:180-183` documents the shared-scale fix as byte-identical. | K-split "blocked, not bitwise" vs "proven byte-equal (max ABS diff 0)"; 0.233 only for the naive per-tile-scale variant | `FINDINGS.md:581-598`; `npu_linear.py:176-192, 284-330`; `grep -rn pack_weight_int8_ktiles` returns **the definition only** — zero call sites | **HIGH** |
| A2 | `FINDINGS.md:558-559` vs `FINDINGS.md:597` | **The K-split saving has two values, neither derived from the census.** Line 558 implies *"~1.4 ms"*. Line 597 states *"net ~30 us on 32 calls, i.e. **~1.0 ms, not 1.4**"*. Neither matches a census-derived figure. | 1.4 ms / 1.0 ms / 5.72 ms (96 × 60 µs) / 1.76 ms (32 × 55 µs) | `steady-census-split.log`: `rockchip_linear_1_2560_4096 96 39.721 413.8` µs; `ref-profile/report.json`: same geometry **353.72 µs** summed (A3) → 96 × 60 µs = **5.72 ms** of device wall | **HIGH** |
| A3 | `plan.md:146-148, 538-540`; `FINDINGS.md:92`; `decomposition-vs-ref.md:251, 295` | **The `2560×4096` reference per-call number is `ms / calls` on one device row, which is not the per-submit wall, because this geometry runs on two domains.** `decomposition-vs-ref.md:263-265` states the rule for `24576` (*"its `ROCKCHIP:` twin … is not this model's 10, so it does not enter the table"*) and then applies the wrong rule to `2560_4096`: it keeps only `ROCKCHIP:…_2560_4096` (347.88 µs) and calls `ROCKCHIP:1:…_2560_4096` *"its twin"*. The two rows are **65 + 31 = 96 calls/token** — the geometry is spread across both domains, so the aggregate is the comparable number. | ref `2560×4096`: **347.9 µs** (one row) vs **353.72 µs** (both: `1562.033 ms / 4416 calls`) vs **355.6 µs** (`FINDINGS.md:92`) | `results/ref-profile/report.json`: `ROCKCHIP:…_2560_4096 ms=1040.161368 calls=2990` (65.0/token); `ROCKCHIP:1:…_2560_4096 ms=521.871903 calls=1426` (31.0/token) | **MED** |
| A4 | `FINDINGS.md:424-437, 512-534` | **Wrong-sign comparison presented as evidence of a deficit.** *"The 2 MB-aligned allocation is if anything slower … So the 40-48 us per-submit gap is **not** placement"* and *"the whole spread is 2.0% -- against the reference's 353.7 us"*. The ref figure is an **aggregate of two domains**; this experiment is one isolated submit in our tree, and our in-model census is **413.8 µs**. The isolated 400.2–401.8 is *closer* to the reference aggregate, not further. | isolated 400.2–401.8 µs vs in-model 413.8 µs vs ref 353.7 µs | `steady-census-split.log`; `ref-profile/report.json` | **MED** |
| A5 | `FINDINGS.md:554-560` | **Retracted arithmetic still used to size a lever.** *"The earlier '+5.7 ms device row' came from **multiplying one geometry's 45 us gap by a 96-call count that the driver does not see (the true count for that geometry is 32)**."* The census says the driver sees **96** (`rockchip_linear_1_2560_4096 96 39.721 413.8`). `lever2-merge-plan.md:19` answers it: *"**No — 64 are, 32 are not.** 32 of them are `o_proj` (n=2560, k=4096, a single tile)."* 32 is the count of calls a K-split could touch, not the submit count. | "true count is 32" vs 96 submits/token | `steady-census-split.log`; `lever2-merge-plan.md:19` | **HIGH** |
| A6 | `plan.md:146-148` | **The device lead is quoted from the pre-split capture and its per-call figure is unstated.** *"`n=2560,k=4096` is **+5.72** ms/token across 96 submits (`ref-profile`, device **38.54** vs **33.96**)"*. `38.54` is `decode-kernels-512`'s pre-split row; the current census reads **39.721 ms** for the same 96 calls, so the delta on the current tree is `39.72 − 33.96 = 5.76` and the per-call figure is **413.8 µs**, not `38.54/96 = 401.4`. Two captures are presented as one row. | our `2560×4096`: **401.4 µs / 38.54 ms** (pre-split) vs **413.8 µs / 39.72 ms** (current census) vs 413.4 µs (`FINDINGS.md:92`) | `steady-census-split.log` is the current, post-split census | **MED** |
| A7 | `FINDINGS.md:579-580, 583-598` | **"Wiring outstanding" is contradicted by the code, and its cost projection has a measured replacement the document does not cite.** The section prices the wiring at *"~10 us … per call"* from *"what the test had to do"*. The tree now contains `_dequant_sum_source` / `_dequantize_sum`, whose docstring measures the competing route: *"a numpy route needs two copy-outs and **measured 1.8x slower** than the single fused call"*, plus `pack_weight_int8_ktiles` with no caller. | projected ~10 µs/call (Python sum) vs measured "numpy route 1.8x slower"; in-C sum path present but unmeasured | `extra/rockchip/kernels/npu/npu_linear.py:284-330` (written 17:11, after the certification) | **MED** |
| A8 | `FINDINGS.md:598` | **Topic sentence lost.** The section is titled *"K-split for depth 4096 … wiring outstanding"*, but its last line prices **32 calls** — the count that belongs to the *gate/up* `9216×2560` pair, not to the 96-call `2560×4096` row (A5). | "32 calls" vs 96 calls for the shape the section is about | `steady-census-split.log` (`96` for `2560_4096`; `64` for `9216_2560` = 2/call × 32 layers) | **HIGH** |
| A9 | `FINDINGS.md:165` vs `FINDINGS.md:420, 550`; `plan.md:342, 397, 424` | **Unreproducible reference figure.** *"its rows sum to **14.91 + 138.0 = 152.9** ms/token"*. `ref-profile/report.json` profile sums to **14.8597** (CPU) + **137.1065** (ROCKCHIP) + **0.6192** (COPY) = **152.59**. `138.0` is not a sum of any row set in that artefact; `137.1`/`137.106` is used elsewhere in the same file. | ref device: 137.106 / 137.11 / **138.0** | `results/ref-profile/report.json`; `decomposition-vs-ref.md:90-101` | **MED** |
| A10 | `plan.md:386-388` vs `plan.md:397, 421, 422, 424` | **Six rows for four quantities in one file; the tables contradict each other and each other's provenance.** | device `142.85` (:386, :397, :420, :421 — consistent value, but :421 labels it *"submit_ms /* their class table"*); **host `18.59` (:387) vs `25.52` (:421)** for the same shipped state; **wall `159.295` (:388) vs `161.435` (:422)**; ref device **`137.106` (:386) vs `138.0` (:386, :397)**; ref host **`16.09` (:387, *"153.20 − 137.106"*) vs `14.91` (:421)** | `steady-clean8/report.json` (159.295, submit 142.60/63); `steady-clean/report.json` (161.435); `steady-bigpin/report.json` (168.378) | **HIGH** |
| A11 | `plan.md:421` vs `plan.md:387, 432` | **The `25.52` row is labelled with the wrong run.** `:387` says *"the 25.52 row belonged to the pre-split 168.38 run"*; `:432` says the host rows come from `results/steady-census.log` (`wall 172.36`). The tree confirms 25.52 is the **168.38** residual: `steady-bigpin` trials `168.339/168.378/168.936` with `submit_ms/63 = 142.824/142.855/143.370` → residual `25.52/25.52/25.57`. `steady-census.log` has no submit counter at all. | 25.52 = bigpin residual vs "from `steady-census.log`" (172.36 wall) | `results/steady-bigpin/report.json`; `results/steady-census.log` | **MED** |
| A12 | `plan.md:382-388` | **The table titled "the shipped configuration, measured on its own path" mixes two runs.** `:382` says *"`results/steady-bigpin`, 3+3 … 259 submits"*; `:388` says *"**clean 3+3** `results/steady-clean8`: trials 159.30 / 159.35 / 158.91"*. Device row from **bigpin (168.38)**, wall row from **clean8 (159.295)** — the cross-run arithmetic the same document forbids at `:554-557`. | 168.378 vs 159.295 in one table | `steady-bigpin/report.json`; `steady-clean8/report.json` | **HIGH** |
| A13 | `plan.md:387` | **Wrong attribution of the 161.435 run, and the cell is a mixed-run subtraction.** *"`161.435 - 142.85` at the certified state (the 25.52 row belonged to the pre-split 168.38 run…)"*. `steady-bigpin` ran at **09:16** and `steady-clean` at **13:04** — bigpin is the *earlier* run, and the `142.85` in the same cell is bigpin's too. `161.435` does not contain `142.85`; `steady-clean`'s own residual is `19.037/19.105/19.015`. | `161.435 − 142.85 = 18.585` vs the run's own 19.04–19.11 vs the certified run's **16.69–16.70** | `steady-clean/report.json`; `steady-clean8/report.json` (`submit_ms/63 = 142.601/142.649/142.191`, wall 159.30 → residual **16.69**) | **HIGH** |
| A14 | `plan.md:387-390`; `FINDINGS.md:574` | **CERTIFICATION INTEGRITY — the documents imply the present tree is the certified tree.** `plan.md` calls the row *"the certified state"* and `:390` *"at the certified state (2026-11-21, split shipped)"*, with no statement that (i) 18 tracked files are modified relative to `HEAD` and the diff hash is now `5ab8dfc1…`, not the recorded `14125e0e…`; (ii) `npu_linear.py` was edited at 17:11, after the 16:07 run; (iii) the untracked set went 75 → 1,348. `FINDINGS.md:574` writes `source identity` cell reading `state_before == state_after, True` — there is no `state_before` key. | recorded `14125e0e…` vs tree `5ab8dfc1…`; untracked 75 vs 1,348; `state_before` vs `source_before` | `steady-clean8/report.json`; `git diff HEAD` piped to `sha256sum`; `git ls-files --others --exclude-standard` | **HIGH** |
| A15 | `plan.md:390-407` vs `plan.md:388` | **The "class decomposition at the certified state" decomposes the superseded run.** `:403` closes on *"gap **161.435 − 153.20 = 8.24**"* and `:406` derives *"**58% device, 42% host**"*. The certified headline is **159.295**, gap **6.10**, and the certified run's own counters give device **142.60** + host residual **16.695**. The 58/42 split is a property of the 161.435 run. | 8.24 / 58% device vs 6.10 | `steady-clean8/report.json` | **HIGH** |
| A16 | `plan.md:390-393` vs `FINDINGS.md:439-453` | **A superseded certification still heads the file's status.** `FINDINGS.md:453` says 161.435 *"supersedes the band-caveated 161.573 and the M127-invalidated 161.35"*, yet `plan.md` presents 161.435 as *"the certified state"* in the same table as 159.295 and computes from it. | 161.435 (superseded) vs 159.295 (current) | `FINDINGS.md:439-453, 563-574` | **HIGH** |
| A17 | `plan.md:405-407` | **A measured claim the census log does not support.** *"The split's effect is visible in one row: elementwise 16.15 -> **10.46** (`E_2_16_32_4` 4.89 -> **1.51 ms**, 3.2x)"*. `E_2_16_32_4` **is applied** in both censuses — `steady-census.log` ends `transforms applied: NONE` and records `E_2_16_32_4 48 4.895 102.0`; `steady-census-split.log` ends `transforms applied: {'r_16_32_4': 2, 'E_1024_4': 3, 'E_2_16_32_4': 2}` and records `48 1.514 31.5`. The transform fired in the pre-split census too (on the compile path), so `4.89 → 1.51` is **not** attributable to the change the sentence describes. | 4.895 → 1.514 ms (3.23x) is real; the attribution to "the split" is not established | `steady-census.log` (`E_2_16_32_4 48 4.895 102.0`, `transforms applied: NONE`); `steady-census-split.log` (`48 1.514 31.5`) | **MED** |
| A18 | `plan.md:405-407` | **The split is credited with 6.94 ms of wall for a 5.69 ms class drop.** `:405-407`: *"elementwise 16.15 -> **10.46** (`E_2_16_32_4` 4.89 -> 1.51 ms, 3.2x), **which is where the 6.94 ms came from**"*. The class drop is `16.15 − 10.46 = **5.69 ms**`, of which the `E_2_16_32_4` row is `4.895 − 1.514 = **3.381 ms**`; `6.94` is the `168.378 − 161.435` **wall** change, which also contains the device row and every other host class. | 3.381 (one kernel) / 5.69 (the class) / 6.94 (the wall) — three quantities, one attribution | `steady-census.log`; `steady-census-split.log`; `steady-bigpin`/`steady-clean` reports | **MED** |
| A19 | `plan.md:397` vs `plan.md:386` | **The same submit counter gives `+4.85` and `+5.74`**, because one row uses ref `138.0` and the other `137.106`, and both are labelled *"certified `submit_ms`"*. | +4.85 (vs 138.0) / +5.74 (vs 137.106) | `ref-profile/report.json` (137.1065) | **MED** |
| A20 | `plan.md:403-407` | **A sum that closes to neither its own gap nor the certified one.** The delta column sums to `4.85 + 1.33 + 0.39 + 1.13 + 0.53 − 0.01 = 8.22`; `161.435 − 153.20 = 8.235`. On the certified run the same rows would have to sum to **6.10**, and the residual is relabelled *"with no unattributed millisecond"* (`:406-407`) although the certified report records `unclassified_ms = 13.905` with `reconciled: false` (A43). | 8.22 / 8.24 / 6.10 | arithmetic on `plan.md:397-403`; `steady-clean8/report.json` | **MED** |
| A21 | `plan.md:135-141` vs `plan.md:372-379, 473` | **Documented policy says the attention split is not applied; the shipped state says it is.** `:137-141`: *"**Timing was inconclusive and the split is NOT applied** … `VERDICT: INCONCLUSIVE, NOT APPLIED`"*. `:473`: *"shipped, bit-exact, `SPLIT_DECODE = True`; **wall A/B `INCONCLUSIVE, NOT APPLIED`**"* — both in one cell. `:376-377` sources the shipped attention row (0.898) from `split3`. | not applied / shipped | `plan.md:137-141`; `plan.md:372-379, 473`; `FINDINGS.md:473-492` | **HIGH** |
| A22 | `plan.md:538-541` vs `FINDINGS.md:512-534` | **The device lead's instruction asks for work that has already been done.** `plan.md`: *"the one device row worth a **driver instrument (root)**"*. `FINDINGS.md`: the root trace **has been run** — *"`submit_split` ran 40 real submits while `/sys/kernel/debug/rknpu/freq` was sampled 63 times -- every sample 1000000000 Hz"* — and concluded *"no identified cause"*. | "worth a driver instrument (root)" vs "root trace done, no cause identified" | `FINDINGS.md:512-534` | **MED** |
| A23 | `FINDINGS.md:439-457` vs `FINDINGS.md:563-579` | **Two "CLEAN certification" sections, both in the present tense; neither marks the other superseded in its own body.** `:439` *"CLEAN certification: 161.435 ms/token"*; `:563` *"CLEAN certification 2: 159.295 ms/token"*. `:453` supersedes only 161.573 and 161.35, not 161.435. | 161.435 vs 159.295 | `steady-clean/report.json`; `steady-clean8/report.json` | **LOW** |
| A24 | `FINDINGS.md:35, 78, 190` vs `FINDINGS.md:151` | **Census provenance drifts between sections.** `:35`/`:78`/`:190` use `results/steady-census.log` / `steady-census-plain.log` (850 calls, `transforms applied: NONE`); `:151` says *"the census is the current tree (259 submits)"*. Since the split, `steady-census-split.log` is the current one (850 calls, split applied). The per-call table at `:84-93` is therefore **pre-split**, which the text does not say. | two census artefacts (one current, one pre-split) | `ls docs/rknpu/results/steady-census*` | **MED** |
| A25 | `FINDINGS.md:78-80` | **Unreproducible provenance for the reference column.** *"`per-call.md` … joins … `ref-phase2/report.json` `native_execution.decode.profile` -- **25 decode tokens** totalling **153.5 ms/token**"*. `ref-profile/report.json` reports **`runs: 46`**; `ref-kernels/report.json` reports **`runs: 32`**. `:350-352` names `ref-profile` (46 steps) as the canonical reference. | 25 / 46 / 32 decode runs | `ref-profile/report.json`; `ref-kernels/report.json`; `per-call.md:11,16` repeats "25" | **MED** |
| A26 | `FINDINGS.md:95-97, 147-148` | **Projections built from retracted per-name ratios survive the retraction unlabelled.** *"The wall gap decomposes to **+12.9 ms of 15.18** … it is the GDN trio (`E_2_16_32_4`, `E_1024_4`, `r_16_32_4` = **5.5 ms**) plus the `2560x4096` linear (**5.6 ms**)"* and *"`E_2_16_32_4`'s **+2.74 ms** … `r_16_32_4`'s **+1.18 ms**"*. `:154-169` retracts exactly this table (M122). They also use `355.6` µs (A3) and `5.6` ms where the census says 5.72 / 5.76. | +12.9 of 15.18 / 5.5 / 5.6 / 2.74 / 1.18 — all per-name products | `FINDINGS.md:154-169`; `steady-census-split.log` | **MED** |
| A27 | `FINDINGS.md:92` | **Same shape, three per-call values, one table.** the `linear 2560x4096` row: `96/96`, `413.4`, `355.6`, `1.16x`. Current census **413.8**; `ref-profile` single row **347.9**, both rows **353.7**; `decomposition-vs-ref.md:251` ours **401.4**, ref **353.7**. | 413.4 / 413.8 / 401.4 (ours); 355.6 / 353.7 / 347.9 (ref) | `steady-census-split.log`; `ref-profile/report.json` | **MED** |
| A28 | `plan.md:3-19, 181-187` | **The Status section builds the whole budget on a baseline the body has superseded by 16 ms.** *"Decode baseline: **175.14 ms/token** … the single baseline this plan quotes"*, and `:183-187` derives `21.94 / 17.05 ms` from it. The body's certified number is **159.295**; a reader who stops at §Status takes a target distance of 21.94 instead of 6.10. | 175.14 (capture) vs 159.295 (certified) | `steady-clean8/report.json` | **HIGH** |
| A29 | `plan.md:12-14` vs `plan.md:349-350, 370` | **The reason given for discarding three rows does not survive the body.** `:13-14`: *"the Status table's 176.38/173.19/174.34 are the warm-up phase of the same workload, **not competing baselines**"*. But `:370` uses **176.38** as `fast3`'s measured wall, and `:349-350` describes `decode-kernels-fast3` as a capture (*"140 oracle ids, ctx 512, 64.7 C, mem gate 18.5 -> 18.1 GB/s, one warm T=1 step"*) — the same class of artefact as the 175.14 that **is** the baseline. Two captures 1.2 ms apart, one a baseline and the other a warm-up, with no stated criterion. | 175.14 (baseline) / 176.38 / 173.19 / 174.34 (not baselines) | `decode-kernels-fast3/`; `decode-kernels-512/capture.json` | **MED** |
| A30 | `plan.md:449-454` vs `plan.md:472` | **A lever verdict contradicted by the lever table and by the shipped state.** *"The same step measured with the four-way split absent … is **167.3**, i.e. **the split costs 1 ms rather than saving 4.7** -- see the lever table."* The lever table says the split is **SHIPPED** with *"clean 3+3 168.38 -> 161.435"*, ABBA 1.0421 4/4. Both cannot be the summary. | "split costs 1 ms" vs "split saves 6.8–9.1 ms" | `plan.md:472`; 168.378 → 161.435 → 159.295 | **HIGH** |
| A31 | `plan.md:459` | **A band-caveated, superseded run is presented as the current untraced wall.** *"which is why they sit above the untraced wall (**161.57 ms with the split shipped**)"*. `161.57` is `steady-split`'s `161.573`, whose `problems` are `['temperature outside declared band']` on all three trials and which `FINDINGS.md:453` declares superseded. The certified untraced wall is **159.295**. | 161.573 (superseded) vs 159.295 (clean) | `steady-split/report.json`; `steady-clean8/report.json` | **MED** |
| A32 | `plan.md:472` vs `FINDINGS.md:576-580` | **The shipped lever's basis went from three kernels to eight; only `FINDINGS.md` says so.** `plan.md:472` still says *"applied to **exactly the three kernels the reference splits**, `GATE OK` bitwise, ABBA 1.0421 4/4, clean 3+3 168.38 -> **161.435**"*. `FINDINGS.md:576-578` extends `WL_ONLY` to **all eight** with *"ABBA **1.0547** 4/4"*, giving 159.295. The certified run's `thread_split_hits` confirms eight. | three kernels / 1.0421 / 161.435 vs eight kernels / 1.0547 / 159.295 | `steady-clean8/report.json` `thread_split_hits`; `replay_c.py:228-229` `WL_ONLY` (8 names) | **HIGH** |
| A33 | `FINDINGS.md:578`; `plan.md:388` | **A gate and ABBA result with no artefact anywhere in the tree.** *"`GATE OK` bitwise against the three-kernel reference, **ABBA 1.0547 4/4**, greedy ids identical 2/2"*. `grep -rl 1.0547` over the whole tree returns **only** `plan.md` and `FINDINGS.md`; `results/steady-clean8/` contains only `report.json`. | 1.0547 (8-kernel, unlogged) vs 1.0421 (3-kernel, also unlogged in-tree) | tree-wide `grep`; `ls docs/rknpu/results/steady-clean8/` | **HIGH** |
| A34 | `FINDINGS.md:455` vs `FINDINGS.md:578` | **The two gates are described against different references and only one has a control.** `:455`: *"bitwise-gated (`GATE OK`, **off/off control `GATE OK`**, greedy ids identical 2/2 …)"* — against **off**. `:578`: *"`GATE OK` bitwise **against the three-kernel reference**"* — a different comparison, with **no control** reported. | gate vs off-arm (3-kernel, controlled) vs gate vs 3-kernel build (8-kernel, no control) | `FINDINGS.md:384, 455, 578` | **MED** |
| A35 | `plan.md:411-414` vs `FINDINGS.md:159-165` | **"No reference artefact at all" is no longer true.** `plan.md:413`: `E_2_16_32_4`/`E_1024_4` have *"**no reference artefact at all** -- neither a C source nor a prebuilt ELF"*. `FINDINGS.md:163-165` narrows this to two `c-model` directories being *"both empty"*. The tree now contains `results/ref-export/export/plan0/E_2_16_32_4__42780a83bc2d.c`, `E_1024_4__6b9f6b09c4b2.c`, and `results/ref-sources-generated/c-model/r_2_16_32_4_32_4__5db3400ec95d.c`. | "no reference artefact at all" vs exported decode-geometry C present | `docs/rknpu/results/ref-export/export/plan0/`; `ref-sources-generated/c-model/` | **MED** |
| A36 | `plan.md:486-487` vs `FINDINGS.md:119-124` | **A ratio attributed to the wrong kernels.** The flag table gives `r_16_32_4` `26.96/26.90`, `E_2_16_32_4` `49.15/49.04`, `E_1024_4` `45.08/45.26`, `E_8_32_4_4` `59.87/59.98`. `plan.md` quotes *"time ratios **1.002/0.996**"* as the summary. Recomputed: **1.0022, 1.0022, 0.9960, 0.9982** — the quoted pair covers the first two kernels only; `E_8_32_4_4` is 0.9982, not 0.996. | 0.9960 / 0.9982 vs quoted "1.002/0.996" as a bound on all four | `FINDINGS.md:119-124`, recomputed | **LOW** |
| A37 | `FINDINGS.md:137` vs `FINDINGS.md:84-85, 196-204` | **`E_1024_4`'s in-model time is used as a cost after being declared unusable.** `:137` gives *"in-model 31.0"* and derives *"1.3-1.7x"*; `:203` says its census figure *"is an average over two different kernels and **must not be used as a per-call cost** (M123)"*. `:84-85` still uses 31.0 against 13.5 to claim 2.29x. | 31.0 used as a cost after being declared unusable | `FINDINGS.md:196-204` | **MED** |
| A38 | `FINDINGS.md:559` vs `FINDINGS.md:435` | **Two incompatible explanations for the largest device row.** `:559`: *"~3 ms is a ~**3% DRAM-efficiency difference**"*; `:435`: *"the **40-48 us per-submit gap**"* on the same row. At 10.48576 MB per submit, 401.4 µs is **26.1 GB/s** and 353.7 µs is **29.6 GB/s** — 77% → 88% of the 33.79 GB/s bus; the census 413.8 µs is **25.4 GB/s (75%)**. A 3% efficiency figure cannot produce a 10–13 point jump. | 25.4 / 26.1 / 29.6 GB/s; 3% vs 10–13 points | `decomposition-vs-ref.md:274-276`; `steady-census-split.log` | **MED** |
| A39 | `decomposition-vs-ref.md:371-373` (carried into `plan.md:195-199`) | **A bound whose `+1.92` is already inside the `+12.43` it is added to.** *"Closing every measured host row (+12.43) leaves **16.11 ms** — the device rows (+5.23), plus quantise/sync/dequantise (+1.92), which are host CPU inside a fused call and also uncovered"*. The `+12.43` host total is built from class rows that already include `quantise + dequantise 3.25` (`decomposition-vs-ref.md:146`; `plan.md:157`), so `+1.92` is counted twice. | `+12.43` already contains `+2.23` of q+dq; `+1.92` added again | `decomposition-vs-ref.md:143-155`; `steady-clean8/report.json` `phases_ms` | **MED** |
| A40 | `plan.md:195-199` | **A projection that is not arithmetic from the numbers on the same page.** *"Measured host is **27.91 ms** … At our device, the archived reference's own 15.48 ms host would still give **157.82**."* `142.85 + 15.48 = 158.33`; `142.85 + 14.91 = 157.76`. The certified host is 16.69, so the measured statement is `142.60 + 16.69 = 159.29`, and 157.82 appears nowhere. | 157.82 vs 158.33 (15.48 host) vs 157.76 (14.91 host) | arithmetic on `plan.md:199`; `steady-clean8/report.json` | **MED** |
| A41 | `plan.md:201-204` vs `FINDINGS.md:526` | **A per-token weight stream equal to the whole resident weight set, unremarked.** `plan.md`: *"the nominal INT8 weight stream … is **4.205 GB/token**. At the 33.79 GB/s… models **124.44 ms/token**"*. `FINDINGS.md:526`: *"Their packed weights are **4.2 GB**"* for the model. Both can hold only if every weight is read exactly once per token — in which case `124.44 ms` of the `159.295` is unavoidable bus time, a major conclusion neither document states. `plan.md` names no artefact for the 4.205 GB. | 4.2 GB resident (model) vs 4.205 GB/token (stream) | not derivable from a named artefact in the read list | **MED** |
| A42 | `plan.md:429-430, 491-494` | **Three isolated baselines and two penalties for one kernel, with no statement of which pair is the open question.** `:429-430`: *"`E_2_16_32_4` costs **49.1 us isolated** and **101.9 in-model**"* (2.07x). `:491-494`: *"Replaying the captured `E_2_16_32_4` on the model's own argument bytes gives **62.7 us** hot … **102 us in-model** against 62.7 … stands as an open **1.6x**"*. `48.7` (synthetic, eviction test) is a third. | isolated 48.7 / 49.1 / 62.7 µs; penalty 2.07x / 1.63x | `FINDINGS.md:143, 173, 218-222` | **MED** |
| A43 | `plan.md` / `FINDINGS.md` (both) | **`reconciled: false` is never mentioned.** The certified run's phase table reports `unclassified_ms = 13.905`, and `decode_measure.py:194` sets `reconciled` only within 2% of the wall — so **8.7% of the certified wall is outside the four counters and the run does not reconcile**. `plan.md:397` presents the device row and a *"host residual"* as if it closed. | classified 145.39 + unclassified 13.90 = 159.29; `reconciled` False (2% threshold = 3.19 ms) | `steady-clean8/report.json` `partial_decode_wall_per_token`; `decode_measure.py:188-194` | **MED** |
| A44 | `plan.md:388` | **A declared band the run never occupied at its cold end, which matters because the same document says a cold capture was slow.** *"band 55-74"*. `settles` = 62.846 / 61.923 / 61.923, `initial_sample` 56.384, decode samples 67.461–73.0. `plan.md:112-113`: *"a **59.2 C** capture was slow"*. No measured trial sampled below 61.9 °C. | declared 55–74 vs settle 61.9–62.8 vs decode 67.5–73.0 | `steady-clean8/report.json` | **MED** |
| A45 | `FINDINGS.md:574` | Field name is wrong and implies a check that was not made (see A14). | `state_before == state_after` vs `source_before == source_after` | `steady-clean8/report.json` | **LOW** |
| A46 | `FINDINGS.md:567-573` | **Half of the certification table names no artefact**, including *"vs the three-kernel certification"*, whose value depends on which run is meant. The checkable rows verify exactly: `168.378 − 159.295 = 9.083`; `168.378 / 159.295 = 1.0570`; `159.295 / 153.20 = 1.0398`. | 2.140 (161.435 − 159.295) vs 2.278 (161.573 − 159.295) | `steady-clean/report.json`; `steady-split/report.json` | **LOW** |
| A47 | `plan.md:54-56, 64-66` vs `plan.md:141, 451-453, 473` | **The Finish line's criteria cannot all be met by the shipped state.** `:54-56` requires prefill to keep *"the same route, **submit/task counts**"*; the shipped qkv fusion took prefill `355 → 755` submits (`:451-453`) and `steady-clean8`'s warm-up records `prefill.submits = 755, tasks = 2121`. `:64-66` reserves the bitwise-only route for *"scheduling-only changes"*; the attention split is banked on bitwise logits (`:134-136`) with wall A/B `INCONCLUSIVE, NOT APPLIED` (`:141`), and `:473` calls it shipped. | prefill submits 355 vs 755; attention "INCONCLUSIVE" vs "shipped" | `steady-clean8/report.json` warmup; `plan.md:141, 473` | **MED** |
| A48 | `plan.md:543-545` | **A paraphrase of AGENTS that inverts its point.** *"the earlier `par-dq` attempt was neutral only because it was compared across processes"*. AGENTS.md records the opposite: the cross-process runs showed *regressions* (*"`par-dq-3plus3` reported +27.7 ms and `par-dq-big3plus3` +11.57 ms"*) which the fair ABBA then showed to be **neutral (0.9998x)**. As written, cross-process comparison can only produce neutrality, which makes the recommendation backwards. | "neutral only because cross-process" vs "apparent regression became neutral under ABBA" | `AGENTS.md` (An A/B needs an in-process ABBA) | **LOW** |
| A49 | `plan.md:80` vs `plan.md:85-87` | **The context-160 short probe has two values.** `:80` records `Local short probe, ctx 160` at **175.45** ms/token; `:85-87` *"logged **142.46 ms of ioctl wall** and **35.71 ms of caller CPU**"*. `142.46 + 35.71 = 178.17 > 175.45`, and `:86-87` says the two do not add — correct, but 175.45 is never reconciled to them. | 175.45 vs 178.17 | `results/step1b/wall-fused.log` | **LOW** |
| A50 | `FINDINGS.md:439` vs `FINDINGS.md:563` | Two headings that both read as current (A23), and `plan.md:390`'s *"class decomposition at the certified state"* attaches to the older one. | 161.435 vs 159.295 | as A23 | **LOW** |
| A51 | `plan.md:340` vs `plan.md:349-353, 370` | **Two walls for "the census", 4 ms apart, unexplained.** `:340`: *"`steady-census-plain.log`: 850 calls … **167.13 ms attributed of a 172.36 wall**"*. `:349-353`: `fast3` is *"wall **176.38**"*, 283 submits / 801 tasks, and `:370` labels `176.38` *"this capture's own single traced step"*. 850 vs 882 calls; `:432-433` repeats 172.36. | 172.36 (850 calls) vs 176.38 (882 calls) | `steady-census.log` header; `decode-kernels-fast3/` | **LOW** |
| A52 | `plan.md:9-11` vs `plan.md:150-152, 372-379` | **A cross-capture kernel pair used for one row while the same document forbids that pairing.** *"(2.465 -> 0.898 ms for 8 calls, `decode-kernels-fast3` vs `split3/capture.json`)"*. The two captures have different submit counts (283 vs 259) and `:372-379` already labels the row as coming from two different instruments; `:150-152` says such pairings are not a decomposition. | 283 vs 259 submits across the pair | `plan.md:150-152, 372-379` | **LOW** |

---

## Measured vs projected

Labelled correctly: `plan.md:181` (*"planning arithmetic, not predicted savings"*), `plan.md:247-250`
(split's ~4.7 ms), `plan.md:378-379` (attention −3.2 ms), `plan.md:202-204` (124.44 ms),
`decomposition-vs-ref.md:180-183` (host floor ~161–166).

Unlabelled, or since measured:

1. `FINDINGS.md:95-97` — *"The wall gap decomposes to +12.9 ms of 15.18"*, and *"the GDN trio … = 5.5 ms) plus the `2560x4096` linear (5.6 ms)"*. A **per-name product**, retracted 60 lines later (`:154-169`), still stated as fact. → A26.
2. `FINDINGS.md:147-148` — *"`E_2_16_32_4`'s +2.74 ms … `r_16_32_4`'s +1.18 ms"*. Same, retracted below. → A26.
3. `FINDINGS.md:558-559` — *"~1.4 ms is the 2560x4096 tile"*. **Measured replacement exists and is not used**: 96 × 60 µs = **5.72 ms** (all 96 submits), 32 × 55 µs = **1.76 ms** (the `o_proj` calls a K-split would touch), or the document's own ~1.0 ms (`:597`). → A1, A2, A5.
4. `FINDINGS.md:587-598` — the K-split saving `~1.0 ms` is projected from *"what the test had to do"*; the tree now holds `_dequantize_sum` with a measured *"numpy route … 1.8x slower"*. The projection was not replaced by the measurement. → A7.
5. `FINDINGS.md:578` — `ABBA 1.0547 4/4` is presented as a measurement with no artefact. → A33.
6. `plan.md:195-199` — *"… would still give **157.82**"*. Not arithmetic from the numbers on the same page (158.33 / 157.76). → A40.
7. `plan.md:403, 406` — *"the sum closes"* / *"58% device, 42% host"* are presented as a decomposition of the current state; they decompose the superseded 161.435 run. → A15, A20.
8. `plan.md:100-104` vs `plan.md:172-173` — after withdrawing *"+2.56 host, near parity"*, the same paragraph sets *"host 27.91 vs 15.48 (**+12.43**)"* as *"the measured host gap"*, and `:172-173` says *"Treat +12.43 as the measured host gap and the rows as candidate buckets; none is banked"*. `+12.43` is a mapping projection from the pre-split capture, called measured and unbanked in the same breath. → A26.

A **measured** number presented as a projection: `plan.md:398` *"(was 16.15 pre-split)"* describes a
measured census row (`steady-census.log: other 558 16.15`) as a projection baseline. Low impact.

---

## Bounds

Violated:

- **A38**: `2560×4096` at 401.4 µs is 26.1 GB/s; the reference at 353.7 µs is 29.6 GB/s; the census
  (413.8 µs) is **25.4 GB/s (75% of 33.79)**. The document attributes the gap to *"a ~3%
  DRAM-efficiency difference"* in one place and a *"40-48 us per-submit gap"* in another. No component
  exceeds the bus, but the two explanations cannot both hold.
- **A39**: `decomposition-vs-ref.md:371-373` adds `quantise/sync/dequantise +1.92` to a `+12.43` host
  total that already contains `quantise + dequantise 3.25` (its own table, `:146`). Part inside a part,
  counted twice.
- **A41**: `plan.md` states 4.205 GB/token of weight traffic and `FINDINGS.md:526` states 4.2 GB of
  resident packed weights. Both hold only if the stream reads each weight exactly once per token;
  neither document says so, and the consequence would be a major conclusion.
- **A12/A13**: a residual computed as `161.435 − 142.85` mixes two runs; the certified run's residual
  is **16.695**, not 18.585.

Clean:

- Certified device `142.601 ms` for 259 submits = **550.6 µs/submit** — below the `679.8` µs/submit
  the reference spends over 203 submits and below the `543.9` the document reports for its own
  `make shape-submits` step. No part exceeds its whole.
- `steady-census-split.log` class rollup: `145.43 + 10.46 + 4.55 + 0.98 + 0.09 = 161.51` against
  `attributed 161.52` ✓; `161.52 + 0.37 + 0.52 = 162.41` against the stated `162.42` ✓; residual to
  `166.55` = `4.13` ✓.
- `steady-census-split.log` kernel rows: the 18 rows with a parseable numeric tail sum to
  **159.67 ms** against `attributed 161.52`; the 1.85 ms difference is in the nine rows whose name
  column is ANSI-truncated (`E_80_…`, `E_2_…`, `E_8_…`, `E_3072_…`, `E_1024_…`, `r_16_…`, `E_640_…`,
  `E_8192_…`, `E_62080…`), which the class rollup does count as `other 558 / 10.46 ms`. No row exceeds
  its class; no class exceeds the attributed total.
- `ref-profile` per-token means: `14.860 + 137.106 + 0.619 = 152.59` against a `153.20` wall — 0.4%,
  and the gap is labelled *"unexplained +0.61"* at `decomposition-vs-ref.md:101`.
- The certified run's four counters close exactly: `142.601 + 0.789 + 0.808 + 1.193 + 13.905 =
  159.295` ✓ (and `reconciled` is `False`, A43).

---

## Certified run: derived quantities the documents do not state

For the owner, not as a proposal:

| quantity | value | source |
| --- | ---: | --- |
| device (`phases_ms.submit_ms`, per trial) | 142.601 / 142.649 / 142.191 | `trials[i].partial_decode_wall_per_token.phases_ms.submit_ms` |
| device (whole-run `submit_ms / 63`) | **142.114** (`8983.839 + 8986.877 + 8958.037 = 26928.753 ms` over 189 steps) | `trials[i].decode.submit_ms` |
| fused host in-call (q + sync + dq) | **2.790** | `phases_ms` |
| unclassified (outside the four counters) | **13.905** = **8.7%** of the wall; `reconciled: false` (2% threshold) | `phases_ms.unclassified_ms`; `decode_measure.py:194` |
| host residual (`wall − device`) | **16.695** | arithmetic |
| submits / tasks per token | **259 / 729** | `decode.submits / 63` |
| replay segments per token | **14** (882 / 63) | `decode.replay_segments` |

`plan.md`'s certified `device 142.85` and `host 18.59` are neither of these; `142.85` is
`steady-bigpin`'s and `18.59` is a mixed-run subtraction (A12, A13).

---

## Ranked work list

Ordered by how much a reader's next decision is damaged by leaving it.

1. **A14/A45 — restate the certification boundary.** Say that `source_before == source_after` proves
   the tree did not change *during* the run; that `tracked_diff_sha256` is now `5ab8dfc1…`, not
   `14125e0e…`; that `npu_linear.py` was edited at 17:11; that the untracked set went 75 → 1,348; and
   that the shipped decode path those edits do not touch is unchanged. Fix the key name.
2. **A1/A2/A5/A8 — reconcile the K-split in one place.** Remove the `:558` "fix blocked" clause or
   point it at `:581`; replace `~1.4 ms`/`~1.0 ms` with a census-derived value and separate *all 96
   submits* from *the 32 `o_proj` calls a K-split would touch*; delete *"the true count for that
   geometry is 32"*; delete the `32 calls` sentence at `:598`.
3. **A10/A12/A13/A15/A16/A19/A20 — collapse the shipped tables to one state.** One device, one host,
   one wall, all from `steady-clean8`; move `steady-bigpin`'s 25.52 and `steady-clean`'s 161.435 to a
   labelled history row; recompute the decomposition and the 58/42 split on 159.295.
4. **A28/A30 — reconcile the Status section with the body.** 175.14 cannot be "the single baseline"
   when 159.295 is certified; "the split costs 1 ms" cannot stand beside "shipped, 168.38 → 161.435".
5. **A21/A32/A33/A34/A47 — decide what is shipped and make the gate executable.** Three kernels or
   eight; attention split applied or not; attach the 1.0547 ABBA and the eight-kernel `GATE OK` to an
   artefact or mark them unlogged; state the control used.
6. **A3/A4/A6/A22/A27 — fix the `2560×4096` reference number.** State that the geometry runs on two
   domains (65 + 31), give 353.72 µs summed and 347.88/365.97 per domain, and stop comparing an
   isolated single-domain submit with the aggregate.
7. **A9 — one reference device total.** `137.106` everywhere; delete `138.0`.
8. **A17/A18 — drop or substantiate the attribution of `4.89 → 1.51` to the shipped split, and stop
   using the 6.94 ms wall change as the source of a 5.69 ms class drop.**
9. **A7 — replace the K-split host-cost projection with the measured `_dequantize_sum` result, or mark
   it unmeasured.**
10. **A11/A24/A25 — provenance of the host rows and the census.** Say which census each row comes from
    and which reference report (`46` vs `32` vs `25` runs).
11. **A26/A35/A36/A37/A42/A43/A44 — label or drop the residual derived numbers** (+12.9, 5.5, 5.6,
    2.74, 1.18, the `E_1024_4` 2.29x, the 2.07x vs 1.63x), and state that 8.7% of the certified wall
    is unclassified.
12. **A39/A40/A41 — bounds.** Remove the double-counted `+1.92`; fix `157.82`; label the 4.205 GB/token
    stream against the 4.2 GB resident weight set or drop it.
13. **A23/A29/A31/A38/A48/A49/A50/A51/A52 — LOW/context items**, each one sentence.

---

## Method notes

- Every temperature, submit count and per-token phase was read from `report.json` / `*.log` by script;
  no number was transcribed from memory.
- `ref-profile/report.json` and `ref-kernels/report.json` both carry a
  `native_execution.decode.profile` of 39 rows; the per-token means quoted here are `ms / runs` with
  `runs = 46` and `32` respectively, as the artefacts record.
- `grep -rl 1.0547` over the whole tree returned **only** `plan.md` and `FINDINGS.md`.
- `grep -rn pack_weight_int8_ktiles` returned **only** the definition at `npu_linear.py:176`.
- `git ls-files --others --exclude-standard | wc -l` = **1,348**; the report records **75**.
- tree-wide `git diff HEAD` piped to `sha256sum` = `5ab8dfc1…`; no staged changes.
