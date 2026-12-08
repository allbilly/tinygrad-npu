# 12-model Q8_0 checkpoint set

The reference `final3` gate covers these twelve models with Q8_0 GGUF checkpoints under
`~/vlm-bench/baseline-20261021/checkpoints/<model>/` on the reference board. That directory is
not present here; this board's 29 GiB eMMC cannot hold the full ~25 GiB set, so only six are
local. Do not substitute a smaller quant: the published cells and checkpoint hashes are Q8_0.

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

## What is local (2026-12-08)

Six of the twelve are on the eMMC: Qwen2-0.5B (531 MB), Qwen3-0.6B (639 MB), Qwen3.5-0.8B
(812 MB), TinyLlama (1.17 GB), Qwen2.5-1.5B (1.89 GB), Qwen3.5-2B (2.01 GB). The other six
(Qwen3-VL, Gemma2, Gemma4, Phi3, Qwen3.5-4B, DeepSeekOCR) need external storage; set
`MODELS_DIR` there and rerun the downloader.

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
  **267.33 ms with identical ids**, 5.82 % under 283.86. The condensed diagnosis below is what
  priced the levers and showed the gap was not the NPU clock.

  **Diagnosis (2026-12-08), condensed.** The unpacked row was 302.62 ms. The NPU clock was not the
  cause (1 GHz: 302.36). Over 197 submits / 945 tasks the prefill split was submit 2.81 / quantise
  34.85 / sync 199.49 / dequantise 56.07 ms, and the sync is the blocking completion wait, so
  merging submits could not reach the gap. Nine column parts (333.92 ms), a larger K tile (refused
  by the recipe), and attention (proportional) were rejected. The lever that worked was removing
  the fp32 SwiGLU (39.1 ms) and the down quantise: the pack measured 275.75 ms, and the 3-part
  prefill split took it to 267.33. The full chronology, including the retracted hypotheses, is in
  `results/pack-investigation-2026-12-08.md`.

## Running

```bash
cd /home/orangepi/tinygrad
MODELS_DIR=$HOME/models nohup python3 extra/rockchip/download_models.py \
  >> $HOME/models/download.log 2>&1 &
echo $! > $HOME/models/download.pid
```

The full Q8_0 set needs external storage or a larger partition. The script's `[space]` lines name
the models it skipped; attach a disk and set `MODELS_DIR` there, or rerun after freeing space.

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
observation in the 2026-12-08 archive was seeing. The fix is the part's own width as the row
stride and `col - part_start` as the column, with no modulo.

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
