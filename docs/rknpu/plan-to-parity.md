# RK3588 parity with the published oNPU cells

Two rows in `extra/rockchip/pinned_table.py` miss a published median: **Gemma4-E2B** and
**TinyLlama-1.1B**. The recent handoff also identified **DeepSeekOCR-3B** as a current-tree
correctness blocker. Keep it on a separate recovery track. Its old passing report is evidence
for a working configuration, not a certificate for the current path.

| Row          | Selected TTFT → published (ms) | Selected decode → published (tok/s) | Local report under `results/`    |
| ------------ | -----------------------------: | ----------------------------------: | -------------------------------- |
| Gemma4-E2B   |               539.46 → 479.08 |                    11.3522 → 11.37 | `cert-mrowsoff-gemma4b/report.json` |
| TinyLlama    |               222.29 → 235.18 |                    26.7479 → 27.04 | `tinyllama-hoist8-r5/report.json`   |
| DeepSeekOCR  |               564.23 → 617.63 |                     38.575 → 37.24 | `dsocr-split-clean2/report.json`    |

These are existing results, not new measurements. The arithmetic targets are **60.38 ms/request**
for Gemma4 prefill and **0.404 ms/token** for TinyLlama decode (`1000/26.7479 − 1000/27.04`).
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

- [x] **Both warmed engines split by class** (table below). Device is the driver's own
  `hw_elapse_time`; host is wall minus device. `results/gemma4-prefill-sites/run.log` still gives
  our per-family fused-call walls (55-call `128×12288×1536` at 175.76 ms, 82-call
  `64×1536×4096` at 103.17 ms), which are call walls, not device times.
- [x] **FFN-tail fusion: closed on measurement** (results/gemma4-ffn-tail/RESULT.md). One kernel
  reading the int32 planes, dequantising and activating is **bit-exact** (0/262144 logits) and removes
  **49.7 ms** of real work (32.35 in-call dequantise + 17.35 activation), but the pack costs **72.98 ms**
  and the graph's activation kernel had been absorbing neighbouring elementwise work, so `E_524288_3`
  merely redistributed (20 wide calls -> 55 narrow, same 30 ms). Net **+38.9 ms**, plus a 10.96 ms
  mapping regression on an untouched projection. Switch stays `FFN_TAIL_NATIVE = False`.
- [x] **The generated norm class is closed at ~5 ms of headroom, not 60** (this turn). The captured
  `E_32_512_3_4` is not a plain norm: it is `(x / rms) * w` **already fused with the residual add**
  (`residual + (x / rms) * w` in the other capture) over a stride-3 interleaved layout, 12 scalar
  loads and 12 scalar stores per `(row, group)`. Floor arithmetic: 175 calls x 196 608 elements =
  34.4 M at 14.33 ms is 0.416 ns/element with four threads, 1.67 ns single-thread, **3.7 cycles per
  element at 2.2 GHz**, of which a vectorised `fdiv` is ~2.0. A perfect float4 transcription that
  keeps the divide and the fused add can remove at most the ~1.7 cycles of stride-3 scalar access,
  i.e. **~35% = 5.0 ms**. The same reading applies to the rest of the class: `E_524288_3` is 8.5
  cycles/element for 14 flops plus a divide, `r_128_384_4` 9.7 ms, attention 56.7 ms at 46% of fp32
  peak. Sum of every plausible host win is **~20 ms against the 60.38 ms gap**, so gemma4 is not
  closable from the host side.
**Reproduce it:** `.venv/bin/python extra/rockchip/onpu_profiles.py gemma4-e2b` for the
checksum-selected recipe, then `.venv/bin/python docs/rknpu/results/ref-gemma4-body/repro_body.py`
for the 437.36 ms run. Do **not** use `run_ref.py`, which overrides the recipe. Exact commands,
API calls and the reason the live 461.72 ms cohort differs are in
`results/ref-gemma4-body/RESULT.md` ("Reproducing the reference's numbers").

### Gemma4: how the reference's prefill was measured (and the trap that voided the first attempt)

The reference's prefill cannot be read from a Python hook: its native replay compiles C that calls
libc `ioctl` directly, so a wrapper on `rk.DRM_IOCTL_RKNPU_SUBMIT` sees 0 of its submits. Two
instruments, both read-only with respect to the archive:

| instrument | what it reads |
| --- | --- |
| `extra/rockchip/ref_gemma_probe/ioctl_probe.c` (`LD_PRELOAD`) | every `ioctl` 0x41: `hw_elapse_time`, a monotonic timestamp, task count, core mask |
| `extra/rockchip/ref_gemma_probe/labels_sitecustomize/` | `NativeReplay.labels`, i.e. the per-call kernel names including the INT8 geometry |

