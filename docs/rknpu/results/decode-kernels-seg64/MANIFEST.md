# Decode kernel capture

Instrumented one-call segments; not the shipped benchmark. `non-submit` is elapsed wall, not CPU time.

Wall 661.797 ms; instrument probe 1.643 ms (excluded); outside attributed calls 500.543 ms; source/count validation: FAIL; accounting within 2%: False.

| kernel                                | class             | calls | submits | tasks | ms     | µs/call | submit ms | non-submit ms | source                                                                       |
| ------------------------------------- | ----------------- | ----- | ------- | ----- | ------ | ------- | --------- | ------------- | ---------------------------------------------------------------------------- |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 58    | 58      | 174   | 46.197 | 796.5   | 45.423    | 0.774         | `kernels/7d3bd69da50291b942b4c1743dd08a3bb78cbf6881eb2d2d645f0faaeebd20c5.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 21    | 21      | 63    | 22.362 | 1064.8  | 21.863    | 0.498         | `kernels/8eb9be5d21e5c2411ca96389ac8ac87491d7901e35c56f32fd98fbf3f6be70f3.c` |
| `rockchip_linear_1_24576_2560`        | fused INT8 Linear | 10    | 10      | 30    | 20.846 | 2084.6  | 20.593    | 0.253         | `kernels/0ae5de09db015d5c46147d67b3fa7d1d61bad75476e8db690e5fa28b568ce453.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 12.090 | 416.9   | 11.799    | 0.291         | `kernels/a2635efb9f443be6d7a81bad219c3f08b15cb3abffe12920369805be1ca8ec02.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 29    | 29      | 87    | 12.082 | 416.6   | 11.787    | 0.295         | `kernels/753029f60aea74da894385eff3aa4707ca5f30a8ff814702876b1d8fe4906205.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 22    | 22      | 66    | 9.321  | 423.7   | 9.005     | 0.316         | `kernels/10016f851ac64000fa38ba360a512a05281b4bf640a41b4da907086b6be7b950.c` |
| `rockchip_scan_simd_1_32_1_128_128_1` | GDN scan          | 24    | 0       | 0     | 8.853  | 368.9   | 0.000     | 8.853         | `kernels/17c780db3a79a5afb36a8be5571363ef9e2ce038ebc518f141c0e9e4b67fe3eb.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 7     | 7       | 21    | 6.135  | 876.5   | 6.032     | 0.104         | `kernels/f31d3d1586c7bdcf08ad8d0abc98a2de34a30e7dd94d3a4f0e35d78f1caacdaa.c` |
| `rockchip_linear_1_9216_2560`         | fused INT8 Linear | 6     | 6       | 18    | 4.806  | 801.0   | 4.722     | 0.084         | `kernels/1404aed77a52964786319d1f014c927b802c4d35e3e68f073e1d82a779a37de7.c` |
| `rockchip_linear_1_12288_2560`        | fused INT8 Linear | 3     | 3       | 9     | 3.284  | 1094.6  | 3.172     | 0.111         | `kernels/e92160eb23eb5fa6cf4b84a8ae43141803ee8fbcd9084f8337082e7e28ed8c61.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 29    | 29      | 87    | 3.222  | 111.1   | 3.012     | 0.210         | `kernels/48b15c49200d72218db0d066cd2b52d70f45ce1f20ff17cfc6f3022bb8fcf15a.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 7     | 7       | 21    | 2.926  | 418.0   | 2.852     | 0.074         | `kernels/27aa1aa87504a44c026cff0541cbf1bda9b07e6e806a8a2db7d2cd435809f885.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.249  | 416.3   | 1.219     | 0.030         | `kernels/f08fb2bba20888ae8fd49ec3b3f03ab17b71bc1376b22e1cf17be756b0781e75.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 3     | 3       | 9     | 1.239  | 413.1   | 1.208     | 0.031         | `kernels/288996238bc47abe044a53fe258e075e44ca16b089fad517bf22bb9113ed6df3.c` |
| `rockchip_attn_1_512`                 | attention         | 8     | 0       | 0     | 0.971  | 121.3   | 0.000     | 0.971         | `kernels/d1b2b341e954b2500a2ef8d801ff3b48070b09994a3be7c63b4241e29f7eca7f.c` |
| `rockchip_linear_1_10240_2560`        | fused INT8 Linear | 1     | 1       | 3     | 0.900  | 899.8   | 0.886     | 0.014         | `kernels/5408e1ea971198c6391fe910ca5c321d368bef9ba12dd514cca35bbf6bd09c27.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 2     | 2       | 6     | 0.840  | 419.8   | 0.813     | 0.027         | `kernels/32651c75636fbb7e1ec928451b988da5ddcd094b5d5cf42453d8ccc88d5d95fe.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 21    | 21      | 21    | 0.726  | 34.6    | 0.571     | 0.155         | `kernels/9fc5ddf7b1c646a3c0d5ccab5270b94fd1105f0a41a276e9f375d4110d0dffe1.c` |
| `rockchip_linear_1_2560_4096`         | fused INT8 Linear | 1     | 1       | 3     | 0.420  | 419.7   | 0.410     | 0.010         | `kernels/996d9d0274af111b9e0c4328594f3dd948479f9a1225c0f150bf29d6292216c1.c` |
| `gdn_norm_gate_32_silu`               | other             | 24    | 0       | 0     | 0.360  | 15.0    | 0.000     | 0.360         | `kernels/c00d43bc68777e0b682aa18b9a32562601c0dd097c546bccb40c418c7d770416.c` |
| `rockchip_linear_1_2560_1024`         | fused INT8 Linear | 3     | 3       | 9     | 0.331  | 110.3   | 0.309     | 0.022         | `kernels/0b6acf0b6f011efb09f476cb30389fb63e4689cf8c56c755d412d6474457eb44.c` |
| `rockchip_linear_1_2560_2560`         | fused INT8 Linear | 1     | 1       | 3     | 0.253  | 252.9   | 0.244     | 0.009         | `kernels/87de0e83364b420c663575a63a449294c67c33288fe05c6008f8c625b0e824e9.c` |
| `rockchip_linear_1_64_2560`           | fused INT8 Linear | 3     | 3       | 3     | 0.105  | 35.1    | 0.083     | 0.023         | `kernels/2ab15ac998463a2f3a9083201885c4087d94efecc4a092d5cc2b0e291cd68a34.c` |
| `rockchip_argmax_1_248320`            | other             | 1     | 0       | 0     | 0.086  | 86.3    | 0.000     | 0.086         | `kernels/0a55f169f336aec95dc91a07292f095e6da000f11d247da6a99039582d8e7422.c` |
| `memcpy`                              | replay copy/fill  | 1     | 0       | 0     | 0.006  | 6.4     | 0.000     | 0.006         | inline libc                                                                  |

## Class rollup

| class             | ms      |
| ----------------- | ------- |
| fused INT8 Linear | 149.335 |
| GDN scan          | 8.853   |
| attention         | 0.971   |
| other             | 0.446   |
| replay copy/fill  | 0.006   |

## Inside the fused INT8 Linear (fused_stats deltas)

| component                              | ms      |
| -------------------------------------- | ------- |
| submit ioctl                           | 146.003 |
| quantise                               | 0.781   |
| cache syncs (2 per call)               | 0.895   |
| dequantise                             | 1.218   |
| unaccounted in the call (ctypes/entry) | 0.438   |
| fused non-submit total                 | 3.332   |

- E: no unique compiler-observed source
- E_1024_4: no unique compiler-observed source
- E_16_32_2_4: no unique compiler-observed source
- E_16_64_4: no unique compiler-observed source
- E_2_16_32_4: no unique compiler-observed source
- E_3072_3: no unique compiler-observed source
- E_32_4: no unique compiler-observed source
- E_4_32_2_4_2: no unique compiler-observed source
- E_62080_4: no unique compiler-observed source
- E_640_4: no unique compiler-observed source
- E_80_32_64_4: no unique compiler-observed source
- E_8192_3: no unique compiler-observed source
- E_8192_4: no unique compiler-observed source
- E_8_4: no unique compiler-observed source
- r_16_32_4: no unique compiler-observed source
- r_16_64_4: no unique compiler-observed source
- r_4_64_4: no unique compiler-observed source
- r_640_4: no unique compiler-observed source
- r_640_4_64_4: no unique compiler-observed source
- unexpected frozen-route submit count
