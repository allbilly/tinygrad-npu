#!/usr/bin/env python3
"""Split selected tinygrad CPU kernels across four threads at the compiler boundary.

Why here: every CPU kernel in this tree is compiled by `ClangCompiler.compile_cached`, and
the compiled object is what `CPUProgram` loads. Rewriting the source there means no graph
change, no `model.py` change, and no new op -- the kernel keeps its exact ABI
(`void name(unsigned char *args)`) and its exact arithmetic.

What it does, for a kernel on the allowlist whose chosen loop has a literal bound:

    void NAME(unsigned char* restrict a) {          static void NAME_part(unsigned char* restrict a, int begin, int end) {
      <decls>                                          <decls>
      for (int L = 0; L < N; L++) {        -->        for (int L = begin; L < end; L++) {
        <body>                                           <body>
      }                                                }
    }                                                }

                                                     // plus a 4-way pthread wrapper that
                                                     // calls NAME_part on N*i/4 .. N*(i+1)/4

Correctness argument: the split is a partition of the loop's iteration space, so it is exact
provided the loop carries no state between iterations. `THREAD_SPLIT` therefore lists the
loop **index** to split per kernel, and only indices that select disjoint output elements are
listed -- reductions (`buf0` accumulators) are never split. See
`docs/rknpu/results/threadsplit/loop-classification.md`.

Caveat on caching: `compile_cached` keys its disk cache on the source string, so the transform
runs on the *input* side of that call. Toggling an entry therefore changes the cache key
automatically; toggling `THREAD_SPLIT_THREADS` does too, because the thread count is emitted
into the source.

Usage from a benchmark script:
    import thread_split; thread_split.install()
"""
from __future__ import annotations

import re

