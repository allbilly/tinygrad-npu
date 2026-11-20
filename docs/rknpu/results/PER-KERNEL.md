# Per-kernel decomposition, every kernel in the fast capture

Ours: `decode-kernels-fast3` (140 oracle ids, ctx 512, 61.0 C, mem gate 18.5 -> 18.1 GB/s).
`us/call`, `submit` and `host` are the capture's own per-call timers. `expand`/`loads`/`split`
are measured on the kernel's exact captured source (`split-bench/ablate.py`,
`split-bench/bench_kernel.py`); `-` means not measured, never zero.

`expand` = time remaining after stubbing the `(1+exp)` denominators, as % of full.
`loads` = time remaining after stubbing the Q8 byte loads, as % of full.
`split` = bare/split ratio for a 4-way partition of the kernel's chosen loop.

Every source dump is on disk next to this file under `row-sources/<row>/`, named
`<kernel>__<sha8>.c`, and is the exact text that ran.

## 1-device  (145.931 ms)

| kernel | calls | ms | us/call | submit ms | host ms | expand | loads | split | source |
| --- | --: | --: | --: | --: | --: | --: | --: | --: | --- |
| `rockchip_linear_1_9216_2560` | 58 | 44.935 | 774.7 | 44.137 | 0.799 | - | - | - | `row-sources/1-device/rockchip_linear_1_9216_2560__9a735034.c` |
| `rockchip_linear_1_24576_2560` | 10 | 20.184 | 2018.4 | 19.953 | 0.230 | - | - | - | `row-sources/1-device/rockchip_linear_1_24576_2560__34d4426f.c` |
| `rockchip_linear_1_8192_2560` | 22 | 15.153 | 688.8 | 14.825 | 0.328 | - | - | - | `row-sources/1-device/rockchip_linear_1_8192_2560__5c1dfe46.c` |
| `rockchip_linear_1_2560_4096` | 29 | 11.942 | 411.8 | 11.643 | 0.298 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_4096__570f21c8.c` |
| `rockchip_linear_1_2560_4096` | 29 | 11.935 | 411.5 | 11.640 | 0.295 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_4096__273bfc3f.c` |
| `rockchip_linear_1_2560_4096` | 21 | 8.784 | 418.3 | 8.487 | 0.297 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_4096__bcddc075.c` |
| `rockchip_linear_1_4096_2560` | 21 | 7.483 | 356.3 | 7.251 | 0.232 | - | - | - | `row-sources/1-device/rockchip_linear_1_4096_2560__ca9511a5.c` |
| `rockchip_linear_1_10240_2560` | 7 | 5.968 | 852.6 | 5.855 | 0.113 | - | - | - | `row-sources/1-device/rockchip_linear_1_10240_2560__e7b454dc.c` |
| `rockchip_linear_1_9216_2560` | 6 | 4.633 | 772.2 | 4.550 | 0.083 | - | - | - | `row-sources/1-device/rockchip_linear_1_9216_2560__320a8643.c` |
| `rockchip_linear_1_2560_1024` | 29 | 3.153 | 108.7 | 2.949 | 0.205 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_1024__3ff429cc.c` |
| `rockchip_linear_1_2560_4096` | 7 | 2.896 | 413.7 | 2.816 | 0.080 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_4096__59ca394f.c` |
| `rockchip_linear_1_8192_2560` | 2 | 1.402 | 700.9 | 1.340 | 0.061 | - | - | - | `row-sources/1-device/rockchip_linear_1_8192_2560__8aae0101.c` |
| `rockchip_linear_1_2560_4096` | 3 | 1.249 | 416.3 | 1.209 | 0.040 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_4096__5dee525c.c` |
| `rockchip_linear_1_2560_4096` | 3 | 1.232 | 410.7 | 1.201 | 0.031 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_4096__750c1b8c.c` |
| `rockchip_linear_1_2560_4096` | 3 | 1.230 | 410.1 | 1.200 | 0.030 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_4096__f619926e.c` |
| `rockchip_linear_1_4096_2560` | 3 | 1.069 | 356.2 | 1.036 | 0.033 | - | - | - | `row-sources/1-device/rockchip_linear_1_4096_2560__a4b6762f.c` |
| `rockchip_linear_1_10240_2560` | 1 | 0.853 | 853.4 | 0.839 | 0.015 | - | - | - | `row-sources/1-device/rockchip_linear_1_10240_2560__7a768531.c` |
| `rockchip_linear_1_64_2560` | 21 | 0.713 | 33.9 | 0.560 | 0.153 | - | - | - | `row-sources/1-device/rockchip_linear_1_64_2560__e56e4f83.c` |
| `rockchip_linear_1_2560_4096` | 1 | 0.413 | 413.3 | 0.402 | 0.011 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_4096__c14838e3.c` |
| `rockchip_linear_1_2560_1024` | 3 | 0.331 | 110.4 | 0.307 | 0.024 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_1024__35e4712c.c` |
| `rockchip_linear_1_2560_2560` | 1 | 0.232 | 232.2 | 0.223 | 0.009 | - | - | - | `row-sources/1-device/rockchip_linear_1_2560_2560__f44d162c.c` |
| `rockchip_linear_1_64_2560` | 3 | 0.140 | 46.7 | 0.082 | 0.058 | - | - | - | `row-sources/1-device/rockchip_linear_1_64_2560__bac076fe.c` |

