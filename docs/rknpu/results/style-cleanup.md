# Runtime-built shared libraries: what is left and why

Status: the pool, both NPU expert helpers and the ARM cache helpers are compiled as ordinary CPU
programs. `extra/rockchip/rkpool.c`, `tinygrad/llm/kernels/rockchip_idle.{c,py}` and every
`clang -shared` call on those paths are gone. Replay, the calibration probe and both host gates also run without building a shared library.

## Rebased onto upstream master (rkllm-clean2)

`rkllm-clean2` is `origin/master` `e00991b5b` plus the backend as one commit. The 64-file net diff
applied with a three-way merge; 57 files applied cleanly and 7 overlapped upstream changes:
`.gitignore`, `tinygrad/device.py`, `engine/realize.py`, `llm/model.py`,
`renderer/__init__.py`, `runtime/ops_cpu.py`, `uop/ops.py`. `extra/rockchip` needed no port.

Three defects the port surfaced:

| Defect | Fix | Evidence |
|---|---|---|
| `KernelInfo` ALU params are Variables even when the call passes a const or expression; `ast.scalar_arg` indexed the kernel body and returned its `SOURCE` | use `c.scalar_arg(p)`, then literal / bound / `vals[]` | qwen2 quick: `built=2, fell_back=0` |
| upstream `Buffer.get_buf` resolves through the storage layer, so rebuilding 167 addresses cost 0.28 ms per step | cache the packed `in_arr` by the input-UOp tuple | tinyllama `arr_ms` 192 → 21 ms; decode 26.81 → 27.10 tok/s |
| upstream's interleaved llama RoPE flips a 1-ULP tie at the first token | pin llama to the weight-permute + non-interleaved path | tinyllama ids match `clean2` again |

The rebased sweep (`clean2c`, 60 °C start, 66 °C ceiling) passes all 12 rows. Every report is
head `e00991b5b`, source `62a2f7bd94df`, NPU/DDR/CPU6 drift 0, `problems` empty, and one
first-token ID across its three trials.

| Model          | clean2 TTFT ms | clean2c TTFT ms | ΔTTFT   | clean2 tok/s | clean2c tok/s | Δdecode  | calls  | refused | gate |
|----------------|----------------|-----------------|---------|--------------|---------------|----------|--------|---------|------|
| deepseekocr-3b | 540.00         | 539.69          | -0.06%  | 39.1678      | 38.6880       | -1.22%   | 19145  | 0       | PASS |
| gemma2-2b      | 440.61         | 445.98          | +1.22%  | 11.2089      | 11.2064       | -0.02%   | 22204  | 0       | PASS |
| gemma4-e2b     | 435.86         | 432.13          | -0.86%  | 11.6657      | 11.6265       | -0.34%   | 57767  | 0       | PASS |
| phi3-38b       | 658.38         | 655.92          | -0.37%  | 7.7787       | 7.7705        | -0.11%   | 15750  | 0       | PASS |
| qwen2-05b      | 119.99         | 116.64          | -2.79%  | 49.0882      | 49.0843       | -0.01%   | 21107  | 0       | PASS |
| qwen25-15b     | 295.90         | 298.83          | +0.99%  | 18.1520      | 18.0459       | -0.58%   | 24979  | 0       | PASS |
| qwen3-06b      | 158.03         | 157.48          | -0.35%  | 41.2264      | 40.7901       | -1.06%   | 56138  | 0       | PASS |
| qwen3-vl-2b    | 303.33         | 300.14          | -1.05%  | 16.5637      | 16.5028       | -0.37%   | 78462  | 0       | PASS |
| qwen35-08b     | 333.45         | 331.19          | -0.68%  | 31.7010      | 31.5091       | -0.61%   | 87306  | 0       | PASS |
| qwen35-2b      | 457.46         | 460.16          | +0.59%  | 14.8057      | 14.7795       | -0.18%   | 106550 | 0       | PASS |
| qwen35-4b      | 1194.45        | 1187.65         | -0.57%  | 6.7477       | 6.7385        | -0.14%   | 131350 | 0       | PASS |
| tinyllama      | 204.56         | 204.47          | -0.04%  | 27.3826      | 27.1763       | -0.75%   | 45022  | 0       | PASS |

