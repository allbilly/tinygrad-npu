# Audit — the shape table that a decode-gap plan is being built on

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Read-only audit. No benchmark was run, the NPU was not opened, and no source-of-truth file was edited.

Targets:

- `docs/rknpu/results/decomposition-vs-ref.md` §5 (lines 226-289) and §6 (lines 291-317)
- `docs/rknpu/results/int8-name-reconciliation.md`

Artefacts consulted for settlement (read, not re-measured):

| artefact | what it holds |
| --- | --- |
| `results/ref-profile/report.json` | `native_execution.decode.profile`, 39 labels over 46 steps; `captured_calls.decode` |
| `results/decode-kernels-512/capture.json` | 56 rows, 882 calls, 283 submits, 801 tasks; wall 175.142 |
| `results/decode-kernels-512/MANIFEST.md`, `results/decode-kernels-512.log` | §2's class table and fused-phase split |
| `results/decode-kernels-fast3/capture.json` | same workload, 283 submits, **has** `wall.fused_phases` |
| `results/decode-kernels-qkv/`, `-steady/`, `-steady2/` | the 259-submit captures |
| `results/steady-census-split.log`, `steady-census.log`, `steady-census-plain.log` | the shipped-shot census, `linear-wall 259` |
| `extra/rockchip/kernels/npu/npu_linear.py`, `extra/rockchip/dump_decode_kernels.py` | tree state, capture scope |
| `git show c74a499e8`, `git show 2d45afe3b` | when `FUSE_QKV_GATE` became `True` |

---

## Findings