`docs/rknpu/results/ref-gemma4-body/repro_body.py` drives the app's own HTTP API (so the recipe is
looked up by checkpoint checksum, never retyped), snapshots the probe at request boundaries with
`SIGUSR2`, and derives `prefill` from `submits(1 token) - one decode token` where one decode token
is `submits(2 tokens) - submits(1 token)`.

**The trap, measured:** the first version of that runner sent one sentence and the trials' own
metrics read `prompt_tokens=50`. At 50 rows the projection families pad to 64 and the m=128 shapes
never run, so the submit count it produced (102) described a different row and was discarded. The
runner now asserts `prompt_tokens == 128 and cached_tokens == 0` per trial and fails closed (M519).
The prompt is the fixture's own text, saved as `results/ref-gemma4-body/prompt128.txt`.

### Gemma4 to 479.08: the plan, and the one measurement that decides it

**Gap: 60.38 ms** (certified 539.46 = trials 539.1 / 541.7 / 539.5 at 68.4-70.2 C, target 479.08).

**Both engines are now measured on this board at the row's own 128-token prompt** (the reference via
its own HTTP API and checksum-selected recipe, `results/ref-gemma4-body/report.json`; ours from
`cert-mrowsoff-gemma4b` and the `--gen 1` prefill run in `results/gemma4-body-ours`). Every reference
trial asserted `prompt_tokens=128, cached_tokens=0`; its prefill is `submits(1 token)` minus one
decode token, where one decode token is `submits(2) - submits(1)`.

| class | ours | reference | delta | provenance |
| --- | --: | --: | --: | --- |
| prefill wall | **539.46** | **437.36** | **+102.10** | 3+3 certified (ours) / 3 measured after 2 warm-ups (ref) |
| prefill device | 277.7 | 163.6 | **+114.1** | ours `prefill_npu_ms` (297 submits, 1137 tasks); ref `hw_elapse_time` over 102 submits |
| prefill host | 261.8 | 273.8 | -12.0 | wall minus device, same runs |
| prefill submits | 297 | 102 | +195 | same |
| decode device / token | 78.8 | 75.75 | +3.05 | ours `decode_npu_ms_per_token`; ref 282 vs 277 submits |
| decode tok/s | 11.35 | 11.48 | -0.13 | |

**The host is not the gap: ours is 12.0 ms *faster*.** The whole 102.1 ms is the device body, and it
is the **number and shape of submits** (297 against 102), not a faster kernel in isolation: both
engines push the same packed weights through the same 6 TOPS recipe. Matching the reference's body
while keeping our own host would read **425.8 ms**, i.e. **53.3 ms inside 479.08** - so the row is
reachable by a geometry port alone, and no host work is required.

The old reading in this document - "the reference's device cannot be timed, so the row is
unreachable" - was wrong on both halves: the body is measurable through a libc `ioctl` shim (below),
and it is 114 ms faster.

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

Host classes, unchanged, from `results/gemma4-prefill-sites/run.log` (wall 534.9, 98% attributed):

| class | ms | measured rate | verdict |
| --- | --: | --- | --- |
| dequantise (in-call) | 48.3 | 0.72 ns/element, pool never tested for prefill | open |
| CPU attention | 57.1 | 46% of fp32 peak, 1.63 ms/call | ~1.3x at best (QK44/QK2) |
| `E_524288_3` | 30.5 | 8.5 cycles/element, stride-3 scalar access | ~35% recoverable |
| quantise | 22.7 | in-call, pooled | at floor |
| GELU | 17.4 | 0.68 G elem/s, exp-bound | at floor |
| other CPU elementwise | 47.7 | norm class measured closed at ~5 ms | <=5 |
| syncs | 19.1 | 1.0 us per ioctl | at floor |
| python/dispatch | ~13 | | |

So the host is bounded at **~20 ms** by four independent floor calculations, and it does not need
to be touched: the reference's own host is 12 ms slower than ours.

**Step 1 is done and it says yes.** The reference's prefill is 102 submits / 163.6 ms device
(`results/ref-gemma4-body`), against our 297 / 277.7. What remains is to name those 102 submits and
port the geometry that produces them: the labels probe
(`extra/rockchip/ref_gemma_probe/labels_sitecustomize/`) records `NativeReplay.labels`, i.e. every
INT8 projection's `{m}_{n}_{k}` in call order.

**Step 2: LANDED. 497.91 ms certified** (`results/gemma4-sdk-body`, trials 497.58 / 497.91 /
497.93 at 72.1-75.8 C, 0.07% spread, 297 submits, 1,302 tasks, device 237.7 ms). The port is the
reference's SDK split-row body for the 55 gate/up projections: device **136.53 -> 93.97 ms**, total
prefill device **278.0 -> 236.5** against the reference's 239.35, and the prefill wall in the same
harness 546.9 -> 494.7. Gates: 216/216 register words equal to the reference's generator;
`check_sdk_body.py` bitwise at `128x12288x1536` (and 2.403 -> 1.702 ms); `check_sdk_linear.py`
bitwise on a real `NPULinear`; then 3+3. `SDK_PREFILL = True`; details in
`results/gemma4-sdk-body/RESULT.md`.

