# Decode kernels: source and in-model timing

One warm decode token, `MAX_CALLS_PER_SEG = 1`. Wall **304.90 ms**, 881 calls, 33 distinct kernels.

| kernel | class | calls | ms | us/call | submit ms | cpu ms | source |
| --- | --- | --: | --: | --: | --: | --: | --- |
| `rockchip_linear_1_9216_2560` | fused INT8 Linear | 64 | 55.17 | 862.1 | 50.68 | 4.49 | `rockchip_linear_1_9216_2560.c` |
| `rockchip_linear_1_2560_4096` | fused INT8 Linear | 96 | 46.36 | 483.0 | 40.11 | 6.25 | `rockchip_linear_1_2560_4096.c` |
| `rockchip_linear_1_24576_2560` | fused INT8 Linear | 10 | 21.61 | 2160.6 | 20.53 | 1.07 | `rockchip_linear_1_24576_2560.c` |
| `rockchip_linear_1_8192_2560` | fused INT8 Linear | 24 | 18.70 | 779.0 | 16.91 | 1.78 | `rockchip_linear_1_8192_2560.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan | 24 | 18.64 | 776.8 | 0.00 | 18.64 | `rockchip_scan_simd_1_32_1_128_128_1.c` |
| `rockchip_attn_1_160` | attention | 8 | 12.87 | 1609.0 | 0.00 | 12.87 | `rockchip_attn_1_160.c` |
| `E_2_16_32_4` | elementwise | 48 | 11.92 | 248.4 | 0.00 | 11.92 | `E_2_16_32_4.c` |
| `rockchip_linear_1_4096_2560` | fused INT8 Linear | 24 | 10.11 | 421.4 | 8.73 | 1.38 | `rockchip_linear_1_4096_2560.c` |
| `E_8192_4` | elementwise | 24 | 9.09 | 378.9 | 0.00 | 9.09 | `E_8192_4.c` |
| `E_3072_3` | elementwise | 32 | 7.84 | 245.0 | 0.00 | 7.84 | `E_3072_3.c` |
| `rockchip_linear_1_10240_2560` | fused INT8 Linear | 8 | 7.50 | 937.6 | 6.93 | 0.57 | `rockchip_linear_1_10240_2560.c` |
| `E_1024_4` | elementwise | 72 | 7.21 | 100.1 | 0.00 | 7.21 | `E_1024_4.c` |
| `r_16_32_4` | reduce | 48 | 6.73 | 140.2 | 0.00 | 6.73 | `r_16_32_4.c` |
| `E_8_32_4_4` | elementwise | 24 | 5.90 | 245.7 | 0.00 | 5.90 | `E_8_32_4_4.c` |
| `rockchip_linear_1_2560_1024` | fused INT8 Linear | 32 | 5.15 | 160.8 | 3.58 | 1.57 | `rockchip_linear_1_2560_1024.c` |
| `E_80_32_64_4` | elementwise | 1 | 4.98 | 4975.5 | 0.00 | 4.98 | `E_80_32_64_4.c` |
| `E_640_4` | elementwise | 97 | 3.80 | 39.2 | 0.00 | 3.80 | `E_640_4.c` |
| `E_81920_4` | fill (kernel) | 8 | 3.31 | 413.3 | 0.00 | 3.31 | `E_81920_4.c` |
| `E_62080_4` | elementwise | 1 | 2.65 | 2645.4 | 0.00 | 2.65 | `E_62080_4.c` |
| `r_640_4_64_4` | reduce | 1 | 2.51 | 2505.1 | 0.00 | 2.51 | `r_640_4_64_4.c` |
| `r_640_4` | reduce | 65 | 2.21 | 34.0 | 0.00 | 2.21 | `r_640_4.c` |
| `rockchip_linear_1_64_2560` | fused INT8 Linear | 24 | 2.08 | 86.7 | 0.84 | 1.24 | `rockchip_linear_1_64_2560.c` |
| `E_16_64_4` | elementwise | 8 | 1.52 | 189.5 | 0.00 | 1.52 | `E_16_64_4.c` |
| `E_8_4` | elementwise | 48 | 1.31 | 27.3 | 0.00 | 1.31 | `E_8_4.c` |
| `E_8192_3` | elementwise | 24 | 0.96 | 40.0 | 0.00 | 0.96 | `E_8192_3.c` |
| `r_32_32_4` | reduce | 24 | 0.74 | 31.0 | 0.00 | 0.74 | `r_32_32_4.c` |
| `rockchip_argmax_1_248320` | reduce | 1 | 0.37 | 366.9 | 0.00 | 0.37 | `rockchip_argmax_1_248320.c` |
| `E_4_32_2_4_2` | elementwise | 8 | 0.30 | 37.7 | 0.00 | 0.30 | `E_4_32_2_4_2.c` |
| `rockchip_linear_1_2560_2560` | fused INT8 Linear | 1 | 0.29 | 291.1 | 0.24 | 0.05 | `rockchip_linear_1_2560_2560.c` |
| `E_16_32_2_4` | elementwise | 8 | 0.28 | 34.6 | 0.00 | 0.28 | `E_16_32_2_4.c` |
| `r_16_64_4` | reduce | 8 | 0.27 | 33.4 | 0.00 | 0.27 | `r_16_64_4.c` |
| `r_4_64_4` | reduce | 8 | 0.18 | 22.4 | 0.00 | 0.18 | `r_4_64_4.c` |
| `E` | elementwise | 8 | 0.16 | 20.6 | 0.00 | 0.16 | `E.c` |

## Class rollup

| class | ms | share |
| --- | --: | --: |
| fused INT8 Linear | 166.97 | 61.2% |
| elementwise | 57.91 | 21.2% |
| GDN scan | 18.64 | 6.8% |
| reduce | 13.00 | 4.8% |
| attention | 12.87 | 4.7% |
| fill (kernel) | 3.31 | 1.2% |

sum of kernels 272.70 ms; wall 304.90 ms; outside 32.20 ms
