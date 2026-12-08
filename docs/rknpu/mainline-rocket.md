# Mainline rocket driver port (kernel 6.18)

This is the record of moving this checkout's NPU GEMM path from the vendor
`rknpu` DRM driver (`/dev/dri/card1`) to the upstream Linux 6.18 `rocket`
driver (`/dev/accel/accel0`). The register programming is unchanged; the userspace
transport and a small local kernel patch set changed (`patches/`).

**Qwen2-0.5B mainline parity (600 MHz): `run57` = 109.77 ms / 50.8704 tok/s.**
Three trials matched the cmac25 first token (738) and all 63 decode IDs, with
`problems=[]`. This supersedes the earlier 117.64 ms best, and it was the first
mainline row to clear the `final3` gate (TTFT 113.37, decode 49.2111) on the
shipped 97-submit / 519-task plan. Six of the twelve local rows now clear it;
the table is in [`models.md`](models.md).

| Run                       | TTFT trials (ms)         | Decode trials (tok/s)       | Median ms / tok/s |
| ------------------------- | ------------------------ | --------------------------- | ----------------- |
| 56, phase counters active | 110.62 / 110.92 / 110.80 | 49.0271 / 50.8322 / 50.8252 | 110.80 / 50.8252  |
| 57, confirmation          | 109.77 / 109.98 / 109.77 | 50.8871 / 50.8514 / 50.8704 | 109.77 / 50.8704  |

**The lever was the little-core clock governor, not the NPU.** `run55` and
`run56` are single-variable: policy0 (CPU0–3, the A55 cluster) moved from
`ondemand` to `performance` and nothing else changed.

| Run | policy0      | TTFT trials (ms)         | Trials under 115 ms |
| --- | ------------ | ------------------------ | ------------------: |
| 55  | `ondemand`   | 135.41 / 136.94 / 111.29 | 1 of 3              |
| 56  | `performance`| 110.62 / 110.92 / 110.80 | 3 of 3              |

Across `run52`–`run55` (12 trials, all after the `cool-to` poll was shortened)
only 4 were fast, and in 3 of those 4 runs the **last** trial was the fast one
— consistent with `ondemand` needing sustained load before it ramps. That
spread is ~25 ms, six times the 4.27 ms the row was short. `run51` is excluded
from the count: it still had the 5 s `cool-to` and its starts ranged 48.1–54.5
°C, so it cannot separate governor from thermal state. The mechanism inside the
fused call is not resolved: the slow trials ran +11 ms of dequantise and +6 ms
of cache sync, and those run on the pool helpers pinned to CPU4–6, so the
dependency is indirect (interrupt, workqueue or page-fault service), not the
dequantise's own clock.

Supporting changes, each verified in isolation but not separately worth 25 ms:

| Change | File | Isolated measurement |
| --- | --- | --- |
| blocked packer max scan + 16-byte store | `kernels/npu/npu_linear.py` (`qz_row_pack`) | 107.2 → 65.5 us per 128x896 pack, bitwise codes/scales |
| SwiGLU exp2 normal-exponent path | `kernels/cpu/swiglu_native.py` (`sw_exp2`) | 0.694 → 0.445 ms per 32x9728, bitwise |
| preserve pool helper pins in `pin_big_cores` | `decode_measure.py` | masks confirmed live: 4, 5, 6, caller 7 |
| `cool-to` poll 5 s → 0.1 s | `bench_llm.py` | start temp 54.5 C on every trial, no 4 C overshoot |

`qz_row_pack` is the packer every SDK plan calls (serial for norm-fused plans,
pooled otherwise); `qz_row_n_pack` in the same source is dead code. The byte
order, codes and scales are unchanged, so it cannot move a greedy ID — and it
did not.

Reproduction: mainline `rocket-parallel-r7`, local Q8_0 checkpoint,
`bench_replay_c.py --npu --prompt 128 --gen 63 --context 512 --warmups 6
--runs 3 --cool-to 55`. During the bench, all three NPU devices had
`power/control=on`, policies 0/4/6 were `performance`, cpuidle state1 was
disabled on CPU0–7, helper affinities were 4/5/6 (the benchmark now preserves
them), and the calling thread was pinned to CPU7 (`taskset -pc 7 "$pid"`) once
model setup began. The NPU ran 600 MHz and the board settings were restored
after each run. Reports and logs:
`results/rocket-qwen2-05b-parallel/{r56-600-little-perf,r57-600-confirm}`.

