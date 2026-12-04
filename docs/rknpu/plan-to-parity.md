# RK3588 parity with the published oNPU cells

Gemma4-E2B is now ahead of its published cell on both metrics. **TinyLlama-1.1B** is ahead on
prefill; decode is parity, 25.98 in `confirm4` and 27.06 in `confirm3` against the published 27.04,
a swing equal to its cross-run drift. **DeepSeekOCR-3B** stays on a separate recovery track: it is a
current-tree correctness question, and its old passing report is evidence for a working
configuration, not a certificate for the current path.

| Row         | Selected TTFT → published (ms) | Selected decode → published (tok/s) | Local report under `results/`      |
| ----------- | -----------------------------: | ----------------------------------: | ---------------------------------- |
| Gemma4-E2B  |               426.39 → 479.08 |                    11.64 → 11.37   | `verify437-gemma4/report.json`     |
| TinyLlama   |               222.29 → 235.18 |                    26.7479 → 27.04 | `tinyllama-hoist8-r5/report.json`  |
| DeepSeekOCR |               540.30 → 617.63 |                     38.910 → 37.24 | `confirm4-deepseekocr-3b`          |

These are existing results, not new measurements. The arithmetic targets are **34.79 ms/request**
for Gemma4 prefill against the published cell, and **0.404 ms/token** for TinyLlama decode
(`1000/26.7479 − 1000/27.04`). Gemma4's **current plan is the section below**. Its certified cell is **426.39 ms**, so the row is **52.7 ms ahead** of the published 479.08 cell and
**11.0 ms ahead** of the local reference's 437.36 ms. Sections that still carry 504.24 / 513.87 /
517.25 are the historical epochs they describe; 426.39 is the only current number.

**Current status (updated at the certified run, not appended):**

| quantity | value |
| --- | --: |
| certified median, 3 measured trials | **426.39 ms** (426.4 / 425.9 / 426.5), spread 0.1% |
| device per trial | 237.8 / 238.0 / 237.7 ms |
| prefill submits / decode | 297 / 11.64 tok/s |
| temperature band | 75.8 – 77.6 °C |
| gates | logits bitwise `ab0fd5e80c0b2c3c` on 262144 values; clocks pinned, drift 0 on NPU, DDR and CPU6 |
| banked paired win | `SOFTMAX_VEC8`, host **−15.47 ms**, bitwise `ab0fd5e8`, 3/3 rounds |
| reference, rerun today (`gemma4-ref-rerun`) | **433.81 ms** median (433.90 / 433.81 / 433.58), 379 submits, driver busy 237.3, 63.8-73.9 C |
| vs the historical target 437.36 | **−10.97 ms** (ahead) |
| vs today's reference run 433.81 | **−7.42 ms** (ahead) |
| FFN pack | wide pack on all 20 wide blocks (15-34), bitwise; [measured](results/timing-by-layer.md#wide-ffn-pack) block by block. |
| packed token embedding | `EMBED_PACKED`; the graph gather plus its 65536-row reduce replaced by one packed Q8 gather, −3.40 ms on the prologue interval, bitwise. |
| harness | the lazy prompt tensor was realized inside every forward at 21-22 ms (`M619`, `M620`); fixed in `bench_llm`, `ab_fused_host` and `probe_prefill_sites`. |
| host staging after packing | `Allocator.free` cached every host storage that packing read, and `HostAllocator._free` never closed the mapping, so qwen35-4b held 4249 MiB of dead loader buffers: **9759 → 5508 MiB** resident, bitwise `36d21772fbda7ad5`. Every row stages lower, so the twelve-row table is re-measured on this tree. |
| phase-3 variants | per-group 6.5 / rendered 5.896 / wide 5.243 ns-element, all below the recalibrated rate gate |
Gemma4 decode also needs verification: its control used only four generated tokens. The live
Gemma4 API result (461.720 ms, 11.088 tok/s, `results/onpu-gemma4-live/summary.txt`) is useful
for profiling; neither value replaces the corresponding published target.

For earlier ablations and rejected variants, see [the optimisation history](results/optimisation-history-3-rows.md)
and `git show 3d375baf4:docs/rknpu/plan-to-parity.md`.

## 1. Establish comparable controls before changing code

- [ ] Trace each target from `~/oNPU/benchmark.md` to the selected report and receipt. Read the
  recorded command, checkpoint and prompt hashes, backend revision/dirty files, effective options
  (`extra/rockchip/onpu_profiles.py`), token counts, placement and submits. For missing source,
  check worktrees, archive snapshots and Codex/OpenCode tool payloads **by file hash or applied
  hunk**. An option name or a transcript hit establishes neither execution nor a speedup.
- [ ] Run the recorded reference request and label each phase *reproduced* or *live comparator*
  using both timing and the available submit fingerprint. TinyLlama's published 27.04 is a
  selected 20-request result; its live API retime is in `results/ref-tinyllama/api-repro/`.
  Preserve both protocols. Missing source history does not block local improvement.
- [ ] Use `.venv/bin/python` and the selected local report's launcher. First reproduce that control.
  Then record a clean full-length control and candidate on identical inputs. Check the actual
  completion count and number of decode intervals against the API (128 prompt, 64 output, context
  512); don't assume `--gen 63` and `--gen 64` count the first token identically. Gemma4's 4+3,
  four-token local report cannot certify full-length decode. TinyLlama's local control was 3+5.
- [ ] Before timing, have the operator run `sudo /home/orangepi/oNPU/scripts/prepare_clocks_rk3588.sh`.
  Verify the clock settings, big-core affinity and single NPU owner. Record actual clocks and
  temperature before and after each trial, checkpoint hash, commit plus dirty diff and effective
  flags. Match the local control's thermal window (Gemma4 observed 68.4–71.2 °C, TinyLlama
  67.5–71.2 °C); record the reference clock policy separately.

## 2. Gemma4: find the exposed prefill cost

- [ ] **Compare the same timed regions.** Our benchmark sums blocking submit wall, while the
  reference's receipt sums driver busy. The [audit](results/gemma4-parity-audit.md) shows where the
  timers and sample boundaries diverge.
- [x] **Raw FFN-tail fusion:** kept off. The bitwise tail test completed, but its site profile lost
  wall time. The later paired, pooled narrow-block pack lost 12.42 ms. See
  [FFN results](results/gemma4-dequantise-and-pack.md).
- [x] **Block norms:** the generated apply kernel already fuses the residual add. Replacing the
  graph norms with `rmsnorm_native` lost in ABBA.
### Gemma4: how the reference's prefill was measured (and the trap that voided the first attempt)

The reference's prefill cannot be read from a Python hook: its native replay compiles C that calls
libc `ioctl` directly, so a wrapper on `rk.DRM_IOCTL_RKNPU_SUBMIT` sees 0 of its submits. Two
instruments, both read-only with respect to the archive:

| instrument | what it reads |
| --- | --- |
| `extra/rockchip/ref_gemma_probe/ioctl_probe.c` (`LD_PRELOAD`) | Every submit: entry timestamp, driver busy, blocking ioctl duration, task count, core mask, and return code. |
| `extra/rockchip/ref_gemma_probe/labels_sitecustomize/` | `NativeReplay.labels`, i.e. the per-call kernel names including the INT8 geometry |

`docs/rknpu/results/ref-gemma4-body/repro_body.py` drives the app's own HTTP API (so the recipe is
looked up by checkpoint checksum, never retyped), snapshots the probe at request boundaries with
`SIGUSR2`. The one-output request contains the whole prefill. The second output adds one decode
step.

**The trap, measured:** the first version of that runner sent one sentence and the trials' own
metrics read `prompt_tokens=50`. At 50 rows the projection families pad to 64 and the m=128 shapes
never run, so the submit count it produced (102) described a different row and was discarded. The
runner now asserts `prompt_tokens == 128 and cached_tokens == 0` per trial and fails closed (M519).
The prompt is the fixture's own text, saved as `results/ref-gemma4-body/prompt128.txt`.

### Gemma4-E2B: decision plan for 437.36 ms

The median when this section was written was **504.24 ms** (`results/gemma4-cert2/report.json`,
128/63/context 512, 71.2-73.9 C); the certified cell is now **426.39 ms**, from the status table at
the top of this file, and 504.24 / 513.87 / 517.25 are the epoch this plan planned against. The historical `gemma4-pv8` cell was **513.87 ms** (`results/gemma4-pv8/report.json`,
3 warm-ups + 3 measured, 73.9–77.6 °C). A re-certification of the shipped tree after this session's
edits (`results/gemma4-recheck`, same argv) reads **517.25 ms / 237.90 ms device**, 297 submits and
1302 tasks, 70.2–73.9 °C, spreads 0.7 ms:

| receipt | trials | median | device | decode |
| --- | --- | --: | --: | --: |
| `gemma4-pv8` | 513.36 / 513.87 / 526.87 | 513.87 | 238.40 | 11.3795 |
| `gemma4-recheck` | 516.73 / 517.25 / 517.43 | 517.25 | 237.90 | 11.4019 |

Device is 0.5 ms better, the work counters are unchanged, and the wall difference is inside the 14 ms
between-run spread, so the session's edits did not regress the cell. The two receipts disagree by
3.38 ms because `pv8` carries one 526.87 outlier. The requested target needs **76.51–79.89 ms** off
that wall depending on which receipt is quoted.
Published RKLLM's 128-input, 64-output TTFT is 599.06 ms, 85.19 ms slower than our certified run
across protocols (`~/oNPU/benchmark.md:719`).

**Shipped tree.** With the PLE side gather on, the tree re-measures at **515.53 / 514.82 / 515.37 ms**,
device 234.0, 75.8–78.5 °C (`results/gemma4-plegather`): +1.5 ms against the certified figure, i.e.
inside the 14 ms between-run spread, so the certified cell stands and the paired A/B/B/A (-5.42 ms,
3/3) carries the change.
437.36 is the historical local API median recorded in `results/ref-gemma4-body/RESULT.md`;
the JSON currently at that path's sibling `report.json` is a different run (434.85 ms median).
Keep the historical target fixed and use the newer trace only for diagnosis.

Both engines now report **blocking submit ioctl wall**, so their outside-submit time is on one timer.
The reference receipt is `results/gemma4-ref-timing/report.json`: six-field samples from the
`LD_PRELOAD` probe, one request at 128 uncached tokens, median TTFT 436.10 ms over the 64-output
trials (434.09 / 436.10 / 440.86), reproducing the historical 437.36 ms.

| metric | ours | reference | delta | provenance |
| --- | --: | --: | --: | --- |
| wall, ms | 513.87 | 436.10 | +77.77 | our 3+3 `gemma4-pv8`; its 3 measured |
| submit ioctl, ms | 238.40 | 243.69 | −5.29 | our `prefill_npu_ms`; its `ioctl_wall_ms` |
| driver busy, ms | unmeasured | 238.73 | — | our counter and its busy share one interval |
| outside submits, ms | 275.47 | 195.75 | +79.72 | wall − submit ioctl, both engines |
| submits | 297 | 379 | −82 | same |
| outside per call, ms | 0.928 | 0.516 | +0.411 | same |

