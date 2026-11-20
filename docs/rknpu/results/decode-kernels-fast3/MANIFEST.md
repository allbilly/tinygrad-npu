# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 178.174 ms; instrument probe 1.793 ms (excluded); outside attributed calls 5.682 ms; source/count validation: PASS; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 44.935 | 774.7   | 44.137    | 0.799         | `kernels/9a73503456f41a40b8d5a0e3760deab1f1d2292737de1766b31a906a82d10ced.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 20.184 | 2018.4  | 19.953    | 0.230         | `kernels/34d4426f9e34a917e24783f19c8eaa6b14b85b097ccccfca5cf2f3d7a9e4f2d1.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 22    | 22      | 66    | 15.153 | 688.8   | 14.825    | 0.328         | `kernels/5c1dfe46de145b98425c203d89a39713919ca503e3731407a9f5993c2a78d4ae.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.942 | 411.8   | 11.643    | 0.298         | `kernels/570f21c858c131eaf6a6ecb93a6a287eeb7dcc942dcba192de44d29806318616.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.935 | 411.5   | 11.640    | 0.295         | `kernels/273bfc3f3537744751116af70bcce7ee0119a7adcafe6e128c7a14eae6cff353.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 21    | 21      | 63    | 8.784  | 418.3   | 8.487     | 0.297         | `kernels/bcddc0751893801f617475c448f1208d7dbb22305376dfc2b90619872ae462e4.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 21    | 21      | 63    | 7.483  | 356.3   | 7.251     | 0.232         | `kernels/ca9511a5c269d788f5ac45505be71c37efa2eee62913f44ec81f136c6c0b0213.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 5.968  | 852.6   | 5.855     | 0.113         | `kernels/e7b454dc079481d33624d42b60678bfd17c18f881e7bfacfdd96a0682dbea64b.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 5.944  | 247.7   | 0.000     | 5.944         | `kernels/f2d6006c933964b71432b22cfd5542884ab7bd5543c2f1aa119bf45d8a233716.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.633  | 772.2   | 4.550     | 0.083         | `kernels/320a8643d9c97b526a38436b71a5638448780cd95b6ae5210d08baa77f3d61cd.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.153  | 108.7   | 2.949     | 0.205         | `kernels/3ff429cc674a75899f57b04982951e785e476bd2506cdf5d447c19a300dce712.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 2.896  | 413.7   | 2.816     | 0.080         | `kernels/59ca394f2e31ae0c822bc5d833fa66b4c0381fecec09eb300f10f5ffa35ae1db.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 2.465  | 308.1   | 0.000     | 2.465         | `kernels/e986725194863c24f1c00150bf758057c4d1bba21c057889c7464dc5a61190f5.c` |
| `E_262144_4`                          | elementwise       | 8     | 0       | 0     | 2.052  | 256.5   | 0.000     | 2.052         | `kernels/5a8f1e229da3bb8df268f6ae5da2a022babf99c9f6d055f73ffb203cbcd58236.c` |
| `E_2_16_32_4`                         | elementwise       | 24    | 0       | 0     | 1.748  | 72.8    | 0.000     | 1.748         | `kernels/3337120d322dbc51490b875100aff4d2a1416d37014925290f2d885904d76f18.c` |
| `E_2_16_32_4`                         | elementwise       | 24    | 0       | 0     | 1.708  | 71.2    | 0.000     | 1.708         | `kernels/df250107b952a18f044f86a45c63dafd21371d8d42eeb2676025871d423f9c7b.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 1.688  | 70.3    | 0.000     | 1.688         | `kernels/0015136e3a44eb0f1bb74e26e0a5a1d7a1ab5057d4ac5fcbb7d41c13c5c63683.c` |
| `E_8_32_4_4`                          | elementwise       | 24    | 0       | 0     | 1.648  | 68.7    | 0.000     | 1.648         | `kernels/eb37309463b405b626f1f410b5207de03d5ede7dff793435bcc246401e109e2b.c` |
| `E_80_32_64_4`                        | elementwise       | 1     | 0       | 0     | 1.574  | 1574.1  | 0.000     | 1.574         | `kernels/1c99c9dd9da52ea356691d73e15300889f8e1c5adbc74b3e5bb9d8603715c08b.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 2     | 2       | 6     | 1.402  | 700.9   | 1.340     | 0.061         | `kernels/8aae0101e6bab2af5ad55d7412d88f8c6e327c538286e2e1ac684401ce6a21dd.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.249  | 416.3   | 1.209     | 0.040         | `kernels/5dee525c4d6183d2fa87a56cdda7aaaeb81986ed6b4b1af16ae285710f5dba90.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.232  | 410.7   | 1.201     | 0.031         | `kernels/750c1b8c1ef31a80cf5fe07a0162f7f12c374a686568943e2096277462bb41f2.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.230  | 410.1   | 1.200     | 0.030         | `kernels/f619926e93ddb0d206f9fe0d8589f6cfff645578f8b0be3a587b522e732a6caf.c` |
| `E_3072_3`                            | elementwise       | 32    | 0       | 0     | 1.077  | 33.7    | 0.000     | 1.077         | `kernels/982580b046523c8aa1f39b52decda38504e1792affd6d0f54e472552581a77cc.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 3     | 3       | 9     | 1.069  | 356.2   | 1.036     | 0.033         | `kernels/a4b6762fdd79b1f4fc3fee6c11679f5972e66090e25fcb70fd4134903717f80b.c` |
| `r_16_32_4`                           | reduce            | 24    | 0       | 0     | 0.918  | 38.3    | 0.000     | 0.918         | `kernels/66644656bd89b21c96bb5d847528ccaf535e7a159e849aacd5e650288728b02c.c` |
| `r_16_32_4`                           | reduce            | 24    | 0       | 0     | 0.890  | 37.1    | 0.000     | 0.890         | `kernels/2332036d52396c76e4c1c468e58982cf7b2268467023e53f17897d5d60d671d7.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.853  | 853.4   | 0.839     | 0.015         | `kernels/7a7685319e0e29a3ea76bc3c20cf852d729d9ff75ff5211f37280e0f7ba1163c.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 0.713  | 33.9    | 0.560     | 0.153         | `kernels/e56e4f83bb7102ee29c7e728f0aa0efbb0fcb8ec8514156f4d08a055d55ddf7f.c` |
| `E_8192_4`                            | elementwise       | 24    | 0       | 0     | 0.668  | 27.8    | 0.000     | 0.668         | `kernels/666d1f980439e1381c180c879d76fad0e3108ec1420c3d2b5c15e44ab877d714.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.413  | 413.3   | 0.402     | 0.011         | `kernels/c14838e3c1f5b6ea78b169207144e9451763975cafcf4bfcc72736d3be4a8a7f.c` |
| `E_62080_4`                           | elementwise       | 1     | 0       | 0     | 0.404  | 404.2   | 0.000     | 0.404         | `kernels/2ad2295c3f11f9f8d9e7f40ab1e7eff852a85560f09e9672052b163981d6f62e.c` |
| `E_16_64_4`                           | elementwise       | 8     | 0       | 0     | 0.394  | 49.3    | 0.000     | 0.394         | `kernels/b2b222c66485f2a7fbe23eab9137bd901eb844e54b25f14c695691cf6ce70f95.c` |
| `r_640_4_64_4`                        | reduce            | 1     | 0       | 0     | 0.350  | 349.7   | 0.000     | 0.350         | `kernels/9e5ca558c053c94ce75b389c2e1e652a38a5ce89401ff5fa5d88ce841ac0552f.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.331  | 110.4   | 0.307     | 0.024         | `kernels/35e4712c3e53c7f947415e83c65b176ba05180f279eba4974f8985931be71f61.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.232  | 232.2   | 0.223     | 0.009         | `kernels/f44d162c3156fe9be0af39662f1fe2ec97e540b91c6a55f47ce9b0064c7c55a8.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.140  | 46.7    | 0.082     | 0.058         | `kernels/bac076fec9bd5a8ceefe262c559ed83ea6970b5e3239632b00e9b68ad7b01d77.c` |
| `E_8192_3`                            | elementwise       | 24    | 0       | 0     | 0.125  | 5.2     | 0.000     | 0.125         | `kernels/f74d104515ab6c8120e4147e51b9afa7bcc7be74b56799599312bb1b25ceecbb.c` |
| `r_640_4`                             | reduce            | 32    | 0       | 0     | 0.116  | 3.6     | 0.000     | 0.116         | `kernels/47347fc46ba3dab1057dd28db2f3cf2de43a389ffdc5aea49002f8540881c519.c` |
| `E_8_4`                               | elementwise       | 24    | 0       | 0     | 0.111  | 4.6     | 0.000     | 0.111         | `kernels/def161bcbbb88ec3a1e22cb733d8d126838d8d11dfada975e767cecaedac28ae.c` |
| `r_32_32_4`                           | reduce            | 24    | 0       | 0     | 0.107  | 4.4     | 0.000     | 0.107         | `kernels/fa234532d7562fb8b0eb1cc29b21ac2c080501a4c9107c46ef59745cb4aa5186.c` |
| `r_640_4`                             | reduce            | 33    | 0       | 0     | 0.105  | 3.2     | 0.000     | 0.105         | `kernels/586cd301832c4dd267f2a362b8775732c0747dd9c2fcdabc931095d69060aea5.c` |
| `E_640_4`                             | elementwise       | 32    | 0       | 0     | 0.104  | 3.3     | 0.000     | 0.104         | `kernels/15dca9a91c997ae5eb7326cd819dffed95dd285a173d33ca2e623a6f2cbff0a7.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.085  | 84.6    | 0.000     | 0.085         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `E_640_4`                             | elementwise       | 32    | 0       | 0     | 0.082  | 2.6     | 0.000     | 0.082         | `kernels/825e029c7f8a4de324057a850e8b5bb465734ccc77e220493b81c1c19ec3b69c.c` |
| `E_640_4`                             | elementwise       | 24    | 0       | 0     | 0.079  | 3.3     | 0.000     | 0.079         | `kernels/eb5bdcf13d11fe2960baff4fef3149aab761bd22621d66e8e632d872eb506bca.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 0.074  | 3.1     | 0.000     | 0.074         | `kernels/101ca1860100ded6a03834fae341988c106b2f800b2dcebfddd56ebdd7e9dd26.c` |
| `E_4_32_2_4_2`                        | elementwise       | 8     | 0       | 0     | 0.045  | 5.6     | 0.000     | 0.045         | `kernels/44aa741d61ac005c57ffb473ab043959d73d3622fde8284140de72ac396aa042.c` |
| `E_8_4`                               | elementwise       | 24    | 0       | 0     | 0.039  | 1.6     | 0.000     | 0.039         | `kernels/4fb2a67eb5b2d0b7bce8f23477f70173a640b651d1ad6860dac8d574e33bb838.c` |
| `r_16_64_4`                           | reduce            | 8     | 0       | 0     | 0.038  | 4.7     | 0.000     | 0.038         | `kernels/4dc62408192e3c6334eb3cf3e56b2f5922c8ed713b277dfc49df9e648cf26e7e.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 0.038  | 1.6     | 0.000     | 0.038         | `kernels/6c199e1e9c51ecec65def131460c54eb7d92d9f275b22356e46651fec118f6b9.c` |
| `E_16_32_2_4`                         | elementwise       | 8     | 0       | 0     | 0.035  | 4.4     | 0.000     | 0.035         | `kernels/5d8c94ed21556ec5269656f43d2d1ef33b6dd0a22a99108d39711651b20ec7ba.c` |
| `E_640_4`                             | elementwise       | 9     | 0       | 0     | 0.031  | 3.4     | 0.000     | 0.031         | `kernels/d2fdaebb3aa105d2550ac8726cf93116336827c45fdf9154b1f27a6b431605f6.c` |
| `r_4_64_4`                            | reduce            | 8     | 0       | 0     | 0.014  | 1.8     | 0.000     | 0.014         | `kernels/f386b193e75fe029c95fb333cd6962bb1195ae7acb96d04d4e2cc11421b10980.c` |
| `E`                                   | elementwise       | 8     | 0       | 0     | 0.008  | 1.0     | 0.000     | 0.008         | `kernels/dffcbc260361fa76daf30690ebb70f5c1fda8549405fceb3ae991d041e997b89.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.005  | 5.0     | 0.000     | 0.005         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 145.931 |
| GDN scan          | 5.944   |
| attention         | 2.465   |
| elementwise       | 13.732  |
| reduce            | 2.537   |
| other             | 0.085   |
| replay copy/fill  | 0.005   |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                              | ms      |
| -------------------------------------- | ------- |
| submit ioctl                           | 142.506 |
| quantise                               | 0.874   |
| cache syncs (2 per call)               | 0.826   |
| dequantise                             | 1.236   |
| unaccounted in the call (ctypes/entry) | 0.489   |
| fused non-submit total                 | 3.425   |

