# Audit: the 4B staging-fix documents against the artefacts

Read-only audit of the four commits `80bbc3d3b`, `37cd128a0`, `d8a8eb81e`, `5ed147134`. Nothing was
edited, no benchmark run, the NPU was not touched. Every finding below was checked against a named
artefact; figures I could not re-derive are marked as such rather than assumed.

## What the artefacts actually say

| quantity | value | artefact |
| --- | --: | --- |
| RSS after load | 5015 MiB | `qwen35-4b-memory/who-holds-fixed.log`, `staged-fixed.log`, `smaps.log` |
| RSS after packing, before fix | 9759 MiB (`smaps.log` 9756, `freecache*.log` 9758) | `who-holds-fixed.log:11`, `smaps.log:2` |
| RSS after packing, after fix | 5508 / 5509 MiB | `staged-fixed.log:2`, `who-holds-fixed.log:26` |
| live Tensors after packing | CPU 652 + ROCKCHIP 3066 + ROCKCHIP:1 944 MiB | `live.log:2` |
| CPU allocator cache at packing boundary | 270 storages, 4249 MiB | `who-holds-fixed.log:22` |
| live `mmap` objects after packing | 851 objects, 5549 MiB | `who-holds-fixed.log:11` |
| logits digest, fix and stashed fix | `36d21772fbda7ad5` both | `hash-fixed.log:1`, `hash-baseline.log:1` |
| resets, archived boot | 9 | `journalctl -k -b -1` |
| resets, current boot | 1 by 08:15:27, **7** now (last 08:24:06) | `journalctl -k -b 0` |
| gemma4 certified trials | 426.39 / 426.47 / 425.93 ms; decode 11.604 / 11.6452 / 11.6426 | `verify437-gemma4/report.json` |

The central claim of the fix — `9759 -> 5508 MiB`, `4249 MiB` of cached host storages, bitwise
digest — reproduces from the named logs. Two numbers in the document set do not: the drop is 4251 MiB
(9759 − 5508) against a 4249 MiB cache, and the "5508" is 5508 in one instrument and 5509 in the other.

## Findings