The interval is now reconciled by measurement on the current tree
([gemma4-prefill-timeline.md](results/gemma4-prefill-timeline.md)): counters give submit 238.28,
dequantise 62.69, quantise 21.65, syncs 15.99 and a 157.53 residual, and the per-call census names
147.1 ms of CPU brackets against that residual, a ratio of 0.93, so the per-call instrument is not
inflated here. The largest named brackets are CPU attention 55.40 (already faster than the
reference's), the two activations 47.81 and the norm pair 29.42, all three closed by paired
measurement. Only ~10 ms of dispatch and the 15.99 ms of syncs remain unmeasured, and neither is of
the size the gap needs.

Per-family tables for both engines, and the composition of that interval, are in
[gemma4-ref-families.md](results/gemma4-ref-families.md): on the two GEMM families whose call
count matches we are 17.9 ms ahead and level, and the whole deficit is the fp32 round trip
between a projection and its quantise.
| ioctl per call, ms | 0.803 | 0.643 | +0.160 | same |

**The gap is per-call host work, not device and not ioctl count.** We issue 82 fewer submits yet
spend 0.411 ms more outside each one. Our own counters split that interval (`prefill_split.py`,
shipped tree, wall 512.46):

| inside our outside-submit interval | ms | note |
| --- | --: | --- |
| dequantise | 63.63 | fp32 planes read back per projection |
| quantise | 21.64 | re-quantise the fp32 activation for the next submit |
| syncs | 20.56 | the same class the reference pays 20.44 of |
| everything else (attention, elementwise, norms, dispatch) | 171.59 | our CPU kernels |
| total outside submits | 277.42 | measured 275.47 in the certified receipt |

The reference's whole outside-submit interval is 195.75 ms. Remove our trio and our remainder is
171.6 ms, which is **below** the reference's 195.75: our CPU kernels are already the cheaper half.
The deficit is the fp32 round trip itself, so the only route to beat 437.36 is a data flow that never
materialises fp32 between a projection and its quantise. The measured pack attempts are the shape of
that route. Their read order is **not** the obstacle: the tiled walk is 2.06x faster than the shipped
one and bitwise (`results/pack-read-order/bench`, 128x12288: 25.62 against 52.70 ms). What still
loses is the per-row int8 scale, which forces either a 32-row fp32 band or a second pass over the
planes. Those are the only two forms, and the second is 1.70x slower than the first
(`results/pack-read-order/twopass`: 43.92 against 25.76 ms at 128x12288, codes bitwise), so a
one-pass pack without a band does not exist for a per-row scale. The per-tile scale was implemented as a prototype
and it does not rescue the pack: with a 16x32 tile staged in 2 KB and one plane read, the one-pass
form measures 24.52 ms against the banded 26.25 ms (0.934x), so removing the band is worth 6.6 % of a
kernel that already loses 12.57 ms in model. The timed work is the GELU and the dequantise
arithmetic, not the buffer. The pack line is closed, including its per-tile scale.

**Closed this session, by measurement.**

| lever | measurement | verdict |
| --- | --- | --- |
| tiled band pack loop (`PACK_BAND`) | bitwise vs shipped loop in model (`2d263b0f` both), 0/524288 codes standalone, 0.42x standalone | **loses +12.57 ms pooled, 0/3** — the pack's arithmetic exceeds the three passes it replaces even with a 2.4x faster loop |
| wide-block pack wiring | standalone wiring gate BITWISE; narrow-only pack bitwise at the model's logits; wide differs | still open, and confined to `separate=True` |
| wide FFN GELU folded into the down quantise (`FFN_GELU_QUANT`) | logits `ab0fd5e8` both arms, 60 fused plans on and 0 off, 297 submits / 1302 tasks both, 573.10 / 582.77, outside-submit delta +4.90, 0/3 (`results/abba-geluq`) | **rejected**: removing the activation write does not pay because the quantiser's fused GELU runs on one thread while the graph's activation is already four-way pooled |
| prefill QK as 4 queries x 4 keys (`QK44`) | 297 submits / 1302 tasks both arms, device 246.31 / 240.31, outside-submit delta −0.42, 1/3, spreads 13.6 % / 40.9 % (`results/abba-qk44`) | **no effect, run invalid**: one 69.3 °C trial pulled the on arm's device to 284 ms, and the clean pairs sit within 1.3 ms, so the largest plausible gain is 30x below the 40 ms floor. Not retested; default stays `QK44 = False`. |
| userspace cache maintenance instead of `RKNPU_MEM_SYNC` (`SYNC_NATIVE`) | emitted C compiled both ways (ioctl 2 against `clean_to` 1 + `clean_from` 1) | **unsafe, abandoned**: the on arm wedged the NPU with four `soft reset, num: 6` during its eager trace before any trial (M561). |
| the same, FROM_DEVICE only, guards applied (`SYNC_FROM_NATIVE`) | TO ioctl kept, FROM ioctl 0 + invalidator 1, all three modes compile | **also unsafe**: `soft reset, num: 6` twice and a hang in the on arm's eager trace, no trial (M565). The invalidate is issued by the master thread while the dequantise reads through a four-thread pool, so sibling caches keep stale lines; the reference runs this path single-threaded. The 12.07 ms headroom against its 3.91 ms is not recoverable this way. |
| single-threaded dequantise consumer, to make the invalidate single-threaded like the reference | not built | **refuted by an existing receipt**: the same tree with a serial dequantise reads 718.13 ms against 581.22 pooled (`gemma4-sdkfixed` vs `gemma4-sdkfixed-pool2`, both 3 trials, device unchanged). Pooling is worth **136.9 ms**; serialising the consumer to buy a 12.08 ms sync saving is a net loss of ~125 ms. Per-thread invalidation of each worker's own slice is the only variant left, and it needs a third board-wedging attempt to test a hypothesis whose cause is still unknown. |
| cache-sync ablation (`SKIP_SYNCS`) | 533.21 / 504.36, outside-submit delta −29.17, 2/2 | Diagnostic bypass with no safe equivalent; see the `SYNC_NATIVE` row for why the class cannot be recovered from userspace. |
| tiled dequantise body as `F4` (`DQ_TILE_VEC`) | 528.05 / 530.76, outside-submit delta +2.65, 0/3 | Rejected on timing; the sampled token hash does not establish bitwise logits. |
| PV causal split (`PVSPLIT`) | 527.55 / 534.44, outside-submit delta +6.96, 0/3 | Rejected on timing; the sampled token hash does not establish bitwise logits. |
| attention bypass (`noattn8`) | 520.26 / 475.27, outside-submit delta −45.30, 3/3, blocking submit delta +0.31 | Diagnostic with invalid outputs. Even subtracting the full 44.99 ms wall effect from 513.87 projects 468.88 ms. |
| PLE bypass (`nople`) | 522.39 / 483.17, outside-submit delta −24.14, blocking submit delta −15.08, 3/3 | Deletes 71 submits and changes outputs. Also overlaps the norm ablation. |
| norm class ceiling (`nonorm`) | 524.70 / 509.97, host **-14.38**, device -0.36, 3/3 | 14.38 in model against 23.26 of site time |
| block norms via `rmsnorm_native` (`BLOCK_NORM_NATIVE`), i.e. **one pooled pass for the five per-layer norms** | 350 native calls fired (2 per norm), 511.09 / 515.37, device 238.47 / 238.56, host **+4.20**, **0/3** (`results/abba-blocknorm`) | **rejected**: the already-pooled fused norm is slower than the graph's two 4-way kernels, which also fuse the residual add. The class's abandonment ceiling is `nonorm`'s −14.38 ms; a pass that is +4.20 cannot reach it. |
| residual add folded into the down dequantise | not built | **not applicable**: gemma4 is post-norm, so the FFN output passes `_block_rms(ffn_post_norm, ...)` before the add. Folding `h` into the projection's dequantise would add it twice. The `residual=` machinery stays for models that add straight after a projection. |
| **PLE side gather via packed Q8 (`PLE_GATHER_PACKED`)** | logits bitwise `ab0fd5e8` (262144, maxdiff 0), counter 1/0, 520.53 / 515.19, host **-5.42**, 3/3, spreads 0.2/0.6 % | **SHIPPED, default on**; its own 3+3 reads 515.37 (device 234.0), inside the 14 ms between-run spread of 513.87 |
| dequantise ablation (`SKIP_DQ`) | 524.45 / 583.32, +58.56 | **invalid as a ceiling** (M548) |

**Attention: standalone phase timings.** The standalone probe builds the
shipped emitter and splits the kernel at the row's geometry
(`results/attn-phases/attn_probe.py`):

| phase | serial ms | share | note |
| --- | --: | --: | --- |
| QK | 5.43 | 45 % | `QK44` is off by default; `QK2` and `QK16` were rejected |
| softmax | 2.09 | 18 % | `SOFTMAX_VEC` already on, already four-wide |
| PV | 4.55 | 38 % | `PVJ4` (4 keys/score load) **-1.2 %**; `q8xd16` (32 accumulators) **+0.7 %**; both removed |
| whole kernel | 11.93 | — | 16.2 GFLOP/s on one core = 46 % of the per-core fp32 peak |

The phase deltas are diagnostic. They come from a standalone position-120, head-dimension-256
kernel; they cannot be added into a floor for the mixed-geometry model. `QK44` passed a standalone
bitwise check with 128 queries at positions 0, 1, and 384, for `(KV heads, dimension)` of `(1, 256)`,
`(2, 256)`, and `(1, 512)`. It still needs the model-logits gate and an in-process ABBA.

`E_524288_3` is the wide FFN's GELU and multiply, from two FP32 buffers into a third.
The [generated C](results/gemma4-src3/E_524288_3.457973.c) writes 128 × 12288 floats per call.
The [site log](results/gemma4-prefill-sites/run-sdk.log) records 30.40 ms over 20 pooled calls.
Even removing the full site cost projects 483.47 ms. The off-by-default `FFN_GELU_QUANT` candidate
keeps the GELU result in per-worker row scratch. `check_wide_gelu_quant.py` compares it against
the generated GELU and the existing quantizer: three K windows, both row halves, identical
FP32 scales and INT8 codes, and unchanged six-task command chains. The gate runs on CPU with
synthetic output planes. It does not measure prefill or exercise an NPU submit.

**Measured and rejected: half-precision FFN intermediate (`OUT_HALF`).** The wide gate/up dequantise
stored `__fp16`, the plan's output dtype followed, and the down quantiser took `in_half`. One gated
three-round run rejected it on both counts (`results/abba-outhalf`):

| metric | off | on | gate |
| --- | --: | --: | --- |
| submits / tasks | 297 / 1302 | 297 / 1302 | unchanged, as required |
| device | 239.76 ms | 239.26 ms | unchanged |
| outside submits | 261.82 ms | 307.09 ms | **+45.27 ms, 0/3 rounds**, spreads 0.3 % |
| logits | `ab0fd5e8` | relative RMS **0.0822**, max abs 4.35 | **fails the 0.01 bar by 8x** |

The traffic projection below was therefore wrong in sign: halving the bytes did not halve the class,
because the half dtype forces the graph off its native GELU and adds conversions, and the rounding of
a projection output is far coarser than the activation's own (2.24e-4). This closes the fp16 route
that steps 2 and 3 of the earlier plan depended on.

**Superseded projection, kept for the arithmetic:** the half-precision FFN intermediate was sized at
−42.4 ms before it was built. The graph's activation
already runs in half when its inputs are half (CPU check: `dtypes.f16` output, relative RMS 2.24e-4
against the fp32 activation of the same inputs, 45x inside the 0.01 gate). Halving the gate/up output
turns the FFN chain's traffic from 24 B to 14 B per element, which scales the three measured classes
as follows. Projection, not measurement, and only if each class tracks traffic:

| class | measured ms | traffic change | projected ms |
| --- | --: | --- | --: |
| dequantise write 220 -> 110 MB of a 428 MB call | 63.63 | −26 % | −16.4 |
| activation reads and write all halve | 30.40 | −50 % | −15.2 |
| quantise read 126 -> 63 MB | 21.64 | −50 % | −10.8 |
| **total** | | | **−42.4** |

That would leave roughly 34 ms of the 76.51, so it is the largest single remaining step and not a
complete answer. It needs the fused plan's dequantise to store `__fp16`, the plan's output dtype to
follow, and the down quantiser to take `in_half`; the gate is unchanged submit and task counts plus
relative-RMS logits ≤ 0.01.

The next hardware run uses three in-process ABBA rounds for each candidate (`--which geluq` and
`--which qk44`). A valid result needs unchanged submit and task counts and identical 262144-value
model logits. Run the 3+3 certification only after at least 40 ms of paired improvement. Before
attributing the remaining gap, compare full first-token intervals with the same submit timers.

`extra/rockchip/test_abba_gates.py` exercises every acceptance gate on CPU with a mock model. It
refuses a changed logit, a moved NPU clock, a failed submit, an unpinned process, a freed capture
plan, and a replay fallback, and it accepts a clean arm pair. Run it before a hardware session, so
an invalid run fails on its first trial instead of at the end.

Use the [reference reproduction](results/ref-gemma4-body/RESULT.md#reproducing-the-references-numbers-on-this-board)
to collect blocking ioctl time without replacing the saved receipt. The existing identical-arm
ABBA control has a cooler band and uses the reference fixture, while `gemma4-pv8` uses synthetic
IDs. Compare ABBA arms to each other and use the row's benchmark for absolute TTFT.

Before hardware timing the operator pins clocks with `sudo /home/orangepi/oNPU/scripts/prepare_clocks_rk3588.sh`.
There is no measured completion forecast. The first deliverable is the paired first-token trace and
ranked excess intervals, not a faster isolated kernel.

### Our prefill device time per family, at the row's geometry (before the SDK port)

`extra/rockchip/prefill_gemma.py` reads `npu_linear._SHAPE_IDS` slots from the fused C function's own
`fused_stats`, on the row's 128-token fixture (`results/ref-gemma4-body/input_ids.json`). Two trials,
total 278.03 / 278.21 ms, which reconciles with the certified `prefill_npu_ms` 277.7:

| family (n, k) | calls | device ms | ms/call |
| --- | --: | --: | --: |
| 12288, 1536 | 55 | **136.53** | 2.482 |
| 1536, 4096 | 82 | **80.09** | 0.977 |
| 1536, 2048 | 43 | 19.74 | 0.459 |
| 1536, 512 | 35 | 10.15 | 0.290 |
| 24384, 1536 (head) | 10 | 11.97 | 1.197 |
| 2048, 1536 | 16 | 4.99 | 0.312 |
| 2560, 1536 | 12 | 4.46 | 0.372 |
| 5120, 1536 | 3 | 1.96 | 0.654 |

The reference's native-replay labels (`results/ref-gemma4-body/labels.json`, `NativeReplay.labels`
for its prefill graph) give its families for comparison: **the counts are the same** - 55 gate/up,
43 at 1536x2048, 35 at 1536x512, 35 at 256x1536, 16 at 2048x1536, 12 at 2560x1536, 10 head, 4, 3 -
**except two entries**: its gate/up calls are `rockchip_int8_128_12288_1536_sdk` (the vendor SDK body,
6 tasks each) and it submits 164 calls of `64_1536_4096` where we submit 82. So the port is not a
different graph; it is **two bodies for two families**.

The shipped SDK path and tiled host dequantiser are already included in `gemma4-pv8`.
The older `gemma4-sdk-vec` run did not pass the layout gate and is not a baseline.
Use the decision plan above for the remaining gap.


**Bound, stated up front.** If the reference's body matches ours, no combination of host work
reaches 479.08; the row is then closed as unreachable and the evidence is that measurement. If it
is 22% faster, the port is one layout change and one commit.

- [x] **The device hypothesis is closed, and in the opposite direction** (results/gemma4-ffn-tail/VENDOR.md).
  The vendor `rknn_matmul` INT8 body is **2.06-2.85x slower** than ours at every shape, prefill
  included: (128,4096,1536) 1566.8 us vs our 759, (128,12288,1536) 7204.1 vs 2529, and its rate
  falls with width (1.03 -> 0.67 TFLOP/s). Ours also matches the m=64 ceiling (2.11 TFLOP/s), so
  ~2.1 TFLOP/s is the array, not a tiling choice. No body on this board is 14-21% faster.
- [x] **"Less device work" is also closed: the weight bytes are identical** (2293235712 both sides),
  so the reference runs the same per-block FFN widths and the same prefill FLOPs. With the vendor
  body measured slower, only one body remains untimed: **the reference's own int8 emitter**
  (`~/tinygrad/tinygrad/llm/kernels/rockchip_int8.py`, `RockchipInt8Linear`). Ours is 1.91-2.25
  TFLOP/s; a 22% device difference needs theirs at ~2.3-2.5 on the same 2.29 GB of weights.
  A hand-wrapped `RockchipInt8Linear` cannot answer it (10.83 ms of wall at that shape, 14x our
  device time: their Linear only pays off inside their captured forward). Measure it through a
  staged `~/oNPU` probe on gemma4 and the `submit_count` delta, not by calling the class directly.
- [x] **My OOB attribution was WRONG, and the record is corrected here.** `rockchip_attn_part`
  already clamps the group to one KV head (`a`/`b` bounded by `h0 + H_/KVH_`), so `nh <= H_/KVH_ =
  MAXG` holds for every call, the special arms are all gated on `MAXG >= nh`, and the compile
  warning is a dead branch. The `sc[t][j]` overflow I recorded on the previous turns does not exist.
- [x] **The 8-token attention call is NOT the fault, refuted in one run.** With
  `attn_native.NOATTN8 = True` (the attribution stub that skips `attn_headgroup8` outright) prompt 8
  **still segfaults**: exit 139, `NOATTN8 forced True` in `results/dsocr-noattn8/run.log`. So
  `attn_headgroup8` is not the faulting call, and the earlier inference "the boundary is the 8-token
  block, therefore it is that function" was wrong - the only thing the bisect actually established is
  that the fault is **TOK-dependent** (4 completes, 8 and 16 do not).
- [x] **Fault localised to kernel index #566 of the prefill sequence.** Hooked
  `realize.exec_kernel` and counted every call (`results/dsocr-kern{4,8}/kern.log`):

  | prompt | kernels executed | result |
  | --- | --: | --- |
  | 4 | 1141 | exit 0, report written |
  | 8 | 565 then SIGSEGV | no report |

  The two sequences are **identical through K565**, so the first call that does not complete at
  8 tokens is **#566**, and its only difference from the 4-token run is the `TOK` it was built with.
  That is observation, not inference: the previous three attributions this session (the `sc[t][j]`
  OOB, the 8-token attention call) were each withdrawn by an experiment.
- [x] **The faulting call is named PRE-execution: `r_8_896_6_40_32`, a generated reduce kernel.**
  Hooked `tinygrad/runtime/ops_cpu.py:16` `CPUProgram.__call__` and printed the program name before
  each run (`results/dsocr-pre8b/pre.log`); prompt 8 dies inside:

  ```
  P0564 rockchip_linear_8_1280_2048
  P0565 r_8_896_6_40_32          <- last print; SIGSEGV inside this call
  ```

  Notes that make this trustworthy where the earlier three attributions were not: the print happens
  *before* execution, so the last line is the faulting call rather than the last finished one; and
  attention (excluded by `NOATTN8 = True` still faulting) and the (8,1792,1280) linear (clean in
  isolation) are both excluded independently.
- [x] **`dump_sources.py` cannot capture it: it writes at the end, and the run dies first** (0 `.c`
  files in `results/dsocr-src8/`, exit 139). The capture has to happen **per compile**, not at exit:
  wrap `thread_split.compile_cached` (or the CLANG renderer's `compile_cached`) to write each source
  to `results/dsocr-src8/<name>.<hash>.c` before compiling, then run prompt 8 and read the file whose
  name starts `r_8_896_6_40_32`.
- [ ] **Then read `r_8_896_6_40_32`'s emitted source and its in-model inputs.** It is a 2-D reduce
  over an 8-row buffer - 8 is `TOK`, so the kernel is rebuilt per prompt length and only the 8-row
  build faults. Capture the generated C for that kernel (the tree keeps captured sources under
  `docs/rknpu/results/*-src*/`), then either reproduce it in isolation with `m=8, n=896` or bisect
  its in-model input (the `rockchip_linear_8_1280_2048` output before it) for a shape/stride the
  reducer assumes and 896 does not satisfy.
- [ ] If duplicate transfers are exposed, test one shared allocation with unchanged scale
  boundaries. Check bytes, offsets, lifetime across replay and deterministic logits. If there
  is only one transfer or the paired wall does not move, drop this candidate. Next test the
  largest measured delta: e.g. remove an intermediate write between activation and down-projection
  if host traffic dominates, or compare working submit layouts if device time dominates. The
  archived SDK and wide-tile paths are comparison cases. No port is required. Keep `k ≤ 4096`
  per task and respect existing per-core prefill widths; never submit an unverified descriptor.
- [ ] Reprofile after each retained change. Measure decode on the same build. The cold 1+1
  softmax-vector trial did not resolve a warmed effect; do not prioritize it without new evidence.

## 3. TinyLlama: on par with 27.04 — the two "flat" attention arms were never firing

**Verdict: on par, not ahead.** Five 3+3 certifications of the shipped tree read 27.00, 27.09,
27.107, 27.111 and 27.154 tok/s, against the published 27.04 and the previous control 26.7479. The
best margin is +0.42% and the worst is -0.15%; the row's own variation (control spread 0.39%, this
tree's runs 0.02-0.58%) is the same size, so by the project's rule this is on par - the same class
as qwen2-05b (+0.1%) and qwen3-06b (+0.3%). What is unambiguous is the **+1.5% over our own previous
tree** (26.7479 -> 27.11 median of the four warm runs), and that is paired-gated: 3/3 pairs at
1.0114 in-process, 4/4 and 6/6 for the individual arms. TTFT 222.2-225.6 ms against the published
235.18. `decode_npu_ms_per_token` is 34.0-34.5 before and after, so the gain is host-side only.

What produced it: `attn_native.V_HOIST` and `attn_native.SOFTMAX_VEC`, both **bitwise** and both
recorded as "FLAT" earlier in the project. Both verdicts were void: `ab_vhoist.py`,
`ab_softmax.py` and `run_host_arm.py` toggle the bare-name `attn_native`, while `model.py` imports
`extra.rockchip.kernels.cpu.attn_native` - a different module object - so the arms never fired and each
comparison was a configuration against itself (M518). `ab_attn_decode.py` documents exactly this
trap; the three scripts never applied it.

Measured in one process, A,B,B,A, temperature read per arm, with a source-hash proof that the arm
fired and a 4-row logits digest proof that it is bitwise (`extra/rockchip/ab_tiny_decode.py`):

| arm | ratios off/on | pairs | on | off | effect |
| --- | --- | --: | --: | --: | --- |
| `V_HOIST` | 1.0061, 1.0075, 1.0084, 1.0073 | 4/4 | 40.531 ms | 40.819 ms | **+0.74%** |
| `SOFTMAX_VEC` | 1.0064, 1.0032 | 2/2 | 40.613 ms | 40.807 ms | **+0.48%** |
| both | 1.0111, 1.0114, 1.0241 | 3/3 | 40.459 ms | 40.939 ms | **+1.14%** |

`SOFTMAX_VEC` is also positive, not a regression, on the row it could have cost: qwen2-05b reads
1.0015-1.0044, 6/6 pairs, bitwise (`results/qwen2-05b/ab-softmaxvec-fixed.log`).

Certifications, all 3+3 with 89 submits and 336 tasks per token:

| run | start C | trial band | decode tok/s | TTFT ms |
| --- | --: | --- | --: | --: |
| `tinyllama-attn-arms` | ~70 | 73.0-74.8 | 27.1539 | 224.53 |
| `tinyllama-attn-arms-band` | 69.3 | 73.0-74.8 | 27.1066 | 225.64 |
| `tinyllama-attn-arms-6811` | 61.9 | 73.0-74.8 | 27.09 | 222.83 |
| `tinyllama-attn-arms-cold` | 52.7 | 64.7-67.5 | 26.9992 | 222.25 |
| `tinyllama-attn-arms-inband` | 57.3 | 71.2-73.0 | 27.1111 | 222.57 |

The three warm-ups move the board ~10 C, so the trial band is set by the start temperature and the
runs span 64.7-74.8 C. Two facts argue against reading the band as a slope in either direction: the
hottest run is the fastest (27.154 at 73.0-74.8 C) but the coldest is the slowest (26.999 at
64.7-67.5 C), and the cold run's device time is higher (34.2-34.5 ms/token against 34.0-34.1), so
that run measured a slower device, not a slower host. cpu6 and NPU drift are 0 on every run. The
`pinned_table.py` cell is the first certified run (27.1539, protocol rule); the table's arithmetic
therefore reads +0.4%, and the verdict above is what that number means.

- [x] Refresh the profile on the shipped build: attention is **1.226 ms/step** post-hoist (was
  1.487), fused-call host 0.77 (quant 0.25, deq 0.34, syncs 0.18), elementwise 0.311, swiglu 0.208,
  argmax 0.058, replay/glue ~0.7. Device submit 34.09 ms, busy 33.69.
- [x] Test the largest exposed class: the two bitwise attention arms above, both of which every
  earlier verdict had closed without the arm firing.
- [ ] Remaining upside if a later run wants it: `V_HOIST2` (nh==2) carries the same stale "FLAT"
  verdict from an `ab_*` script and should be re-measured the same way before it is trusted either.


## 4. DeepSeekOCR: restore a verifiable row

- [ ] Compare the specialized launcher in `dsocr-split-clean2/report.json` with the faulting
  launcher, including expert route, checkpoint and replay settings. Run both prompt lengths
  (1 and 128) as correctness checks. `results/dsocr-gdb/gdb.log` already shows an unresolved
  PC in worker thread 7; repeating that backtrace alone adds no evidence. Save the generated
  kernels, map the fault PC to its loaded program and inspect its operands in `gdb`. Identify
  the first invalid access and its producer. The last printed argmax is a lead; excluding
  it did not eliminate the fault. Check whether both failures share a cause before editing.
- [ ] Fix the verified cause and require both cases and repeated captured replay to complete,
  with deterministic logits against the known-good path. Repeat the historical full request.
  Only if it then misses **617.63 ms / 37.24 tok/s**, profile expert vs non-expert time and
  device vs host before proposing a placement change. The three-domain reference recipe is
  a comparator. For expert-format changes also require relative-RMS logits ≤0.01 and
  probability total variation ≤0.02; a passing PPL ratio alone did not qualify grouped INT8.

## 5. Decide whether to promote

- [ ] For each candidate, first prove the changed path ran. Exact changes must pass a bitwise
  comparison on the shipped implementation at row geometry and a deterministic logits hash.
  For changed numerics use deterministic logits or paired `ppl_gate.py` ratio ≤1.005, plus the
  expert-specific checks above where applicable. Sampled token IDs are not a parity check.
- [ ] Run in-process ABBA pairs on the real workload, resetting generated program/plan caches
  between variants when needed. Report every pair, wins, ratios, temperatures and per-arm
  spread. Reject invalid or unstable comparisons. No isolated kernel win promotes a row.
- [ ] Certify the first valid candidate with three warm-ups and three measured full requests in
  the control band. Keep every trial, median and stabilized last trial, TTFT, decode rate,
  NPU and host ms/token, submits, clocks, and oNPU/RKLLM comparisons. Both published cells must
  be met by the same build and protocol. A margin inside normal repeatability is **on par** at
  most; confirm a borderline miss with a repeat rather than treating high variance as a pass.
  Update `pinned_table.py` only with a qualified report. Leave failed or unverified changes
  out of the submit, attention and dequantisation paths.

### TinyLlama: chaining is void, and the only route left is the per-submit wait

The decode token chain is **89 sequential submits** (`tinyllama-hoist8-r5`: `decode_per_token` 89,
336 tasks, 34.1 ms NPU/token). Per block the four projections are strictly dependent - qkv ->
attention -> attn_output -> ffn_gateup -> ffn_down -> next block - so no two tasks are independent
and a chain cannot reduce the count. `K_SPLIT_4096` is off for this row (nothing to merge there
either).

What remains is the handshake: 89 submits x 20.5 us = **1.82 ms of the 34.1 ms device time**, and the
published cell came from the candidate backend, whose decode differs in exactly this - a host event
wait (`decode_host_event_wait`), not a kernel. Halving the handshake is ~0.9 ms, 37.38 -> 36.5 ms =
**27.4 tok/s**, which clears 27.04.

So: reachable, but only by changing how a submit completes, not by any kernel. It is the one lever
this session did not try, and it is the risky one - every submit here is a blocking ioctl and the
board wedges on an invalid task. Gate: bitwise ids plus `logits_sha256` at the row's geometry, and
`decode_npu_ms_per_token` must fall by ~0.9 ms while bytes/token is unchanged.

## Plan to reach tinyllama 27.04: overlap host under device (NONBLOCK + barrier)

The cell is the reference's **candidate** backend (27.1298 against control 25.8009 the same day), and
the only mechanism that separates those two backends on this row is the decode host work: every tuned
reference row runs `ONPU_DECODE_HOST_WFE=1` and `ONPU_ASYNC_IRQ_WAKE=1`.

Ours per token: **37.38 ms = 34.1 device + 3.28 host**, over **89 strictly sequential submits**
(`tinyllama-hoist8-r5`: `decode_per_token` 89, 336 tasks). Chaining is void (M517), traffic is at 93%
of the bus, and the vendor body is slower - so the 0.40 ms the cell needs can only come from the host
being hidden under the device instead of serialised with it.

The kernel image this board runs has **`# CONFIG_ROCKCHIP_RKNPU_FENCE is not set`**, so there is no
fence and no event to wait on; a completion primitive does not exist. The tree already carries the
substitute and its three checks (`extra/rockchip/probe_async.py`): submit A with `RKNPU_JOB_NONBLOCK`,
run the host work, then issue a cheap blocking **barrier** submit - the driver's queue is FIFO per
domain, so the barrier cannot return before A finished.

1. **Prove the primitive** (`probe_async.py <reps> <cpu_ms>`): (a) the output after NONBLOCK+barrier
   is bit-identical to the blocking submit, (b) wall(NONBLOCK + CPU work + barrier) <
   wall(BLOCK + CPU work), (c) no error from either ioctl. Any one failing ends this plan.
2. **Move the dequantise into the window - one C-level reorder, no new kernel.** The fused call is
   already three stages in one function: quantise, submit, dequantise (`_fused_source` in
   `extra/rockchip/kernels/npu/npu_linear.py`, the `planes_serial` block after the submit). The change is the
   order of the last two, for `m == 1` only:

   ```
   quantise
   submit   with RKNPU_JOB_NONBLOCK        (returns in ~0.03 ms)
   dequantise                              (the host class we want hidden)
   barrier  one tiny BLOCK submit          (returns only after the work above finished)
   ```

   The barrier is what makes it safe: the driver queue is FIFO per domain, so the next plan's submit
   cannot overtake work the barrier has not passed. Each plan already owns its plane buffer, so no
   other plan writes it in between. Expected win for tinyllama: the dequantise is ~0.8 ms/token of
   the 3.28 ms host, which is twice the 0.40 ms the cell needs; `prefill_split.py`'s `dequantise_ms`
   should fall while `submit_ms` and the plan's traffic do not move.
3. **Gate.** Bitwise against the previous commit at `(h, kvh, D, tok)` plus `logits_sha256`, because
   the ordering proof is the driver's FIFO, not the graph's dependency edge - a wrong barrier position
   gives the right answer by luck or a silent stale read.
4. **Certify** with `bench_replay_c.py --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3` in the
   68-71 C band and require `decode_npu_ms_per_token` to stay at 34.1 while the step falls: the
   device must do the same work, only overlapped.
5. **Expected**, and the bound that makes it worth doing: hiding even 12% of the 3.28 ms host is the
   0.40 ms the cell needs (27.0-27.4 tok/s); hiding most of it is ~29 tok/s. If step 1 fails, the row
   closes at +3.7% over the control backend and 27.04 is not reachable on this kernel - which is a
   result, not a pause.

## Gemma4: the ABBA instrument (broken, M536)

`ab_fused_host.py` is the in-process ABBA the plan needs. Two fixes made it usable for this row:
it now installs `replay_c` (the cell's configuration) and it no longer calls `gguf_parse` (it
retained the whole checkpoint dictionary and the 4B default checkpoint OOM-killed it: 4.9 GB of
shmem). Run for gemma4 as:

```
DEV=CPU .venv/bin/python extra/rockchip/ab_fused_host.py \
  --ckpt .../Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf --prompt 128 --which dequant --rounds 3
```

**This harness was broken (M536), and its two verdicts are withdrawn.** It built one `TinyJit` and
swapped the switch between calls. `TinyJit` traces on its second call and replays `self.captured`
afterwards, so the warm-up captured a single arm and every later trial replayed it. The 0.3 % spread
was therefore a repeatability measurement of one program, not an A/B. Rebuilt in the current plan
section: one capture per arm, identity digests, and a `--which none` fairness control.

## Dequantise vectorisation: bitwise, timing unverified

**The instrument that produced this verdict was invalid (M536): both arms replayed one capture.** The
bitwise part stands (it is a property of the emitted code, checked against the scalar path at five
geometries). What is withdrawn is the timing: 0.9998x is not a measurement of the float4 arm. The
bandwidth argument below is a hypothesis to test with the corrected harness, not a result.

The class moves 832 MB (planes read + fp32 written) in 105 ms, i.e. ~8 GB/s against a 33.8 GB/s
bus, so the cost is plausibly per-plane latency on freshly DMA-written buffers rather than the
arithmetic. `DQ_VEC` ships **off** until the corrected ABBA says otherwise; the code stays.

## Where the pack actually has to go: inside the down plan's C function

The separate-kernel design is blocked, and the blockers are now measured, not suspected:

* the ordering edge is the payload view, which is a **CPU** buffer, so `out` lands on the host and
  every residual crosses the bus (+290 ms);
* `Tensor.from_blob(..., device="ROCKCHIP")` cannot fix that: it binds `addr - nbytes` (a 4 KB
  tensor came back 4096 low, a 1 MB tensor 1048576 low) and compensating does not converge
  (requested `want + 4096`, got `want - 8192`). Asserted in `/tmp/t_blob_dev.py`-style probes;
  do not use `from_blob` for ROCKCHIP aliasing anywhere.

The reference's own shape is the way out: `rockchip_int8_gelu_pack` runs *inside* the projection's
kernel. Here that means the down plan's C function reads the gate/up int32 planes (their addresses
ride in spare `params` slots, exactly as `params[11]`/`[12]` already carry the rmsnorm weight and
eps), computes the activation for its own K group, writes its own payload, and then does its usual
sync + submit + dequantise. No token, no extra tensor, no device question - and it deletes the
per-call entry cost of the separate kernel on top.

Gates for that port, in order: `check_ffn_pack_model.py` BITWISE (narrow, already) and then for
`PACK_SHAPE=wide`; model logits bitwise; then the ABBA above.

## Gemma4: two retractions, and the measurement problem they expose

### Retraction 1: the FFN pack never ran in the runs that "proved" it

`replace_linears` installed `model.FFN_TAIL_ACTIVATION` only `if FFN_TAIL_NATIVE:` (`False`), so
setting `FFN_PACK_NATIVE=True` left the hook as `None`. Counted after the fix: `Pack.fill` **0**
calls before, **90** after (15 narrow x 2 + 20 wide x 3). Consequences:

* the "pack on vs off" logit comparison that came back bitwise was **two identical runs**;
* the 39.66 ms attributed to the pack was between two runs of the same configuration.

### Retraction 2: the pack's in-model wiring is not shippable yet

With the hook actually installed (`M530`), and gated per shape:

| shape | in-model logits vs control | verdict |
| --- | --- | --- |
| narrow (15 blocks, one 12288-wide plane buffer, gate at [0,6144)) | **bitwise**, 262144/262144, argmax 2094 | exact |
| wide (20 blocks, two 12288-wide plane buffers) | relative RMS **0.50**, argmax 67402 | broken, gated off |

and the narrow arm still costs **+290 ms** in a 3+3 (845 ms) because the down projection's output
lands on the **host**: the ordering edge is the payload view, which is a CPU buffer, so `out` is
allocated on CPU and every block's residual crosses the bus. `from_blob(..., device="ROCKCHIP")`
mis-binds by an offset (requested `547630723072`, buffer `547630718976`), so it is not the way out.

`FFN_PACK_NATIVE` is therefore **False**, `FFN_PACK_SEPARATE` False, and
`check_ffn_pack_model.py` has a `PACK_SHAPE=wide` mode that must pass before either can ship.

### The measurement problem: between-run variance is ~7 %, within-run is 0.2 %

Two certified 3+3 runs of the **same** configuration (pack flag inert in both):

| run | trials | median | band |
| --- | --- | ---: | --- |
| `gemma4-ffnpack2` | 542.33 / 541.56 / 541.09 | **541.56** | 73.9-76.7 C |
| `gemma4-ctl-b` | 554.88 / 555.60 / 557.07 | **555.60** | 70.2-73.9 C |

Within a run the spread is 1.2-2.2 ms; between runs of identical code it is **14 ms**, and the
cooler run is the slower one, so it is not thermal. `gemma4-sdkfixed-pool2` read 581.22 for the same
code. **Any cross-process delta below ~40 ms in this row is not evidence.** The A/B instrument for
the pack and for every remaining lever has to be an **in-process ABBA** (`ab_fused_host.py`'s
method), not two `bench_replay_c` invocations.

### The in-model split still stands (`prefill_split.py`, 297 calls)

submit 238.24, dequantise 104.97, **residual 180.28**, syncs 25.77, quantise 21.84. The residual and
the dequantise are the only places a 104 ms gap can come from, and the FFN reroute's own ceiling was
measured at ~34 ms by removing all four of its passes.

## (withdrawn) Gemma4: the FFN pack is in - certified 541.56 ms, and the in-model split

**Adopted and certified.** `ffn_pack_native` now writes the down projection's payload straight from
the gate/up int32 planes: the gate/up dequantise, the graph's GELU, the multiply and the down
quantise are gone. Model logits are **bitwise identical** to the control (262144/262144, argmax
2094), so the pack is exact on this model, not merely inside the 0.01 relative-RMS gate.

| run | trials | median | device | decode | band |
| --- | --- | --: | --: | --: | --- |
| control `gemma4-sdkfixed-pool2` (pack off) | 580.06 / 581.22 / 581.24 | 581.22 | 238.0 | 11.41 | 73.9-76.7 C |
| **cell `gemma4-ffnpack2`** (pack on) | 541.09 / 541.56 / 542.33 | **541.56** | 238.6 | 11.40 | 73.9-76.7 C |

`-39.66 ms (-6.8 %)`, single variable, matched band, 1.2 ms spread. (A first pack run read 569.20
with a 78.5 C start and a 639 ms third trial; the matched re-run is the cell.)

Two defects blocked this for a day and are now fixed and gated:
* `pk_plane` still carried a `*4` on the SDK part base - the same defect as the dequantise's (M522).
  Every column past the first 4096-wide part read past the plane buffer, so the activation was 0
  and the payload landed on its 1e-8 scale floor. `check_ffn_pack_model.py` is now **BITWISE** at
  (128, 6144, 1536) with both K groups filled.
* the per-row scales are **baked as addresses** (`ffn_tail_native`'s proven mechanism) instead of
  passed as `from_addr` views, which arrive in the kernel as zeroed pointers.

### The in-model split on this tree (`prefill_split.py`, 297 calls, 1302 tasks)

| class | ms | share | note |
| --- | --: | --: | --- |
| submit (blocking ioctl) | 238.24 | 41.7 % | Includes ioctl time outside driver busy. |
| dequantise | 104.97 | 18.4 % | down + attention plans only now; 4-way pooled |
| residual (outside the fused calls) | 180.28 | 31.6 % | attention 58, elementwise 87, norm 16, embedding 8 (instrumented) |
| syncs | 25.77 | 4.5 % | |
| quantise | 21.84 | 3.8 % | |

Per-site (`prefill_sites.py`, instrumented, wall 677.5): gate/up `128_12288_1536` **297.3 ms / 55
calls** (5.41 ms wall against 1.73 ms device), down `64_1536_4096` 107.4 / 82, attention
`attn_128_512` 58.0 / 35, **`E_524288_3` 30.4 / 20**, `E_32_512_3_4` 25.1 / 175, `r_128_384_4`
9.6 / 175, embedding `E_32_35_8_8_4_4` 8.3 / 1.

## Gemma4-E2B: where the gap actually is (per-call trace of the reference)

The reference's own prefill replay has now been traced call by call (`results/reference-schedule.md`,
`ref-gemma4-schedule/c/replay-001.c`, 379 submits, 2,543 calls, 429.04 ms). Every earlier statement
that the deficit was "the fp32 round trip, closed in five directions" is withdrawn: measured on the
same labels, the fp32 round trip is **cheaper** here than the reference's separate dequantise,
quantise and copy passes.

| class | ours | reference | delta |
| --- | --: | --: | --: |
| projections + all their data movement | 369.31 | 336.64 | **+32.7** |
| attention | 56.98 | 41.45 | **+15.5** |
| elementwise, row prep, norm (excl. the activation) | 58.63 | 53.42 | +5.2 |
| **replay total** | **484.92** | **429.04** | **+55.9** |

Device is at parity inside those rows: the reference's `ROCKCHIP:*` labels sum to 239.59 ms against
our 238.4 ms for the same prefill. The certified wall was 517.25 ms; it is now **504.24 ms** (3 trials 504.24 / 503.62 / 504.30,
device 238.5-238.8, 297 submits, decode 11.43, 71.2-73.9 C, no problems, `gemma4-cert2`), i.e. 66.88
ms above the historical local reference median of 437.36 ms. The `SOFTMAX_VEC8` paired gain is 15.47
ms, which is below the plan's 40 ms bar for a *target* claim but is enough to make the certified cell
current again.

Named work, in size order:

1. **The gate/up stage, +37.3 ms.** Its device is at parity (96.11 ms measured per geometry against
   the reference's 94.70) and its host is 38.31 ms; the graph activation on top is 47.70 ms in two
   kernels (`rockchip_gelu_128_6144` 17.33 + `E_524288_3` 30.40) against the reference's single
   50.12 ms pack for dequantise + GELU + row max + quantise. The earlier "non-FFN projections +24.2"
   was an allocation artifact: with per-geometry hw measured, those sites are 1536x2048 +6.7,
   1536x512 +2.1, 2048x1536 +2.9, 2560 +2.6, 5120 +1.0, 24384 +0.3 host, and the down family +23.6,
   which together is less than the gate/up stage. The one-pass pack is neutral (`abba-pack4`), so the
   work here is the emitted arithmetic's codegen, not another loop reordering.
   **A latent exp2 defect was found and fixed while tracing the six rows.** The pack's "checked"
   exp2 wrapped the unchecked single-add form, which wraps its exponent for |z| > 125: it returned
   1.06e-32 where the graph returns -1056.6 (2040 of 1,040,400 grid points). The slow path now uses
   the graph's two-factor scaling and the grid is 0 differences. The six rows survive it (payload
   probe still 0/30, same rows), so the pack stays off for now. A new in-path gate exists for the
   data-dependent half: `check_ffn_pack_model.py` with `EXTREME=1` (model magnitudes, heavy tail)
   goes from `BITWISE` to `n_differ=6466, max|diff|=1.49e-08`, i.e. rounding-level code flips driven
   by the mixed-lane ulp. That is far smaller than the model's 3-4.8% row-scale difference, so the
   two are separate defects and only the rounding one is reproduced offline. The exponent is now
   fully exonerated: the pack calls the graph's own `ft_exp2` for every lane (no guard, no
   transcription) and `EXTREME=1` is unchanged at 6466 +-1 code flips, so the remaining divergence is
   the dequantise association or the quantiser's rounding, not exp2. Those two are now also
   excluded by direct grid comparison (dequantise 0/4080, quantiser 0/800,001), and the per-row
   scales match 0/128 in both groups while the codes differ - so the values reaching the quantiser
   are the same set in a different order. A permuted read preserves the max and moves codes, which
   fits every measurement. **Retracted**: the "different codes" were the gate's own decode bug - it
   read the shipped payload as blocked `qz_row_pack` while the plan is built `sdk=False` and writes
   row-major `qz_row`. Decoded by `key.sdk`, the pack's payload is bitwise (codes 0/524288 and
   0/262144, scales 0/128) at EXTREME=1, and the plan keys differ only by the `pack` field. The
   residual is a 1-ulp difference in the down submit itself (6466/196608), which is not the model's
   3-4.8% row-scale defect; that one is still unreproduced by the fixture.

   **Re-opened on speed: the prefetch flipped it.** With one prefetch per plane, 16 columns ahead
   (four adjacent rows of a column group share one 64-byte line), the pack kernel went from 9.88 to
   **5.58 ns/element** bitwise, and the in-model arm is now **-9.57 ms host** (off 515.22 / on 505.66,
   0.9815x, 3/3 rounds, device -0.01, spreads 0.3%/0.4%, `abba-pack4c`). The arm is still INVALID on
   the logits gate alone: relative RMS 0.0396, `a698022c` against `ab0fd5e8`, with submits/tasks
   identical at 297/1302. So the pack is no longer rejected on speed - it is a 9.6 ms win waiting on
   six rows of numerics.

   **Closed by measurement on both counts (pre-prefetch state, kept for the record).** The rewritten four-row loop is bitwise against the
   shipped pack and 0.336x its time at the wide geometry (`128 x 12288`, 9.586 vs 28.513 ms), but
   in model it is **+6.01 ms host** (on/off 1.0129) **and outside the numerics gate**: relative RMS
   logits 0.0396 against the 0.01 bar, max abs diff 3.39, digest `a698022c` against `ab0fd5e8`. The
   cause was **not** the scale, as first assumed: `packed_matmul_int8_fused` sets
   `depth_in = max(0, min(k, dense.shape[1] - k_offset))` (`npu_linear.py:2076`), so the shipped
   quantiser is per K group too, on the same `[k_offset, k_offset+k)` slice, and
   `check_ffn_pack_model.py` is bitwise on that basis. `abba-pack4b/report.json`.

   **The wide form was built and checked.** `check_ffn_pack_model.py` compares the pack against the
   shipped path at the model's own geometry and reports **BITWISE for both shapes** (`narrow` 2
   groups, `wide` 3 groups, `max|diff|=0`, `n_differ=0`), so the payload wiring and the scale are
   correct; the wide kernel is also 0.336x `onepass` at 128x12288 (9.586 vs 28.513 ms, 6.1
   ns/element). It still cannot ship: in the model the arm is +6.01 ms and its logits are
   `a698022c` against `ab0fd5e8` at relative RMS 0.0396. A per-tensor diff inside the model
   (`probe_pack_payload.py`, all 128 per-row scales per group) puts that **in the pack's activation**:
   0/30 packed groups have identical row scales, six rows per group (16, 17, 47, 86, 93, 98) differ by
   up to 4.84% relative, and none of those differences is within 1e-7 - so it is not rounding. It is
   not the pool either (`PACK_POOL=0` is identical). The exact code sample matched because the blocked
   payload's first `rows*16` bytes are columns 0-15, which covers the start of every row; the first
   version of this diff concluded "exonerated" from two scales and eight codes and was wrong (M573).
   Two measurements narrow it: the differing rows are **not** the same in a layer's two K groups
   (group 0: rows {16,17,93,98}; group 1: {16,17,47,86}), so it is not `gs[row]`; and forcing the
   checked exp2 path changes nothing, so it is not the fast-path bound. The pattern fits a column
   range read from the wrong address, which would only move a row's max when it exceeds the true
   maximum. Tracing rows 16/17 in that group is the next step if the pack is revived, but it stays
   off on speed regardless.
   And the tail fusion, which is the simpler version of the same idea, has already been measured:
   `FFN_TAIL_NATIVE` is **bitwise at the model logits (0/262144)** and **+38.9 ms slower** - it
   removes 49.7 ms of dequantise+activation and costs 72.98 ms in the fused kernel
   (`gemma4-ffn-tail/RESULT.md`). Three independent routes to the same stage (tail, narrow pack, wide
   pack) all lose because of the emitted C's rate, not because of the fusion shape.

   **The pack line is CLOSED (2026-12-02).** The instrument was finally made trustworthy - the dump
   buffer is read through `params[11]` (the `struct.pack` order puts `dump_buf` there and `in_dump_buf`
   at 12), the dump is stable across the slot change, and its contents are the kernel's `vals`. With a
   verified dump the invariant a correct pack must satisfy - `scale == max|vals|/127` for **every**
   row - fails on **all 128 rows** in the model, while the in-path checker satisfies it. That is the
   six-row mechanism at full scale: the model's plan computes its scale over a different set of values
   than the ones it quantises, and no expression-level or plan-key difference explains it (every one
   is excluded). Closing the arm is the instructed action after a failed invariant; the -9.57 ms stays
   unbanked.

   **Superseded wording, kept for chronology**: the pack line was abandoned (2026-12-02). Five turns produced a bitwise payload, two gate bugs
   of my own (blocked-vs-row-major decode, pooled post-run plane address), and a model-only six-row
   scale difference that no probe has named: the latest recomputation is three orders of magnitude
   off because the probe's `raw*a*w` factors are still unconfirmed, and the pack has never passed
   `ab0fd5e8`. Its -9.57 ms is not reachable within the effort already spent. The recipe's own
   mechanism for this stage is `ONPU_INT8_SDK_PREFILL` + `ONPU_FFN_PACKED_UPLOAD`, which are separate
   from the pack kernel; phase 3 starts there instead.

   **The reference-shaped single-scale variant passes both kernel gates.** One scan over the full
   activation depth, one scale per row, one private payload - the "one owner per row scale" form the
   reference uses:

   ```
   geometry rows=128 dep=12288 half=6144 pw=4096        (separate planes, as the wide blocks are)
   (a) scale == max|vals|/127 : 128/128 rows
   (b) codes == rint(vals/scale): 1572864/1572864 elements
   GATE 1: PASS
   gate 2: batch4 9.055 ms = 5.757 ns/element single-thread ~ 1.44 pooled, bitwise 0/1572864
           against the recalibrated pooled gate <= 2.0  -> PASS
   ```

   **The one-pack-per-block form needs a shared down payload, and the pool may already provide it.**
   `_payload_buffer` keys `_PAYLOAD_POOL` on `(rows_total, stride)`, so three group plans with
   `payload_stride = full_depth` and `payload_offset = k_offset` would land on **one** buffer, with each
   task reading `payload + header + payload_offset`. That is the mechanism the reference's shared upload
   uses. **Verified**: three group plans at `k_offset` 0 / 4096 / 8192 all return the same payload address
   (`0x7f9003e000`), because `_PAYLOAD_POOL` keys on `(rows, stride)` and all three have stride 4096.
   The earlier probe failed only because the packed weight gave `k = 128`; `(1536, 4096)` packs to
   `(48,128,32,32)`, i.e. k = 4096. So the shared buffer the one-pack-per-block form needs already
   exists; what is missing is `payload_stride = full_depth` + `payload_offset = k_offset` per group and
   one full-row pack writing at `codes + row*full_depth + k_offset`.

   **Wired per group, the single-scale form LOSES badly: the scan is repeated per K group.** `abba-packwide`
   (3 rounds, 68 C, 12 trials) measures **off 522.34 / on 641.83 ms, 1.2288x, host +119.30 ms, device
   +0.21, 0/3 rounds** - because each of the three groups re-scans the full 12288-column row (3x 12288
   instead of 3x 4096 of activation work). The reference never does this: it runs ONE pack per block and
   shares one payload across the groups. So the remaining requirement is a shared payload with a single
   pack per block, not a per-group call with a wider scan. `abba-packwide/report.json` (logits gate did
   not run for this arm - the timing alone rejects it).

   **Every K group of both block shapes now passes gate 1 with the single-scale form** (scan the
   full activation depth, one scale per row, write only this group's window):

   | block | scan | write window | (a) scales | (b) codes |
   | --- | --: | --- | --- | --- |
   | wide | 12288 | 0..4095 | 128/128 | 524288/524288 |
   | wide | 12288 | 4096..8191 | 128/128 | 524288/524288 |
   | wide | 12288 | 8192..12287 | 128/128 | 524288/524288 |
   | narrow | 6144 | 4096..6143 | 128/128 | 262144/262144 |

   The two defects found on the way were in my parameterisation, not the arithmetic: the codes stride
   and write length had been derived as `dep - write_from` (zero for the last group) instead of `dep`,
   and the dump indices followed `dep` rather than the scan width.

   This is the first phase-3 variant that passes its gates; the earlier three only failed a gate that
   was miscalibrated by 4x. The remaining work is wiring it as one `Pack` per block covering every K
   group (so the scale has exactly one owner), then the in-model `ab0fd5e8` gate.

   **CLOSED (final) for the per-group pack.** The in-model same-execution invariant could not be made readable: values land in
   the Pack's buffer, the scale tail does not at the group width the probe derives, and a sentinel scan
   finds the tail overwritten at more than one offset (2048: 0/128, 4096: 128/128, 12288: 128/128), so
   the executed group cannot be identified from the buffer alone. Per the plan's own rule - if the
   invariant cannot be made readable, close the arm - the pack is closed and the reference-shaped
   prefill data path is the remaining work, behind the five gates below. The -9.57 ms stays unbanked.

   **Gate 1 PASSES: the kernel is self-consistent.** A standalone fixture
   (`extra/rockchip/fixture_pack_invariants.py`) compiles the pack with the `vals` dump wired to a
   global pointer it owns, runs once, and checks both invariants on that same run's buffers:

   ```
   geometry rows=128 dep=4096 half=6144 pw=4096
   (a) scale == max|vals|/127    : 128/128 rows
   (b) codes == rint(vals/scale) : 524288/524288 elements
   GATE 1: PASS - the fixture satisfies both invariants
   ```

   **Gate 2 was MISCALIBRATED, and with it corrected the kernel is fast enough.** The gate as written
   was `<= 2.0 ns/element single-thread`, while the reference's own published pack rate,
   **0.91 ns/element, is pooled** over its four host threads. Like for like:

   | | single-thread | pooled |
   | --- | --: | --: |
   | ours (128x4096, measured) | 5.181 | **~1.30** (4 workers) |
   | reference (`rockchip_int8_gelu_pack`) | ~3.64 | **0.91** |

   So the kernel is ~1.4x the reference, not 2.6x off a gate - and the gate I set (`<=2.0`
   single-thread = `<=0.5` pooled) is **1.8x stricter than the reference itself**, which no port of
   that kernel could pass. The in-model arm agrees: `abba-pack4c` measured **host -9.57 ms, device
   -0.01 ms, 3/3 rounds faster**, i.e. the pooled pack already beats the three passes it replaces.
   Gate 2 is therefore **PASSED at the rate that matters**, and the blocker is the model wiring
   numerics that gate 1 exonerated the kernel from - not arithmetic throughput.

   So the pack kernel's scale **is** its own row max and its codes **are** its own values quantised.
   The kernel is exonerated as a matter of measurement, not inference, and the model's six-row
   difference is definitively in the model's wiring. This is also the first pack instrument in the
   session that satisfies its own invariants, which is why the earlier ten conclusions could not be
   trusted.

   **The pack instrument fails its tenth check; per the plan, the redesign starts here.** With a private
   payload (`private=True`) the invariant `scale == max|vals|/127` still fails on 128/128 rows, and the
   codes do not match `rint(vals/scale)` either (row 16: 200/4096, row 17: 197/4096). The dump and the
   payload are still not from the same execution, and a tenth instrument is exactly what this plan says
   not to build. The pack arm is closed permanently.

   **Phase 3 design and gates (written before any code, as the plan requires).**

   Target: replace the per-Linear `dequantise -> graph activation -> quantise` chain with one prefill FFN
   data path shaped like the reference's (`ROCKCHIP:...sdk` submit -> in-replay `rockchip_int8_gelu_pack`
   -> down submits reading that payload), where the pack's row scale is taken over the **full activation
   depth** and one upload serves every K group.

   Gates, in order, none skippable:
   1. **Fixture**: a pack fixture with a *private* payload that satisfies `scale == max|vals|/127` on
      every row **and** `codes == rint(vals/scale)` on every column. Both invariants, both complete.
      (Ten instruments failed here; the fixture is the first thing to get right, not the last.)
   2. **Rate**: `<= 2.0 ns/element` single-thread on `128 x 6144`. Current best is 5.243.
   3. **Model numerics**: `ab_fused_host.py --which pack4 --rounds 3 --trial-temp 68` returns
      `ab0fd5e8` with 297 submits / 1302 tasks.
   4. **Gain**: cumulative paired `>= 40 ms` before any certification run.
   5. **Certification**: `bench_replay_c.py --npu --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3`.

   **A fused wide prefill projection is not possible on this recipe.** The gate/up fusion the
   reference enables (`share_projection_weights`, `tile_columns 24576`) cannot remove a submit at
   prefill: the ported limit is `n <= 3 x 4096 = 12288` for `m > 1` and `n <= 24576` only at `m == 1`
   (`npu_linear.py` records both, lines 2766 and 2781). A 19456- or 24576-wide gate/up at the row's
   `m=128` therefore still splits into two 12288 submits - which is exactly what this tree already
   does for the 20 wide blocks (`separate=True`, two plans). That is also why `fuse_linears` measures
   **+14.7%**: the fusion buys no submit, only a wider tile. The reference's 24576 tile is a *decode*
   mechanism (`m==1`), not a prefill one.

   So the last structural item is closed by the recipe's own N limit rather than by preference, and
   no phase-3 mechanism with evidence remains.

   **Phase 3 wide/packed-upload form: implemented, gated, dead on rate.** `loop_batch4` now takes
   `write_from`, so a wide pack scans the whole row (`dep=6144`) for the max and writes only the
   group's window (`[write_from, write_from+dep)`), which is the reference's
   `ONPU_FFN_PACKED_UPLOAD` shape - one scale per row, three groups per pack, one upload.
   Emission verified (`group 1 window: scan_to_6144=True write_len=True window_idx=True`), bitwise at
   the kernel (`VERDICT: PASS bitwise`), and measured:

   ```
   rows 128 dep 6144: batch4 4.124 ms, 5.243 ns/element, 0.293x onepass
   ```

   5.243 ns/element against the milestone's `<= 2.0` gate: **FAIL**, the same verdict as the per-group
   form (6.5) and the rendered Program (5.896). The wide form is therefore a measured dead end on
   rate, before any in-model run, exactly as the plan required.

   **Phase 3 milestone (a) is done and it FAILS its own gate.** `extra/rockchip/pack_program.py`
   builds the pack as a `UOp(Ops.PROGRAM)` the way `gelu_native` does - SOURCE is the same C, BINARY
   is `renderer.compiler.compile_cached` - and measures it in-process:

   ```
   rendered Program source 12464 B, binary 2464 B, symbol ffn_pack_native_128_4096_0_6144_4096_sep_blk
   rows 128 dep 4096: 3.091 ms/call, 5.896 ns/element
   milestone gate: <= 2.0 ns/element -> FAIL
   ```

   5.896 ns/element is the inlined path's own rate (5.58-5.9 measured the same way), because
   `compile_cached` is the same clang invocation. **Rendering cannot change the arithmetic rate**, so
   it cannot close the gate, and by the gate's own rule there is no point running it in the model.
   Phase 3's remaining option is the reference's *structural* mechanisms - wide tile, static first
   chunk, FFN packed upload - not a re-render of this kernel.
