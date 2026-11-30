# tinyllama decode: reproduction status and per-kernel decomposition

## The cell, and whether it reproduces

Published cell: **235.18 ms TTFT / 27.04 tok/s decode**. Ours: 26.40 tok/s (step 37.879 ms), certified in
`results/cert-mrowsoff-tinyllama`, trials `[26.404, 26.270, 26.407]`.

The reference does **not** reach it on this board. `results/ref-tinyllama/report-3warm.json` is a reference run on
the same backend with pinned clocks recorded (`DDR 2112000000`, `npu 1000000000`, `cpu6 2256000`) and reads
**median_decode_tps 24.998**, with first token 310 ms. That is 7.5% below the published 27.04.

That artifact is the CLI/bench route, and for qwen2-05b the CLI route was the wrong one: it read 22.65 against a
cell of 48.78 that the **API** route reproduced at 48.863 with the submit count exact. So this is not yet evidence
that the cell is unreachable — it is evidence that the route matters. `results/ref-tinyllama/api-repro/repro_api.py`
is the API-route reproduction (same protocol as qwen2's: 3 warm-ups + 10 measured, 128 in / 64 out, temp 0, port
8093, fixture `tinyllama-generic-api-v1/tiny-128.json`, sha `a4c9bb1d`). Its result decides the cell.

Note the asymmetry already measured: our 26.40 is **5.6% ahead of the reference's own 25.0** on this board, and 2.4%
behind the published 27.04. If the API route also lands near 25, then tinyllama's published cell is a publication
artifact and the honest target is the reproduced reference, not 27.04.

## Our per-kernel decomposition

`probe_decode_sites.py`, 32 steps, 22 layers, `device submit 34.84 ms`, `fused calls 89.0/step`.

| site | ms/step | calls | µs/call |
| --- | --: | --: | --: |
| `rockchip_linear_1_11264_2048` (gate+up) | 16.509 | 22 | 750.4 |
| `rockchip_linear_1_2048_4096` (down) | 9.038 | 22 | 410.8 |
| `rockchip_linear_1_2560_2048` (qkv fused: 2048 q + 256 k + 256 v) | 4.177 | 22 | 189.9 |
| `rockchip_linear_1_2048_2048` (o) | 3.469 | 22 | 157.7 |
| `rockchip_linear_1_32000_2048` (lm_head) | 2.453 | 1 | 2453 |
| **`rockchip_attn_1_512`** | **1.487** | 22 | **67.6** |
| `rockchip_swiglu_1_5632` | 0.224 | 22 | 10.2 |
| `E_512_4` + `r_512_4` + `E_32_32_2` + `E_4_32_2_2` + `E` | 0.324 | 157 | — |
| `rockchip_logits_argmax_2_32000` | 0.059 | 1 | 59 |
| embed | 0.002 | 1 | — |
| **total sites** | **37.743** | 89 submits | **34.84** |

Host = `37.743 − 34.84` = **2.90 ms**. Steps are 37.88 ms, so 0.14 ms is outside the segments (qwen2-05b's
comparable residual is ~0.09, qwen3-06b's 0.87 — tinyllama is the cleanest of the three).

| class | ms | share of host |
| --- | --: | --: |
| attention | 1.487 | 51% |
| in-call host (quant 0.25 + dequant 0.34 + syncs 0.18) | 0.775 | 27% |
| elementwise (5 sites, 157 calls) | 0.324 | 11% |
| swiglu (pooled, 10.2 us/call) | 0.224 | 8% |
| argmax | 0.059 | 2% |

## The lever

Gap to 27.04 is **0.90 ms/token** (`1/26.40 = 37.879`, `1/27.04 = 36.982`), and attention is **1.487 ms at
67.6 µs/call** — the highest per-call attention on the board, and 1.65× the whole gap.

tinyllama is 32 heads / 4 KV heads, so under the 4-way pool split (`H*g/4` = 0, 8, 16, 24) each call gets **eight
query heads over one KV head**: `nh == 8`. That is the branch `attn_headgroup` does **not** hoist — it has special
cases for `nh == 2`, `nh == 4` and (new) `nh == 3`, and `nh == 8` falls through to the generic per-head loop, which
re-widens the same K row once per query head. This is the same defect class that paid 0.088 ms on qwen2.

`RK_F16D` changes the arithmetic there (fp16 H8 QK, numerics-changing, needs a `ppl_gate`), so the
numerics-preserving candidate is an `nh == 8` hoist in fp32: one K widen per key feeding eight accumulators, bitwise
by the same argument as `nh == 2` / `nh == 4` (each head keeps its own ascending-d F4 sum).

Prerequisite, not yet done: an in-model ablation (`run_host_arm.py noattnd`, bracketed base → noattnd → base) to
confirm 1.487 transfers, since qwen3-06b's site value (1.431) understated its ablated cost (1.56-1.95).