| # | location | conflicting / unsupported value | artefact that should settle it | severity | fix |
| --- | --- | --- | --- | --- | --- |
| F1 | `README.md:11`; `pinned-12-regression.md:88`; `plan-to-parity.md:36`; `handoff-next-session.md:14` — "**9759 → 5508 MiB**" | The commit message `80bbc3d3b` and `extra/rockchip/kernels/npu/npu_linear.py:3033` say **9759 → 5509**. The two instruments disagree: `staged-fixed.log` reads `rss=5508`, `who-holds-fixed.log` reads `rss=5509`. Both are real. | `staged-fixed.log:2` (smaps rollup) and `who-holds-fixed.log:26` (process RSS) | LOW | correction in place — quote one figure and name its instrument, or state `5508–5509` |
| F2 | `plan-to-parity.md:36` "held 4249 MiB of dead loader buffers: **9759 → 5508**" | 9759 − 5508 = **4251**, not 4249. The 4249 is the cache size, the 4251 is the RSS drop, and the sentence equates them. A third 2 MiB is elsewhere. | `who-holds-fixed.log:22` (4249), `who-holds-fixed.log:26` (5509 → drop 4250) | LOW | correction in place — separate "cache was 4249" from "RSS fell 4249-4251" |
| F3 | `handoff-next-session.md:14` "fixed and bitwise: 9759 → 5508 MiB" | Labels the row "fixed" with no qualifier that the **row has not been re-measured**; the same file's `:13` says the table is "being re-measured". Reads as the 4B row being done. | `qwen35-4b-retime/report.json` is dated Nov 23 and predates the fix; `regress-qwen35-4b/report.json` was written 08:23:22, after the doc commit. No completed 3+3 on the fixed tree existed at commit time. | MEDIUM | correction in place — "staging fixed; row re-measurement in flight" |
| F4 | `pinned-12-regression.md:20` gemma4 row "new prefill **456.8**" / prose `:164` "**442.9** here after it" | Two values for the same table cell. `456.8` is from `pinned12-regress.log` (the earlier sweep), `442.9` from `regress2-gemma4-e2b/report.json` (median 442.92). The table's own −11.1 % is 456.8 vs 513.9; the prose's 442.9 gives −13.8 %. | `regress2-gemma4-e2b/report.json` (`ttft_ms` 440.13 / 454.83 / 442.92); `pinned12-regress.log` gemma4 block (median 457 ms) | HIGH | correction in place — one epoch in the table, other moved to prose with its own provenance |
| F5 | `pinned-12-regression.md:156` second table gemma4 "our prefill **442.9**" | Contradicts the certified `426.39` in the same file (`:20` "now 426.39 certified", `:132`, `:182`) and the README/plan/handoff. Two "current" prefill values for gemma4 across the doc set. | `verify437-gemma4/report.json` (`median_ttft_ms` 426.39) | HIGH | correction in place — the second table must state which epoch it compares and that 426.39 supersedes it |
| F6 | `pinned-12-regression.md:179-181` decode column 11.61 / 11.59 / 11.63 | Artefact reads 11.604 / **11.6452** / 11.6426. Trial 2 is printed 0.05 low and the ordering is wrong (trial 3 is not the fastest). Median 11.64 is right, so the error is in the per-trial cells only. | `verify437-gemma4/report.json` `decode_tokens_per_second` | LOW | correction in place |
| F7 | `plan-to-parity.md:101` "The certified median is **504.24 ms**" | The file's own intro (`:16-18`) says "426.39 is the only current number" and lists 504.24 as a historical epoch. Line 101 is unlabelled and calls it certified. | `verify437-gemma4/report.json` (426.39) vs `gemma4-cert2` (504.24) | HIGH | correction in place — label 504.24 historical in the section heading |
| F8 | `pinned-12-regression.md:109-114` reset table "this one, since 08:06:39: **1**, at 08:11:00" | True at commit time (08:15:27 is the second), but now stale: `journalctl -k -b 0` reads **7** resets, the last at 08:24:06. A reader consulting it today gets a count six too low. | `journalctl -k -b 0 \| grep "soft reset, num: 6"` | MEDIUM | correction in place — state the cut-off time ("1 as at 08:12") or re-count |
| F9 | `pinned-12-regression.md:113` "the boot between the archived one and this one is **absent from the journal**" | The journal holds three archived boots (files stamped 23:06:26, 23:25:52, 23:45:17); `journalctl --list-boots` shows only two because one file is unindexed (`system@000661c2…journal~`). Its resets (3 + 1 + 5 = 9) are the "archived 9". So the boot is present on disk, only absent from the default listing. | `journalctl --file system@*.journal` per file | MEDIUM | correction in place — "absent from `--list-boots`, present on disk" |
| F10 | `mistake.md:3743` (M623) "`/var/log/journal/<machine-id>` exists and holds 21 MB across boots" | Confirmed: 21.1 MB per `journalctl --disk-usage`, machine-id dir exists. **Clean.** Listed only because the brief asked to verify it. | `journalctl --disk-usage`; `ls /var/log/journal/476ea001…` | — | none |
| F11 | `mistake.md:3741` (M621) "`free_cache()` returns nothing -- that call never ran" | The mechanism is confirmed: `tinygrad/device.py:26` sets `_devices` to `[*_ for x in runtime.iterdir()]`, i.e. strings, and `_opened_devices` (`:27`) is the real set. `hasattr(name, "allocator")` on a string is False, so the call cannot have run. The wording mixes two failures ("returns nothing" vs "never ran") that the sentence then resolves correctly. | `tinygrad/device.py:26-27, 41`; `who-holds.log:22-26` traceback shows the same `_devices` iteration raising | LOW | correction in place — delete "returns nothing" so only the verified failure remains |
| F12 | `README.md:10` prefill "1,198.87 ms median (replicated at **1,193.30**)" | 1,198.87 is `par-quant/report.json`. 1,193.30 is `par-quant-lintclean/report.json`, but that run's 3 trials are 1193.13 / 1193.30 / **1240.95**, a 4 % spread, and its temperature band (71.2–73.9 °C) differs from 1198.87's (76.7–78.5 °C), so it is not a like-for-like replication. Previously flagged as having no artefact (`round2-provenance.md` F23); it now has one, but not one that supports "replicated". | `par-quant/report.json`, `par-quant-lintclean/report.json` | MEDIUM | correction in place — quote 1,193.30 with its 1241 outlier and its band, or drop "replicated" |
| F13 | `README.md:11` proxy "106.79 tok/s" | 128000 / 1198.87 = **106.77**. 106.79 needs 1198.74. Off by 0.02, already logged as a rounding defect in `round2-provenance.md` F2. | arithmetic on `par-quant/report.json` | LOW | correction in place |
| F14 | `README.md:109` "`reference-qwen35-4b.md` §ours column — superseded by `prefill-parallel-quantise.md`" | The named replacement file does not contain 1198.87, 1193.30 or 1213; it carries no TTFT for the 4B "ours" column. The pointer sends a reader to a file that does not hold the replacement number. | `prefill-parallel-quantise.md` (grep: no hits) | MEDIUM | correction in place — point at `par-quant/report.json` and README's own row |
| F15 | README state table `:10` "last certified row … measured on the tree **before** the staging-memory fix, re-measurement in flight" | Consistent with F3 and **clean against evidence** — no completed 3+3 exists on the fixed tree. Recorded so F3 is not read as contradicting this row. | `regress-qwen35-4b/report.json` mtime 08:23:22 (post-commit), `qwen35-4b-retime` Nov 23 | — | none |
| F16 | `handoff-next-session.md:6` link `timing-by-layer.md` | The target exists; only `-base2`, `-pack`, `-pack2` and `timing-504-vs-434.md` were deleted. **Clean.** No file in `docs/` or `extra/` references any deleted name. | `ls docs/rknpu/results/timing-by-layer*.md`; `grep -rn` over `docs/ extra/` returns nothing | — | none |
| F17 | `plan-to-parity.md:36` "reference's 437.36 ms" vs `:32` "vs today's reference run 433.81" | Two reference targets in one status table, and the 437.36 status row (`:31`) is labelled "historical target" while `:32` calls 433.81 "today's". Already raised as F3 in `results/doc-audit.md`; still unresolved and now deciding which way "ahead" reads. | `gemma4-ref-rerun/report.json` (433.81 / 433.90 / 433.58) | MEDIUM | correction in place — one target column, the other labelled diagnostic |
| F18 | `pinned-12-regression.md:44` "the reset's cause is not established" vs `:45-47` "Memory pressure is the documented mode for this row" | The paragraph is careful ("not established"), and so are `handoff-next-session.md:32` and the commit body. **Clean on the soft-reset-is-memory claim** — no document in the set asserts the resets were caused by memory pressure. | `pinned-12-regression.md:44`; `handoff-next-session.md:32-34`; `80bbc3d3b` body | — | none |
| F19 | `pinned-12-regression.md:34-41` "died with exit 137 … The steady state is **1197.1 ms** from `probe_prefill_sites`" | 1197.1 is not in any artefact I could find. `probe_prefill_sites` output for 4B is not under `qwen35-4b-memory/`; the closest steady-state numbers are `regress-qwen35-4b/report.json` 1200.32 and `pinned-qwen35-4b` 1221.09. | searched `docs/`, `extra/`, `results/qwen35-4b-memory/` — no 1197.1 | MEDIUM | correction in place — name the log that holds 1197.1 or replace it with 1200.32 |
| F20 | `pinned-12-regression.md:36` "Its sweep row and a retry both died with exit 137" vs `pinned12-regress.run.log:3-4` "qwen35-4b … DONE" | A sweep run of this row completed (DONE, no WARN) at 1200.32 ms on a pinned-clock tree. So the row is not unconditionally fatal; the exit-137 pair is one condition (page cache full), and a third run contradicts "could not be measured" as a general statement. | `pinned12-regress.run.log`; `regress-qwen35-4b/report.json` | MEDIUM | correction in place — scope the failure to the run with a full page cache |

