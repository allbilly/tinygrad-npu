# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 383.923 ms; instrument probe 1.534 ms (excluded); outside attributed calls 231.188 ms; source/count validation: FAIL; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 44.790 | 772.2   | 44.027    | 0.763         | `kernels/7d3bd69da50291b942b4c1743dd08a3bb78cbf6881eb2d2d645f0faaeebd20c5.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 21    | 21      | 63    | 21.657 | 1031.3  | 21.150    | 0.507         | `kernels/8eb9be5d21e5c2411ca96389ac8ac87491d7901e35c56f32fd98fbf3f6be70f3.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 20.296 | 2029.6  | 20.042    | 0.255         | `kernels/0ae5de09db015d5c46147d67b3fa7d1d61bad75476e8db690e5fa28b568ce453.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.947 | 412.0   | 11.660    | 0.287         | `kernels/753029f60aea74da894385eff3aa4707ca5f30a8ff814702876b1d8fe4906205.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 11.941 | 411.7   | 11.652    | 0.288         | `kernels/a2635efb9f443be6d7a81bad219c3f08b15cb3abffe12920369805be1ca8ec02.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 22    | 22      | 66    | 9.237  | 419.9   | 8.931     | 0.306         | `kernels/10016f851ac64000fa38ba360a512a05281b4bf640a41b4da907086b6be7b950.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 5.969  | 852.8   | 5.853     | 0.116         | `kernels/f31d3d1586c7bdcf08ad8d0abc98a2de34a30e7dd94d3a4f0e35d78f1caacdaa.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.680  | 780.0   | 4.596     | 0.084         | `kernels/1404aed77a52964786319d1f014c927b802c4d35e3e68f073e1d82a779a37de7.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 4.376  | 182.3   | 0.000     | 4.376         | `kernels/dc2b4b8732777c8fce21ef04241e4e79c27f01eb3bb11df76fd8585897698fa7.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.149  | 108.6   | 2.946     | 0.204         | `kernels/48b15c49200d72218db0d066cd2b52d70f45ce1f20ff17cfc6f3022bb8fcf15a.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 3     | 3       | 9     | 3.136  | 1045.4  | 3.019     | 0.117         | `kernels/e92160eb23eb5fa6cf4b84a8ae43141803ee8fbcd9084f8337082e7e28ed8c61.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 2.889  | 412.7   | 2.815     | 0.074         | `kernels/27aa1aa87504a44c026cff0541cbf1bda9b07e6e806a8a2db7d2cd435809f885.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.233  | 411.1   | 1.202     | 0.032         | `kernels/f08fb2bba20888ae8fd49ec3b3f03ab17b71bc1376b22e1cf17be756b0781e75.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.233  | 411.0   | 1.202     | 0.031         | `kernels/288996238bc47abe044a53fe258e075e44ca16b089fad517bf22bb9113ed6df3.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 1.116  | 139.5   | 0.000     | 1.116         | `kernels/8b3d806c6a767278ec05374ff96e4f0c3972a5bf8cf02443499bbcc2802c6de6.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.846  | 845.5   | 0.830     | 0.015         | `kernels/5408e1ea971198c6391fe910ca5c321d368bef9ba12dd514cca35bbf6bd09c27.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 2     | 2       | 6     | 0.839  | 419.6   | 0.810     | 0.029         | `kernels/32651c75636fbb7e1ec928451b988da5ddcd094b5d5cf42453d8ccc88d5d95fe.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 0.703  | 33.5    | 0.559     | 0.144         | `kernels/9fc5ddf7b1c646a3c0d5ccab5270b94fd1105f0a41a276e9f375d4110d0dffe1.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.409  | 408.6   | 0.398     | 0.010         | `kernels/996d9d0274af111b9e0c4328594f3dd948479f9a1225c0f150bf29d6292216c1.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.325  | 108.4   | 0.303     | 0.022         | `kernels/0b6acf0b6f011efb09f476cb30389fb63e4689cf8c56c755d412d6474457eb44.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.237  | 236.8   | 0.226     | 0.010         | `kernels/87de0e83364b420c663575a63a449294c67c33288fe05c6008f8c625b0e824e9.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.103  | 34.2    | 0.080     | 0.022         | `kernels/2ab15ac998463a2f3a9083201885c4087d94efecc4a092d5cc2b0e291cd68a34.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.085  | 85.5    | 0.000     | 0.085         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.004  | 3.8     | 0.000     | 0.004         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 145.619 |
| GDN scan          | 4.376   |
| attention         | 1.116   |
| other             | 0.085   |
| replay copy/fill  | 0.004   |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                              | ms      |
| -------------------------------------- | ------- |
| submit ioctl                           | 142.302 |
| quantise                               | 0.780   |
| cache syncs (2 per call)               | 0.911   |
| dequantise                             | 1.205   |
| unaccounted in the call (ctypes/entry) | 0.421   |
| fused non-submit total                 | 3.317   |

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