**Remaining: 17.38 ms (+3.6%), all host.** `gemma4-sdk-vec` certified 496.46 ms (496.00 / 499.80 /
496.46) with `prefill_npu_ms` 232.5 against the reference's 239.35, so the device is closed and
496.46 - 232.5 = 264.0 ms of host stands against the reference's 198.0. Two bounds are measured and
neither is implemented: cache syncs **9.3 ms** (`SKIP_SYNCS` 492.5 -> 483.5 in the same harness)
and the stride-3 `E_524288_3` class **~10 ms** at its floor. The sync saving is mostly 346 MB of
output invalidation, not ioctl overhead, so skipping the call is not a fix; attention is already
four-threaded through librkpool. The dequantise pool is **not** neutral: the corrected serial arm reads
767 ms against 552 pooled on the SDK body, and the tiled blocked read is what recovered the 24.3 ms.

**Step 2 candidates, for the record:**
- device: adopt the reference's `_sdk` body for the 55 gate/up calls. Ours spends 136.5 ms there
  (2.48 ms/call); their split-row body (`rows=84/44`, 6 tasks, CBUF `0x84`/`0x93`) is the same
  arithmetic on the same weights, so it is bitwise-testable at the exact geometry.
- host: ours is 261.8 ms against their 198.0, and the dequantise pool is now measured **neutral on
  gemma4 prefill as well** (`ab_fused_host.py --which dequant`, 4 rounds, 1.0006x, 1/4 rounds), so
  the host target is one of the other classes, not that pool (M520).

 Land the geometry as one change, gated bitwise at the shipped shapes, then a
prefill A/B, then 3+3. The candidate must reproduce the reference's **submits-per-projection** (its
102 for the same 35 blocks), because that ratio, not the kernel body, is where 114 ms sit. The one
mechanism already identified in their source and absent from ours - the native lhs packing
`((c+j)/16*rows + r)*16 + (c+j)%16` (M485/M487/M488) - is a *packing* change: packing and
descriptor land in one commit, because a packed buffer with the old descriptor is an invalid submit
that wedges the NPU. Gate: bitwise on the packed planes and the dequantised output at both dominant
shapes, then `logits_sha256`, then a paired prefill A/B, then 3+3.

**Step 3, only if Step 2 gives less than 114 ms.** Then the host must supply the remainder, and the
ranked candidates are the three still-open host rows above: dequantise pool for prefill (48.3 ms,
never tested at this shape; the rejected column split was decode-only), `E_524288_3` unit-stride
layout (30.5 ms at 8.5 cycles/element), and the QK44/QK2 attention arms (57.1 ms, 46% of peak,
bitwise, and untestable until this session's module-identity fix - M518). Best case ~20 ms, which
does not close the row alone.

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
`extra.rockchip.attn_native` - a different module object - so the arms never fired and each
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
   `extra/rockchip/npu_linear.py`, the `planes_serial` block after the submit). The change is the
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
| submit (blocking ioctl) | 238.24 | 41.7 % | the device half; the reference's is 238.7 |
| dequantise | 104.97 | 18.4 % | down + attention plans only now; 4-way pooled |
| residual (outside the fused calls) | 180.28 | 31.6 % | attention 58, elementwise 87, norm 16, embedding 8 (instrumented) |
| syncs | 25.77 | 4.5 % | |
| quantise | 21.84 | 3.8 % | |

Per-site (`prefill_sites.py`, instrumented, wall 677.5): gate/up `128_12288_1536` **297.3 ms / 55
calls** (5.41 ms wall against 1.73 ms device), down `64_1536_4096` 107.4 / 82, attention
`attn_128_512` 58.0 / 35, **`E_524288_3` 30.4 / 20**, `E_32_512_3_4` 25.1 / 175, `r_128_384_4`
9.6 / 175, embedding `E_32_35_8_8_4_4` 8.3 / 1.

