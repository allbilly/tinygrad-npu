# The 12 benchmark models on this tree

The reference's own table (`~/oNPU/benchmark.md`, rows 1-12) is the target set. This tracks which of
them this tree can run, what it measures, and which lever moved it. Protocol: 128-token prompt, 63
decode intervals, context 512, pinned clocks (NPU 1 GHz, DDR 2112 MHz, CPU4/6 2256000), affinity
[4,5,6,7], 3 warm-ups + 3 trials.

| # | model | ours prefill | ours decode | reference prefill | reference decode | state |
| --- | --- | --: | --: | --: | --: | --- |
| 2 | Qwen3.5-4B | — (not retimed) | **151.79 ms/tok** (6.59 tok/s) | 1263.09 ms | 6.48 tok/s | decode ahead |
| 4 | Qwen3.5-0.8B | **356.71 ms** | **31.154 tok/s** | 427.96 ms | 30.94 tok/s | **both ahead** |
| 5 | Qwen3.5-2B | **467.6 ms** | **14.53 tok/s** | 544.88 ms | 14.39 tok/s | both ahead (published; parity vs reproduced 478.85/14.53) |
| 12 | Gemma2-2B | **505.49 ms** | **11.077 tok/s** | 543.21 ms | 10.68 tok/s | **both ahead** |
| 8 | Qwen3-VL-2B | **355.24 ms** | 15.899 tok/s | 361.86 ms | 16.08 tok/s | prefill ahead, decode -1.1% |
| 7 | DeepSeekOCR-3B | crash | crash | 617.63 ms | 37.24 tok/s | **not runnable**: `UOp verification failed on Ops.EXPAND` |
| 6 | Gemma4-E2B | loader reject | — | 479.08 ms | 11.37 tok/s | `KeyError: gemma4.ple.layers` |
| 10 | Phi3-3.8B | loader reject | — | 748.45 ms | 7.68 tok/s | `KeyError: blk.0.ffn_gate.weight` |
| 1,3,9,11 | Qwen3-0.6B, Qwen2.5-1.5B, TinyLlama-1.1B, Qwen2-0.5B | — | — | — | — | **not on disk** |

Of 19 GGUF checkpoints present, 8 load and 6 of those run; the loader rejects ChatGLM3 (ffn_gate),
Gemma3n/Gemma4 (`ple.layers`), MiniCPM3 (`attn_k_b`), Phi3 (ffn_gate), RWKV7 (`head_count_kv`) and all
three Spark (`%` on a list), and DeepSeekOCR loads but fails graph verification.

## Gemma2: the sliding-window gate cost 80% of prefill

First measurement: **TTFT 2629.85 ms, decode 9.34 tok/s** against 543.21 / 10.68. The phase line said
`prefill 2.6s 193 submits 0.3s in npu`, and the ledger named one row:

```
r_2_128_(start_pos+128)_4_2_32_4     1932.18 ms   26 calls     <- decomposed attention
r_32_8_64_4_4_(start_pos+128)         228.25 ms   26 calls
rockchip_linear_64_12288_2304         104.68 ms   26 calls
```

The fused attention kernel was being skipped by a single condition:
`self.config.sliding_window == 0`. Gemma2 sets 4096, but the cache here is 512 wide, so a 4096 window
never masks anything and the fused causal kernel is exact. The gate is now
`sliding_window == 0 or sliding_window >= assigned_kv.shape[3]`.

```
prefill ledger   2629.0 -> 524.0 ms      (attention 2160 -> 62.5 ms, fused)
official 3+3     TTFT 505.49 ms          decode 11.077 tok/s
reference        543.21 ms               10.68 tok/s
```

Same-model side effects already in place: `rockchip_swiglu_128_9216` (the native swiglu) fires for
Gemma2, and the fused head argmax applies to every model with a tiled output.

## Standing levers, in the order they paid

1. **Fused attention for any geometry** (heads, kv heads, dim parameterised) and now for any model
   whose sliding window is at least the cache. Largest single win on 2B (−3.8 ms decode) and Gemma2
   (−2.1 s prefill).
2. **Prefill shapes in `THREAD_SPLIT`.** The table is keyed by emitted kernel name, so every new model
   starts with its prefill elementwise kernels serial: 2B 913.5 -> 509.3 ms, 0.8B the same shape of
   win. `dump_sources.py` dumps a model's sources (it must set `CACHELEVEL=0`, or the disk cache means
   nothing compiles and the dump is empty).

   **Names that embed a capture-time extent need patterns, not names.** On Qwen3-VL the prefill
   instance is `E_16_128_64_2`, the decode one `E_16_64_2` and the next capture `E_16_113_64_2`, so
   an exact-name table could never fire and the row stayed serial forever at 27.74 ms of a 384.6 ms
   prefill. `THREAD_SPLIT_PATTERNS` now matches `^E_16_\d+_64_2$`: the row went 27.74 -> 5.31 ms and
   prefill 384.6 -> 363.3 ms in the ledger, 379.19 -> **355.24 ms** officially (reference 361.86).
   Qwen3.5-0.8B is unaffected (ids identical, 356.04 / 31.07 tok/s).
3. **Native float4 swiglu** at widths <= 4096 (0.8B 1.011 -> 0.395 ms/row; the graph's own emission is
   faster at half=6144, so the gate is per width).
4. **Fused head argmax** (0.8B 32.60 -> 32.10 ms; also lifts the 2B to 14.65 tok/s).
5. **CBUF banks**: shipped rule for m=1,k=4096; neutral at k=2048/1024/3584, so do not chase it.

## Next

- Qwen3-VL-2B prefill is 5% behind: check whether its prefill elementwise names are missing from
  `THREAD_SPLIT` (the 2B/0.8B pattern) before touching anything else.
- DeepSeekOCR-3B fails graph verification on an `EXPAND`; that is a loader/graph bug, not a tuning one.
- Gemma4-E2B and Phi3-3.8B need their GGUF key layouts understood (`ple.layers`, `ffn_gate`).
- Four of the twelve are not on disk, so they cannot be measured here.
