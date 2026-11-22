# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 205.766 ms; instrument probe 3.262 ms (excluded); outside attributed calls 202.500 ms; source/count validation: FAIL; accounting within 2%: False.

| kernel   | class            | calls | submits | tasks | ms    | µs/call | submit ms | non-submit ms | source      |
| -------- | ---------------- | ----- | ------- | ----- | ----- | ------- | --------- | ------------- | ----------- |
| `memcpy` | replay copy/fill | 1     | 0       | 0     | 0.004 | 4.1     | 0.000     | 0.004         | inline libc |

## Class rollup

| class            | ms    |
| ---------------- | ----- |
| replay copy/fill | 0.004 |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                              | ms      |
| -------------------------------------- | ------- |
| submit ioctl                           | 143.733 |
| quantise                               | 1.821   |
| cache syncs (2 per call)               | 1.272   |
| dequantise                             | 2.071   |
| unaccounted in the call (ctypes/entry) | -5.164  |
| fused non-submit total                 | 0.000   |

- E: no unique compiler-observed source
- E_1024_4: no unique compiler-observed source
- E_16_32_2_4: no unique compiler-observed source
- E_16_64_4: no unique compiler-observed source
- E_2_16_32_4: no unique compiler-observed source
- E_3072_3: no unique compiler-observed source
- E_4_32_2_4_2: no unique compiler-observed source
- E_62080_4: no unique compiler-observed source
- E_640_4: no unique compiler-observed source
- E_80_32_64_4: no unique compiler-observed source
- E_8192_3: no unique compiler-observed source
- E_8192_4: no unique compiler-observed source
- E_8_32_4_4: no unique compiler-observed source
- E_8_4: no unique compiler-observed source
- no compiled kernel calls captured
- per-call submit ms do not match the decode window
- per-call submit/task counts do not match the decode window
- r_16_32_4: no unique compiler-observed source
- r_16_64_4: no unique compiler-observed source
- r_32_32_4: no unique compiler-observed source
- r_4_64_4: no unique compiler-observed source
- r_640_4: no unique compiler-observed source
- r_640_4_64_4: no unique compiler-observed source
- rockchip_argmax_1_248320: no unique compiler-observed source
- rockchip_attn_1_512: no unique compiler-observed source
- rockchip_linear_1_10240_2560: no unique compiler-observed source
- rockchip_linear_1_24576_2560: no unique compiler-observed source
- rockchip_linear_1_2560_1024: no unique compiler-observed source
- rockchip_linear_1_2560_2560: no unique compiler-observed source
- rockchip_linear_1_2560_4096: no unique compiler-observed source
- rockchip_linear_1_4096_2560: no unique compiler-observed source
- rockchip_linear_1_64_2560: no unique compiler-observed source
- rockchip_linear_1_8192_2560: no unique compiler-observed source
- rockchip_linear_1_9216_2560: no unique compiler-observed source
- rockchip_scan_simd_1_32_1_128_128_1: no unique compiler-observed source
- fused phase timers exceed the fused non-submit row