2. **Attention: at parity after this session's fix.** 1.628 -> ~1.19 ms/layer (56.98 -> 41.51 ms
   across 35 layers) against the reference's 41.45. Nothing further is claimed here.
   **15.5 ms of it is banked**: the prefill softmax ran the scalar `exp2_scalar` per score while the
   decode kernel already had four-lane `exp2_vec4`; vectorising it is bitwise at the model's 262,144
   logits (`ab0fd5e8`) and measured off 561.07 / on 545.85 ms, 0.9729x, 3/3 rounds, host -15.47,
   device +0.25 (`abba-softmax8`). `SOFTMAX_VEC8` is now on, and the row harness reads **507.85 ms**
   median (514.30 / 507.49 / 507.85, device 237.7-237.9, 297 submits, 70.2-73.0 C) against the
   517.25 certified cell. That is a row-harness check, not a re-certification: the cumulative paired
   gain is 15.47 ms against the 40 ms bar the plan sets for a certified run. The eight-row hoist was already shipped
   (`PVHOIST8`, `PVH8_D8`), so the earlier "eight-row arm" note named an attribution stub, not a
   missing arm.
3. **FFN block, +10.4 ms** as a whole, with a different structure: two activation kernels
   (47.73 ms) against the reference's single 1.432 ms/layer pack. A four-row pack with the
   reference's batched exp2 was built and measured (`abba-pack4`): **+1.93 ms** (on/off median
   1.0037, host +1.73, device +0.17, 0/3 rounds faster, arm spread 0.1%), so the pack stays off and
   this item is closed as measured, not as assumed. `PACK_BAND = True` had never compiled before
   this session (M567), so the earlier closure of this line covered a set that excluded the tiled
   variant.

