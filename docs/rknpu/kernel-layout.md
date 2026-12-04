# Kernel layout: what to split, and why ours is CPU-heavy

The layout question came from comparing `tinygrad/tinygrad#19665` (`slopkernels/`), whose kernels are
all AMD GPU shaders, with this tree, whose kernels are mostly CPU. The asymmetry is the target, not the
technique, and it decides the folder layout that follows.

## Why the kernel kinds differ

The RK3588 NPU is not a programmable processor. The port writes a **register program**
(`tinygrad/runtime/ops_rockchip.py:68-73` emits `REG_CNA_CONV_CON*`, `REG_CNA_DATA_SIZE*`,
`REG_CNA_WEIGHT_SIZE*`, `REG_DPU_*`), which computes one GEMM shape - `lhs (m,k) -> (k/8,m,8)`,
weight `(n,k) -> (n/16,k/32,16,32)`, `m<=64`, `k<=4096`, `k%32==n%32==0` - with no branching, no
gather, no softmax and no dynamic shapes. MoE routing, attention, RoPE, norm, activation, dequant and
argmax can only run on the four A76 cores.

The measured device share of prefill, `confirm2-*/report.json` (`prefill_npu_ms` / `ttft_ms`):

| model | prefill | NPU device | device share | submits |
| --- | --: | --: | --: | --: |
| deepseekocr-3b | 540.9 | 27.0 | **5 %** | 73 |
| qwen35-08b | 332.5 | 63.2 | 19 % | 97 |
| qwen35-2b | 454.6 | 150.6 | 33 % | 121 |
| qwen35-4b | 1195.6 | 425.2 | 36 % | 265 |
| qwen3-06b | 159.2 | 61.7 | 39 % | 113 |
| qwen2-05b | 117.4 | 51.7 | 44 % | 121 |
| tinyllama | 205.6 | 97.8 | 48 % | 111 |
| qwen25-15b | 295.6 | 153.1 | 52 % | 197 |
| qwen3-vl-2b | 301.0 | 155.0 | 52 % | 141 |
| gemma4-e2b | 437.1 | 230.5 | 53 % | 297 |
| gemma2-2b | 453.6 | 252.0 | 56 % | 157 |
| phi3-38b | 650.0 | 396.5 | 61 % | 161 |

Median 46 %. The reference trees place the same work the same way - their prefill is CPU for every
model except the expert blocks - so this is the SoC, not a missed optimisation.

What that PR does have, and we do not, is a **single declarative template**: `_b_gemv`, `_b_qgemv`,
`_b_gemm`, `_b_flash_decode` build static `.uir` templates whose `Ops.WHERE` nodes select the variant, so
"which kernel runs for this shape" is one expression in one file, evaluated inside the generated kernel.
Ours is Python branching inside `npu_linear`, `q8_experts` and `moe_npu`.

## C is not the difference

tinygrad already emits C (`tinygrad/renderer/cstyle.py`, CPU through clang, plus `x86.py` and
`llvmir.py`). `replay_c.py` is a different thing: it compiles a captured **segment** into one C function
and calls it through ctypes, batching ~429 kernel calls per forward into a few, with per-call stamps. It
is a dispatch fix, not a kernel - the 30 us per call it removes is ~13 ms per forward here, and a GPU
queue hides the same cost, which is why upstream has no equivalent.

So `replay_c.py` stays its own file. Collapsing it into a `_b_*`-style builder would mix a codegen layer
with a kernel.

## Current layout, measured

| location | files | what it is |
| --- | --: | --- |
| `tinygrad/llm/kernels/` | 15 tracked + 10 untracked | replay/codegen, amd helpers, `rockchip_*` C sources and wrappers |
| `tinygrad/runtime/` | 2 | `ops_rockchip.py` (device, register programs), `autogen/rockchip.py` (registers) |
| `extra/rockchip/` | **276** | ~24 library modules mixed with ~252 one-off probes |

