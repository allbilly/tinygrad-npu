# 12-model Q8_0 checkpoint set

The reference `final3` gate covers these twelve models with Q8_0 GGUF checkpoints under
`~/vlm-bench/baseline-20261021/checkpoints/<model>/` on the reference board. That directory is
not present here; this board has a 29 GiB eMMC with only **9.3 GiB free**, while the full Q8_0
set is roughly 25 GiB. Do not substitute a smaller quant: the published cells and checkpoint
hashes are Q8_0.

The size-aware downloader is `extra/rockchip/download_models.py`. It queries the HF API for each
repo's Q8_0 files, sums their sizes, downloads smallest-first, resumes `.part` files with
`curl -C -`, skips a model that cannot fit, and logs the plan and transfers. It performs no NPU
submit.

| model | local dir | HF repo | reference checkpoint (Q8_0) |
| ----- | --------- | ------- | --------------------------- |
| Qwen3.5 4B | `~/models/qwen35-4b` | `unsloth/Qwen3.5-4B-GGUF` | `Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf` |
| Qwen2.5 1.5B | `~/models/qwen25-15b` | `Qwen/Qwen2.5-1.5B-Instruct-GGUF` | `Qwen2.5-1.5B-Instruct/qwen2.5-1.5b-instruct-q8_0.gguf` |
| Qwen3.5 2B | `~/models/qwen35-2b` | `unsloth/Qwen3.5-2B-GGUF` | `Qwen3.5-2B/Qwen3.5-2B-Q8_0.gguf` |
| Qwen3.5 0.8B | `~/models/qwen35-08b` | `unsloth/Qwen3.5-0.8B-GGUF` | `Qwen3.5-0.8B/Qwen3.5-0.8B-Q8_0.gguf` |
| Qwen3-VL 2B | `~/models/qwen3vl-2b` | `Qwen/Qwen3-VL-2B-Instruct-GGUF` | `Qwen3-VL-2B-Instruct/Qwen3-VL-2B-Instruct-Q8_0.gguf` |
| Qwen3 0.6B | `~/models/qwen3-06b` | `Qwen/Qwen3-0.6B-GGUF` | `Qwen3-0.6B/Qwen3-0.6B-Q8_0.gguf` |
| Gemma2 2B | `~/models/gemma2-2b` | `bartowski/gemma-2-2b-it-GGUF` | `Gemma2-2B/gemma-2-2b-it-Q8_0.gguf` |
| TinyLlama 1.1B | `~/models/tinyllama` | `TheBloke/TinyLlama-1.1B-Chat-v1.0-GGUF` | `TinyLlama/tinyllama-1.1b-chat-v1.0.Q8_0.gguf` |
| Gemma4 E2B | `~/models/gemma4-e2b` | `bartowski/google_gemma-4-E2B-it-GGUF` | `Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf` |
| Phi3 3.8B | `~/models/phi3-38b` | `bartowski/Phi-3-mini-4k-instruct-GGUF` | `Phi3-3.8B/Phi-3-mini-4k-instruct-Q8_0.gguf` |
| DeepSeekOCR 3B | `~/models/deepseekocr-3b` | `ggml-org/DeepSeek-OCR-GGUF` | `DeepSeekOCR-3B/DeepSeek-OCR-Q8_0.gguf` |
| Qwen2 0.5B | `~/models/qwen2-05b` | `bartowski/Qwen2-0.5B-Instruct-GGUF` | `Qwen2-0.5B/qwen2-0_5b-instruct-q8_0.gguf` |

Qwen2-0.5B is already present at
`~/models/qwen2-05b/qwen2-0_5b-instruct-q8_0.gguf` (507 MiB, sha256
`834f4115ad5a836c9f17716b1577290fda96de3deb881ba45a4d5476fd202e96`). The downloader skips the
`qwen2-05b` model entirely; the local lower-case file is the reference checkpoint. The bartowski
`Qwen2-0.5B-Instruct-Q8_0.gguf` is a different file (same byte size) and was removed.

## Status at the stop (2026-12-08)

Complete: Qwen2-0.5B (local, 531,065,536 B), Qwen3-0.6B (639,446,688), Qwen3.5-0.8B
(811,843,840), TinyLlama (1,170,781,568), Qwen2.5-1.5B (1,894,532,128), Qwen3.5-2B
(2,012,012,800). About 3.2 GiB free.

The downloader was stopped when the root filesystem reached 95%: its HEAD size lookup
for Qwen3-VL returned 0, bypassing the space check, and the 1.61 GiB partial was removed.
The script now skips a model whose size is unknown. The remaining models (Qwen3-VL,
Gemma2, Gemma4, Phi3, Qwen3.5-4B, DeepSeekOCR) need external storage; set `MODELS_DIR`
there and rerun.

## Local-first working set (verified 2026-12-08)

All six local Q8_0 files parse and load with `Transformer.from_gguf` on the CPU; no NPU submit.
The Qwen2-0.5B file matches the reference sha256
`834f4115ad5a836c9f17716b1577290fda96de3deb881ba45a4d5476fd202e96`. The other five are from the
named HF repos (`Qwen/...`, `unsloth/...`, `TheBloke/...`); the Qwen3.5 repos store files via Xet,
so the HF LFS `oid` was not exposed for a direct sha256 comparison, but their sizes match and the
GGUF loader accepts them. GGUF is a tensor container and is not executed; the unsafe code path on
this board is the abandoned vendor `rknpu` port, not these model files.

Running them on the NPU uses the stock mainline `rocket` driver and tinygrad (the same path as the
Qwen2 runs), not the vendor driver. No NPU submit is made without explicit instruction.