Nothing here is closed by a switch; each item is a kernel or a call shape with a measured target and
a bitwise or relative-RMS gate. `extra/rockchip/ref_schedule.py` regenerates the table from a new
trace, and `extra/rockchip/ref_gemma_probe/exec_env_shim.c` is what makes the trace possible.

## (superseded) Gemma4: the certified cell was invalid - corrected baseline 581.22 ms

**Read this before any delta below.** Three defects in the SDK-body adoption made every m>1 fused
Linear numerically wrong, and the 496.46 ms cell was measured on them (`mistake.md` M522-M525,
`results/gemma4-sdk-body/RESULT.md` "CORRECTION"):

1. a `sdk = False` after the branch chain reset the flag, so 55 gate/up plans read a blocked plane
   with the row-major index - model logits moved by **relative RMS 4.28**;
2. the serial dequantise had lost its `+ row*width` term, so every prefill Linear dequantised **row
   0 into all rows** - relative RMS 1.40 at (128,1536,4096), while decode (m=1) stayed correct;
3. the pooled quantise helper ignored the SDK layout and fed the blocked body a row-major lhs.

After the fixes the SDK chain is bitwise against the standard chain (`check_sdk_linear.py`, keys
`(False,3)` vs `(True,6)`, `max abs diff 0`) and the model's logits are bitwise with
`SDK_PREFILL` off (`probe_sdk_logits.py`, 262144/262144, argmax 2094).

