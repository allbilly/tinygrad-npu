# Can the three remaining cells be reproduced? Pin audit

Each published cell is a claim about a source epoch. The reference records that epoch as `source_before` (311-321
files, per-file sha256). Auditing it answers "could a fresh run reproduce this" before any board time is spent.
Recovery search: every changed path is looked up in **its own** repo (`~/tinygrad` or `~/oNPU`), across all refs, and
compared byte-exactly (binary hashing - `text=True` normalises newlines and can corrupt this check).

| row | published cell | report | pins | changed | unrecoverable | what is missing |
| --- | --- | --- | --: | --: | --: | --- |
| qwen3-06b | 40.48 tok/s, TTFT 184.83 | `qwen-current-api-20261102-v1/results/qwen3.json` | 321 | 29 | **21** | `onpu/worker.py`, `onpu/rockchip_options.py`, `onpu/library.py`, `onpu/preparation.py`, `onpu/mla.py`, `onpu/templates.py` |
| tinyllama | 27.04 tok/s, TTFT 235.18 | `tinyllama-generic-api-v2/results/tiny-api.json` | 311 | 32 | **17** | `rockchip_decode.py`, `rockchip_replay.py`, `rockchip_shared_pool.py`, `rockchip_embedding.py`, `model.py` |
| gemma4-e2b | 479.08 ms TTFT, 11.37 tok/s | summary artifact only - **no report, no pins** | - | - | - | nothing to audit |

## qwen3-06b: REPRODUCED - the pin audit was the wrong predictor

`results/ref-qwen3-06b/api-repro/report.json`, current engine, the cell's own checkpoint and prompt:

| quantity | published | reproduced | ours (Q8_0) |
| --- | --: | --: | --: |
| decode tok/s | 40.48 | **40.6993** | 39.90 |
| `npu_submissions` | 7700 | **7700** | 113/token |
| TTFT ms | 184.83 | 134.72 | 173.0 |
| step ms | - | **24.187** | 25.06 |
| temp | - | 73.0 - 77.6 | 71-72 |

The submit count is identical, so this is a reproduction in the same sense as qwen2-05b. My earlier "not reproducible"
call for this row was wrong, and the lesson is that 21 unrecoverable *worker* pins did not prevent the engine from
reproducing - the audit predicts *exact* reproduction, not reproduction at all (`M455`).

**It is not like-for-like with our row, though.** The cell runs `Qwen3-0.6B-matched-f16.gguf` (752M params, 1.51 GB
f16, `quantization: F16`, `embedding: false`); our 39.90 is `Qwen3-0.6B-Q8_0.gguf`. And the step does not reconcile
with the file: 1.51 GB per token at the measured 31.3 GB/s ceiling is 48 ms, so a 24.19 ms step means the reference is
**not** streaming f16 weights per token (an on-load int8 conversion gives ~0.59 GB -> 18.9 ms, which does fit). Until
that is settled, the honest comparison is step-to-step (24.19 vs 25.06) and not tok/s-to-tok/s across two formats.

## qwen3-06b: what the pin audit found (retained because it explains exact-reproduction risk)

The unrecoverable half is the **reference's own worker**, including `onpu/rockchip_options.py` - the per-checksum
recipe registry that this project's method treats as *the* reference configuration, and `onpu/worker.py`, which names
the kernels and applies the placement. The published 40.48 came from a worker that no longer exists in any form, so a
fresh run measures a different engine. The same checkpoint caveat applies on top: the cell is the **f16
matched-roofline export**, while our table's 39.90 is measured on `Qwen3-0.6B-Q8_0.gguf`.

Measured on the current tree: cell 39.90 vs 40.48 = 0.36 ms/token, host 4.06 ms of which attention is 1.431 ms
(`results/qwen3-06b-decomp/DECOMPOSITION.md`).

## tinyllama: not reproducible, measured

A fresh API run on the current tree reads **25.54 tok/s** (TTFT 194.84, `npu_submissions` 7190) at 74.8-81.3 °C - the
same window in which qwen2-05b reproduced exactly (75.8-78.5 °C, 48.863 against 48.78). The reference is 8% *faster*
than its publication on prefill and 5.6% *slower* on decode. Our 26.40 is 2.4% behind the published cell and **3.4%
ahead of the reference as it exists today**.

## gemma4-e2b: the cell is the low end of a 23% range

`docs/benchmark-gemma4-api-current-20261105.json` is a summary, not a report, so there is no pin set to audit. What it
does record is the reference's own spread over its measured requests:

| quantity | reference measured range | cell (used by our table) | ours |
| --- | --- | --: | --: |
| TTFT ms | **469.87 - 579.90** | 479.08 | 539.5 |
| decode tok/s | 11.277 - 11.454 | 11.37 | 11.35 |

The 479.08 cell is essentially the **minimum** of a 110 ms range, and our 539.5 sits **inside** that range. So the
"+12.6% prefill" in `pinned_table.py` is not a 12.6% deficit against a tight reference measurement - it is a
comparison against the best single trial of a distribution whose width (23%) is nearly twice the gap. Treating that
as a row that "loses a published cell" overstates what the reference actually demonstrated.

## What this changes

| row | table says | audit says |
| --- | --- | --- |
| qwen3-06b | behind 40.48 by 1.4% | target is from a worker epoch that is 21/29 unrecoverable; unreachable as stated |
| tinyllama | behind 27.04 by 2.4% | unreachable (17/32 decode files gone); we are 3.4% ahead of today's reference |
| gemma4-e2b | behind 479.1 by 12.6% | the cell is the minimum of a 469.9-579.9 range; we are inside it |

None of the three published cells is a like-for-like target for the tree that exists today. The remaining honest
targets are: qwen3-06b's reproduced-engine number (not yet measured), tinyllama's 25.54, and gemma4's range.