## 2-elementwise  (13.732 ms)

| kernel | calls | ms | us/call | submit ms | host ms | expand | loads | split | source |
| --- | --: | --: | --: | --: | --: | --: | --: | --: | --- |
| `E_262144_4` | 8 | 2.052 | 256.5 | 0.000 | 2.052 | - | - | - | `row-sources/2-elementwise/E_262144_4__5a8f1e22.c` |
| `E_2_16_32_4` | 24 | 1.748 | 72.8 | 0.000 | 1.748 | 39% | 100% | 1.82x | `row-sources/2-elementwise/E_2_16_32_4__3337120d.c` |
| `E_2_16_32_4` | 24 | 1.708 | 71.2 | 0.000 | 1.708 | 39% | 100% | 1.82x | `row-sources/2-elementwise/E_2_16_32_4__df250107.c` |
| `E_1024_4` | 24 | 1.688 | 70.3 | 0.000 | 1.688 | 37% | 100% | 1.81x | `row-sources/2-elementwise/E_1024_4__0015136e.c` |
| `E_8_32_4_4` | 24 | 1.648 | 68.7 | 0.000 | 1.648 | 22% | 100% | 1.82x | `row-sources/2-elementwise/E_8_32_4_4__eb373094.c` |
| `E_80_32_64_4` | 1 | 1.574 | 1574.1 | 0.000 | 1.574 | - | - | - | `row-sources/2-elementwise/E_80_32_64_4__1c99c9dd.c` |
| `E_3072_3` | 32 | 1.077 | 33.7 | 0.000 | 1.077 | 28% | - | 1.78x | `row-sources/2-elementwise/E_3072_3__982580b0.c` |
| `E_8192_4` | 24 | 0.668 | 27.8 | 0.000 | 0.668 | - | - | 1.64x | `row-sources/2-elementwise/E_8192_4__666d1f98.c` |
| `E_62080_4` | 1 | 0.404 | 404.2 | 0.000 | 0.404 | - | - | - | `row-sources/2-elementwise/E_62080_4__2ad2295c.c` |
| `E_16_64_4` | 8 | 0.394 | 49.3 | 0.000 | 0.394 | 16% | - | 1.83x | `row-sources/2-elementwise/E_16_64_4__b2b222c6.c` |
| `E_8192_3` | 24 | 0.125 | 5.2 | 0.000 | 0.125 | - | - | 1.21x | `row-sources/2-elementwise/E_8192_3__f74d1045.c` |
| `E_8_4` | 24 | 0.111 | 4.6 | 0.000 | 0.111 | - | - | - | `row-sources/2-elementwise/E_8_4__def161bc.c` |
| `E_640_4` | 32 | 0.104 | 3.3 | 0.000 | 0.104 | - | - | 1.02x | `row-sources/2-elementwise/E_640_4__15dca9a9.c` |
| `E_640_4` | 32 | 0.082 | 2.6 | 0.000 | 0.082 | - | - | 1.02x | `row-sources/2-elementwise/E_640_4__825e029c.c` |
| `E_640_4` | 24 | 0.079 | 3.3 | 0.000 | 0.079 | - | - | 1.02x | `row-sources/2-elementwise/E_640_4__eb5bdcf1.c` |
| `E_1024_4` | 24 | 0.074 | 3.1 | 0.000 | 0.074 | 37% | 100% | 1.81x | `row-sources/2-elementwise/E_1024_4__101ca186.c` |
| `E_4_32_2_4_2` | 8 | 0.045 | 5.6 | 0.000 | 0.045 | - | - | - | `row-sources/2-elementwise/E_4_32_2_4_2__44aa741d.c` |
| `E_8_4` | 24 | 0.039 | 1.6 | 0.000 | 0.039 | - | - | - | `row-sources/2-elementwise/E_8_4__4fb2a67e.c` |
| `E_1024_4` | 24 | 0.038 | 1.6 | 0.000 | 0.038 | 37% | 100% | 1.81x | `row-sources/2-elementwise/E_1024_4__6c199e1e.c` |
| `E_16_32_2_4` | 8 | 0.035 | 4.4 | 0.000 | 0.035 | - | - | - | `row-sources/2-elementwise/E_16_32_2_4__5d8c94ed.c` |
| `E_640_4` | 9 | 0.031 | 3.4 | 0.000 | 0.031 | - | - | 1.02x | `row-sources/2-elementwise/E_640_4__d2fdaebb.c` |
| `E` | 8 | 0.008 | 1.0 | 0.000 | 0.008 | - | - | - | `row-sources/2-elementwise/E__dffcbc26.c` |