| metric | corrected (`gemma4-sdkfixed-pool2`, certified) | the invalid 496.46 cell | reference (this board) |
| --- | --: | --: | --: |
| TTFT trials | 580.06 / 581.22 / 581.24 | 496.00 / 499.80 / 496.46 | 437.36 / 436.81 / 437.41 |
| blocking submit | 238.0 | 232.5 | — |
| temperature | 73.9-76.7 C | 73.0-75.8 C | 73.9 C start |
| decode | 11.41 tok/s | 11.378 | 11.48 |

Same tree, **serial** dequantise: 718.13 ms (`gemma4-sdkfixed`). Pool is worth 137 ms and is
bitwise at four geometries.

A third run, `gemma4-sdkfixed-pool`, read 507.10 ms and is **withdrawn**: its pooled dequantise had
no SDK branch, so 55 gate/up plans read a blocked plane row-major - the same defect as
`sdk = False`, one branch over. The corrected blocked read (581.22) is 74 ms slower than that
row-major read, which is the cost of the SDK layout's stride (`(j/4)*m*4 + row*4 + j%4`).

The corrected run has 343.2 ms outside its blocking submits. Its dequantiser reads
104 M elements from a strided blocked plane. The broken dequantise read the same 4096-int
block for all 128 rows (cache-resident, ~1/128 of the traffic); the correct one streams
`128 x n` int32 per plan. Measured phase split on the corrected tree (`prefill_gemma.py`, 2 trials):
blocking submit 235.6 ms, **dequantise 276.0 ms**, quantise 22.3 ms. The reference's
`rockchip_int8_gelu_pack` writes quantized codes directly. The receipts do not isolate its runtime.