# kernel name -> occurrence index of the `for (int X = 0; X < N; X++)` loop to split
# (0 = outermost). Populated only with loops whose iterations write disjoint output, from
# `docs/rknpu/results/threadsplit/loop-classification.md`.
THREAD_SPLIT: dict[str, int] = {
  # occurrence of the `for (int X = 0; X < N; X++)` loop to split (0 = first in source order).
  # Verified against the emitted source in docs/rknpu/results/prof-merged.log:
  # `j` (output row) is disjoint per column. Splitting `t` instead was measured NEUTRAL at
  # prefill: 2912 ms with the expert GEMM vs 1068 ms with it stubbed, i.e. 63% is the weight
  # stream (31 GB of per-token re-reads), not cores. Reuse needs token grouping, not threads.
  "q8_grouped": 2,        # j: output rows, disjoint per thread and balanced for any routing
  "q8_experts": 5,
  "E_2_16_32_32_4_4": 2,   # nest Lidx0_0(2), Lidx0_1(16), Lidx1(32) <- split, Lidx2(32)
  "E_1024_32_4_4": 0,      # Lidx0(1024) selects disjoint outputs
  "E_32_32_128_4": 0,      # Lidx0(32), writes indexed by Lidx0<<14
  "r_32_16_4_32_4": 0,     # Lidx1(32); buf0[4] accumulator hoists into <name>_part, so no race
  "E_393216_3": 0,         # 393216 iterations, disjoint 3-element groups; bitwise A/B passed

  # Phi3-3.8B prefill host rows: 135.4 ms of a 826.9 ms prefill, each verified on its dumped source
  # to store through the split loop variable (E_32_1024_4_3 stride 12288 * Lidx0, E_32_128_48_2_2
  # Lidx1<<9, E_32_128_48_2 Lidx0*12288, r_128_768_4 owns val0[Lidx1] with its buf0 accumulator
  # hoisted). None carries start_pos in its name. E_128_4096_4 is NOT in this table, and not split at
  # all: its 23.4 ms is 32 calls writing 8 MB each, i.e. 16.8 MB per call at 23 GB/s, which is 68% of
  # the DDR peak - it is a memory-bound two-source concat, and no rewrite of its loop can move it.
  # (It read 5.74 ms once only because a hand-written attempt wrote a quarter of the output.)
  "E_32_1024_4_3": 0,
  "E_32_128_48_2_2": 0,
  "r_128_768_4": 0,
  "E_32_128_48_2": 0,

  # Decode kernels. Every entry below was measured on its own captured source by
  # docs/rknpu/results/split-bench/bench_kernel.py, which compiles the source bare and through this
  # transform, times both ABBA in one process, and requires the outputs to be bitwise equal. None of
  # these names occur in the reference's prefill profile, so they are decode-only shapes.
  #
  # These were unreachable before `rk_run` stopped waiting on `wfe`: that wait cost up to 145 us per
  # dispatch whenever a worker finished before the caller's own part, which is every small kernel,
  # so the same transform measured 0.19-0.40x here and the earlier 7-kernel policy A/B lost 15%.
  # With the pool fixed the dispatch floor is 0.6 us and the ratios invert:
  "r_16_32_4": 0,          # 16 rows, buf0 hoists into _part; 26.7 -> 16.5 us (1.62x)
  "E_1024_4": 0,           # 1024 disjoint float4 stores; 45.1 -> 25.0 us (1.81x)
  "E_2_16_32_4": 1,        # nest 2,16,32 <- split; 48.8 -> 26.9 us (1.82x)
  "E_8_32_4_4": 0,         # 8 disjoint row groups; 59.8 -> 33.0 us (1.82x)
  "E_8192_4": 0,           # 8192 disjoint slots; 33.0 -> 20.2 us (1.64x)
  "E_3072_3": 0,           # 3072 disjoint triples; 37.9 -> 21.2 us (1.78x)
  "E_16_64_4": 0,          # 16 disjoint rows; 48.0 -> 26.2 us (1.83x)
  # Qwen3.5-2B decode kernels (24 layers, hidden 2048), captured to
  # docs/rknpu/results/qwen35-2b-src/ and classified by their loop bodies:
  # E_16_32_4: outer Lidx0(16) with a scalar per row, inner writes indexed by alu0 = Lidx0<<11;
  # E_512_4: single Lidx0(512) writing float4 at val0 + Lidx0*4. Both write disjoint outputs.
  "E_16_32_4": 1,
  "E_512_4": 0,
  # E_6144_4 is the concat/zero-pad of the 3-chain gate/up output: four disjoint 6144-float stores
  # per iteration (val1+Lidx1, +6144, +12288, +18432) and a read-only scalar flag, so a split over
  # Lidx1 is exact by construction. It is NOT pooled today and measures 17.1 us/call in-model for
  # 196 KB of traffic (11.5 GB/s, a single-core stream); the reference's same row is 12.8. 18 calls.
  "E_6144_4": 0,

  # Prefill shapes. Decode was the only phase with entries here, so the 128-token prefill ran every
  # one of these serially on one core: 0.9 s wall with only 0.2 s in the NPU, against the reference's
  # 479 ms for the same prompt. Loop index and disjointness checked on the captured source in
  # docs/rknpu/results/qwen35-2b-src/: every store writes val0 indexed by the split variable.
  "E_128_1536_4": 0,       # 128 x 1536 float4 swiglu: store at val0 + Lidx0*6144 + Lidx1*4
  "E_16_32_32_4_4": 1,     # Q8 block dequant: store at val0 + (Lidx0<<14) + (Lidx1<<9) + ...
  "E_128_4_32_4_4": 0,     # fp16 output: store at val0 + ... + (Lidx0<<11)
  "E_16_32_128_4": 1,      # store at val0 + (Lidx0<<14) + (Lidx1<<9) + Lidx2 + ...
  "E_32_512_4_4": 0,       # 32 x 512, store at val0 + alu(Lidx0)
  "E_65536_4": 0,          # single 65536 loop, four-way-add store at val0 + Lidx0*4
  "E_28672_4": 0,          # same four-way add at Qwen2-0.5B's (128,896) extent: store at
                           # val0 + Lidx0*4. 2.32 ms serial, 1.7 ms of it is DRAM traffic.
  "E_32_128_32_2": 1,      # RoPE: loops Lidx0(32 heads), Lidx1(128 tokens), Lidx2(32); store at
                           # val0 + (Lidx1<<6) + Lidx2 + (Lidx0<<13), so the token loop owns both
                           # stores (+32 and +0) and the partition is disjoint. 5.81 ms serial
                           # on TinyLlama's prefill.
  "E_4_128_32_2_2": 1,     # RoPE + KV-cache store: loops Lidx1(4 kv heads), Lidx2(128 tokens),
                           # Lidx3(32); k at (val0<<6)+(Lidx2<<6)+(Lidx1<<15)+Lidx3, v at
                           # (((val0+Lidx2+(Lidx1<<9)+2048)&4095)<<6)+Lidx3. Both are functions of
                           # Lidx2 and the 4096-row ring does not reuse a row inside one 128-token
                           # block, so the token loop owns disjoint stores. 1.94 ms serial.
  # Qwen2-0.5B (hidden 896, 14 heads, 2 kv heads): same loop nests, head count differs; each was
  # read off its own dumped source.
  "E_32_224_4_4": 0,       # fused q/k/v rope+layout: store at Lidx0*3584 + Lidx1*4 (+0/896/1792/2688),
                           # so the Lidx0 loop (32) owns disjoint output blocks. 5.91 ms serial.
  "r_128_224_4": 0,        # row norm: 128 rows, store at val0[Lidx1], its own buf0 accumulator.
  "E_14_128_32_2": 1,      # q RoPE: store at (Lidx1<<6) + Lidx2 + (Lidx0<<13), token loop owns it.
  "E_2_128_32_2_2": 1,     # RoPE + KV store: k at (val0<<6)+(Lidx2<<6)+(Lidx1<<15)+Lidx3, v at
                           # (((val0+Lidx2+(Lidx1<<9)+1024)&2047)<<6)+Lidx3; both from Lidx2.
  # Qwen3-0.6B (hidden 1024, 16 heads, 8 kv heads, d 128): 44.1 ms of serial elementwise kernels on a
  # 222 ms prefill. Each store rule read off its own dumped source.
  "E_32_256_4_4": 0,       # fused q/k/v layout: store at (Lidx0<<12) + (Lidx1<<2) (+1024/2048/3072),
                           # so the Lidx0 loop (32) owns disjoint 4096-float blocks. 7.86 ms serial.
  "E_8_128_64_2_2": 1,     # RoPE + KV store: k at (val0<<7)+(Lidx2<<7)+(Lidx1<<16)+Lidx3, v at
                           # (((val0+Lidx2+(Lidx1<<9)+4096)&8191)<<7)+Lidx3; both from Lidx2, and the
                           # 8191-row ring is injective over a 128-token block. 13.54 ms serial.
  "E_16_128_64_2": 1,      # q RoPE: store at (Lidx1<<7) + Lidx2 + (Lidx0<<14), token loop owns it.
  "r_16_128_32_4": 1,      # k norm: alu0 = (Lidx1<<7), store at alu0 + Lidx2, buf0 accumulator is per
                           # (Lidx1, Lidx2) and the reduce is the innermost loop, so Lidx2 partitions.
  "r_8_128_32_4": 1,       # same k norm at 8 kv heads.
  "r_128_256_4": 0,        # row norm: store at val0[Lidx1], reduce over the innermost Lidx0.
  # Gemma4's embedding gather: a select over 16 vocab chunks (16 range tests per element), 33.78 ms in
  # ONE call. Store base = (Lidx18<<5) + alu319 + (Lidx17<<8) + (Lidx16*35840), so each outer iteration
  # owns a disjoint 35840-element block and the split is exact.
  "E_32_35_8_8_4_4": 0,

  # DeepSeekOCR prefill. 101.3 ms of the 681 ms row ran on ONE core while three A76 cores idled; each
  # store rule below was read off the captured source in docs/rknpu/results/dsocr-src/ (TS_DUMP):
  "E_768_224_4": 0,        # q8 quantise of the expert activations: Lidx0(768 rows) x Lidx1(224 float4),
                           # 4 float divisions + truncf per float4, 32.13 ms. Store base = Lidx0*896 +
                           # (Lidx1<<2) into an int8 buffer, so one Lidx0 iteration owns its own 896-byte
                           # row and the partition is disjoint.
  "E_57344_4": 0,          # silu tail: single Lidx0(57344) loop writing one float4 at val0 + (Lidx0<<2).
                           # 30.43 ms, and the expensive part is the scalar exp2 polynomial at line 55.
  "E_229376_3": 0,         # swiglu: alu0 = Lidx0*3 and the three stores are alu0, alu0+1, alu0+2, i.e.
                           # each iteration owns a disjoint triple. 27.06 ms.
  "E_128_320_4": 0,        # the same q8 quantiser at (128, 320): store base = Lidx0*1280 + (Lidx1<<2).
                           # 7.87 ms.
  "E_32_320_4_4": 0,       # fused q/k/v layout: store base = Lidx0*5120 + (Lidx1<<2) with the other
                           # three quarters at +1280/+2560/+3840, so Lidx0(32) owns disjoint 5120-float
                           # blocks. 3.76 ms.

  # Gemma4 prefill, from the captured sources in docs/rknpu/results/gemma4-src/. 37.3 ms of the 585 ms row
  # was still serial on one core; these three are the entries whose store rule was read off the source.
  "E_128_48_32_4_4": 0,    # the same 16-chunk vocabulary select as E_32_35_8_8_4_4 (already split), at
                           # (128 tokens, 48, 32, 4). Store base = (Lidx2_0<<9) + (Lidx2_1<<4) +
                           # (Lidx3<<2) + Lidx1*24576; the largest in-iteration offset is 24572, so each
                           # Lidx1 iteration owns a disjoint 24576-float block. 9.63 ms in ONE call.
  "r_8_128_64_4": 1,       # RMS norm over 64: loops Lidx1(8) x Lidx2(128) with the reduction innermost.
                           # `buf0[0]` is reset inside (Lidx1,Lidx2), and the store is
                           # val0 + (Lidx1<<7) + Lidx2, so splitting Lidx2 is exact. Same shape as the
                           # r_8_128_32_4 / r_16_128_32_4 entries. 7.59 ms over 28 calls.
  "r_8_128_128_4": 1,      # the same norm at depth 128; store val0 + (Lidx1<<7) + Lidx2. 3.75 ms.
  # Gemma4's tanh-GELU, the two largest elementwise kernels in its prefill (120.2 ms in 20 calls and
  # 37.6 ms in 15) once the SiLU/GELU bug was fixed. Sources in docs/rknpu/results/gemma4-src3/:
  "E_524288_3": 0,         # single loop, alu0 = Lidx0*3, stores at alu0, +1, +2 - each iteration owns a
                           # disjoint triple. Same rule as E_229376_3. 6.0 ms per call.
  "E_128_1536_4": 0,       # Lidx0(128 rows) x Lidx1(1536), store at Lidx0*6144 + alu0, float4 - each row
                           # owns a disjoint 6144-float block. 2.5 ms per call.
  "E_32_512_3_4": 0,       # 13.7 ms over 175 calls, and FIVE distinct sources share this name. All five
                           # were checked in docs/rknpu/results/gemma4-src3/ and are structurally identical:
                           # alu1 = Lidx0*6144 + Lidx1*3, stores at alu1+{0,1,2} and +{1536,1537,1538}, so
                           # the largest in-iteration offset is 1540 < 6144 and each Lidx0 owns a disjoint
                           # block. 32 rows / 4 threads = 8 each, balanced.
  # REJECTED by measurement: E_8_128_128_2 and E_8_128_256_2 (Gemma4 RoPE + KV store, 8 kv heads x 128
  # tokens, ring ((val0+Lidx1)&511)) are a valid partition - both stores are functions of Lidx1 and the
  # 512-row ring is injective over a 128-token block - but splitting them measured 599.5 ms against
  # 577.9 ms without, i.e. +21.6 ms. 28 calls at 275 us each are memory-bound, so the four-way dispatch
  # costs more than the parallelism returns. Disjointness is necessary, not sufficient.
  # Gemma4's PLE/side residual: `out = x + ((a+b+c)/scale)*gate` over Lidx0(32) x Lidx1(512), 41.86 ms
  # in 175 calls. Store base = Lidx0*6144 + Lidx1*3, and its +1536/+3072/+4608 offsets mean an INNER
  # partition would overlap (Lidx1=128 writes up to 4994, inside the next partition), so the split must
  # take the outer Lidx0 loop, which owns a disjoint 6144-block.
  "E_32_512_3_4": 0,
  # Qwen2.5-1.5B (hidden 1536, 12 heads, 2 kv heads): 56.5 ms of serial elementwise kernels on a
  # 404 ms prefill. Store rules read off its dumped sources.
  "E_128_4480_4": 0,       # qkv select/concat: store at Lidx0*17920 + Lidx1*4, so a token owns its row.
  "E_32_512_4_3": 0,       # 3-wide layout: store at Lidx0*6144 + Lidx1*3 (+1/1536/1537/1538), Lidx0
                           # is the head, so the split is disjoint. 15.32 ms serial.
  "r_128_384_4": 0,        # row norm: store at val0[Lidx1], reduce innermost.
  "E_65536_3": 0,          # single 65536 loop, 3-wide store at val0 + Lidx0*3.
  "r_128_512_4": 0,        # row norm: 128 rows, each owns val0[Lidx1] and its own buf0 accumulator
  "E_131_1536_4": 0,       # 131 x 1536 (131 is not divisible by 4; the transform partitions by
                           # n*group/threads, so the groups get 32/33/33/33)
  "E_128_16_32_4": 0,      # store at val0 + (Lidx0<<11) + (Lidx1<<7) + ...
  # E_64_32_64_4: stores to val2 + (Lidx1_0<<13) + (Lidx1_1<<8) + (Lidx2<<2), unique per iteration.
  "E_64_32_64_4": 0,
  "E_8192_3": 0,           # 8192 disjoint triples; 8.8 -> 7.3 us (1.21x)
}

