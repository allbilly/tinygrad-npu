# The reference's decode kernels, by name and count

> **Ends before the current gate state.** The K-split section closes on "gate still failing". The
> control gate (GATE OK), the payload-diff invalidation, and the reference's own exact-but-slower
> K-split are in `../k-split-gate.md`. Its 153.20 rows are 7-step figures; the reproduced value is
> 153.451.

Method: `ref_kernel_counts.py` runs **inside** the reference tree with its own environment and argv,
lifted out of `ref-profile/run.sh` by `ref_kernel_counts.sh` (36 flags; only `--runs 1` and `--report`
to a scratch path are changed, because this run is for counting, not timing). The hook wraps
`NativeReplay.__init__`, which stores `self.calls = [call.without_after for call in linear.src]`; each
built plan is therefore one token's kernel list. `captured_calls` in the reference report aggregates by
device only, which is why this row had no denominator until now.

Two plans are built: **plan 0 = decode** (1695 calls, 34 distinct, 203 `int8_1_*` linear kernels
matching the 203 submits/token in `benchmark.md`), plan 1 = prefill (2830 calls, m=64 kernels).

## Decode plan, complete

| calls | kernel | | calls | kernel |
| --: | --- | --- | --: | --- |
| 406 | *(unnamed: stores/copies)* | | 32 | `rockchip_int8_1_18432_2560` |
| 171 | `rockchip_dequantize` | | 32 | `rockchip_int8_swiglu_pack` |
| 154 | `E` | | 32 | `E_272_4` |
| 107 | `rockchip_quantize` | | 32 | `rockchip_int8_1_2560_1024` |
| 98 | `E_640_4` | | 24 | `rockchip_int8_1_12352_2560` |
| 96 | `rockchip_int8_1_2560_4096` | | 24 | `E_8192_4` |
| 65 | `r_640_4` | | 24 | `E_8192_3` |
| 64 | `E_1040_4` | | 24 | `rockchip_cpu_gated_delta_scan` |
| 48 | `E_8_4` | | 24 | `r_32_32_4` |
| 48 | `r_16_32_4` | | 24 | `E_8_32_4_4` |
| 48 | `E_1024_4` | | 10 | `rockchip_int8_1_24384_2560` |
| 48 | `E_2_16_32_4` | | 8 | `rockchip_int8_1_10240_2560` |
| 8 | `r_16_64_4` | | 8 | `r_4_64_4` |
| 8 | `E_16_32_2_4` | | 8 | `E_4_32_2_4_2` |
| 8 | `rockchip_cpu_attention` | | 8 | `E_16_64_4` |
| 1 | `cpu_packed_q8_embedding` | | 1 | `E_62080_4` |
| 1 | `rockchip_int8_1_4480_2560` | | 1 | `gpt2_argmax` |

## Against our census (`results/steady-census.log`, 850 calls)

| kernel | ours | reference | delta |
| --- | --: | --: | --- |
| `E_2_16_32_4` (conv+silu+quantise) | 48 | 48 | 0 |
| `E_640_4` | 97 | 98 | +1 |
| `r_16_32_4` | 48 | 48 | 0 |
| `E_8_32_4_4` | 24 | 24 | 0 |
| `E_8192_4` | 24 | 24 | 0 |
| `E_8192_3` | 24 | 24 | 0 |
| `E_16_64_4` | 8 | 8 | 0 |
| `E_62080_4` | 1 | 1 | 0 |
| `E_1024_4` | 72 | 48 | **-24** |
| `E_8_4` | 24 | 48 | **+24** |
| total calls | **850** | **1695** | +845 |

Same-named kernels are called the **same number of times** in both trees, and the reference executes
*twice* as many calls in total. Therefore the +7.0 ms elementwise delta is **per-call cost on the same
kernels**, not call count -- and the arithmetic of the largest such kernel (`E_2_16_32_4` vs
`r_2_16_32_4_32_4`) was already shown to be identical fp32 in both trees.

## Three structural differences this table exposes

1. **278 separate quantise/dequantise calls.** The reference runs `rockchip_quantize` 107 and
   `rockchip_dequantize` 171 times per token, as separate kernels. Ours are inside the fused Linear's
   C function, so we execute 278 fewer calls and still lose -- the reference's separation is cheaper
   per unit of work.
2. **`rockchip_int8_swiglu_pack` (32 calls).** Their SwiGLU is fused into the int8 linear path, not a
   standalone elementwise kernel; ours was `E_3072_3` (32 calls) and a standalone float4 replacement
   measured 0.9983.
3. **GEMM widths.** Their fused gate/up is one `18432x2560` (32 calls); we run two `9216x2560`
   (64 calls). Their lm_head is `24384x2560` (10); ours `24576x2560` (10). Their qkv+gate is
   `12352x2560` (24); ours `12288x2560` (24).