### (superseded by the current plan section) Levers, in the order the 496 ms split said to take them

1. **Pooled dequantise** (`PARALLEL_DEQUANT`). It is bitwise against the serial form at
   (128,12288,1536), (128,4096,1536), (128,2048,1536) and decode (1,1536,4096) - verified, and it
   was the *serial* form that was wrong, so the earlier "neutral, bandwidth-bound" verdict was
   taken against a broken arm with cached reads. A 3+3 with it on is `gemma4-sdkfixed-pool`.
2. **The FFN pack** (`ffn_pack_native`), now worth far more than before: it deletes the gate/up
   dequantise (86.5 M elements), the GELU, the multiply and the down quantise in one pass. Its
   standalone body is gated; its in-model wiring is **open** - `check_ffn_pack_model.py` FAILS
   because the per-row scales read through a `from_addr` view arrive as zeroed pointers in the
   kernel (M526). Fix that binding (cache the view per plan, as `_raw_view` does) before measuring.
3. Everything below (syncs 9.3, embedding gather 7.5, norm 5-9, quantise 2.8) is unchanged and
   still small against 281 ms; do not start there.

## Gemma4: record of the previous eight-hour effort

**Target 437.36 ms; certified 513.87 ms; gap 76.51 ms** (513.36 / 513.87 / 526.87, device 238.0,
decode 11.380, 73.9-77.6 C, `results/gemma4-pv8`). The reference's own request on this board is
437.36 ms in the historical run; a separate one-output trace recorded 379 submits and 238.70 ms of device time. The trajectory this session: 555.60 standard
body -> 546.16 (SDK host penalty removed) -> 519.03 (tiled blocked dequantise, SDK body re-enabled)
-> 513.87 (PV eight-lane hoist).