# MEASURED: the word-load rewrite no longer reaches the decode kernels. `install()` patches
# `ClangCompiler.compile_cached`, but a replay program already carries its ELF, so no compiler call
# sees its source. The current in-model E_2_16_32_4 source (the PROGRAM's Ops.SOURCE) has **0**
# `rk_pack_load4` sites against 17 in the fast3 capture, compiles to 423 instructions against 285,
# and costs 102 us against 63 us for the same source with the rewrite applied -- 1.79x at kernel
# level, bit-exact. Two places to apply it were tried and neither fires for these programs: the
# compile hook (above) and `ClangRenderer.render`, which is never called for them (measured: 0
# renders). See results/ref-kernels/FINDINGS.md; do not re-attempt either without a new measurement.

# Kernels whose NAME EMBEDS A CAPTURE-TIME EXTENT (start_pos). For those an exact-name table can
# never fire: the prefill instance is `E_16_128_64_2`, the decode one `E_16_64_2`, and the next
# capture would be `E_16_113_64_2` again. That is why a new model starts with these serial - on
# Qwen3-VL-2B the row measured 27.74 ms of a 384.6 ms prefill at 28 calls. Verified splittable on
# the dumped source (loop 0 = 16 heads, stores indexed by it) before being listed here.
THREAD_SPLIT_PATTERNS: list[tuple[re.Pattern, int]] = [
  (re.compile(r"^E_16_\d+_64_2$"), 0),
  # Qwen3.5-4B prefill: the leading `\d{3}` is the sequence extent (captured as 113, prefill 128).
  # Measured in the 4B prefill ledger at 186.79 ms (24 calls) and 50.82 ms (8 calls); both split on
  # the position loop, which each iteration owns (the row accumulator hoists into the part function,
  # as r_16_32_4 does). `\d{3,}` keeps the decode shapes E_8_32_4_4 off these patterns.
  (re.compile(r"^E_\d{3,}_8_32_4_4$"), 0),
  (re.compile(r"^E_\d{3,}_16_64_4$"), 0),
  # DeepSeekOCR MoE expert accumulation. `r_896_6_40_32` is 1036 lines of inlined scalar code: for
  # each of 896 outputs it sums 6 experts over 40x32 int8 blocks. The reduction order inside one
  # output is fixed by the generated expression, but the 896 outputs are independent, so splitting
  # the outer loop is bitwise-safe - and it is the only lever that does not reorder the sum.
  # Measured at 284.017 ms (22 calls) and 224.654 (11), 96% of a 529 ms decode step.
  (re.compile(r"^r_896_6_40_32$"), 0),
  # Decode emits this one without a leading position field, prefill with one - cover both.
  (re.compile(r"^r_(?:\d+_)?320_6_4_\d+_32$"), 0),
  # The same accumulation in prefill has a token-major loop outside: disjoint iterations,
  # and the leading field is the captured token count.
  (re.compile(r"^r_\d+_896_6_40_32$"), 0),

  # Gemma4 attention reductions, verified BITWISE on the captured sources by
  # docs/rknpu/results/gemma4-src/check_split.py (bare vs split, identical buffers, NaN-free fixture).
  # Names are the sanitised form of `(start_pos+N)`: `(`->28, `+`->2B, `)`->29.
  #
  # Prefill (outer loop = query position, 128; `buf0` zeroed per (query, kv, head) iteration and the
  # store is query-major): 701.40 -> 171.90 ms and 350.40 -> 85.99 ms.
  (re.compile(r"^r_128_2_64_4_4_28start_pos2B\d+29$"), 0),
  (re.compile(r"^r_128_2_128_4_4_28start_pos2B\d+29$"), 0),
  # Decode (outer loop = head, 8; store indexed by `head<<N`, so the iterations are disjoint):
  # 7.71, 5.84 and 3.83 ms per step before the split.
  (re.compile(r"^r_8_28start_pos2B\d+29_2_32_4$"), 0),
  (re.compile(r"^r_8_28start_pos2B\d+29_2_64_4$"), 0),
  # The two 4-query-per-iteration variants: outer loop = head (8) or q-group (32), both disjoint with
  # `buf0` zeroed per (head, q-group, key) iteration. Both loops are bitwise in check_split.py, and
  # 444.43 -> 125.09 ms / 221.79 -> 62.08 ms in the prefill ledger.
  (re.compile(r"^r_8_32_28start_pos2B\d+29_4_2_32_4$"), 0),
  (re.compile(r"^r_8_32_28start_pos2B\d+29_4_2_64_4$"), 0),
  # NOT LISTED (content-gated in GUARDED_SPLITS instead): r_8_64_4_28start_pos2B<N>29, whose name is
  # also emitted by Qwen3.5-2B for a *different* kernel (a sigmoid, not a plain accumulation).
]
# Splits proved bitwise on one captured source, keyed by name *and* required source literals.
# Kernel names are not unique across models: `r_8_64_4_28start_pos2B129` is a plain accumulation in
# Gemma4 and a sigmoid in Qwen3.5-2B, so a name-only entry would rewrite code it was never checked
# against. `docs/rknpu/results/gemma4-src/check_split.py` is the gate for these.
GUARDED_SPLITS: list[tuple[re.Pattern, tuple[str, ...], int]] = [
  # Gemma4 decode: head loop (8) with the store indexed by `head<<8`, plain float4 accumulation.
  (re.compile(r"^r_8_64_4_28start_pos2B\d+29$"),
   ("(float4){(*(buf0+0))", "(float*)(val2))+((Lidx1_0<<9)+Lidx0)"), 0),
  # Gemma4 prefill, 47 ms over 175 calls: the outer loop is a 32-row block and each row writes
  # `Lidx0*6144 + Lidx1*3 + ...`, so both loops are disjoint (bitwise at both, check_split.py).
  (re.compile(r"^E_32_512_3_4$"),
   ("((Lidx0*6144)+alu0)", "((val5/val4[0])*val17)"), 0),
]
THREAD_SPLIT_THREADS = 4
MIN_ITERS = 8