## Next measurement

The per-call gap now has a place to be measured: the reference ships **88 prebuilt ELFs** and its
generated elementwise kernels are among them (no C source), while every one of ours is compiled in
process with `clang -O2`. Whether those prebuilt objects carry vectorisation we do not emit is a
disassembly question, not a timing one, and it is the last unexplained factor on this row.

## Per call, against the reference's own decode profile

`per-call.md` (generated) joins our `steady-census-plain.log` to
`ref-phase2/report.json` `native_execution.decode.profile` -- 25 decode tokens totalling
**153.5 ms/token**, i.e. the same performance as the 153.2 target, so the profile is a valid column.

| kernel | calls o/r | us/call ours | us/call ref | ratio |
| --- | ---: | --: | --: | --: |
| `E_2_16_32_4` | 48/48 | 101.9 | 44.8 | 2.27x |
| `E_1024_4` | 72/48 | 31.0 | 13.5 | 2.29x |
| `r_16_32_4` | 48/48 | 34.5 | 10.0 | **3.45x** |
| attention | 8/8 | 119.0 | 55.0 | 2.16x |
| `E_8192_4` | 24/24 | 23.2 | 17.4 | 1.33x |
| `E_640_4` | 97/98 | 7.4 | 7.1 | 1.05x |
| `E_8_32_4_4` | 24/24 | 60.9 | 66.3 | **0.92x** |
| `E_3072_3` vs `swiglu_pack` | 32/32 | 33.6 | 55.5 | **0.61x** |
| `linear 2560x4096` | 96/96 | 413.4 | 355.6 | 1.16x |
| GDN scan | 24/24 | 184.9 | 172.0 | 1.08x |

The wall gap decomposes to **+12.9 ms of 15.18** across these rows, and two rows are already faster
than the reference. The gap is therefore not a single cause: it is the GDN trio
(`E_2_16_32_4`, `E_1024_4`, `r_16_32_4` = 5.5 ms) plus the `2560x4096` linear (5.6 ms).

## What is left to explain, and the one hypothesis it isolates

Ours are slower per call on kernels whose **arithmetic was shown identical** (`E_2_16_32_4` vs
`r_2_16_32_4_32_4`: same 4-tap dot, same `*-1.442695`, same `/(1+exp)`, both fp32) and whose call
counts are equal. The reference's prebuilt objects are not dramatically vectorised either (~10 vector
FP ops against 54 scalar in `E_2_16_32_32_4_4`). What has not been compared is the **compilation**:
ours are built in process by `clang -O2 -mcpu=native` (which resolves to `cortex-a76` here -- verified),
theirs ship prebuilt. `r_16_32_4` is a reduction and is 3.45x slower, which is the signature of a loop
clang declines to vectorise at `-O2`.

Next experiment, no model load needed: compile the captured `r_16_32_4` and `E_2_16_32_4` sources with
`-O2` and `-O3`, compare instruction mix and time them on the same inputs, and check bitwise equality
(a reduction must not be reassociated). If `-O3` closes part of a 3.45x, it is one flag for every
kernel in the tree.

## `-O2` vs `-O3`: refuted in one command

`split-bench/bench_flags.py` compiles the **same captured source** at both levels, links the same
pool, feeds identical input bytes and requires byte equality:

| kernel | insns -O2 | insns -O3 | vec -O2 | vec -O3 | us/call -O2 | us/call -O3 | bitwise |
| --- | --: | --: | --: | --: | --: | --: | --- |
| `r_16_32_4` | 346 | 346 | 24 | 24 | 26.96 | 26.90 | equal |
| `E_2_16_32_4` | 357 | 357 | 33 | 33 | 49.15 | 49.04 | equal |
| `E_1024_4` | 350 | 357 | 29 | 29 | 45.08 | 45.26 | equal |
| `E_8_32_4_4` | 716 | 715 | 54 | 54 | 59.87 | 59.98 | equal |

`-O3` emits the same instruction counts and the same vectorisation, so it cannot explain a 2-3x
per-call gap. The flag hypothesis is closed; it must not be proposed again without new evidence.

## What the isolated numbers expose instead

Every captured variant was timed, because `source_for` deliberately picks only the largest row:

| kernel | variants (us/call) | in-model (census) | in-model / isolated |
| --- | --- | --: | --: |
| `E_2_16_32_4` | 49.10, 49.17 | 101.9 | **2.07x** |
| `r_16_32_4` | 26.91, 26.86 | 34.5 | 1.28x |
| `E_1024_4` | 45.47, 6.16, 6.09 | 31.0 | 1.3-1.7x |