Worst TTFT is Gemma2 at +1.22%; worst decode is DeepSeekOCR at -1.22%.

## Previous branch: 12-model acceptance (rkllm-clean)

The pre-rebase sweep (`final66`, 60 °C start, 66 °C ceiling) matched every recorded decode ID,
with zero pool refusals and zero clock drift. All 12 rows are inside the 2% gate; the comparator
exits 0. Every report carries source hash `3675a95c6eb5` and one first-token ID across its three
trials.

| Model          | clean2 TTFT ms | final66 TTFT ms | ΔTTFT   | clean2 tok/s | final66 tok/s | Δdecode  | calls  | refused | gate |
|----------------|----------------|-----------------|---------|--------------|---------------|----------|--------|---------|------|
| deepseekocr-3b | 540.00         | 539.32          | -0.13%  | 39.1678      | 38.9974       | -0.44%   | 19145  | 0       | PASS |
| gemma2-2b      | 440.61         | 445.38          | +1.08%  | 11.2089      | 11.2198       | +0.10%   | 22204  | 0       | PASS |
| gemma4-e2b     | 435.86         | 431.77          | -0.94%  | 11.6657      | 11.5397       | -1.08%   | 57767  | 0       | PASS |
| phi3-38b       | 658.38         | 657.02          | -0.21%  | 7.7787       | 7.7856        | +0.09%   | 15750  | 0       | PASS |
| qwen2-05b      | 119.99         | 116.04          | -3.29%  | 49.0882      | 49.4499       | +0.74%   | 21107  | 0       | PASS |
| qwen25-15b     | 295.90         | 294.99          | -0.31%  | 18.1520      | 17.8854       | -1.47%   | 24979  | 0       | PASS |
| qwen3-06b      | 158.03         | 156.75          | -0.81%  | 41.2264      | 41.0064       | -0.53%   | 56138  | 0       | PASS |
| qwen3-vl-2b    | 303.33         | 299.99          | -1.10%  | 16.5637      | 16.5093       | -0.33%   | 78462  | 0       | PASS |
| qwen35-08b     | 333.45         | 330.80          | -0.79%  | 31.7010      | 31.6773       | -0.07%   | 87306  | 0       | PASS |
| qwen35-2b      | 457.46         | 454.91          | -0.56%  | 14.8057      | 14.7898       | -0.11%   | 106550 | 0       | PASS |
| qwen35-4b      | 1194.45        | 1195.34         | +0.08%  | 6.7477       | 6.7386        | -0.13%   | 131350 | 0       | PASS |
| tinyllama      | 204.56         | 203.96          | -0.29%  | 27.3826      | 27.2868       | -0.35%   | 45022  | 0       | PASS |

Worst TTFT is Gemma2 at +1.08%; worst decode is Qwen2.5-1.5B at -1.47%. Trial starts were
60.1-65.6 °C; trial ends 66.5-77.6 °C, the high end being the DeepSeekOCR row. NPU, DDR and
CPU6 drift are 0 in every report, and `problems` is empty for all 12.

The earlier `allpatch2` sweep failed Gemma2 at +2.24% and Qwen2 decode at -3.08% because it
compared hot slots against cooler `clean2` rows: `clean2` recorded Qwen2-0.5B standalone at
65-66 °C, while the sweep ran it at 71.2 °C. Matched-band reruns before the sweep read Gemma2
445.58 ms (+1.13%) at 61.9-69.3 °C and Qwen2 49.3703 tok/s (+0.57%) at 58.2-64.7 °C.

