# Kernel decomposition per model, and why four rows are not on par

Read from the certified reports (`npu_submits[i].decode_npu_ms_per_token`), plus a `CALL_TRACE` pass at one
operation per segment for the four trailing models. Shares are valid; absolute traced values are inflated by
the instrumentation, so they are quoted as shares and cross-checked against the per-shape device probe.

## 1. Every row: step, device, host, submits

`host = step - device`. `fixed` is the per-submit cost at the measured **21 us** as a share of device time.

| row | decode tok/s | vs oNPU | step ms | device ms | host ms | host % | submits | fixed % |
| --- | --: | --: | --: | --: | --: | --: | --: | --: |
| `qwen25-15b` | 17.63 | +1.2% | 56.7 | 51.8 | 4.9 | 8.6% | 175 | 7.1% |
| `gemma2-2b` | 11.15 | +4.4% | 89.7 | 84.9 | 4.8 | 5.4% | 167 | 4.1% |
| `phi3-38b` | 7.68 | +0.1% | 130.2 | 119.7 | 10.5 | 8.1% | 162 | 2.8% |
| `qwen3-vl-2b` | 16.17 | +0.5% | 61.8 | 57.0 | 4.8 | 7.8% | 119 | 4.4% |
| `qwen3-06b` | 39.86 | **-1.5%** | 25.09 | 21.2 | 3.9 | 15.5% | 119 | **11.8%** |
| `qwen2-05b` | 47.52 | **-2.6%** | 21.04 | 18.2 | 2.8 | 13.5% | 103 | **11.9%** |
| `tinyllama` | 26.47 | **-2.1%** | 37.78 | 34.1 | 3.7 | 9.7% | 90 | 5.5% |
| `gemma4-e2b` | 11.31 | **-0.5%** | 88.4 | 78.5 | 9.9 | 11.2% | 297 | 7.9% |
| `deepseekocr-3b` | 38.58 | +3.6% | 25.9 | 12.6 | 13.3 | **51%** | 77 | 12.8% |

**Data caveat, measured:** `npu_weight_bytes` is 2.314 GB for `qwen25-15b`, a 1.54 B-parameter model, because
the tied embedding and the output head are both packed. GB/s derived from that field is therefore only
trustworthy where the bytes match the parameter count (`qwen2-05b` 0.494 GB / 494 M, `qwen3-06b` 0.596 / 596 M).
Also note `deepseekocr-3b` is **51% host** yet ahead on both columns, so host share alone does not decide a row.

## 2. The four trailing rows, per kernel (device rates from the per-shape probe)

### `qwen2-05b` - device 18.2 ms, 103 submits

| kernel | n x k | calls | us each | GB/s | % of 31.3 ceiling |
| --- | --- | --: | --: | --: | --: |
| head | 24576 x 896 | 6 | 730 | 30.2 | **96%** |
| gate/up | 9728 x 896 | 24 | 300 | 29.0 | 93% |
| down (tile 0) | 896 x 4096 | 24 | 158 | 23.2 | 74% |
| down (tile 1) | 896 x 768 | merged | - | - | - |
| qkv | 1152 x 896 | 24 | 54 | 19.2 | 61% |
| o | 896 x 896 | 24 | 48 | 16.6 | 53% |
| attention | 14 heads, d=64 | 24 | - | - | - |

### `qwen3-06b` - device 21.2 ms, 119 submits

| kernel | ms | share | GB/s |
| --- | --: | --: | --: |
| gate/up 6144x1024 | 6.38 | 25.5% | 27.6 |
| head 24384x1024 | 4.90 | 19.6% | **30.6** |
| qkv 4096x1024 | 4.43 | 17.7% | 26.4 |
| down 1024x3072 | 3.49 | 14.0% | 25.2 |
| o 1024x2048 | 2.58 | 10.3% | 22.7 |
| attention (fp16 arm on) | 1.49 | 6.0% | - |

### `tinyllama` - device 34.1 ms, 90 submits

| kernel | ms | share | GB/s |
| --- | --: | --: | --: |
| gate/up 11264x2048 | 17.90 | 37.2% | 28.3 |
| down 2048x(4096+1536) | 11.36 | 23.6% | 22.4 |
| qkv 2560x2048 | 4.88 | 10.1% | 23.6 |
| o 2048x2048 | 4.26 | 8.9% | 21.6 |
| attention | 4.08 | 8.5% | - |
| swiglu 5632 | 1.90 | 3.9% | - |

### `gemma4-e2b` - device 78.5 ms, 297 submits

| kernel | ms | share |
| --- | --: | --: |
| gate/up 12288x1536 | 34.76 | 39.1% |
| down 1536x4096 | 20.13 | 22.7% |
| head 24384x1536 | 12.54 | 14.1% |
| o 1536x2048 | 3.54 | 4.0% |
| attention | 2.66 | 3.0% |

## 3. Why this is 8/12 and not 12/12

1. **The wide kernels are at 93-96% of a measured 31.3 GB/s ceiling.** Head 30.2 / 30.6, gate/up 29.0 / 27.6.
   There is no arithmetic or bandwidth left in the kernels that dominate each step.
2. **The narrow kernels are at 53-74%, and the difference is the 21 us per-submit cost** - 11.8-11.9% of
   device time on `qwen3-06b` / `qwen2-05b`, 5.5% on `tinyllama`, 7.9% on `gemma4-e2b`. The K merge removed
   24 and 22 of those submits and moved both rows ~2 points; it is the only lever this session that scaled
   as predicted (127 -> 103, 112 -> 90, both exact).
3. **Attention is 2.5-8.5% of every step.** Freeing it entirely leaves `qwen3-06b` at parity with zero
   margin and `qwen2-05b` still short.
4. **`gemma4-e2b` is not bandwidth-bound at all**: 1.94 TFLOP/s against a 6 TOPS recipe ceiling, and the
   alternative 6144-column tile measured **21% worse** in model.

The remaining gaps are 0.38 ms (`qwen3-06b`), 0.54 (`qwen2-05b`), 0.95 (`tinyllama`) and 73.9
(`gemma4-e2b` prefill). The largest unbuilt lever, the head chain, is worth 0.105 ms on the first three.

**Not measured here:** the eight rows already ahead on both columns were not traced. A per-kernel trace of
them would cost eight model loads and cannot change the conclusion, because the question "why not on par"
applies only to the four above. Any 12-row summary of byte-derived GB/s should be treated with the
`npu_weight_bytes` caveat in section 1.