_ENTRY = re.compile(r"void\s+(?P<name>[A-Za-z_]\w*)\s*\(\s*unsigned char\s*\*\s*restrict\s+(?P<arg>[A-Za-z_]\w*)\s*\)\s*\{")
_FOR = re.compile(r"for\s*\(\s*int\s+(?P<v>[A-Za-z_]\w*)\s*=\s*0\s*;\s*(?P=v)\s*<\s*(?P<bound>[^;]+?)\s*;\s*(?P=v)\s*\+\+\s*\)")

# --- in-process dispatch pool ---------------------------------------------------------------
# The pool is an ordinary CPU program, not a shared library: POOL_SOURCE is compiled to object bytes
# by the same ClangCompiler that builds every kernel, loaded by jit_loader, and mapped R-X like any
# other CPU program. The one thing a compiled kernel cannot express is its writable state, so that
# state is a tinygrad Buffer and the entry table `{rk_run, state}` is a second one. `rk_ent` is the
# only symbol the loader injects: the kernel loads the table pointer from memory, and the pool
# receives its state as an explicit argument. No `.so`, no dlopen, no writable executable page, and
# no process-specific constant in any kernel source (so the disk-cache key is stable too).
POOL_WORKERS = 4      # groups, including the caller: three helper threads on cpus 4,5,6.
                      # 4 groups measured prefill 1858 -> 1259 ms, Gemma4 FFN 718 -> 507 ms.
POOL_CPU_BASE = 4     # helper i is pinned to cpu POOL_CPU_BASE + i; the caller takes the fourth.
RK_STATE_BYTES = 4096 # POOL_SOURCE has a _Static_assert against this bound.

POOL_PRELUDE = r"""
typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(void *, rk_fn_t *, void **, int);
typedef struct { rk_dispatch_t *run; void *state; } rk_ent_t;
/* `-fPIC` emits ADR_GOT_PAGE + LD64_GOT_LO12_NC for this external table. jit_loader resolves
   them through a GOT slot it appends to the image, which is inside ADRP range by construction;
   the table itself can therefore live anywhere in the address space. */
extern unsigned char rk_ent[];
#define RK_DISPATCH(part, ctx, groups) ({ rk_ent_t *_e = (rk_ent_t *)rk_ent; \
  _e->run == 0 ? -1 : _e->run(_e->state, (rk_fn_t *)(part), (ctx), (groups)); })
"""

# `rk_ent` is declared by POOL_PRELUDE and carries no address in the text, so the load that compiles
# that text is told the symbol through TinyELF.data_links and CPUProgram resolves the name against the
# CPU device's `sym` table. The source stays address-free, so its disk-cache key is the same in every
# process (a name, unlike an address, is not process-specific).
DATA_LINKS: tuple[tuple[str, str], ...] = (("rk_ent", "rk_ent"),)
#: SOURCE text -> the links the object compiled from it needs. `compile_cached` sees the text the
#: PROGRAM carries and returns bytes, so it cannot set TinyELF itself; it records the text here and
#: the loader reads it back. Cleared by install() and uninstall(), which own the pool's lifetime.
SOURCE_LINKS: dict[str, tuple[tuple[str, str], ...]] = {}

_PRELUDE = POOL_PRELUDE

