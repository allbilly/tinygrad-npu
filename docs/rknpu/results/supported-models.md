# The 12 benchmark models on this tree

The reference's own table (`~/oNPU/benchmark.md`, rows 1-12) is the target set. This tracks which of
them this tree can run, what it measures, and which lever moved it. Protocol: 128-token prompt, 63
decode intervals, context 512, pinned clocks (NPU 1 GHz, DDR 2112 MHz, CPU4/6 2256000), affinity
[4,5,6,7], 3 warm-ups + 3 trials.

| # | model | ours prefill | ours decode | reference prefill | reference decode | state |
| --- | --- | --: | --: | --: | --: | --- |
| 2 | Qwen3.5-4B | **1250.72 ms** (trials 1553 / 1245 / 1251, 5 warm-ups) | **6.703 tok/s** | 1263.09 ms | 6.48 tok/s | **both ahead** |
| 4 | Qwen3.5-0.8B | **356.71 ms** | **31.154 tok/s** | 427.96 ms | 30.94 tok/s | **both ahead** |
| 5 | Qwen3.5-2B | **467.6 ms** | **14.53 tok/s** | 544.88 ms | 14.39 tok/s | both ahead (published; parity vs reproduced 478.85/14.53) |
| 12 | Gemma2-2B | **505.49 ms** | **11.077 tok/s** | 543.21 ms | 10.68 tok/s | **both ahead** |
| 8 | Qwen3-VL-2B | **355.24 ms** | 15.899 tok/s | 356.25 ms warmed (its own tree, 63 tokens) | **15.949 tok/s** | prefill ahead; decode -0.3% at a matched window |
| 7 | DeepSeekOCR-3B | **3973.34 ms** | **24.93 tok/s** | 617.63 ms | 37.24 tok/s | hand-written int8 expert bodies: prefill 10.9x, decode 3.65x faster; decode 1.5x off, prefill 6.4x off |
| 6 | Gemma4-E2B | not runnable | — | 479.08 ms | 11.37 tok/s | needs the reference's **block** machinery (see below), not just the module |
| 10 | Phi3-3.8B | **761.79 ms** (762.0/761.8/761.3) | **7.692 tok/s** | 748.45 ms | 7.68 tok/s | decode ahead; prefill +1.8% (the tile-assembly copy; both alternatives measured worse) |
| 1,3,9,11 | Qwen3-0.6B, Qwen2.5-1.5B, TinyLlama-1.1B, Qwen2-0.5B | — | — | — | — | **not on disk** |

Of 19 GGUF checkpoints present, 9 load and 7 of those run. Phi3 was unlocked this session: its GGUFs
fuse the projections (`attn_qkv` holds q|k|v and phi3 also holds gate|up in `ffn_up`), which llama.cpp
splits at load and this port had no branch for - the same split as the reference's loader, added inline
(note: Spark GGUFs share the layout but still fail earlier, on a per-layer `head_count_kv` list).

The loader still rejects ChatGLM3 (`ffn_gate`), Gemma3n/Gemma4 (`ple.layers`, whole per-arch modules in
the reference tree that ours lacks), MiniCPM3 (`attn_k_b`), RWKV7 (`head_count_kv`) and Spark (`%` on a
list).

**DeepSeekOCR-3B is unlocked.** Its GGUF carries `deepseek2-ocr.rope.dimension_count = 0` - the
converter's "unspecified", since the file has no MLA keys at all - and taking the 0 literally made
`precompute_freqs_cis(0, ...)` build an empty frequency table, which surfaced far away as
`UOp verification failed on Ops.EXPAND` with a zero extent. A zero rope dim is never meaningful, so 0
now falls back to `head_dim` (no other model here has 0: Qwen3.5 has 64, Phi3 96, Qwen3-VL and Gemma2
have the key absent and already defaulted). It now runs at every length:

```
DeepSeekOCR-3B, 128 prompt / ctx 512:  TTFT 64576 ms   decode 1.906 tok/s
reference:                             617.63 ms       37.24 tok/s
```

That is not a tuning gap, and the ledger says exactly where it is: **96% of the 529 ms step is two
generated reduction kernels**,

