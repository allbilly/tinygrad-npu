# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 280.432 ms; instrument probe 7.801 ms (excluded); outside attributed calls 19.324 ms; source/count validation: PASS; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 47.325 | 816.0   | 44.563    | 2.762         | `kernels/9a73503456f41a40b8d5a0e3760deab1f1d2292737de1766b31a906a82d10ced.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 20.850 | 2085.0  | 20.062    | 0.788         | `kernels/34d4426f9e34a917e24783f19c8eaa6b14b85b097ccccfca5cf2f3d7a9e4f2d1.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 18.132 | 755.5   | 0.000     | 18.132        | `kernels/5d03b8d9493cee18467bae4ef448b3840582656a5f556fc00180789d0f219289.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 22    | 22      | 66    | 16.029 | 728.6   | 14.966    | 1.063         | `kernels/5c1dfe46de145b98425c203d89a39713919ca503e3731407a9f5993c2a78d4ae.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 13.678 | 1709.8  | 0.000     | 13.678        | `kernels/c6f958b1b3db8b28462a0245d3c33de713eee74c8e1bd9ec12e5f3257fc2c119.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 13.063 | 450.4   | 11.914    | 1.149         | `kernels/570f21c858c131eaf6a6ecb93a6a287eeb7dcc942dcba192de44d29806318616.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 13.022 | 449.1   | 11.896    | 1.127         | `kernels/273bfc3f3537744751116af70bcce7ee0119a7adcafe6e128c7a14eae6cff353.c` |
| `E_262144_4`                          | elementwise       | 8     | 0       | 0     | 9.921  | 1240.2  | 0.000     | 9.921         | `kernels/5a8f1e229da3bb8df268f6ae5da2a022babf99c9f6d055f73ffb203cbcd58236.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 21    | 21      | 63    | 9.545  | 454.5   | 8.636     | 0.909         | `kernels/bcddc0751893801f617475c448f1208d7dbb22305376dfc2b90619872ae462e4.c` |
| `E_8192_4`                            | elementwise       | 24    | 0       | 0     | 8.210  | 342.1   | 0.000     | 8.210         | `kernels/666d1f980439e1381c180c879d76fad0e3108ec1420c3d2b5c15e44ab877d714.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 21    | 21      | 63    | 8.162  | 388.7   | 7.402     | 0.760         | `kernels/ca9511a5c269d788f5ac45505be71c37efa2eee62913f44ec81f136c6c0b0213.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 6.255  | 893.6   | 5.906     | 0.349         | `kernels/e7b454dc079481d33624d42b60678bfd17c18f881e7bfacfdd96a0682dbea64b.c` |
| `E_2_16_32_4`                         | elementwise       | 24    | 0       | 0     | 5.429  | 226.2   | 0.000     | 5.429         | `kernels/3337120d322dbc51490b875100aff4d2a1416d37014925290f2d885904d76f18.c` |
| `E_8_32_4_4`                          | elementwise       | 24    | 0       | 0     | 5.378  | 224.1   | 0.000     | 5.378         | `kernels/eb37309463b405b626f1f410b5207de03d5ede7dff793435bcc246401e109e2b.c` |
| `E_2_16_32_4`                         | elementwise       | 24    | 0       | 0     | 5.297  | 220.7   | 0.000     | 5.297         | `kernels/df250107b952a18f044f86a45c63dafd21371d8d42eeb2676025871d423f9c7b.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 5.259  | 219.1   | 0.000     | 5.259         | `kernels/0015136e3a44eb0f1bb74e26e0a5a1d7a1ab5057d4ac5fcbb7d41c13c5c63683.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.874  | 812.3   | 4.598     | 0.276         | `kernels/320a8643d9c97b526a38436b71a5638448780cd95b6ae5210d08baa77f3d61cd.c` |
| `E_80_32_64_4`                        | elementwise       | 1     | 0       | 0     | 4.863  | 4863.5  | 0.000     | 4.863         | `kernels/1c99c9dd9da52ea356691d73e15300889f8e1c5adbc74b3e5bb9d8603715c08b.c` |
| `E_3072_3`                            | elementwise       | 32    | 0       | 0     | 3.977  | 124.3   | 0.000     | 3.977         | `kernels/982580b046523c8aa1f39b52decda38504e1792affd6d0f54e472552581a77cc.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.911  | 134.8   | 3.197     | 0.714         | `kernels/3ff429cc674a75899f57b04982951e785e476bd2506cdf5d447c19a300dce712.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 3.232  | 461.7   | 2.901     | 0.331         | `kernels/59ca394f2e31ae0c822bc5d833fa66b4c0381fecec09eb300f10f5ffa35ae1db.c` |
| `r_16_32_4`                           | reduce            | 24    | 0       | 0     | 2.807  | 116.9   | 0.000     | 2.807         | `kernels/2332036d52396c76e4c1c468e58982cf7b2268467023e53f17897d5d60d671d7.c` |
| `r_16_32_4`                           | reduce            | 24    | 0       | 0     | 2.774  | 115.6   | 0.000     | 2.774         | `kernels/66644656bd89b21c96bb5d847528ccaf535e7a159e849aacd5e650288728b02c.c` |
| `E_62080_4`                           | elementwise       | 1     | 0       | 0     | 2.605  | 2604.5  | 0.000     | 2.605         | `kernels/2ad2295c3f11f9f8d9e7f40ab1e7eff852a85560f09e9672052b163981d6f62e.c` |
| `r_640_4_64_4`                        | reduce            | 1     | 0       | 0     | 1.938  | 1937.5  | 0.000     | 1.938         | `kernels/9e5ca558c053c94ce75b389c2e1e652a38a5ce89401ff5fa5d88ce841ac0552f.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 2     | 2       | 6     | 1.515  | 757.6   | 1.380     | 0.135         | `kernels/8aae0101e6bab2af5ad55d7412d88f8c6e327c538286e2e1ac684401ce6a21dd.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.377  | 459.0   | 1.243     | 0.134         | `kernels/5dee525c4d6183d2fa87a56cdda7aaaeb81986ed6b4b1af16ae285710f5dba90.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.353  | 450.9   | 1.231     | 0.121         | `kernels/750c1b8c1ef31a80cf5fe07a0162f7f12c374a686568943e2096277462bb41f2.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.348  | 449.4   | 1.229     | 0.119         | `kernels/f619926e93ddb0d206f9fe0d8589f6cfff645578f8b0be3a587b522e732a6caf.c` |
| `E_16_64_4`                           | elementwise       | 8     | 0       | 0     | 1.327  | 165.9   | 0.000     | 1.327         | `kernels/b2b222c66485f2a7fbe23eab9137bd901eb844e54b25f14c695691cf6ce70f95.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 1.315  | 62.6    | 0.732     | 0.584         | `kernels/e56e4f83bb7102ee29c7e728f0aa0efbb0fcb8ec8514156f4d08a055d55ddf7f.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 3     | 3       | 9     | 1.174  | 391.4   | 1.063     | 0.111         | `kernels/a4b6762fdd79b1f4fc3fee6c11679f5972e66090e25fcb70fd4134903717f80b.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.890  | 889.6   | 0.841     | 0.048         | `kernels/7a7685319e0e29a3ea76bc3c20cf852d729d9ff75ff5211f37280e0f7ba1163c.c` |
| `E_640_4`                             | elementwise       | 32    | 0       | 0     | 0.747  | 23.3    | 0.000     | 0.747         | `kernels/825e029c7f8a4de324057a850e8b5bb465734ccc77e220493b81c1c19ec3b69c.c` |
| `E_640_4`                             | elementwise       | 32    | 0       | 0     | 0.535  | 16.7    | 0.000     | 0.535         | `kernels/15dca9a91c997ae5eb7326cd819dffed95dd285a173d33ca2e623a6f2cbff0a7.c` |
| `E_8192_3`                            | elementwise       | 24    | 0       | 0     | 0.505  | 21.0    | 0.000     | 0.505         | `kernels/f74d104515ab6c8120e4147e51b9afa7bcc7be74b56799599312bb1b25ceecbb.c` |
| `r_640_4`                             | reduce            | 32    | 0       | 0     | 0.501  | 15.7    | 0.000     | 0.501         | `kernels/47347fc46ba3dab1057dd28db2f3cf2de43a389ffdc5aea49002f8540881c519.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.459  | 459.4   | 0.411     | 0.048         | `kernels/c14838e3c1f5b6ea78b169207144e9451763975cafcf4bfcc72736d3be4a8a7f.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.406  | 135.4   | 0.332     | 0.075         | `kernels/35e4712c3e53c7f947415e83c65b176ba05180f279eba4974f8985931be71f61.c` |
| `E_640_4`                             | elementwise       | 24    | 0       | 0     | 0.356  | 14.8    | 0.000     | 0.356         | `kernels/eb5bdcf13d11fe2960baff4fef3149aab761bd22621d66e8e632d872eb506bca.c` |
| `r_640_4`                             | reduce            | 33    | 0       | 0     | 0.336  | 10.2    | 0.000     | 0.336         | `kernels/586cd301832c4dd267f2a362b8775732c0747dd9c2fcdabc931095d69060aea5.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.335  | 335.1   | 0.000     | 0.335         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `r_32_32_4`                           | reduce            | 24    | 0       | 0     | 0.334  | 13.9    | 0.000     | 0.334         | `kernels/fa234532d7562fb8b0eb1cc29b21ac2c080501a4c9107c46ef59745cb4aa5186.c` |
| `E_8_4`                               | elementwise       | 24    | 0       | 0     | 0.324  | 13.5    | 0.000     | 0.324         | `kernels/def161bcbbb88ec3a1e22cb733d8d126838d8d11dfada975e767cecaedac28ae.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.272  | 272.1   | 0.239     | 0.033         | `kernels/f44d162c3156fe9be0af39662f1fe2ec97e540b91c6a55f47ce9b0064c7c55a8.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.241  | 80.4    | 0.106     | 0.135         | `kernels/bac076fec9bd5a8ceefe262c559ed83ea6970b5e3239632b00e9b68ad7b01d77.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 0.192  | 8.0     | 0.000     | 0.192         | `kernels/101ca1860100ded6a03834fae341988c106b2f800b2dcebfddd56ebdd7e9dd26.c` |
| `E_4_32_2_4_2`                        | elementwise       | 8     | 0       | 0     | 0.168  | 21.0    | 0.000     | 0.168         | `kernels/44aa741d61ac005c57ffb473ab043959d73d3622fde8284140de72ac396aa042.c` |
| `E_8_4`                               | elementwise       | 24    | 0       | 0     | 0.150  | 6.2     | 0.000     | 0.150         | `kernels/4fb2a67eb5b2d0b7bce8f23477f70173a640b651d1ad6860dac8d574e33bb838.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 0.142  | 5.9     | 0.000     | 0.142         | `kernels/6c199e1e9c51ecec65def131460c54eb7d92d9f275b22356e46651fec118f6b9.c` |
| `E_16_32_2_4`                         | elementwise       | 8     | 0       | 0     | 0.139  | 17.4    | 0.000     | 0.139         | `kernels/5d8c94ed21556ec5269656f43d2d1ef33b6dd0a22a99108d39711651b20ec7ba.c` |
| `E_640_4`                             | elementwise       | 9     | 0       | 0     | 0.122  | 13.6    | 0.000     | 0.122         | `kernels/d2fdaebb3aa105d2550ac8726cf93116336827c45fdf9154b1f27a6b431605f6.c` |
| `r_16_64_4`                           | reduce            | 8     | 0       | 0     | 0.119  | 14.9    | 0.000     | 0.119         | `kernels/4dc62408192e3c6334eb3cf3e56b2f5922c8ed713b277dfc49df9e648cf26e7e.c` |
| `r_4_64_4`                            | reduce            | 8     | 0       | 0     | 0.050  | 6.3     | 0.000     | 0.050         | `kernels/f386b193e75fe029c95fb333cd6962bb1195ae7acb96d04d4e2cc11421b10980.c` |
| `E`                                   | elementwise       | 8     | 0       | 0     | 0.028  | 3.5     | 0.000     | 0.028         | `kernels/dffcbc260361fa76daf30690ebb70f5c1fda8549405fceb3ae991d041e997b89.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.008  | 7.6     | 0.000     | 0.008         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 156.621 |
| GDN scan          | 18.132  |
| attention         | 13.678  |
| elementwise       | 55.675  |
| reduce            | 8.859   |
| other             | 0.335   |
| replay copy/fill  | 0.008   |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                        | ms      |
| -------------------------------- | ------- |
| submit ioctl                     | 144.847 |
| quantise                         | 4.202   |
| cache syncs (2 per call)         | 2.302   |
| dequantise                       | 3.469   |
| kernel CPU (non-submit residual) | 1.800   |
| fused non-submit total           | 11.773  |

