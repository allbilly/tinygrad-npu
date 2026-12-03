<!-- measured column: both engines' own ordered call logs, segmented by the same
     attention-marker rule. One instrumented prefill per engine; totals are inside
     the call sites, not wall. -->
| layer | ref | ours | delta | device (ref) | top kernels (ours) |
|---|---:|---:|---:|---:|---|
| prologue | 16.23 | 21.01 | +4.78 | 5.91 | other 11.88, lin_128_12288_1536 3.04, lin_128_8960_1536 1.71 |
| L1 | 8.69 | **8.69**\* | **0.00** | 4.47 | other 3.57, lin_128_12288_1536 3.08, lin_128_1536_2048 1.27 (pre-pack names) |
| L2 | 8.72 | **8.62**\*\* | **-0.10** | 4.45 | other 3.43, lin_128_12288_1536 3.03, lin_128_1536_2048 1.26 (pre-pack names) |
| L3 | 9.63 | 11.25 | +1.62 | 4.74 | other 4.03, lin_128_12288_1536 3.06, lin_128_1536_2048 1.27 |
| L4 | 10.54 | 11.88 | +1.33 | 5.02 | other 4.47, lin_128_12288_1536 3.08, lin_64_1536_4096 2.47 |
| L5 | 8.71 | 10.20 | +1.49 | 4.44 | other 3.40, lin_128_12288_1536 3.07, lin_128_1536_2048 1.28 |
| L6 | 8.68 | 10.16 | +1.48 | 4.46 | other 3.42, lin_128_12288_1536 3.06, lin_128_1536_2048 1.25 |
| L7 | 8.63 | 10.25 | +1.62 | 4.41 | other 3.54, lin_128_12288_1536 3.05, lin_128_1536_2048 1.26 |
| L8 | 9.57 | 11.19 | +1.62 | 4.70 | other 3.98, lin_128_12288_1536 3.07, lin_128_1536_2048 1.26 |
| L9 | 10.45 | 11.74 | +1.29 | 5.00 | other 4.41, lin_128_12288_1536 3.05, lin_64_1536_4096 2.47 |
| L10 | 8.71 | 10.18 | +1.47 | 4.44 | other 3.39, lin_128_12288_1536 3.10, lin_128_1536_2048 1.28 |
| L11 | 8.63 | 10.16 | +1.54 | 4.41 | other 3.42, lin_128_12288_1536 3.05, lin_128_1536_2048 1.29 |
| L12 | 8.67 | 10.25 | +1.58 | 4.43 | other 3.46, lin_128_12288_1536 3.04, lin_128_1536_2048 1.32 |
| L13 | 9.71 | 11.25 | +1.54 | 4.73 | other 4.02, lin_128_12288_1536 3.12, lin_128_1536_2048 1.26 |
| L14 | 10.34 | 11.71 | +1.37 | 4.94 | other 4.39, lin_128_12288_1536 3.06, lin_64_1536_4096 2.50 |
| L15 | 12.98 | 15.25 | +2.27 | 7.65 | lin_128_12288_1536 5.97, other 3.88, lin_64_1536_4096 3.69 |
| L16 | 12.99 | 15.19 | +2.20 | 7.67 | lin_128_12288_1536 6.01, other 3.78, lin_64_1536_4096 3.69 |
| L17 | 12.96 | 15.17 | +2.21 | 7.68 | lin_128_12288_1536 6.02, other 3.77, lin_64_1536_4096 3.69 |
| L18 | 13.75 | 16.07 | +2.32 | 7.88 | lin_128_12288_1536 5.99, other 4.27, lin_64_1536_4096 3.71 |
| L19 | 14.77 | 16.82 | +2.05 | 8.23 | lin_128_12288_1536 5.98, lin_64_1536_4096 4.95, other 4.78 |
| L20 | 13.00 | 15.31 | +2.31 | 7.64 | lin_128_12288_1536 6.08, other 3.84, lin_64_1536_4096 3.69 |
| L21 | 13.01 | 15.25 | +2.24 | 7.68 | lin_128_12288_1536 5.95, other 3.87, lin_64_1536_4096 3.73 |
| L22 | 12.93 | 15.29 | +2.36 | 7.66 | lin_128_12288_1536 6.01, other 3.85, lin_64_1536_4096 3.69 |
| L23 | 13.76 | 15.97 | +2.20 | 7.91 | lin_128_12288_1536 6.00, other 4.22, lin_64_1536_4096 3.70 |
| L24 | 14.80 | 16.81 | +2.01 | 8.22 | lin_128_12288_1536 5.97, lin_64_1536_4096 5.01, other 4.75 |
| L25 | 12.96 | 15.23 | +2.28 | 7.66 | lin_128_12288_1536 6.02, other 3.77, lin_64_1536_4096 3.73 |
| L26 | 13.00 | 15.20 | +2.20 | 7.66 | lin_128_12288_1536 6.02, other 3.76, lin_64_1536_4096 3.74 |
| L27 | 12.99 | 15.28 | +2.29 | 7.65 | lin_128_12288_1536 5.97, other 3.88, lin_64_1536_4096 3.74 |
| L28 | 13.80 | 16.11 | +2.31 | 7.93 | lin_128_12288_1536 6.13, other 4.19, lin_64_1536_4096 3.73 |
| L29 | 14.79 | 16.80 | +2.01 | 8.21 | lin_128_12288_1536 6.07, lin_64_1536_4096 4.92, other 4.73 |
| L30 | 12.95 | 15.34 | +2.40 | 7.66 | lin_128_12288_1536 6.03, other 3.85, lin_64_1536_4096 3.73 |
| L31 | 13.01 | 15.26 | +2.25 | 7.67 | lin_128_12288_1536 5.99, other 3.86, lin_64_1536_4096 3.69 |
| L32 | 13.09 | 15.50 | +2.41 | 7.69 | lin_128_12288_1536 6.06, other 3.92, lin_64_1536_4096 3.80 |
| L33 | 13.75 | 16.18 | +2.43 | 7.91 | lin_128_12288_1536 6.05, other 4.37, lin_64_1536_4096 3.69 |
| L34 | 27.82 | 30.18 | +2.36 | 20.80 | lin_1_24384_1536 12.27, lin_128_12288_1536 6.08, other 5.40 |
| **ALL** | **429.04** | **499.93** | **+70.89** | | |

