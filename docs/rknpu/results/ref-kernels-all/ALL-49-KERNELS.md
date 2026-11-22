# All 49 reference Qwen3.5-4B prefill kernels, and our equivalent

Reference: `docs/rknpu/results/ref-phase2/report.json`, `native_execution.prefill.profile`.
Authenticated by REA `import-reference-source` over the reference kernel tree:
root_sha256 `9c3beb78e586ea4c`, graph `f8c938bd6cd4c461`, 79 entries, langs C/JSON/Python.

| # | reference kernel | ms | calls | ms/call | our equivalent | ours ms/call |
| --: | --- | --: | --: | --: | --- | --: |
| 1 | `ROCKCHIP:rockchip_int8_64_12288_2560` | 190.66 | 112 | 1.702 | `rockchip_linear_64_12288_2560` | -- |
| 2 | `CPU:rockchip_cpu_gated_delta_scan` | 177.40 | 24 | 7.392 | `rockchip_scan_simd_1_32_128_128_12` | -- |
| 3 | `CPU:E_2_16_32_32_4_4` | 99.27 | 48 | 2.068 | `E_2_16_32_32_4_4` | 6.458 |
| 4 | `ROCKCHIP:rockchip_int8_64_2560_4096` | 86.49 | 130 | 0.665 | `rockchip_linear_64_2560_4096` | 2.027 |
| 5 | `ROCKCHIP:rockchip_int8_64_6144_2560` | 57.03 | 64 | 0.891 | `rockchip_linear_64_6144_2560` | -- |
| 6 | `CPU:rockchip_int8_swiglu_pack` | 53.70 | 32 | 1.678 | `rockchip_linear_int8_swiglu_pack` | -- |
| 7 | `CPU:E_32_32_32_4_4` | 51.29 | 24 | 2.137 | `E_32_32_32_4_4` | -- |
| 8 | `CPU:E_64_16_64_4` | 51.04 | 16 | 3.190 | `E_64_16_64_4` | -- |
| 9 | `CPU:E_32_32_128_4` | 47.44 | 24 | 1.977 | `E_32_32_128_4` | 5.831 |
| 10 | `CPU:r_32_16_4_32_4` | 45.60 | 48 | 0.950 | `r_32_16_4_32_4` | 2.933 |
| 11 | `ROCKCHIP:1:rockchip_int8_64_2560_4096` | 41.16 | 62 | 0.664 | `(folded into fused Linear)` | -- |
| 12 | `CPU:rockchip_dequantize` | 28.90 | 243 | 0.119 | `(folded into fused Linear)` | -- |
| 13 | `CPU:E_131_2048_4` | 26.73 | 24 | 1.114 | `E_131_2048_4` | -- |
| 14 | `COPY:ROCKCHIP->CPU` | 25.03 | 392 | 0.064 | `(folded into fused Linear)` | -- |
| 15 | `CPU:E_toks_3088_4` | 20.52 | 24 | 0.855 | `E_toks_3088_4` | -- |
| 16 | `ROCKCHIP:1:rockchip_int8_1_24384_2560` | 19.66 | 10 | 1.966 | `(folded into fused Linear)` | -- |
| 17 | `ROCKCHIP:rockchip_int8_64_10240_2560` | 19.62 | 16 | 1.226 | `rockchip_linear_64_10240_2560` | 3.420 |
| 18 | `CPU:E_28toks2A256029` | 19.39 | 64 | 0.303 | `E_28toks2A256029` | -- |
| 19 | `CPU:rockchip_cpu_attention` | 19.23 | 8 | 2.404 | `rockchip_attn_128_145` | 15.033 |
| 20 | `CPU:r_128_32_32_4` | 16.69 | 24 | 0.696 | `r_128_32_32_4` | -- |
| 21 | `CPU:rockchip_quantize` | 16.49 | 251 | 0.066 | `(folded into fused Linear)` | -- |
| 22 | `CPU:E_64_1024_4` | 9.52 | 48 | 0.198 | `E_64_1024_4` | -- |
| 23 | `CPU:E_32_32_4` | 9.30 | 48 | 0.194 | `E_32_32_4` | -- |
| 24 | `CPU:E_128_640_4` | 8.29 | 64 | 0.130 | `E_128_640_4` | -- |
| 25 | `ROCKCHIP:rockchip_int8_128_2560_1024` | 6.55 | 22 | 0.298 | `rockchip_linear_128_2560_1024` | 0.643 |
| 26 | `CPU:E_16_128_32_2_4` | 5.85 | 8 | 0.732 | `E_16_128_32_2_4` | -- |
| 27 | `CPU:r_16_toks_64_4` | 5.19 | 8 | 0.649 | `r_16_toks_64_4` | -- |
| 28 | `CPU:rockchip_cpu_rmsnorm` | 5.13 | 64 | 0.080 | `(folded into fused Linear)` | -- |
| 29 | `CPU:E_4_toks_64_4_4` | 5.12 | 8 | 0.640 | `E_4_toks_64_4_4` | -- |
| 30 | `COPY:ROCKCHIP:1->CPU` | 4.44 | 83 | 0.053 | `(folded into fused Linear)` | -- |
| 31 | `COPY:CPU->ROCKCHIP` | 3.91 | 240 | 0.016 | `(folded into fused Linear)` | -- |
| 32 | `CPU:E_64_640_4` | 3.63 | 48 | 0.076 | `E_64_640_4` | -- |
| 33 | `CPU:E_40960_4` | 3.48 | 80 | 0.043 | `E_40960_4` | -- |
| 34 | `ROCKCHIP:rockchip_int8_64_64_2560` | 3.29 | 48 | 0.069 | `rockchip_linear_64_64_2560` | -- |
| 35 | `CPU:E_4_toks_32_2_4_2` | 3.16 | 8 | 0.395 | `E_4_toks_32_2_4_2` | -- |
| 36 | `ROCKCHIP:1:rockchip_int8_128_2560_1024` | 3.13 | 10 | 0.313 | `(folded into fused Linear)` | -- |
| 37 | `COPY:CPU->ROCKCHIP:1` | 1.99 | 43 | 0.046 | `(folded into fused Linear)` | -- |
| 38 | `CPU:E_toks_256_4` | 1.42 | 8 | 0.177 | `E_toks_256_4` | -- |
| 39 | `CPU:r_4_toks_64_4` | 1.23 | 8 | 0.154 | `r_4_toks_64_4` | -- |
| 40 | `CPU:E_8192_3` | 0.75 | 24 | 0.031 | `E_8192_3` | 0.039 |
| 41 | `ROCKCHIP:1:rockchip_int8_1_4480_2560` | 0.37 | 1 | 0.375 | `(folded into fused Linear)` | -- |
| 42 | `CPU:E_62080_4` | 0.37 | 1 | 0.371 | `E_62080_4` | 8.560 |
| 43 | `CPU:cpu_packed_q8_embedding` | 0.20 | 1 | 0.197 | `(folded into fused Linear)` | -- |
| 44 | `CPU:E_640_4` | 0.15 | 65 | 0.002 | `E_640_4` | 0.031 |
| 45 | `CPU:gpt2_argmax` | 0.09 | 1 | 0.086 | `(folded into fused Linear)` | -- |
| 46 | `CPU:E_16_4` | 0.03 | 96 | 0.000 | `E_16_4` | -- |
| 47 | `CPU:E` | 0.02 | 121 | 0.000 | `(folded into fused Linear)` | -- |
| 48 | `CPU:E_32_4` | 0.01 | 33 | 0.000 | `E_32_4` | -- |
| 49 | `CPU:r_640_4` | 0.00 | 1 | 0.003 | `r_640_4` | 0.026 |

Reference total **1199.94 ms** over 2830 calls.
