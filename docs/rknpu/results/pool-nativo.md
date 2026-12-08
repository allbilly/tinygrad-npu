# The dispatch pool without a shared library

Status: P0 implemented on `rkllm-clean2` (baseline branch; current is `rkllm-clean2-mainline`). The pool is compiled, loaded, and linked like any other CPU
kernel. There is no `librkpool.so`, no `dlopen`, and no writable executable page. The C source lives
in `thread_split.py` as `POOL_SOURCE`; `extra/rockchip/rkpool.c` no longer exists, and nothing else
compiles or loads it. The load path is the shared `tinygrad/runtime/support/jit_program.py`, which
also replaced the `.so` builds in the NPU expert helpers and the cache probe; see `style-cleanup.md`.

## What the `.so` was doing

Two jobs, neither of which needs a file:

1. **Storage for mutable state.** `jit_loader` lays out only `SHT_PROGBITS`. `SHT_NOBITS` (`.bss`) is
   dropped and `.data` lands in the image that `CPUProgram` maps R-X, so a `static` slot either
   vanishes or faults on the first store.
2. **A symbol table.** Kernels call `rk_run`, and `dlopen` gave the loader something to resolve it
   against.

## Replacement

| Piece         | Before                                   | Now                                                                                                       |
| ------------- | ---------------------------------------- | --------------------------------------------------------------------------------------------------------- |
| Pool code     | `cc -shared` → `librkpool.so` → `dlopen` | `ClangCompiler.compile_cached` → object bytes → `jit_loader` → `mprotect(R-X)` (`jit_program.JITProgram`) |
| Pool state    | `.bss` inside the `.so`                  | one 4 KiB CPU `Buffer`, passed explicitly as the first argument                                           |
| Kernel → pool | `rk_run` symbol from `DLL._loaded_`      | 16-byte entry table `{run, state}` in a second CPU `Buffer`, symbol `rk_ent`                              |

`rk_ent` is reached through a GOT slot that `elf_loader` appends to the kernel image. That is what
keeps the table address unconstrained: a direct `ADR` only reaches ±4 GiB, and gemma4-e2b measured
the table **6.6 GB** away from one of its kernel images (see below).


| aspect    | shared library                   | in-process pool                              |
| --------- | -------------------------------- | -------------------------------------------- |
| Address   | process-specific integer address | no address; cache key is process-independent |
| Lifetimes | `.so` never freed                | `rk_init` spawns, `rk_stop` joins            |

`elf_loader` now implements the two PIC data relocations clang emits for `extern` data:
`R_AARCH64_ADR_GOT_PAGE` and `R_AARCH64_LD64_GOT_LO12_NC`. With no linker in the picture there is no
GOT, so the loader appends one 8-byte slot per distinct target to the image itself, writes the
absolute address into it, and points the instruction pair at that slot. An in-image slot is inside
`ADRP` range by construction, while the table it holds can live anywhere.

An earlier intermediate build used hidden visibility instead (`ADR_PREL_PG_HI21` +
`ADD_ABS_LO12_NC`). That avoids the GOT but inherits the ±4 GiB limit, and gemma4-e2b failed on it:
`ADR target out of range: tgt=0x7fa59e1000 ploc=0x7dfd337014`, i.e. 6.6 GB apart, and the truncated
page turned into a jump through garbage. The GOT path replaced it.

The kernel still loads the entry pointer from memory instead of calling `rk_run` directly. A direct
`CALL26` to the pool image is usually out of range, and `jit_loader` then appends a trampoline after
the image; `CPUProgram` mprotects only `len(obj.lib)`, so that trampoline would not be executable.
The pool's own loader allocates slack and mprotects `len(loaded)`.

## Loader fixes this required

**Address convention.** `jit_loader` mixed two: undefined symbols were absolute (from `link_syms` /
`link_libs`), defined ones were image offsets. `CALL26` subtracted `base`; `ADR` did not. That works
for the two patterns upstream kernels use (external call, local data) and fails for the one the pool
needs (external data). Repro on aarch64 before the fix:

```
extern unsigned char ext[]; int h(void){ return *(int*)ext; }   -> SIGSEGV
```

`elf_loader` now takes `base` and makes every target absolute; `jit_loader` relocates against
`base+ploc`. Existing callers pass no base and are unchanged. `ADR` also fails loudly when its page
delta does not fit, instead of silently truncating.

**Image growth.** A loaded image can be longer than its object (trampolines, GOT slots), but
`CPUProgram` allocated `len(obj.lib)` and mprotected only that. It now sizes the allocation from a
base-0 load, loads again at the real address, and mprotects `len(loaded)`.

`test/null/test_elf.py`'s `test_link` fails in this environment for an unrelated reason: it invokes
the system clang 14 with `-march=native`, which that clang rejects.

## Dispatch cost