## The shipped row after the pack, measured per interval

The table above uses ordered call sums from `ours-calls.jsonl` and
`ref-gemma4-schedule/run3/calls.jsonl`. Its prologue includes block 0. Its row `Lk` starts
at block `k`'s attention, so it maps to stamp interval `k+1`. `layer-table-shipped.md` is
superseded by the measured interval table below.

The instrument that settles it is a stamp at each attention call (`replay_c.SITE_STAMPS`): one clock
read per layer boundary, ~35 per prefill, in both arms. Consecutive stamps give the **wall** of one
interval - block k's second half plus block k+1's first half - so the pack's effect on block k is
that interval's paired delta. The marker clock read has the same cost in both arms, and the
intervals sum to the trial's wall to the millisecond, so this is a valid A/B where `SITE_TIMING`
(1063 timed calls) is not: per-call timing turned the pack's -5.40 ms into +26.7 ms.

`abba-block0-stamps`, in-process ABBA, 3 rounds, A/B/B/A, `--trial-temp 69`, pack installed in both
arms and **only block 0** packed, so the only difference between arms is L1's FFN:

| quantity | round 0 | round 1 | round 2 |
| --- | --: | --: | --: |
| interval 1 (block 0's o_proj -> FFN -> block 1's qkv), off - on | **+1.65** | **+1.67** | **+1.65** |
| median of the other 35 intervals, off - on | +0.04 | -0.03 | +0.01 |
| mean of the other 35 intervals, off - on | +0.00 | -0.14 | -0.15 |
| whole prefill, off - on | +2.09 | -3.41 | -3.51 |

The effect is **local to L1's interval and 1.66 ms**, reproduced to 0.02 ms across three rounds,
while every other interval is flat. The whole-prefill column in the same run is *mixed*
(+2.09 / -3.41 / -3.51) because two `on` trials' device time spiked to 247.8 and 250.6 ms against
238.7; that is what makes the per-interval reading the usable one.

That also retracts the two cross-run numbers this section used to carry: `abba-packl1-guardfix-r2`'s
"-8.83 for block 1 alone" and the instrumented "10.67 -> 8.74". Both compared *different sessions*:
the same off configuration reads 550.0, 542.6, 546.4 and 537.3 ms across four runs, a 13 ms spread
that is larger than any single-block effect. The paired interval is immune to it, because a
session-level offset shifts every interval of an arm equally and cancels in the difference.

The block-0 delta belongs in the ordered table's prologue. The table's L1 row is block 1,
whose paired saving is in stamp interval 2. The whole-prefill control spread cannot establish
parity for a single interval.

## L1, measured

