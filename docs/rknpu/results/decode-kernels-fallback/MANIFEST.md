# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 410.303 ms; instrument probe 1.567 ms (excluded); outside attributed calls 257.800 ms; source/count validation: FAIL; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 44.876 | 773.7   | 44.094    | 0.783         | `kernels/9a73503456f41a40b8d5a0e3760deab1f1d2292737de1766b31a906a82d10ced.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 21    | 21      | 63    | 21.676 | 1032.2  | 21.161    | 0.514         | `kernels/6ff2bf45ae687b205c0f7024d23cf9db0a8fc2c4cbb012d7df0a546677cc49be.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 20.146 | 2014.6  | 19.902    | 0.244         | `kernels/34d4426f9e34a917e24783f19c8eaa6b14b85b097ccccfca5cf2f3d7a9e4f2d1.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.919 | 411.0   | 11.630    | 0.289         | `kernels/570f21c858c131eaf6a6ecb93a6a287eeb7dcc942dcba192de44d29806318616.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.913 | 410.8   | 11.621    | 0.292         | `kernels/273bfc3f3537744751116af70bcce7ee0119a7adcafe6e128c7a14eae6cff353.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 22    | 22      | 66    | 9.194  | 417.9   | 8.878     | 0.316         | `kernels/bcddc0751893801f617475c448f1208d7dbb22305376dfc2b90619872ae462e4.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 5.958  | 851.2   | 5.837     | 0.122         | `kernels/e7b454dc079481d33624d42b60678bfd17c18f881e7bfacfdd96a0682dbea64b.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.644  | 773.9   | 4.556     | 0.088         | `kernels/320a8643d9c97b526a38436b71a5638448780cd95b6ae5210d08baa77f3d61cd.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 4.350  | 181.2   | 0.000     | 4.350         | `kernels/42464631727459bb43299f8b313dd54fa84103ef56939e4f2516f1c7d78279d8.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 3     | 3       | 9     | 3.186  | 1061.8  | 3.065     | 0.121         | `kernels/8bd03115eb3210be9c5205624563a29e43d3d7b611b030a2d5eb037100827086.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.150  | 108.6   | 2.943     | 0.207         | `kernels/3ff429cc674a75899f57b04982951e785e476bd2506cdf5d447c19a300dce712.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 2.892  | 413.1   | 2.817     | 0.074         | `kernels/59ca394f2e31ae0c822bc5d833fa66b4c0381fecec09eb300f10f5ffa35ae1db.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.245  | 414.9   | 1.212     | 0.033         | `kernels/750c1b8c1ef31a80cf5fe07a0162f7f12c374a686568943e2096277462bb41f2.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.233  | 411.0   | 1.202     | 0.031         | `kernels/f619926e93ddb0d206f9fe0d8589f6cfff645578f8b0be3a587b522e732a6caf.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 0.983  | 122.9   | 0.000     | 0.983         | `kernels/7412eed73a9b4b562c2e61676f630c100fa07009db07fe9a579642c1c8e03dc2.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.853  | 852.8   | 0.837     | 0.016         | `kernels/7a7685319e0e29a3ea76bc3c20cf852d729d9ff75ff5211f37280e0f7ba1163c.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 2     | 2       | 6     | 0.837  | 418.5   | 0.809     | 0.028         | `kernels/5dee525c4d6183d2fa87a56cdda7aaaeb81986ed6b4b1af16ae285710f5dba90.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 0.715  | 34.0    | 0.559     | 0.156         | `kernels/e56e4f83bb7102ee29c7e728f0aa0efbb0fcb8ec8514156f4d08a055d55ddf7f.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.410  | 409.8   | 0.399     | 0.010         | `kernels/c14838e3c1f5b6ea78b169207144e9451763975cafcf4bfcc72736d3be4a8a7f.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.331  | 110.4   | 0.308     | 0.024         | `kernels/35e4712c3e53c7f947415e83c65b176ba05180f279eba4974f8985931be71f61.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.232  | 232.5   | 0.223     | 0.009         | `kernels/f44d162c3156fe9be0af39662f1fe2ec97e540b91c6a55f47ce9b0064c7c55a8.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.103  | 34.4    | 0.080     | 0.023         | `kernels/bac076fec9bd5a8ceefe262c559ed83ea6970b5e3239632b00e9b68ad7b01d77.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.087  | 87.5    | 0.000     | 0.087         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.004  | 3.8     | 0.000     | 0.004         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 145.512 |
| GDN scan          | 4.350   |
| attention         | 0.983   |
| other             | 0.087   |
| replay copy/fill  | 0.004   |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                              | ms      |
| -------------------------------------- | ------- |
| submit ioctl                           | 142.132 |
| quantise                               | 0.776   |
| cache syncs (2 per call)               | 0.968   |
| dequantise                             | 1.183   |
| unaccounted in the call (ctypes/entry) | 0.452   |
| fused non-submit total                 | 3.380   |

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
- r_16_32_4: no unique compiler-observed source
- r_16_64_4: no unique compiler-observed source
- r_32_32_4: no unique compiler-observed source
- r_4_64_4: no unique compiler-observed source
- r_640_4: no unique compiler-observed source
- r_640_4_64_4: no unique compiler-observed source
- unexpected frozen-route submit count