## Checklist items that came back clean

- **Item 2, majority of numbers**: 9759, 5508/5509, 4249, 270, 652/3066/944, 434→851 objects,
  5549 MiB, both digests, 426.39 and its 52.7 / 10.97 / −11.0 % / −2.5 % arithmetic, 9 archived
  resets, 21 MB journal — all re-derived. Only F12, F13, F19 failed.
- **Item 6, bounds**: every per-process figure ≤ `MemTotal` 15964 MiB; 4662 MiB of live tensors
  sums correctly to 4.6 GiB; no component exceeds its total; no rate above the measured peak.
- **Item 7, dangling refs**: none. `timing-by-layer.md` exists, its `#wide-ffn-pack` anchor resolves
  (heading "Wide FFN pack" at `:249`), and no document duplicates the 504/513/517 epochs as current
  — `plan-to-parity.md:17-18` explicitly labels them historical (the F7 exception aside).
- **Item 8, soft-reset causation**: clean everywhere (F18).
- **Item 3, staleness markers in `handoff-next-session.md`**: the file was rewritten rather than
  appended; no "earlier"/"previous"/"withdrawn" left dangling.
- **M621/M623 mechanism**: both verified against `device.py` and the journal (F10, F11).

## Verdict

The memory fix's core numbers reproduce from the named logs, but the document set ships two conflicting
gemma4 prefill values (456.8 / 442.9 / 426.39), calls 504.24 "certified" in the same file that says
426.39 is the only current number, and states the 4B row as "fixed" without the "not yet re-measured"
qualifier that the same tree's own README carries — **3 HIGH, 8 MEDIUM, 5 LOW findings, all corrective
edits rather than deletions.**