**For the 9728-wide Qwen2-0.5B gate/up, the six-part split stays (2026-12-08,
`run58`).** The largest penalty in the old 2×2 was the 3-part gate/up, so that cell
was re-run first — one toggle, down left merged. The shipped rule has since become
three parts for 4096 ≤ n ≤ 8960 and six above (`PREFILL_WIDE_3_MAX`, `867402f09`),
which is what closed Qwen3-0.6B:

| gate/up | down | submits / tasks | TTFT trials (ms)            | Median | vs shipped |
| ------- | ---- | --------------: | --------------------------- | -----: | ---------: |
| 6-part  | merged (shipped, `run57`) | 97 / 519 | 109.77 / 109.98 / 109.77 | **109.77** | - |
| 3-part  | merged (`run58`)          | 97 / 450 | 111.69 / 111.64 / 111.58 | **111.64** | **+1.87 ms** |

`run58` is 97 submits / 450 tasks exactly (`report.json` `npu_submits`), ids
identical, `problems=[]`, all starts 54.5 °C. Its three trials span 0.11 ms, so
+1.87 ms is resolved: the 3-part split is genuinely slower, just **1.2 ms less
slower** than the +3.1 ms the noisy 2×2 claimed. Shipped plan restored.

The down split was not re-run. It is not bitwise (98.4 % of elements differ,
`a955b382e`), it costs 46 submits instead of 23, and it was slower in every
configuration measured. Since parity needs identical greedy ids rather than
bitwise logits, it passed before, but there is no case for adopting it.

`run45`–`run50` were still measured with policy0 on `ondemand`, i.e. inside the
bimodal state that made `run51`–`run55` unreadable, so their 1–3 ms deltas were
not evidence. Only the 3-part cell has been re-measured; the split-down cells
remain formally unsettled and uninteresting. Nothing shipped depends on them.

Branch: `rkllm-clean2-mainline`, HEAD `889f3598a` (committed and pushed). The transport lives in
`tinygrad/runtime/ops_rockchip.py` and `tinygrad/runtime/autogen/rockchip.py`; the local kernel
patches are in `patches/`.

## Run labels

`runNN` is a benchmark run serial, not a driver version and not a configuration.
The historical result directories keep their original `rNN-...` names (for
example `r31-reuse-legal` is `run31`); prose uses `runNN`. A run's clock and
protocol are properties of that run, not of the label, so read the row, not the
number. In particular, `run43` and `run44` requested 1 GHz; their reports do not
contain an in-run NPU clock (see `results/mainline-rocket-log.md`).

## Why the whole mainline branch was not merged

`rockchip-mainline-6.18` already drives the rocket UAPI, but its renderer is
built for an older tinygrad with vector dtypes: `DType.scalar()`, `DType.vec()`
and `Ops.VECTORIZE` (195 `.scalar()` calls in its renderer). This checkout's
tinygrad has none of those (`DType` has no `scalar`/`vec`; `Ops` has no
`VECTORIZE`), so its renderer cannot run here. The model path in this checkout
emits explicit `SOURCE`/`BINARY` matmul programs (`extra/rockchip/npu_linear.py`)
and only needs the driver transport ported.

## What changed

| Area          | Vendor path before                                  | Rocket path now                                                   |
| ------------- | --------------------------------------------------- | ----------------------------------------------------------------- |
| Device        | `/dev/dri/card1`, `DRM_IOCTL_RKNPU_*`               | `/dev/accel/accel*` (first openable), `DRM_IOCTL_ROCKET_*`         |
| Allocation    | `RKNPU_MEM_CREATE` + `RKNPU_MEM_MAP`                 | `ROCKET_CREATE_BO` + `mmap(meta.offset)`                          |
| Cache sync    | `RKNPU_MEM_SYNC` with offset/size                    | `FINI_BO` before device reads, `PREP_BO` before CPU reads         |
| Submit        | `RKNPU_SUBMIT` with `task_obj_addr`, `subcore_task`  | `drm_rocket_submit` job with `in_bos`/`out_bos` handle lists       |
| Reset         | `RKNPU_ACT_RESET`                                    | none; rocket has no reset UAPI                                    |
| Domains       | `iommu_domain_id` per allocation                     | one address space per DRM file; domain id kept for bookkeeping    |
| Host compile  | clang for the finite-weight check                    | NumPy scan of the mapped BO (no clang on this board)              |
| Device registry| no renderer class                                   | stub `RockchipRenderer` (programs ship SOURCE/BINARY)             |

