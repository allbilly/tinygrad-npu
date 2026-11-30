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

- [ ] Split **both** warmed engines by blocking submit, host packing/quantisation, sync,
  dequantisation, CPU attention/activation, and residual. Use `prefill_split.py` and
  `prefill_sites.py` in `extra/rockchip/`. Record `class | ours | reference | delta | provenance`
  in ms/request, and reconcile each column to its own wall. Unmatched classes stay unknown.
  `results/gemma4-prefill-sites/run.log` identifies the 55-call `128×12288×1536` family
  (175.76 ms) and the 82-call `64×1536×4096` family (103.17 ms). Both are **fused call walls**,
  not device times or recoverable savings.
- [ ] First test the shared-upload hypothesis on the right consumer. In the archive's
  `~/tinygrad/tinygrad/llm/kernels/rockchip_gelu_ffn.py`, `parts=self.down.parts`; packing
  precedes the `shared_input` branch. The branch uploads one packed allocation and passes
  offsets to the **down-projection** K groups while preserving per-group scales. Trace the
  local producer, payload offsets, scale slices, bytes written/synced and consumers in the
  shipped replay. Do not assume 55 gate/up calls mean 55 duplicate uploads.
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
- [x] **DeepSeekOCR-3B's crash is located, and it is a dispatcher bug, not a model bug.**
  A 4-token run now completes (`results/dsocr-recheck/`, exit 0), but the recorded launcher at the
  cell's own geometry (**128/64, 512**) still dies in the **first forward** after loading
  (`results/dsocr-recheck-3plus3/run.log`: 21 lines, load 48.6 s, then SIGSEGV with no trial). The
  short run only dodged it.
- [ ] **Fix `attn_headgroup`'s unguarded generic arm.** `extra/rockchip/attn.c` declares
  `float sc[MAXG][CAP]` with `#define MAXG (H_ / KVH_)`, and every specialised arm is gated
  `MAXG >= nh` - but the fallback arm is not:
  ```c
  } else {
      for (int t = 0; t < nh; t++) { ... sc[t][j] = ...; }
  ```
  `attn_native.supported()` accepts any `heads % kv_heads == 0` and never asks whether the *pool
  group* fits `MAXG`. DeepSeekOCR is MHA (`H_ == KVH_`, so `MAXG == 1`) while the 4-way pool hands
  the kernel `nh == 4`, so the generic arm writes `sc[0..3]` into a one-row array - a stack overflow
  per call, which is the segfault. The compile warning is the same defect from the other side
  (`sc[1][j]` past the end at `MAXG == 1`).
  The fix is **not** a one-line gate, and the reason decides it: every arm of that kernel, the generic
  one included, loads **one** `kj` for all `nh` heads of a call (`bh_kv` is computed for the whole
  call). That is only correct when all `nh` heads share a KV head, i.e. `nh <= H_/KVH_`. So
  `MAXG = max(H_/KVH_, group)` would silence the overflow and compute GQA arithmetic on an MHA model;
  and clamping `nh` inside the kernel would drop heads from the output. The bound belongs where the
  **head group is chosen**: a call may cover at most `H_/KVH_` query heads, so an MHA model must be
  driven with `nh == 1` (more calls), not with the 4-way pool's group. That changes the split, so it
  needs its own bitwise gate at dsocr's `(h, kvh, D, tok)` **and** a re-run of a certified row's
  attention before the row can be certified. Written up here rather than half-applied.
- [ ] If duplicate transfers are exposed, test one shared allocation with unchanged scale
  boundaries. Check bytes, offsets, lifetime across replay and deterministic logits. If there
  is only one transfer or the paired wall does not move, drop this candidate. Next test the
  largest measured delta: e.g. remove an intermediate write between activation and down-projection
  if host traffic dominates, or compare working submit layouts if device time dominates. The
  archived SDK and wide-tile paths are comparison cases. No port is required. Keep `k ≤ 4096`
  per task and respect existing per-core prefill widths; never submit an unverified descriptor.
- [ ] Reprofile after each retained change. Measure decode on the same build. The cold 1+1
  softmax-vector trial did not resolve a warmed effect; do not prioritize it without new evidence.

## 3. TinyLlama: remove 0.404 ms from the decode step

- [ ] Use the shipped `nh == 8` QK hoist as control. Refresh the older
  `results/tinyllama-decomp/` profile with `probe_decode_sites.py` and `host_split.py` on that
  build. Split blocking submit from host time inside the fused call, CPU kernels and outer
  replay/sampling. Report ms/token and submits/token alongside clean throughput.
- [ ] Test the largest *exposed* class. For replay overhead, count Python segment breaks and
  redundant scalar/buffer transitions in a captured step; remove one only if the trace shows
  it actually runs. If sync/wait dominates instead, trace buffer ownership and completion
  before testing removal of one redundant wait. If device time dominates, compare bytes and
  submit geometry on the same projections before changing a kernel. The reference's event-wait
  flag alone is not evidence for async submission. Do not reopen the flat V-hoist experiment.
- [ ] Compare against the **26.7479** control, not an older pre-hoist result. Keep prefill
  within its published target. If an ablation cannot cover the gap, report its measured wall
  contribution and re-rank the remainder; do not multiply isolated call costs into a forecast.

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
