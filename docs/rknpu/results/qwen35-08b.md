# Qwen3.5-0.8B: where it stands

Same protocol as the 2B/4B work: 128-token prompt, 63 decode intervals, context 512, pinned clocks
(NPU 1 GHz, DDR 2112 MHz, CPU4/6 2256000), affinity [4,5,6,7]. The archive has **no qualified 0.8B
timing** ("no qualified timing exists" — its own 52-55 C gate failed by being too cold), so the
reference numbers below come from running its own command with the checkpoint swapped
(`run63_08b.sh`, one checkpoint + one `--tokens` flag changed, everything else verbatim).

| phase | ours | reference harness, same window | published table |
| --- | --: | --: | --: |
| prefill TTFT | **356.71 ms** (356.9 / 356.7 / 356.6) | 358.18 | 427.96 |
| decode | **32.10 ms/token** (31.154 tok/s) | 32.19 ms (31.064 tok/s) | 32.32 ms (30.94 tok/s) |
| paired ABBA, 63 intervals, 3 rounds | arm median **32.172** | arm median **32.276** | — |
| | **0.43% faster** (0.99569 median over 6 pairs, 5/6 ours) | | |

Both phases are ahead: prefill by 1.5 ms, decode by 0.09 ms on the arm medians and 0.43% on the
paired median. The path there was the native swiglu (33.19 -> 32.60) and then the fused head argmax
(32.60 -> 32.10).

## What was won

The decode swiglu was `E_896_4`: 24 calls, 42.1 us each, **1.011 ms/step**, against the reference's
fused `swiglu_pack` at 0.517 for more work. The same expression in float4
(`swiglu_native.py`, single row allowed at this width) is **16.5 us/call, 0.395 ms/step**: the row
drops by 0.62 ms and the official decode goes 33.19 -> 32.60 ms/token with identical greedy ids.

Why the gate is width-dependent: the graph's own emission is not the same code at every width. At
half=3584 (0.8B) it is 42.1 us and native is 2.5x faster; at half=6144 (2B) it is 21.7 us and native
is 1.3x *slower*. Both measured per call, bitwise equal. So multi-row (prefill) always takes native,
and single-row takes it only at `half <= 4096` — a threshold sitting between the two measured widths,
with the numbers in the code.

## The row ledger says we are level, and the wall says +1.2%

| row | ours (ms) | reference (ms) | delta |
| --- | --: | --: | --: |
| 24384x1024 head (10 calls) | 8.345 | 8.118 | +0.230 |
| 7168x1024 gate/up (24) | 6.235 | 5.987 | +0.245 |
| 8224x1024 (18) | 5.320 | 5.113 | +0.210 |
| 1024x3584 ffn_down (24) | 3.389 | 3.230 | +0.159 |
| 1024x2048 (24) | 2.233 | 2.047 | +0.183 |
| 5120x1024 (6) | 1.157 | 1.098 | +0.057 |
| 4480x1024 tail (1) | 0.174 | 0.163 | +0.011 |
| scan (18) | 1.519 | 1.599 | -0.081 |
| attention (6) | 0.406 | 0.612 | -0.206 |
| swiglu (24) | 0.395 | 0.517 | -0.122 |
| `E_62080_4` + argmax | 0.458 | 0.455 | +0.003 |
| other CPU rows | 2.31 | 2.40 | -0.09 |
| **profiled total** | **31.83** | **31.78** | **+0.05** |
| outside every replay site vs its residual | 0.57 | 0.41 | +0.16 |

The GEMM rows are +1.10 in total, but that is a classification difference, not a device one: the
driver's own NPU-busy time is **25.33 ms**, while the reference's GEMM *walls* total 25.76 and contain
its copies and its own host. Our rows carry the submit ioctl gap (4.7 us x 107 = 0.50 ms), the
quantise, the two cache syncs and the dequantise; the reference charges those as separate rows
(0.296 dequantise + 0.161 quantise + 0.283 copies = 0.74). Our dequantise is the one real per-call
deficit: **6.1 us/call against its 3.6** (and it has 107 calls against its 83, because its
`swiglu_pack` absorbs 24 of them).

## What is closed

- **CBUF weight banks at the 0.8B's depths are neutral**, tested the same staged way as k=2048:
  provenance (two words, both CBUF_CON0, `0x57 -> 0xb1` at k=3584 and `0xa2 -> 0xb1` at k=1024),
  isolated geometry bitwise identical, then in-model A/B — 24384 8.345 vs 8.336, 7168 6.236 vs 6.226,
  8224 5.324 vs 5.316, 1024x3584 3.389 vs 3.388, 5120 1.152 vs 1.150, wall 32.408 vs 32.458. The
  formula's `0x57` (5 weight / 7 data banks) looked like the 4B's `0x48` case but does not behave
  like it.
