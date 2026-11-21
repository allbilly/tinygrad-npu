# Reproduce 153.451 ms/token — Qwen3.5-4B reference, 7-step protocol

This is the recipe behind the objective's 153.20. It is the **`ref-profile` configuration**, not the
retime (64-token) one. The distinction matters: the same reference code measures ~153 at 7 steps and
~157 at 64 tokens.

## The command

```bash
cd /home/orangepi/pr/tinygrad
mkdir -p docs/rknpu/results/ref-profile-repro
cp docs/rknpu/results/ref-profile/run.sh docs/rknpu/results/ref-profile-repro/run.sh
bash docs/rknpu/results/ref-profile-repro/run.sh 5
```

`run.sh` (copied from the artifact's own directory) sets the full reference environment — 3 NPU
domains (`ONPU_NPU_DOMAINS=3`, 3 GiB each), the GDN pools, the INT8/decoded flags, `PYTHONDONTWRITEBYTECODE=1`
— `cd`s into the archive tree `/home/orangepi/tg-qwen35-pack-signature-fix` (read-only; needed only
because `python -m` puts the cwd ahead of `PYTHONPATH`), and executes:

```bash
taskset -c 4-7 /home/orangepi/tinygrad/.venv/bin/python -u -m extra.rockchip.benchmark_inference \
  --checkpoint /home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf \
  --input /home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/w8a8-sweep-v1/inputs/qwen35-4b.txt \
  --device CPU --precision int8 --prefill on --decode on \
  --context 512 --tokens 8 --warmups 2 --runs 5 --chunk-size 128 --tile-columns 24384 \
  --fuse-projections --cpu-attention --native-replay --fused-ffn --split-down --fused-qkv \
  --cpu-norm --cpu-fast-softmax --cache-cleaning --wake-helper --cpu-pool --cpu-prefill-pool \
  --share-projection-weights --cpu-recurrent-scan --fused-swiglu-ffn --fused-swiglu-decode \
  --fused-qkv-without-norm --fused-recurrent-projections --cpu-q8-embedding --scalar-decode-loop \
  --trim-preparation-cache --file-backed-cpu-weights --defer-weight-realization \
  --report "$OUT/report.json"
```

The flag list is not retyped here — it lives in `run.sh`, copied verbatim from
`ref-warmed-4b/receipt.json`; five flags were once dropped by hand (M22).

## Expected result

Measured 2026-11-21 (`ref-profile-repro/report.json`, `run.log`):

| quantity | value |
| --- | --: |
| median decode | **6.516734996437895 tok/s = 153.451 ms/token** |
| measured trials | 6.5056 / 6.5410 / 6.4680 / 6.5401 / 6.5167 tok/s |
| decode submits | **1,421 = 203 x 7** |
| TTFT | ~1,196 ms |
| clocks | NPU 1 GHz, DDR 2112, CPU `performance` |

## What is NOT a reproduction

| harness | protocol | result | why it is different |
| --- | --- | --- | --- |
| `candidate_timing_child.py --tokens 7` | retime child, 6 steps | 6.0152 (166.2) | different wrapper, step count and gates |
| retime child, `--tokens 64` | 1+3, 63 steps | 6.3555 artifact / 5.9992 live hot | the 64-token protocol, not the 7-step one |
| standalone `RockchipMatmul` probe | one buffer set, one domain | 409.6 us on 4096 | not in-model (M137) |

## Per-shape device times from the same run (in-model)

| shape | us/call | calls/token |
| --- | --: | --: |
| `18432x2560` | 1,521.0 | 32 |
| `12352x2560` | 1,023.0 | 24 |
| `2560x4096` | **346.0** (domain 0) / **365.6** (domain 1) | 65 / 31 |
| `24384x2560` | 1,963.8 | 10 |
| `10240x2560` | 846.8 | 8 |
| `2560x1024` | 99.9 | 32 |

The `2560x4096` row is real in-model. The isolated probe that read 409.6 us does not represent it.