\*\* **L2 is 8.62 ms against the reference's 8.72**: pre-pack 10.13 minus the paired per-interval
delta of packing block 1 alone, `abba-block1-l2` (3 rounds): interval 2 = **+1.75 / +1.49 / +1.28**
while the other 35 intervals read median +0.16 / +0.28 / -0.65. That run also carries the
**single-block logits gate**: bitwise `ab0fd5e8`, 262144 values, `max_abs_diff 0.0`, 297 submits /
1302 tasks, pack_kernels 0 -> 2, and its intervals sum to the trial wall (642.00 = 642.00).

\* **L1 is 8.69 ms against the reference's 8.69**, from the clean pre-pack value (10.35) minus the
paired per-interval delta of the shipped change (-1.66 ms, `abba-block0-stamps`, 3/3 rounds, every
other interval flat). On the instrumented basis the same pair reads 10.67 -> 9.01 (+0.32), inside
this harness's 2.2 ms identical-arms spread. The pre-pack per-family column below is the snapshot
the gap was decomposed from; it is not the current tree.

L1's segment from the same rule, by family. Our `lin_*` calls include the quantise, dequantise and
syncs the reference bills as separate calls, so only the totals are like-for-like. The "ours"
column below is the **pre-pack** run; the post-pack numbers are in the table after it:

| class | ref ms | calls | ours ms | calls | delta | ref/call | our/call |
| --- | --: | --: | --: | --: | --: | --: | --: |
| lin_128x12288x1536 (gate/up) | 1.72 | 1 | 3.08 | 1 | **+1.36** | 1.722 | 3.078 |
| attention | — | 0 | 1.09 | 1 | +1.09 | — | 1.092 |
| lin_128x1536x2048 (qkv/o) | 0.95 | 2 | 1.27 | 2 | +0.32 | 0.477 | 0.636 |
| lin_128x2560x1536 | 0.37 | 1 | 0.60 | 1 | +0.23 | 0.369 | 0.602 |
| lin_64x1536x4096 (down) | 1.03 | 2 | 1.24 | 1 | +0.21 | 0.513 | 1.239 |
| activation (gelu) | 1.01 | 2 | 1.20 | 1 | +0.19 | 0.506 | 1.205 |
| lin_128x1536x512 | 0.28 | 1 | 0.38 | 1 | +0.10 | 0.282 | 0.380 |
| lin_128x256x1536 | 0.12 | 1 | 0.20 | 1 | +0.08 | 0.120 | 0.204 |
| rmsnorm | 0.06 | 2 | 0.13 | 3 | +0.08 | 0.028 | 0.045 |
| dequantise | 0.29 | 6 | fused | — | −0.29 | 0.049 | — |
| quantise | 0.32 | 5 | fused | — | −0.32 | 0.064 | — |
| other (copies, glue) | 2.54 | 33 | 1.14 | 19 | −1.40 | 0.077 | 0.060 |
| **L1 total** | **8.69** | **56** | **10.35** | **31** | **+1.65** | | |

The same segment after the pack, per call, with the delta that closes it:

| call | pre-pack | shipped | delta |
| --- | --: | --: | --: |
| `rockchip_linear_128_12288_1536` (gate/up; dequantise removed) | 3.103 | 1.911 | **-1.19** |
| `rockchip_gelu_128_6144` (the pack replaces it) | 1.155 | - | **-1.16** |
| `rockchip_linear_64_1536_4096` (the pack now runs inside it) | 1.278 | 1.794 | +0.52 |
| `rockchip_linear_128_1536_2048` x2 (o_proj) | 1.302 | 1.536 | +0.23 |
| `rockchip_attn_128_512` | 1.038 | 1.065 | +0.03 |
| `E_32_512_3_4` x5 (norm apply) | 0.651 | 0.416 | -0.24 |
| `r_128_384_4` x5 (norm reduce) | 0.249 | 0.236 | -0.01 |
| `rockchip_linear_128_2560_1536` (qkv) | 0.623 | 0.552 | -0.07 |
| `rockchip_linear_128_1536_512` | 0.409 | 0.367 | -0.04 |
| `rockchip_linear_128_256_1536` | 0.220 | 0.213 | -0.01 |
| `E_65536_3` (appears with the pack) | - | 0.039 | +0.04 |
| **L1 total (31 calls)** | **10.67** | **8.74** | **-1.93** (cross-run) |

The mechanism account closes: **-1.19 - 1.16 + 0.52 = -1.83** of the -1.93, the rest being the
norm apply and per-call noise. This table is the *composition* - which call lost what - taken from
two instrumented runs, so its total is cross-run (M614). The total used above is the paired
per-interval **-1.66 ms** (`abba-block0-stamps`); the two agree to 0.27 ms. The call count is unchanged at 31 because the GELU kernel disappears
and one `E_65536_3` appears - the `diff` of the two ordered lists is exactly those two names, so no
other work moved into or out of the segment.