At 71.2-73.0 °C the same Gemma2 tree still reads 450.25 ms (+2.19%), so the recovery is the
measured band, not a kernel change. The residual against the `.so`-replay pool gate (`pool6`,
440.96 ms standalone) is about 4.5 ms. It is not replay codegen: the `ClangCompiler` object and
an `clang -shared -O2` build of the same `last_source.c` have the same segment shape (564 vs 555
instructions, 64 `blr` each, identical call counts). The archived `.so` replay probe read
443.90 ms at 69.3-71.2 °C on this tree, so the remaining difference tracks the NPU/CPU delivered
rate, not the emitted call list.

`clean2` predates the first-token field, so the comparator matches the 63 decode IDs and requires
each `final66` model's three first-token IDs to agree. The prefill replay counter overlaps the
NPU submit timer, so the two must not be added; `prefill_replay_ms` is 445.03-446.42 ms on the
Gemma2 run, i.e. prefill is almost entirely inside the replay call.

## The mechanism

`tinygrad/runtime/support/jit_program.py` exposes the path `CPUProgram` already uses:

```
ClangCompiler -> relocatable object -> jit_loader at a CPU Buffer -> mprotect(R-X) -> symbol offsets
```

`JITProgram(src)` keeps the object, the image Buffer and the symbol table, and `fn(name, restype,
*argtypes)` hands out a ctypes callable. The callable pins the program, so the image cannot be
freed while a pointer into it is alive. Compilation goes through `Compiler.compile_cached`, not
the patched method, so `thread_split.install()` cannot rewrite sources that are compiled verbatim.

The final mapping is read-execute and no standalone shared library is written. The object is cached by
`compile_cached` exactly like a kernel.

## What was converted

| Site                                | Before                                 | Now                             |
| ----------------------------------- | -------------------------------------- | ------------------------------- |
| `thread_split.py` pool              | `rkpool.c` + `librkpool.so` + `dlopen` | `POOL_SOURCE` + `JITProgram`    |
| `npu_experts_prefill.py` eager path | `p.c`/`p.so` per chain                 | `JITProgram(self.src)`          |
| `moe_npu.py` eager path             | `{name}.so` per plan                   | `JITProgram(self._src)`         |
| `rockchip_cache.py`                 | `_library()` built `helper.so`         | `JITProgram(rockchip_cache.c)`  |
| `rockchip_idle.{c,py}`              | spinners behind `helper.so`            | deleted: no callers in the tree |

The MoE helpers had two artifacts for one function: the capture already embedded a
`ClangCompiler` object in `Ops.BINARY`, while the eager call built a second one with
`clang -shared`. They now share one object. For the same source the old and new compilers are
byte-identical:

```
jit 4184 f813f66f2a2b29d9
old 4184 f813f66f2a2b29d9
bitwise identical: True
```

so the graph path's bytes did not change; only the eager call changed loader. The same check on
`npu_experts_prefill`'s source is also bitwise identical (`5240 B`, `9fa3c1e2...`).

## Evidence

