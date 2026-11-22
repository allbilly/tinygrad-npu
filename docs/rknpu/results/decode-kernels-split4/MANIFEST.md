# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 433.336 ms; instrument probe 2.277 ms (excluded); outside attributed calls 276.729 ms; source/count validation: FAIL; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 44.932 | 774.7   | 44.074    | 0.858         | `kernels/9a73503456f41a40b8d5a0e3760deab1f1d2292737de1766b31a906a82d10ced.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 21    | 21      | 63    | 21.652 | 1031.0  | 21.133    | 0.519         | `kernels/6ff2bf45ae687b205c0f7024d23cf9db0a8fc2c4cbb012d7df0a546677cc49be.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 20.862 | 2086.2  | 20.056    | 0.806         | `kernels/34d4426f9e34a917e24783f19c8eaa6b14b85b097ccccfca5cf2f3d7a9e4f2d1.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.990 | 413.4   | 11.675    | 0.314         | `kernels/273bfc3f3537744751116af70bcce7ee0119a7adcafe6e128c7a14eae6cff353.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.988 | 413.4   | 11.673    | 0.315         | `kernels/570f21c858c131eaf6a6ecb93a6a287eeb7dcc942dcba192de44d29806318616.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 22    | 22      | 66    | 9.242  | 420.1   | 8.921     | 0.321         | `kernels/bcddc0751893801f617475c448f1208d7dbb22305376dfc2b90619872ae462e4.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 5.941  | 848.8   | 5.825     | 0.117         | `kernels/e7b454dc079481d33624d42b60678bfd17c18f881e7bfacfdd96a0682dbea64b.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 5.456  | 227.3   | 0.000     | 5.456         | `kernels/3a507739b632c974cc62550e99dd7a88ee09faa944b62685745aa3f5638748cd.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.878  | 813.0   | 4.602     | 0.275         | `kernels/320a8643d9c97b526a38436b71a5638448780cd95b6ae5210d08baa77f3d61cd.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 3     | 3       | 9     | 3.247  | 1082.2  | 3.044     | 0.202         | `kernels/8bd03115eb3210be9c5205624563a29e43d3d7b611b030a2d5eb037100827086.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.173  | 109.4   | 2.950     | 0.223         | `kernels/3ff429cc674a75899f57b04982951e785e476bd2506cdf5d447c19a300dce712.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 2.889  | 412.7   | 2.813     | 0.076         | `kernels/59ca394f2e31ae0c822bc5d833fa66b4c0381fecec09eb300f10f5ffa35ae1db.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.348  | 449.4   | 1.229     | 0.119         | `kernels/750c1b8c1ef31a80cf5fe07a0162f7f12c374a686568943e2096277462bb41f2.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.337  | 445.8   | 1.219     | 0.118         | `kernels/f619926e93ddb0d206f9fe0d8589f6cfff645578f8b0be3a587b522e732a6caf.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 1.265  | 158.1   | 0.000     | 1.265         | `kernels/df7569b936e699c1846502edb73c7c29a086060680f3b889b5d0f197a300bd24.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 2     | 2       | 6     | 0.912  | 456.2   | 0.825     | 0.087         | `kernels/5dee525c4d6183d2fa87a56cdda7aaaeb81986ed6b4b1af16ae285710f5dba90.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.892  | 891.9   | 0.844     | 0.048         | `kernels/7a7685319e0e29a3ea76bc3c20cf852d729d9ff75ff5211f37280e0f7ba1163c.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 0.712  | 33.9    | 0.559     | 0.153         | `kernels/e56e4f83bb7102ee29c7e728f0aa0efbb0fcb8ec8514156f4d08a055d55ddf7f.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.449  | 448.9   | 0.409     | 0.040         | `kernels/c14838e3c1f5b6ea78b169207144e9451763975cafcf4bfcc72736d3be4a8a7f.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.402  | 134.2   | 0.329     | 0.073         | `kernels/35e4712c3e53c7f947415e83c65b176ba05180f279eba4974f8985931be71f61.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.337  | 336.9   | 0.000     | 0.337         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.267  | 266.6   | 0.233     | 0.034         | `kernels/f44d162c3156fe9be0af39662f1fe2ec97e540b91c6a55f47ce9b0064c7c55a8.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.157  | 52.3    | 0.094     | 0.063         | `kernels/bac076fec9bd5a8ceefe262c559ed83ea6970b5e3239632b00e9b68ad7b01d77.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.004  | 3.5     | 0.000     | 0.004         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 147.269 |
| GDN scan          | 5.456   |
| attention         | 1.265   |
| other             | 0.337   |
| replay copy/fill  | 0.004   |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                              | ms      |
| -------------------------------------- | ------- |
| submit ioctl                           | 142.507 |
| quantise                               | 1.239   |
| cache syncs (2 per call)               | 1.120   |
| dequantise                             | 1.772   |
| unaccounted in the call (ctypes/entry) | 0.632   |
| fused non-submit total                 | 4.763   |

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
