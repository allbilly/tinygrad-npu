# RK3588 NPU work — docs index

This directory holds the results and reference tables for the RK3588 work on
this checkout. Code lives in `extra/rockchip/`; this is the written record.

## What is here

| file                                  | contents                                                               |
| ------------------------------------- | ---------------------------------------------------------------------- |
| `models.md`                           | six local rows, provisioning notes, packed-FFN root cause              |
| `mainline-rocket.md`                  | rocket transport port, crash root cause, kernel patches, reference map |
| `npu-gemm-baseline.md`                | historical 12-model NPU-GEMM baseline and RKLLM comparison             |
| `model-support.md`                    | 21-model selection with the 2026-11-17 upstream PASS/FAIL              |
| `results/style-cleanup.md`            | clean2 12-row gate and `.so` removal record (baseline branch)          |
| `results/clean-branch.md`             | clean2 branch setup and historical banners                             |
| `results/parity-2026-12-08-cmac25.md` | cmac25 parity record and run log                                       |
| `results/pool-nativo.md`              | pool conversion and its gates                                          |
| `ref-clean2/port-provenance.md`       | reference-tree provenance for the nine ports                           |
| `ref-clean2/wmma-lowering.md`         | INT8 WMMA lowering and the 12-model gate                               |
| `results/`                            | raw `report.json` per arm and sweep logs (reports are gitignored)      |

## Current parity rows

All six local models clear the `final3` gate on mainline `rocket` at 600 MHz with identical greedy
ids and `problems=[]`: Qwen2-0.5B **109.77 ms / 50.8704 tok/s** (`run57`), Qwen2.5-1.5B **267.33 /
18.121**, Qwen3-0.6B **150.84 / 41.491**, Qwen3.5-0.8B **328.18 / 32.176**, Qwen3.5-2B **429.41 /
14.720**, TinyLlama **182.41 / 27.095**. Table, deltas and the packed-FFN root cause:
[`models.md`](models.md). Qwen2-0.5B's record and the host-governor lever:
[`mainline-rocket.md`](mainline-rocket.md); reports in `results/qwen-local6/<slug>/`.

## Baseline definition

The baseline is **the CPU host with every `nn.Linear` offloaded to the NPU
GEMM**. Everything else — attention, norms, softmax, rope, embedding lookup,
sampling, KV cache — stays on the CPU.

`DEV=ROCKCHIP` is the NPU device itself, and `DEV=CPU` without `--npu` is a
reference only. Neither is the baseline.

`DEV=CPU` is required: the default device on this board is `CL`, and the model
does not load there (see `npu-gemm-baseline.md`, "Why `DEV=CPU`").

## Reproducing

```bash
cd extra/rockchip

# device health, must print max_abs_err=0.0000 rel=0.00000
../../.venv/bin/python smoke_matmul.py

# one model, gate protocol
DEV=CPU ../../.venv/bin/python bench_replay_c.py \
  --ckpt <checkpoint.gguf> --name "<name>" --out <dir> --npu \
  --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3 --cool-to 66

# current twelve-row gate
CK=<downloads-root> T_START=60 COOL_TO=66 MIN_FREE_MB=9216 PREFIX=final extra/rockchip/pinned_12_regress.sh
```

`sweep_npu.py` is the historical baseline driver and keeps its own older paths. Use the
gate script for the current comparison.

The NPU is single-owner: it takes `/tmp/rk3588_npu_submit.lock` and opens `/dev/accel/accel0`
(the mainline rocket driver). The vendor `/dev/dri/card1` path is abandoned. Run one process at a
time. The transport is described in [`mainline-rocket.md`](mainline-rocket.md).

## Model files

The gate uses the tinygrad download cache, with one model per slug:

`<downloads-root>/<slug>/<file>.gguf`

That matches `examples/llama3.py`, which calls
`fetch(url, filename, subdir="<model>")`. Our fetch call uses `subdir=slug`, so a
missing model is downloaded into the same place and verified by its SHA-256.

Every `report.json` records `checkpoint_sha256`; compare it before moving a file.

| slug           | file under `<downloads-root>/<slug>/`                 |
|----------------|--------------------------------------------------------|
| deepseekocr-3b | `DeepSeek-OCR-Q8_0.gguf`                               |
| gemma2-2b      | `gemma-2-2b-it-Q8_0.gguf`                              |
| gemma4-e2b     | `google_gemma-4-E2B-it-Q8_0.gguf`                      |
| phi3-38b       | `Phi-3-mini-4k-instruct-Q8_0.gguf`                     |
| qwen2-05b      | `qwen2-0_5b-instruct-q8_0.gguf`                        |
| qwen25-15b     | `qwen2.5-1.5b-instruct-q8_0.gguf`                      |
| qwen3-06b      | `Qwen3-0.6B-Q8_0.gguf`                                 |
| qwen3-vl-2b    | `Qwen3VL-2B-Instruct-Q8_0.gguf`                        |
| qwen35-08b     | `Qwen3.5-0.8B-Q8_0.gguf`                               |
| qwen35-2b      | `Qwen3.5-2B-Q8_0.gguf`                                 |
| qwen35-4b      | `Qwen3.5-4B-Q8_0.gguf`                                 |
| tinyllama      | `tinyllama-1.1b-chat-v1.0.Q8_0.gguf`                   |

The gate script takes `CK=<downloads-root>`. `sweep_npu.py` is the historical baseline
driver and takes `MODEL_ROOT`, the directory containing the old `checkpoints/` tree; the
old per-model paths are symlinks to the cache files.

The legacy root-level Qwen2.5 and TinyLlama copies are hardlinks to the cache files
(SHA-256 `d7efb072...` and `a4c9bb1d...`), so they share one inode. The root-level
`Qwen2-0.5B-Instruct-Q8_0.gguf` is a different file (`a07bd33b...`, against
`834f4115...`), so it is not a duplicate.

Do not hand-place GGUFs in the HuggingFace hub cache; that tree is managed by
`huggingface_hub` and can be pruned. Use the tinygrad `fetch` cache above for these
models.

## Timing protocol

128-token prompt, 63 greedy decode tokens (64 for DeepSeekOCR), 3 measured passes after
`--warmups 3` for the gate; the parity row used 6. Every trial is reported alongside the median.
Prefill is the proxy
`128000 / median_ttft_ms`, matching the definition used in the oNPU reference
`benchmark.md`, so the prefill column is comparable *in definition*.

The RKLLM columns are a different basis — whole-model INT8 at maximum clocks,
against FP16 linears-only here at unrecorded clocks — so a gap is not an
overhead-only measurement. 3 of the 11 historical baseline rows also fell back to a
synthetic prompt because the tokenizer failed; they are flagged in
`npu-gemm-baseline.md`.

Cold-start revalidation (52–55 °C) is a separate pass applied only to rows being
published as final. For the other rows **it has not been run**: their measured
trials started at 59.2–65.6 °C, so none are strict 52–55 °C cold-start
revalidations. Qwen2-0.5B and Qwen2.5-1.5B are the exceptions — their measured trials started at
54.5 °C (the parity row and the pack arms). All reports record clocks and temperature; see
`results/style-cleanup.md`.