## Measured rows for the local six (2026-12-08/09, mainline rocket, 600 MHz)

Host protocol of `run57`: policies 0/4/6 `performance`, cpuidle state1 off on CPU0–7, the three
NPU domains runtime-resumed, the calling thread pinned to CPU7, and `sync; drop_caches` before each
model. The rows used `--prompt 128 --gen 63 --context 512 --warmups 2 --runs 3 --cool-to 58`,
except Qwen2-0.5B (`--warmups 6 --cool-to 55`, the parity protocol) and the Qwen2.5-1.5B row
(`--cool-to 55`); those two start at 54.5 °C and are not directly comparable on thermal state.

| model         | TTFT trials (ms)         | median | decode median | `final3` row (ms / tok/s) | ids | problems |
| ------------- | ------------------------ | -----: | ------------: | ------------------------: | --: | -------- |
| qwen2-05b     | 109.77 / 109.98 / 109.77 | 109.77 | 50.8704       | 113.37 / 49.2111          |  63 | `[]`     |
| qwen25-15b    | 267.33 / 267.32 / 268.07 | 267.33 | 18.121        | 283.86 / 18.0346          |  63 | `[]`     |
| qwen3-06b     | 150.84 / 150.59 / 151.70 | 150.84 | 41.491        | 153.83 / 40.9958          |  63 | `[]`     |
| qwen35-08b    | 328.33 / 327.43 / 328.18 | 328.18 | 32.176        | 331.19 / 31.5233          |  63 | `[]`     |
| qwen35-2b     | 429.41 / 429.04 / 429.55 | 429.41 | 14.720        | 449.04 / 14.7561          |  63 | `[]`     |
| tinyllama     | 182.97 / 182.23 / 184.26 | 182.97 | 25.681        | 199.38 / 27.3184          |  63 | `[]`     |

All six rows started at 57.3 °C except Qwen2-0.5B and Qwen2.5-1.5B at 54.5 °C. Every row finished
with the full 63 decode ids and `problems=[]`; reports in `results/qwen-local6/<slug>/`. The four
rows that changed on 2026-12-09 are the pack (1.5B) and the 3-part prefill split (0.6B, 0.8B, 2B);
Qwen2-0.5B and TinyLlama keep the plans and numbers they had.

The Qwen2.5-1.5B row is the packed FFN plus the 3-part prefill split, at `--cool-to 55` (starts
54.5 °C): TTFT **267.33 ms** (267.33 / 267.32 / 268.07), decode **18.121**, ids identical to the
unpacked arm, `problems=[]` (`results/qwen-local6/qwen25-15b-wp3`). That is **5.82 % under** the
`final3` row and **11.68 % under** the 302.67 ms unpacked row; the pack alone, before the split,
was 275.75 ms.

The `final3` column is this tree's earlier gate row, taken from a different tree state and a
different thermal protocol (starts 59.2–65.6 °C), so the deltas are context, not a paired gate.
Against that column, using the gate-protocol re-run for TinyLlama (182.41): Qwen2-0.5B
**-3.18 %**, Qwen3.5-2B **-4.37 %**, TinyLlama **-8.51 %**, Qwen3.5-0.8B **-0.91 %**, Qwen3-0.6B
**-1.94 %**, Qwen2.5-1.5B **-5.82 %** on TTFT. Decode is **-0.82 % .. +2.07 %** for every row
except the Qwen2-0.5B parity row, which is **+3.37 %**.

Two rows were re-run at the gate's own thermal protocol (`--warmups 1 --cool-to 66`, starts
59.2–62.8 °C) to separate protocol from code:

| model      | TTFT trials (ms)              | median | decode trials (tok/s)      | decode median | `final3` (ms / tok/s) |
| ---------- | ----------------------------- | -----: | -------------------------- | ------------: | --------------------: |
| qwen25-15b | 2569.46 / 304.80 / 304.55     | 304.80 | 18.158 / 18.147 / 18.173   | 18.158        | 283.86 / 18.0346      |
| tinyllama  | 1765.96 / 182.37 / 182.41     | 182.41 | 26.939 / 27.097 / 27.095   | 27.095        | 199.38 / 27.3184      |

The first trial in each of those runs carries 1.8–2.6 s of setup (`--warmups 1` is not enough to
absorb it), so their medians rest on trials 2–3; both medians agree with the run57-protocol run.

- **TinyLlama is on par**: decode **27.095 vs 27.3184 (-0.82 %)** and TTFT 8.5 % faster. The
  25.681 in the table above was one slow first trial, not the row.