## 3-scan  (5.944 ms)

| kernel | calls | ms | us/call | submit ms | host ms | expand | loads | split | source |
| --- | --: | --: | --: | --: | --: | --: | --: | --: | --- |
| `rockchip_scan_simd_1_32_1_128_128_1` | 24 | 5.944 | 247.7 | 0.000 | 5.944 | - | - | - | `row-sources/3-scan/rockchip_scan_simd_1_32_1_128_128_1__f2d6006c.c` |

## 4-reduce  (2.537 ms)

| kernel | calls | ms | us/call | submit ms | host ms | expand | loads | split | source |
| --- | --: | --: | --: | --: | --: | --: | --: | --: | --- |
| `r_16_32_4` | 24 | 0.918 | 38.3 | 0.000 | 0.918 | 57% | 100% | 1.62x | `row-sources/4-reduce/r_16_32_4__66644656.c` |
| `r_16_32_4` | 24 | 0.890 | 37.1 | 0.000 | 0.890 | 57% | 100% | 1.62x | `row-sources/4-reduce/r_16_32_4__2332036d.c` |
| `r_640_4_64_4` | 1 | 0.350 | 349.7 | 0.000 | 0.350 | - | - | - | `row-sources/4-reduce/r_640_4_64_4__9e5ca558.c` |
| `r_640_4` | 32 | 0.116 | 3.6 | 0.000 | 0.116 | - | - | 1.06x | `row-sources/4-reduce/r_640_4__47347fc4.c` |
| `r_32_32_4` | 24 | 0.107 | 4.4 | 0.000 | 0.107 | - | - | - | `row-sources/4-reduce/r_32_32_4__fa234532.c` |
| `r_640_4` | 33 | 0.105 | 3.2 | 0.000 | 0.105 | - | - | 1.06x | `row-sources/4-reduce/r_640_4__586cd301.c` |
| `r_16_64_4` | 8 | 0.038 | 4.7 | 0.000 | 0.038 | - | - | - | `row-sources/4-reduce/r_16_64_4__4dc62408.c` |
| `r_4_64_4` | 8 | 0.014 | 1.8 | 0.000 | 0.014 | - | - | - | `row-sources/4-reduce/r_4_64_4__f386b193.c` |

## 5-attention  (2.465 ms)

| kernel | calls | ms | us/call | submit ms | host ms | expand | loads | split | source |
| --- | --: | --: | --: | --: | --: | --: | --: | --: | --- |
| `rockchip_attn_1_512` | 8 | 2.465 | 308.1 | 0.000 | 2.465 | - | - | - | `row-sources/5-attention/rockchip_attn_1_512__e9867251.c` |

## 6-other  (0.085 ms)

| kernel | calls | ms | us/call | submit ms | host ms | expand | loads | split | source |
| --- | --: | --: | --: | --: | --: | --: | --: | --: | --- |
| `rockchip_argmax_1_248320` | 1 | 0.085 | 84.6 | 0.000 | 0.085 | - | - | - | `row-sources/6-other/rockchip_argmax_1_248320__0a55f169.c` |

