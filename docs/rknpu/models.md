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

## Running

```bash
cd /home/orangepi/tinygrad
MODELS_DIR=$HOME/models nohup python3 extra/rockchip/download_models.py \
  >> $HOME/models/download.log 2>&1 &
echo $! > $HOME/models/download.pid
```

The full Q8_0 set needs external storage or a larger partition. The script's `[space]` lines name
the models it skipped; attach a disk and set `MODELS_DIR` there, or rerun after freeing space.