| location | defect | conflicting values | settling artefact | severity |
| --- | --- | --- | --- | --- |
| `decomposition-vs-ref.md:251` | **Mislabel of the reference `2560×4096` rows.** §5 says the reference row is `96 calls, 353.7 µs/call, 33.96 ms`. The reference has **two** `2560_4096` labels in decode: `ROCKCHIP:…` 2990 calls / 1040.161 ms (347.9 µs, 65/token, 22.61 ms/token) and `ROCKCHIP:1:…` 1426 calls / 521.872 ms (366.0 µs, 31/token, 11.35 ms/token). 353.7 µs is the **call-weighted mean** of the two labels, and 33.96 = 22.61 + 11.35 is the **sum of both**. §6 (line 295) uses 347.9 µs for the same row. The pair (347.9, 353.7) does not close on 33.96: `96 × 353.7 = 33.96` but `96 × 347.9 = 33.40`. | per call **347.9 (domain 0) / 353.7 (mean) / 366.0 (domain 1)**; per token **33.96** (sum) vs **33.40** (347.9 × 96) | `ref-profile/report.json` → `ROCKCHIP:rockchip_int8_1_2560_4096` (2990, 1040.161) and `ROCKCHIP:1:rockchip_int8_1_2560_4096` (1426, 521.872) | **HIGH** |
| `decomposition-vs-ref.md:252` | **Our gate/up row mixes two quantities.** 49.44 is the fused-call wall (`rockchip_linear_1_9216_2560` full ms, `capture.json` row sum = 49.438); 48.38 is the reference's **device** (submit-only) row. The like-for-like pairing is **48.585 vs 48.38**. The printed per-call figure is also inconsistent with its own total: 772.5 µs is `49.44/64` (full, and called "submit" at line 295), while our submit is **759.1 µs** and `64 × 759.1 = 48.585`. The row's real size is n≈15. | our per-token **49.44 (full) / 48.59 (submit)**; per call **772.5 (full) / 759.1 (submit)**; ref **48.38 / 1511.9 µs** | `decode-kernels-512/capture.json` row sums | MEDIUM |
| `decomposition-vs-ref.md:238, 300, 303` | **Domain bleed: non-device rows inside the device section.** `lm-head 24384 vs 24576` (10, 20.27, 19.64) and `10240 + tail` (9, 6.78) are `ROCKCHIP:1:` rows — the domain `int8-name-reconciliation.md:219` counts as **42.24 GMAC of INT8 work**, not host. Both `10240_2560` and `4480_2560` exist **only** under `ROCKCHIP:1:` in decode. So the quantity that equals "their 203" is `STORE:ROCKCHIP` **151**; the 52 domain-1 submits are a second block. A count that slices domain 0 off the device time (137.11 includes domain 1) is two different partitions printed as one table. | 151 (domain 0 stores) vs 203 (both domains); 137.11 (both) vs 104.0 + 33.1 | `ref-profile/report.json` `captured_calls.decode` and the `ROCKCHIP:1:` label set | MEDIUM |
| `decomposition-vs-ref.md:228-240` (**whole of §5**) | **The submit table does not describe the tree that produced the capture.** Our column reads 283 and the GDN group `24 × 12352` vs `8192+4096+64 = 72`. But `extra/rockchip/kernels/npu/npu_linear.py` in the working tree has `FUSE_QKV_GATE = True` (line 1036) and `FUSE_ALPHA_BETA = True` (line 1022): 8 full-attn layers run one `rockchip_linear_1_12288_2560` instead of `8192+4096`, and 24 GDN layers run `1_64_2560` (seen as `1_64_2560 × 24` in §6 line 297 and in the capture). Shipped submits are **259**, not 283. The "+80 extra submits" arithmetic is therefore about a superseded configuration. `decode-kernels-512` (283) predates `FUSE_QKV_GATE=True`; `prefill_ab.py` builds its own model. | **259 (shipped, census) vs 283 (capture) vs 258 (the task brief's other artefact)**; GDN group **48 (shipped) vs 72 (table)** | `steady-census-split.log` `linear-wall 259`; `decode-kernels-qkv/steady/steady2` (259 submits); `npu_linear.py:1022,1036`; `git show 2d45afe3b` ("FUSE_QKV_GATE enabled … 283 -> 259") | **HIGH** |
| `decomposition-vs-ref.md:240` | **The totals add only by merging rows.** The group column is `32 + 24 + 96 + 32 + 10 + 9 = 203` because `10240` (8) and the **tail** (1) are merged into one "9". Taken by geometry, the reference device labels across both domains are 8 geometries, `2560×4096` is 2 labels not 1, and the total is 204 label-per-token. On ours the rows are exact (283 = 64+72+96+32+10+9) but only for the 283 configuration. | 203 = 151 + 52 (domain split) vs 203 = 32+24+96+32+10+9 (geometry split, tail merged) | `ref-profile/report.json` label list | LOW |
| `decomposition-vs-ref.md:242` | **Shape identity is wrong.** The text says `12352 = 8192 + 4096 + 32 + 32 exactly`. The sum is 12352 ✓, but the reference's GDN in-projection is `12288 + 64` (`int8-name-reconciliation.md:255, 265`: "12352 splits 12288 + 64"), i.e. the α/β pair is **one fused n=64 call per layer**, not two n=32. Our tree does the same (`1_64_2560`). The `+32+32` describes the pre-`FUSE_ALPHA_BETA` code and contradicts line 236's own arithmetic column (`24 | 72 | +48` needs 3 groups = `8192+4096+64`). | `12352 = 12288 + 64` (both trees, both docs) vs `= 8192+4096+32+32` (text) | `ref-profile` prefill `64_64_2560`; decode `1_64_2560`; `int8-name-reconciliation.md:259, 265` | MEDIUM |
| `decomposition-vs-ref.md:145` | **Unit mismatch inside one row.** Ours `12.94`, theirs `8.34`, under the label `elementwise (theirs includes _swiglu_pack)`. Ours is the capture's elementwise class total (12.943). Theirs **8.34 is exclusive** of `_swiglu_pack`; inclusive it is **10.11** (8.34 + 1.771), and then 12.94 vs 10.11 = **+2.83**, not +4.60. The parenthetical names the opposite of what the number is. | **8.34 (exclusive) / 10.11 (inclusive)**; delta **+4.60 / +2.83** | `ref-profile/report.json`: `CPU:rockchip_int8_swiglu_pack` 81.470/46 = 1.771 | HIGH |
| `decomposition-vs-ref.md:145` vs `delta-rows.md:53` | **Two "our elementwise" values for one quantity.** 12.94 is `decode-kernels-512` (12.9428); `delta-rows.md:53` prints **13.73**, which is `decode-kernels-fast3` (13.7324), against the same 8.34. Both are labelled "elementwise" against the same reference row. | **12.94 (512)** vs **13.73 (fast3)**; `ref-mechanisms.md` prints **20.04** for the same class | the two captures' `class_ms` | MEDIUM |
| `decomposition-vs-ref.md:143-151` | **Two class rows come from a different capture than the one the table's header names.** Header: "ours from the capture" = `decode-kernels-512`. But `quantise + dequantise 3.25` and `GDN scan 5.39` are `fast3` values (fast3: quantise 0.874 + dequantise 1.236 = **2.11**; scan 5.944), while the 512 capture has **no `fused_phases` key at all**, so 3.25 cannot come from it (512's scan is 5.392, the 5.39 cell is 512's). `attention 2.44` is genuine 512. The table mixes captures row by row. | quantise+dequantise **3.25 (fast3, plus kernel_cpu) vs 2.11 (fast3's own phase rows) vs unavailable (512)**; scan **5.39 (512) vs 5.94 (fast3)** | `decode-kernels-512/capture.json` (no `fused_phases`), `decode-kernels-fast3/capture.json` `wall.fused_phases` | HIGH |
| `decomposition-vs-ref.md:143-151` | **The class delta column does not sum to the gap it describes.** `+4.60 +2.23 +1.99 +1.55 +1.23 −0.62 = +10.98` against the stated host gap of **+12.43**. The +1.45 difference is exactly `kernel_cpu` (fused-call launch/prologue, 0.489) sitting inside our 3.25 quantise+dequantise cell but in no reference label. The table is called "a mapping, not a second total", but a plan keyed to "+2.23 quantise + dequantise" is keyed to a bucket containing non-quantise work. | **+12.43 (stated) vs +10.98 (column)** | `decode-kernels-fast3/capture.json` `fused_phases.kernel_cpu_ms` = 0.4888 | MEDIUM |
| `decomposition-vs-ref.md:126` + `:151` | **`copies 0.00` for ours is wrong by construction.** §3 counts copies as `COPY:` labels (theirs 0.62 = 28.482/46). Ours shows 0.00 while the capture has `replay copy/fill` **0.0032 ms**; the real copies happen inside the fused C (`sync_mem` ×2 and the dequantise loop) and are inside `sync_ms`, not absent. "0.00" reads as "we have no copies". | **0.00 (table) vs 0.0032 (capture class) vs unmeasured (inside the fused call)** | `decode-kernels-512/capture.json` `class_ms["replay copy/fill"]` | LOW |
| `decomposition-vs-ref.md:268` | **"about 2.1 ms (1.06 + 1.00)" does not add.** The table's rows give 1.06 (gate/up) and **0** (the GDN group, +48 submits). Nothing in §5 produces the 1.00. The only nearby 1.00-scale number is the `2560×1024` pairing (+0.06/token), which is 1.92 ms over 32 calls or 0.06 ms as a row. 1.06 + 1.00 = 2.06 ≈ 2.1 is a fabricated second term. Separately, line 368 prices the same lever at "~0.5 device + host". | **+2.1 (line 268) vs +1.06 (table) vs ~0.5 (line 368)** | `decomposition-vs-ref.md:252, 256` | MEDIUM |
| `decomposition-vs-ref.md:268-276` | **Right intention, wrong arithmetic: the two rows are unequal sets.** `38.54 − 33.96 = 4.58` is not the like-for-like gain; `38.536 − 96 × 0.3479 = 5.14` is. And the `+53 µs × 96 = +5.1` projection is `401 − 348`, i.e. it already *assumes* the reference streams at 348 µs, so the sentence's own hedge ("if it instead streams at our narrow call's …") is answered by the projection above it. | gain **4.58 (unequal sets) vs 5.14 (like-for-like) vs 5.34 with gate/up** | §5's own totals | LOW |
| `decomposition-vs-ref.md:274` | **A bound is quoted as a measurement.** "streams at 26.1 GB/s against a 29.8 GB/s reference … (310 µs per GEMM)". `10.49 MB / 401.4 µs = 26.12 GB/s` ✓; `10.49 / 347.9 = 30.15 GB/s` (29.8 is the 353.7 rate); `310 µs = 10.49 MB / 33.79 GB/s` — 310 µs is the **bus ceiling**, not the reference's per-GEMM time. | per-GEMM **310 µs (33.8 GB/s) vs 347.9 µs (30.2 GB/s) vs 401.4 µs (26.1 GB/s)** | arithmetic on 10,485,760 B | MEDIUM |
| `decomposition-vs-ref.md:278-289` (fit inputs) | **Both fit points are 2× too large.** `125.83 MB` = 2 × 62.914 MB, the int8 weight of one `24576×2560` GEMM (`62,914,560 B`). `5.24 MB` = 2 × 2.621 MB (`2560×1024`). No row in either capture is 125.83 MB. | **62.91 MB (actual) vs 125.83 MB (fit input)**; **2.62 vs 5.24 MB** | `capture.json` shape × 1 byte/weight | **HIGH** |
| `decomposition-vs-ref.md:278-289` ("~25 µs + 62.9 GB/s") | **The algebra is right; the caveat is an artefact of the 2× error, and the predictions in the text are not the model's.** From `(5.24, 108.6)` and `(125.83, 2027.0)`: slope `(2027.0 − 108.6)/(125.83 − 5.24) = 62.93 GB/s`, intercept `108.6 − 5.24/62.93 = 25.3 µs` ✓. But the fit at 62.93 GB/s predicts `2560×4096` at **192 µs**, not the "359 µs" quoted (359 is the bus-limited figure). The listed "8192 (693 vs 687), 9216 (776 vs 772), 10240 (859 vs 847)" are not outputs of this fit either (it gives **358 / 400 / 442**). With the true bytes the fit is **26.3 µs + 31.8 GB/s** — below the bus, so "not physical" does not apply. | **fitted: 192 / 358 / 400 / 442 µs** vs **text: 359 / 693 / 776 / 859 µs**; slope **62.9 vs 31.8 GB/s** | arithmetic on the two points | **HIGH** |
| `decomposition-vs-ref.md:285-289` (its conclusion) | **The physical model says the same thing the unphysical one was stretched to say, so the argument is right for the wrong reason — and one of its claims is false.** Corrected fit (`26.3 µs + 31.8 GB/s`) residuals: `10240 −18.1`, `9216 −8.3`, `8192 −13.1`, `4096 −10.4`, `64×2560 −4.7`, `2560×2560 −7.2`, **`2560×4096 +45.5`**. So "only `2560×4096` sits clearly above the line, by ~44 µs" is **true** (45.5), and "every submit carries a fixed cost that is not bandwidth" is **not established**: a two-point fit through two anchors does not separate an intercept from a slope. The same two points fit equally with 0 µs fixed and 33.4 GB/s. | intercept **25 µs (fit) vs 0 µs (equally admissible)**; `2560×4096` excess **+44 (text) / +45.5 (recomputed)** | arithmetic; `capture.json` rows | MEDIUM |
| `decomposition-vs-ref.md:297` | **The GDN-group totals are unequal sets.** "totals 25.06 vs 24.78": ours 25.06 is `8192` + `4096` + `64` and theirs 24.78 is `12352` **only**. Their α/β counterpart is `2560_1024` in both domains (`2.198 + 1.004 = 3.202`), so the matching sum is `24.777 + 3.202 = 27.979`; adding the tail `4480_2560` (0.378) gives **28.357**. Ours including `2560×1024` is `25.062 + 3.253 = 28.315`. Delta **+0.34**, not the −0.28 the printed pair implies; and since ours does it in 50 submits against their 24, **the grouping would save 26 submits and cost 0.34 ms of device** — a trade, not a gain. | ours **25.062 / 28.315**; theirs **24.777 / 27.979 / 28.357** | both profiles' shape sums | MEDIUM |
| `decomposition-vs-ref.md:297` | **The per-layer comparison is favourable to us and the text reads it as a gain for them.** Ours per GDN layer: `672.1 + 345.5 = 1017.6 µs` as two calls. Theirs: `1032.4 µs` as one call. Ours is 1.4% faster per layer; the only loss is the α/β submit (`26.7 × 24 = 0.641`). | per-layer **1017.6 (ours) vs 1032.4 (theirs)**; incl. α/β **1024.4 vs 1059.1** | `capture.json`; `ref-profile` | LOW |
| `decomposition-vs-ref.md:308` | **The stated reference formula is a different formula from the one §5 uses.** §5 line 258: `ms / calls × calls-per-token / 46` ✓. §6 line 308: "per-token means of `ms / calls / 46`", which for `18432` gives `0.0328 ms`, not 48.38. | **48.38 vs 0.033 (literal reading of line 308)** | §5 line 258 | LOW |
| `decomposition-vs-ref.md:353-374` (§9 bound) | **The bound's components do not add, and one is double-counted.** "Closing every measured host row (+12.43) leaves 16.11 ms — the device rows (+5.23), plus quantise/sync/dequantise (+1.92), plus ~9 ms the class table does not cover": `5.23 + 1.92 + 9 = 16.15`, and `16.11 − 15.15 = 0.96`, not 9. From the other side, `12.43 + 5.23 = 17.66` against the measured wall gap `175.14 − 152.59 = 22.55`, so the uncovered part is **4.89**, not 9. And quantise + dequantise is already *inside* the +12.43 host row (line 146), so it is counted twice. | **16.11 (stated) vs 16.15 (its rows) vs 17.66 (12.43+5.23) vs 22.55 (measured gap)** | this document's own §1/§4 | MEDIUM |
| `decomposition-vs-ref.md:364` | **A rejected measurement used as a bound.** "any timed sample at/over 74 °C is rejected; the trip is 75 °C with cpufreq cooling devices". `decode-kernels-512b` is a **287.57 ms** capture at **75.8 °C** and `oracle-pilot` 243.99 at 66.5 °C; nothing in the plan's rows was measured at the tier the plan proposes. | 74 vs 75 vs the 75.8 °C capture already taken | §1 rows | LOW |
| `int8-name-reconciliation.md:163` | **The 1.9494 factor is attributed to the wrong rows.** The text names `64_32_2560`, `128_2560_1024` and "the two `m=1` rows" as the reason the ratio is 1.9494 rather than 2.0. The named rows hold **2.67 GMAC** (`64_32_2560` 0.049 + `128_2560_1024` 0.079 + `1_24576_2560` 2.52 + `1_2560_2560` 0.026), but the ratio requires **11.88 GMAC** already at true count. The other 9.21 GMAC is unaccounted for by the sentence (candidates: `2560×4096` 32.95, `2560×1024` 25.17, `2560×2560` 1.31 — some subset at full count). | residual **11.88 GMAC** required vs **2.67 GMAC** in the named rows | int8 doc §1.2 table × 128 tokens × calls | MEDIUM |
| `int8-name-reconciliation.md:14` | **The width-chunk paragraph disagrees with its own §3.1.** "18432 columns becomes two calls, 12288 and 6144" reads as a per-layer split; §3.1 line 254 gives `12288×2560 ×64 + 6144×2560 ×64`, and line 263 explains the 112 calls of 12288 as "64 FFN head-calls plus 48 GDN head-calls". The profile has **one** `64_6144_2560` row (256 calls = 64/token, FFN only); there is no 32/token 6144 row, so "18432 becomes 12288 + 6144" is not a decomposition of a single call. | per-layer **18432 = 12288 + 6144** vs profile rows **12288 (112/token-prefill) + 6144 (64)** | `ref-profile` prefill list | LOW |
| `int8-name-reconciliation.md:213` | **The section opening quotes a different call block from the one it reconciles.** It opens (line 3, line 14) reconciling **decode** and line 216 cites "83 domain-1 programs". `captured_calls.decode` is the `PROGRAM:CPU 1086 / STORE:CPU 203 / PROGRAM:ROCKCHIP 151 / PROGRAM:ROCKCHIP:1 52` block; `392 + 83 = 475` is **prefill**. Checks 2 and 3 are both prefill (`2560x4096` 130 + 62 = 192 prefill GEMM calls; 83 domain-1 prefill programs). None of them says anything about the decode `151 + 52`. | **decode 151 + 52 vs prefill 392 + 83 vs prefill GEMM 130 + 62** | `ref-profile/report.json` `captured_calls` | MEDIUM |
| `int8-name-reconciliation.md:216` | **"192 calls in total, split 130 … and 62" is a prefill figure presented beside a decode reconciliation.** The prefill profile records `2560_4096` at 520 (domain 0) + 248 (domain 1) over 4 runs = 130 + 62 = 192 ✓, one token. The decode block records the same geometry at 2990 + 1426 = 4182 over 46 = 90.9/token, in a 65/31 split. | **192 (prefill, 1 token) vs 203 (decode, both domains, all GEMMs)** | prefill and decode profiles | LOW |
| `int8-name-reconciliation.md:281-287` | **Two rows mix "128-token prefill" with "+ 1 lm-head pass" without saying so, and one ratio is a count ratio printed among time ratios.** `355 / 475 / 0.75` is submits, not time. `1,086.6 GMAC/s = 457.4793/0.421` includes the 11 one-token lm-head tiles in the numerator and their submits in the denominator, so it is a legitimate aggregate — but line 280 labels the row "INT8 MACs (128-token prefill + 1 lm_head pass)" while lines 281-282 do not. | 1,086.6 (aggregate) vs 1,085.1 (prefill-only MACs) | int8 doc §3.1; line 292 | LOW |
| `int8-name-reconciliation.md:49-61` | **"Corroborates" is wrong: the two quoted guards differ by 3×.** The text quotes the *call* limit `n>(24576 if rows==1 else 12288)` and then says the dump "corroborates both bounds in the register guard itself: `32<=n<=(8192 if m==1 else 4096)`". 8192/4096 are **per-core task** limits; 24576/12288 are the same limits × `cores`. Both are real, but they are not the same bound, and the `_matmul_parts` 3-way split in §1.2 is derived from the 8192/4096 one. | **4096 (per core) / 12288 (per 3-core call) / 24576 (m=1 call)** | `results/ref-kernels-all/py/rockchip_int8.py:105-108, 268` | LOW |
| `int8-name-reconciliation.md:317` | **A per-call pair taken in prefill presented in a decode-facing section.** "Per call that is 0.30 ms vs 0.119 ms" for dequantise: 0.119 is the reference's **prefill** `CPU:rockchip_dequantize` 28.901/243; 0.300 is our **prefill** `106.7/355` from `threadsplit/ioctlprobe`. In decode the same reference row is 3.2 µs/call over 7866 calls and ours is 0.551 ms/token over 171 calls = 3.2 µs/call — no 2.5× at all. | prefill **0.3005 vs 0.119**; decode **3.2 µs vs 3.2 µs** | `ref-profile/report.json` decode and prefill profiles; int8 doc line 295 | LOW |