# The pool's C source. It lives here because this module is the only thing that compiles and
# loads it: an object built at run time, not a shared library and not a separate artifact.
POOL_SOURCE = r'''/* Four-way work pool, linked as an ordinary tinygrad CPU program.
 *
 * Why there is no mutable file-scope state: kernels compiled by tinygrad's ClangCompiler are
 * loaded with `jit_loader`, which lays out only SHT_PROGBITS. SHT_NOBITS is dropped, and writable
 * `.data` lands in the image that CPUProgram maps R-X, so a `static` here would either vanish or
 * fault on the first store. The pool's state is therefore a CPU `Buffer` owned by the caller and
 * passed explicitly as the first argument of every entry point. Nothing in this image is writable
 * and nothing in it is resolved at load time except libc calls, so it can be mapped R-X and
 * reused unchanged across processes.
 *
 * The caller finds `rk_run` through a 16-byte entry table in another tinygrad `Buffer`:
 * `{ run, state }`. Kernel sources declare that table as `extern unsigned char rk_ent[]`; `-fPIC`
 * reaches it through ADR_GOT_PAGE + LD64_GOT_LO12_NC, and `jit_loader` resolves those against a GOT
 * slot it appends to the image itself. An in-image slot is always inside ADRP's +-4 GiB range, so
 * the table can live anywhere in the address space (measured: gemma4-e2b put it 6.6 GB away).
 *
 * Why the kernel loads the table instead of calling `rk_run` directly: a direct CALL26 to this
 * image is usually out of range, and `jit_loader` then appends a trampoline after the image.
 * Loading the pointer keeps the call indirect and cheap, and needs no image-growth bookkeeping.
 *
 * Contract: rk_run(state, fn, args, groups) calls fn(args, 0, g) for g = 0..groups-1, running
 * groups-1 of them on parked workers and one on the caller. Returns 0 on success; a nonzero return
 * means the pool could not start and the caller must run every group serially.
 *
 * fn receives (args, unused, group); args is an opaque pointer the kernel builds locally.
 * `rk_init` must run before any split kernel is loaded; `rk_stop` joins the workers and requires
 * that no rk_run is in flight.
 */
typedef unsigned long rk_thread_t;
extern int pthread_create(rk_thread_t *, const void *, void *(*)(void *), void *);
extern int pthread_join(rk_thread_t, void **);
extern int sched_setaffinity(int, unsigned long, const void *);
extern int sched_getcpu(void);
extern int clock_gettime(int, void *);

typedef struct { unsigned long bits[16]; } rk_cpuset;
typedef void (*rk_fn)(void **, int, int);

#define RK_MAX 4
#define RK_WORKERS (RK_MAX - 1)

typedef struct __attribute__((aligned(64))) {
  volatile int seq;      /* incremented by the caller to publish a task */
  volatile int done;     /* incremented by the worker when its group finishes */
  rk_fn fn;
  void **args;
  int group;
  int cpu;
  double start, end;
  long long worker_ns;
} rk_slot;

struct rk_pool_state;

typedef struct {
  struct rk_pool_state *st;
  int idx;
} rk_worker_arg;

typedef struct rk_pool_state {
  rk_slot slot[RK_WORKERS];
  rk_thread_t tid[RK_WORKERS];
  rk_worker_arg warg[RK_WORKERS];
  int nworkers;          /* groups, including the caller; 4 means three helper threads */
  int nthreads;          /* helper threads actually created */
  int cpu_base;          /* helper i is pinned to cpu_base + i; the caller keeps the rest */
  volatile int started;
  volatile int failed;
  volatile int quit;
  long calls_total, refused_total;
  /* Interval recording, for measuring achieved overlap rather than assuming it. */
  double t0, start[RK_MAX], end[RK_MAX];
  int cpu[RK_MAX];
  /* Time accounting, accumulated over the process, in nanoseconds. `dispatch` is entry-to-return
     of rk_run (so it contains the wake); `caller` is the caller's own group; `worker[i]` is each
     helper's group. */
  volatile long long dispatch_ns, caller_ns, worker_ns[RK_MAX];
} rk_pool_state;

_Static_assert(sizeof(rk_pool_state) <= 4096, "rk_pool_state exceeds the 4 KiB state buffer");

static double rk_now(void) { struct { long s, ns; } t; clock_gettime(1, &t); return t.s * 1e3 + t.ns / 1e6; }

static void *rk_worker(void *opaque) {
  rk_worker_arg *a = (rk_worker_arg *)opaque;
  rk_pool_state *s = a->st;
  int idx = a->idx;
  /* One distinct core per worker. Allowing every worker on all of 4-7 lets the scheduler
     stack two groups on one core and leave another idle -- measured: two groups on cpu7,
     cpu6 unused, which halves the achieved overlap. The caller keeps the same set to itself,
     so it lands on whichever of the four the workers did not take. */
  rk_cpuset set;
  for (int i = 0; i < 16; i++) set.bits[i] = 0;
  set.bits[0] = 1UL << (s->cpu_base + idx);
  sched_setaffinity(0, sizeof(set), &set);
  int seen = 0;
  s->slot[idx].cpu = s->cpu_base + idx;
  for (;;) {
    /* Bounded spin then wfe: wfe keeps the helper cores from burning power between kernels
       (the NPU ioctl blocks for hundreds of ms), while the spin keeps the wake latency low
       for back-to-back calls. */
    int spins = 0;
    while (__atomic_load_n(&s->slot[idx].seq, __ATOMIC_ACQUIRE) == seen) {
      if (__atomic_load_n(&s->quit, __ATOMIC_RELAXED)) return 0;
      if (++spins > 2000) __asm__ volatile("wfe" ::: "memory");
    }
    /* The wake used by rk_stop bumps seq too; quit must be rechecked before running anything,
       otherwise the worker calls the previous job's part function with a dead args pointer. */
    if (__atomic_load_n(&s->quit, __ATOMIC_ACQUIRE)) return 0;
    seen = __atomic_load_n(&s->slot[idx].seq, __ATOMIC_ACQUIRE);
    double w0 = rk_now();
    s->slot[idx].start = w0;
    s->slot[idx].fn(s->slot[idx].args, 0, s->slot[idx].group);
    double w1 = rk_now();
    s->slot[idx].end = w1;
    s->slot[idx].worker_ns += (long long)((w1 - w0) * 1e6);
    __atomic_fetch_add(&s->slot[idx].done, 1, __ATOMIC_RELEASE);
  }
}

unsigned long rk_state_size(void) { return sizeof(rk_pool_state); }

/* Spawn the helpers. Called once per process, before any split kernel is loaded. */
int rk_init(void *state, int nworkers, int cpu_base) {
  rk_pool_state *s = (rk_pool_state *)state;
  if (nworkers < 1) nworkers = 1;
  if (nworkers > RK_MAX) nworkers = RK_MAX;
  if (s->started) return s->failed ? -1 : 0;
  s->nworkers = nworkers;
  s->cpu_base = cpu_base;
  s->started = 1;
  for (int i = 0; i < nworkers - 1; i++) {
    s->warg[i].st = s;
    s->warg[i].idx = i;
    if (pthread_create(&s->tid[i], (void *)0, rk_worker, &s->warg[i]) != 0) { s->failed = 1; break; }
    s->nthreads++;
  }
  return s->failed ? -1 : 0;
}

/* Stop and join. The caller must be sure no rk_run is in flight (true at exit and in tests). */
void rk_stop(void *state) {
  rk_pool_state *s = (rk_pool_state *)state;
  if (!s->started) return;
  __atomic_store_n(&s->quit, 1, __ATOMIC_RELEASE);
  for (int i = 0; i < s->nthreads; i++) __atomic_store_n(&s->slot[i].seq, s->slot[i].seq + 1, __ATOMIC_RELEASE);
  __asm__ volatile("sev" ::: "memory");
  for (int i = 0; i < s->nthreads; i++) pthread_join(s->tid[i], (void **)0);
  s->nthreads = 0;
  s->started = 0;
  __atomic_store_n(&s->quit, 0, __ATOMIC_RELEASE);
}

long rk_calls(void *state) { return ((rk_pool_state *)state)->calls_total; }
long rk_refused(void *state) { return ((rk_pool_state *)state)->refused_total; }
int rk_group_cpu(void *state, int i) {
  rk_pool_state *s = (rk_pool_state *)state;
  if (i < 0 || i >= RK_MAX) return -1;
  return i < RK_WORKERS ? s->slot[i].cpu : s->cpu[i];
}
double rk_group_start(void *state, int i) {
  rk_pool_state *s = (rk_pool_state *)state;
  if (i < 0 || i >= RK_MAX) return 0;
  return (i < RK_WORKERS ? s->slot[i].start : s->start[i]) - s->t0;
}
double rk_group_end(void *state, int i) {
  rk_pool_state *s = (rk_pool_state *)state;
  if (i < 0 || i >= RK_MAX) return 0;
  return (i < RK_WORKERS ? s->slot[i].end : s->end[i]) - s->t0;
}
long long rk_dispatch_total(void *state) { return ((rk_pool_state *)state)->dispatch_ns; }
long long rk_caller_total(void *state) { return ((rk_pool_state *)state)->caller_ns; }
long long rk_worker_total(void *state, int i) {
  rk_pool_state *s = (rk_pool_state *)state;
  if (i < 0 || i >= RK_MAX) return 0;
  return i < RK_WORKERS ? s->slot[i].worker_ns : s->worker_ns[i];
}
void rk_account_reset(void *state) {
  rk_pool_state *s = (rk_pool_state *)state;
  s->dispatch_ns = 0; s->caller_ns = 0;
  for (int i = 0; i < RK_WORKERS; i++) s->slot[i].worker_ns = 0;
  for (int i = 0; i < RK_MAX; i++) s->worker_ns[i] = 0;
}

int rk_run(void *state, rk_fn fn, void **args, int groups) {
  rk_pool_state *s = (rk_pool_state *)state;
  if (!s->started) { s->refused_total++; return -1; }
  if (groups == 0) groups = s->nworkers;   /* the reference's scan passes 0 for "auto" */
  s->calls_total++;
  s->t0 = rk_now();
  if (groups > s->nworkers || groups < 1) return -1;
  if (s->failed) { s->refused_total++; return -1; }
  int workers = groups - 1;
  for (int i = 0; i < workers; i++) {
    s->slot[i].done = 0;
    s->slot[i].fn = fn;
    s->slot[i].args = args;
    s->slot[i].group = i;
    __atomic_store_n(&s->slot[i].seq, s->slot[i].seq + 1, __ATOMIC_RELEASE);
  }
  __asm__ volatile("sev" ::: "memory");
  s->cpu[groups - 1] = sched_getcpu();
  s->start[groups - 1] = rk_now();
  double c0 = s->start[groups - 1];
  fn(args, 0, groups - 1);                     /* the caller runs the last group */
  s->end[groups - 1] = rk_now();
  s->caller_ns += (long long)((s->end[groups - 1] - c0) * 1e6);
  /* Wait by spinning with a periodic `sev`, never by sleeping on `wfe`.
     Measured: a `wfe` wait costs up to **145 us per dispatch** whenever a worker finishes before
     the caller's own part does, because nothing signals the caller's event -- it wakes on the next
     timer interrupt. A no-op part (workers finish instantly) showed the full stall: 0.24 us at one
     group, 39 us at two, 85 at three, 150 at four. The reference's `await_exit` spins with
     `sev` every 64 ticks for the same reason. Spinning is bounded by the work itself, and the
     workers re-enter their own spin/wfe after `done`. */
  for (int i = 0; i < workers; i++) {
    unsigned tick = 0;
    while (__atomic_load_n(&s->slot[i].done, __ATOMIC_ACQUIRE) == 0) {
      if (!(tick++ & 63)) __asm__ volatile("sev" ::: "memory");
      else __asm__ volatile("" ::: "memory");
    }
  }
  s->dispatch_ns += (long long)((rk_now() - s->t0) * 1e6);
  return 0;
}
'''

