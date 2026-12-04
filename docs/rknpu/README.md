# RK3588 NPU — index

Code is in `extra/rockchip/` (NPU Linear, CPU kernels) and `tinygrad/runtime/ops_rockchip.py`
(the device). This directory is the written record.

## Current state

| | |
| --- | --- |
| prefill, Qwen3.5-4B (3 warm-ups + 3 measured) | **1200.32 ms** median (1200.32 / 1200.01 / 1200.99, spread 1.0 ms), decode **6.749 tok/s**, on the fixed tree with clocks pinned; `regress-qwen35-4b/report.json` |
| host staging, Qwen3.5-4B, after packing | **9759 → 5508 MiB** (`Allocator.free_cache` at the end of `prepare_linears`, and `HostAllocator._free` closes the mapping); bitwise `36d21772fbda7ad5` |
| prefill proxy, `128000 / ttft` | 106.79 tok/s |
| decode, matched 2+5, 7 decode steps (the reference's protocol) | **151.789 ms/token** median (6.5881 tok/s; best trial 151.57); reference **153.451** — **we are 1.66 ms faster** |
| decode, 3+3, 64 tokens (oracle prompt) | **151.91 ms/token** median; reference 157.344 |
| parity | model logits `8ea1b032100af4d4` (frozen at the `0x48` CBUF reference, bitwise equal after the fix); prefill `895365e27ed4255b` |
| clocks | NPU 1 GHz, DDR 2112 MHz, CPU6 2256000, pinned; clock drift 0 |
| affinity | `[4,5,6,7]` |

Decode was closed by one register field: `CNA_CBUF_CON0` on the `2560x4096` row was `0x48`
(8 data / 4 weight banks) instead of `0xb1` (1 data / 11 weight banks). Both trees split 2560 into
the same parts, `864/864/832`, and our selector tested only `n==512 or n>=1024`; the reference adds
`or n in NARROW_DECODE_WIDTHS and getenv('ONPU_INT8_DECODE_NARROW_CBUF')`, and 832/864 are in that
set with the flag exported in its `run.sh`. Our port dropped the clause and the env it reads. The
`0xb1` arm is **340.2 us** against **397.8 us**, bitwise identical at the kernel and in the model,
which is 5.45 ms/token at the wall (the 57.6 us x 96 submits arithmetic gives 5.53; the wall delta
is the measured one). Mechanism and evidence: `results/single-submit-4096.md`. Before/after, same
protocol:

| | before | after |
| --- | --: | --: |
| median ms/token | 157.24 | **151.789** |
| device ms/token | 141.5 | **135.9** |
| host residual ms/token | 15.74 | 15.89 |
| `2560x4096` per submit, us | 397.8 | **340.2** |
| submits/token | 203 | 203 |

Against the reference: prefill oNPU documented **1,263.09 ms** (101.34 tok/s), archived
`ref-profile` last trial **1,210.6 ms**, RKLLM **2,068.88 ms** (61.87 tok/s); decode reference
**153.451 ms/token** at 7 steps (2+5, reproduced) and **157.344** at 64 tokens (1+3). Both decode
protocols now favour this tree. Device is 135.9 against the reference's 137.1. Host residual is
15.89 against 16.34, and it is not a deficit: both are wall minus submit on the same protocol, and
the 0.46 ms difference is below that subtraction's resolution.

The K-split line is **retired**: the single `0xb1` submit at 340.2 us beats the split's own 367.0 us
pair, and the split cannot ship bitwise — its repack alone moves the logits (repack-only arm
`e49f44550e38a365`, identical to the split arm; control `8ea1b032100af4d4`).

## Baseline definition

The baseline is **the CPU host with every `nn.Linear` offloaded to the NPU** (`bench_llm.py --npu`).
Attention, norms, softmax, rope, embedding, sampling and the KV cache stay on the CPU.
`DEV=ROCKCHIP` is the NPU device itself; `DEV=CPU` without `--npu` is a reference only.

## Reproduce

```bash
# device health: must print max_abs_err=0.0000 rel=0.00000
PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/smoke_matmul.py

# parity gate: prefill must print 895365e27ed4255b
PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/logits_gate.py

# 3+3 prefill: reproduces the 1,198.87 ms row
PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/bench_replay_c.py \
  --ckpt /home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf \
  --name pq-3x3 --out <dir> --warmups 3 --runs 3 --npu

# decode, the reference's 2+5 protocol (7 decode steps = 1,421 = 203x7 submits)
PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/bench_replay_c.py \
  --ckpt /home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf \
  --name cbuf-fix-7step --out <dir> --npu --prompt 128 --gen 7 --context 512 \
  --warmups 2 --runs 5 --expect-submits 203
```

`bench_replay_c.py` asserts its own configuration (thread_split installed, `rkpool` registered,
replay installed, `--npu` present). A run missing any of them is a different configuration, not a
slower machine: without `--npu` it reports `0 submits`, and without `thread_split` it reports
1,858 ms instead of 1,199 ms.

The NPU is single-owner: `/tmp/rk3588_npu_submit.lock`, `/dev/dri/card1`. One process at a time.

## Canonical documents

| file | contents |
| --- | --- |
| `results/single-submit-4096.md` | **the decode result**: the `2560x4096` CBUF bank fix, the 2+5 before/after table, what it retires |
| `results/prefill-parallel-quantise.md` | **the prefill result**: both 3+3 runs, temperatures, the comparison table, the dequantise verdict |
| `results/target-provenance.md` | where 153.20 came from, and the protocols kept apart |
| `results/decode-gap.md` | the decode investigation: the 42 ms superstructure and the measured retractions under it |
| `results/ref-mechanisms.md` | the reference's 25 opt-in mechanisms against what this tree has, mechanism by mechanism |
| `results/cbuf-fix-7step/`, `results/cbuf-fix-64tok/` | the report JSONs behind the current decode rows |
| `refuted-levers.md` | one line per landed/refuted/unsafe lever, and the numbers that were wrong with what replaced them |
| `reference-qwen35-4b.md` | the reference: identity, artifacts, verbatim command, per-kernel split, port status |
| `reference-run.md` | how to run the reference today, and the four driver defects that made it lie |
| `results/int8-name-reconciliation.md` | §1-§3 only: the 457.4793 GMAC name-level reconciliation |
| `results/decode-sublimits.md` | why decode is submit-count-bound, and the traps |
| `model-support.md` | the 21-row model selection with `native` PASS/FAIL and root causes |
| `results/repro-paths-{a,b,c}.md` | archive provenance: exact argv, tree identity, per-probe gates |
| `kernel-layout.md` | why our kernels are CPU-heavy where `slopkernels/` is GPU, the measured device share per row, and the planned `kernels/{cpu,npu}` split |

## Historical — read for method, not for numbers

These predate the INT8/replay work, or are frozen method records; every "ours" figure in the ones
tagged below is from an older tree. They are kept for the measurement method and the reference-side
data.

| file | why it is still here |
| --- | --- |
| `npu-gemm-baseline.md` | the 9-model generic-GEMM baseline, and the device findings that still stand |
| `reference-qwen35-4b.md` §"ours" column | superseded by `prefill-parallel-quantise.md` |
| `results/decode-rea.md`, `decode-port-list.md` | the reference's 39-row decode profile and the mechanism inventory; their decode banners and figures are pre-CBUF-fix, current decode is `151.789` (2+5, 7-step) / `151.91` (3+3) |
| `results/threadsplit/report.md`, `loop-classification.md`, `thread-split-audit.md`, `splitcheck/README.md` | how the four-way transforms were validated, and the pool's four rules |
| `results/ref-tinygrad-extract.md`, `ref-onpu-extract.md`, `ref-kernels/compare.md` | archive internals: GDN scan, NativeReplay, the reference's per-kernel table |
| `results/load-cost-plan.md` | the load-time decomposition (prepare 62.27 s of 70.9 s; `quantize_rows` 58.38 s) |
| `results/loader-call-analysis.md` | `R_AARCH64_ABS64` unhandled — do not bake addresses |

Result JSONs and raw traces are **not tracked** (`.gitignore:73`); the numbers live in the documents.
