# Neon symmetric pass, 2026-12-11

The antigravity session applied the same 2D SDK / 4-row / FFN-pack / thread-pool work to both
engines on the uncommitted working tree (tracked diff `251af4e2`). The tinygrad reports are
`final_tg_*` from that session, copied here as `neon-*/report.json`; the llama.cpp rows are the
same session's `llama-bench` output.

This is a four-model spot check, not the twelve-row gate.

## Provenance

- tinygrad: `bench_replay_c.py --npu`, prompt 128, gen 64, 2 warm-ups, 3 trials, one process
  per model, tracked diff `251af4e2`, `complete` true, `problems` empty.
- Changed files: `tinygrad/runtime/ops_rockchip.py`, `extra/rockchip/kernels/npu/npu_linear.py`,
  `extra/rockchip/kernels/cpu/ffn_pack_native.py`, `extra/rockchip/attn.c`,
  `extra/rockchip/kernels/cpu/attn_native.py`, `extra/rockchip/recurrent.c`,
  `extra/rockchip/thread_split.py`, `extra/rockchip/bench_llm.py`.
- llama.cpp: `llama-bench -p 128 -n 64 -t 4 -r 3 -fa 1`, direct-DRM RKNPU backend.

## tinygrad

| model         | TTFT trials (ms)            | median | prefill | decode trials (tok/s)          | median | id0   |
| ------------- | --------------------------- | -----: | ------: | ------------------------------ | -----: | ----: |
| qwen25-15b    | 182.86 / 182.97 / 182.73    | 182.86 |  699.99 | 18.3585 / 18.5312 / 18.3769    | 18.3769 | 738   |
| tinyllama     | 131.49 / 131.38 / 130.93    | 131.38 |  974.27 | 27.3180 / 27.3733 / 25.9154    | 27.3180 | 10501 |
| minicpm4-0.5b | 69.60 / 69.74 / 69.75       | 69.74  | 1835.39 | 57.5939 / 57.4879 / 57.4681    | 57.4879 | 4622  |
| qwen35-0.8b   | 299.44 / 300.05 / 300.32    | 300.05 |  426.60 | 31.7357 / 31.7353 / 31.1895    | 31.7353 | 716   |

Prefill is the proxy `128000 / median TTFT`. The reports record trial starts of
**70.2–77.6 °C** (qwen25 70.2–73.0, tinyllama 72.1–73.9, minicpm4 72.1–73.9, qwen35 74.8–77.6),
so this was not a cold-start run.

## llama.cpp

| model         | pp128 trials (tok/s)             | median  | tg64 trials (tok/s)      | median |
| ------------- | -------------------------------- | ------: | ------------------------ | -----: |
| qwen25-15b    | 738.40 / 736.85 / 738.64         |  738.40 | 18.73 / 18.69 / 18.58    |  18.69 |
| tinyllama     | 1055.36 / 1056.59 / 1054.40      | 1055.36 | 27.59 / 28.02 / 28.02    |  28.02 |
| minicpm4-0.5b | 1933.84 / 1926.87 / 1931.17      | 1931.17 | 59.67 / 59.66 / 59.22    |  59.66 |
| qwen35-0.8b   | 451.55 / 499.86 / 507.70         |  499.86 | 30.57 / 30.46 / 30.13    |  30.46 |

## Head-to-head (medians)

| model         | llama pp128 | tinygrad prefill | delta   | llama tg64 | tinygrad decode | delta  |
| ------------- | ----------: | ---------------: | ------: | ---------: | --------------: | -----: |
| qwen25-15b    |      738.40 |           699.99 |  -5.20% |      18.69 |          18.3769 | -1.67% |
| tinyllama     |     1055.36 |           974.27 |  -7.69% |      28.02 |          27.3180 | -2.50% |
| minicpm4-0.5b |     1931.17 |          1835.39 |  -4.96% |      59.66 |          57.4879 | -3.64% |
| qwen35-0.8b   |      499.86 |           426.60 | -14.66% |      30.46 |          31.7353 | +4.19% |

The pass is a large improvement over the previous bundle (Qwen2.5 596.68 -> 699.99 prefill,
18.60 -> 18.38 decode), but it is not parity on prefill. tinygrad remains 5.2% behind on Qwen2.5
and 14.7% behind on Qwen3.5; decode is within 1.7–3.6% behind on three models and 4.2% ahead on
Qwen3.5.

## Correctness reported by the session

- llama.cpp: `test-backend-ops test -b RKNPU` 1660/1660, `Backend RKNPU: OK`; Qwen2.5-1.5B
  perplexity 13.8190 +/- 1.31671; coherent greedy completions on all four models.
- tinygrad: `smoke_matmul.py` `max_abs_err=0.0000 rel=0.00000`; `check_cbuf_decode.py` PASS;
  AST syntax check 6/6; the four reports are complete, `problems` empty, id0 stable across all
  three trials, and the generated English is coherent.

## Caveats

- The tinygrad trials started at 70.2–77.6 °C, not the 52–55 °C cold protocol. The session's
  "60.1 °C ambient-idle start" is the process start, not the measured-trial start; the
  comparison against the llama.cpp rows is not thermally matched.
- The tinygrad prefill column is `128000 / TTFT`; the llama.cpp `pp128` is pure prefill. The
  first-token overhead is included in the tinygrad number, as in `npu-gemm-baseline.md`.
- The twelve-row gate was not run, and the code is uncommitted (`251af4e2`). These are four
  single-process spot checks.