Of the 276, **24 are imported by another file and 252 are leaves**. The library layer:

| module | importers |
| --- | --: |
| `npu_linear.py` | 160 |
| `thread_split.py` | 159 |
| `decode_measure.py` | 74 |
| `attn_native.py` | 16 |
| `ffn_pack_native.py` | 11 |
| `bench_llm.py` | 10 |
| `q8_experts.py` | 10 |
| `scan_native.py` | 8 |

132 of the 276 carry `sys.path.insert(0, str(HERE))`, which is what makes a move cheap for imports and
expensive for documentation: **892 documents** reference `extra/rockchip/<script>.py` paths.

## Target layout

Split by target, mirroring `slopkernels/src/<vendor>.py` rather than one flat folder:

```
extra/rockchip/
  kernels/
    cpu/    attn_native, rmsnorm_native, gelu_native, swiglu_native, embedding_native,
            kv_rope_native, ffn_pack_native, ffn_tail_native, logits_native, argmax_native,
            scan_native, sigmoid_native, embed_native
    npu/    npu_linear, moe_npu, npu_experts_prefill, q8_experts
    dispatch.py    pick(m, k, n, quant, device) -> cpu kernel | npu plan
  thread_split.py, decode_measure.py            # transforms and timing, not kernels
  bench_*.py, run_ref.py, pinned_table.py       # entry points, stay at the top
  <252 probes stay here>
```

The 252 probes do **not** move into `probes/`. They are leaves, so imports are easy, but 892 documented
commands name their paths; the outward move costs a documentation rewrite and buys nothing that the
inward move does not.

## Steps

**A. Done.** The 17 modules named above now live in `kernels/cpu/` and `kernels/npu/`; imports were
rewritten in 187 top-level files and 55 files under `docs/`, and the moved modules' `_SRC` points at
`extra/rockchip/` for the `.c` bodies, which stay there because probes outside the package read them by
that path.

Verified behaviour-neutral, and the verification is worth stating because the first reading looked like a
regression. qwen2-05b, same argv, `--cool-to 78`:

| tree | trials (ms) | median | band |
| --- | --: | --: | --- |
| before the move | 116.8 / 116.6 / 116.6 | 116.6 | 66.5-67.5 C |
| after the move | 120.4 / 120.6 / 120.5 | 120.5 | 62.8-64.7 C |
| after the move | 122.3 / 121.3 / 121.7 | 121.7 | 64.7-65.6 C |
| **before, re-run** | 121.7 / 121.0 / 121.2 | **121.2** | 67.5-68.4 C |

The re-run of the pre-move tree read 121.2, so the 116.6 was the outlier: this row moves ~4 % between
runs while being 0.2 % stable inside one. A two-run comparison would have "proved" a 3.5 % regression
from a pure file move. `smoke_matmul.py` prints `max_abs_err=0.0000 rel=0.00000`.


**A. Move the library inward.** Six modules carry the shipped kernel path and every other file only
imports them.

```
git mv extra/rockchip/{npu_linear,thread_split,q8_experts,swiglu_native,moe_npu,decode_measure}.py \
       extra/rockchip/kernels/
touch extra/rockchip/kernels/__init__.py
perl -pi -e 's/^import (npu_linear|thread_split|q8_experts|swiglu_native|moe_npu|decode_measure)\b/from kernels import $1/' extra/rockchip/*.py
perl -pi -e 's/^from (npu_linear|thread_split|q8_experts|swiglu_native|moe_npu|decode_measure) import/from kernels.$1 import/' extra/rockchip/*.py
perl -pi -e 's/^import (thread_split|npu_linear|decode_measure)\b/from . import $1/' extra/rockchip/kernels/*.py
```

Entry points keep their paths, so no documented command changes. Verify: `python extra/rockchip/smoke_matmul.py`
prints `max_abs_err=0.0000 rel=0.00000`, then reproduce one row from its recorded number.