Rocket submission detail: the kernel writes the PC base and
`REGISTER_AMOUNTS=((regcmd_count+1)/2-1)` itself, then enables the units. The
command stream must therefore carry the full PC tail **inside** `regcfg_amount`.

## Crash root cause (two board reboots)

The first port kept the vendor PC-chain encoding. Rocket executes it literally,
and the vendor tail is not valid for it. Fixed by matching the working
`~/rk3588/experimental/kernel_6_18/gemm.py`:

1. `regcfg_amount` must include the 4-qword tail (`len(body)+4`), not just the
   body. This is step 7 of the port recipe in
   `~/rk3588/examples/kernel_6_18/README.md`; without it `OPERATION_ENABLE` is
   never fetched and the job does nothing.
2. The last-task tail must not emit `_cmd(1, 0)`; use PC base/amount `0`.
3. `PC_OPERATION_ENABLE` is `0xd` (`(6<<1)|1`, CNA/CORE/DPU) for the matmul
   path. `0x18` is the DPU-only gate used by `simple_add.py`; it hangs this
   path.
4. `PC_REGISTER_AMOUNTS` for a chained tail stays `ceil_div(next_len, 2) + 1`.

The rocket driver has a hard 500 ms DRM-scheduler timeout. A hung job is reset,
and the mainline 6.18 driver has a known NULL-deref on a failed submit cleanup
(see `~/rk3588/ref/librocket/kernel-patches/`), which is why a bad stream is a
reboot instead of an error.

## Verification on this host

Host: Orange Pi 5, kernel `6.18.24-current-rockchip64`, `/dev/accel/accel0`.

| Test                                                          | Result                                          |
| ------------------------------------------------------------- | ----------------------------------------------- |
| `rockchip-mainline-6.18` worktree direct add/matmul            | `add/matmul8/matmul4x64x32` `max_err=0.00000`   |
| `extra/rockchip/smoke_matmul.py` (64x64x64, direct runtime)    | `max_abs_err=0.0000 rel=0.00000`                |
| `npu_linear._matmul` model path, 3-core chains                 | `4x96x64`, `1x256x768`, `2x96x96` all `rel=0.00000` |

Commands:

```bash
cd /home/orangepi/tinygrad
.venv/bin/python extra/rockchip/smoke_matmul.py
```

## Address space and the model-size budget

The vendor driver gives each `RKNPU_MEM_CREATE` an `iommu_domain_id`; this
checkout's `extra/rockchip/npu_linear.py` uses up to 16 domains and packs
weights at a 3 GiB `DOMAIN_BUDGET` per domain because the driver's aperture is
4 GiB. The rocket driver instead keeps **one IOMMU domain per DRM file** and
sizes its `drm_mm` allocator from the IOMMU domain geometry
(`rocket_drv.c: drm_mm_init(..., aperture_start, aperture_end)`).

Consequences for this port:

- `ROCKCHIP:n` device names still work: all domains share the one rocket fd and
  address space, and the allocator stores the requested id in
  `meta.iommu_domain_id` so `check_domain` keeps passing.
- The 3 GiB `DOMAIN_BUDGET` is now only a bookkeeping heuristic. Whether a large
  model fits depends on the single rocket aperture, not on 16 separate windows.
- The task and command BOs are tiny and low (`0x0..0x9000` in the smoke test),
  so the 32-bit `regcmd` field is safe here.

## Reference map across the `~` trees

The three `~` trees are:

- `~/rk3588` — NPU reverse engineering, the vendor driver source, and the
  mainline-rocket example ports (the working `gemm.py` lives here).
- `~/rockchip-npu-notes` — hardware reference plus the FOSS `rocket-userspace` /
  `ggml-rocket` stack guide and an 11-model llama.cpp benchmark table.
- `~/rk3588gpu` — Mali/Panthor GPU bring-up, unrelated to the NPU port.

