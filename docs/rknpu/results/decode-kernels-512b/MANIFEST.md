# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 287.573 ms; outside attributed calls 27.063 ms; source/count validation: PASS; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 49.256 | 849.2   | 46.319    | 2.936         | `kernels/8688382fd51a0227aa4365e62aebbf8c906df25ae5a875cebe6f8fd74caceaa5.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 21.335 | 2133.5  | 20.517    | 0.818         | `kernels/7043dcda318e1350697d72a5916d46bb2f190e077c2070f9c51f94c907a7df58.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 17.854 | 743.9   | 0.000     | 17.854        | `kernels/2445762394005414d8f3ed0e563830a7643cad2be1139a57900697c3779109cc.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 22    | 22      | 66    | 16.539 | 751.8   | 15.429    | 1.110         | `kernels/1712abc97093e5455b9da11d54cdb3f0ef89625799d8acfbde957a636eccfbbc.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 13.977 | 1747.2  | 0.000     | 13.977        | `kernels/189e26823f453e7f8f9cd74379de5d6888eeaece75013bc43b1f3c5f77a45cd2.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 13.821 | 476.6   | 12.610    | 1.211         | `kernels/92a08d65677686934e707f32dc2239dc3a607110648ec78c87ec5cff698ec2fe.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 13.228 | 456.2   | 12.066    | 1.162         | `kernels/b60e19f2277a2e9672babfae6efce3f15c16cb2789db1ce83b3380a2cbbf3dd8.c` |
| `E_262144_4`                          | elementwise       | 8     | 0       | 0     | 10.051 | 1256.4  | 0.000     | 10.051        | `kernels/5a8f1e229da3bb8df268f6ae5da2a022babf99c9f6d055f73ffb203cbcd58236.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 21    | 21      | 63    | 9.926  | 472.7   | 8.929     | 0.997         | `kernels/fbc2dcd79955976f987555232a93592ade51294f87b2339d6c61f6d921b6c878.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 21    | 21      | 63    | 8.400  | 400.0   | 7.632     | 0.768         | `kernels/66f40eaea81d772b955e940e6d3a00ffea34395e8857c06dc2068615d3d18584.c` |
| `E_8192_4`                            | elementwise       | 24    | 0       | 0     | 7.800  | 325.0   | 0.000     | 7.800         | `kernels/666d1f980439e1381c180c879d76fad0e3108ec1420c3d2b5c15e44ab877d714.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 6.480  | 925.7   | 6.110     | 0.370         | `kernels/cade2336588a6946555a5e64ef9b8c45b6fbfc1f6797e39bb5a9373ee031a390.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 5.480  | 228.3   | 0.000     | 5.480         | `kernels/0015136e3a44eb0f1bb74e26e0a5a1d7a1ab5057d4ac5fcbb7d41c13c5c63683.c` |
| `E_8_32_4_4`                          | elementwise       | 24    | 0       | 0     | 5.469  | 227.9   | 0.000     | 5.469         | `kernels/eb37309463b405b626f1f410b5207de03d5ede7dff793435bcc246401e109e2b.c` |
| `E_2_16_32_4`                         | elementwise       | 24    | 0       | 0     | 5.438  | 226.6   | 0.000     | 5.438         | `kernels/3337120d322dbc51490b875100aff4d2a1416d37014925290f2d885904d76f18.c` |
| `E_2_16_32_4`                         | elementwise       | 24    | 0       | 0     | 5.310  | 221.3   | 0.000     | 5.310         | `kernels/df250107b952a18f044f86a45c63dafd21371d8d42eeb2676025871d423f9c7b.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.999  | 833.2   | 4.702     | 0.297         | `kernels/b87210d96e61c253b029faa1e01f78b16a1fa682b984cd55ce3e13745a2fdf31.c` |
| `E_80_32_64_4`                        | elementwise       | 1     | 0       | 0     | 4.894  | 4894.1  | 0.000     | 4.894         | `kernels/1c99c9dd9da52ea356691d73e15300889f8e1c5adbc74b3e5bb9d8603715c08b.c` |
| `E_3072_3`                            | elementwise       | 32    | 0       | 0     | 4.102  | 128.2   | 0.000     | 4.102         | `kernels/982580b046523c8aa1f39b52decda38504e1792affd6d0f54e472552581a77cc.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.974  | 137.0   | 3.245     | 0.729         | `kernels/9972d935f0ed78f91e73b00d1c30a9333ca667dc25a1cd52d9666db54cc33419.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 3.446  | 492.3   | 3.057     | 0.389         | `kernels/dceb831f57007f148950626e8c7887b3441bb2429e932ea60d3711167674b05f.c` |
| `r_16_32_4`                           | reduce            | 24    | 0       | 0     | 2.876  | 119.8   | 0.000     | 2.876         | `kernels/2332036d52396c76e4c1c468e58982cf7b2268467023e53f17897d5d60d671d7.c` |
| `r_16_32_4`                           | reduce            | 24    | 0       | 0     | 2.832  | 118.0   | 0.000     | 2.832         | `kernels/66644656bd89b21c96bb5d847528ccaf535e7a159e849aacd5e650288728b02c.c` |
| `r_640_4_64_4`                        | reduce            | 1     | 0       | 0     | 2.651  | 2650.6  | 0.000     | 2.651         | `kernels/9e5ca558c053c94ce75b389c2e1e652a38a5ce89401ff5fa5d88ce841ac0552f.c` |
| `E_62080_4`                           | elementwise       | 1     | 0       | 0     | 2.618  | 2617.7  | 0.000     | 2.618         | `kernels/2ad2295c3f11f9f8d9e7f40ab1e7eff852a85560f09e9672052b163981d6f62e.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.708  | 569.3   | 1.581     | 0.127         | `kernels/3efe91e8eddd5d39270b5b253e4014481d6e6296ee7b482171f68ff9d5b3bc4e.c` |
| `rockchip_linear_1_8192_2560`         | fused INT8 Linear | 2     | 2       | 6     | 1.534  | 766.8   | 1.395     | 0.138         | `kernels/ae0ac59675af46bc90e8b625dd3f2b8145772f1ca0be52cc0cb66e43abe4bdf4.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.413  | 470.8   | 1.269     | 0.143         | `kernels/1d10c65f102374f0fbec47a9fd3dc19bfc3a7699a208355cac0cc98a9b7f8046.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.382  | 460.7   | 1.258     | 0.125         | `kernels/b1d98bdeb62110ba637434eecb6a6b4ea8c1557c2e6007be3960757e20d91309.c` |
| `E_16_64_4`                           | elementwise       | 8     | 0       | 0     | 1.368  | 171.0   | 0.000     | 1.368         | `kernels/b2b222c66485f2a7fbe23eab9137bd901eb844e54b25f14c695691cf6ce70f95.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 1.349  | 64.2    | 0.750     | 0.599         | `kernels/511d26dc348c86d220b6326c29b3ede1dbb186f058ad1cb27e84117bcc15350a.c` |
| `rockchip_linear_1_4096_2560`         | fused INT8 Linear | 3     | 3       | 9     | 1.186  | 395.3   | 1.077     | 0.108         | `kernels/194782f90fc57d28c50fff14f19fd903650031680b6b1553e91e88478f0e7256.c` |
| `E_640_4`                             | elementwise       | 32    | 0       | 0     | 0.990  | 30.9    | 0.000     | 0.990         | `kernels/825e029c7f8a4de324057a850e8b5bb465734ccc77e220493b81c1c19ec3b69c.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.924  | 924.3   | 0.876     | 0.048         | `kernels/be4c2a66d513ac968e9181b89f768f3b246a349ca93a6048d1627fe4a5b61961.c` |
| `E_640_4`                             | elementwise       | 32    | 0       | 0     | 0.551  | 17.2    | 0.000     | 0.551         | `kernels/15dca9a91c997ae5eb7326cd819dffed95dd285a173d33ca2e623a6f2cbff0a7.c` |
| `E_8192_3`                            | elementwise       | 24    | 0       | 0     | 0.547  | 22.8    | 0.000     | 0.547         | `kernels/f74d104515ab6c8120e4147e51b9afa7bcc7be74b56799599312bb1b25ceecbb.c` |
| `r_640_4`                             | reduce            | 32    | 0       | 0     | 0.535  | 16.7    | 0.000     | 0.535         | `kernels/47347fc46ba3dab1057dd28db2f3cf2de43a389ffdc5aea49002f8540881c519.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.475  | 474.5   | 0.421     | 0.053         | `kernels/6f9a1ad149b6055467c61c0ef6f477528f28d96268d79606614b8d67214c3a01.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.412  | 137.4   | 0.336     | 0.076         | `kernels/b3963ac07d1494ef5a2ecdfbcbf679a0593cf7b2f541875eae2ed5619531bd7f.c` |
| `E_640_4`                             | elementwise       | 24    | 0       | 0     | 0.364  | 15.2    | 0.000     | 0.364         | `kernels/eb5bdcf13d11fe2960baff4fef3149aab761bd22621d66e8e632d872eb506bca.c` |
| `r_640_4`                             | reduce            | 33    | 0       | 0     | 0.345  | 10.4    | 0.000     | 0.345         | `kernels/586cd301832c4dd267f2a362b8775732c0747dd9c2fcdabc931095d69060aea5.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.340  | 340.1   | 0.000     | 0.340         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `r_32_32_4`                           | reduce            | 24    | 0       | 0     | 0.339  | 14.1    | 0.000     | 0.339         | `kernels/fa234532d7562fb8b0eb1cc29b21ac2c080501a4c9107c46ef59745cb4aa5186.c` |
| `E_8_4`                               | elementwise       | 24    | 0       | 0     | 0.332  | 13.8    | 0.000     | 0.332         | `kernels/def161bcbbb88ec3a1e22cb733d8d126838d8d11dfada975e767cecaedac28ae.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.271  | 270.7   | 0.237     | 0.034         | `kernels/210471b1316f4645025463a26f42eb16a34fe4c8f0c10274cc1918cd7a5a2b3e.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.238  | 79.2    | 0.105     | 0.133         | `kernels/ba1f4f3afe0e57e68f67a40d60ee616f08c633ccdbdc746d5d6b7d2c81c136d9.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 0.199  | 8.3     | 0.000     | 0.199         | `kernels/101ca1860100ded6a03834fae341988c106b2f800b2dcebfddd56ebdd7e9dd26.c` |
| `E_4_32_2_4_2`                        | elementwise       | 8     | 0       | 0     | 0.171  | 21.4    | 0.000     | 0.171         | `kernels/44aa741d61ac005c57ffb473ab043959d73d3622fde8284140de72ac396aa042.c` |
| `E_8_4`                               | elementwise       | 24    | 0       | 0     | 0.158  | 6.6     | 0.000     | 0.158         | `kernels/4fb2a67eb5b2d0b7bce8f23477f70173a640b651d1ad6860dac8d574e33bb838.c` |
| `E_1024_4`                            | elementwise       | 24    | 0       | 0     | 0.146  | 6.1     | 0.000     | 0.146         | `kernels/6c199e1e9c51ecec65def131460c54eb7d92d9f275b22356e46651fec118f6b9.c` |
| `E_16_32_2_4`                         | elementwise       | 8     | 0       | 0     | 0.142  | 17.7    | 0.000     | 0.142         | `kernels/5d8c94ed21556ec5269656f43d2d1ef33b6dd0a22a99108d39711651b20ec7ba.c` |
| `r_16_64_4`                           | reduce            | 8     | 0       | 0     | 0.124  | 15.5    | 0.000     | 0.124         | `kernels/4dc62408192e3c6334eb3cf3e56b2f5922c8ed713b277dfc49df9e648cf26e7e.c` |
| `E_640_4`                             | elementwise       | 9     | 0       | 0     | 0.122  | 13.5    | 0.000     | 0.122         | `kernels/d2fdaebb3aa105d2550ac8726cf93116336827c45fdf9154b1f27a6b431605f6.c` |
| `r_4_64_4`                            | reduce            | 8     | 0       | 0     | 0.052  | 6.5     | 0.000     | 0.052         | `kernels/f386b193e75fe029c95fb333cd6962bb1195ae7acb96d04d4e2cc11421b10980.c` |
| `E`                                   | elementwise       | 8     | 0       | 0     | 0.028  | 3.5     | 0.000     | 0.028         | `kernels/dffcbc260361fa76daf30690ebb70f5c1fda8549405fceb3ae991d041e997b89.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.011  | 11.4    | 0.000     | 0.011         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 162.295 |
| GDN scan          | 17.854  |
| attention         | 13.977  |
| elementwise       | 56.279  |
| reduce            | 9.753   |
| other             | 0.340   |
| replay copy/fill  | 0.011   |