| Gate                                  | Command                                                         | Result                                                                                                          |
| ------------------------------------- | --------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------- |
| Expert helper ABI, decode and prefill | `extra/rockchip/test_moe_native.py`                             | every payload, plane, command and status byte matches an independent host expectation                           |
| Cache maintenance probe               | `python -m tinygrad.llm.kernels.rockchip_cache`                 | `64` for clean and `--from`                                                                                     |
| Pool install/lifecycle                | `extra/rockchip/test_pool_native.py`                            | bitwise, 25 install/uninstall cycles, 0 refused                                                                 |
| Imports                               | `extra/rockchip/check_imports.py`                               | PASS                                                                                                            |
| DeepSeekOCR prefill eager path        | `bench_dsocr --q8-experts --npu-prefill --npu-prefill-layers 1` | exit 0; 6 NPU prefill calls, 617 pool dispatches, 0 refused (`style-gate/prefill-smoke.log`)                    |
| DeepSeekOCR decode plan build         | `bench_dsocr --npu` (`NPU_LAYERS=1`)                            | install and `program()` compile complete: `[npu-install] attached to blk` followed by the decode segfault below |
| Pool dispatch floor, 10,000 launches  | `_pool_install` after the `JITProgram` refactor                 | 0.682 µs/call (0.662 before), 0 refused                                                                         |
| `model.py` expert hook extraction     | DeepSeekOCR `--q8-experts --npu-prefill`, same argv             | greedy ids identical `[513, 1893]`; TTFT 3017.0 → 3061.4 ms (+1.47%, 1 trial); 617 pool calls, 0 refused        |
| End-to-end after the refactor         | tinyllama, harness warm-start rule                              | TTFT 205.53 vs 204.56 ms = **+0.47%**, decode −1.00%, three trials within 0.15% (`pool7b-tinyllama`)            |
| Replay segments on `JITProgram`       | qwen3-06b, 128-token prompt, 8 tokens                           | `built=2, fell_back=0, segments=18, calls_c=1133`; greedy prefix identical to clean2; no `libreplay.so`         |

The expert host gate calls each JIT entry point with `fd = -1`. This exercises quantisation and
checks which command bytes were patched before the first failed ioctl. It does not test a successful submit.

## NPU expert decode: no completed token in the reviewed runs

The current decode path (`moe_npu.ExpertPlan.call_graph`, added 2026-12-05 in `de059ac12`) has no
successful run. The last recorded success is `dsocr-npu-l1` from 2026-11-23, which predates this
implementation.

Instrumented run (`decode-diag4.log`): gate and up bind and complete on both decodes; the down plan
(1280x896, rows=6) binds, then its submit never completes. `dmesg` shows
`RKNPU: soft reset, num: 6` and `elapsed time: 6152871us`, i.e. the 6 s submit timeout. The process
was killed at the 20-minute harness timeout; `smoke_matmul.py` passes after the reset.

The down-plan command chain is the leading suspect:
`_params_uop` matches the params array byte for byte, all three plan images are live, and `perm` is
f32/shape 64 on every bind. The H1 (int32 perm) and H2 (stale params) patches are not supported by
this evidence and are not applied. The 12-row sweep does not use this path (`--q8-experts`), so it
does not block the acceptance run.

## Hygiene

| Item                          | Where                                           | Change                                                                                         |
| ----------------------------- | ----------------------------------------------- | ---------------------------------------------------------------------------------------------- |
| `eval()` on a log line        | `extra/rockchip/compare_pool_sweep.py`          | `ast.literal_eval`                                                                             |
| hardcoded `a temp path` log | `tinygrad/llm/kernels/replay_c.py`              | removed with the word-load debug logging it served                                             |
| `sys.path.insert` at import   | `extra/rockchip/kernels/cpu/ffn_pack_native.py` | removed; the import already requires `extra/rockchip` on the path, so the insert added nothing |

## Applied in this round

| Change                                                                                                        | Evidence                                                                         |
| ------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------- |
| NPU prefill/decode expert hook (three branches → `experts_backend.py`)                                        | DeepSeekOCR ids identical; 617 pool calls, 0 refused                             |
| `extra_syms` replaced by `ProgramInfo.data_links` + `TinyELF.data_links` resolved against `Device["CPU"].sym` | pool gate 25 cycles, `smoke_matmul` exact, imports PASS, tinyllama ids identical |
| Replay segments via `JITProgram`, no `libreplay.so`                                                           | `built=2, fell_back=0`, ids prefix identical                                     |
| `check_imports.py` runtime-module guard + native helper wiring check                                          | PASS; both selftests pass                                                        |