---

## Arithmetic, recomputed

Every number below is arithmetic on a recorded artefact. Nothing was measured.

### A1. Do the per-class totals sum to 142.34 / 137.11 / +5.23?

**Ours.** `decode-kernels-512/capture.json`, `submit_ms` summed per geometry:

| shape (`_n_k`) | calls | submit ms | µs/call | §5 cell |
| --- | --: | --: | --: | --- |
| `1_9216_2560` | 64 | 48.585 | 759.1 | 49.44 ✗ (full-call wall) |
| `1_2560_4096` | 96 | 38.536 | 401.4 | 38.54 ✓ |
| `1_24576_2560` | 10 | 20.030 | 2003.0 | 20.27 ✗ (full-call wall) |
| `1_8192_2560` | 24 | 16.129 | 672.1 | (GDN group) |
| `1_4096_2560` | 24 | 8.292 | 345.5 | (GDN group) |
| `1_10240_2560` | 8 | 6.653 | 831.7 | 6.78 combined |
| `1_2560_1024` | 32 | 3.253 | 101.6 | 3.47 ✗ (full-call wall) |
| `1_64_2560` | 24 | 0.641 | 26.7 | (GDN group) |
| `1_2560_2560` | 1 | 0.225 | 224.9 | 6.78 combined |
| **sum** | **283** | **142.3445** | | **142.34 ✓** |