**B. One dispatcher.** `kernels/dispatch.py` with `pick(m, k, n, quant, device)`. Today the choice lives
in `npu_linear.replace_linears` (NPU vs CPU by `m`), `q8_experts.install_q8_experts` (the occurrence
registry - `M631`: the split point moves if a kernel body changes) and `moe_npu`. One function makes the
answer auditable and the occurrence registry explicit instead of positional. Verify with
`extra/rockchip/parity_fused_linear.py` (serial vs pooled, bitwise) and a fixed-seed logits hash - never
with generated tokens, which sample.

**C. Name the kernels.** `KernelInfo(name=...)` where the replay emitter can carry it. `E_524288_8_4`
cost a session's worth of inferring what a call is; `linear_f16_gemv` would not have.

## What `slopkernels` actually is, and what to copy

Corrected from the first pass, which described it as a runtime dispatcher. Its own README
(`slopkernels/README.md`) states the opposite:

- `slopkernels` is an **offline generator**, not part of runtime dispatch. Its whole public API is
  `get(name)` and `generate_all()`; `tinygrad/llm/model.py` may only import `from slopkernels import get`,
  and in a release build the package is absent and the static `.uir` files are loaded instead.
- Shape routing is baked into a **static templated `.uir`** as `Ops.WHERE` nodes over `TEMPLATE`
  parameters, which the caller resolves with `.specialize(...)`. There is no Python-side shape dispatch at
  runtime and no runtime UIR editing.
- `src/*.py` must be **pure UOp builders** - no `Tensor`, `Buffer`, `Device`, `getenv`, `nn` or dispatch.
- Generated `.uir` is gitignored, total under 1 MB, and a test (`test_narrow_api_and_purity_boundary`)
  enforces the API and purity boundary. CI for all slopkernels jobs stays under two minutes.

That is a cleaner boundary than ours in three specific ways, and each is adoptable without copying their
GPU work:

| their rule | what we would copy | why it matters here |
| --- | --- | --- |
| only `{get, generate_all}` cross the boundary | `kernels/registry.py` with `get(name)`, so the call sites name a kernel instead of importing a module | after a move, the bare name, the dotted path and the `importlib` string are three different module objects (`M103`); a registry has one answer |
| purity test on the kernel package | a null test that `kernels/{cpu,npu}` import no `bench_*`, `probe_*` or `tinygrad.llm` module, and that every `extra.rockchip.<mod>` reference in `tinygrad/` resolves | the refactor's own bug was a dotted path that fell into an `except ImportError` and silently degraded |
| benchmark entry point with `--json` / `--compare` | nothing new: `extra/rockchip/ab_fused_host.py` already does paired ABBA, which is the stronger form | their bench compares arms across processes; ours interleaves in one |

What we should not copy: `SLOP=0`. Their switch works because the release build simply omits the package,
which is a packaging property, not an env flag; here a config flag is forbidden by `AGENTS.md` ("never hide
it behind an env var") because it lets a run measure a configuration its report does not name.

## Not doing

- Merging `replay_c.py` into the dispatcher: it is codegen plus segment replay, not a kernel.
- Offline-generated binary templates: our CPU kernels are already static C compiled at install, and our NPU
  path is a register program built from constants, so there is no per-run generation to hoist out.

## Open decision: evidence tracking

`.gitignore:73` ignores `docs/rknpu/results/**/*.json`, and `README.md` states that result JSONs are not
tracked. Twelve `report.json` files backing the current twelve-row table were added with `git add -f`,
which contradicts that policy. Two consistent options:

1. Keep the policy: revert those JSONs, and let each document carry the numbers plus the command that
   regenerates them.
2. Change the policy: track `**/report.json` only (small, one file per run) and keep large dumps ignored.

Until one is chosen, the table's provenance depends on files the repository says it does not track.

## What this does not change

No measurement, no row, no number. The twelve-row table and its verdicts are unaffected by any step here.