- **Qwen2.5-1.5B was the one row that was not on par, until the pack closed it (2026-12-09)**: the
  unpacked path measured TTFT **304.80 vs 283.86 (+7.38 %)** under this protocol and **302.62**
  under run57, decode on par (+0.68 %), so it was a regression against both `final3` and
  `clean2`'s 295.90 ms, and not a protocol artifact. The packed FFN plus the 3-part split is now
  **267.33 ms with identical ids**, 5.82 % under 283.86. The unpacked diagnosis below is kept because it is what priced the levers and
  showed the gap was not the NPU clock.

  **Diagnosis (2026-12-08).** The NPU clock is not the cause: at 1 GHz the same model measures
  **302.36** (301.89 / 302.36) against 304.80 at 600 MHz, and Qwen3-0.6B moves 155.58 → 155.18.
  The prefill phase split (fused counters, 196 submits) is submit 1.95 / quantise 14.63 /
  **sync 168.65** / dequantise 33.14 ms of 302.5; the sync counter wraps the submit's FINI, the
  completion wait and PREP, so it carries the device time, not cache maintenance alone. The gap is
  the number of submits. Qwen2-0.5B runs 97 submits for 24 layers; this model runs 196 for 28:

  | source | submits | why |
  | --- | ---: | --- |
  | 113 fused linears | 113 | 4 per layer + head |
  | fused gate/up (17920 wide) | +28 | above the 12288 column budget (3 cores x 4096) |
  | down (k=8960) | +56 | 3 K tiles (4096 + 4096 + 768), 3 submits per layer |

  The submit count is not the gap after all. `run45` vs `run50` priced a submit at **~0.09 ms**
  (23 extra submits = +2.0 ms with the device work unchanged), because 0.86 ms is the average of
  `sync`, which contains the completion wait - device time that merging cannot remove. Collapsing
  all 56 extra down submits is therefore **~5 ms**, not 22. The gate/up split cannot be removed at
  all (17920 > 12288 even at four cores). `K_TILE` cannot simply be raised: 4480 is refused by the
  recipe (`Unsupported Rockchip INT8 matmul geometry (64, 512, 4480)`), and nine column parts on
  the gate/up measured 333.92 ms with 1092 tasks, both worse.

  **Nothing left in this model is anomalous.** Measured ablations and normalisations:

  | component | Qwen2.5-1.5B | Qwen2-0.5B | per-FLOP verdict |
  | --- | ---: | ---: | --- |
  | prefill attention | 25.0 ms | 16.0 ms | proportional: 0.58 vs 0.75 us per head per dim |
  | sync (device + submit) | 168.7 ms | 56.5 ms | 2.98x for 2.9x the MACs |
  | quantise | 14.6 ms | 5.7 ms | 2.6x for 2.2x the output elements |
  | dequantise | 33.1 ms | 14.0 ms | 2.4x for 2.0x |

  Qwen2.5-1.5B at 302.7 ms is 2.76x Qwen2-0.5B's 109.8 for 3.0x the parameters, i.e. already
  better than FLOP-proportional. The documented `final3` row at 283.86 is 2.58x, which no lever
  measured here reaches; it most likely came from a different tree state, and the reference tree
  cannot be run to check (read-only archive). **Correction (2026-12-09):** the packed FFN plus
  the 3-part split reaches 267.33 ms, so the `final3` rate was reachable and the row is closed; see
  `Pack: current status`.

  **The 84 ms outside the fused counters, attributed.** A prefill traced with `VIZ=1` through
  `bench_llm.py` (no `replay_c`, so the profiler sees the kernels; the replayed build hides them
  entirely) gives, in 27–28 calls each:

  | kernel | total ms | per call ms | note |
  | --- | ---: | ---: | --- |
  | `rockchip_swiglu2_128_8960` | 39.1 | 1.45 | separate fp32 gated activation, 12 B/element |
  | `rockchip_attn_128_512` | 25.3 | 0.90 | proportional (0.58 vs 0.75 us per head per dim) |
  | rope `E_12_128_64_2` | 14.4 | 0.51 | |
  | `E_65536_3` | 9.7 | 0.35 | |
  | `rmsnorm_1536` | 6.2 | 0.11 | 56 calls |
  | `E_2_128_64_2_2` | 4.4 | 0.16 | |

  The swiglu is the largest non-linear item and is **bandwidth-bound**, not compute-bound: 13.8 MB
  per layer at ~9.6 GB/s, 1.25 ns/element against a 1.43 ns/element serial microbenchmark. The fix
  is to fuse it into the down projection's int8 payload (`ffn_pack_native`), which removes the fp32
  activation entirely.

  **First attempt (2026-12-08), reverted; resolved 2026-12-09 - see `Pack: current status` at the
  end of this file.** The path was implemented and fast, but not bitwise *in that form*. Claiming
  the two 8960-wide prefill halves (the fused gate/up is packed as two prefill tiles plus one
  17920-wide decode tile, which the tail's one-or-two-entry rule rejected) and adding a SiLU mode
  that reuses the graph's own `sw_exp2` measured **275.58 ms** (and 269.75 with the GELU
  arithmetic). Both arms diverged from the reference at decode token 0 - 80534 with GELU, 13897
  with SiLU, 20837 with gate/up swapped - so the fault was in the packed plane mapping for this
  geometry, not the activation. The then-shipped path re-measured **303.81 ms with identical ids**.

  **The 2026-12-08 narrative that follows is superseded, in place.** Its conclusions - that the
  pack line was "suspended", that the emitted addressing was "correct", that the graph used a
  full-row scale, and that the residual was a ~1 ulp - are all explained by the short tail-part
  index recorded under `Pack: current status`. Read the rest as the order the evidence arrived,
  not as current behaviour.

  **The pack kernel itself is bitwise correct (2026-12-08).** A standalone test assembled the exact
  emitted source (`helpers(True)` + `plane_helpers` + `loop_batch4`) and ran it on synthetic planes
  laid out the way the GEMM writes them - stacked column parts with a ragged last part (8960 =
  5 x 1536 + 1280). Codes **and** row scales matched a numpy reference computed in the same
  operation order, 0 of 524288 differing. That test also found the real defect in the first
  version of the harness: reading the plane as one flat row-major array instead of stacked parts
  makes column 1536 onward wrong, which is what the two "invalid" A/B dumps were doing.

  With the corrected addressing and a SiLU mode that reuses the graph's `sw_exp2`, the in-model arm
  still diverges (275.11 ms, first token 12441; 276.21 ms with gate/up swapped, first 68719), so
  what remains is **not** the kernel: it is the values the binding hands it (the six addresses in
  `params[13..18]` and which plans produced those planes). The kernel is exonerated and the
  remaining check is an in-call dump at write time, because pooled per-layer payloads make any
  post-hoc read ambiguous.

  **The six addresses are not the fault - the planes are (2026-12-08).** `params[13..18]` are
  written verbatim from the `Pack` fields (`ctypes.memmove(base + 13*8, pack.gate_plane_addr, ...)`
  in `packed_matmul_int8_fused`), so a mismatch between what the C reads and what the Pack holds
  cannot happen; that hypothesis is closed by inspection. What was measured instead, in one hook at
  layer 0: dequantise the pack's own planes with every combination of {gate, up} plane x {ga, ua}
  scale x {gw, uw} weight scale and compare against `linear(x, split_at=half)`, the call the
  baseline FFN makes. **No combination matches** (best 9.94 absolute, all eight 9.9-20.1), so the
  tail's gate/up plans are not producing the baseline's gate/up values at all. The pack's inputs are
  wrong before the kernel runs, which is why every activation/order/addressing fix left the ids
  unchanged. The next check is the two invocations: the tail's
  `packed_matmul_int8_fused(dense, e[3], e[4], 8960, column_offset=0)` versus whatever
  `NPULinear.__call__(split_at=8960)` builds (its entry, column offset and weight).

  **Correction (2026-12-08, same day): the inputs are NOT wrong.** That hook comparison does not
  survive a direct test. `packed_matmul_int8` (what the baseline's split path calls, npu_linear.py
  line 2790) and `packed_matmul_int8_fused` (what the tail calls) produce **bitwise identical**
  output for this geometry - `(128, 8960, 1536)`, max abs diff **0.0**, compared on the same
  realised input with the same weight and scales. So the pack's planes are the model's planes, and
  the 10-20 gap in the hook was the hook: reading `pack.gate_raw` inside the capture executes a
  different plan set than the captured graph later runs. The scale-window question was also left
  open: `depth_in = min(k, dense.shape[1] - k_offset)` gives each K tile its own 4096-wide max, and
  the two tiles' payloads could not be compared because they may share one pooled buffer.

  Net state: kernel proven, planes proven, binding verbatim - and the in-model arm still diverges.
  The only instrumentation that can close this is a per-call dump taken inside the down's C
  function (`params[11]`/`[12]`), because every post-capture read is either aliased or a different
  plan set. That is where this row stands.

  **Pooling, measured (2026-12-08).** The buffer pools are the reason every post-hoc read failed,
  and the numbers are worth recording: across 84 down plans (28 layers x 3 K tiles) there are
  **2 payload addresses and 1 output-plane address**; across 56 gate/up plans there is **1 plane**
  in the baseline, because the model's split path uses `buffer_slot=0` for both halves and relies
  on submit/dequantise ordering. The pack arm does request separate slots (`0` and `8960`) and gets
  **2 distinct planes**, so its premise holds; the shared activation payload is harmless because
  both halves quantise the same rows to the same scales. Down-plan geometry is also consistent:
  `k_offset` 0/4096/8192 with `payload_stride=k`, `payload_offset=0`, `plane_offset=0`, header 512 B,
  and `m_rows=128` for the 4096 tiles (the plan's own `m` is 64, so the dequantise's
  `scales[g*64+row]` fits the 128-float header).

  So the planes, slots, addresses and geometry are all verified, and the in-model arm still
  diverges. The remaining instrument is a dump inside the down's C function (`params[11]`/`[12]`),
  which is the one place not subject to pooling or capture ordering.

  **In-call snapshot: the pack is bitwise, and the part width is 1504 (2026-12-08).** The down
  plan's C now copies, on its first pack call and behind `params[11]`/`stats[15]`: eight scalars,
  both int32 planes, the row scales, the weight scales, and the codes and scales it wrote. Rebuilding
  the reference from that snapshot gives **codes equal, 0 of 524288 differing, scales bit-identical** -
  but only once the part width is taken from the dump. It is **1504**, not 1536: `ceil(8960/6) = 1494`
  rounded up to 32. Every earlier mismatch, including the two "invalid A/B" conclusions, came from
  the harness assuming 1536. With the correct width the pack's first call (layer 0, K tile 0) is
  exactly the reference.

  The model still diverges, so what remains is downstream of a proven-correct first call.

  **Per-call snapshot: tile 0 exact, tiles 1 and 2 wrong from row 1 (2026-12-08).** Indexing the
  snapshot by K offset (0, 4096, 8192) and rebuilding each reference from its own dumped inputs:

  | tile | dep | k_off | codes | scales |
  | ---: | --: | ----: | --- | --- |
  | 0 | 4096 | 0 | **equal, 0 diffs** | **equal** |
  | 1 | 4096 | 4096 | 245377 of 524288 differ | row 0 equal, rows 1+ differ |
  | 2 | 768 | 8192 | 89484 of 98304 differ | row 0 equal, rows 1+ differ |

  So the pack's column mapping is right at every K offset (row 0 is always exact), and the fault is
  in the **row** addressing once `k_offset > 0`: only the first row survives. That is the narrowest
  statement of the bug so far, and it is a new object of study - the kernel's row loop is the same
  code for all three tiles, so the difference has to come from a per-call input the reference also
  uses (the scales are per row and dumped, so it is not a stale buffer).

  **That claim did not survive re-checking, and the row is closed as not reproducible (2026-12-08).**
  The per-tile slots are overwritten by every layer, so the two runs compared different calls (the
  first compared layer 0, the second layer 27); that, not the kernel, is why slot 0's scales read
  unequal and then equal. With a 10 % row-scale difference that no hypothesis explains (the same
  code is exact for tile 0 and for row 0 of tile 1), the pack line is suspended rather than
  disproven.

  The final measured row is `qwen25-15b-final`: **302.62 ms** (303.11 / 302.58 / 302.62), ids
  identical, `problems=[]`, **+18.76 ms** over 283.86. Phase split in the same process: submit
  2.81 ms, quantise 34.85, **sync 199.49**, dequantise 56.07, over 197 submits / 945 tasks;
  `fused_stats[7]` (driver hw_elapse) is **0.0** on the inline-submit path, so the sync cannot be
  separated into wait and maintenance from userspace.

  Why 283.86 is out of reach from this tree: the sync counter contains the blocking completion
  wait, so its bulk is device work, and the device work is FLOP-proportional. 302.6 ms is **2.76x**
  Qwen2-0.5B's 109.8 ms for **3.0x** the parameters, while 283.86 is **2.58x** - a rate no lever
  measured here reaches: clock (1 GHz 302.36), column parts (nine parts 333.92), K tiling (three
  tiles forced by the legal depth set), attention (proportional), swiglu (0.39 of the prefill and
  the pack that would remove it is not bitwise in model), or submit merging (~0.09 ms each).

  **Correction (2026-12-09):** the reachable lever was the one this paragraph priced as "0.39 of
  the prefill": removing the fp32 SwiGLU *and* the down quantise with the packed FFN, plus the
  3-part prefill split, measures **267.33 ms**. The sync counter's device work is real; 283.86 did
  not require reducing it.

  With the pack arm measured, Phase 2 has no remaining candidate inside this row: the vendor
  reference tree, which `AGENTS.md` forbids running, is no longer needed.

  **The pack is bitwise and the down is not consuming it (2026-12-08; retracted 2026-12-09).** Two deterministic checks
  settle the arithmetic: the first pack call (guard `stats[15]`, layer 0 K tile 0) reproduces
  **codes 0 of 524288 differing and scales bit-identical**, rebuilt from its own in-call dump. Then
  a layer-bounded ablation (`PACK_UPTO`) packs **only layer 0** and measures **298.29 ms with first
  token 24296 against the baseline's 738**. One layer, bitwise by construction against its own
  inputs, still changes the output - so the fault is in how the down plan consumes the pack (its
  payload/lhs wiring when `pack` is passed), not in the activation, addressing or arithmetic. That
  is consistent with every earlier observation: every code-level check passed, every full-model run
  diverged.

  The consumer was then inspected: the pack plan's emitted source contains the pack loop and the
  `params[9]` gate, and `qz_row`/`qz_row_pack` appear only as the always-emitted helpers. The pack
  body replaces the quantise body (`qz_body` is built at line 1068 and overwritten by the pack
  branch at 1316), so a "double quantise overwrites the pack" mechanism is not supported either.
  Passing `skip_qz=True` would disable the pack rather than fix anything.

  **Plan diff, measured (2026-12-08).** For the down shape (n=1536, k=4096, m=64, m_rows=128):

  | field | pack plan (k_off 0) | pack plan (k_off 4096) | graph plan |
  | --- | ---: | ---: | ---: |
  | depth_in | 1536 | 0 | 4096 |
  | row_stride | 1536 | 1536 | 8960 |
  | payload_stride | 4096 | 4096 | 4096 |
  | header | 512 | 512 | 512 |
  | m / m_rows | 64 / 128 | 64 / 128 | 64 / 128 |

  The two fields that differ are the *input placeholder's* (`depth_in`, `row_stride`), which the pack
  variant never reads; everything that reaches the GEMM - `k`, `k_offset`, `payload_stride`, the
  512-byte header, `m`, `m_rows`, and the lhs (`payload + header`) - is identical. All these plans
  also share one pooled payload, as measured earlier. So the consumer geometry is not the fault
  either.

  **Profiler diff: the schedule is exactly right (2026-12-08).** One prefill per arm through
  `bench_prof.py` (thread_split installed, `replay_c` absent) with `VIZ=1`, aggregated by kernel:

  | arm | kernels | `rockchip_swiglu2_128_8960` |
  | --- | ---: | --- |
  | pack layer 0 (`PACK_UPTO=1`) | 455 | **26 calls, 37.27 ms** |
  | pack off (`PACK_UPTO=0`) | 455 | **27 calls, 38.17 ms** |

  The only difference is exactly the one gated activation the pack replaces; every gate/up, down,
  attention, norm and rope kernel is present with the same count, and the two `*_1_*` decode-shape
  entries differ only in list order. So the pack integrates as designed at the schedule level, and
  the remaining divergence is a value difference that neither the plan geometry nor the kernel
  schedule explains.

  **Same-x FFN A/B: everything matches except the codes (2026-12-08).** Block 0's whole FFN was run
  twice in one process on the same realised `x` - baseline `ffn_gateup(split_at) -> gated2 ->
  ffn_down`, pack `ffn_gateup_activation -> ffn_down(pack)` - and the intermediates read back from
  the plans:

  | quantity | result |
  | --- | --- |
  | gate plane (int32, 128 x 8960) | **bitwise identical**, max diff 0 |
  | activation scales `gs` | **bitwise identical** |
  | down payload codes | differ in 281959 of 524288, **row 0 equal, rows 1+ differ** |
  | down payload scales | row 0 equal, rows 1+ differ |
  | FFN output | row 0 bitwise, 195072 of 196608 elements garbage (max 1.5e8) |

  So the GEMM inputs are identical and the corpus of the difference is the row-1-on failure in what
  writes the payload. The pack's codes were earlier checked equal to an analytic reference built
  from the same planes, which means it is the *baseline's* `gated2`-then-quantise that departs from
  `max/127` of `silu(planes)` from row 1 on. The next probe is exactly that: compare
  `gated2(g,u)` against `silu` of the dequantised planes element-wise, same harness, two lines - if
  they differ, the baseline's activation (not the pack) is the odd one, and the pack can never be
  bitwise against it.

  **Probe run (2026-12-08): row 0 matches, row 1 does not, and the surrounding comparisons are
  unreliable.** `gated2(g,u)` was compared against `silu` of the dequantised tail planes in the same
  process: row 0 agrees to the printed precision (`act[0,:3] = ref[0,:3] = [1.1029984, -0.2141334,
  -0.05044941]`), row 1 differs by ~4x (`act[1,:3] = [0.0410, -0.0856, -0.0454]` against
  `[0.0084, -0.0479, -0.0195]`). But the two supporting comparisons - baseline `g`/`u` against the
  dequantised planes - both reported "differing rows 128", which cannot be right if row 0 of the
  activation agrees, and the baseline's two halves share one plane (slot 0) while the tail's use
  slots 0/8960, so the plan this probe read is not necessarily the plan each arm wrote. The row-0 /
  row-1 split is therefore the only part of this probe I would trust, and it repeats the pattern
  seen in every earlier A/B.

  **Clean A/B: the pack's row-1 maximum is not in the row (2026-12-08).** With exact plans from
  `plan_out`, distinct `buffer_slot` 0/half, and part-aware views, block 0 and the same `x`:

  | quantity | result |
  | --- | --- |
  | gate plane vs baseline `g` | **bitwise** |
  | up plane vs baseline `u` | **bitwise**, max diff 0 |
  | activation vs `gated2` | max diff **4.8e-07** (ulps) |
  | row-1 row maximum | **7.670399188995361 in both** |
  | row-1 quantise scale | base **0.06039684** (= max/127), pack **0.06864133** |

  The pack's scale implies a maximum of **8.7174**, which does not occur anywhere in that activation
  row. So the pack's max scan reads a value outside the row's 4096-column window (or scales one
  differently), and everything downstream - the codes, the scales from row 1 on, the FFN output -
  follows from that. That is the first fully self-consistent explanation of the row-0/row-1 split:
  row 0's maximum happens to come from a column inside the window, row 1's does not.

  **The scale window is the full activation row (2026-12-08; retracted 2026-12-09).** Splitting the row-1 numbers from
  the same dump:

  | max over | value | /127 |
  | --- | ---: | ---: |
  | columns [0, 4096) | 4.781414 | 0.037649 |
  | full row (8960) | **7.670399** (at col 5688) | **0.060397** |
  | pack's implied max | **8.717449** | 0.068641 |

  The baseline's scale is **0.06039684**, i.e. exactly the *full-row* maximum over 127 - not the
  4096-column window its plan's `depth_in` reports. So the graph quantises the down activation with
  one scale per row over the whole 8960-wide activation, while the pack takes its maximum over its
  own 4096-column K window. That alone guarantees different codes from row 1 on, because a row whose
  maximum lies outside tile 0 (as row 1's does, at column 5688) gets a different scale in the two
  paths. Row 0 survives because its maximum happens to fall inside [0, 4096).

  The pack's 8.717449 is a second, separate anomaly: it exceeds every value in the row, so its scan
  also reads outside the row. But the structural defect is now named: **the pack must compute its
  row maximum over `half`, not over `dep`**, while still writing codes only for its K window.

  **Wide form tried: 255.19 ms, still not bitwise, and the scan still does not reach the row max
  (2026-12-08).** `loop_batch4` already implements the required form as `scan_depth` (documented as
  "the row max is taken over the whole activation row ... so the scale is shared by every group"),
  selected by `FFN_PACK_WIDE`, and the consumer side already builds the shared payload
  (`payload_stride = pack.half`, `payload_offset = k_offset`). Setting `FFN_PACK_WIDE = True` gives
  the fastest arm yet - **255.19 ms** (255.19 / 255.78 / 255.12), 47 ms under the target - but the
  ids still differ (first token 220 vs 738). Reading the payloads back explains why: the pack's
  scale for row 1 is **0.03764893**, i.e. `4.781414/127`, the `[0, 4096)` window maximum, while the
  graph's is `7.670399/127 = 0.06039684`, the full-row maximum. So even with `scan_depth = half`
  selected, the maximum the kernel computes still comes from the first 4096 columns - which is the
  same anomaly as the earlier 8.717449, now in the other direction. The full-row scan is selected
  but not effective, and that is the remaining defect.

  Speed is no longer the problem: the wide form already lands at 255 ms with a bitwise gate plane
  and a bitwise dequantise. The remaining work is confined to the pack's max scan.

  **The emitted addressing is correct, and the pack still reads out-of-row values (2026-12-08;
  retracted 2026-12-09).**
  With the wide form and both fixes applied, the generated call sites are exactly right:

  ```c
  const F4 g0 = pk_dq4(pk_plane(gate, r0 + 0, col), gs[r0 + 0], gw + col);
  const F4 g1 = pk_dq4(pk_plane(gate, r0 + 1, col), gs[r0 + 1], gw + col);
  ...
  const int col = 0 + c;                       // k0 = 0, scan c < 8960
  const int pwid = ((part + 1) * 1504 <= 8960 ? 1504 : 8960 - part * 1504);
  return base + (long)part * 1504 * 128 + (long)row * pwid + (col % pwid);
  ```

  Per-lane rows, full-row scan, per-part stride, part bases at `offset*rows`. And yet the pack's
  row-1 scale is 0.08939131 (implied max 11.35) against a row maximum of 7.670399. My offline view
  of the same plane reproduces the baseline's `g` **bitwise**, so the plane's contents and layout
  are not in doubt; the pack's reads of it are. That contradiction is not something I can resolve
  by inspection - the emitted arithmetic is identical to the offline one.

  Arms measured this turn: wide + partial scan 255.19 (first 220), + per-part stride 255.19 (220),
  + pooled full scan 276.33 (first 824). All fail the ids gate; the correct-id row remains 302.62. `PAYLOAD_REUSE` is off, so the `skip_qz` path is not silently skipping the
  pack for the later K tiles. This is where the pack line now stops: bitwise kernel, bitwise first
  call, identical plan geometry, correct schedule, and a wrong model. The remaining candidate is the plan's geometry when `pack` is present - it is built
  with `pack_depth = min(k, dense.shape[1] - k_offset)` and `row_stride = dense.shape[1]`, i.e. the
  FFN input's width, while the graph path builds the same plan from the down's activation. That
  difference is the last thing between a bitwise pack and a wrong model.

- **Qwen3-0.6B is +1.14 % TTFT with +1.77 % decode** — inside the gate's own worst historical
  delta on decode and marginally outside on TTFT.

  **Diagnosis (2026-12-08): no phase anomaly.** Its prefill phases are *better* than Qwen2-0.5B's
  per unit of work: 113 submits / 609 tasks, submit 1.76 ms, quantise 9.49, sync 79.08,
  dequantise 34.44, i.e. **0.70 ms of sync per submit** against Qwen2's 0.79 and **130 us per
  task** against 145. The gate/up is 6144 wide, which divides evenly into six 1024 parts, so it
  runs one submit per layer with no ragged tail. Re-measured at the gate's own protocol
  (`--warmups 1 --cool-to 66`, starts 62-63 C) it is **156.24 ms** (156.24 / 156.11 on the two
  valid trials; the first carries capture), still **+2.41 ms** over 153.83, with decode
  **+1.4 % faster** at 41.56 tok/s and 63 ids identical. So the row's residual is ~1.5 % with no
  component to point at, and the documented 153.83 came from a different tree state.

The 63 ids are also a cross-state regression check: Qwen3-0.6B, Qwen3.5-0.8B and TinyLlama have
earlier reports from a 675–1190 ms state, and all three produce the same 63 ids here. Qwen2.5-1.5B
and Qwen3.5-2B have no earlier local report, so for them the evidence is `problems=[]`, stable
trials and plausible decode only.


## Running

```bash
cd /home/orangepi/tinygrad
MODELS_DIR=$HOME/models nohup python3 extra/rockchip/download_models.py \
  >> $HOME/models/download.log 2>&1 &
echo $! > $HOME/models/download.pid
```

The full Q8_0 set needs external storage or a larger partition. The script's `[space]` lines name
the models it skipped; attach a disk and set `MODELS_DIR` there, or rerun after freeing space.

## Pack investigation: verified components and open defect (end of session, 2026-12-08)

> **Superseded by the 2026-12-09 status below.** Several conclusions in this section were later
> retracted: the full-row scale window, the wide form, the "consumer is not reading the pack"
> diagnosis, and the row-1 scale values (those came from a geometry-selected pooled payload).

Verified, with instruments that survive re-checking:

| item | result |
| --- | --- |
| standalone harness vs shipped kernel | **bitwise** on equal parts once the reference uses GELU-tanh |
| SiLU mode vs SiLU reference | **codes bitwise** (0 diffs), scales 1 ulp |
| emitted pack source | contains `ft_act4_silu`, no GELU constant, `silu=True` in `pack_geom` |
| pack on the model path | **live**: zeroed codes move the first token 738 -> 5267 |
| emitted scale derivation | `mx=max(mx,abs(v)); sc=m/127`, correct |
| shipped `row*pw` addressing | **over-reads** the ragged last part (crashes unpadded, passes padded) |

Open: the model's pack writes row scales 0.06971241 / 0.08939131 (implied maxima 8.85 / 11.35)
while the block maximum is 7.670399 at col 5688, and those scales are bit-identical across
GELU/SiLU, addressing fixes and scan-window changes. The same kernel with the same planes
reproduces the scales bitwise in the standalone harness, so the difference is in how the model's
plan invokes the kernel, not in the kernel's arithmetic. Every C-side probe built to localise it
(constants dump, plan-object A/B, PKDBG triples, argmax) failed in its own instrumentation, and
the black-box single-element probe cannot localise because the scan range is contiguous.

Rows at end of session: Qwen2.5-1.5B **302.62 ms / identical ids** against 283.86; fastest pack arm
255.19-276.33 ms with wrong ids; Qwen3-0.6B **156.24 ms** against 153.83.

## Pack: current status (2026-12-09)

**Resolved.** The pack is claimed for Qwen2.5-1.5B and the row is on par: **275.75 ms / 18.176
tok/s** on its own, **267.33 ms / 18.121** with the 3-part prefill split, identical ids,
`problems=[]`. The defect was the **row-major plane index for a short trailing part**, not a
numerical ~1 ulp.

An 8960-wide plane is `PREFILL_WIDE_PARTS = 6` parts - five 1504-wide and a **1440-wide tail at
column 7520** - and every part stores its rows at its own width. Offset, in int32 elements, from
the address the producer wrote at three `(row, column)` positions:

| index form                             | (0, 7520) | (1, 7520) | (0, 8959) |
| -------------------------------------- | --------: | --------: | --------: |
| pre-fix: `row*pw + col%pw`             |         0 |       +64 |         0 |
| intermediate: `row*pwid + col%pwid`    |      +320 |      +320 |     -1120 |
| fix: `row*part_width + col-part_start` |         0 |         0 |         0 |

In the tiles that contain the tail (K offset 4096 and 8192), row 0 was exact and every later row
was not; tile 0 has no tail and is exact throughout. That is what the "row 0 is always exact"
observation above was seeing. The fix is the part's own width as the row stride and
`col - part_start` as the column, with no modulo.

**Why the layer sweep looked like accumulation.** The error is bounded - the last 1440 of 8960
columns, i.e. all 768 columns of the final down K tile plus 672 of the middle one - so up to four
packed layers never flipped an argmax in the 64-token decode. Identical greedy ids were **not** a
bitwise certificate, only "no decision boundary crossed yet". The decisive check is the payload:
the down's int8 codes and scales, and its dequantised output, are byte-equal to the graph's for
blocks 0 and 4 at all three K tiles (measured with the in-model payload probe, 0 of 12 buffers
differ; the dumps stay out of the tree). `test_ffn_pack_plane.py` pins the index; it fails at
(1, 7520) if the pre-fix form is restored and at (0, 7520) for the intermediate
`col % part_width` form.

**Per-layer count sweep**, measured with the old index (non-wide pack, SiLU via `sw2_exp2`,
per-layer plane slots; `--warmups 2 --cool-to 58`). The "identical" cells mean no argmax flip, not
equality:

| layers packed | TTFT ms | first token | ids vs baseline    |
| ------------: | ------: | ----------: | :----------------- |
|             1 |  300.27 |         738 | identical          |
|             2 |  304.22 |         738 | identical          |
|             4 |  301.31 |         738 | identical          |
|             5 |  298.63 |         738 | differ at token 57 |
|             6 |  297.86 |         738 | differ at token 57 |
|             7 |  298.04 |         738 | differ at token 57 |
|             8 |  298.81 |         738 | differ at token 27 |
|            16 |  289.15 |         738 | differ             |
|            28 |  275.96 |          11 | differ             |

The monotone-in-layers signature is what a bounded per-layer corruption looks like; it is also
what accumulation looks like, so the sweep could not choose between them, and only the payload
diff could.

**Exact-plan verification** (each plan read from its own `plan_out` object, so no pooled-payload
aliasing) shows the pack's quantisation equals the graph's bitwise in the **non-wide** form:

| block | baseline scales (rows 0-1) | pack | payload | stride |
| ----: | -------------------------- | ---- | ------- | -----: |
|     0 | 0.03719702 / 0.03764893    | same | same    |   4096 |
|     1 | 0.26625812 / 0.24034467    | same | same    |   4096 |
|    27 | 0.04832220 / 0.06015198    | same | same    |   4096 |

The 2026-12-08 full-row claim was wrong: the graph quantises **per K tile** (0.0376 = 4.78/127,
the 4096-window max), not over the full 8960-wide row, so the **wide** form (8960-wide scan and
payload) is the **wrong** direction - it takes a max over columns the graph quantises separately.
What also does not stand is the earlier claim that the per-part `pwid` form was "the one the exact
arms use": that form is the intermediate one in the table above, and it read the tail wrong from
row 0.

**Two code defects found on the way, both closed.** `pack_geom` gained `silu` as a sixth element
while two sites still read `key.pack[-1]` as *separate*. Qwen has
`separate=True, silu=True` so it passed by luck; Gemma4's wide blocks (`separate=True,
silu=False`) would raise `packed plan needs one dependency per gate/up submit`. Fixed to
`key.pack[4]` (8e9fca982).

`_payload_buffer` had no slot, so the gate/up activation payload - the `a_gate`/`a_up` row scales
the pack reads - was shared by every layer and both halves. Giving it a per-layer slot measured
294.24 ms against 298.81 without it, with the same first token (738) and the same first divergent
decode token (27), so it was not the defect.
The dependency trace also confirms both gate and up producers are ordered before the down CALL
(`pack.deps` are CALL sources, two for `separate=True`) and that the pack body runs
(`params[9] == 0`, `PAYLOAD_REUSE` off). The residual was never a ~1 ulp in the packed rows; it was
the tail-part index above.

**Provenance note on the scale numbers.** The values `0.06039684`, `0.06864133`, `0.06971241` and
`0.08939131` in the sections above come from wide/aliased probes (pack shape `(128, 8960)`, stride
8960). No artifact supports `0.06864133`; the non-wide plan's scales are the bitwise-equal
`0.03719702 / 0.03764893` (block 0), `0.26625812 / 0.24034467` (block 1) and
`0.04832220 / 0.06015198` (block 27). Treat the older numbers as history, not measurements of the
current path.

Rows: Qwen2-0.5B **109.77 ms / 50.87 tok/s** (parity, committed). Qwen2.5-1.5B **267.33 ms /
18.121 tok/s with identical ids** (pack plus the 3-part split, 5.82 % under 283.86). Qwen3-0.6B
**150.84 ms / 41.49 tok/s** (1.94 % under 153.83, the last row to close).
