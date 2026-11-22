# What the reference tree's own kernels show

Dumped with `dump_model.py` (real Qwen3.5-4B forward on the reference tree, 8-token prefill + one
decode step, CPU device; `PYTHONPATH=~/tinygrad`, `PARALLEL=0`, `PYTHONDONTWRITEBYTECODE=1`). Two
traps cost the first attempts: `PYTHONPATH` alone still imports our tree (the venv's editable finder
wins, and `sys.path[0]` is the cwd), and `compile_linear` runs in a worker process by default, so an
in-process hook sees nothing unless `PARALLEL=0`.

## Coverage

| | count |
| --- | --: |
| compiled kernels, decode | 35 with C source |
| compiled kernels, prefill | 52 with C source |
| **kernels with no C source at all** | **88** (prebuilt ELF, 656-20,848 B, listed in `prebuilt-elf.txt`) |

So the reference's real kernel count is 175, and only 87 can be compared as text. Any claim of the
form "all their kernels are X" is unsupported by construction.

## Shared names are equivalent, not different

Ten decode kernels exist under the same names in both trees. Bodies: `E_8192_3` identical;
`r_16_32_4`, `r_16_64_4`, `r_32_32_4`, `r_4_64_4`, `r_640_4`, `r_640_4_64_4` identical maths (same
constants: `*0.00390625f`, `*0.0078125f`, `*0.000390625f + 1e-6`); `E_3072_3`, `E_80_32_64_4`,
`E_16_32_2_4` equivalent (same exp2 polynomial, same guards, different ABI). Loop nests match in
every pair. **There is nothing to port in these ten.**

## The alignment difference costs nothing (measured, refuted)

Ours declares `typedef float float4 __attribute__((aligned(4), ext_vector_type(4)))`; theirs uses
`aligned(16)`. Compiling the same captured kernel with both declarations, ABBA in one process:

| kernel | aligned(4) | aligned(16) | ratio | bitwise |
| --- | --: | --: | --: | --- |
| `E_2_16_32_4` | 49.0 us | 49.0 us | 1.000 | equal |
| `E_1024_4` | 45.3 | 45.3 | 1.000 | equal |
| `E_8_32_4_4` | 60.3 | 60.3 | 1.000 | equal |
| `r_16_32_4` | 27.0 | 27.0 | 1.001 | equal |

No effect. Do not re-run this test; `align_test.py` holds it.

## The real structural difference: they fuse the GDN tail, we do not

Their `r_8_32_4_4_80_32` performs Q8 dequant -> GEMM -> rmsnorm -> sigmoid gate -> **fp16 store** in
one kernel:

```c
*((__fp164*)(data0_4096+alu38)) = (__fp164){ (__fp16)(((val698[0]/val1[1])*cast56*
    ((float)((cast48/(((__fp16)(1.0f))+alu69))))) ), ... };
```

Ours splits that into a GEMM plus `E_8_32_4_4`, `E_8_4`, `E_16_64_4`, `E_1024_4` and friends, in
fp32. Our elementwise class is 11.68 ms; that class exists because we do not fuse the epilogue.

**Next lever: move the norm+gate into the GEMM epilogue**, as their kernel proves is expressible.
The size of the prize is the elementwise class, and it needs no new submit shape.

## The 88 prebuilt ELFs, now on disk and classified by arithmetic

`prebuilt-elf.txt` recorded only `len` and the first 8 bytes, so nothing could be disassembled. The
dumper now writes each object as `c-model/elf/<function_name>__<sha12>.o` plus `elf_index.txt`
(87 objects this run). `split-bench/elf_diff.py` classifies them by exact little-endian float
patterns -- log2(e) (1.442695), ln2, the exp polynomial's leading coefficient, and 1/128 -- in both
fp32 and fp16, with `fcvt`/operand counts for width.

Result: **no prebuilt blob carries the exp2 multiplier**, and 1/128 appears in only a handful
(one 4-byte hit each). The exp-bearing kernels are therefore among the 87 that do have C sources, so
the disassembly of the prebuilt set cannot answer the short-conv question -- the sources can, and do.

### The same kernel, read in both trees

| | ours (`row-sources/2-elementwise/E_2_16_32_4__df250107.c`) | reference (`c-model/r_2_16_32_4_32_4__5db3400ec95d.c`) |
| --- | --- | --- |
| dot | `w0*v0 + w1*v1 + w2*v2 + w3*v3` (4 taps) | `val68[0]*... + val67[0]*... + ...` (4 taps) |
| exp2 | `alu4 * -1.4426950216293335f` | `alu9 * -1.4426950216293335f` |
| silu | `alu4 / (1 + exp)` | `alu9 / ((1 + exp) * val0)` |
| quantise | `/ val4 * 0.0078125` | `/ val0` (1/128 present once) |
| weights | fp16 via `rk_pack_load4` | fp16 assembled from 4 bytes by `bit_cast` |
| arithmetic | **fp32** | **fp32** |

So the 4.89 ms conv+silu+quantise row has **no precision difference to implement**: the reference
computes it in fp32 as well.

What this artefact cannot supply is a per-call ratio: the profile records 1086 CPU programs for the
reference's decode step (all classes) and 8.34 ms for its elementwise class, but not that class's call
count, so "8 us vs our 29 us" would be a number with no denominator. What is established: ours is
16.15 ms across 558 calls (28.9 us/call, our own census), and the reference's whole host is 16.09 ms
against our 25.52. Its SwiGLU (`r_8_32_4_4_80_32`) *is* fp16, but that is the 1.07-1.46 ms row, and
the native fp16 replacement for ours measured 0.9983.

