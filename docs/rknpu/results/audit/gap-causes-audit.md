# Audit: `docs/rknpu/results/gap-causes.md` and the `plan.md` current-state block

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Read-only, adversarial audit. No NPU benchmark was run, `tinygrad` was not imported, and no
source-of-truth file was edited. This file is the only artefact written. Working-tree diagnostic
constants (`K_SPLIT_DEPTHS={9216}`, `PAYLOAD_REUSE=False`) were treated as absent: every claim about
the measured configuration was settled against `HEAD` and the archives.

Targets:

- `docs/rknpu/results/gap-causes.md` (120 lines, untracked)
- `plan.md:3-9` (the current-state blockquote above the historical status paragraph)

Settling artefacts, all re-read for this audit:

| artefact | what was taken from it |
| --- | --- |
| `results/steady-fused2/report.json` | 158.021, trials, `valid`, `problems`, 12,789 submits, per-trial phases, source provenance |
| `results/steady-nofuse2/report.json` | 159.736, `valid False` with `problems []`, max temperatures, 16,317 submits, source provenance |
| `results/steady-clean8/report.json` | 159.295, trials, phases, source provenance |
| `results/ref-profile/report.json` | `native_execution.decode.profile` (39 labels, 46 runs), `ms/46`, per-label calls |
| `results/steady-census-split.log` | current post-split census, per-kernel µs/call |
| `results/decomposition-vs-ref.md` | the parallel per-class table (§5, §6) |
| `results/decode-kernels-512/capture.json` | 56 rows, 882 calls, 283 submits, per-geometry submit µs |
| `results/decode-sublimits.md` | submit-count derivation, rejected levers |
| `extra/rockchip/kernels/npu/npu_linear.py`, `git show HEAD:extra/rockchip/kernels/npu/npu_linear.py` | fuse flags, split gate, cited line numbers |
| `tinygrad/llm/model.py` | `ffn_down`, `ssm_out`, `attn_output` call sites |
| `extra/rockchip/bench_llm.py` | how `problems`, `valid` and `expect_submits` are computed |

Independently recomputed in this audit (not copied from the docs):

| quantity | recomputed | doc |
| --- | --: | --- |
| ref `2560×4096` domain-0 row | `1040.161 / 46 = 22.6122` ms/token, 2990/46 = **65** calls | ✓ 22.61, 65 |
| ref `2560×4096` domain-1 row | `521.872 / 46 = 11.3450` ms/token, 1426/46 = **31** calls | ✓ 11.35, 31 |
| ref combined `2560×4096` | `(1040.161+521.872)/46 = 33.9572` ms | ✓ 33.96 |
| ref combined mean µs/call | `353.74` | ✓ 353.7 |
| ref `2560×4096` GB/s | 30.14 (d0), 28.65 (d1), 29.38 combined | doc says "~30" (d0 only) |
| ours `2560×4096` | `38.54 ms / 96 = 401.46 µs` → 26.12 GB/s | ✓ 401.4, 26.1 |
| delta at those rates | `96×401.46 − 33 957.2 = +4.575` ms | ✓ +4.58 = 65×53.5 + 31×35.4 |
| `12 789 / 63` | **203.0** | ✓ 203 |
| `16 317 / 63` | **259.0** | ✓ 259 |
| `38 367 / 63` / `45 927 / 63` | 609.0 / 729.0 tasks/token | — |
| ref ROCKCHIP labels / token | **203.0** | ✓ 203 |
| ref CPU / COPY / ROCKCHIP ms per token | 14.860 / 0.619 / 137.106, sum 152.585 | see B4 |
| fused2 median submit per token | **141.688** (clean8 142.601) | see A2 |
| fused2 host per token (`quant+sync+deq+unclass+outside`) | **16.879** (clean8 17.292) | see D1 |
| 158.021 − 153.20 | **+4.821** | ✓ plan.md |
| 159.295 − 158.021 / 159.736 − 158.021 | **1.274 / 1.715** | ✓ 1.27 / 1.72 |

Severity: **HIGH** = changes a conclusion or a decision; **MED** = misleads a reader or an
optimiser; **LOW** = presentation.

---

## Findings

