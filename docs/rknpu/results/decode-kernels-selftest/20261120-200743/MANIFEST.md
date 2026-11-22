# Decode kernels: captured source and in-model timing

One timed decode step. Wall **6.00 ms**; 3/4 emitted calls attributed to **3** kernels; 0 submits / 0 tasks.

Attribution outcome: **FAIL-CLOSED** (1 traced calls without an exact source). Every `.c` below is the text the compile hook received from clang; `source sha256` is its first 16 hex, so the file can be re-hashed to confirm it is the source that was compiled.

| kernel                  | source file                     |
| ---                     | ---                             |
| `rk_sigmoid_9216`       | `kernels/rk_sigmoid.c`          |
| `rockchip_argmax_1_3`   | `kernels/rockchip_argmax_1_3.c` |
| `rockchip_linear_1_64_64` | `kernels/rockchip_linear__05d67c661c60.c` |

## Totals

- attributed kernels: **3.00 ms** of 6.00 ms wall
- untraceable calls: **5.00 ms** (in the wall, deliberately not in any row)
- outside both: **-2.00 ms** (python dispatch, capture, allocator, syncs)
- attributed submit time: **0.00 ms** (0.0% of wall)

## Untraceable calls (no row, not summed)

| kernel | reason | calls |
| --- | --- | --: |
| `rockchip_scan_simd_1_32_1_128_128_1` | trace carried no program hash | 1 |

## Captured but not run in this step

Compiled by this process and never called by the timed step (prefill shapes, unused variants). Listed for completeness only: they are not evidence for any timing row.