The attention row is a boundary artefact of the marker rule (the reference puts that call in the
previous segment), not a measured difference. The gate/up row is real and is the largest item.

## Whole-prefill class totals, measured

| class | ref ms | ours ms | delta | note |
| --- | --: | --: | --: | --- |
| device submit | 239.59 | 236.4 | −3.2 | parity |
| attention | 41.45 | 42.4 | +0.9 | parity |
| dequantise | 12.85 | 70.9 | +58.0 | the reference bills its gate/up dequantise inside `other`; ours sits inside the fused Linear call, so this row is not like-for-like |
| quantise | 12.04 | 22.2 | +10.2 | |
| copies | 22.04 | — | — | ours are inside the fused call |
| other + glue | 101.06 | 82.3 | −18.8 | |
| Linear calls (fused: device+dq+qz+syncs) | — | 352.4 | — | |
| **total** | **429.04** | **499.93** | **+70.89** | matches the certified cell's +70.43 |

### Call sums and wall time

The oNPU ordered trace sums to 429.04 ms, including 239.59 ms of `ROCKCHIP:` calls.
Our ordered pre-pack trace sums to 499.93 ms. In the separate pre-pack `pack-classes/off2.log`
run, the medians are 507.79 ms wall, 238.10 ms blocking ioctl, and 269.66 ms wall minus ioctl.
The two local traces use different timers, so their totals cannot be combined into a host budget.

### The residual/norm fusion ceiling

The residual add is **already inside the dequantise**: `key.residual` emits
`dst[j] = (float)s[j] * a * w + r[j]` (`npu_linear.py:892`, `:905`), and the model passes the stream
as `residual=` (`model.py:576`, `:793`, `:834`). The buffer that dequantise writes **is** the residual
stream — the model's `x` — and the next block accumulates into it, so it cannot stay in int32 and its
fp32 write cannot be dropped. What a "dequantise + residual + norm" fusion could still remove is the
**separate rmsnorm pass** that reads that buffer:

| kernel | ms | calls |
| --- | --: | --: |
| `rmsnorm_256` | 3.81 | 52 |
| `rmsnorm_512` | 1.72 | 13 |
| **whole rmsnorm class** | **5.53** | 65 |

5.53 ms is an upper bound in this trace. The next Linear still needs the normed output, so the
fusion can remove the norm's read of the fp32 state but still has to write the result.

## The reference's L1, per call (measured, not derived)

Segmenting the reference's own ordered log (`ref-gemma4-schedule/run3/calls.jsonl`, run 0 = the
429.04 ms cell) at its 35 `rockchip_cpu_attention` calls puts block 1 at **8.69 ms over 56 calls**,
which is the row the L1 table above was derived from. Its calls, largest first:

| call | ms | calls |
| --- | --: | --: |
| `rockchip_int8_128_12288_1536_sdk` (gate/up) | 1.722 | 1 |
| `rockchip_int8_64_1536_4096` (down) | 1.026 | 2 |
| `rockchip_cpu_attention` | 0.991 | 1 |
| `rockchip_int8_128_1536_2048` (o_proj) | 0.954 | 2 |
| **`rockchip_int8_gelu_pack`** | **0.902** | **1** |
| `COPY:ROCKCHIP->CPU` | 0.445 | 8 |
| `rockchip_int8_128_2560_1536` (qkv) | 0.369 | 1 |
| `rockchip_dequantize` | 0.295 | 6 |
| `rockchip_int8_128_1536_512` | 0.282 | 1 |
| `E_32_512_3_4` (norm apply) | 0.269 | 3 |
| `rockchip_quantize` | 0.248 | 4 |
| `E_8_128_128_2` | 0.246 | 1 |
| `r_128_384_4` (norm reduce) | 0.142 | 3 |
| `rockchip_int8_128_256_1536` | 0.120 | 1 |

Two facts this settles, and one it sizes:

* The reference's gate/up **does not dequantise**: it runs 1.722 ms of device and then feeds
  `gelu_pack`, which reads the int8 planes and writes the down projection's payload. Its whole
  gate/up + activation row is **1.722 + 0.902 = 2.62 ms**.
* Its dequantise class in this block is 0.295 ms over 6 calls (the projections whose output is an
  fp32 residual), not one dequantise per projection.