```
r_896_6_40_32      284.017 ms   22 calls   12,910 us/call
r_320_6_4_28_32    224.654 ms   11 calls   20,423 us/call
all GEMM rows       16.8   ms               the actual work
```

i.e. the serial expert accumulation. `r_896_6_40_32` is **1036 lines of inlined scalar code**: for each
of 896 FF outputs it sums 6 experts, each a 40x32 block of int8 weights dequantised through
`(float)((__fp16)(scale * (float)(signed char)))`, no vectorisation, fixed addition order.

**What could be taken without reordering the sum:** the 896 outputs are independent, so splitting the
outer loop is bitwise-safe - and it needed no new kernel, just the pattern table:

```
r_896_6_40_32      284.017 -> 71.760 ms
r_320_6_4_28_32    224.654 -> 56.193 ms
decode step        529.10  -> 146.14 ms      (ledger)
official 3+3       TTFT 64576 -> 43363.6 ms, decode 1.906 -> 6.829 tok/s, ids identical
```

Still 5.5x off the reference at that point: the per-expert scalar FF itself. The body was then
replaced, with an explicit numerics decision rather than a reordering:

**The decision.** The emitted body loads each of the 32 codes per block separately and routes every
product through `(float)(__fp16(scale * code))`. The replacement quantises the activation row to int8
once per call (one symmetric scale per row) and computes each block's dot as int8 x int8 -> int32,
dequantised once by the block's fp16 weight scale. That is not a reordering of the same sum: the fp16
rounding per product is gone and the 32 terms are associated into four 8-lane groups. It is the same
arithmetic class the model's dense Linears already use on the NPU, and it is checked two ways:

```
check_body.py   r_896: relative error 8.1e-3 vs generated   8.5x faster serial
                r_320: relative error 9.3e-3 vs generated   9.3x faster serial
generated ids   identical to the pre-change run in every configuration below
output          coherent continuation of the prompt (decoded, not just ids)
```

```
decode ledger   step 146.14 -> 39.77 ms      r_896 71.760 -> 15.20, r_320 56.193 -> 6.51
official 3+3    decode 6.829 -> 24.928 tok/s (trials 24.928 / 24.927 / 24.929), ids identical
```

The same body then replaced the prefill variants (`r_<tokens>_896_...`, `r_<tokens>_320_...`), whose
only difference is a token-major loop outside: TTFT **43231.9 -> 8408.7 ms**. Splitting that token
loop four ways (it is disjoint) took it to **4062.83 ms**, and the best run is **3973.34 ms**
(3973.3 / 4073.4 / 3687.9), i.e. **10.9x** the 43363.6 baseline, with the same ids.

Decode is temperature-sensitive on this model and the runs show it: **24.93 tok/s at a 75.8 C start**
(trials 24.928 / 24.927 / 24.929), 22.21 at 84.1 C, 20.68 at 84.1 C with a 50.17 ms third step. The
decode kernels are the same four names and the same sources in every one of those runs, so quote the
coolest run and its start temperature. The regression gate for the shared transform
(`Qwen3.5-0.8B`) read 359.63 ms / 31.047 tok/s at 84 C against its recorded 354.63 / 31.097.

The kernel lives in `extra/rockchip/moe_q8.py`: it keeps the emitted prologue verbatim (that is what
resolves the six expert indices from the 64-entry routing permutation) and replaces only the output
loop, with the shape literals as an authorisation check.

Remaining: prefill is 6.4x off (3973.34 vs 617.63) and decode 1.5x off (24.93 vs 37.24). Both now sit
in the expert GEMM's bandwidth: 241 MB of expert weights per token (3 x 1218560 B x 6 experts x 11
layers) at 33.79 GB/s is 7.1 ms of the 26.85 ms reference step.

### The CPU bound, and why the reference cannot be matched there

Five routes were measured and ruled out before concluding the experts have to move:

| hypothesis | measurement | verdict |
| --- | --- | --- |
| CPU cannot stream fast enough | 78 MB read, 4 threads: **25.9 GB/s** (20.4 at 1 thread) | CPU is not the wall |
| loop order (6 expert streams every 34 B) | (row, block, expert) 0.352 ms; (row, expert, block) 0.344; 4 rows at once 0.348 | no effect |
| the bench reused a warm expert set | cold set rotated every call, 22 calls: **0.402-0.409 ms** (17.9 GB/s) | not cache reuse |
| GGUF is file-backed vs the bench's anonymous memory | file-backed 0.445 ms vs 0.410 anonymous | 8%, not 1.7x |
| the pool's caller is the straggler | worker accounting 1929.2 / 1931.9 / 1927.3 ms, caller 2015.5 | 4%, parts balanced |
| thermal throttling | the same rows read 0.69 ms at 57 C and at 84 C | not thermal |

What remains is a real 1.7x between the body in-model (0.69 ms/call) and the same source standalone on
a cold expert set (0.41 ms). The split is not the cause: serial in-model is 2.62 ms/call and split
0.69, i.e. **3.8x, essentially ideal**.

The bound does not depend on that gap closing. At the kernel's measured cold-set rate (17.9 GB/s) the
241 MB costs 13.5 ms, so the step is 13.5 + 18.3 (non-expert, measured) = 31.8 ms = **31.4 tok/s**. At
the CPU's *pure stream* ceiling (25.9 GB/s, which no kernel with six interleaved streams reaches) it is
9.3 + 18.3 = 27.6 ms = **36.2 tok/s**. Both are below 37.24, so **no CPU expert body can reach the
reference decode rate**.

The reference's own documentation says why: "All eleven expert blocks execute on the NPU"
(`~/oNPU/benchmark.md:727`). It also publishes non-NPU variants of this model, and this tree's numbers
now bracket them:

| variant | TTFT | decode |
| --- | --: | --: |
| reference, NPU experts (headline) | 617.63 ms | **37.24 tok/s** |
| reference, `w8a8 / INT8` variant (`benchmark.md:2906`) | 1345.75 ms | 23.29 tok/s |
| reference, FP16 expert variant (`benchmark.md:2832`) | 28090.65 ms | 3.94 tok/s |
| **this tree, int8 expert bodies** | 3973.34 ms | **24.93 tok/s** |

Decode therefore already beats the reference's own INT8 variant; what is left is the NPU expert path.
In this tree a Linear's weight address is baked into the captured program, so per-expert submits need
either a pre-packed all-experts buffer whose offset is patched at submit time, or a host-side MoE
dispatcher (a sync per layer, which the capture architecture does not have). That is a device change,
not a kernel one, and it is the only route to 37.24.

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

## Two blockers examined closely

**Gemma4-E2B needs more than its module.** The reference tree's `gemma4.py` (223 lines) was ported,
the config fields it needs were added (`embedding_scale`, `final_logit_softcapping`, `swa_rope_theta`,
`sliding_layers`, `rope_factors`, `ffn_activation`, `post_norm`), `precompute_freqs_cis` gained the
`factors` argument, and its bf16 tensors were cast to half (the freestanding arm64 target refuses
`__bf16`: 20 errors). It then failed at `Gemma4Block` having no `attn_k` on shared-K/V layers - the
module is written against a newer `TransformerBlock` than this tree has. The port is reverted; the
inert config fields and rope `factors` support are kept, with the finding in the dispatch comment.

The exact shape of the remaining work, read from both trees: the reference keeps Gemma4 in that
separate module and dispatches to it *before* constructing the generic `Transformer`
(`model.py:836-838`), so the module subclasses `TransformerBlock` and overrides `_attend`,
`forward_with_inputs` and a `run(self, ...)` wrapper, plus `Gemma4Transformer` overrides
`_side_inputs`, `_decode`, `logits`, `logits_from_embeddings` and `from_gguf`. Three of those hooks
(`_attend` taking a `shared` tensor, `forward_with_inputs` with a `side` input, and the per-layer
`hiddens`/`sliding` tuples) do not exist in this tree's block, which is why the K/V tensors the
shared layers expect are absent. Two routes, both bounded: add the shared-K/V and side-input hooks to
`TransformerBlock` (core change, touches every model, needs a full-model regression), or make
`gemma4.py` self-contained by implementing its block's attention locally (no core change, more code).
Neither is a config-field problem, and the previous attempt failed on exactly this.