`48.585 + 38.536 + 20.030 + 16.129 + 8.292 + 6.653 + 3.253 + 0.641 + 0.225 = 142.3445`.

So the **total** reconciles to 142.34, but **three cells do not**: 49.44, 20.27 and 3.47 are the
fused call's wall (`ms`), not the column's quantity (`submit_ms`); recomputed from submit they are
48.585, 20.030 and 3.253. Those three cells overstate by `0.855 + 0.240 + 0.216 = 1.31 ms` and are
offset because the doc's `6.78` (its `10240 + tail` cell) *understates* its own full-call sum of
`7.010` by 0.23, and because the printed rows are rounded. A plan that sizes a lever from a single
cell rather than from the column is off by up to 0.86 ms.

**Theirs.** `ref-profile/report.json`, device labels, `ms / 46`:

| label(s) | calls | ms | µs/call | ms/token | §5 cell |
| --- | --: | --: | --: | --: | --- |
| `18432_2560` | 1472 | 2225.489 | 1511.9 | 48.380 | 48.38 ✓ |
| `12352_2560` | 1104 | 1139.761 | 1032.4 | 24.777 | (GDN group) |
| `2560_4096` (dom 0) | 2990 | 1040.161 | 347.9 | 22.612 | 33.96 combined |
| `2560_4096` (dom 1) | 1426 | 521.872 | 366.0 | 11.345 | |
| `24384_2560` (dom 1) | 460 | 903.342 | 1963.8 | 19.638 | 19.64 ✓ |
| `10240_2560` | 368 | 311.625 | 846.8 | 6.774 | 7.15 combined |
| `2560_1024` (dom 0) | 1012 | 101.095 | 99.9 | 2.198 | 3.20 combined |
| `2560_1024` (dom 1) | 460 | 46.177 | 100.4 | 1.004 | |
| `4480_2560` (dom 1) | 46 | 17.376 | 377.7 | 0.378 | 7.15 combined |
| **sum** | **9338** | **6306.897** | | **137.1065** | **137.11 ✓** |

`48.380 + 24.777 + 22.612 + 11.345 + 19.638 + 6.774 + 2.198 + 1.004 + 0.378 = 137.106`.

The total reconciles to 137.11. The `2560×4096` cell does not: **347.9** (§6) and **353.7** (§5) are
two different numbers, and only 33.96 — a sum over both domains — is consistent with 353.7.

**Delta column, row by row:** `+5.72 + 1.06 + 0.27 + 0.63 − 0.17 = +7.51`. The stated total is
**+5.23** (142.3445 − 137.1065 = 5.238). The rows overshoot by 2.27 ms (143.6% of the total), and one
row alone (`+5.72`) is **109.4%** of it. The reason is structural: the pairing puts the +48-submit
GDN group on a **positive** line while the GDN *device* time is flat —

