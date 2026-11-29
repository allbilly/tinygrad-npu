# Reference (oNPU) decode profile for qwen2-05b — the per-kernel half

Runner `~/tg-retime-pack-fix/extra/rockchip/benchmark_inference.py`, `ONPU_REPLAY_PROFILE=1`,
`--scalar-decode-loop --native-replay --device CPU`, checkpoint `Qwen2-0.5B-Instruct-Q8_0.gguf`
(`a07bd33b`), and the 35 flags from `retime-20261114/qwen2-0.5b/run_manifest.json`.
Protocol 3 warm-ups / 5 measured, 64 decode tokens.

`complete: True`  ·  `median_decode_tps: 22.63457094761959`  ·  `median_first_token_ms: 880.1493979990482`

| kernel | ms | share | calls | us/call |
| --- | --: | --: | --: | --: |
| `CPU:r_14_28start_pos2B129_16_4` | 7432.4 | 34.0% | 12024 | 618.1 |
| `ROCKCHIP:rockchip_int8_1_4096_1024` | 6340.2 | 29.0% | 42585 | 148.9 |
| `ROCKCHIP:rockchip_int8_1_896_768` | 2172.0 | 9.9% | 12024 | 180.6 |
| `CPU:r_14_16_4_28start_pos2B129` | 1301.5 | 5.9% | 12024 | 108.2 |
| `ROCKCHIP:rockchip_int8_1_896_1024` | 1165.8 | 5.3% | 24048 | 48.5 |
| `CPU:E_1216_4` | 742.9 | 3.4% | 24048 | 30.9 |
| `CPU:E_37984_4` | 551.1 | 2.5% | 501 | 1099.9 |
| `ROCKCHIP:rockchip_int8_1_128_1024` | 537.9 | 2.5% | 24048 | 22.4 |
| `ROCKCHIP:rockchip_int8_1_768_1024` | 516.2 | 2.4% | 24048 | 21.5 |
| `CPU:rockchip_quantize` | 178.9 | 0.8% | 96693 | 1.9 |
| `CPU:rockchip_dequantize` | 171.4 | 0.8% | 139278 | 1.2 |
| `CPU:r_14_28start_pos2B129` | 165.1 | 0.8% | 24048 | 6.9 |
| `COPY:ROCKCHIP->CPU` | 141.2 | 0.6% | 139278 | 1.0 |
| `CPU:E_14_28start_pos2B129` | 119.5 | 0.5% | 12024 | 9.9 |

total profiled: **21877.4 ms**

The decode rate here (22.63 tok/s) is far below the published 48.78 because profiling adds a
counter write per call over 42,585 calls; **shares are the result, not the absolute rate** -
the same rule that applies to our own site tables.

## What this establishes for the comparison

The reference's decode is dominated by the same two things our tree sees: a **CPU reduction**
(`r_14_28start_pos…`, i.e. attention over the KV window) and **INT8 NPU Linears** at the same
geometries we run (`4096x1024`, `896x768`). So the kernel *families* match; the difference is in
how many calls each makes and what surrounds them - which is exactly where the reference's
`DecodeLoop` (64 tokens in one C frame) acts and our per-token Python round-trip does not.
