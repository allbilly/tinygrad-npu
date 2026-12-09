# RK3588 backend improvement roadmap

Status: **plan**, not a result. The twelve-row LLM gate is recorded in
`results/style-cleanup.md`, model coverage in `model-support.md`, and the
historical generic-GEMM baseline in `npu-gemm-baseline.md`. This file covers
structural work the gate does not exercise. Nothing here is a measured speedup
unless it cites a result file.

The historical 3–6x decode gap belongs to the generic-GEMM baseline. The current
branch passes 12/12, and per-row parity is tracked separately; do not use the old
figure as the current target.

## Where the backend is limited

| limitation            | evidence                                                                                                          | consequence                                                                 |
| --------------------- | ----------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------- |
| Matmul only           | `ops_rockchip.py` device docstring; `README.md`, "Device scope"                                                    | no convolution, pooling, or elementwise lowering; CNN workloads cannot use this device |
| One lowering pattern  | `renderer/rockchip.py` accepts INT8 WMMA, a zero accumulator, and exact CNA indices                               | FP16 is a manual encoder; bias, residual, and strided layouts are rejected   |
| Model-specific fusion | `extra/rockchip/kernels/npu/npu_linear.py` is 3,247 lines with per-architecture flags                              | each new model adds bespoke code; the backend is not reusable                |
| Host fallback         | attention, norms, softmax, and the KV cache run on the CPU; `DEV=CL` fails at `parameter.realize()`                 | the host path stays on the critical path and blocks a heterogeneous pipeline |
| Single owner          | `/tmp/rk3588_npu_submit.lock`; one process; a `poisoned` flag with manual recovery                                 | no concurrent users; a bad submit can idle the device until reset            |
| Domain budget         | 3 GiB in `npu_linear.py`; a 3.906 GiB run ended in a board reboot                                                  | large models split across domains; the usable limit is empirical             |

## Order of work

### 1. Generalize the matmul lowering

`RockchipCmacRenderer` is the seed: it already runs through tinygrad's scheduler
and `OptOps.TC`, but it accepts one scheduled form.

- Add an FP16 tensor core alongside `CMAC`.
- Accept K accumulation and a nonzero accumulator, which bias and residual adds
  need.
- Accept transposed and strided index forms, or add an explicit layout-transform
  pass instead of rejecting them.
- Fuse epilogues: bias, activation, quantize/dequantize.
- Emit M/N/K task chains inside one program instead of one call per tile.
- Wire the renderer into `RockchipDevice` program creation, so `Tensor.matmul`
  and `nn.Linear` lower without `NPULinear` or `custom_kernel`.
- Extend `check_cmac_words.py` from its 204 INT8 geometries to FP16 and epilogue
  variants, using the vendor captures as the oracle.

Projected outcome: most of the model-specific fusion layer can be deleted over
time, and new models stop needing bespoke code. This is the prerequisite for the
rest of the list.

Keep the fusions with a measured delta — FFN pack, head chain, fused dequantize
— until a general path matches them. Generalization is not a license to delete
measured wins.

### 2. Add convolution

This is the gate to CNN workloads, including the openpilot models. The recipes
exist in `~/rk3588/conv_expt`: a 527-line planner, a 375-line active compact
runtime, and a 5k-line reference harness with historical 217/217 coverage. The
active runtime was at 203/217 at the June checkpoint. Treat the harness as a
correctness oracle, not a dependency.

- 1x1 convolution as GEMM, which the current matmul path already covers.
- im2col GEMM for arbitrary kernel sizes.
- Native CNA spatial and depthwise convolution for the common shapes.
- Port the planner and generic closure, not the per-shape special-case tables.
  `conv_plan.md` warns against chasing 217/217 that way.
- Use the `~/rk3588` fixtures and the prepared ONNX models as parity tests.

Measured basis: `dmonitoring.onnx` has 50 `Conv` nodes carrying 2.7 GMAC
(shape inference times kernel size). The hard part is submit merging and tiling:
some depthwise shapes in the research harness need hundreds of submits, which is
acceptable for validation but not for a real-time pipeline.

### 3. Move the host half

Attention, norms, softmax, and the KV cache are still on the CPU. Two routes:

- Root-cause the `DEV=CL` failure. The default Mali/OpenCL path dies with an LLVM
  IR error on a 2-element vector index (`results/dev-cl-llvm-error.log`). Fixing
  it allows NPU for GEMM and convolution, GPU for attention and elementwise, and
  CPU only for the tail.
- Or lower DPU elementwise operations. `~/rk3588/examples/elementwise.py` already
  decodes `EW_CFG` and supports int16; those recipes can fuse bias, GELU, and
  residual adds and remove host round trips.

Projected outcome: fewer host round trips and more decode headroom. Measure with
the existing per-site stamps before and after; this has not been priced here.

### 4. Remove remaining dispatch overhead

The production path already chains submits, merges head tiles, and keeps packed
weights resident. Extend that to the remaining unfused sites rather than starting
over. Keep the timing protocol: pinned clocks, warm-up, three measured trials,
and per-trial `cur_freq`.

Do not micro-optimize the matmul encoder before a profile shows it is the
limiter. The historical baseline's bound left most token time outside the raw
submit floor, but that includes real GEMM work; use the site stamps to locate
the remainder.

### 5. Coverage, parity, robustness, mainline

- Add the nine models outside the twelve-row gate; `model-support.md` records the
  port cost for each.
- Add per-geometry numeric tests: odd k/n, padding, multi-domain, INT8 scales,
  zero accumulators, repeated calls.
- Handle timeout, reset, and poison recovery, and multi-process ownership. A
  backend that can wedge the board is not a backend.
- Establish the IOMMU domain limit from evidence. The 3 GiB budget is
  conservative; 3.906 GiB was followed by a reboot, and the root cause is not
  established.
- If mainline matters, port the Rocket adapter from `~/rk3588/openpilot` into
  `ops_rockchip`. The ABI tests pass there; numerical verification on mainline
  hardware is still pending.

## Ordering by goal

- **Pilot or any CNN first:** item 2. The LLM fusions do not transfer.
- **LLM speed first:** item 3, then item 1, then item 5.
- **Maintainability first:** item 1, because it turns model-specific patches into
  schedules.

## Do not

- Port per-shape convolution special cases. `conv_plan.md` rejects that route for
  the conv runtime as well.
- Compare FP16 linears-only to whole-model INT8. Define the basis before quoting
  a ratio.
- Use the historical 3–6x decode figure as the current target. It is the
  generic-GEMM baseline, not this branch.