Per kernel, that splits the row into two different causes -- it is not one story:

| kernel | ours isolated | ours in-model | ref in-model | reading |
| --- | --: | --: | --: | --- |
| `E_2_16_32_4` | 49.1 | 101.9 | **44.8** | code at parity with the reference; the 2.07x is **in-model overhead** |
| `r_16_32_4` | 26.9 | 34.5 | **10.0** | **2.7x is in the kernel's own code**, not the environment |
| `E_1024_4` | 45.5 (and 6.1, 6.1) | 31.0 | 13.5 | depends on which variant the model calls; unresolved until the mix is known |

So `E_2_16_32_4`'s +2.74 ms is an in-model execution cost (cache residency, per-layer weight
streaming), while `r_16_32_4`'s +1.18 ms is genuinely slower code for the same name and call count.

Caveat that must be checked before acting: the isolated sources come from `decode-kernels-fast3`
(283 submits, before the attention change), while the census is the current tree (259 submits). The
name fixes the loop geometry but not necessarily every operation in the body.

## RETRACTED: the per-call ratios (M122)

Everything above that pairs our per-call time with the reference profile's per-call time **by kernel
name** is withdrawn. Two checks:

* The reference's own `r_16_32_4` source, compiled here and timed on identical buffers, costs
  **42.3 us** (variants 42.27 and 41.59) against the profile's **10.0 us** for the same name. The
  loops match (16x32) but the data sizes in the signature are prefill-shaped; a name does not fix the
  geometry.
* `E_2_16_32_4` and `E_1024_4` have no reference artefact at all -- `c-model/E_2_16_32_4__*` and
  `c-model/elf/E_2_16_32_4__*` are both empty -- so those ratios compared our kernel with one that
  was never captured.

The profile itself is sound: its rows sum to 14.91 + 138.0 = 152.9 ms/token against a 153.2 wall.
So the reference-side **totals** stand and the per-name ratios do not. `per-call.md` is kept only as
the record of the attempt.

## The in-model penalty: candidate mechanisms, tested and excluded

Ours isolated vs in-model, same source and same harness: `E_2_16_32_4` 48.7 -> 101.9 us (2.09x),
`r_16_32_4` 26.9 -> 34.5, `E_1024_4` 44.9 -> 31.0. Two candidate causes were tested and both fail:

| mechanism | test | result |
| --- | --- | --- |
| cold per-layer weights (isolation reuses one hot set) | rotate **24** distinct buffer sets per call instead of one | 48.67 -> 52.29 us (+7%), 26.88 -> 28.60, 44.90 -> 48.03 -- **not** the 2.09x |
| denormal operands in the exp2 polynomial | set FPCR.FZ (flush-to-zero) at process start, in-process ABBA, 2 pairs | 167.22/167.10 and 167.24/167.20 ms, **median 1.0005** -- not it |

(The FZ test also doubles as a clean control that the whole step is stable to 0.05% when nothing
changes, which is why a 2 ms effect would have been visible.)

The distribution check that followed (next section) showed ~102 us is uniform, not a variant mix. The
replay-on-own-bytes test (last section) does **not** resolve it: it rules out data content and a larger
program, and the cache-cold reading taken from it was withdrawn (see that section).

## Per-call distribution inside one step (ANSI-stripped keys)

One decode step, `MAX_CALLS_PER_SEG=1`, per-call wall from `CALL_TRACE`, 172.27 ms wall, 850 calls:

| kernel | n | min | p25 | med | p75 | max | shape |
| --- | --: | --: | --: | --: | --: | --: | --- |
| `E_2_16_32_4` | 48 | 100.3 | 100.9 | 102.1 | 103.0 | 103.5 | **uniform** |
| `r_16_32_4` | 48 | 33.2 | 33.5 | 34.1 | 35.0 | 40.5 | uniform |
| `E_1024_4` | 72 | 1.2 | 1.5 | 2.6 | **89.0** | 93.9 | **bimodal** |

Two consequences:

1. `E_2_16_32_4` is **uniform** at ~102 us, so its 2.09x over the isolated 48.7 us is one kernel being
   slower in-model, not two variants averaged. `r_16_32_4` likewise.
2. `E_1024_4` is **bimodal**: the first calls are 1.2 us and the tail is ~90 us, 74x apart. Its census
   figure (72 calls, 31.0 us each = 2.23 ms) is an average over two different kernels and must not be
   used as a per-call cost (M123).

Data dependence in isolation, same source, six fill patterns: 52.73 us (random bytes), 70.10-70.31 us
(zeros, 0.01, 1.0, 1e30, fp16 60000). So the kernel's own time varies up to 1.33x with its input, and
the uniform in-model 102 us is still 1.45x above the slowest pattern. Not explained by cold weights
(+7%), denormals (1.0005), or data alone.