* Ours in the same block is gate/up call 3.08 (device 1.72 + dequantise 1.06 + sync 0.22 + quantise
  0.05) plus the separate GELU 1.16 = **4.24 ms**. That single row is **1.62 of L1's 1.65 ms gap**;
  everything else in the block is at or near parity (attention 1.04 vs 0.991, down 1.24 vs 1.026,
  o_proj 1.27 vs 0.954, qkv 0.60 vs 0.369).

## The FFN pack, re-opened: the guard that kept a third of it serial

`PACK_BATCH4` shipped inside a guard copied from `PACK_BAND`
(`key.k_offset + key.k <= pw_p`). `loop_band` hoists one plane pointer across a tile's rows and
really needs the whole K group inside one 4096-wide part; `loop_batch4` resolves every column
through `pk_plane`, so it does not. gemma4's second down group (k_offset 4096, k 2048) failed the
guard and ran the serial `loop_onepass`, which is 3.7x slower per element
(`check_ffn_pack_batch4.py 128 2048 4096`: 1.076 vs 3.959 ms; and at a part-crossing k0,
`128 2048 3072`: 1.077 vs 4.055). Dropping the guard for `batch4` only (`M613`) took the pack's
quantise slot from **57.74 to 31.13 ms** in model.

`abba-pack4-guardfix` (in-process ABBA, 3 rounds, A/B/B/A, `--trial-temp 69`, this fix + the
four-row loop + the four-way pool):

| | off (shipped) | on | delta |
| --- | --: | --: | --: |
| prefill median | 550.01 | 504.13 | **−45.9** |
| device | 239.54 | 239.62 | +0.1 |
| host | 310.47 | 264.47 | **−46.0** |
| submits / tasks | 297 / 1302 | 297 / 1302 | 0 |
| logits | `ab0fd5e8` | `ab0fd5e8` | bitwise, 262144 values |

3/3 paired rounds faster (0.8913, 0.9115, 0.9741). All of it is host: device is unchanged to
0.1 ms.

**That -45.9 does not survive the per-block instrument, and the reason matters.** Fifteen narrow
blocks each move their own interval by 1.2-1.7 ms (`abba-block0-stamps`, `abba-block7-stamps`), so
the sum of the per-block effects is **19-25 ms**, not 46. The extra ~20 ms in the whole-arm run is a
session offset: the same off configuration reads 550.0, 542.6, 546.4 and 537.3 ms in four runs on
this board, a 13 ms spread, and the `pack4` session's off arm sat at the slow end. The whole-arm
ratio (3/3 rounds) is still a paired result - it is the *magnitude* that a cross-session total cannot
carry. Quote the per-block deltas for a block, and 15 x 1.27-1.66 for the row.

## Wide FFN pack

The wide FFN uses two raw gate/up planes. Each of its three 4096-column down groups packs from both
planes and keeps its own scale. The down calls now declare both gate/up submits as dependencies.
The candidate does not use a shared-scale payload or the standalone dual writer.

| Class                       | Ours off (ms) | Ours on (ms) | oNPU (ms) | On vs oNPU (ms) | Provenance |
| --------------------------- | ------------: | -----------: | --------: | --------------: | ---------- |
| L16, stamp interval 17      |         15.88 |        13.13 |     12.99 |           +0.36 | Ours: paired ABBA change; absolute from the 12-trial control below |
| Whole prefill, host         |        279.32 |       276.97 |         — |               — | ABBA trial wall minus blocking ioctl time |
| Whole prefill, device       |        238.53 |       239.60 |         — |               — | ABBA blocking ioctl time |

[`abba-pack-block16-absmax/report.json`](abba-pack-block16-absmax/report.json) contains three ABBA rounds
at pinned CPU, DDR, and NPU clocks, with trial starts at 61.0–68.4 °C. Interval 17 improved by
2.59, 2.78, and 2.77 ms. Both captures
produce logits digest `ab0fd5e80c0b2c3c` with 297 submits and 1302 tasks.
The [wide payload gate](abba-pack-block16-absmax/payload-wide.log) verifies all three scale headers,
code arrays, and down outputs bitwise. The requested 12.99 ms L16 row is block 16, stamp
interval 17. No RKLLM layer trace is available.

The default enables this pack for 128-row blocks 15 and 16 only, listed one at a time in
`PACK_SEPARATE_LAYERS`. A two-row scratch variant passed the logits and payload gates but did not
reproduce the interval gain across rounds. Keep the four-row version. See
[the rejected two-row run](abba-pack-block16-rows2/report.json).