| Path                                                    | What it gives                                                       |
| ------------------------------------------------------- | ------------------------------------------------------------------- |
| `~/rk3588/README.md` §"RKNPU vs rocket mainline driver"  | The driver comparison table and migration options                   |
| `~/rk3588/examples/kernel_6_18/README.md`                | 8-step port recipe; step 7 is the `regcfg_amount`/PC-tail rule       |
| `~/rk3588/examples/kernel_6_18/simple_add.py`            | Known-good rocket submit; NPU health check                          |
| `~/rk3588/experimental/kernel_6_18/gemm.py`              | Working rocket matmul: tail, `regcfg_amount`, packing               |
| `~/rk3588/experimental/kernel_6_18/problem.md`           | Port log for the 6.18 examples, including PREP_BO timeout semantics |
| `~/rk3588/ref/librocket/README.md`                       | Userspace library; REQUIRED kernel patch for the NULL deref         |
| `~/rk3588/ref/librocket/kernel-patches/README.md`        | Crash signature and patch application steps                         |
| `~/rk3588/ref/rknpu_driver/`                             | Vendor driver source (`rknpu_job.c`, `rknpu_iommu.c`); extracted from airockchip/rknn-llm v1.1.0 |
| Linux v6.18 `drivers/accel/rocket/rocket_{job,gem,drv}.c` | Canonical rocket submit, GEM sync, and IOVA aperture behavior      |
| `~/rockchip-npu-notes/guide/README.md`                   | FOSS stack map: rocket-userspace, ggml-rocket, tflite-rocket        |
| `~/rockchip-npu-notes/perf/benchmarks.md`                | 11-model prefill/decode table at 600 MHz (different model set)      |
| `~/rockchip-npu-notes/MODEL-NOTES.md`, `TUNING.md`       | Per-model behavior and `ROCKET_*` tuning flags                      |
| `~/rk3588gpu/`                                           | Mali/Panthor GPU bring-up; unrelated to the NPU port                |

Note: `~/rockchip-npu-notes/perf/benchmarks.md` benchmarks a different model
set (SmolVLM2, Llama-3.2-3B, Ministral, Phi-4, Qwen3.5-9B, ...) through
llama.cpp/ggml-rocket, not this checkout's 12 tinygrad models.

Also not available here: the notes guide's component repositories
(`rocket-userspace`, `ggml-rocket`, `tflite-rocket`, `patches`) are not checked
out in `~`, and `~/rk3588/ref/rknn-llm` and `~/rk3588/ref/rknn-toolkit2` are
empty directories (submodules not initialised).

## This checkout's 12 models

From `extra/rockchip/pinned_table.py`:

`qwen35-4b`, `qwen35-08b`, `qwen35-2b`, `qwen25-15b`, `gemma2-2b`, `phi3-38b`,
`qwen3-vl-2b`, `qwen3-06b`, `qwen2-05b`, `tinyllama`, `gemma4-e2b`,
`deepseekocr-3b`.

The gate command is in `README.md`.

## Closed levers and prerequisites (2026-12-09)

- **Clock:** 600 MHz stays. `run45` at 600 MHz measured 119.25 ms and `run46` at 1 GHz 116.99;
  neither is the row, and the 1 GHz request did not deliver a gain (the core clock was not measured
  in-run). The module parameter is `rocket_npu_clk_hz`.
- **Geometry:** six parts for the 9728-wide Qwen2-0.5B gate/up; three parts for 4096 ≤ n ≤ 8960 and
  six above on everything since `867402f09`, which closed Qwen3-0.6B and took Qwen2.5-1.5B to
  267.33 ms.
- **Timing prerequisites:** hold `power/control=on` for the three NPU devices while timing; release
  it before `rmmod`. Policies 0/4/6 `performance`, cpuidle state1 off, caller on CPU7.
- **Kernel:** the transport needs the local patches in `patches/` (IOMMU keep-attach, parallel
  submit); the build and clock recipe is in `results/mainline-rocket-log.md` §Kernel fix.
- **History:** the 2026-12-07/08 lab log (first rows, 10x analysis, geometry sweeps, crash record,
  kernel fixes) is `results/mainline-rocket-log.md`; provisioning is in `README.md`.
