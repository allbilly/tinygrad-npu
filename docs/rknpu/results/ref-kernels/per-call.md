> **RETRACTED as a decomposition (M122).** The ratios here pair our per-call times with the
> reference's profile by kernel *name*. The reference's own `r_16_32_4` source takes 42.3 us
> isolated against this profile's 10.0 us, and `E_2_16_32_4`/`E_1024_4` have no reference
> artefact at all. Totals and call counts stand; the per-name ratios do not.

# Same-named kernels, per call: ours against the reference

Both columns are read from artefacts, not transcribed: ours from `steady-census-plain.log`
(pinned to A76, `seg=1`, 850 calls, 97% attributed) and the reference from
`ref-phase2/report.json` `native_execution.decode.profile`, aggregated across its devices.
That profile is 25 decode tokens totalling 153.5 ms/token -- the
153.2 run. `E_3072_3` is paired with `rockchip_int8_swiglu_pack` because that is the reference's
equivalent stage, not because the names match; `9216` is paired with its fused `18432`.

```
reference profile: 25 decode tokens, 153.5 ms/token total

kernel                              calls o/r us/call ours us/call ref  ratio
E_2_16_32_4                             48/48        101.9        44.8   2.27x
E_1024_4                                72/48         31.0        13.5   2.29x
E_8_32_4_4                              24/24         60.9        66.3   0.92x
E_640_4                                 97/98          7.4         7.1   1.05x
r_16_32_4                               48/48         34.5        10.0   3.45x
E_8192_4                                24/24         23.2        17.4   1.33x
E_16_64_4                         not in both
E_8_4                             not in both
E_3072_3                                32/32         33.6        55.5   0.61x
rockchip_scan_simd_1_32_1_128_128_not in both
rockchip_attn_1_512                       8/8        119.0        55.0   2.16x
rockchip_linear_1_2560_4096             96/96        413.4       355.6   1.16x
rockchip_linear_1_2560_1024             32/32        108.7       102.0   1.07x
rockchip_linear_1_9216_2560             64/32        773.3      1513.8   0.51x

matched rows: ours 106.20 ms/token, reference 94.04 ms/token
```

One row is missing from the generated table because our census truncates kernel names at 30
characters: `rockchip_scan_simd_1_32_1_128_128_1` prints as `rockchip_scan_simd_1_32_1_128_`, so it
does not join. Its values are 24 calls, 4.437 ms/token ours against `rockchip_cpu_gated_delta_scan`
24 x 172.0 us = 4.128 ms, gap **+0.31**.

Exact per-token gaps (ms), from the ms columns rather than the rounded us/call:

| row | ours | ref | gap |
| --- | --: | --: | --: |
| `linear 2560x4096` | 39.69 | 34.14 | +5.55 |
| `E_2_16_32_4` | 4.89 | 2.15 | +2.74 |
| `E_1024_4` | 2.23 | 0.65 | +1.58 |
| `r_16_32_4` | 1.66 | 0.48 | +1.18 |
| `linear 9216` vs fused `18432` | 49.49 | 48.44 | +1.05 |
| `linear 24576` vs `24384` | 20.29 | 19.69 | +0.60 |
| attention | 0.95 | 0.44 | +0.51 |
| GDN scan | 4.44 | 4.13 | +0.31 |
| `E_8192_4` | 0.56 | 0.42 | +0.14 |
| `E_640_4` | 0.72 | 0.69 | +0.03 |
| `E_8_32_4_4` | 1.46 | 1.59 | -0.13 |
| `E_3072_3` vs `swiglu_pack` | 1.07 | 1.78 | -0.70 |
| **total** | | | **+12.86** |

12.86 of the 15.18 ms wall gap is attributed here; the rest is in rows too small to join
(`E_80_32_64_4` 1.57 ms against `cpu_packed_q8_embedding`, which the profile does not time separately).