Each later block was added the same way: the on arm packed the shipped set plus one block, the off
arm kept the shipped set, and both arms read 297 submits / 1302 tasks with bitwise logits. An arm
whose host path is slower moves every interval, so a block's own effect is its interval delta minus
the median delta of the intervals it does not touch (`extra/rockchip/interval_delta.py`).

| Block | Interval | Paired delta (ms) | Arm offset (ms) | Own effect (ms) | Run |
| ----: | -------: | ----------------: | --------------: | --------------: | --- |
|    15 |       16 |             +4.01 |           +1.58 |          **2.41** | `abba-block15-additive-r2` |
|    16 |       17 |             +2.77 |           -0.01 |          **2.78** | `abba-pack-block16-absmax` |
|    17 |       18 |             +1.83 |           -0.66 |          **2.52** | `abba-block17-additive` |

The offset varies in sign and size between runs (+1.58, −0.01, −0.66) with device time unchanged, so
it is arm noise rather than the change. An earlier block-15 run read 2.21 ms with flat controls,
which agrees with its corrected 2.41 ms (`M618`).

The 12-trial control of the shipped tree ([`stamps-shipped-all`](stamps-shipped-all/report.json))
puts interval 17 at a **13.35 ms** median with a 0.42 ms range, against the reference
interval's 12.99 ms. The +0.36 ms is inside that interval's own spread, so L16 is on par by the
project's margin rule. Cross-session levels move by a few tenths of a millisecond, which is why
the paired change (2.59–2.78 ms) is quoted separately from the absolute gap.

The [ordered trace of the block-16-only build](block16-absmax-ordered/calls.jsonl) sums to 13.85 ms
across 27 L16 calls, against 12.99 ms across 65 reference calls. The layer boundaries match,
but the traces come from separate runs on different token IDs. The paired ABBA establishes the
local speedup.

**The whole wide set is now packed.** The checkpoint's `feed_forward_length` is 6144 for blocks 0-14
and 12288 for blocks 15-34, which are exactly the two-plane blocks, so `PACK_SEPARATE_LAYERS` is
`range(15, 35)`. `abba-allwide-additive` enabled them in one arm over the three already shipped:

| Interval | Block | Delta (ms) | | Interval | Block | Delta (ms) |
| -------: | ----: | ---------: | - | -------: | ----: | ---------: |
| 16, 17, 18 | 15, 16, 17 | −0.09, −0.16, −0.14 | | 27 | 26 | +1.73 |
| 19 | 18 | +1.99 | | 28 | 27 | +1.99 |
| 20 | 19 | +1.98 | | 29 | 28 | +2.03 |
| 21 | 20 | +1.77 | | 30 | 29 | +2.16 |
| 22 | 21 | +2.03 | | 31 | 30 | +2.08 |
| 23 | 22 | +2.01 | | 32 | 31 | +2.24 |
| 24 | 23 | +1.75 | | 33 | 32 | +2.09 |
| 25 | 24 | +2.09 | | 34 | 33 | +2.12 |
| 26 | 25 | +1.92 | | 35 | 34 | +2.06 |

The three intervals already packed read zero, the median of the 17 untouched narrow intervals is
−0.13, and all 17 new entries are positive, so each block pays on its own rather than in aggregate.
Both arms read 297 submits / 1302 tasks and logits `ab0fd5e80c0b2c3c`. The whole-arm comparison in
that run is 499.19 → 474.62 ms, 2/3 rounds, with a 9.2 ms device stall on the packed arm, which is
why the per-interval deltas are the local evidence.

## The prologue: a loader defect, not a kernel one

Interval 0 is the work before the first attention call. Measured on the ordered ledgers it is
**7.59 ms in the reference over 321 calls** and **10.85 ms in ours over 56 calls**, a +3.26 gap.
Two of our calls had no reference counterpart:

| kernel | ours | what it was |
| --- | --: | --- |
| `E_128_48_32_4_4` | 2.235 | the 16-chunk masked token-embedding gather, four chunks per submit |
| `r_65536_3_16` | 1.147 | its companion reduction over the 65536-row segments |

`Transformer.from_gguf` sets `model.embedding_packed` when `token_embd.weight` is Q8_0, but
`Gemma4Transformer.from_gguf` is a separate loader and never did, so the token embedding always
took the graph path. The checkpoint's entry is `(262144, 1536)` type 8, exactly what the packed
gather reads.