| Case                                                         | Result                                     |
| ------------------------------------------------------------ | ------------------------------------------ |
| Trivial 4-group kernel (3 helpers + caller), 10,000 launches | **0.662 µs/call**                          |
| `E_1024_4` +1 on 4096 floats, 3 launches                     | 4.28 µs/call, of which caller part 2.62 µs |
| Qwen2-0.5B, 21,107 dispatches                                | 0 refused                                  |

The 0.662 µs figure is the pool's own `dispatch_ns / calls`, so it excludes the Python call; it
includes seven `clock_gettime` calls per dispatch for the accounting fields. The old `.so` was
recorded at ~0.6 µs under the same accounting for an empty part, so the replacement is in the same
band.

Slot layout matters more than expected: padding each job slot to a 64-byte cache line (an earlier
build) made the caller publish on three lines and poll three, and the floor rose to 0.738 µs. The
compact 32-byte slot, which is what the `.so` used, was measurably better; Gemma2's TTFT moved from
+1.99% to +0.56% with no other change.

## 12-row gate

`PREFIX=pool5` on the final code (source embedded, compact slots); baseline `clean2` is the same
tree with `librkpool.so`. Same argv, clocks pinned (NPU 1 GHz, DDR 2112 MHz, CPU6 2256000), 3
measured trials after 3 warm-ups.

| model          | TTFT clean2 | TTFT pool5 | ΔTTFT  | decode clean2 | decode pool5 | Δdecode | calls  | refused | µs/call | ids  |
| -------------- | ----------- | ---------- | ------ | ------------- | ------------ | ------- | ------ | ------- | ------- | ---- |
| deepseekocr-3b | 540.00      | 540.22     | +0.04% | 39.168        | 39.184       | +0.04%  | 19145  | 0       | 349.48  | same |
| gemma2-2b      | 440.61      | 443.07     | +0.56% | 11.209        | 11.212       | +0.03%  | 22204  | 0       | 62.70   | same |
| gemma4-e2b     | 435.86      | 431.45     | −1.01% | 11.666        | 11.666       | 0.00%   | 57767  | 0       | 37.30   | same |
| phi3-38b       | 658.38      | 655.52     | −0.43% | 7.779         | 7.784        | +0.07%  | 15750  | 0       | 157.39  | same |
| qwen2-05b      | 119.99      | 116.04     | −3.29% | 49.088        | 49.618       | +1.08%  | 21107  | 0       | 29.57   | same |
| qwen25-15b     | 295.90      | 291.49     | −1.49% | 18.152        | 18.164       | +0.07%  | 24979  | 0       | 47.34   | same |
| qwen3-06b      | 158.03      | 158.96     | +0.59% | 41.226        | 41.225       | −0.00%  | 56138  | 0       | 19.13   | same |
| qwen3-vl-2b    | 303.33      | 299.58     | −1.24% | 16.564        | 16.597       | +0.20%  | 78462  | 0       | 17.11   | same |
| qwen35-08b     | 333.45      | 332.85     | −0.18% | 31.701        | 31.667       | −0.11%  | 87306  | 0       | 32.43   | same |
| qwen35-2b      | 457.46      | 456.78     | −0.15% | 14.806        | 14.818       | +0.08%  | 106550 | 0       | 26.78   | same |
| qwen35-4b      | 1194.45     | 1187.62    | −0.57% | 6.748         | 6.758        | +0.16%  | 131350 | 0       | 48.41   | same |
| tinyllama      | 204.56      | 207.53     | +1.45% | 27.383        | 27.389       | +0.02%  | 45022  | 0       | 22.48   | same |

Worst TTFT is tinyllama at +1.45%; worst decode is qwen35-08b at −0.11%. Every row is inside the 2%
target and every greedy token sequence is identical to clean2.

Gemma2 was the one borderline row in the earlier build: +1.99% on its sweep and +2.7% on a standalone
re-run, with decode and NPU time unchanged. That was not thermal drift; it tracks the slot layout.
The build under test had padded each job slot to 64 bytes, so the caller published to three cache
lines and polled three instead of one. The compact layout (the `.so`'s layout) brought the dispatch
floor from 0.738 to 0.662 µs. The pool5 table reads +0.56% TTFT and +0.03% decode. A fresh
standalone run on the final code (`pool6-gemma2-2b`, same argv, 65 C start) reads
`[441.09, 440.68, 440.96]` ms, median **440.96** against clean2's 440.61, i.e. **+0.08% TTFT**,
with **+0.08% decode**, 22,204 dispatches and 0 refused.

## Lifecycle and absence checks

`test_pool_native.py`: bitwise output, 25 install/uninstall cycles, 0 refused, 1.46–1.75 µs dispatch
for a real kernel. During a benchmark run, `grep -c librkpool /proc/<pid>/maps` is 0 and no
`librkpool*.so` exists in the tree or the compile cache.

## Completed after P0

`replay_c`, `moe_npu` and `npu_experts_prefill` now use the same `JITProgram` object-loading path;
none writes a runtime `.so`. `style-cleanup.md` records the conversion and its bitwise checks.