## The in-model penalty: cache-cold latency WITHDRAWN, still unexplained

An earlier version of this section concluded the 2.09x was cache-cold memory latency, on the basis of
a 78.2 us reading taken with a 64 MB buffer streamed between calls. That conclusion does not survive:

| measurement | value | what it rules out |
| --- | --: | --- |
| captured source, synthetic buffers, hot | 48.7 us | baseline |
| captured source, synthetic buffers, **64 MB evicted before every call** | **51.6** | eviction costs +6%, not +60% |
| captured source, **the model's own bytes**, hot | 62.7 us | data content costs +14 us (1.29x) |
| in-model object size vs captured-source object | **2640 B vs 2176 B** (+21%), source 12781 vs 12014 chars | the in-model kernel is not a 2x-larger program |
| in-model measured | **102 us** | 1.6x above the same source on the same bytes |

The 78.2 figure that supported the cache-cold story came from a run whose bare arm used *different*
(synthetic) buffers, and whose per-set timings began with the first touch of freshly allocated copies
-- i.e. page faults, not cache misses. A controlled eviction test (same buffers, evict before every
call) moves the time by 6%.

So the in-model 102 us remains **unexplained** after excluding: code generation (`-O3` identical),
data content (+29% at most), denormals (1.0005), call overhead (ctypes is slower than the in-model C
call), a larger in-model program (+21%), and cache state (+6%).

### The proposed fix was measured and rejected

Prefetching at every `rk_pack_load4` site (comma-expression, one per load, distance swept) is slower
at every distance, with 64 MB evicted before each call:

| variant | us/call |
| --- | --: |
| bare | **51.62** |
| +prefetch 256 | 53.67 |
| +prefetch 512 | 54.25 |
| +prefetch 1024 | 54.54 |
| +prefetch 4096 | 53.96 |

So the access-pattern lever is closed too, and it was never implemented in the emitter.

## The word-load rewrite stopped reaching decode kernels (a 1.79x kernel lever, not yet applied)

Reading the **current** in-model source out of the PROGRAM (`Ops.SOURCE` in `ast.src[2]` -- the capture
path M115 said did not exist) explains the whole 1.63x:

| | `fast3` capture | current in-model |
| --- | --: | --: |
| `rk_pack_load4` sites | 17 | **0** |
| object instructions | 285 | **423** |
| time on identical buffers | 41.33 us | **74.13 us** |

Applying `thread_split.word_loads` to the current source restores it: **74.13 -> 41.33 us (1.79x)** on
the same buffers, no numerics change (the rewrite is bit-exact). So the transform is not running for
these kernels any more -- the same class of failure as the split: `install()` patches
`ClangCompiler.compile_cached`, and a replay program already carries its ELF, so no compiler call ever
sees the source.

**Applying it at render time failed to fire.** Patching `ClangRenderer.render` installs on the right
class (`Device["CPU"].renderer` is a `ClangRenderer` using the patched function), but the A/B printed
`renders 0/0` and `sites 0/0` in every arm, and the dumped in-model source still has 0 sites and 423
instructions. The treatment never ran, so the ratios (1.0006, 0.9996) are **void, not null**. The
programs' sources are produced by a path that is not `Renderer.render` during this model's build; that
path is the next thing to find.

### Object-level proof of the word-load lever (no device needed)