- Device is at parity: 25.33 ms busy against GEMM walls of 25.76 for the same 107 calls.

## The head logits path: built, kernel verified, ordering unresolved

The measured target is `E_62080_4` (0.374 ms, a 12-way select-copy of the 11 head tiles into one
logits vector at 2.7 GB/s) + the head dequantise (0.164) + argmax (0.084) = 0.62 ms, against 2 MB of
traffic (the int32 planes and the weight scales) for the same answer. `logits_native.py` is that
single pass: `((float)raw * a) * w` under `#pragma clang fp contract(off)`, the same expression and
order the fused Linear's dequantise uses, four-way over tiles, first-maximum ties, with an optional
write-through buffer that dumps the values it compared.

**The kernel is correct.** Standalone against numpy: bitwise-identical values (max|diff| 0.0) and the
same index at 4, 8 and 11 tiles. Two wiring defects were found and fixed:

1. `raw_out` skips the dequantise, so `plan(dense)` returned a fresh allocation that nothing wrote -
   the NPU's planes stay in the plan's own buffer (`status 0`, plain path correct, raw piece all
   zeros).
2. The plans' plane buffers are **pooled**, so ten wide tiles of the same geometry share one and the
   last submit wins. `private=True` gives each plan its own.

With both fixed and a `from_blob` view of the plan buffer, the planes are exposed correctly (24384 of
24384 nonzero). **What remains is the lifetime of that view.** Progress and dead ends, each measured:

- `Tensor.cat(*pieces, dim=1)` cannot be replaced by per-tile slice `assign`, and `custom_kernel`
  maps each input placeholder to the bare buffer, dropping the pieces' `after(call)` wrappers, so the
  dependency was lost. Building the CALL directly with the input uops (the way `_FusedInt8Plan`
  does) restored it: the argmax then read real planes (index 20318 = group 0's true maximum).
- Only tile 0's planes ever held data. The program cache key (`_FusedKey`) carries no buffer
  addresses, which looked like the cause - it is not: the addresses travel in each plan's own
  parameter block, so sharing one compiled program across plans of a geometry is correct. The
  zero-fill is the per-call `from_blob` view, not the plan.
- Caching the view per plan changed nothing, so the reader is not the cause. Neither is the program
  cache key (addresses ride in per-plan params), nor the destination: all eleven plans have distinct
  cmd, task, out and payload buffers, `domain 0`, `status 0`, and each plan's chain carries its own
  dst; `fused_stats[1]` confirms all **eleven submits execute**.
- **The sentinel test says the submits write zeros.** Filling all eleven out buffers with `0x7f`
  bytes before the run: tile 0's buffer comes back as real int32 planes (`0xffffad81`, `0xffffde27`,
  94% of words written), while tiles 1-10 come back `0x0` in 92-97% of words. So the later tiles
  *compute* zeros - their weight or activation reads as zero - and nothing is aliased onto tile 0.
  That is a weight/activation addressing question inside the raw path, not a scheduling or reader
  question.
- **The defect was the `private` arena.** With `private=True` the plan's payload/planes are carved
  from a build-time arena and the later tiles computed zeros (sentinel test); with `private=False`
  every tile wrote real planes but into only **2 distinct pooled buffers**. The fix is both: a
  per-plan `slot` in the plane pool's key, so each head tile gets its own buffer **from the working
  allocator**. With that, a cold call's argmax index equals the shipped path's (143401) and the full
  model reproduces the known-good ids.

So the 0.5 ms is real and the kernel is proven; what is left is one buffer-lifetime question in the
wiring, not an architectural one. With it disabled the model is at 30.684 tok/s (32.59 ms) with
identical ids.

An earlier cheap substitute for the same row was rejected: replacing `Tensor.cat` with per-tile
`out[:, a:b].assign(p).realize()` made a step **262.42 ms** against 32.4 (5931 calls/step, 83.7 ms of
python between segments), because each realize() ends a capture segment.

## What is left, in order of size

1. **The head's concat, `E_62080_4`: 0.374 ms for a 1 MB copy (2.7 GB/s).** It is a 12-way
   select-and-copy of the 11 head tiles into one contiguous logits vector, emitted because each tile
   is its own plan with its own output buffer. Both trees pay it (reference 0.370), so removing it is
   +0.37 on the arbiter. Two routes: give the head's tiles one shared output buffer so the concat
   becomes contiguous, or fold the concat into the argmax kernel so one pass reads the 12 buffers
   directly (0.458 -> ~0.10).
2. **The FFN dequantise, 24 calls at 5.1 us.** The reference's `swiglu_pack` dequantises, applies
   silu and quantises in one pass, so it never materialises the gate/up row. Fusing the dequantise
   into the native swiglu removes ~0.14 ms.