_POOL = None   # {"img":Buffer,"state":Buffer,"entry":Buffer,"syms":{name:offset},"failed":bool}

def pool_ready() -> bool:
  """True once the pool image is loaded and its entry table is published."""
  return _POOL is not None


def pool_failed() -> bool:
  """True when the helpers could not be spawned; every dispatch then runs serially."""
  return _POOL is not None and _POOL["failed"]


def _pool_install() -> None:
  global _POOL
  if _POOL is not None: return
  import ctypes, struct
  from tinygrad.device import Device, BufferSpec
  from tinygrad.runtime.support.jit_program import JITProgram
  # An ordinary CPU program: compiled by ClangCompiler, relocated by jit_loader, mapped R-X.
  img = JITProgram(POOL_SOURCE)
  dev = Device["CPU"]
  state = dev.allocator.alloc(RK_STATE_BYTES, BufferSpec(nolru=True))
  entry = dev.allocator.alloc(16, BufferSpec(nolru=True))
  state.host[:] = bytes(RK_STATE_BYTES)
  entry.host[:] = bytes(16)
  # { run, state } -- written once, before any kernel is loaded, and never again.
  entry.host[:16] = struct.pack("<QQ", img.addr("rk_run"), state.buf)
  init = img.fn("rk_init", ctypes.c_int, ctypes.c_void_p, ctypes.c_int, ctypes.c_int)
  failed = init(state.buf, POOL_WORKERS, POOL_CPU_BASE) != 0
  _POOL = {"img": img.img, "state": state, "entry": entry, "syms": img.syms, "failed": failed}


def pool_stats() -> dict:
  """Pool counters, for tests and the benchmark report. Never called on the dispatch path."""
  if _POOL is None: return {}
  import ctypes
  p, base, st = _POOL, _POOL["img"].buf, _POOL["state"].buf
  def fn(name, restype, *args): return ctypes.CFUNCTYPE(restype, *args)(base + p["syms"][name])
  calls, refused = fn("rk_calls", ctypes.c_long, ctypes.c_void_p), fn("rk_refused", ctypes.c_long, ctypes.c_void_p)
  dispatch, caller = fn("rk_dispatch_total", ctypes.c_longlong, ctypes.c_void_p), fn("rk_caller_total", ctypes.c_longlong, ctypes.c_void_p)
  worker = fn("rk_worker_total", ctypes.c_longlong, ctypes.c_void_p, ctypes.c_int)
  n = calls(st)
  return {"calls": n, "refused": refused(st), "failed": p["failed"],
          "dispatch_us": dispatch(st) / 1e3 / n if n else 0.0,
          "caller_us": caller(st) / 1e3 / n if n else 0.0,
          "worker_us": [worker(st, i) / 1e3 / n if n else 0.0 for i in range(POOL_WORKERS - 1)]}


def uninstall() -> None:
  """Join the helpers and drop the image and state.

  Loaded kernels have the old entry-table address patched into their code, so the runtime cache
  must be cleared here; otherwise a later run could jump into a freed mapping. Reinstalling then
  loads every kernel again against the new table.
  """
  global _POOL
  if _POOL is None: return
  import ctypes
  from tinygrad.device import Device
  from tinygrad.engine.realize import runtime_cache
  ctypes.CFUNCTYPE(None, ctypes.c_void_p)(_POOL["img"].buf + _POOL["syms"]["rk_stop"])(_POOL["state"].buf)
  runtime_cache.clear()
  Device["CPU"].sym.pop("rk_ent", None)
  SOURCE_LINKS.clear()
  _POOL = None


def _wrapper(name: str, arg: str, var: str, n: int, threads: int) -> str:
  """Entry point: unpack nothing, dispatch four groups through the pool.

  `group` is an argument, not file-scope state: data at file scope in a jit_loader'd kernel
  resolves to address 0 on this tree (measured), which is why the reference's `_part(...,
  group)` signature works and a static pool cannot.
  """
  return f"""
/* --- {threads}-way split over {var} of {n} iterations, dispatched through the in-process pool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void {name}_part(unsigned char *restrict {arg}, int group);
static void {name}_group(void **ctx, int unused, int group);
void {name}(unsigned char *restrict {arg}) {{
  void *ctx[1];
  ctx[0] = (void *){arg};
  if (RK_DISPATCH({name}_group, ctx, {threads}) != 0)
    for (int g = 0; g < {threads}; g++) {name}_part({arg}, g);
}}
static void {name}_group(void **ctx, int unused, int group) {{
  (void)unused;
  {name}_part((unsigned char *)ctx[0], group);
}}
"""

def _match_brace(src: str, open_idx: int) -> int:
  depth = 0
  for i in range(open_idx, len(src)):
    if src[i] == "{": depth += 1
    elif src[i] == "}":
      depth -= 1
      if depth == 0: return i
  raise ValueError("unbalanced braces")


