# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 500.574 ms; instrument probe 6.894 ms (excluded); outside attributed calls 317.471 ms; source/count validation: FAIL; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 47.154 | 813.0   | 44.555    | 2.599         | `kernels/9a73503456f41a40b8d5a0e3760deab1f1d2292737de1766b31a906a82d10ced.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 21    | 21      | 63    | 22.587 | 1075.6  | 21.331    | 1.256         | `kernels/6ff2bf45ae687b205c0f7024d23cf9db0a8fc2c4cbb012d7df0a546677cc49be.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 20.834 | 2083.4  | 20.035    | 0.799         | `kernels/34d4426f9e34a917e24783f19c8eaa6b14b85b097ccccfca5cf2f3d7a9e4f2d1.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 17.286 | 720.2   | 0.000     | 17.286        | `kernels/58ea1436e6bb96d1cd5388c0d2f4c8f8473d01cf6cd8361070204af019020503.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 13.040 | 449.7   | 11.920    | 1.121         | `kernels/570f21c858c131eaf6a6ecb93a6a287eeb7dcc942dcba192de44d29806318616.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 12.993 | 448.0   | 11.883    | 1.110         | `kernels/273bfc3f3537744751116af70bcce7ee0119a7adcafe6e128c7a14eae6cff353.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 22    | 22      | 66    | 9.968  | 453.1   | 9.042     | 0.926         | `kernels/bcddc0751893801f617475c448f1208d7dbb22305376dfc2b90619872ae462e4.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 6.262  | 894.6   | 5.911     | 0.351         | `kernels/e7b454dc079481d33624d42b60678bfd17c18f881e7bfacfdd96a0682dbea64b.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.874  | 812.3   | 4.601     | 0.273         | `kernels/320a8643d9c97b526a38436b71a5638448780cd95b6ae5210d08baa77f3d61cd.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.858  | 133.0   | 3.189     | 0.668         | `kernels/3ff429cc674a75899f57b04982951e785e476bd2506cdf5d447c19a300dce712.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 3.442  | 430.3   | 0.000     | 3.442         | `kernels/74f78822f688fabb324e01906aa61e8a420fba29339557e2090696f3369937ac.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 3     | 3       | 9     | 3.302  | 1100.7  | 3.048     | 0.254         | `kernels/8bd03115eb3210be9c5205624563a29e43d3d7b611b030a2d5eb037100827086.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 3.150  | 450.0   | 2.876     | 0.274         | `kernels/59ca394f2e31ae0c822bc5d833fa66b4c0381fecec09eb300f10f5ffa35ae1db.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.358  | 452.6   | 1.231     | 0.127         | `kernels/f619926e93ddb0d206f9fe0d8589f6cfff645578f8b0be3a587b522e732a6caf.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.353  | 451.0   | 1.235     | 0.118         | `kernels/750c1b8c1ef31a80cf5fe07a0162f7f12c374a686568943e2096277462bb41f2.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 1.284  | 61.1    | 0.730     | 0.554         | `kernels/e56e4f83bb7102ee29c7e728f0aa0efbb0fcb8ec8514156f4d08a055d55ddf7f.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.913  | 912.9   | 0.864     | 0.049         | `kernels/7a7685319e0e29a3ea76bc3c20cf852d729d9ff75ff5211f37280e0f7ba1163c.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 2     | 2       | 6     | 0.908  | 454.0   | 0.822     | 0.085         | `kernels/5dee525c4d6183d2fa87a56cdda7aaaeb81986ed6b4b1af16ae285710f5dba90.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.447  | 446.5   | 0.407     | 0.039         | `kernels/c14838e3c1f5b6ea78b169207144e9451763975cafcf4bfcc72736d3be4a8a7f.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.406  | 135.3   | 0.334     | 0.072         | `kernels/35e4712c3e53c7f947415e83c65b176ba05180f279eba4974f8985931be71f61.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.335  | 334.8   | 0.000     | 0.335         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.265  | 264.8   | 0.232     | 0.033         | `kernels/f44d162c3156fe9be0af39662f1fe2ec97e540b91c6a55f47ce9b0064c7c55a8.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.188  | 62.6    | 0.104     | 0.084         | `kernels/bac076fec9bd5a8ceefe262c559ed83ea6970b5e3239632b00e9b68ad7b01d77.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.003  | 3.5     | 0.000     | 0.003         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 155.142 |
| GDN scan          | 17.286  |
| attention         | 3.442   |
| other             | 0.335   |
| replay copy/fill  | 0.003   |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                              | ms      |
| -------------------------------------- | ------- |
| submit ioctl                           | 144.350 |
| quantise                               | 3.788   |
| cache syncs (2 per call)               | 2.131   |
| dequantise                             | 3.359   |
| unaccounted in the call (ctypes/entry) | 1.514   |
| fused non-submit total                 | 10.792  |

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