- ours `8192 + 4096 + 64` = `16.129 + 8.292 + 0.641` = **25.062**; theirs `12352` = **24.777** → **+0.29**
- ours `+ 2560×1024` = **28.315**; theirs `12352 + 2560×1024 (both domains)` = **27.979** → **+0.34**

so the "+48 submits" row contributes at most +0.34 ms, not the 1.06 + 1.00 = 2.1 line 268 claims.
**Rows that do not reconcile: `+5.72`, `+1.06`, `+0.27`, `+0.63`, `−0.17` and the total.**

### A2. Per-token conversions

Formula as §5 states it: `ms / calls × calls-per-token / 46`. For every row here
`calls-per-token × 46 = calls`, so it reduces to `ms / 46`.

| value | source | recompute | verdict |
| --- | --- | --- | --- |
| **38.54** (96 calls, 401.4 µs) | ours `2560_4096` | `38.536/96 = 401.42 µs`; `401.42 × 96 = 38.536` | ✓ |
| **49.44** (64 × 772.5 µs) | ours gate/up | `64 × 772.5 = 49.440` ✓ arithmetic, but `772.5 = 49.438/64` is the **full call**; submit is `48.585/64 = 759.1 µs` | ✗ wrong quantity |
| **20.27** (10 × 2027.0 µs) | ours lm-head | `10 × 2027.0 = 20.270` ✓, but `2027.0 = 20.270/10` is the **full call**; submit is `20.030/10 = 2003.0 µs` | ✗ wrong quantity |
| **33.96** (96 × 347.9 µs) | ref `2560_4096` | `96 × 0.3479 = 33.398` ≠ 33.96; `96 × 0.3537 = 33.955` ✓ | ✗ rate paired with a total from a different domain |
| **48.38** (32 × 1511.9 µs) | ref `18432` | `32 × 1.5119 = 48.381`; check `2225.489/46 = 48.380` | ✓ |
| **19.64** (10 × 1963.8 µs) | ref `24384` | `10 × 1.9638 = 19.638`; check `903.342/46 = 19.638` | ✓ |
| 3.47 (32 × 108.4) | ours `2560_1024` | `32 × 0.1084 = 3.469` ✓, but 108.4 is the **full call**; submit 101.6 µs → 3.253 | ✗ wrong quantity |
| 3.20 | ref `2560_1024` both domains | `(101.095 + 46.177)/46 = 3.202` | ✓ |
| 6.78 | ours `10240` + tail | submit `6.653 + 0.225 = 6.878`; full `6.776 + 0.234 = 7.010`. **Neither is 6.78.** The header "7 + 1 calls, 846.9/848.4 µs" (`§6` line 300) gives `7 × 0.8469 + 0.8484 = 6.777` — a full-call sum | ✗ |
| 7.15 | ref `10240` + `4480` | `6.774 + 0.378 = 7.152` | ✓ |

Of the six values in the brief, **three are exact** (38.54, 48.38, 19.64) and **three are wrong**
(49.44, 20.27, 33.96): two use the fused call's wall where the column is the submit, one pairs a
per-domain rate with a two-domain total.

### A3. Shape identities

| identity | check | verdict |
| --- | --- | --- |
| `18432 = 2 × 9216` | `18432/2 = 9216` | ✓ |
| `12352 = 8192 + 4096 + 32 + 32` | `8192 + 4096 + 32 + 32 = 12352` ✓ as arithmetic — but the reference and our tree both use **`12288 + 64`**: `int8-name-reconciliation.md:255` (ref `12288×48 + 64×48`) and `:265` ("12352 splits 12288 + 64"); the decode profile has a `1_64_2560` row (24 calls). §5's own row is `8192+4096+64 = 72`, not `+32+32` | ✓ sum, ✗ shape |
| `10 × 24384 + 4480 = 248320` | `243840 + 4480 = 248320` | ✓ |
| ours lm-head | `10 × 24576 + 2560 = 245760 + 2560 = 248320` | ✓ |
| **is there a missing remainder call?** | **No.** The capture holds `1_24576_2560 × 10` (20.030 ms) and `1_2560_2560 × 1` (0.225 ms), and `rockchip_argmax_1_248320 × 1` reads 248320 logits. `248320 mod 24576 = 2560`, so 10 + 1 is the minimum for a 24576-wide tile. A tile of `24832 × 10 = 248320` would remove the 11th submit but exceeds the m=1 call limit 24576, so it is illegal | ✓ **nothing missing; 11 submits forced** |

One further identity is worth recording because it is the only place where the tail *could* be
grouped, and it cannot: `rockchip_argmax_1_248320` is a CPU kernel (0.085 ms) and takes the full
vocabulary regardless of how the lm-head is tiled. Ours and theirs both read all 248320 logits.

### A4. Submit counts — every place they differ

| count | value | what it counts | where it comes from |
| --- | --: | --- | --- |
| reference decode, both domains | **203** | `STORE:ROCKCHIP` + `STORE:ROCKCHIP:1` per token | `ref-profile/report.json` `captured_calls.decode`; `decode_submits 1421 = 203 × 7` in `trials[3..6]` |
| reference, domain 0 | **151** | `STORE:ROCKCHIP` | same block |
| reference, domain 1 | **52** | `STORE:ROCKCHIP:1` | same block |
| reference, device labels | **203.0** | `Σ calls/46` over the 9 `ROCKCHIP*` rows = 9338/46 | `native_execution.decode.profile` |
| ours, `-512` / `-fast3` / `-split3` / `-chained` | **283** | `Σ submits`, `MAX_CALLS_PER_SEG = 1`, 5 warm steps | 882 calls, 801 tasks, 55 exact sources |
| ours, `-qkv` / `-steady` / `-steady2` | **259** | same, 14 warm steps | 293 calls, 729 tasks; `-qkv` wall unusable (493.68) |
| ours, shipped census | **259** | `linear-wall` class, natural segmentation | `steady-census-split.log:5`, `steady-census.log:5`, `steady-census-plain.log:5` |
| ours, `bench_llm` counter | **307** | 233 linears + 64 `ffn_down` K-tiles + 10 lm-head | `scanpool-3plus3.log`, `threadpool-3plus3.log` ("307.0 submits/token 825.0 tasks/token") |
| ours, **258** | **258** | the census's **per-kernel row sum**, not a submit count | `steady-census-split.log` per-kernel table (see the cross-check below) |