| # | location | defect | conflicting values | settling artefact | severity |
| --- | --- | --- | --- | --- | --- |
| A1 | `gap-causes.md:15-19` | **The headline is superseded inside the same document.** The value table's "certified decode, this tree" and the gap row (`+6.10 ms (1.0398x)`) are the pre-grouping state, while §"Measured after the two groupings" (105-115) reports 158.021 and `plan.md:3-9` calls 158.021 current. A reader who stops at the table gets 159.295 as the state of the tree. | 159.295 (+6.10, 1.0398x) vs **158.021** (+4.821, 1.0315x) | `steady-fused2/report.json` `median_decode_ms = 158.02084201587303` | **HIGH** |
| A2 | `gap-causes.md:37`, `:60` | **The whole decomposition is built on the pre-grouping submit count, and its own measured null contradicts the delta it prices.** The tables say ours = **259** submits and the arithmetic to 153 starts at 159.295; the current configuration issues **203**. The measured evidence that the 56 submits were removed is fused2 `submit_ms` 141.688 vs nofuse2 142.831 (**−1.14 ms** device) and wall −1.72 ms, i.e. **not** the "1.4–2.1 ms" that `:41` predicts for the submits alone. The document never states that its Cause 1 has now been measured and landed. | **259** (`:37`, `:60`, `:108`; 16,317/63) vs **203** (`:110`, `:114`; 12,789/63); `:41` "1.4–2.1 ms" vs measured wall −1.72, device −1.14 | `steady-nofuse2` vs `steady-fused2` `partial_decode_wall_per_token.phases_ms.submit_ms` (142.831 vs 141.688) | **HIGH** |
| A3 | `gap-causes.md:71-76`, `:99`, `:117-120`; `plan.md:7` | **A projected path is quoted with the word "with", not "projected".** "~153.5 with the split" and `:99` "`2560×4096` split (proven exact, gate pending) −4.58" place a projection inside the arithmetic-to-153 table as if it were booked. The split is **blocked**: `K_SPLIT_4096 = False` at HEAD and `k-split/gate.md` records `GATE INVALID`. The row also double-counts: 4.58 was measured against **401.4 µs**, but the split can only be applied to the 96 `2560×4096` submits that exist in a 203-submit step, and the −4.58 is being subtracted from a total that already contains the −1.27 submit win. | doc: −4.58 → 154.72 → ~153.5. Tree: split disabled, in-model gate invalid | `git show HEAD:extra/rockchip/kernels/npu/npu_linear.py:993` (`K_SPLIT_4096 = False`); `results/k-split/gate.md:24` | **HIGH** |
| A4 | `gap-causes.md:6-8`, `:62-64`, `:68` | **"The same-geometry row is 15% slower" is evidence of a *rate* difference, not of "the programs or their invocation", and the doc's own two numbers span two m values.** The text says *"the same-geometry `2560×4096` row (347.9 us there, 401.4 here) is direct evidence that the programs or their invocation differ"*. Both trees issue `m=1`. But the reference **also** has `ROCKCHIP:1:…_2560_4096` at **366.0 µs** for the identical geometry on its second device, i.e. its own two domains differ by 5%, and **this tree's own `m=64,k=4096` row (`rockchip_linear_1_4096_2560`) runs at 344.8 µs submit = 30.4 GB/s**, faster than either reference row. The defect is therefore **specific to `m=1,n=2560,k=4096` in this tree** (26.1 GB/s) and absent at `m=64` and at `n=4096` (30.4 GB/s) — the opposite of "the command geometry is one specialisation". The 15% figure is also only true against d0; against d1 it is 9.7%. | doc "15%": 401.4/347.9. Ours 401.4 vs **366.0** (ref d1) = **+9.7%**; ours **344.8** at m=64 vs 401.4 at m=1 | `decode-kernels-512/capture.json` row `rockchip_linear_1_4096_2560` (21 calls, submit 344.8 µs); `ref-profile` label list | **HIGH** |
| A5 | `gap-causes.md:62-64` | **The 176.7 µs "2048-deep submit" has no artefact in the tree, and it is not achievable by the only 2048-deep path.** `grep -rn "176.7"` over `docs/rknpu/`, `plan.md` and `extra/rockchip/` returns only `gap-causes.md:62` and `ref-kernels/FINDINGS.md:557` — two prose restatements. The only recorded `k=4096` device measurements are `step1d/down-cores.log` (`m=1 n=2560 k=4096`, 1 core **950.5 µs**, 3 cores **405.7 µs**) and the shipped 401.4 µs. **176.7 µs for 10.49 MB is 59.3 GB/s, a 1.76× multiple of the 33.79 GB/s bus**, so that reading cannot be a full-depth stream and whatever it was measuring was not the 10.49 MB this document compares it to. The "two of them land within 1.6%" inference (`2×176.7 = 353.4` vs 347.9) inherits the same defect. | doc: 176.7 µs → 29.7 GB/s implied for *two* submits. Arithmetic: 10.49 MB / 176.7 µs = **59.3 GB/s** > 33.79 ceiling | `step1d/down-cores.log`; absent artefact for 176.7 | **HIGH** |
| A6 | `gap-causes.md:45-57` | **The reference rate is quoted from one of its two device rows.** "theirs at ~30" and "Each call moves 10.49 MB … theirs at ~30" use only `ROCKCHIP:` (30.14 GB/s); the model's `2560×4096` work is both rows, whose combined rate is **29.38 GB/s** and whose per-call mean is 353.7 µs. Small, but the summary number and the row that settles it disagree by 2%. | 30.14 (d0 only) vs **29.38** (combined) | `ref-profile/report.json`; table at `:51-53` already prints 353.7 | MED |
| A7 | `gap-causes.md:6`, `:59-60` | **"It is not the shape… there is no shape difference to copy here" is contradicted by the reference's own label list.** The user summaries of the reference `2560×4096` work are two labels on two device domains, one of which is **31 calls/token** and the other **65**. The doc's own Cause 1 table folds 32 ssm_out + 8 attn_output + 64 ffn_down into a flat 96, so the split of 31/65 is stated at `:51-52` and then denied at `:59-60`. | `:51-52` 65 + 31; `:59-60` "same … 96 times" | `ref-profile/report.json` per-label call counts | MED |
| A8 | `gap-causes.md:109`, `:113` | **The control arm's invalidity is stated wrongly, and the report cannot show the claimed cause.** The table says *"the first tripped at 75 C"* and the prose says *"one thermal trip"*. The report's first trial reaches **74.846 °C** — over the declared 74 ceiling, **under** the 75 °C `trip_point_0`. Its `problems` is `[]` at both levels, so nothing in the artefact names the trip; `valid False` comes from the `acceptable` term in `bench_llm.py:466`, not from `problems`. `gap-causes.md` and `plan.md:7` are the only places in the tree that describe this run at all: no log, no `run.sh`, no note. | doc "75 C" / "problems []" implied consistent; report max 74.846 °C, `problems []`, `valid false`, `target_latency_met null` | `steady-nofuse2/report.json` trial 0 `prefill_samples` max `temp_c`; `extra/rockchip/bench_llm.py:466` | MED |
| A9 | `gap-causes.md:112-115` | **"Gain −1.27 against certified, or −1.72 against the control's two clean trials" is not a paired figure and the document knows it.** −1.27 is fused2 against a **different session** (clean8 ran at HEAD `2d45afe3` with an 18-file diff; fused2 at `5277de787` with a clean tree), which the AGENTS rule forbids, and −1.72 against a control whose first trial is the *fastest* of its three (159.678) means the paired evidence is two trials vs three. The "1.3–1.7" band is a range over two invalid comparisons, not a measured interval. | clean8 159.295 vs fused2 158.021 (*two sessions*) vs nofuse2 159.736 (*same session*) | the three `source_before.head`/`tracked_diff_sha256` values (see A12) | MED |
| A10 | `gap-causes.md:78-83` | **Cause 3 states a reference host figure that its own scope sentence excludes, and the value is wrong.** `:21-25` declares *"**one** reference artefact, `ref-profile/report.json`"*, then Cause 3 uses *"the reference ~15.6 ms (device 138.66 + CPU 14.95 + copies 0.61 = 154.22, the reference's own decode-step total)"* — three numbers from the `benchmark.md`/published family that the paragraph explicitly rejected. From the declared artefact the reference host is **15.479** (CPU 14.860 + COPY 0.619) and the device is **137.106**, not 138.66. | doc: CPU 14.95, copies 0.61, device 138.66, host 15.6, total 154.22. `ref-profile`: CPU **14.860**, COPY **0.619**, ROCKCHIP **137.106**, total **152.585** | `ref-profile/report.json` label sums / `runs=46` | MED |
| A11 | `gap-causes.md:17`, `:98` | **Margin-fix version of A1:** every derived quantity in the document (`+6.10`, `1.0398x`, the arithmetic table's starting row) is computed from 159.295. `159.295/153.20 = 1.0398` is correct arithmetic; the *input* is stale. `plan.md:7` gives `+4.82` for the same comparison one screen away. | 1.0398x vs 1.0315x (158.021/153.20) for the same pair of numbers | arithmetic | LOW |
| A12 | `gap-causes.md:110`, `plan.md:5-6` | **Neither document says fused2 ran a clean tree, which is the strongest provenance available and is not used.** fused2's `tracked_diff_sha256` is `e3b0c442…` (the sha256 of the empty string) with `head 5277de787`, and `npu_linear.py` at that head is byte-identical to `HEAD` (`daa898fd…`). nofuse2 is the *same* head plus one tracked diff. clean8, by contrast, is `2d45afe3` **plus an 18-file tracked diff**, so it is the arm that is *not* HEAD. The documents call clean8 "certified" and fused2 "measured after", implying the reverse hierarchy in provenance terms. | clean8 tracked diff `14125e0e…` (≠ empty); fused2 clean; nofuse2 `a018d6c1…` (≠ empty) | `report.json` `source_before`/`source_after`, all `same=True` | LOW |
| B1 | `gap-causes.md:31-37` | **The Cause 1 table cannot be read as a delta column for the tree it describes.** The reference column sums to 203 and the GDN row explains **+24**; ffn_down, ssm_out, lm_head and `10240` + tail each contribute **0**. Yet the current tree's configuration is `FUSE_QKV_GATE=True` **and** `FUSE_QKV_GATE_AB=True` at HEAD, and `decode-sublimits.md:280-287` records the `12288` column merge as **rejected** ("the reverse of the gate/up case, which `FINDINGS.md:1300-1321` rejected"). The document presents as copyable a merge its own sibling document lists as refuted. | `gap-causes.md:87-92` "qkv+gate+alpha/beta `12352` \| **yes** — one concat, exact" vs `decode-sublimits.md:286-287` "This is the reverse of the gate/up case … rejected" | `decode-sublimits.md` §, `npu_linear.py` HEAD flags | MED |
| B2 | `gap-causes.md:39-43` | **"Both groupings are exact by construction — one fp32 scale per output row survives concatenation" is a claim about arithmetic that the only gate which can test it has failed for the *other* concat.** The doc reports the in-model bitwise gate passing for the two groupings (it did), but the same construction with a K-split fails in-model while every isolated test passes (`k-split/gate.md:16-29`, `FINDINGS.md:598-602`), which is evidence that "exact by construction" has not been a sufficient condition in this tree. Not a contradiction; an unqualified generalisation. | — | `results/k-split/gate.md` | LOW |
| C1 | `gap-causes.md:94-102` | **The arithmetic table does not add up to the rows it borrows.** Row `gate/up 18432` is `−0.71`, but §"What copying the reference's shapes can and cannot fix" prices gate/up at *"~0.2 device, ~0.7 with host"* and the qkv row at *"~0.7, mostly host"*, while the table uses `−0.5` for qkv — the two tables disagree on the same lever, and neither is derived in the document. The final row then needs "~0.3 of the lm_head row (+0.63, no mechanism)" that is larger than the `−0.5` it follows. | `:89-92` 0.2/0.7 and 0.7 vs `:100-101` 0.71 and 0.5 | no artefact; `decomposition-vs-ref.md:254` gives lm_head **+0.63** | MED |
| C2 | `gap-causes.md:92` | **"lm_head `24384 + 4480` vs `24576×10` \| yes, minor \| ~0.4–0.6 at matched rate" has no derivation and is contradicted by the rate it is priced at.** Our `24576` row runs at 2027.0 µs and theirs (`24384`) at 1963.8 µs — a 3.2% per-call deficit on 60 MB, i.e. 31.0 vs 32.0 GB/s. At *matched* rate the saving is ~0 (the +0.63 gap). "0.4–0.6" implies a shape saving the per-call numbers do not show. | doc ~0.4–0.6 vs decomposition +0.63 at measured rates | `decode-kernels-512/capture.json` `24576` submit 2003.0 µs; `ref-profile` 1963.8 µs | MED |
| C3 | `gap-causes.md:41` | **The submit price is an order of magnitude applied as a measured coefficient.** "the measured ~25 µs fixed cost per submit (two-point fit, §5)" — §5 of `decomposition-vs-ref.md:280-285` says of that same fit: *"The implied rate is above the 33.79 GB/s bus, so the two-point model is not physical at these weights… Treat the ~25 µs as an order of magnitude, not a measurement."* The doc cites it as measured. | doc "measured ~25 µs" vs source "order of magnitude, not a measurement" | `decomposition-vs-ref.md:280-285` | MED |
| C4 | `gap-causes.md:62-64` | **Bound check.** "Our own 2048-deep submit on the same width measures 176.7 µs, i.e. 29.7 GB/s": 10.49 MB per 4096-deep call, so a 2048-deep submit moves **5.24 MB**; 5.24 MB / 176.7 µs = **29.7 GB/s** ✓ only if the call is 2048-deep. If it is a 4096-deep call (as `:57` says "Each call moves 10.49 MB"), it would be 59.3 GB/s. The sentence switches depth between clause 1 and clause 2 without saying so, and the resolution decides whether the number is physical. | 5.24 MB → 29.7 GB/s (physical) vs 10.49 MB → 59.3 GB/s (impossible) | absent artefact | **HIGH** (with A5) |
| D1 | `gap-causes.md:78-83` | **"Ours runs ~17 ms of host per token" is measured and matches, but the document does not say which arm.** fused2 computes to **16.879** (quantise 0.638 + sync 0.665 + dequantise 1.139 + unclassified 13.869 + outside 0.587, medians) and clean8 to 17.292; both round to ~17 and ~17.3. Unlabelled, it reads as a single state. | 16.879 (fused2) / 17.292 (clean8) | both `report.json` trial phases | LOW |
| E1 | `plan.md:3-9` | **The current-state block is correct on its numbers and silent on the one thing that decides the next step: the split is disabled and its path is blocked.** Every figure reproduces (158.021, 158.02/158.14/157.86, `problems []`, 12,789 = 203×63, `valid True`, 159.736 `valid False`, +4.82). What it omits is that `gap-causes.md` — the document it nominates as *"the causal decomposition, with the artefact behind every number"* — still carries 159.295 as current, 259 submits, and an unlabelled −4.58 projection. The referral makes the stale document authoritative. | plan: 158.021 current. gap-causes header: 159.295 "certified" | all three `report.json` | **HIGH** |
| E2 | `plan.md:7` | **"+4.82" is inside the block but the block's own header sentence calls the comparison target 153.20 without its provenance.** `plan.md:98-100` (below) says *"153.20 remains the acceptance target, not a more precise reconstruction of the log"* and the oracle log is 1+3 at 79.5–84.1 °C, i.e. above the 74 °C ceiling this tree now enforces. The current-state block presents +4.82 as a like-for-like gap. | 153.20 (ref, 79.5–84.1 °C, 1+3) vs our 158.021 (band 55–74) | `threadsplit/ref-oracle.log` via `plan.md:97-98`; `steady-fused2` `thermal_band [55,74]` | MED |
| E3 | `plan.md:8` (and whole file) | **Route line numbers no longer resolve.** `decode-sublimits.md` cites `npu_linear.py:735-784`, `:747`, `:756`, `:763`, `:771`, `:777`, `:815-831`, `:887` for `NPULinear.__call__`, the width choice, `_cat_linears` and the gate/up `if False`. At HEAD those lines are blank lines, a `dtypes` argument, a docstring, `_PAYLOAD_POOL`, and a comment about `ALLOW_DEVICE_USAGE`. The derivations are still right (they reproduce 259 and 96), but a reader following the citation lands somewhere else. | cited 735/747/756/763/771/777/815/887 vs HEAD 735='' , 747=dtypes…, 887='# ALLOW_DEVICE_USAGE…' | `git show HEAD:extra/rockchip/kernels/npu/npu_linear.py` | LOW |
| E4 | `plan.md:20-27`, `:134-137` | **The historical status paragraph quotes 175.14 as "the single baseline this plan quotes", four lines after the block says the plan's baseline is 158.021.** The block's own sentence *"The 175.14 figure quoted below is a pre-split capture and is not the current number"* acknowledges it, so this is presentation only — but 175.14 still appears unqualified in the prose that follows. | 175.14 vs 158.021 | `decode-kernels-512/capture.json` wall 175.142 | LOW |

---

## Verified as correct (so the owner does not re-derive them)

| claim | verdict | evidence |
| --- | --- | --- |
| fused2 median 158.021, trials 158.02/158.14/157.86 | **confirmed** | `158.02084201587303`, `158.14001611111112`, `157.8597925079365` |
| fused2 `valid True`, `problems []` | **confirmed** | top level and every trial |
| fused2 submits 12,789 = 203 × 63 | **confirmed** | `warmup.decode.submits` and every trial's `decode.submits`, `output_tokens 64` |
| nofuse2 median 159.736, trials 159.68/159.74/159.75 | **confirmed** | `159.67764436507937`, `159.73578723809524`, `159.7493981904762` |
| nofuse2 submits 16,317 = 259 × 63 | **confirmed** | 16,317 in all four phases |
| reference 203 submits/token | **confirmed** | `Σ ROCKCHIP calls / 46 = 77970−… = 203.0`; also `STORE:ROCKCHIP` 151 + `52` |
| 4.58 row: 65 × 347.9 + 31 × 366.0 vs 96 × 401.4 | **confirmed** | `33 959.5` vs `38 534.4` µs → **+4.575 ms**; each µs figure reproduces from `ms/calls` |
| 401.4 µs is 15% slower than 347.9 | **confirmed** (15.38%) — but see A4 for what it establishes |
| arithmetic 159.295 → 154.72 → 154.01 → 153.5 | **arithmetic correct**, inputs stale (A1) and unlabelled (A3) |
| `plan.md` current-state block figures | **confirmed** except E1/E2 omissions |
| provenance of fused2 and nofuse2 | **confirmed clean/single-diff**, `source_before == source_after` in all three runs |

---

## Ranked work list

1. **A1/E1 — replace the stale headline and the referral.** `gap-causes.md:15-19` and every derived percentage (`+6.10`, `1.0398x`, the table's starting row) must be the 158.021 state, and `plan.md:8` must not point at a document whose own summary contradicts it. Highest-cost defect: a reader arriving from `plan.md` is handed a table that is two commits old.
2. **A2 — restate Cause 1 as measured-and-landed, not predicted.** 259 → 203 is the tree's current state, and the paired device evidence (141.688 vs 142.831) already exists and *replaces* the 1.4–2.1 ms projection. Without this the document's largest cause is a historical hypothesis presented as an open lever.
3. **A4/C4/A5 — retract the same-geometry evidence chain.** Create the defect claim only on the readings that survive: the m=1/n=2560/k=4096 rate (26.1 GB/s) versus the same tree's m=64 (30.4 GB/s), and find or withdraw the 176.7 µs. As written the document simultaneously asserts "same geometry, same commands, still 15% slower" and "our own 2048-deep submit matches them", and the 59.3 GB/s arithmetic shows one of those numbers is not what it claims to be.
4. **A3/C1/C2 — label the split projection and drop the double-count.** `~153.5 with the split` and the −4.58 row must be marked *projected, blocked at `K_SPLIT_4096 = False`, in-model gate INVALID*, and the projection must start from 158.021, not 159.295. The 0.71 / 0.5 / 0.4–0.6 rows need a derivation or deletion; C2's lm_head row is contradicted by the measured per-call rates.
5. **A10/D1 — one reference artefact, as the document's own scope rule demands.** Cause 3 must use 137.106 / 14.860 / 0.619 / 152.585 from `ref-profile`, not 138.66 / 14.95 / 0.61 / 154.22, or the scope sentence at `:21-25` must be widened to admit both.
6. **A8/A9 — state the control's invalidity from the report.** "74.85 °C against a 74 ceiling, `problems []`, `valid` set false by the acceptance term" rather than "the first tripped at 75 C", and present −1.72 as an unpairable same-session comparison against a control whose first trial was its fastest.
7. **B1 — reconcile the copyability verdict for `12288`/`12352` with `decode-sublimits.md:286-287`.** Two documents in the tree now give opposite verdicts on the same merge.
8. **C3/B2/A6/A7 — qualify the supporting claims**: the 25 µs fit is an order of magnitude, "exact by construction" is not sufficient in this tree (K-split counter-example), ~30 GB/s is the d0 rate (29.38 combined), and the reference's `2560×4096` work is 65 + 31 calls on two domains, not a flat 96.
9. **E3/E4 — repair the two presentation debts**: the `npu_linear.py` line citations in `decode-sublimits.md`, and the unqualified 175.14 sentences after the current-state block.

No finding in this audit proposes a new measurement: every item above is settled by an artefact that
already exists, except A5 (176.7 µs), where the artefact is absent and the owner must decide between
producing it and withdrawing the claim.