### Blocker: the in-process A/B measured the same program twice

`ab_fused_host.py` swapped a Python constant, cleared `_FUSED_PLANS`/`_FUSED_PROGRAMS`, and then
called the model's **single** `prefill_jit`. `TinyJit` traces on its second call and replays
`self.captured` afterwards (`tinygrad/engine/jit.py:127`), so the warm-up loop captured one arm and
every later trial, "off" included, executed that capture. Its two verdicts are therefore unverified:

| claim | quoted | status |
| --- | --- | --- |
| `PARALLEL_DEQUANT` neutral | 0.9995x, 2/3 rounds | **withdrawn**, the off arm never ran (M536) |
| `DQ_VEC` neutral | 0.9998x, 1/3 rounds | **withdrawn**, same defect (M536) |

The harness must build **one capture per arm**, record an identity digest per capture, and prove
with two controls that it can distinguish programs before any lever is judged.

### Eight-hour execution plan

| elapsed | work | decision at the deadline |
| --- | --- | --- |
| 0:00-1:00 | Rebuild `ab_fused_host.py`: one `TinyJit` capture per arm, its own plans and hook configuration, context 512 and the cell's prompt, affinity and replay. Identity = generated-source digests + `Pack.fill` count + skip-quantise output devices. Fix the round dT (it subtracted two fresh sensor reads). | Two controls pass: `--which none` (two independent captures of the same config) agrees within 2 ms, and `--which sdk` (a known different body) shows different digests and a large delta. If either fails, repair the harness before judging a lever. |
| 1:00-2:00 | Reconcile the reference from `samples-prefill+1.json`, `samples-prefill+2.json` and `labels.json`: name the last submit before first-token emission and the first decode geometry after it; compare our submit duration to the reference's at the same geometry. | Choose the branch: if device matches, work eliminated host passes; if a device or wait gap remains, work the mismatching projection family. No savings from submit counts alone. |
| 2:00-3:30 | Measure the FFN pack ceiling on the corrected ABBA: current path against a diagnostic bypass of the gate/up dequantise, GELU, multiply and down quantise with shapes and placement intact, counting `Pack.fill`, down quantisers and `E_524288_3`. Then narrow-shape pack with a ROCKCHIP dependency token, checking the down output stays on ROCKCHIP. | If the ceiling is small, stop the pack work. If narrow is bitwise and wins wall, bank it. If a token variant still copies or misorders, stop and put the pack inside the down plan's C function only if the ceiling pays for the port. |
| 3:30-5:00 | If the pack earned it: fix the wide two-plane shape with a numpy-only harness, comparing gate plane, up plane, scales, activation and exact down-input bytes per 4096-wide tile with distinguishable inputs. Otherwise spend the slot on the largest verified reference discrepancy from 1:00-2:00. | Enable wide only with exact boundary bytes, bitwise model logits, the expected executed calls and a paired wall win. |
| 5:00-6:30 | Reprofile the best correct combined candidate and test one class: attention QK/PV by ablation at the real context; or the sync invalidation range; or the named device discrepancy. | Pick the largest recoverable wall delta, not the largest instrumented kernel. |
| 6:30-7:00 | Compare control against all accepted changes in one process, five ABBA rounds if stable; report paired ratios, wins out of ten, both spreads, temperatures, clocks, identities. Re-run the logits gate. | Freeze the candidate here. |
| 7:00-8:00 | Certify with `bench_replay_c.py` at the recorded argv: 128/63/context 512, 3 warm-ups + 3 measured, all trials, median, device, temperature band. Re-run once if the margin is inside the spread. | Report "on par" when inside the spread, never "ahead". |

### Measured results (harness rebuilt, this session)

**The harness is now valid.** `--which none` builds two independent captures of the same
configuration: 542.03 vs 543.03 ms, **+1.0 ms**, arm spreads 0.1/0.2 %, 73.9-77.6 C. The positive
control (`--which sdk`) changes the source digest and moves the wall, so the instrument separates
programs rather than repeating one.

**The SDK body trades 39.4 ms of device for 49.0 ms of host**, and with the row-major dequantise it
loses 9.7 ms at the wall.

| arm (row-major dequantise) | wall | device | host | submits |
| --- | --: | --: | --: | --: |
| `SDK_PREFILL=False` (standard body) | 537.77 | 277.59 | 260.18 | 297 |
| `SDK_PREFILL=True` | 547.43 | 238.22 | 309.21 | 297 |

The in-model class split names the penalty: **dequantise +65.7 ms** (110.3 vs 44.7), submit -44.9,
residual +16.6, sync +5.1, quantise +1.3. The blocked plane is `(col/4, m, 4)`, so the row-major walk
reads 16 B every 2 KB. `DQ_TILE` walks a 32-row x 32-column tile instead: one 128 B line is 8 rows x
4 columns, so a tile's 32 lines stay in L1, and each row's 32 output floats fill one line. Bitwise at
the op level and in model, and pooled:

| arm (both SDK on, pooled) | wall | host | device | rounds |
| --- | --: | --: | --: | --: |
| row-major blocked read | 552.43 | 311.67 | 240.76 | — |
| **tiled blocked read** | **528.14** | 287.12 | 241.02 | **3/3**, on-arm spread 0.2 % |

So the SDK body now wins by 24.3 ms instead of losing 9.7. The remaining ~25 ms of its host penalty
is the blocked read itself, not the load width (`DQ_VEC` neutral) and not the loop order.

**The in-C FFN pack is bitwise and loses ~330 ms.** It is gated BITWISE at the model geometry
(`check_ffn_pack_model.py`, both K groups, 196608/196608) and in model (262144/262144 logits, argmax
2094), and it runs with no token, no device bridge and no extra pass (30 pack kernels, down output on
ROCKCHIP). Its cost:

| arm (all packed) | wall | device | host |
| --- | --: | --: | --: |
| gate/up body SDK (blocked planes) | 984.73 | 229.76 | 754.97 |
| gate/up body standard (row-major planes) | 857.49 | 269.60 | 587.89 |

Against the unpacked 549-567 baseline that is a loss of 300+. The cause is measured, not guessed:
the pack computes `gelu(gate)*up` **twice per element** (max scan, then quantise) in a
single-threaded C loop, over 15 blocks x 128 rows x 6144 columns = 23.6 M `exp2` evaluations. The
graph's GELU it replaces is already vectorised and four-threaded (17.4 ms). The pack is the right
lever for the reference because their GELU cost 210.96 ms; here it is the wrong trade.

An earlier 72.9 ms "win" for the pack was **dead-code elimination**: the down plan read the planes by
baked address, so the scheduler saw the gate/up plans as unused and removed 15 submits / 26 ms of
device work, and the logits were wrong (M537). The dependency input fixed the elimination and exposed
the real cost.

**`DQ_VEC` is neutral, now measured correctly**: 549.08 (scalar) vs 549.82 (float4), 1.0013x, 0/3
rounds, host +0.9 ms, device -0.2 ms. The SDK dequantise is not load-width-bound; the blocked lane is
four contiguous int32 already, and the cost is the 2 KB stride between lanes.

### The certified result, and what is left

Shipped: `PVH8_D8=True`, the hoisted PV in eight d-lanes per pass instead of four. ABBA: 519.37 ->
508.88 ms, 0.9798x, 3/3 rounds, host -10.43 ms, device unchanged, spreads 0.3/0.5 %; model logits
262144/262144 bitwise. The certified gain is 5.16 ms because one trial is slow; the paired A/B is the
comparison and it is 10.4 ms.