`abba-embedpack-r2` switches only the reader (`EMBED_PACKED`), one load, both arms sharing the
table: interval 0 moved **4.06 / 3.58 / 4.32 ms**, and the other 35 intervals carried a uniform
+0.65 ms arm offset at equal device time, so the reader's own effect is **3.40 ms**. Model logits
are bitwise `ab0fd5e80c0b2c3c` on 262144 values in both arms, 3/3 rounds faster.

That puts the prologue at **7.45 ms** against 7.59, so this row is closed. It does not touch the
interval 1-35 total, which is where the remaining +15.12 sits.

## The wall carried a lazy input tensor, not dispatch

**Correction.** This section first attributed the 22.98 ms outside the call sites to pool dispatch,
21.6 us over 1062 calls. That was wrong (`M619`). The cost is one lazy input:
`Tensor(ids, dtype="int32").reshape(1, -1)` is never realized, so `_prepare_jit_inputs` realizes it
inside every forward. A 512-byte realize costs 21-22 ms in this process (1.2 ms in a bare one), and
passing a realized prompt removes it.

| measurement | lazy prompt | realized prompt |
| --- | --: | --: |
| forward wall (5 trials each) | 468.5-469.0 ms | 445.99-446.81 ms |
| `wall - call sites`, `probe_prefill_sites` | 22.98 ms | **1.01 ms** |
| wall in the same probe | 449.9 ms | **433.3 ms** |

Both scaling controls had already excluded the dispatch story: skipping `thread_split` left 23.30 ms,
and 256 calls per segment left 22.62 ms. A cost that does not scale with calls or segments is not a
per-call or per-segment cost, and timing the JIT's own boundary found it in one run.

After the fix the same 12-trial control (`stamps-promptreal`) reads:

| metric | before | after | oNPU |
| --- | --: | --: | --: |
| interval 0, prologue and entry | 46.58 | **7.81** (spread 0.20) | 7.59 |
| intervals 1-35 | 436.58 | 434.92 | 421.45 call sum |
| prefill wall, ABBA median | 483.37 | **442.77** | 437.36 local API wall |
| device in the same trial | 238.38 | 236.89 | 239.35 driver busy |

So the 22 ms landed in interval 0 exactly as the per-call timing predicted, and the prologue entry is
now on par. Intervals 1-35 moved only inside their spread, so the remaining 13.46 against the
reference's call sum is not explained by this fix and is not a like-for-like comparison.

The ABBA wall above is the interleaved-harness number. The row's own harness then certified
**426.39 ms** (`verify437-gemma4`: 426.4 / 425.9 / 426.5, spread 0.1%, clocks pinned, zero drift),
which is 10.97 ahead of 437.36 and 52.7 ahead of the published 479.08, with decode 11.64 against
11.37. Its first attempt read 427.8 / 426.3 / 1315.3 and was discarded: the third trial's
`prefill_npu_ms` was 681.6 against 237.8 and 237.1, a 444 ms device stall.

Our own ordered call sums in the same session are 432.27 against 429.04, split as prologue 7.61
against 7.59, narrow 141.61 against 138.33, wide 283.05 against 283.12. That column drifts about
6 ms between sessions on our side alone (425.85 in `shipped-ordered`), so a few ms of "ahead" or
"behind" there is not stable enough to steer by. The wall and the device figure are.


With the wide packs, the packed embedding and the per-group payloads in place, the ordered ledgers
of the two engines disagree in our favour:

| segment | oNPU (ms) | ours (ms) | delta (ms) |
| --- | --: | --: | --: |
| prologue (before first attention) | 7.590 | 7.536 | −0.053 |
| narrow blocks 0-14 | 138.33 | 138.39 | +0.05 |
| wide blocks 15-34 | 283.12 | 279.93 | −3.19 |
| **whole prefill** | **429.04** | **425.85** | **−3.19** |

`shipped-ordered` is one instrumented prefill of the shipped tree; its own wall is 449.9 ms, of
which the call sites are 427.0. The difference is **22.98 ms outside every call site**, and it is
not in-segment overhead: `replay_env` splits it as **0.10 in-segment + 22.88 between segments**.

That number is per call, not per segment. `shipped-ordered-seg256` raises the replay segment from
64 to 256 calls (17 segments become 5) and the outside-site time only moves 22.98 → 22.62 ms, which
agrees with the earlier `abba-seg256` result (−0.29 ms, 20% spread). At 1062 call sites the
remainder is **21.6 us of pool dispatch per call**.

So the per-layer kernels are done: every block is within a few tenths of the reference, and the
wide set is ahead. Closing the row's 15.12 ms means making one call site cheaper or making fewer
of them, which is a dispatch change that helps every layer at once, not a per-layer change.