The **current** in-model source (dumped earlier from the PROGRAM's `Ops.SOURCE`) and its rewritten
form, compiled with the tree's exact flags (`-c -O2 -ffreestanding -fno-math-errno -nostdlib
-fno-ident --target=arm64-none-unknown-elf -mcpu=native -ffixed-x18`):

| build | source chars | object bytes | instructions | `rk_pack_load4` sites |
| --- | --: | --: | --: | --: |
| current (in-model) | 12,781 | 2,656 | **398** | **0** |
| `thread_split.word_loads` applied | 11,709 | 1,776 | **259** | **17** |

35% fewer instructions on the same kernel, matching the measured 74.13 -> 41.33 us (1.79x). The
in-model loaded object measured 423 instructions against our 285 for the *capture*, and 398 here for
the *current source* -- the spread is relocation/padding in the loaded image, not different code.

This satisfies the "prove 423 -> 285" requirement at object level. What is still missing is the arm
firing in `replay_c.build` and the resulting wall ABBA; the probe that prints `RC.stats`,
`wl_names` and the step time is running.

## First same-geometry diff: the reference thread-splits, we do not

The old dump was prefill-shaped (M122). The decode-geometry export
(`results/ref-export/export/plan0/`, 33 kernels) fixes that, and the first comparison is decisive.
Same kernel, `E_2_16_32_4`:

| | reference (exported decode C) | ours (PROGRAM `Ops.SOURCE`) |
| --- | --- | --- |
| entry | `void E_2_16_32_4(float*, float*, unsigned char*, float*)` | `void E_2_16_32_4(unsigned char *args_32)` |
| body | `static void E_2_16_32_4_part(..., int group)` | one serial body |
| dispatch | `prep_callback` + `rk_run(cb, args, 0)`, 4 groups, **serial fallback** | none |
| instructions | 471 (worker + dispatcher) | 423 |
| per-call | 44.8 us (profile) | 102 us (census) |

So the elementwise gap on this kernel is **thread splitting**, not arithmetic and not codegen: the same
loop, cut into four `group` ranges and dispatched through a pool, with a serial fallback if the pool is
busy. Our `thread_split.split_source` implements exactly that shape, and its measured 1.62-1.83x
matches the observed 2.3x per-call ratio within dispatch overhead.

Two consequences:
1. Replaying their C without our pool would take their **serial fallback** and measure nothing.
2. The lever to reach their number is applying the split where their tree applies it -- at build, on
   the source -- which is the same seam the word-load rewrite needs.

## Two exported sets, diffed by arithmetic (the answer to "why are we slow")

`results/our-export/export/plan0/` (31 kernels, decode geometry, same `Ops.SOURCE` mechanism) against
`results/ref-export/export/plan0/` (33 kernels). 17 names are common; `diff-exports` compares split
status, `rk_pack_load4` sites and instruction counts from objects compiled with identical flags:

| kernel | ref split | our split | ref sites | our sites | ref insns | our insns | ratio |
| --- | --- | --- | --: | --: | --: | --: | --: |
| `E_2_16_32_4` | **yes** | no | 0 | 0 | 446 | 398 | 0.89 |
| `E_1024_4` | **yes** | no | 0 | 0 | 461 | 366 | 0.79 |
| `r_16_32_4` | **yes** | no | 0 | 0 | 385 | 292 | 0.76 |
| `E_640_4` | no | no | 0 | 0 | 10 | 44 | 4.40 |
| `E_8_32_4_4` | no | no | 0 | 0 | 615 | 615 | 1.00 |
| `E_16_32_2_4` | no | no | 0 | 0 | 495 | 605 | 1.22 |
| 11 others | no | no | 0 | 0 | ~1.0 | | |

* **The reference splits exactly three kernels; we split none.** They are the three that dominate our
  elementwise row: 4.89 + 2.24 + 1.66 = **8.8 of 16.15 ms**.
* **Our code is not larger**: 3209 instructions against 3301 (0.97x).
* **Word-load sites are 0 in both trees** -- that rewrite is missing on the reference too, so it is an
  independent opportunity, not a parity gap.

### Applying the split in-model: transform is fine, integration crashes

Both split sources compile and run correctly standalone, through *both* compile paths (plain
`clang -shared` and the tree's bare-metal `compiler.compile` + `TinyELF` + `runtime`): they return the
same first output bytes. The in-model application through `replay_c.build` crashes after compiling two
of the three variants, so it was reverted; `WL_ONLY` is back to the single word-load kernel. The crash
is in the integration, not in the transform, and is not yet isolated.

## First wall win: the split applied to two kernels (-5.0 ms, 4/4 pairs)

`replay_c.build` compiles a transformed copy of a kernel's source and substitutes its address. Applied
to exactly the two kernels the reference's exported C splits (`r_16_32_4`, `E_2_16_32_4`), with
`thread_split.transform` doing word loads then the four-way split:

| arm | round 1 | round 2 | temperature |
| --- | --: | --: | --- |
| off | 167.54 / 167.42 | 167.57 / 167.39 | 69.3 / 70.2 C |
| **on** | **162.46 / 162.51** | **162.56 / 162.47** | 69.3 / 70.2 C |
| ratios off/on | 1.0313, 1.0302 | 1.0308, 1.0303 | median **1.0305**, **4/4** |

`transforms applied: {'r_16_32_4': 1, 'E_2_16_32_4': 1}`, `rewritten=2`, `fell_back=0`. Single-kernel
first: `r_16_32_4` alone gave 1.0050 (0.84 ms), matching its 1.66 ms row at 1.8x.

**Not shipped, and parity not proven.** `generated_ids` still differ, but that gate is sampled and the
baseline's own runs diverge at token 0 (ledger), so it proves nothing either way; the boundary
byte-equality harness is defective (it compared 0/0 sets). `WORD_LOAD_IN_REPLAY` therefore stays
`False` by default and the certified baseline is unchanged.

**`E_1024_4` is the one that crashes**: adding it to the two working kernels kills the process after
compiling two variants, so it is left out until its split is debugged on its own.

## Shipped: split + word loads, bitwise-exact (and the cache bug that hid it)

The transforms were correct; my seam was not. `_wl_cache` was keyed by **kernel name alone**, while
prefill and decode emit the same name with *different sources* -- so the decode step ran the
prefill-compiled variant. That single defect produced, in order: a segfault when three kernels were
enabled (wrong geometry -> wrong addresses), two bitwise-gate failures with the *same* divergence
(3712 vs 314) for two different transforms, and an apparent -5.0 ms that was measuring the wrong
kernel.

The control that proved it: two identical off-arm runs compared with `--bitwise` **passed**
(`GATE OK` twice), so the gate was sound and the candidates really were wrong. Keying the cache by
`(name, sha256(source))` fixed everything at once:

| gate | before the key fix | after |
| --- | --- | --- |
| word loads only, `decode_gate --route logits --bitwise` | GATE INVALID (divergence at step 1) | **GATE OK** |
| word loads + four-way split, same gate | GATE INVALID (same divergence) | **GATE OK** |
| `E_1024_4` when added to the two | segfault | **no crash**, `transforms applied: 3` |
| greedy ids across four ABBA arms | differed | **identical, 2/2 rounds** |

Final ABBA, all three kernels the reference splits, fixed key, pinned:

| arm | round 1 | round 2 |
| --- | --: | --: |
| off | 167.84 / 167.59 | — |
| **on** | **161.26 / 160.94** | — |
| ratios | 1.0429, 1.0432 | 1.0408, 1.0413 |

median **1.0421**, **4/4 pairs**, ~6.8 ms. Shipped as `WORD_LOAD_IN_REPLAY = True`; the earlier 1.0305
figure is withdrawn (it was measured on the mis-keyed variant).

## Certified: 161.573 ms/token (was 168.38), band-caveated

`results/steady-split/report.json`, 3+3, oracle protocol, pinned to A76:

| quantity | value |
| --- | ---: |
| median decode | **161.573 ms/token** (trials 162.79 / 161.57 / 161.24) |
| change vs 168.38 | **-6.81 ms, 1.0421x** -- identical to the ABBA ratio 1.0421 |
| median TTFT | 2828.8 ms (unchanged) |
| `problems` | `temperature outside declared band` on all three trials |

The band problem is bounded: decode samples ran 69.3-73.9 C against a declared 55-73 band, and the
75 C trip was never crossed. The warm-up's `at/over 75 C` flag is the warm-up, not a measured trial. A
clean label needs a run that peaks below its declared band; the number is otherwise consistent with
the pre-declared ABBA and with the bitwise parity gate.

### `ab_fused_host.py` cannot size the decode host row

It is a **prefill** A/B (`for arm in (False, True, True, False): prefill(arm)`) and it never installs
`thread_split`/`replay_c`, so its prefill runs eagerly -- the process was still in the first prefill
after 20 minutes (py-spy: `prefill -> CapturedJit.__call__ -> Buffer.allocate`). The decode host row
(quantise 0.78 + dequantise 1.20 + syncs 0.80 + entry 1.05 = 3.83 ms against the reference's 1.64)
needs a decode-step ABBA on the shipped replay path, which does not exist yet. Stopped rather than
left to time out; it was measuring a different phase and a different driver.

## Device row: placement excluded, clock is what remains

`results/device-row/align_submit.py`, 2560x4096 packed weight, 8 fresh allocations x 10 reps, NPU-busy
from the driver's `hw_elapse`:

| dma address | % 2 MB | % 64 KB | NPU us/submit |
| --- | --: | --: | --- |
| `ff600000` (2 MB aligned) | 0 | 0 | 400.2, 400.7, 400.7, 401.8 |
| `febf9000` | 2068480 | 36864 | **393.7, 393.9, 393.7, 394.0** |

The 2 MB-aligned allocation is if anything *slower*, and the whole spread is 2.0% -- against the
reference's 353.7 us. So the 40-48 us per-submit gap is **not** placement. Registers are byte-identical
(31/31), ioctl overhead is 0.7%, and the time is NPU-busy: what is left is the NPU's clock/power state,
which only a root trace of the rknpu driver can confirm.

## CLEAN certification: 161.435 ms/token

`results/steady-clean/report.json`, 3+3, oracle protocol, pinned A76, band 55-74:

| quantity | value |
| --- | ---: |
| median decode | **161.435 ms/token** (trials 161.70 / 161.44 / 161.27) |
| vs 153.20 | **+8.24 ms, 1.0538x** |
| vs the pre-split 168.38 | **-6.94 ms, 1.0430x faster** |
| median TTFT | 2828.0 ms |
| trial problems | `[]` on all three |
| top-level problems | **`[]`** |
| source identity | `source_before == source_after` |

This supersedes the band-caveated 161.573 and the M127-invalidated 161.35. The change behind it is
`WORD_LOAD_IN_REPLAY = True`: word loads plus the reference's four-way split on `r_16_32_4`,
`E_2_16_32_4` and `E_1024_4`, applied in `replay_c.build`, bitwise-gated (`GATE OK`, off/off control
`GATE OK`, greedy ids identical 2/2, ABBA 1.0421 4/4).

### bench-attn cannot size the attention row yet

`make bench-attn` (`ab_attn_kv.py`) printed `median A cast+fp32 1365.3 us, B fp16 1181.5, C ref 1124.0,
D 4-way 293.2`, and then a phase-split table that was **identical for all three arms**
(score 152.0, softmax 7.4, value 172.7, sum 332.1). Identical rows across arms mean the arm switch did
not take in the instrumented build, so the `C/B 1.051x` and the `+1.930 ms/token` printed beside it
are not usable.

They also do not reconcile with the in-model census: 1181.5 us in isolation against **119 us per call
in-model** (8 calls, census) is a 10x configuration difference, and the reference's in-model attention
is 55 us per call (2.16x), not 1.05x.

Until each arm asserts its own emitted source (the way the replay seam does with `rewritten > 0`), the
attention row rests on the census: **+0.5 ms**, not on this harness.

### Attention row: ~4%, effectively closed (and the phase-split fix)

`bench.py` read the C global `phase_ns` without zeroing it; it accumulates across calls, so every arm
printed the same running total. With `arr[0]=arr[1]=arr[2]=0.0` before each call the table is honest --
and shows that **only `attn_ref` writes the counter** (fp32 and fp16 report 0.0), so the phase split
can describe the reference shape and nothing else.

Timing that stands (median of 5 rounds, 0.1-0.3% spread):

| arm | us/call |
| --- | ---: |
| A cast + fp32 (frozen path) | 1355.1 |
| B fp16, our shape | 1171.9 |
| C reference shape | 1122.3 |
| D 4-way split | 293.1 |

`C/B = 1.044`: against the reference's *shape* our attention is 4.4% slower, and our shipped path
already carries the 4-way split that D measures. On the census attention row (0.95 ms) that is ~0.04 ms
-- so attention is **not** a 0.5 ms lever; the `+1.862 ms/token` printed next to it compares un-split
shapes and is not a gap we have.

### Fused-Linear host row: no compute lever, it is traffic

The proposed "dequantise inside the GEMM" epilogue is not available: the NPU runs the fixed int8
recipe and writes int32 accumulators, so there is no float epilogue to attach. On the host side the
loop is already at its floor -- the emitted body is `dst[j] = (float)src[j] * a * w_scale[j]`, and a
hand-written `float4`/`int4` version with the same operation order (byte-equal output) measures
**2.02 us against 2.01** for n=4096:

| body | us/call |
| --- | ---: |
| scalar (emitted) | 2.01 |
| float4 / int4, byte-equal | 2.02 |

32 KB of traffic per call, so the loop is bandwidth-bound exactly as the disabled `PARALLEL_DEQUANT`
comment recorded. In-model it costs 4.6 us/call: the extra 2.6 us is cold traffic (int32 just written
by the NPU, fp32 written once), not arithmetic. The row's ~2.2 ms therefore has no compute lever; only
a structural change that removes the traffic could move it.

### Device row: clock and domains both excluded

The loaded root trace settles the clock: `submit_split` ran 40 real submits while
`/sys/kernel/debug/rknpu/freq` was sampled 63 times -- **every sample 1000000000 Hz**. ioctl 404.4 us,
NPU busy 398.8, overhead 5.5, against the reference's 353.7. So the NPU holds 1 GHz under load.

The one remaining lead from the reference's code -- weights on a dedicated `int8_weight_device` -- is a
**capacity** mechanism, not a bandwidth one:

```python
domains = getenv('ONPU_NPU_DOMAINS',1); budget = getenv('ONPU_NPU_DOMAIN_BYTES',3*1024**3)
if dev.mapped_bytes + round_up(size,4096) <= budget: return name
```

Their packed weights are 4.2 GB and one domain budgets 3 GB, so three domains are what let them fit;
a single 10 MB weight has no capacity pressure. The experiment also cannot be run as designed in this
tree: `Device['ROCKCHIP:1']` allocates, but copying into it raises `NotImplementedError: need map`,
while the reference's `.to('ROCKCHIP:n')` works.

Excluded on the device row, each by measurement: clock (1 GHz under load), placement (2 MB-aligned
400-402 us vs offset 394), registers (byte-identical 31/31), ioctl (1.4%), domains (capacity, not
bandwidth). The 398.8 vs 353.7 us NPU-busy gap therefore has **no identified cause** and needs
hardware-counter or IE-level work, not another host-side experiment.

## Device row attributed: 259 submits at 543.9 us against 203 at 679.8

`make shape-submits` on the shipped path, one decode step (guard PASS: shape slots == fused total
<= total submits):

| weight width | submits |
| --- | --: |
| 2560 | 129 |
| 9216 | 64 |
| 24576 | 10 |
| 10240 | 8 |
| other (64/1024/4096/gate-up pieces) | 48 |
| **sum** | **259** |

Same step: device 142.575 ms, NPU-busy 543.9 us/submit, 729 tasks. The reference's own profile is
138.0 ms over 203 submits = 679.8 us/submit.

So the trees differ in *shape of work*: we issue 56 more submits, each ~20% cheaper, which is worth
1.4-2.1 ms. The `2560x4096` row is the larger item and it is **not** a 32-call row: the census counts
96 calls (64 ffn_down tiles, 24 `ssm_out`, 8 `attn_output`; `decode-sublimits.md:113`). The
reference does the same 96 at 346.0 us x 65 + 365.6 us x 31 = 33.83 ms/token; we do 96 x 403.4 =
38.73, so the row was **+4.90 ms** at the time of this capture (the pre-fusion 401.4/+4.58 is
superseded). **Resolved later:** the row ran at CBUF `0x48` instead of `0xb1`; it is now 346.9 us
in-model, 0.52 ms *ahead* of the reference (`single-submit-4096.md`, M163/M164), which also makes the
split pair (367.0 us) slower than the shipped single submit. The 176.7 us standalone figure has no
artefact and is withdrawn.

The former "+4.6 ms total, ~3 ms diffuse DRAM" attribution is withdrawn: its `4.198 / 4.175 GB/token`
inputs were never in an artefact and its submit counts contradicted the census (mistake.md M131).
The per-class table below and in the companion document is the decomposition; see
`docs/rknpu/results/gap-causes.md`.

## CLEAN certification 2: 159.295 ms/token (eight-kernel split)

`results/steady-clean8/report.json`, 3+3, oracle protocol, band 55-74:

| quantity | value |
| --- | ---: |
| median decode | **159.295 ms/token** (159.30 / 159.35 / 158.91) |
| vs 153.20 | **+6.10 ms, 1.0398x** |
| vs 168.38 (session start) | **-9.08 ms, 1.0570x faster** |
| vs the three-kernel certification | **-2.14 ms** |
| trial / top-level problems | `[]` / `[]` |
| source identity | `state_before == state_after`, True |

The change: `WL_ONLY` extended from the reference's three split kernels to **all eight** the local
`THREAD_SPLIT` table carries measured 1.62-1.83x ratios for (`E_8_32_4_4`, `E_3072_3`, `E_8192_4`,
`E_16_64_4`, `E_8192_3` added). `GATE OK` bitwise against the three-kernel reference, ABBA 1.0547
4/4, greedy ids identical 2/2.

### K-split for depth 4096: arithmetic proven, in-model gate still failing

`pack_weight_int8_ktiles` quantises once over the full 4096 depth (one row scale) and slices the codes
into two 2048-deep CNA tiles. Two 2048-deep submits read windows of one payload, their int32 planes
are summed and dequantised once. Verified byte-identical at four levels:

| level | result |
| --- | --- |
| two `raw_out` plans + numpy sum, 2560x4096 | `max int diff 0`, byte-equal |
| fp32 and fp16 activation, `k_offset=4096`, stride 9216 | byte-equal, `max|diff| 0` |
| whole `NPULinear`, split on vs off, 2560x9216 | byte-equal, `max|diff| 0` (3 -> 5 tiles) |
| single C program (two submits + sum dequant) | byte-equal, `max|diff| 0` |

The earlier 0.233 difference was entirely the per-tile scale, as diagnosed.

**In-model it still fails.** `decode_gate --route logits --bitwise` against the frozen 159 reference
returns `GATE INVALID`, with the same step-1 hash (`129ea1d67ba5ba6d`) and abs-sum (379552) for two
different deliveries (a second captured program, then a single C program). Identical output across
deliveries means the divergence is not a race between deliveries; where it comes from is **not
located**, because the later probe's off arm proved to be a different activation.
`K_SPLIT_4096 = False` in the shipped tree.

Measured value: 96 calls x (403.4 - 367.0) = **3.49 ms**, not 4.58 (the 47.7 us delta was unlogged)
and not the 1.0-1.4 ms of a 32-call count (M133). Even then the row stays +1.41 ms against the
reference's single submit. Next step is an input dump from the split's own C, not another delivery.