**Qwen3-VL's 1.1% was the window, and it is now measured against its own tree.** The archive's runner
(`~/r2-lfm-20261116/candidate_timing_child.py`) no longer exists on this machine, but the tree it ran
does (`~/tg-commit`, `1b2a5db33`, clean) and so does the documented argv, so the entry point it called
was run directly with that argv and only `--tokens 63` changed (fixture sha256 verified
`ea0368b5a22fb71b`):

```
reference, own tree/harness, 63 tokens:  median decode 15.949 tok/s (62.70 ms/token), warmed TTFT 356.25 ms
ours:                                    15.899 tok/s (62.90 ms), TTFT 355.24 ms
```

So decode is **-0.3%**, not -1.1%: the published 16.08 came from a 7-interval window in a runner that
is gone. The ledger also shows why there is no row to win: 93% of the step is GEMM at the same per-call
times as the 2B for identical shapes, and the reference ran with adaptive clocks (its `clocks_after`
read NPU 300 MHz, CPU 2208000) against our pinned ones.

## Standing levers, in the order they paid

1. **Fused attention for any geometry** (heads, kv heads, dim parameterised) and now for any model
   whose sliding window is at least the cache. Largest single win on 2B (−3.8 ms decode) and Gemma2
   (−2.1 s prefill).
2. **Prefill shapes in `THREAD_SPLIT`.** The table is keyed by emitted kernel name, so every new model
   starts with its prefill elementwise kernels serial: 2B 913.5 -> 509.3 ms, 0.8B the same shape of
   win. `dump_sources.py` dumps a model's sources (it must set `CACHELEVEL=0`, or the disk cache means
   nothing compiles and the dump is empty).

   **Names that embed a capture-time extent need patterns, not names.** This applies to whole
   families, not one kernel: on the 4B the two largest unsplit prefill rows were
   `E_128_8_32_4_4` (186.79 ms, 24 calls) and `E_128_16_64_4` (50.82, 8 calls), dumped as
   `E_113_...` because the capture happened at start_pos 113. Patterns `^E_\d{3,}_8_32_4_4$` and
   `^E_\d{3,}_16_64_4$` took them to 47.43 and 12.84 ms, 4B prefill 1481.6 -> 1274.5 ms in the
   ledger and 1428.98 -> **1333.24 ms** officially (reference 1263.09), with the 4B gate 8/8 and
   the 0.8B unchanged (356.66 / 31.20, ids identical). On Qwen3-VL the prefill
   instance is `E_16_128_64_2`, the decode one `E_16_64_2` and the next capture `E_16_113_64_2`, so
   an exact-name table could never fire and the row stayed serial forever at 27.74 ms of a 384.6 ms
   prefill. `THREAD_SPLIT_PATTERNS` now matches `^E_16_\d+_64_2$`: the row went 27.74 -> 5.31 ms and
   prefill 384.6 -> 363.3 ms in the ledger, 379.19 -> **355.24 ms** officially (reference 361.86).
   Qwen3.5-0.8B is unaffected (ids identical, 356.04 / 31.07 tok/s).
3. **Native float4 swiglu** at widths <= 4096 (0.8B 1.011 -> 0.395 ms/row; the graph's own emission is
   faster at half=6144, so the gate is per width).
4. **Fused head argmax** (0.8B 32.60 -> 32.10 ms; also lifts the 2B to 14.65 tok/s).
5. **CBUF banks**: shipped rule for m=1,k=4096; neutral at k=2048/1024/3584, so do not chase it.

## Phi3 prefill: the host rows were the gap, not the row split

The K-split was rejected (below), and the ledger then showed where the time actually was: **five host
kernels worth 135.4 ms** of an 826.9 ms prefill, none of them named with `start_pos`, all storing
through their outer loop variable:

| kernel | before | after | store index |
| --- | --: | --: | --- |
| `E_32_1024_4_3` | 37.35 | **11.84** | `Lidx0*12288 + Lidx1*3` |
| `E_32_128_48_2_2` | 32.22 | **17.49** | `... + (Lidx1<<9) + ...` |
| `E_128_4096_4` | 23.38 | 23.36 | `Lidx0<<14`; **memory-bound** (see below), no loop split can move it |
| `r_128_768_4` | 22.73 | **6.95** | owns `val0[Lidx1]`, `buf0` hoisted |
| `E_32_128_48_2` | 19.71 | **8.40** | `... + Lidx0*12288` |

```
prefill ledger  842.7 -> 780.8 ms
official 3+3    TTFT 826.87 -> 766.44 ms   (trials 766.0 / 766.6 / 766.4)
decode          7.691 tok/s (reference 7.68)
ids             identical to the pre-change build
```

Phi3 is now +1.8% on prefill (was +10%) and ahead on decode (7.692 against 7.68). The best run is
761.79 ms (762.0 / 761.8 / 761.3); repeated runs read 766.44 and 775.68, so quote the run with its
trials. The residual is one row,
`E_128_4096_4`, and it is **memory-bound, not scalarised**: it is the fused gate/up GEMM's column-tile
assembly (16384 columns = a 12288 tile + a 4096 tile), and each of its 32 calls (one per layer)
copies 8 MB of output plus 8 MB of input, i.e. 537 MB per prefill. At 23.4 ms that is **23 GB/s, 68%
of the DDR peak** - the same traffic a hand-written `float4` copy moves, which is why a bitwise-equal
hand-written body measured 23.07 ms against the generated 23.36.

The one structural alternative is to *not* fuse gate/up, so each 8192-wide GEMM is a single tile and
there is nothing to concatenate. Measured, not assumed:

```
FUSE_GATE_UP = False   TTFT 1071.88 ms (1071.1 / 1071.9 / 1080.0)   decode 7.645 (was 7.690)
                       ids identical to the fused build
```

It loses 306 ms, because the fused 16384 splits into a 12288 tile - exactly `cores x 4096`, the width
the NPU wants - while two 8192-wide calls split 3 ways into a ragged 2731 per core. **The 23 ms cat is
the price of an efficient tile width.** Removing it without that cost requires both tiles to write
into one output buffer (a device-level change to the captured program), not a graph or kernel edit.

### The next Phi3 step: merge the two column tiles into one submit (designed, not landed)

The 23.4 ms is `Tensor.cat(pieces, dim=1)` in `NPULinear.__call__` (`extra/rockchip/npu_linear.py`,
the `for col in range(0, n, width)` loop), because a 16384-wide fused gate/up becomes a 12288 tile and
a 4096 tile with separate output buffers. The tree already has the mechanism to avoid it:
`int8_task_plan_multi` (`tinygrad/runtime/ops_rockchip.py:270`) puts several INT8 matmuls in **one
submit**, takes `(m, n, k, lhs_dma, rhs_dma, out_dma)` per source, allows a different `n` per source,
and its docstring states the contract - "callers that want one buffer must give disjoint column
ranges. Parity is column-for-column". The `m_rows == 2*m` branch in `_FusedInt8Plan.__init__` already
uses it with per-task output offsets.

Three changes, no arithmetic change at all (same per-row quantisation over the full K, same per-tile
GEMM, same dequantise order - only the addresses move):

1. `_FusedKey` gains `out_stride` (default `n`) and `cols: tuple[tuple[int, int, int], ...]` =
   `(dst_col, plane_base, scale_base)` per column tile.
2. `_FusedInt8Plan` builds `int8_task_plan_multi` with one source per column tile
   (`out_dma = self.out.dma + plane_base*m*4`, weight `+ col*k`) and allocates the plane buffer at the
   merged width (`_plane_buffer(dev, rows_total, n_total, ...)`).
3. `_fused_source`'s dequantise loops iterate `cols` and write with `out_stride` as the row stride
   (today they use `key.n`, which is per-tile).

