# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 261.445 ms; instrument probe 6.760 ms (excluded); outside attributed calls 16.670 ms; source/count validation: PASS; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 47.220 | 814.1   | 44.776    | 2.444         | `kernels/9a73503456f41a40b8d5a0e3760deab1f1d2292737de1766b31a906a82d10ced.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 20.908 | 2090.8  | 20.102    | 0.806         | `kernels/34d4426f9e34a917e24783f19c8eaa6b14b85b097ccccfca5cf2f3d7a9e4f2d1.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 22    | 22      | 66    | 16.071 | 730.5   | 15.081    | 0.990         | `kernels/5c1dfe46de145b98425c203d89a39713919ca503e3731407a9f5993c2a78d4ae.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 15.646 | 651.9   | 0.000     | 15.646        | `kernels/23f7002e5502414c17c9769163b7b4cea6f437af3d3805ca582bc611559ced2f.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 12.824 | 442.2   | 11.825    | 1.000         | `kernels/570f21c858c131eaf6a6ecb93a6a287eeb7dcc942dcba192de44d29806318616.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 12.819 | 442.0   | 11.829    | 0.990         | `kernels/273bfc3f3537744751116af70bcce7ee0119a7adcafe6e128c7a14eae6cff353.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 12.195 | 1524.3  | 0.000     | 12.195        | `kernels/8d5b669189f6bc4372ed5c6e910f0e7676bf9a6858d052889b5de90471d57d06.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 21    | 21      | 63    | 9.560  | 455.2   | 8.705     | 0.855         | `kernels/bcddc0751893801f617475c448f1208d7dbb22305376dfc2b90619872ae462e4.c` |
| `E_262144_4`                          | elementwise       | 8     | 0       | 0     | 8.895  | 1111.9  | 0.000     | 8.895         | `kernels/5a8f1e229da3bb8df268f6ae5da2a022babf99c9f6d055f73ffb203cbcd58236.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 21    | 21      | 63    | 8.064  | 384.0   | 7.423     | 0.642         | `kernels/ca9511a5c269d788f5ac45505be71c37efa2eee62913f44ec81f136c6c0b0213.c` |
| `E_8192_4`                            | elementwise       | 24    | 0       | 0     | 7.291  | 303.8   | 0.000     | 7.291         | `kernels/666d1f980439e1381c180c879d76fad0e3108ec1420c3d2b5c15e44ab877d714.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 6.276  | 896.6   | 5.894     | 0.382         | `kernels/e7b454dc079481d33624d42b60678bfd17c18f881e7bfacfdd96a0682dbea64b.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.897  | 816.2   | 4.621     | 0.276         | `kernels/320a8643d9c97b526a38436b71a5638448780cd95b6ae5210d08baa77f3d61cd.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 4.815  | 200.6   | 0.000     | 4.815         | `kernels/0015136e3a44eb0f1bb74e26e0a5a1d7a1ab5057d4ac5fcbb7d41c13c5c63683.c` |
| `E_8_32_4_4`                          | elementwise       | 24    | 0       | 0     | 4.802  | 200.1   | 0.000     | 4.802         | `kernels/eb37309463b405b626f1f410b5207de03d5ede7dff793435bcc246401e109e2b.c` |
| `E_2_16_32_4`                         | elementwise       | 24    | 0       | 0     | 4.797  | 199.9   | 0.000     | 4.797         | `kernels/3337120d322dbc51490b875100aff4d2a1416d37014925290f2d885904d76f18.c` |
| `E_2_16_32_4`                         | elementwise       | 24    | 0       | 0     | 4.700  | 195.8   | 0.000     | 4.700         | `kernels/df250107b952a18f044f86a45c63dafd21371d8d42eeb2676025871d423f9c7b.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.815  | 131.5   | 3.190     | 0.625         | `kernels/3ff429cc674a75899f57b04982951e785e476bd2506cdf5d447c19a300dce712.c` |
| `E_3072_3`                            | elementwise       | 32    | 0       | 0     | 3.582  | 112.0   | 0.000     | 3.582         | `kernels/982580b046523c8aa1f39b52decda38504e1792affd6d0f54e472552581a77cc.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 3.221  | 460.1   | 2.923     | 0.298         | `kernels/59ca394f2e31ae0c822bc5d833fa66b4c0381fecec09eb300f10f5ffa35ae1db.c` |
| `E_62080_4`                           | elementwise       | 1     | 0       | 0     | 2.600  | 2600.5  | 0.000     | 2.600         | `kernels/2ad2295c3f11f9f8d9e7f40ab1e7eff852a85560f09e9672052b163981d6f62e.c` |
| `r_16_32_4`                           | reduce            | 24    | 0       | 0     | 2.515  | 104.8   | 0.000     | 2.515         | `kernels/2332036d52396c76e4c1c468e58982cf7b2268467023e53f17897d5d60d671d7.c` |
| `r_16_32_4`                           | reduce            | 24    | 0       | 0     | 2.512  | 104.7   | 0.000     | 2.512         | `kernels/66644656bd89b21c96bb5d847528ccaf535e7a159e849aacd5e650288728b02c.c` |
| `E_80_32_64_4`                        | elementwise       | 1     | 0       | 0     | 1.564  | 1563.6  | 0.000     | 1.564         | `kernels/1c99c9dd9da52ea356691d73e15300889f8e1c5adbc74b3e5bb9d8603715c08b.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 2     | 2       | 6     | 1.486  | 742.9   | 1.354     | 0.131         | `kernels/8aae0101e6bab2af5ad55d7412d88f8c6e327c538286e2e1ac684401ce6a21dd.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.365  | 455.1   | 1.232     | 0.134         | `kernels/5dee525c4d6183d2fa87a56cdda7aaaeb81986ed6b4b1af16ae285710f5dba90.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.365  | 454.9   | 1.233     | 0.132         | `kernels/750c1b8c1ef31a80cf5fe07a0162f7f12c374a686568943e2096277462bb41f2.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.337  | 445.6   | 1.220     | 0.116         | `kernels/f619926e93ddb0d206f9fe0d8589f6cfff645578f8b0be3a587b522e732a6caf.c` |
| `E_16_64_4`                           | elementwise       | 8     | 0       | 0     | 1.233  | 154.2   | 0.000     | 1.233         | `kernels/b2b222c66485f2a7fbe23eab9137bd901eb844e54b25f14c695691cf6ce70f95.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 3     | 3       | 9     | 1.174  | 391.4   | 1.064     | 0.110         | `kernels/a4b6762fdd79b1f4fc3fee6c11679f5972e66090e25fcb70fd4134903717f80b.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 1.156  | 55.0    | 0.684     | 0.472         | `kernels/e56e4f83bb7102ee29c7e728f0aa0efbb0fcb8ec8514156f4d08a055d55ddf7f.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.902  | 902.4   | 0.855     | 0.048         | `kernels/7a7685319e0e29a3ea76bc3c20cf852d729d9ff75ff5211f37280e0f7ba1163c.c` |
| `E_640_4`                             | elementwise       | 32    | 0       | 0     | 0.761  | 23.8    | 0.000     | 0.761         | `kernels/825e029c7f8a4de324057a850e8b5bb465734ccc77e220493b81c1c19ec3b69c.c` |
| `E_640_4`                             | elementwise       | 32    | 0       | 0     | 0.473  | 14.8    | 0.000     | 0.473         | `kernels/15dca9a91c997ae5eb7326cd819dffed95dd285a173d33ca2e623a6f2cbff0a7.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.467  | 467.2   | 0.416     | 0.052         | `kernels/c14838e3c1f5b6ea78b169207144e9451763975cafcf4bfcc72736d3be4a8a7f.c` |
| `r_640_4`                             | reduce            | 32    | 0       | 0     | 0.457  | 14.3    | 0.000     | 0.457         | `kernels/47347fc46ba3dab1057dd28db2f3cf2de43a389ffdc5aea49002f8540881c519.c` |
| `E_8192_3`                            | elementwise       | 24    | 0       | 0     | 0.434  | 18.1    | 0.000     | 0.434         | `kernels/f74d104515ab6c8120e4147e51b9afa7bcc7be74b56799599312bb1b25ceecbb.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.395  | 131.6   | 0.322     | 0.073         | `kernels/35e4712c3e53c7f947415e83c65b176ba05180f279eba4974f8985931be71f61.c` |
| `r_640_4_64_4`                        | reduce            | 1     | 0       | 0     | 0.354  | 354.1   | 0.000     | 0.354         | `kernels/9e5ca558c053c94ce75b389c2e1e652a38a5ce89401ff5fa5d88ce841ac0552f.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.340  | 340.4   | 0.000     | 0.340         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.298  | 298.4   | 0.265     | 0.033         | `kernels/f44d162c3156fe9be0af39662f1fe2ec97e540b91c6a55f47ce9b0064c7c55a8.c` |
| `E_640_4`                             | elementwise       | 24    | 0       | 0     | 0.295  | 12.3    | 0.000     | 0.295         | `kernels/eb5bdcf13d11fe2960baff4fef3149aab761bd22621d66e8e632d872eb506bca.c` |
| `r_32_32_4`                           | reduce            | 24    | 0       | 0     | 0.291  | 12.1    | 0.000     | 0.291         | `kernels/fa234532d7562fb8b0eb1cc29b21ac2c080501a4c9107c46ef59745cb4aa5186.c` |
| `r_640_4`                             | reduce            | 33    | 0       | 0     | 0.287  | 8.7     | 0.000     | 0.287         | `kernels/586cd301832c4dd267f2a362b8775732c0747dd9c2fcdabc931095d69060aea5.c` |
| `E_8_4`                               | elementwise       | 24    | 0       | 0     | 0.284  | 11.8    | 0.000     | 0.284         | `kernels/def161bcbbb88ec3a1e22cb733d8d126838d8d11dfada975e767cecaedac28ae.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.251  | 83.5    | 0.118     | 0.132         | `kernels/bac076fec9bd5a8ceefe262c559ed83ea6970b5e3239632b00e9b68ad7b01d77.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 0.168  | 7.0     | 0.000     | 0.168         | `kernels/101ca1860100ded6a03834fae341988c106b2f800b2dcebfddd56ebdd7e9dd26.c` |
| `E_4_32_2_4_2`                        | elementwise       | 8     | 0       | 0     | 0.167  | 20.9    | 0.000     | 0.167         | `kernels/44aa741d61ac005c57ffb473ab043959d73d3622fde8284140de72ac396aa042.c` |
| `E_8_4`                               | elementwise       | 24    | 0       | 0     | 0.143  | 6.0     | 0.000     | 0.143         | `kernels/4fb2a67eb5b2d0b7bce8f23477f70173a640b651d1ad6860dac8d574e33bb838.c` |
| `E_16_32_2_4`                         | elementwise       | 8     | 0       | 0     | 0.125  | 15.6    | 0.000     | 0.125         | `kernels/5d8c94ed21556ec5269656f43d2d1ef33b6dd0a22a99108d39711651b20ec7ba.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 0.124  | 5.2     | 0.000     | 0.124         | `kernels/6c199e1e9c51ecec65def131460c54eb7d92d9f275b22356e46651fec118f6b9.c` |
| `E_640_4`                             | elementwise       | 9     | 0       | 0     | 0.110  | 12.2    | 0.000     | 0.110         | `kernels/d2fdaebb3aa105d2550ac8726cf93116336827c45fdf9154b1f27a6b431605f6.c` |
| `r_16_64_4`                           | reduce            | 8     | 0       | 0     | 0.110  | 13.7    | 0.000     | 0.110         | `kernels/4dc62408192e3c6334eb3cf3e56b2f5922c8ed713b277dfc49df9e648cf26e7e.c` |
| `r_4_64_4`                            | reduce            | 8     | 0       | 0     | 0.046  | 5.8     | 0.000     | 0.046         | `kernels/f386b193e75fe029c95fb333cd6962bb1195ae7acb96d04d4e2cc11421b10980.c` |
| `E`                                   | elementwise       | 8     | 0       | 0     | 0.024  | 3.1     | 0.000     | 0.024         | `kernels/dffcbc260361fa76daf30690ebb70f5c1fda8549405fceb3ae991d041e997b89.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.003  | 3.5     | 0.000     | 0.003         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 155.870 |
| GDN scan          | 15.646  |
| attention         | 12.195  |
| elementwise       | 47.388  |
| reduce            | 6.573   |
| other             | 0.340   |
| replay copy/fill  | 0.003   |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                              | ms      |
| -------------------------------------- | ------- |
| submit ioctl                           | 145.130 |
| quantise                               | 3.638   |
| cache syncs (2 per call)               | 2.292   |
| dequantise                             | 3.210   |
| unaccounted in the call (ctypes/entry) | 1.600   |
| fused non-submit total                 | 10.741  |