def split_source(src: str, name: str, occurrence: int, threads: int) -> str | None:
  """Return the transformed source, or None when this source is not splittable."""
  m = _ENTRY.search(src)
  if m is None or m.group("name") != name: return None
  body_open = m.end() - 1
  body_close = _match_brace(src, body_open)
  body = src[body_open + 1:body_close]

  loops = list(_FOR.finditer(body))
  # Prefer the recorded occurrence. Fall back to the largest literal-bound loop, because in-model
  # the emitted text is not always the archived text (WORD_LOAD runs first), and a named
  # occurrence that does not exist there silently disabled every entry: `transforms applied: NONE`
  # while the sources were demonstrably rewritten. Every kernel in THREAD_SPLIT was verified by
  # split-bench/bench_kernel.py to have a splittable loop, so the fallback stays within the measured
  # set, and parity (decode_gate/ab parity) is the gate on the choice.
  splittable = [l for l in loops if l.group("bound").strip().isdigit() and int(l.group("bound").strip()) >= MIN_ITERS]
  if occurrence < len(loops) and loops[occurrence] in splittable:
    loop = loops[occurrence]
  elif splittable:
    loop = max(splittable, key=lambda l: int(l.group("bound").strip()))
  else:
    return None
  bound = loop.group("bound").strip()
  n, var = int(bound), loop.group("v")

  part_body = body[:loop.start()] + \
    f"for (int {var} = {n} * group / {threads}; {var} < {n} * (group + 1) / {threads}; {var}++)" + body[loop.end():]
  arg = m.group("arg")
  preamble, rest = src[:m.start()], src[body_close + 1:]
  wrapper = _wrapper(name, arg, var, n, threads) + \
    f"static void {name}_part(unsigned char *restrict {arg}, int group) {{{part_body}\n}}\n"
  return preamble + _PRELUDE + wrapper + rest


HITS: dict[str, int] = {}
NOOP_HITS: dict[str, int] = {}
CALLS: dict[str, int] = {}
DUMP_DIR: pathlib.Path | None = None


# --- word loads: replace four consecutive byte loads assembled into one f32 with one 4-byte load ---
# The emitted code reconstructs floats from byte-addressed buffers:
#   (__builtin_bit_cast(float, (unsigned int)(((unsigned int)(b0))+(((unsigned int)(b1))<<8u)+
#                                           (((unsigned int)(b2))<<16u)+(((unsigned int)(b3))<<24u))))
# where b0..b3 are four `unsigned char` loads from consecutive addresses. On a little-endian host
# that expression is exactly a 4-byte load at b0's address, so the rewrite is bit-exact; the dead
# byte loads are then eliminated by the compiler. 13.79 ms of decode CPU kernel time (manifest) is
# in kernels carrying this pattern, and ablating the elementwise class moved the wall 14.55 ms, so
# the transfer factor is ~0.77.
WORD_LOAD = True
WORD_LOAD_HITS: dict[str, int] = {}
# Scoped by name, like THREAD_SPLIT, and for a measured reason: applied to every kernel the
# rewrite regressed the 128-token prefill by 37% (ab_prefill ABBA, ratio 0.7314, 0/8 pairs), which
# is the frozen target. These seven are the decode kernels that carry the pattern and are not
# prefill shapes -- prefill has E_1024_32_4_4 and E_32_32_128_4, not E_1024_4 and E_32_32_128_4's
# neighbours. Decode measured +1.55% (ratio 1.0155, 10/12 pairs).
WORD_LOAD_KERNELS = {"E_2_16_32_4", "E_1024_4", "E_640_4", "E_8_32_4_4", "E_16_32_2_4",
                     "E_4_32_2_4_2", "r_16_32_4",
                     # Qwen3.5-2B's version of the same dequant assembly: same four-consecutive-byte
                     # `bit_cast(float, b0 + (b1<<8) + (b2<<16) + (b3<<24))` pattern, 32 scalar byte
                     # loads per inner iteration. Captured at qwen35-2b-src/E_16_32_4.c.
                     "E_16_32_4"}

_LOAD4_HELPER = ("static __attribute__((always_inline)) unsigned int rk_pack_load4(const unsigned char *p)"
                 "{ unsigned int v; __builtin_memcpy(&v, p, 4); return v; }\n")
_BYTE_DECL = re.compile(r"unsigned char (\w+) = \(\*\(\(\(unsigned char\*\)\((\w+)\)\)\+([^;]+?)\)\);")
_BITCAST = "__builtin_bit_cast(float, "
_UINT = "(unsigned int)"

def _balanced(src: str, i: int) -> int:
  depth = 0
  for j in range(i, len(src)):
    if src[j] == "(": depth += 1
    elif src[j] == ")":
      depth -= 1
      if depth == 0: return j
  return -1

def _split_off(expr: str) -> tuple[str, int]:
  e = expr.strip()
  while e.startswith("(") and e.endswith(")"): e = e[1:-1].strip()
  m = re.match(r"^(.*?)\+\s*(\d+)$", e)
  if m: return m.group(1).strip(), int(m.group(2))
  if e.isdigit(): return "", int(e)
  return e, 0

def _brackets_ok(text: str) -> bool:
  pairs = {")": "(", "]": "[", "}": "{"}
  stack = []
  for ch in text:
    if ch in "([{": stack.append(ch)
    elif ch in pairs:
      if not stack or stack.pop() != pairs[ch]: return False
  return not stack

def word_loads(src: str) -> str:
  """Rewrite four-consecutive-byte -> f32 assembly into a single 4-byte load (bit-exact)."""
  decls = {m.group(1): (m.group(2), m.group(3)) for m in _BYTE_DECL.finditer(src)}
  out, pos, sites = [], 0, 0
  while (i := src.find(_BITCAST, pos)) != -1:
    j = src.find(_UINT, i + len(_BITCAST))
    if j == -1 or j > i + len(_BITCAST) + 2: out.append(src[pos:i + len(_BITCAST)]); pos = i + len(_BITCAST); continue
    so = j + len(_UINT)
    if so >= len(src) or src[so] != "(": out.append(src[pos:so]); pos = so; continue
    sc = _balanced(src, so)
    inner = src[so + 1:sc]
    names = re.findall(r"\(unsigned int\)\((\w+)\)", inner)
    shifts = re.findall(r"<<(\d+)u", inner)
    ok = len(names) == 4 and shifts == ["8", "16", "24"] and all(n in decls for n in names)
    if ok:
      ptr0, off0 = decls[names[0]]
      offbase0, first0 = _split_off(off0)
      for k, n in enumerate(names):
        ptr, off = decls[n]
        offbase, o = _split_off(off)
        if ptr != ptr0 or offbase != offbase0 or o != first0 + k: ok = False; break
    if not ok:
      out.append(src[pos:sc + 1]); pos = sc + 1; continue
    out.append(src[pos:i])
    out.append(f"__builtin_bit_cast(float, rk_pack_load4((const unsigned char*)({ptr0}) + ({off0.strip()})))")
    sites += 1
    pos = sc + 2          # also consume the bitcast call's own closing paren
  out.append(src[pos:])
  if sites == 0: return src
  rewritten = "".join(out)
  # Fail-safe: a compiler-boundary rewrite must leave every bracket balanced. If it does not, the
  # rewrite is wrong and the untransformed source is used instead of emitting a broken kernel.
  if not (_brackets_ok(rewritten) and _brackets_ok(src)):
    return src
  WORD_LOAD_HITS["sites"] = WORD_LOAD_HITS.get("sites", 0) + sites
  return _LOAD4_HELPER + rewritten