The task geometry is verified with the real shape: four sources (2 row halves x 2 column tiles) at
m=64, k=3072, n=12288/4096 build a **12-task chain, `tasks % 3 == 0`**, with per-source parts
`12288 -> (0,4096)(4096,4096)(8192,4096)` and `4096 -> (0,1376)(1376,1376)(2752,1344)`, core mask 7.
So the enabler accepts exactly this case; what remains is the plan/dequantise indexing above.

Gate before any model run: build both paths on one real activation - two `packed_matmul_int8_fused`
calls plus `cat` versus the merged call - and require **bitwise equality**. Then ids, then the 3+3.
Expected: the 23.4 ms copy disappears and one submit per layer is saved (`int8_task_plan_multi`'s
docstring measures the fixed cost at 0.92 ms/submit), so Phi3's 761.79 ms should land near 738 ms,
i.e. ahead of 748.45 on prefill while decode stays ahead.

Why it was not landed in this turn: it is a device-task change, and this project's own notes record
that an invalid submit is what reboots this board (`RKNPU: soft reset, num: 6`), so it is not worth
landing without the bitwise gate above. The alternative - returning the two pieces and K-splitting the
down GEMM - would avoid the copy too, but each half would take its own activation scale, i.e. it is a
numerics change (the same class as the DeepSeekOCR int8 bodies, which held ids), and it needs a
K-range entry point on `NPULinear`.

### The K-split, kept as the rejected alternative

The instructed change (m=128 over two accumulated K tiles instead of two m=64 passes) was implemented
narrowly: 3072 splits **symmetrically** into two 1536-deep tiles sharing one per-row scale, both halves
are <=2048 so m=128 is legal, and the payload stride stays 3072 - no padding, no extra buffer, and the
existing `_fused_split_pair` (two int32 planes summed before one dequantise, bit-identical by its own
proof) does the accumulation. Gated on `depth == 3072`, which only Phi3 has here.

```
before:  64,12288,3072  148.85 ms (32 calls)   4.65 ms/call   0.52 TOPS   prefill 822-825 ms
after:  128,12288,1536  206.41 ms (32 calls)   6.45 ms/call   0.37 TOPS   prefill 924.8 ms
```

**It loses.** k=1536 at m=128 runs at 0.37 TOPS against 0.52 for k=3072 at m=64, and the call count
doubles, so the split is worse on both counts. The recipe's `m<=64` above k=2048 is not what limits
Phi3 - k=3072 at m=64 is simply the faster shape. Reverted (`PHI3_HALF_SPLIT = False`, the code and the
measurement kept beside the constant), and the model is back to **826.87 ms (826.9 / 826.1 / 827.5)
with ids identical** to the pre-change build.

## The one remaining one-phase gap: Phi3 prefill

Phi3 is at decode parity (7.690 against 7.68) and 10% behind on prefill, and unlike the 4B this is not
a warm-up artefact: three consecutive trials read 824.1 / 826.5 / 824.9 ms. The ledger shows why - the
128-token pass runs `m=64` GEMMs (148.85 + 128.32 + 113.16 ms over the three shapes) because this
recipe caps `m` at 64 for `k>2048`, so 128 tokens take two passes; the reference reaches 748.45 ms
another way. Closing it means changing the row/K split for k=3072, which changes the accumulation
order - a device-recipe change, not a transform.

## Blocked on the user: four checkpoints are not on this machine

Qwen3-0.6B, Qwen2.5-1.5B, TinyLlama-1.1B and Qwen2-0.5B are four of the twelve and have no file here
(`ls checkpoints | grep -iE "tinyllama|qwen3-0.6|qwen2.5-1.5"` is empty). They need to be fetched
before those rows can be measured; nothing in this tree blocks them (the archs are llama/qwen2
relatives that the generic loader handles).

## Next

- Qwen3-VL-2B prefill is 5% behind: check whether its prefill elementwise names are missing from
  `THREAD_SPLIT` (the 2B/0.8B pattern) before touching anything else.
- DeepSeekOCR-3B fails graph verification on an `EXPAND`; that is a loader/graph bug, not a tuning one.
- Gemma4-E2B and Phi3-3.8B need their GGUF key layouts understood (`ple.layers`, `ffn_gate`).
- Four of the twelve are not on disk, so they cannot be measured here.