**To reach 437.36 the remaining -104.2 ms has to come from the residual 180 and the dequantise 105,
not from the FFN path** - that path is now spent (the pack is in, and the ablation that removed all
four passes read 547.3 ms, i.e. the reroute's whole ceiling was ~34 ms at that band).

### Order of attack, from the measured split

1. **`E_524288_3`: 30.4 ms, 20 calls, one per wide block.** It survives the pack, so it is not the
   activation any more; 524288 = 128x4096 floats and 1.5 ms per call is 1.3 GB/s, far off the copy
   rate. Trace it (`DEBUG=2` names it) and delete or fuse it. Gate: bitwise, then wall.
2. **Dequantise 105 ms.** Everything left is the down (17.7 M elements) and the attention
   projections. Vectorise the *loads* only (float4 over the (n/4, m, 4) lane keeps the arithmetic
   and the rounding identical). Expected ~2x on the loop; gate bitwise at four geometries.
3. **Residual attention (~58 instrumented).** Re-measure the phase stubs on this tree
   (`QK`/`PV`), then the K/V hoist that won on qwen2 if the head split matches. Gate bitwise.
4. **Norm class (~35 instrumented).** Fuse residual+norm into the stride-3 pass; the documented
   floor is ~35 % of that form. Gate bitwise.
5. **Syncs 26 ms** - needs a non-cacheable plane mapping, not a skipped ioctl. Gate bitwise at the
   row geometry.
6. **Embedding gather 8.3 ms**, one call; the reference's lookup is 0.74. Integer-only, so bitwise.
7. **Quantise 22 ms** - only after the rest.

Sum of the credible asks is ~180 ms against a 104.2 ms requirement, so 437.36 is reachable in
principle - but only if items 1 and 2 move, and they are 135 of the 180. If item 2 stalls at the
current rate, the plan does not close.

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
| device | 238.0 | 232.5 | 238.7 |
| host | 343.2 | 264.0 | ~198.7 |
| temperature | 73.9-76.7 C | 73.0-75.8 C | 73.9 C start |
| decode | 11.41 tok/s | 11.378 | 11.48 |

Same tree, **serial** dequantise: 718.13 ms (`gemma4-sdkfixed`). Pool is worth 137 ms and is
bitwise at four geometries.

A third run, `gemma4-sdkfixed-pool`, read 507.10 ms and is **withdrawn**: its pooled dequantise had
no SDK branch, so 55 gate/up plans read a blocked plane row-major - the same defect as
`sdk = False`, one branch over. The corrected blocked read (581.22) is 74 ms slower than that
row-major read, which is the cost of the SDK layout's stride (`(j/4)*m*4 + row*4 + j%4`).

**The gap is 143.9 ms, all host** (343.2 vs ~198.7), and the biggest single item in it is the
dequantise: 104 M elements, now reading a strided blocked plane. The broken dequantise read the same 4096-int
block for all 128 rows (cache-resident, ~1/128 of the traffic); the correct one streams
`128 x n` int32 per plan. Measured phase split on the corrected tree (`prefill_gemma.py`, 2 trials):
device 235.6 ms, **dequantise 276.0 ms**, quantise 22.3 ms. That is the whole regression and the
whole opportunity: the reference's equivalent pass (`rockchip_int8_gelu_pack`) is 61.8 ms for the
same 35 blocks, because it reads the planes once and writes int8 codes instead of 6 MB of fp32 that
are then read back twice (GELU, quantise).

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

## Gemma4 to 437.36: the current plan

**Target 437.36 ms; certified 513.87 ms; gap 76.51 ms** (513.36 / 513.87 / 526.87, device 238.0,
decode 11.380, 73.9-77.6 C, `results/gemma4-pv8`). The reference's own request on this board is
437.36 ms at 379 submits and 238.70 ms of device time. The trajectory this session: 555.60 standard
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

### Second question: the reference's TTFT boundary is not settled

`results/ref-gemma4-body/report.json` reports 379 submits / 238.70 ms for a one-output-token
request and derives 102 / 163.25 by subtracting a decode step, while the full request is
17,830 submits = 379 + 63 x 277. The two readings describe different boundaries (with and without
the first generated token's body). Our blocking-ioctl wall and the reference driver's `hw_ms` are
also different clocks. The 437.36 target is unaffected; the **cause** of the 118.24 ms is not to be
assumed to be "all host" until the last submit before first-token emission is named.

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

**What this leaves.** With the SDK body, host 309.2 against the reference's 198.7. The measured
classes are dequantise ~105 (not load-bound), attention ~57 against 11, norm ~35, syncs ~26,
quantise ~22. The largest single class gap is attention, not the FFN.

### The certified result, and what is left

**`gemma4-pv8`: 513.87 ms** (513.36 / 513.87 / 526.87), decode 11.380 tok/s, 297 submits, 238.0 ms
device, 73.9-77.6 C, clocks zero drift, spread 2.6 % (one 526.87 trial; the other two are 513.4/513.9).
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
near the arithmetic floor. `QK2` (two keys per pass) is **rejected**: 522.28 vs 514.89 ms, 1.0144x,
0/3 rounds, host +7.4 ms. There is no large win left inside this kernel's arithmetic; the reference's
11 ms is not credible for this work.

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