**Where 283 and 259 come from — decidable from the tree, not a guess.** `extra/rockchip/kernels/npu/npu_linear.py`
in the working tree has `FUSE_QKV_GATE = True` (line 1036) and `FUSE_ALPHA_BETA = True` (line 1022).
With both on: the 8 full-attention layers emit one `1_12288_2560` instead of `1_8192_2560 +
1_4096_2560` (`283 − 24 = 259`), and the 24 α/β pairs are already one `1_64_2560`. The census line
carries exactly that row set (`1_12288_2560 × 24`, `1_64_2560 × 24`) and `linear-wall 259`.

- **283** belongs to `decode-kernels-512`, captured **before** `FUSE_QKV_GATE` was switched on:
  `git show c74a499e8` added it as `FUSE_QKV_GATE = False`; `git show 2d45afe3b` changed it to `True`
  ("283 -> 259 submits per token"). The `-512` directory is untracked and records no
  `source_before` that matches today's tree, so it cannot be the shipped configuration.
- **259** belongs to the shipped tree and every census.
- **307** belongs to a different counter (`bench_llm`'s), which counts **tasks** after K-splitting,
  not ioctls. Comparing 307 to 203 is the old error `decode-rea.md:199` makes ("137.1 / 203 = 0.675 ms
  per submit" — the store count, not the task count).
- **258** is the census's own per-kernel sum. See below.

**Cross-check against `steady-census-split.log`:**

```
1: warm 14, MAX_CALLS_PER_SEG 1, affinity [4, 5, 6, 7]: wall 166.55 ms, attributed 161.52 ms (97%), calls 850
5: linear-wall      259   145.43   87.3%
8: rockchip_linear_1_9216_2560       64   49.532    773.9
9: rockchip_linear_1_2560_4096       96   39.721    413.8
10: rockchip_linear_1_12288_2560      24   24.664   1027.7
11: rockchip_linear_1_24576_2560      10   20.207   2020.7
12: rockchip_linear_1_10240_2560       8    6.800    850.0
18: rockchip_linear_1_2560_1024       32    3.465    108.3
19: rockchip_linear_1_64_2560         24    0.805     33.5
```

`64 + 96 + 24 + 10 + 8 + 32 + 24 = 258`. **The census's per-kernel rows sum to 258 while its class
line says 259.** The missing row is `rockchip_linear_1_2560_2560 × 1` — the lm-head tail — present in
`decode-kernels-512` (0.225 ms) and in `int8-name-reconciliation.md:259`. Its ms sum is likewise
short: `49.532 + 39.721 + 24.664 + 20.207 + 6.800 + 3.465 + 0.805 = 145.194` against `145.43`
printed, and `145.194 + 0.225 = 145.419`, i.e. the tail accounts for 0.22 of the 0.236 difference.

**So 258 and 259 differ by exactly the 1-call lm-head tail.** The census per-kernel table is
truncated by one row, not a different configuration. That is where a "258 vs 259" plan discrepancy
comes from, and it also settles the brief's 258: **there is no configuration that submits 258; there
is a table that lists 258 rows.**

The same log also shows the tail is *not* the only inconsistency: the same run's
`rockchip_linear_1_2560_4096` reads **413.8 µs** where `decode-kernels-512` reads **401.4 µs**, and
`1_9216_2560` reads **773.9** vs **759.1**. The census's wall (166.55) and the capture's (175.14)
are different instruments; a plan must not take a per-call rate from the census and a total from the
capture.

### A5. The two-point fit

Claimed points: `(5.24 MB, 108.6 µs)` = `2560×1024`, and `(125.83 MB, 2027.0 µs)` = `24576×2560`.

**First, the inputs.** `24576 × 2560 = 62,914,560 B = 62.91 MB`, not 125.83 MB.
`2560 × 1024 = 2,621,440 B = 2.62 MB`, not 5.24 MB. **Both are exactly 2×.** No row in either
capture is 125.83 MB; the closest legal pair (`24576 + 2048`)×2560 = 124.86 MB, and no 2048-wide
row exists.

**Second, the algebra as written** `(5.24, 108.6) → (125.83, 2027.0)`:

- slope `(2027.0 − 108.6) / (125.83 − 5.24) = 1918.4 / 120.59 = 15.91 µs/MB` → **62.9 GB/s** ✓
- intercept `108.6 − 15.91 × 5.24 = 108.6 − 83.4 = 25.2 µs` → **≈25 µs** ✓

The document's own two numbers are arithmetically correct *from those inputs*.

**Third, corrected inputs** `(2.62, 108.6) → (62.91, 2027.0)`:

- slope `1918.4 / 60.29 = 31.82 µs/MB` → **31.8 GB/s**
- intercept `108.6 − 31.82 × 2.621 = 108.6 − 83.4 = 25.2 µs` → **≈25 µs**

The intercept is unchanged (the doubling is on the x-axis only), but the **rate is halved and now sits
below the 33.79 GB/s bus.** The caveat "the implied rate is above the 33.79 GB/s bus, so the two-point
model is not physical" is therefore **an artefact of a 2× byte error**, not a property of the data.

**Fourth, what each model actually predicts**, `25 + MB/rate`:

| shape | MB | 62.9 GB/s model | 31.8 GB/s model | measured µs |
| --- | --: | --: | --: | --: |
| `2560×1024` | 2.62 | 66.7 | 108.6 | 108.6 |
| `2560×4096` | 10.49 | **191.7** | **355.9** | **401.4** |
| `4096×2560` | 10.49 | 191.7 | 355.9 | 345.5 |
| `8192×2560` | 20.97 | 358.4 | 685.2 | 672.1 |
| `9216×2560` | 23.59 | 400.1 | 767.4 | 759.1 |
| `10240×2560` | 26.21 | 441.8 | 849.8 | 831.7 |
| `24576×2560` | 62.91 | 1025.2 | 2002.9 | 2003.0 |
| `2560×2560` | 6.55 | 129.2 | 231.4 | 224.9 |
| `64×2560` | 0.16 | 28.0 | 31.4 | 26.7 |

The body text's "puts `2560×4096` at 359 µs … over-predicts `8192×2560` (693 vs 687), `9216×2560`
(776 vs 772) and `10240×2560` (859 vs 847)" are **the 31.8 GB/s model's numbers, not the 62.9 GB/s
model's** — so the prose is internally inconsistent with the fit it says it is describing, though it
is consistent with the *correct* fit. `359` vs `355.9`, `693` vs `685.2`, `776` vs `767.4`, `859`
vs `849.8`: each differs by 8–10 µs, which is within the capture-to-capture spread for these shapes.

**Fifth, does the caveat protect the conclusion?** The conclusion the text draws is "`2560×4096` is
the one shape with an excess on top of [the fixed cost]". With the corrected physical model the
residuals are `+45.5` (`2560×4096`), `−10.4` (`4096×2560`, same bytes!), `−13.1` (`8192`), `−8.3`
(`9216`), `−18.1` (`10240`), `−7.2` (`2560×2560`), `−4.7` (`64×2560`). So:

- the **excess claim survives** (+45.5 µs, matching the text's "~44 µs"), and it survives *without*
  the unphysical caveat;
- the **fixed-cost claim does not survive as a measurement**: with two points and two unknowns you
  cannot separate an intercept from a slope. `0 µs + 33.4 GB/s` fits the same two points as
  `25 µs + 31.8 GB/s`. The sentence "What the fit does say is that every submit carries a fixed cost
  that is not bandwidth" is an assumption wearing the word "says".

Those are two opposite verdicts inside one paragraph, so the paragraph is wrong in both directions:
too apologetic about a feature of its input that is an error, too confident about a parameter it
cannot identify.

### A6. Does any rate exceed 33.79 GB/s, or a component exceed its total?

Rates are `bytes / submit_µs`. `2560×4096` weights = `10,485,760 B`; `24576×2560` =
`62,914,560 B`; the bus bound is `33.79 GB/s` (64-bit LPDDR at 2112 MHz).

| quantity | value | bound | verdict |
| --- | --: | --- | --- |
| `2560×4096` ours | 26.12 GB/s | 33.79 | ✓ |
| `2560×4096` ref mean (353.7 µs) | 29.65 GB/s | 33.79 | ✓ |
| `2560×4096` ref domain 0 (347.9 µs) | 30.15 GB/s | 33.79 | ✓ |
| **`2560×4096` "310 µs per GEMM" (line 274)** | **33.83 GB/s** | 33.79 | **at the bound — it is the bound, misquoted as the reference's rate** |
| one-core `2560×4096` (line 340) | 11.0 GB/s | 33.79 | ✓ |
| three-task `2560×4096` (line 340) | 25.8 GB/s | 33.79 | ✓ |
| `9216×2560` | 31.08 GB/s | 33.79 | ✓ |
| `8192×2560` | 31.20 GB/s | 33.79 | ✓ |
| `4096×2560` | 30.35 GB/s | 33.79 | ✓ |
| `24576×2560` | 31.41 GB/s | 33.79 | ✓ |
| `10240×2560` | 31.52 GB/s | 33.79 | ✓ |
| `2560×1024` | 25.80 GB/s | 33.79 | ✓ |
| `2560×2560` | 29.14 GB/s | 33.79 | ✓ |
| `64×2560` | 6.14 GB/s | 33.79 | ✓ |
| **two-point slope, as printed** | **62.9 GB/s** | 33.79 | **✗ 1.86 × the bus** (input error, A5) |
| `fill` / streaming probe (§4b) | 17–19 GB/s | 33.79 | ✓ |
| **component > total: `38.54 / 142.34`** | 27.1% | 100% | ✓ |
| **component > total: `5.72 / 5.23`** | **109.4%** | 100% | **✗** the largest device delta exceeds the whole device delta |
| **component > total: `+7.51` row deltas vs `+5.23`** | **143.6%** | 100% | **✗** |
| **component > total: `+4.60 + 1.45 = 6.05` elementwise row vs `12.94` class** | 46.8% | 100% | ✓ |
| bound: `12.43 + 5.23` against a `22.55` wall gap | 17.66 / 22.55 | — | ✓ consistent; §9's own "9 ms uncovered" then makes its sum 18.85 and its stated remainder 16.11 |
| GMAC: `457.4793 / 0.421 s` | 1086.6 GMAC/s | int8 peak ≈ 6 TOPS | ✓ (18% of peak) |

**Nothing in the measured per-shape rows exceeds the bus.** The only over-bus figure in either
document is the fit's slope, and it comes from doubled byte inputs. The real bound violation is
`5.72 > 5.23`.

---

## What the expected decode time would be on the two row moves

Arithmetic on recorded values. Not a measurement, and **not** a prediction of a code change: nothing
in these files moves a row to another tree's per-call cost.

**The question as posed.** Move `2560×4096` to the reference's **347.9 µs/call** and gate/up to
**one 1511.9 µs call per pair** (32 calls/token instead of 64 — the `18432` grouping).

**Step 1 — the 347.9 is one of two reference values.** It is the *domain-0* label's mean
(`1040.161/2990`). The reference's own class figure for `2560×4096` is 353.7 µs (Σms/Σcalls over both
domains), and the same GEMM reads 366.0 µs in domain 1 of the same 46-step run. Choosing 347.9 is
choosing the fastest of three measurements. Both ends are given below.

**Step 2 — the device rows** (submit column, `decode-kernels-512`):

```
ffn_down   96 × 401.4 µs = 38.536 ms
gate/up    64 × 759.1 µs = 48.585 ms
everything else        = 142.3445 − 38.536 − 48.585 = 55.2235 ms

moved:
ffn_down   96 × 347.9 µs = 33.3984 ms       Δ = −5.138
gate/up    32 × 1511.9 µs = 48.3808 ms      Δ = −0.204

device after = 55.2235 + 33.3984 + 48.3808 = 137.0027 ms
             = 142.3445 − 5.138 − 0.204   = 137.003     ✓ two routes agree
```

Direct row sum for the same total: `20.030 (lm_head) + 16.129 (8192) + 8.292 (4096) + 0.641 (64) +
3.253 (2560×1024) + 6.653 (10240) + 0.225 (tail) + 33.398 (ffn_down) + 48.381 (gate/up) = 137.002`.

At the class-mean rate instead: `96 × 353.7 = 33.955`, device after **137.559 ms**.

Against the reference's 137.106: **−0.103 ms** at 347.9, **+0.453 ms** at 353.7. In words, the two
moves bring the device to **parity with the reference — no better** — because 347.9 is one allocator's
mean, and 1511.9 is by construction the break-even point for grouping (2 × 759.1 = 1518.2 µs).

**Step 3 — the host does not move.** Neither move is a code change here; if implemented, the fused
wrapper still pays one quantise, two syncs and one dequantise per submit. Host falls only by the
submit-count drop:

| grain | host reduction | basis |
| --- | --: | --- |
| "all non-submit" (27.91 over 882 calls) | `26 × 27.91/882 = 0.823` | line 126 |
| quantise+dequantise only (3.25 over 283 calls) | `26 × 3.25/283 = 0.299` | line 365, `11.5 µs/call` |

| composition | wall | vs 152.59 | vs 153.20 | vs 175.14 today |
| --- | --: | --: | --: | --: |
| §4 grain, host held fixed (`137.003 + 27.91`) | **164.91** | +12.32 | +11.71 | −10.23 |
| plus the instrument's own 6.34 | **171.25** | +18.66 | +18.05 | −3.89 |
| full §2 composition (`142.34 → 137.00` + 26.46 + 6.34) | **171.00** | +18.41 | +17.80 | −4.14 |
| device moved + *their* 14.86 + 0.62 host | **152.48** | −0.11 | −0.72 | — |

**The defensible answer is 171.0–171.3 ms/token**, a gap of **+17.8 to +18.7 ms**. The 152.48 row is
an arithmetic exercise, not a configuration: it holds our device next to their host, which is exactly
the mixed-grain comparison the document itself rejects at line 354-356.

**Why "6.10 ms" is not a sum of these rows.** The two moves' combined device gain is
`5.138 + 0.204 = 5.34 ms`. Enumerating every pairing the table allows:

| way of computing the two moves | gain |
| --- | --: |
| `38.54 − 33.96` (doc's §5 pair, unequal row sets) | 4.58 |
| `38.536 − 96 × 0.3479` (like-for-like) | 5.14 |
| `38.536 − 96 × 0.3537` (class mean) | 4.58 |
| `49.44 − 48.38` (doc's full-vs-device pair) | 1.06 |
| `48.585 − 48.381` (like-for-like) | 0.20 |
| **like-for-like sum** | **5.34** |
| doc's sum (mis-paired) | 5.64 |
| plus the GDN-group row | 5.62 / 5.92 |
| **6.10** | **produced by no pair of rows in either file** |

The nearest defensible figure is **5.34 ms of device**, and at the class mean it is **4.58 ms**.

**Step 4 — the gate/up move is at best neutral.** `1511.9 = 2 × 755.95`, and ours is 759.1 µs/call,
so the fused call is 0.4% faster than break-even: grouping buys **0.20 ms** and only if the reference's
fused call streams at `2 × 759.1 = 1518.2`. The document states this itself at lines 269-271 — "if it
instead streams at our narrow call's ~772 us … grouping them would cost that much device" — and
`32 × 2 × 759.1 = 48.582` is identical to ours. The whole 48-submit GDN grouping is worth at most
+0.34 ms of device by the same arithmetic (A1).

**Where the 6.10 could have come from, stated so it is not re-derived as evidence.** `4.58 + 1.06 =
5.64`, plus the `2560×1024` row's `+0.27` gives `5.91`, plus `0.19` of rounding on the first two gives
6.10 — i.e. three mis-paired cells. Every one of those cells is a full-vs-submit or
one-domain-vs-two mismatch. There is no subset of these rows that adds to 6.10 with consistent units.

---

## Ranked work list

| rank | action | why | size |
| --: | --- | --- | --- |
| 1 | **Do not plan against §5's delta column or its `+5.23` decomposition.** Rebuild it on one grain: submit-only, both domains, like-for-like rows. Until then the plan's target comes from rows that sum to 143.6% of their own total, with one row at 109.4%. | component exceeds total; deltas do not add | the plan's premise |
| 2 | **Fix the reference `2560×4096` rate to one number and say which:** 347.9 (domain 0), 353.7 (class mean), or 366.0 (domain 1). §5 and §6 currently print two. | 347.9 vs 353.7 vs 366.0 | 5.14 vs 4.58 of the 5.34 lever |
| 3 | **Recalculate the two-point fit with 62.91 MB and 2.62 MB.** The result (25 µs + 31.8 GB/s) is physical, so delete the "not physical" caveat *and* stop claiming the intercept is measured. Keep the `2560×4096` excess (+45.5 µs); it is the one claim that survives. | the caveat is an artefact of a 2× byte error | the section's four predictions and its slope |
| 4 | **Check whether `FUSE_ALPHA_BETA` is live in the shipped run.** `npu_linear.py:1022` is `True`, but §5's GDN row (`72` submits = `8192+4096+64`) is the pre-fusion count. If α/β is already fused at 64, the GDN lever the plan would chase is partly banked; if it is not, `npu_linear.py` and the capture disagree about the tree. | GDN group **72 (table)** vs **48 (fused)** vs **24 (fused α/β, grouped)** | census rows + `npu_linear.py:1022` + the `fuse_linears` gate | MEDIUM |
| 5 | **Delete the `1.00` in "2.1 ms (1.06 + 1.00)".** No row produces it. The GDN group's device delta is +0.29 to +0.34, and line 368 already prices the same lever at ~0.5. | fabricated term | 1.0 ms |
| 6 | **Fix `elementwise`: 8.34 excludes `_swiglu_pack`; inclusive is 10.11 (+2.83, not +4.60).** And name the capture behind 12.94 — `delta-rows.md:53` prints 13.73 for the same class. | label contradicts its own number | +1.45 of the host gap |
| 7 | **Take `quantise+dequantise 3.25` and `GDN scan 5.39` out of the "ours from the capture" table, or name `fast3` as the capture for those rows.** `decode-kernels-512` has no `fused_phases`; the value must come from `fast3`, where the phase rows give 2.11. | rows from a different artefact | 3.25 vs 2.11 |
| 8 | **Rewrite §9's bound.** 12.43 + 5.23 = 17.66 against a 22.55 wall gap leaves 4.89 uncovered, not 9; and quantise/dequantise is already inside the 12.43. | the sentence a plan checks itself against | ~4.4 ms |
| 9 | **Delete "310 µs per GEMM" as the reference's rate** — it is the 33.79 GB/s ceiling. Reference is 347.9–353.7 µs, 29.7–30.2 GB/s. | a bound quoted as a measurement | the number a reader copies |
| 10 | **Fix `12352 = 8192 + 4096 + 32 + 32` to `12288 + 64`** and reconcile it with line 236's own `72`. | the doc contradicts itself two lines apart | correctness |
| 11 | **Add the missing `rockchip_linear_1_2560_2560 × 1` row to the census per-kernel table.** Its rows sum to 258 against its own `linear-wall 259`, and that missing row is where a "258" submit count comes from. | 258 vs 259 | 1 call, 0.22 ms |
| 12 | **Re-derive the GDN-group delta.** Ours `25.062` / `28.315` against theirs `24.777` / `27.979`: delta **+0.29 to +0.34**, not the 1.06 + 1.00 the text implies, and 26 fewer submits. | unequal row sets | 1.8 ms |
| 13 | **State the honest target from these rows: 5.34 ms of device (4.58 at the class mean), wall 171.0–171.3, gap +17.8 to +18.7 ms.** Do not quote 6.10 as derived from this table. | 6.10 is a sum of three mis-paired cells | 0.8–1.5 ms of overstatement, and an unchanged host |
| 14 | **In `int8-name-reconciliation.md`, correct §1.2's attribution of the 1.9494 factor** (the named four rows hold 2.67 of the 11.88 GMAC the ratio requires) and **label §2's checks 1-3 "prefill"**, since the `392 + 83`, `130 + 62` and `83` figures are all prefill while the section reconciles decode. | the doc's headline conclusion (457.4793 = 457.4793) stands; two of its supporting sentences and its decode/prefill framing do not | none on the conclusion |
| 15 | **Restate the two moved rows as a trade, not a target: this is not a 6.10 ms gap to close, it is 5.34 ms of device to reach parity while the host is unmoved.** | the plan's success criterion | the whole plan |