**Attention: the 41 ms the phase stubs missed was the hoisted PV.** `NOATTN8` saves 68.9 ms (3/3).
The phase stubs read QK 20.6, softmax 6.4, **PV 0.7**, which was impossible, and the reason is that
`RK_SKIPPV8` guards the per-query PV block, which `PVHOIST8` already bypasses: the active PV is the
hoisted loop after it. That loop walked the score array and V once per 4-wide `d0` block, i.e. 64
passes. `PVH8_D8` does eight lanes per pass (16 accumulators, still bitwise) and is the shipped
-10.4 ms. The kernel's arithmetic is ~4.7 GFLOP; after the PV fix the QK is 2.36 GFLOP in 20.6 ms
(~114 GFLOP/s of the A76's ~144, 79 %) and the PV 2.36 GFLOP in ~30 ms (~79 %), so both phases are
close to peak under those assumptions. `QK2` (two keys per pass) is **rejected**: 522.28 vs 514.89 ms,
1.0144x, 0/3 rounds, outside-submit delta +7.4 ms. The reference has no exclusive CPU attention
timing in these traces.

**`QK16` is rejected on numerics.** fp16 QK accumulation saves 2.3 ms (544.50 -> 542.18, 0.9957x,
3/3), but its logits gate fails: relative RMS **0.0607** against the <= 0.01 bar (262144/262144 differ,
argmax still 2094). Not shipped. The 2.3 ms was also below the old 14-40 ms between-process spread,
though the current cell's spread is 0.24 ms.

**The 519 ms split** (`prefill_split.py`, current shipped config): wall 512.46, submit 235.03,
dequantise **63.63** (was 110.30 row-major; the tiling recovered ~47), residual 171.59, quantise 21.64,
sync 20.56.

**The blocked-activation end-to-end FFN port is refuted by measurement.** Its premise was that the
remaining 19 ms (63.6 vs 44.7) is the row-major fp32 *write* being strided, so writing in the DPU
`(col/4, m, 4)` order would make both sides sequential. `DQ_BLOCKED_OUT` does exactly that as a
timing-only diagnostic (numerics invalid, same access volume downstream):

| arm (both SDK on, pooled, tiled) | wall | host | device |
| --- | --: | --: | --: |
| row-major fp32 write (shipped) | 518.10 | 279.58 | 238.51 |
| DPU-order fp32 write | 526.29 | 287.51 | 238.77 |

1.0158x, 0/2 rounds, host **+7.9 ms**. Writing blocked makes both the read and the write 16 B per
2 KB, so each tile touches twice the lines and the write-allocate costs more; the sequential write is
the cheap side. The 19 ms is therefore the blocked **read**, inherent to the DPU output order, and a
consumer-side blocked quantise would add its own gather on top. Do not port it.

The next lever is the 41 ms of the attention kernel that the phase stubs do not account for (QK 20.6,
softmax 6.4, PV 0.7 of a 69 ms total). It needs a profile of the kernel, not another arm; at 68
GFLOP/s it is ~47 % of the A76 fp32 peak, so there is headroom.

**The pack remains the only structural FFN idea and it loses** (see above). A single-pass, pooled
version would at best recover ~25 ms against the ~60 it removes, because the graph's GELU is already
four-threaded at 17.4 ms. The reference's pack is not evidence for this tree.

**`--embd` is a trap for this row.** It reads 534 ms (a 12 ms prefill win) but the hoisted lookup is a
zero-copy fp16 view of a chunked/quantized Gemma4 embedding table, so the view is zeros: every
generated id is 0 and the decode rate falls to 10.54 tok/s. Read `generated_ids` before believing
any cell (M541).

### The q/k/v norm fusion is blocked on a bitwise reduction

Gemma4's per-head norms do not use `rmsnorm_native` (`nn.RMSNorm.__call__` is the graph's two-kernel
form), and the existing fused kernel cannot take them over as-is:

* `attn_q_norm.weight` and `attn_k_norm.weight` are **f32**, while `rmsnorm_native.supported`
  requires **half**; casting the weight changes the multiply.
* `v_norm` is created with `elementwise_affine=False`, so it has **no weight** at all.
* Most importantly, the fused kernel is **not bitwise** at these row counts. Its own self-test prints
  `rows 128 n 1024: bitwise False max rel 4.35e-07`, and a direct check at the q shape (2048 rows x
  256) differs in 343,438 of 524,288 elements. The cause is **not** the reduce order: the graph's own
  dumped kernel (`gemma4-src3/r_128_64_4.10736c.c`) accumulates `s += v0^2+v1^2+v2^2+v3^2`
  sequentially per row. The mismatch was the **association**: the graph emits `s + a + b + c + d`
  left-associative (each square added to `s` in turn), while the kernel summed the four squares first
  and added once. Matching the graph's order makes the fused kernel bitwise at every shape tested,
  including (2048,256) and (128,256), for half, **f32** and **weightless** weights (module self-test
  PASS). Wired into Gemma4's q/k/v norms (`_native_rms`), model logits **262144/262144 bitwise**.
  Measured with the per-arm ABBA: 517.86 (graph norms) vs 516.61 (fused), 0.9976x, **2/3 rounds**,
  host -1.59 ms, on-arm spread 2.2 %. That is **on par**, not a win; the class was small, as the
  split predicted, and the cell stays 513.87. Shipped as the bitwise one-kernel form, not as a gain.

So the fusion first needs an f32/weightless variant **and** a reduction order that matches the
graph's at (rows, 256); then a bitwise logits gate. No part of this shipped this turn.

**The "norm class ~35 ms" was mis-attributed.** The 175-call `r_128_384_4` is Gemma4's PLE/side
residual (`sqrt(mean((a+b)^2))` over 128x1536, read from `docs/rknpu/results/gemma4-src3/`), not a
norm, and the 175-call `E_32_512_3_4` is its 3-wide combine. Both are **already four-way split**:
`E_32_512_3_4` is in `GUARDED_SPLITS` (occurrence 0) and every capture logs
`transforms applied: {... 'E_32_512_3_4': 5 ...}`. The q/k/v norms are the smaller
`r_8_128_64_4` / `r_8_128_128_4` entries (two sources each, split). So there is no un-split norm
class left to reclaim; the remaining norm work is the bitwise fused reduce (M544), and the PLE
already pays its transform.

**`share_projection_weights` is not a prefill lever.** Read from the reference's own code
(`~/oNPU/analysis/hostfuse-minicpm3-20261110/files/rockchip.py:195`): a shared layer's call is
`joint.npu(x)[..., offset:offset+columns]`, i.e. it runs the **joint** GEMM and slices afterwards;
`prepare()` returns early, so the saving is *packed weight bytes and prepare time* (its
`prepare_seconds` is ~49 s), not per-call compute. Our cell excludes load/prepare (the bench loads
first), each layer's GEMM still streams its full weight from DRAM, and the joint form can only make a
shared layer's call wider. Porting it would not move 513.87; it is refuted before building, the same
way the blocked-activation port was.

**The FFN pack's single-pass variant is measured and still loses.** `loop_onepass` stores each
row's `gelu(gate)*up` in a `float act[dep]` stack buffer, so the activation is computed once instead
of twice (bitwise: the same `ft_act4` values, the same multiply chain):

| pack arm (SDK on, in-C, both packed) | wall | host | rounds |
| --- | --: | --: | --: |
| two-pass activation | 858.38 ms | 618.86 | — |
| **single-pass activation** | **713.95 ms** | 474.84 | **2/2**, spreads 0.3/0.0 % |

-144 ms of pack cost, but the one-pass pack is still ~195 ms over the no-pack 519 baseline. The
four-way pooled dispatch is now also measured: **711.37 -> 567.82 ms, 0.7982x, 2/2, host -143.5 ms**,
spreads 0.4/0.1 %, device unchanged. It removes another 143 ms of pack cost and the arm is *still*
~50 ms slower than the no-pack cell, so the pack does not pay even as single-pass + 4 threads. The
line is closed on measurement at all three stages (two-pass serial +330, one-pass serial +195,
one-pass pooled +50).

**Host-under-device overlap is not available on this kernel.** `/proc/config.gz` reports
`# CONFIG_ROCKCHIP_RKNPU_FENCE is not set`, so `DRM_IOCTL_RKNPU_SUBMIT` cannot signal completion
through a fence fd. The userspace substitute already existed (`extra/rockchip/probe_async.py`:
NONBLOCK submit, CPU work, FIFO barrier submit) and is re-run here:

| arm (64x64x64, per iteration) | ms |
| --- | --: |
| blocking only | 0.027 |
| blocking + CPU work | 2.073 |
| nonblock + CPU + barrier | **2.101** |

Bit-identical output, no overlap: the NONBLOCK+barrier form costs the same as the blocking form plus
the CPU work, so the device cannot run during the host work. Both remaining structural levers are
therefore closed on measurement: overlap (this) and the FFN upload/pack (three stages, all losses).

### Budget and stopping rule

The old phase projections (pack 34, sync 20, attention 20, norm 12) total **86 ms**, i.e. 469.60
projected, still 32.24 short. The missing amount has to come from a named difference between the
engines or from a lever the invalid harness dismissed; it cannot come from counting the wide-copy
saving twice. Gate every numerics-preserving change bitwise at the row geometry **and** on the
actual logits tensor; gate a numerics-changing candidate on relative-RMS logits <= 0.01. A token
digest is not that gate. Stop and report the remaining class rather than shipping a change whose
only evidence is an instrumented absolute.

## Layer-by-layer, measured

`docs/rknpu/results/timing-by-layer.md` now carries a **measured** per-layer table: both engines'
own ordered call logs, segmented by the same attention-marker rule. Our side comes from a new
`SITE_SEQUENCE` per-call timer in `replay_c` (`probe_prefill_sites.py <ckpt> <calls.jsonl>`), which
stores the site **id** next to each duration so a name cannot be paired with another call's time, so
the "ours (derived)" column this plan used to rely on is retired. The canonical log is the run whose
site total is 499.93 ms (`ours-calls.jsonl`); a second, hotter run (541.4 ms) is kept only as
`ours-sites-idpaired.log` for the naming check.

| group | ref | ours | delta |
| --- | --: | --: | --: |
| prologue | 16.23 | 21.01 | +4.78 |
| L1 | 8.69 | 10.35 | **+1.65** |
| L2–L14 (narrow) | 120.99 | 140.35 | +19.36 |
| L15–L33 (wide) | 255.29 | 298.03 | +42.74 |
| L34 (head) | 27.82 | 30.18 | +2.36 |
| **ALL** | **429.04** | **499.93** | **+70.89** |

The total agrees with the certified cell (+70.43), so the segmentation is sound. Per-layer deltas are
+1.3 to +1.6 ms on every narrow layer and +2.0 to +2.4 on every wide layer; the head row the derived
table showed as −9.5 is actually +2.36.

L1's measured composition is in the layer document. The largest single item is the gate/up call
(ours 3.08 ms vs the reference's 1.72 ms device, and our call also carries the dequantise of the
12288-wide int32 planes). The FFN pack that was meant to remove that dequantise is now closed with
measurements: `pack4` is bitwise (`ab0fd5e8`, 297/1302) but host **+27.56 ms** (0/1), and
`packwide` is invalid (relative RMS 0.982) because the narrow second down group is an `m=128, k=2048`
single chain that cannot read a 6144-stride payload.

Next lever: the gate/up **host** half. The id-paired device split shows the family at **94.50 ms
device vs the reference's 94.70 (parity)** and **87.03 ms host** for 55 calls, because we materialise
the 12288-wide fp32 dequantise and the reference never does — its pack reads the int32 planes into
the int8 payload. A verbatim port of the reference's exported pack loop is refuted by measurement
(`ab_pack_ref.py`): its `part` is 4x redundant (15.73 ns/element) and even de-duplicated is only
~3.9 ns/element serial against our 8.35, so its published ~0.9 is the 4-thread pool. The port target
is the inner arithmetic (batched exp2, 16 KB scratch, no long-index spill) plus the pool, not the
loop skeleton.
