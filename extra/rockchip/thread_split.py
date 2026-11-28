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

_PRELUDE = """
typedef void rk_fn_t(void **, int, int);
typedef int rk_dispatch_t(rk_fn_t *, void **, int);
"""


def pool_address() -> int:
  """Address of rk_run inside librkpool.so.

  The address is baked into the emitted source as an integer, exactly as the reference embeds
  its dispatcher into `rockchip_norm_quantize`. It must therefore be resolved before compile,
  and it changes per process, so the source (and hence the disk cache key) changes too.
  """
  import ctypes, pathlib as _p
  so = _p.Path(__file__).resolve().parent / "librkpool.so"
  if not so.exists():
    raise RuntimeError(f"{so} missing: build it with `clang -shared -fPIC -O2 -o librkpool.so rkpool.c -lpthread`")
  lib = ctypes.CDLL(str(so))
  return ctypes.cast(lib.rk_run, ctypes.c_void_p).value


def _wrapper(name: str, arg: str, var: str, n: int, threads: int, address: int) -> str:
  """Entry point: unpack nothing, dispatch four groups through the pool.

  `group` is an argument, not file-scope state: data at file scope in a jit_loader'd kernel
  resolves to address 0 on this tree (measured), which is why the reference's `_part(...,
  group)` signature works and a static pool cannot.
  """
  return f"""
/* --- {threads}-way split over {var} of {n} iterations, dispatched through librkpool --- */
/* CPUProgram jumps to offset 0, so the ENTRY must be the first definition emitted.
   Putting _group first makes every call execute _group with a garbage group index: it runs one
   quarter of the work and never reaches the pool. That is measured, not hypothetical. */
static void {name}_part(unsigned char *restrict {arg}, int group);
static void {name}_group(void **ctx, int unused, int group);
void {name}(unsigned char *restrict {arg}) {{
  void *ctx[1];
  ctx[0] = (void *){arg};
  /* The target must be loaded from memory. A materialised constant call never reaches the
     pool through jit_loader (measured: returns nonzero, fallback runs, no speedup), while this
     volatile round-trip does (measured: rc=0 and the workers write the output). */
  volatile unsigned long target[2];
  target[0] = {address}ULL >> 32; target[1] = {address}ULL & 0xFFFFFFFFUL;
  unsigned long addr = (target[0] << 32) | target[1];
  rk_dispatch_t *fp = (rk_dispatch_t *)addr;
  if (fp({name}_group, ctx, {threads}) != 0)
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
  wrapper = _wrapper(name, arg, var, n, threads, pool_address()) + \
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


def transform(src: str, split_only: bool = False) -> str:
  # Idempotent: a source that already carries the pool dispatch must never be wrapped again. The
  # wrapper declares `static void NAME_part(...)`, so `_part` is the marker; the dispatcher itself
  # is called through a baked address, not by the `rk_run` symbol.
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
  """Patch ClangCompiler.compile_cached so the transform is part of the cache key.

  The emitted code calls `rk_run` as an ordinary undefined symbol. `jit_loader` resolves those
  against the libraries already loaded in the process, so the pool must be in the process with
  RTLD_GLOBAL *before* the kernel is loaded. That removes the baked address entirely: a baked
  address makes the source (and therefore the disk-cache key) process-specific, and a cache hit
  from another process would jump to an address that means something else here.
  """
  import ctypes, pathlib as _p
  so = _p.Path(__file__).resolve().parent / "librkpool.so"
  if not so.exists():
    raise RuntimeError(f"{so} missing: clang -shared -fPIC -O2 -o librkpool.so rkpool.c -lpthread")
  # jit_loader resolves undefined symbols through tinygrad's own DLL registry, so the pool must
  # be registered there -- a plain ctypes.CDLL with RTLD_GLOBAL is invisible to it.
  from tinygrad.runtime.support.c import DLL
  if "rkpool" not in DLL._loaded_:
    DLL._loaded_["rkpool"] = ctypes.CDLL(str(so), mode=ctypes.RTLD_GLOBAL)
  # Patch ClangCompiler only, and put the transform *inside* whatever wrapper is already there.
  # Patching the base class instead overwrote `dump_decode_kernels.py`'s inner
  # `observe_actual` wrapper, which is how the capture joins a kernel to its source; with that
  # overwritten the capture reported 0 exact sources for every kernel, including the ones it had
  # recorded before. WORD_LOAD's helper appears in the captured decode sources, which is the proof
  # that this single-class hook does reach the generated kernels.
  import os as _os
  global DUMP_DIR
  if (_d := _os.getenv("TS_DUMP")) is not None: DUMP_DIR = __import__("pathlib").Path(_d)
  from tinygrad.runtime.support.compiler_cpu import ClangCompiler
  if getattr(ClangCompiler, "_rk_split_installed", False): return
  original = ClangCompiler.compile_cached

  def compile_cached(self, src: str) -> bytes:
    return original(self, transform(src))

  ClangCompiler.compile_cached = compile_cached
  ClangCompiler._rk_split_installed = True

  import atexit
  def report() -> None:
    top = sorted(CALLS.items(), key=lambda kv: -kv[1])[:12]
    print(f"\n[thread_split] compile_cached calls {sum(CALLS.values())}, names {top}", flush=True)
    print(f"[thread_split] transforms applied: {HITS or 'NONE'}", flush=True)
    if MOE_HITS: print(f"[thread_split] expert bodies replaced: {MOE_HITS}", flush=True)
  atexit.register(report)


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
