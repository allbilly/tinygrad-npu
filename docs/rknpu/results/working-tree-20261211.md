# Working tree 2026-12-11 — chained submits + fused QKV/FFN (Qwen2.5 1.5B)

> Superseded by `neon-symmetric-20261211.md`: the later neon pass reads 699.99 prefill / 18.38
> decode on Qwen2.5-1.5B, against 596.68 / 18.60 here. This file records the earlier
> chained-submit bundle.

Status: one-row check of the uncommitted working tree on top of `5d46b130f`. This is not a gate:
one model, one process, three trials. It exists to answer whether the in-flight bundle is faster
than the clean-head `cmac40` row, not to certify a branch.

## Artifact

- head `5d46b130f4`, tracked diff `67534b5e1c72` (7 files, +1009 / -150), `complete` true,
  `problems` empty. Committed as `5e4114d90` (llvmir) + `9431d3fbe` (rockchip); those two commits
  also carry the self-test path fix and three lint-only line splits, no kernel change.
- Bundle: chained multi-K-tile NPU plan (`npu_linear.py`), fused FFN pack with norm/bias
  (`ffn_pack_native.py`), fused QKV+RoPE+KV cache store (`kv_rope_native.py`, `KV_ROPE_FUSED=True`),
  `attn.c`, `llvmir.py`. The bundle was written by the 2026-12-11 antigravity session (31 edits,
  18:30–21:03Z); its provenance is audited in `~/rkllama/docs/antigravity-transcript-audit.md`.
- Command:

  ```
  DEV=CPU .venv/bin/python -u extra/rockchip/bench_replay_c.py \
    --ckpt ~/.cache/tinygrad/downloads/qwen25-15b/qwen2.5-1.5b-instruct-q8_0.gguf \
    --name now-qwen25-15b --out docs/rknpu/results/now-qwen25-15b --npu \
    --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3 --cool-to 66
  ```

- Pins: NPU 1 GHz, DDR 2112 MHz, CPU6 2256000 performance; clock drift 0 on all three trials.
- Temperature: trials started 61.0 / 60.1 / 60.1 C and ended 67.5 / 66.5 / 66.5 C.

## Result

| metric        | trials                              |  median | cmac40 (clean head) | delta  |
| ------------- | ----------------------------------- | ------: | ------------------: | -----: |
| TTFT          | 214.05 / 214.52 / 214.61 ms         | 214.52  |            286.42   | -25.1% |
| prefill proxy | 128000 / TTFT                       | 596.68  |            446.90   | +33.5% |
| decode        | 18.607 / 18.448 / 18.598 tok/s      | 18.5977 |             18.1134 | +2.67% |

`generated_ids` and the first token id (`738, 738, 738`) are identical to `cmac40`: the bundle
changed timing, not output.

Against the older Dec 4 `regress-qwen25-15b` row (296.06 ms TTFT, 432.30 proxy, 17.63 decode),
this is -27.5% TTFT, +38.0% prefill proxy, +5.5% decode.

## Where the time went

- Prefill submits 196 -> 113, tasks 768 -> 849. NPU prefill time is flat (150.0 -> 150.8 ms), so the
  71.9 ms TTFT cut is host/submit overhead removed by the chained plan, not faster arithmetic.
- Decode submits/token 169 -> 113, NPU 51.4-51.7 -> 50.6-51.0 ms/token, total 55.2 -> 53.8 ms/token.
  Removing 56 submits/token buys only ~1.4 ms/token because decode stays NPU-bound.
- `cmac40` trial starts were 62.8 C against 60.1-61.0 C here. About 2 C of the decode delta may be
  thermal; the prefill delta is submit count, not temperature.

## Cross-engine comparison

The llama.cpp table, the 2D-only history and the raw logs live in
`~/rkllama/docs/benchmark-qwen25-15b-20261211.md`. This doc keeps only the tinygrad row and its
provenance.