## What the pack still cannot do

The pack's *arithmetic* is not the open item any more (the guard fix above took the quantise slot
from 57.74 to 31.13 ms). Three limits remain, each measured:

**The other wide blocks keep the graph activation.** Only L16 has passed the in-model wide-pack
gate. Each wide gate/up has two 12288-wide plane buffers. The shared-scale payload experiment
(`abba-packwide`, one pack per block, one shared row scale) is **invalid** - relative RMS 0.982 -
because the narrow block's second down group is `m=128, k=2048` through the single-chain path, which
reads rows at stride `k`, and a 6144-stride payload cannot be expressed by that reader:

```
pack rows=128 half=6144 pw=4096 blocked=True separate=False
down k=4096 k_offset=0    payload_stride=6144 m=64  m_rows=128
down k=2048 k_offset=4096 payload_stride=6144 m=128 m_rows=0
```

Giving each group its own region - one dual pack writing two payloads, so every reader keeps
stride = its own `k` - is built and gated: bitwise on both payloads (0/524800, 0/262656 bytes
differing, live negative control), and **1.10-1.25x slower than two dispatches** (1.102 vs 0.997 ms
per block). Rejected on speed; see `pack-dual-rewrite.md`. L16 instead uses a per-group writer.

**The wide-block GELU stays.** `E_524288_3` is `up * gelu(gate)` over 128 x 12288 (1,572,864
elements, 1.52 ms/call, 0.97 ns/element). Replacing it with `ffn_tail_native`'s custom kernel, same
planes, one process, `thread_split` installed:

| arm | ms (run 1 / run 2) | ns/element | vs graph |
| --- | --: | --: | --: |
| graph `gelu(gate)*up` | 3.631 / 3.573 | 2.31 / 2.27 | - |
| `ffn_tail_native` custom kernel | 5.445 / 5.044 | 3.46 / 3.21 | **1.4994x / 1.4119x** |

Outputs are **bitwise identical** (`max|diff| = 0`) and the custom arm is 29-36 ms slower per
prefill at 20 calls. Wide blocks outside L16 keep the graph kernel.

**The narrow pack still spends more than the GELU it replaces** until the down projection's own
quantise is removed with it: the pack writes the down payload, so the saving is the whole
`gate/up dequantise + GELU + down quantise` chain. That is what the `abba-pack4-guardfix` arm
measures, and it is quoted above rather than re-derived here.

## The gate/up kernel: device parity, host gap, and why the reference's loop is not portable

The per-family device split (id-paired probe) is the decisive number:

| family | site ms | device ms | host ms | calls | us/call |
| --- | --: | --: | --: | --: | --: |
| 12288 x 1536 (gate/up) | 181.52 | **94.50** | **87.03** | 55 | 3300 |
| 1536 x 4096 (down) | 103.75 | 80.42 | 23.33 | 82 | 1265 |
| 1536 x 2048 (qkv/o) | 28.14 | 19.82 | 8.32 | 43 | 654 |

The reference's gate/up device is 94.70 ms for the same family — **parity**. Its whole L1 advantage is
that it never materialises the 12288-wide fp32 dequantise: its pack reads the int32 planes and writes
the int8 payload directly.

A verbatim port of the reference's exported pack loop is **not** the fix. Measured on identical
buffers, serial, best of 7, one 4096-wide part (524288 elements):

| loop | ms | ns/element | note |
| --- | --: | --: | --- |
| reference `part` | 8.249 | 15.73 | 4x redundant: it batches rows but increments `row` by 1 |
| our `loop_batch4` | 4.380 | 8.35 | no dump, serial |

De-duplicated, the reference's serial arithmetic is ~3.9 ns/element, so the published ~0.9 is its
4-thread pool, not a better scalar loop. Our serial form is ~2.3x the reference's serial arithmetic;
the port target is therefore the inner arithmetic and the pool, not the loop skeleton.

## Reproduce the L16 comparison

With the board clocks pinned, run:

```sh
DEV=CPU .venv/bin/python extra/rockchip/ab_fused_host.py --which packsep \
  --pack-block-index 16 --rounds 3 --trial-temp 69 --out docs/rknpu/results/abba-pack-block16-recheck
```

Read `layer_deltas.per_round[*][17]` for the paired L16 savings and `trials[*].layer_ms[17]`
for each wall reading. The control retains the narrow packs. Require all three paired savings
to agree in sign, offsets `[0, 4096, 8192]` only in the candidate, 297 submits and 1302 tasks per
trial, and logits digest `ab0fd5e80c0b2c3c` in both arms.