NOOP: set[str] = set()

# DeepSeekOCR's two expert GEMV bodies. `moe_q8` replaces the scalar Q8_0 loop with int8 dot
# products and quantises the activation per row; it is a numerics change (documented there), and it
# only fires on a source whose shape literals match the body it was written for.
try:
  import moe_q8
except ImportError:   # the transform is still complete without the expert bodies
  moe_q8 = None
MOE_HITS: dict[str, int] = {}

def _noop_source(src: str, name: str) -> str | None:
  """Replace a kernel body with a no-op, keeping its exact ABI. ABLATION ONLY.

  Answers "does this kernel's time reach the wall?", which multiplying us/call by calls cannot:
  the fills moved the wall 5 ms for 15 ms of kernel, so the transfer factor is not 1.
  """
  m = _ENTRY.search(src)
  if m is None or m.group("name") != name: return None
  body_open = m.end() - 1
  body_close = _match_brace(src, body_open)
  return src[:body_open + 1] + f"\n  (void){m.group('arg')};\n" + src[body_close:]


def transform_linked(src: str) -> str:
  """`transform(src)`, recording the link for `src` when the result references the pool table.

  Keyed on the text that went IN, because that is the SOURCE the PROGRAM carries and what the
  loader can look up; the split text is only ever the object's input, never a ProgramInfo.
  A source can carry `RK_DISPATCH`/`rk_ent` before the split (swiglu, gelu, the fused NPU
  linear), so "the text changed" is not the condition; the symbol's presence is.
  """
  out = transform(src)
  if out is not src or "rk_ent" in out: SOURCE_LINKS[src] = DATA_LINKS
  return out


def transform(src: str, split_only: bool = False) -> str:
  # Idempotent: a source that already carries the pool dispatch must never be wrapped again. The
  # wrapper declares `static void NAME_part(...)`, so `_part` is the marker; the dispatch itself goes
  # through the `rk_ent` entry table, which is what keeps the source free of process-specific values.
  if "_part" in src: return src
  m = _ENTRY.search(src)
  key = m.group("name") if m else (re.search(r"void\s+(\w+)\s*\(", src).group(1)
                                   if re.search(r"void\s+(\w+)\s*\(", src) else "<none>")
  CALLS[key] = CALLS.get(key, 0) + 1
  if DUMP_DIR is not None:
    # Different sources can share a kernel NAME (the name encodes shapes only), and a name-keyed dump
    # keeps whichever compiled last -- which is how three distinct 1024-wide ops hid behind E_256_4.
    DUMP_DIR.mkdir(parents=True, exist_ok=True)
    import hashlib
    (DUMP_DIR / f"{key}.{hashlib.sha256(src.encode()).hexdigest()[:6]}.c").write_text(src)
  # The passes CHAIN. They used to return early, and since every decode kernel in THREAD_SPLIT is
  # also in WORD_LOAD_KERNELS, `word_loads` returned first and the split never ran: that is the
  # whole of "transforms applied: NONE" in every capture. Each pass is a rewrite of the same text,
  # so the order is word loads, then the no-op replacement, then the split.
  out = src
  if moe_q8 is not None:
    replaced = moe_q8.rewrite(out, key)
    if replaced is not None:
      MOE_HITS[key] = MOE_HITS.get(key, 0) + 1
      out = replaced
  if WORD_LOAD and key in WORD_LOAD_KERNELS and not split_only:
    out = word_loads(out)
  if key in NOOP:
    replaced = _noop_source(out, key)
    if replaced is not None:
      NOOP_HITS[key] = NOOP_HITS.get(key, 0) + 1
      out = replaced
  for pattern, required, occurrence in GUARDED_SPLITS:
    if pattern.match(key) and all(lit in out for lit in required):
      split = split_source(out, key, occurrence, THREAD_SPLIT_THREADS)
      if split is not None:
        HITS[key] = HITS.get(key, 0) + 1
        return split
  for name, occurrence in THREAD_SPLIT.items():
    if name not in out: continue
    split = split_source(out, name, occurrence, THREAD_SPLIT_THREADS)
    if split is not None:
      HITS[name] = HITS.get(name, 0) + 1
      return split
  entry = _ENTRY.search(out)
  if entry is not None and THREAD_SPLIT_PATTERNS:
    for pattern, occurrence in THREAD_SPLIT_PATTERNS:
      if pattern.match(entry.group("name")):
        split = split_source(out, entry.group("name"), occurrence, THREAD_SPLIT_THREADS)
        if split is not None:
          HITS[entry.group("name")] = HITS.get(entry.group("name"), 0) + 1
          return split
  return out


def install() -> None:
  """Load the pool and patch ClangCompiler.compile_cached so the transform is part of the key.

  Kernels resolve the pool through `rk_ent`, a 16-byte entry table {run, state} in a CPU Buffer.
  `-fPIC` emits a GOT-relative load for it, and `elf_loader` implements that by appending a slot
  inside the kernel image, so the table's address is not range-constrained. Nothing
  process-specific enters the source, so the disk-cache key is the same in every process.
  """
  import os as _os
  global DUMP_DIR
  _pool_install()
  from tinygrad.device import Device
  Device["CPU"].sym["rk_ent"] = _POOL["entry"].buf
  # the loader reads a compiler's source_links, and marks belong to the pool it is now serving
  SOURCE_LINKS.clear()
  Device["CPU"].compiler.source_links = SOURCE_LINKS
  if (_d := _os.getenv("TS_DUMP")) is not None: DUMP_DIR = __import__("pathlib").Path(_d)
  from tinygrad.runtime.support.compiler_cpu import ClangCompiler
  if not getattr(ClangCompiler, "_rk_split_installed", False):
    original = ClangCompiler.compile_cached

    def compile_cached(self, src: str) -> bytes:
      return original(self, transform_linked(src))

    ClangCompiler.compile_cached = compile_cached
    ClangCompiler._rk_split_installed = True
  if not getattr(install, "_atexit", False):
    import atexit
    def report() -> None:
      top = sorted(CALLS.items(), key=lambda kv: -kv[1])[:12]
      print(f"\n[thread_split] compile_cached calls {sum(CALLS.values())}, names {top}", flush=True)
      print(f"[thread_split] transforms applied: {HITS or 'NONE'}", flush=True)
      if (s := pool_stats()): print(f"[thread_split] pool {s}", flush=True)
      if MOE_HITS: print(f"[thread_split] expert bodies replaced: {MOE_HITS}", flush=True)
    atexit.register(uninstall)   # LIFO: report runs first, then the workers are joined
    atexit.register(report)
    install._atexit = True


if __name__ == "__main__":
  import json, pathlib, sys
  log = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/prof-merged.log"
  want = sys.argv[1] if len(sys.argv) > 1 else "E_393216_3"
  for line in log.read_text().splitlines():
    if not line.strip() or not line.lstrip().startswith("{"): continue
    try: ev = json.loads(line)
    except json.JSONDecodeError: continue
    if ev.get("name") == want:
      out = split_source(ev["head"], want, THREAD_SPLIT.get(want, 0), THREAD_SPLIT_THREADS)
      print(out if out else "not splittable")
      break