Two integration defects the gates caught, both fixed in-tree: `ProgramInfo.from_sink` constructs
positionally, so `data_links` had to be the last field; and the link registry must key on the
`rk_ent` symbol being present in the source, not on the transform having changed it (swiglu and the
fused linear carry the dispatch before any split).

## Reverted: the `BlockKernels` extraction

`model-py-stage-backend.patch` removed all 10 Rockchip imports and 11 twin-path ladders from
`model.py` (46 → 12 matches, all comments) and passed py_compile and imports. The 12-row sweep
rejected it:

| Row            | Change vs clean2                                                                                         |
| -------------- | -------------------------------------------------------------------------------------------------------- |
| qwen2-05b      | TTFT +41.6% at 75 °C; **+11.5%** on a cold re-run (133.80 vs 119.99 ms, median trial started at 66.5 °C) |
| gemma4-e2b     | +14.1%                                                                                                   |
| qwen3-06b      | +12.9%                                                                                                   |
| deepseekocr-3b | decode −27.4%                                                                                            |

Reversing only that patch restored qwen2-05b to **116.25 ms (−3.1%)** at 64.7 °C, decode −0.1%.
The logs count one `E_28672_4` transform with the extraction and two after reversing it.
Compile counts alone do not identify the timed kernel. The extraction is not applied;
`model.py` stays at 35 Rockchip references until a version that preserves kernel selection is
proven. The expert-path hook (three branches into `experts_backend.py`) **is** applied and is
independent of this.

The compiler-patch removal (`compiler-hook.patch`) is also not applied: its design is in
`.audit/style-gate/drafts/compiler-hook.md`, but the patch does not apply to the current tree and it
does not address the sweep regression.

## Expert path hook

The three inline branches in `model.py` (NPU prefill, packed-Q8, NPU decode) and their three
copies of the shared-expert tail moved to `extra/rockchip/kernels/npu/experts_backend.py`.
`model.py` now carries one hook:

```python
if (experts := getattr(self, "_experts_backend", None)) is not None:
  if (out := experts(self, x, h, sel, route_scores, probs)) is not None: return out
```

The installers register their plan tuple on that object (`backend(blk).prefill`, `.q8`, `.decode`);
the dispatch order is the order the branches had. A block with no backend falls through to the
stock CPU path unchanged. This removes the duplicated latent/shared-expert tail and is the first
stage of the larger `model.py` extraction; the remaining hooks are inventoried in
`.audit/style-gate/drafts/model-py.md`.

## Two notes on upstream reuse

`ops_qcom.py`'s `dcache_flush` is the right shape and is present in this tree (`ops_qcom.py:21`):
a UOp with one `UOp.native` asm body per cache line, lowered with `to_program` and run through
`Device["CPU"].runtime(TinyELF.from_program(prg))`. It cannot be dropped in for Rockchip without
moving the call: qcom calls it from Python with `(ptr, n_lines)` through `CPUProgram`'s packed
kernel arguments, while `npu_linear` emits
`((void(*)(void*,unsigned long))<addr>)(ptr, bytes)` *inside the generated C kernel*
(`npu_linear.py:1159`). A `CPUProgram` has no C ABI to point a function pointer at. The native
equivalent that keeps the call site is the same inline asm emitted directly in the generated
kernel, gated by the existing child-process probe; that is the follow-up, not a drop-in.

`links` names another program. `rk_ent` is a data table rather than a program, so the kernel
declares its name in `data_links` and the CPU loader resolves it against the device symbol table.

## Remaining

1. **`ClangCompiler.compile_cached` is patched process-wide** at `thread_split.install()`. The
   patch is idempotent and the pool compiles through the base class to avoid recursion, but it
   is still a global hook installed from `extra/`. A renderer-level hook would be upstreamable;
   it is a design change, not a deletion.
2. **`tinygrad/llm/model.py` carries the Rockchip dispatch hooks.** This is the
   largest remaining deviation from "no model-specific backend hacks", and it cannot be moved
   without deciding where the backend boundary is.
