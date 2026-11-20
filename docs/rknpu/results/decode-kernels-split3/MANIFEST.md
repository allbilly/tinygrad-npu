# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 174.815 ms; instrument probe 1.620 ms (excluded); outside attributed calls 21.600 ms; source/count validation: FAIL; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 44.944 | 774.9   | 44.148    | 0.795         | `kernels/9a73503456f41a40b8d5a0e3760deab1f1d2292737de1766b31a906a82d10ced.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 20.175 | 2017.5  | 19.933    | 0.242         | `kernels/34d4426f9e34a917e24783f19c8eaa6b14b85b097ccccfca5cf2f3d7a9e4f2d1.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 22    | 22      | 66    | 15.284 | 694.7   | 14.825    | 0.458         | `kernels/5c1dfe46de145b98425c203d89a39713919ca503e3731407a9f5993c2a78d4ae.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.956 | 412.3   | 11.643    | 0.313         | `kernels/273bfc3f3537744751116af70bcce7ee0119a7adcafe6e128c7a14eae6cff353.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.938 | 411.7   | 11.642    | 0.296         | `kernels/570f21c858c131eaf6a6ecb93a6a287eeb7dcc942dcba192de44d29806318616.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 21    | 21      | 63    | 8.771  | 417.7   | 8.502     | 0.269         | `kernels/bcddc0751893801f617475c448f1208d7dbb22305376dfc2b90619872ae462e4.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 21    | 21      | 63    | 7.460  | 355.2   | 7.253     | 0.206         | `kernels/ca9511a5c269d788f5ac45505be71c37efa2eee62913f44ec81f136c6c0b0213.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 5.981  | 854.4   | 5.860     | 0.121         | `kernels/e7b454dc079481d33624d42b60678bfd17c18f881e7bfacfdd96a0682dbea64b.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.632  | 772.1   | 4.551     | 0.082         | `kernels/320a8643d9c97b526a38436b71a5638448780cd95b6ae5210d08baa77f3d61cd.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 4.514  | 188.1   | 0.000     | 4.514         | `kernels/88731b2097f784d984ab885315f2a0bd896ecc04861870a89b289951f1278236.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.191  | 110.0   | 2.969     | 0.222         | `kernels/3ff429cc674a75899f57b04982951e785e476bd2506cdf5d447c19a300dce712.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 2.886  | 412.3   | 2.810     | 0.076         | `kernels/59ca394f2e31ae0c822bc5d833fa66b4c0381fecec09eb300f10f5ffa35ae1db.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 2     | 2       | 6     | 1.407  | 703.5   | 1.351     | 0.056         | `kernels/8aae0101e6bab2af5ad55d7412d88f8c6e327c538286e2e1ac684401ce6a21dd.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.256  | 418.6   | 1.214     | 0.041         | `kernels/5dee525c4d6183d2fa87a56cdda7aaaeb81986ed6b4b1af16ae285710f5dba90.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.238  | 412.8   | 1.209     | 0.030         | `kernels/750c1b8c1ef31a80cf5fe07a0162f7f12c374a686568943e2096277462bb41f2.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.233  | 411.1   | 1.203     | 0.030         | `kernels/f619926e93ddb0d206f9fe0d8589f6cfff645578f8b0be3a587b522e732a6caf.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 3     | 3       | 9     | 1.067  | 355.7   | 1.035     | 0.032         | `kernels/a4b6762fdd79b1f4fc3fee6c11679f5972e66090e25fcb70fd4134903717f80b.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 0.898  | 112.3   | 0.000     | 0.898         | `kernels/0460addcd58e652b99927bf77b43d2374a0217855fcca3485a6ef4f74d852de3.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.851  | 851.1   | 0.836     | 0.015         | `kernels/7a7685319e0e29a3ea76bc3c20cf852d729d9ff75ff5211f37280e0f7ba1163c.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 0.713  | 33.9    | 0.564     | 0.149         | `kernels/e56e4f83bb7102ee29c7e728f0aa0efbb0fcb8ec8514156f4d08a055d55ddf7f.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.412  | 411.5   | 0.401     | 0.011         | `kernels/c14838e3c1f5b6ea78b169207144e9451763975cafcf4bfcc72736d3be4a8a7f.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.326  | 108.6   | 0.303     | 0.023         | `kernels/35e4712c3e53c7f947415e83c65b176ba05180f279eba4974f8985931be71f61.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.235  | 235.1   | 0.226     | 0.009         | `kernels/f44d162c3156fe9be0af39662f1fe2ec97e540b91c6a55f47ce9b0064c7c55a8.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.139  | 46.3    | 0.081     | 0.057         | `kernels/bac076fec9bd5a8ceefe262c559ed83ea6970b5e3239632b00e9b68ad7b01d77.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.084  | 84.3    | 0.000     | 0.084         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.005  | 5.0     | 0.000     | 0.005         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 146.093 |
| GDN scan          | 4.514   |
| attention         | 0.898   |
| other             | 0.084   |
| replay copy/fill  | 0.005   |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                              | ms      |
| -------------------------------------- | ------- |
| submit ioctl                           | 142.559 |
| quantise                               | 0.871   |
| cache syncs (2 per call)               | 0.958   |
| dequantise                             | 1.231   |
| unaccounted in the call (ctypes/entry) | 0.474   |
| fused non-submit total                 | 3.534   |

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
