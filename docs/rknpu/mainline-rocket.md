# Mainline rocket driver port (kernel 6.18)

This is the record of moving this checkout's NPU GEMM path from the vendor
`rknpu` DRM driver (`/dev/dri/card1`) to the upstream Linux 6.18 `rocket`
driver (`/dev/accel/accel0`). The register programming is unchanged; only the
userspace transport changed.

**Qwen2-0.5B mainline parity (600 MHz): `run57` = 109.77 ms / 50.8704 tok/s.**
Three trials matched the cmac25 first token (738) and all 63 decode IDs, with
`problems=[]`. This supersedes the earlier 117.64 ms best, and it is the first
mainline row that clears the `final3` gate (TTFT 113.37, decode 49.2111) on the
shipped 97-submit / 519-task plan.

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

**The geometry re-test under the stable protocol says the six-part gate/up stays
(2026-12-08, `run58`).** The largest penalty in the old 2×2 was the 3-part
gate/up, so that cell was re-run first — one toggle, down left merged:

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

Branch: `rkllm-clean2-mainline` (from `rkllm-clean2`). The port is an
uncommitted working-tree diff in:

- `tinygrad/runtime/autogen/rockchip.py`
- `tinygrad/runtime/ops_rockchip.py`

## Run labels

`runNN` is a benchmark run serial, not a driver version and not a configuration.
The historical result directories keep their original `rNN-...` names (for
example `r31-reuse-legal` is `run31`); prose uses `runNN`. A run's clock and
protocol are properties of that run, not of the label, so read the row, not the
number. In particular, `run43` and `run44` requested 1 GHz; their reports do not
contain an in-run NPU clock (see the clock caveat below).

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
| `~/rk3588/examples/kernel_6_18/simple_add.py` (health)         | `SUBMIT ret=0`, `ADD ... PASS`                  |
| `rockchip-mainline-6.18` worktree direct add/matmul            | `add/matmul8/matmul4x64x32` `max_err=0.00000`   |
| `extra/rockchip/smoke_matmul.py` (64x64x64, direct runtime)    | `max_abs_err=0.0000 rel=0.00000`                |
| `npu_linear._matmul` model path, 3-core chains                 | `4x96x64`, `1x256x768`, `2x96x96` all `rel=0.00000` |

Commands:

```bash
cd /home/orangepi/tinygrad
python3 extra/rockchip/smoke_matmul.py
python3 ~/rk3588/examples/kernel_6_18/simple_add.py
```

## First model row on the rocket driver

Four rows ran the full 3-warmup + 3-trial protocol through
`bench_replay_c.py --npu` (all on local checkpoints):

| model | TTFT ms (trials) | median | decode tok/s (trials) | median | prefill submits | decode submits/token |
| ----- | ---------------- | ------ | --------------------- | ------ | --------------- | -------------------- |
| qwen2-05b | 857.59 / 690.70 / 699.69 | **699.69** | 4.3601 / 4.2560 / 4.3612 | **4.3601** | 150 | 127 |
| qwen3-06b | 672.91 / 675.18 / 676.19 | **675.18** | 3.8747 / 3.7046 / 3.8476 | **3.8476** | 146 | 119 |
| qwen35-08b | 1047.21 / 930.66 / 1009.86 | **1009.86** | 3.1539 / 3.1831 / 3.2185 | **3.1831** | 130 | 107 |
| tinyllama | 1369.99 / 1158.80 / 1190.73 | **1190.73** | 2.5212 / 2.4956 / 2.5137 | **2.5137** | 133 | 112 |

- NPU active on all four; 5.0-5.6 ms enqueue time per decode token, 471-568 MiB
  packed weights, 97-113 linears.
- All three trials produced **identical greedy token ids** on every row;
  `problems=[]`; reports are in `docs/rknpu/results/rocket-*`.

### Where the 10x actually goes (corrected 2026-12-07)

Instrumenting the model path showed an average `PREP_BO` wait of 1.28 ms, but
the distribution is broad: p50 0.41 ms, p90 2.85 ms, p99 7.06 ms, max 44.6 ms,
none above 100 ms. That is queueing/jitter, not a fixed per-job driver cost.

Direct probes on this board (stock rocket, clang-18 userspace toolchain):

| probe | result |
| ----- | ------ |
| Greg Ordinary `submit_overhead_rocket`, `8x64x16`, blocking | 86.6 us/job |
| same, busy-poll | 41.1 us/job |
| same, `1x96x64` | 51.9 us/job |
| our fp16 regcmd through the Python/rocket path | 75 us/job |
| Greg's recipe through the same path | 94.8 us/job |
| synthetic `NPULinear` 896x896 (real INT8 path) | **5.96 ms/call**, of which only 0.34 ms is PREP |

So the driver, the command stream and the ioctls are **not** the 10x: the
dominant cost is **host-side work per Linear** in the raw path (quantise kernel,
h2d, dequant kernel, tinygrad launches). The vendor's 49 tok/s used the fused C
wrapper that does quantise + submit + dequantise in one C call (measured
1.5 -> 0.2 ms/Linear). It is disabled here because its C source issues the
vendor `RKNPU_SUBMIT` directly. Porting that submit (and its syncs) to the
rocket UAPI is the main optimization remaining.

The persistent-IOMMU patch still helps the wait/jitter component, but it is not
the whole gap. The earlier claim that a fixed 2 ms IOMMU attach explained the
10x was too strong.

**Fused submit port (done).** `extra/rockchip/rocket_shim.c` is loaded through
ctypes and its `rk_rocket_submit` / `rk_rocket_sync` are passed to the generated
fused C as function pointers (`params[25]`, `params[26]`). The C now builds the
rocket job from the vendor task array, passes `in_bos=[cmd,payload,weight]`,
`out_bos=[out]`, and syncs with `FINI_BO`/`PREP_BO`. Results:

| test | raw path | fused + shim | + kernel module (600 MHz, IOMMU) |
| ---- | -------- | ------------ | ------------------------------- |
| synthetic `NPULinear` 896x896 | 5.96 ms/call | **2.58 ms/call** | — |
| qwen2-05b full 3+3, TTFT | 699.69 ms | **544.10 ms** | **201.65 ms** |
| qwen2-05b full 3+3, decode | 4.3601 tok/s | **5.399 tok/s** | **16.9519 tok/s** |

The module row is the local qwen2 row after loading
`/home/orangepi/rocket-6.18.24/rocket.ko rocket_npu_clk_hz=600000000` (081 clock +
089 clocks-by-name + IOMMU keep-attach). The generated ids match the fused
report exactly and `problems=[]`.

Post-kernel `fused_stats` on a quick run: `sync_ns` 0.52 s (was 1.70 s),
`submit_ns` 12.8 ms — the clock and keep-attach removed ~3.3x of the wait.
A core-count A/B on the 4864-wide layers (`4864:2`) gave 16.84 tok/s vs 16.95
with the shipped 3-core split, so it was not adopted. The remaining gap to the
documented 141-146 ms / 41-49 tok/s is ~1.4-1.7x TTFT and ~2.5-2.9x decode; it
is per-task dispatch at 600 MHz. `086` batched submit does not apply to INT8
(CACC clears per kick), and 1 GHz needs the voltage patch with V/f risk.

The first 58 of 63 greedy tokens match the raw path; the last five diverge
(rounding-level difference between the fused and raw accumulations), and the
fused run has `problems=[]`.

`fused_stats` from a quick run show where the remaining wall is: `sync_ns`
1.70 s vs `submit_ns` 7.9 ms, `quantise_ns` 3.1 ms, `dequant_ns` 4.4 ms — still
the per-submit kernel wait. Per-call shim counters on a synthetic 896x896
`NPULinear` give `FINI_BO` 3 us and `PREP_BO` ~0.34-0.38 ms, so the wait is job
execution, not cache maintenance. Fused synthetic scaling:

| width | fused ms/call |
| ----- | ------------- |
| 896   | 3.31 |
| 1792  | 9.69 |
| 4864  | 17.99 |

The job time grows with the layer, and the vendor's 49 tok/s was measured with
the NPU at 1 GHz; this kernel exposes no NPU devfreq, so the boot clock is the
main remaining lever, together with the per-job kernel wait. Both need
root/kernel work; the userspace fused-submit port is complete.

### Decode parity: three-core parallel submit (2026-12-07)

The qwen2-05b decode gap was **not** clock, DDR or the host. A per-submit trace
(`drm_sched_job_queue`/`run`/`done` plus the NPU IRQs) showed:

- one submit ran the vendor's three column slices **on one core**, serially,
  each task started by its own completion IRQ. The vendor driver runs them on
  three cores; `drm_rocket_job` puts all tasks of a job on one core.
- every submit paid **20.5 us** of `queue -> run`, because drm-sched starts jobs
  from an unbound workqueue that lands on the A55 cores. 97 sequential submits
  per token make that 2 ms.
- the `down` projection (m=1, k=4096) ran at 16.9 GB/s against 27 GB/s for the
  rest: its three 320/320/256-wide column parts missed the `n>=512` test, so it
  kept the CBUF formula's four weight banks (0x48) instead of eleven (0xb1).

Measured per token at 600 MHz, in this order:

| change | TTFT ms | decode tok/s | ms/token |
| ------ | ------: | -----------: | -------: |
| fused submit, one core (baseline) | 201.65 | 16.9519 | 59.0 |
| three cores, one job per lane | 130.19 | 37.0748 | 27.0 |
| + IRQs on CPUs 5/6/7 | 127.22 | 40.3323 | 24.8 |
| + CPU `performance` governor | 126.57 | 37.6030 | 26.6 |
| + inline submit (`r4`, no scheduler wake) | 124.59 | 42.4869 | 23.5 |
| + inline wait, no BO/fence per submit (`r5`) | 123.51 | 45.0866 | 22.2 |
| + CBUF 0xb1 for k=4096 (`r6`) | 123.00 | 47.0456 | 21.3 |
| + completion spin before sleeping (`r7`) | 121.28 | **49.6608** | **20.1** |
| reference `final3` (vendor driver) | 113.37 | 49.2111 | 20.3 |

Decode is at parity: 49.4131 and 49.5471 median over two independent 3+3 runs
against 49.2111, i.e. 20.24 vs 20.32 ms/token. TTFT is 7% behind (121.6/122.1 vs
113.4). Every run: identical greedy ids, `problems=[]`, DDR 2112 MHz
(`scmi_clk_ddr`, same as the reference pinned), NPU 600 MHz, no kernel oops.

What each part is, and where it lives:

| part | file | why |
| ---- | ---- | --- |
| three lanes, one scheduler entity per core | `docs/rknpu/patches/0002-rocket-parallel-submit.patch` | `drm_rocket_job` runs all tasks on one core; the vendor's column slices are independent |
| inline submit + core wait | same patch, `ROCKET_FAST_SUBMIT`/`ROCKET_FAST_WAIT` | removes the 20 us workqueue wake per submit |
| spin-then-sleep completion | `extra/rockchip/rocket_shim.c` | the wake costs more than the usually-short remaining wait |
| one task per decode projection | `tinygrad/runtime/ops_rockchip.py` (`_decode_parts_count`) | a one-row slice with three column parts paid three launches for one row |
| CBUF 0xb1 for every m=1 k=4096 | `tinygrad/runtime/ops_rockchip.py` | the Qwen2-0.5B down parts are narrower than the old `n>=512` gate |

The driver is a private ABI: `rocket_shim.c` probes `ROCKET_FAST_SUBMIT` and
falls back to `ROCKET_SUBMIT`/`ROCKET_PARALLEL` when the loaded module predates
it, so the userspace side is safe on the stock module. The inline path tracks no
BOs and attaches no fences; it is valid only for a caller that already waited
for the previous job, which the fused wrapper does on every call.

Remaining TTFT gap, and what it is not: prefill issues 97 submits / 519 tasks
(the 120 / 450 figure is the cmac25 geometry; see
[results/parity-2026-12-08-cmac25.md](results/parity-2026-12-08-cmac25.md)),
and the stock path starts each extra task from its own completion IRQ, so the
`086` task-chain mode looked like the cause. It was implemented
(`TASK_NUMBER = task_count`, the PC follows each task's `PC_BASE_ADDRESS` link
and raises one IRQ per job) and measured: identical greedy ids, no faults, no
timeouts, TTFT 121.23 vs 121.59 and decode unchanged. The chain IRQs are
therefore not the bottleneck and the mode is not shipped. Profiling one warm
prefill instead gives NPU wait 60.5 ms, quantise 6.5, dequantise 12.6, submit
1.1, and ~40 ms of tinygrad CPU kernels outside the fused calls; the gap is
prefill throughput on both sides, not dispatch.

**1 GHz trades TTFT for decode, so 600 MHz stays.** Sampling
`/sys/kernel/debug/clk/clk_summary` every 0.5 s through a full 1 GHz run shows
`scmi_clk_npu` at 1000000000 for the whole run (200000000 only while idle), so
the rate is applied. At that rate: **TTFT 119.00 ms on all three trials**
(121.6 at 600 MHz) but decode **45.16/46.29/45.16** against 49.5 at 600 — the
host half of decode loses ~9%. The clock does not buy back the remaining TTFT
either: 119.0 is still 5% off 113.37. Keep `rocket_npu_clk_hz=600000000`.

**TTFT decomposes into a fixed part and a per-token part.** Same argv, only
`--prompt` changed, two measured trials each: 64 tokens 67.74/67.39 ms, 128
tokens 120.90/121.42 ms. Fitting those two points gives

    TTFT(T) = 15.0 ms + 0.828 ms * T

so the 128-token row is 15 ms of one-off work (the one-row vocabulary head reads
136 MB, plus the last block and the first sample) and 106 ms that scales with the
prompt. Doubling the prompt costs 1.79x, not 2x, so prefill attention is not a
super-linear term at this length and there is no large fixed host stall left to
find. The reference's 113.37 would be 7.6 ms less on one side or the other of
that split.

**The little cluster does not help the quantise/dequantise (measured, rejected).**
The pool was widened to eight groups (helpers 0-2 on cpus 4-6, 3-6 on cpus 0-3) and the fused
quantise/dequantise dispatched eight groups for rows >= 64. Two things went wrong:

- `decode_measure.pin_big_cores()` pins *every* thread of the process to cpus 4-7 at import, so
  the new workers were dragged back onto the big cluster and eight groups fought over four cores
  (`dispatch_us` 7784, quantise 936 ms). Re-asserting each worker's core on wake fixed that.
- With the workers really on the A55s the split is slower, not faster: quantise 6.5 -> 13.4 ms,
  dequantise 12.9 -> 16.3 ms, TTFT 120.6 -> 134.6 ms, decode 49.8 -> 48.8. The slices are too
  small (about 14k elements each) to pay the doubled dispatch (10 -> 19.5 us) plus the little
  cores' lower per-byte throughput, and the eight-way row split also changed the generated ids,
  so it is not bitwise either. Reverted; both files are back at their committed state.

**The declared KV/rope fusion is neutral too (wired, measured, reverted).** `KV_ROPE_FUSED` was
wired to `extra/rockchip/kernels/cpu/kv_rope_native.py` (rope on k + `stack(k,v)` + the masked KV
store in one kernel). Its self-test is bitwise and in-place at the prefill geometry (kvh 4, tok 128)
and at the decode ones, and the model's greedy ids are unchanged, but the numbers do not move:
TTFT 120.49 against 120.57, decode 49.69 against 49.80, and none of quantise / dequantise / sync
changes. The three per-layer passes it removes are a few microseconds each. Reverted, so the tree
stays measurement-driven.

The other per-layer fusions are already on: `ATTN_KERNEL` is true and
`attn_native.supported(128, 14, 2, 64, 512)` holds, so prefill attention already runs the native
kernel, and `FFN_PACK_NATIVE` runs the gate/up pack in C.

**The fixed prefill cost is the weight stream, not a dispatch floor.** Measured with the shim's
own per-call timers at prompt 8 (120 submits, m=8): prefill wall 24.7 ms of which wait 18.90,
PREP_BO 0.46 and FINI_BO 0.20. That is 157 us per submit, and the same submit at m=1 (decode) waits
176 us, so the wait is not a wake or a per-submit floor: each submit streams its ~3.98 MB weight
slice (477 MB over 120 submits), which is 132 us at our best measured 30 GB/s and 18.9 ms across
the prefill. Skipping PREP_BO would recover 0.46 ms of 120. Their implied fixed part (~11.6 ms)
would need ~41 GB/s, above anything measured on this NPU at 600 MHz or 1 GHz.

**The prefill K-tile merge ships (bitwise, -1.7 ms).** K=4864 exceeds the 4096 wall, so the down
projection used to submit twice: `k=4096` as two 64-row halves (the recipe refuses m>64 above
k=2048) and `k=768` as one 128-row task. They are one 9-task mixed-m chain now, both tiles' codes in
one payload row (stride 4864) with the CNA input stride (`0x107c`, now an `in_stride` argument of
`_int8_matmul_body`) set to it. That register is why `k2` was decode-only: it was baked as `k`, so a
merged plan read the second tile at 768 instead of 4864 and the ids differed. Planes concatenate as
`[A half0][A half1][B]`; the pooled dequantise reads A as two `(n/4,64,4)` regions at `g*64*n` and
B as one `(n/4,128,4)` region at `2*64*n`, summing `scales[t]` with `scales[128+t]`, and the payload
header doubles for the second tile's scale row.

| qwen2-05b, 3+3 | TTFT ms | decode tok/s |
| -------------- | ------: | -----------: |
| before the merge | 120.57 / 120.89 / 120.29 | 49.799 / 49.770 / 49.860 |
| after the merge | **118.83 / 118.12 / 118.91** | **49.822 / 49.828 / 49.838** |
| `final3` | 113.37 | 49.2111 |

120 -> 97 prefill submits, greedy ids identical, `problems=[]`.

**The little-cluster split fails a second time, and now for a visible reason.** Widening the pool to
eight groups (helpers 0-2 on cpus 4-6, 3-6 on cpus 0-3, each re-asserting its core on wake against
`decode_measure.pin_big_cores`) makes every *four*-group dispatch slower, not faster:
`dispatch_us` 7454, quantise 751 ms, dequantise 661 ms, TTFT 2867 ms, ids different. The pool stats
show why the earlier attempt never had a chance either: `worker_us` is non-zero for workers 0-2 and
**0.0 for 3-6**, because a four-group dispatch only ever asks groups 0-3 for work — the A55 helpers
are woken and never used, while the caller waits on them. Using them needs a *different* group count
for the quantise/dequantise (eight, with the weighted slicing the experiment was meant to add), which
was not reached before the regression showed up. Reverted; the shipped merge re-runs at TTFT
119.54/119.61 (118.12-118.91 in its own 3+3) with decode 49.79 and identical ids.

**Weighted eight-way quantise/dequantise: correct arity, but 2.6x slower (measured, reverted).**
With the arity and the weighted partition changed together (big groups 20% of rows each, A55 groups
5%), every worker is used — `worker_us` 15/16/15/5.6/5.6/5.8/5.8 and `dispatch_us` 21 us against
7.4 ms for the arity-only attempt — but the dequantise goes **12.5 -> 33 ms** and TTFT to 143.4.
The cause is structural: eight groups force the *scalar* dequantise body, because the vectorised
32x32 tiled body requires 32-row-aligned slices and a 128-row prefill tile only splits into four of
them. The scalar body is ~2.6x the tiled one, so the extra cores cannot pay for it. Four groups with
the tiled body is the optimum for this tile height. Reverted.

**Prefill CBUF weight banks: the formula is required, not conservative (swept, rejected).**
`CBUF_PREFILL_BANKS` raised only the weight nibble at m>1 and kept the formula's data banks. The
per-shape prefill counters (about 1500 samples per run) show why it is tempting — the formula leaves a
128-row `k=4096` tile just two weight banks (0x2a):

| weight banks | prefill wait | `down` 896x4096 | `gate/up` 9728x896 | TTFT |
| -----------: | -----------: | --------------: | -----------------: | ---: |
| formula      | 60.0 ms      | 18.82 ms        | 28.63 ms           | 118 |
| 8            | 57.8         | 16.71           | 28.58              | 117 |
| 11           | 56.8         | **16.17**       | 28.18              | 115 |
| 12           | 57.3         | 16.42           | 28.29              | 116 |

Eleven looks like -1.35 ms of TTFT, but the generated ids are **62-63 of 63 tokens different from
token 0**: with the bank count the tile needs, the stream overflows and the CNA produces garbage,
which is also why it "runs faster". The formula's two weight banks for that tile are a correctness
requirement. Reverted.

**The column-strided eight-way tiled dequantise segfaults.** Splitting the tiled body over strided
32-column tiles (`j0 = 32*group; j0 < width; j0 += 32*nd`) with the eight-group pool and the tile
left enabled crashes the process outright, so that route is closed at this geometry as well; the
arithmetic ceiling for it was about 1.4-1.8 ms (weighted big/little columns: 21.4% makespan against
25% for four uniform groups), which would not have reached 113.37 anyway. Reverted; the shipped
merge re-runs at 119.18/120.38 with identical ids.

**Correction: the prefill geometry sweep was invalid, and there IS a ~56 us per-task cost.** The
`FORCE_MROWS64` arm of that sweep patched `extra.rockchip.kernels.npu.npu_linear`, but the benchmark
imports `kernels.npu.npu_linear` (two module objects), so both arms ran the same geometry — the task
count proves it: 3636 in both. Re-run with the right module:

| arm | tasks | prefill wait | qkv | o | gate/up | down | mean task |
| --- | ----: | -----------: | --: | -: | ------: | ---: | --------: |
| m=128 tiles (default) | 3636 | 60.4 ms | 4.13 | 3.72 | 28.26 | 19.59 | 205.1 us |
| 2x64-row tiles | 4275 | 64.4 ms | 5.12 | 4.57 | 30.97 | 18.95 | 188.8 us |

Halving the rows per task doubles the k<=2048 task count and costs 4.0 ms, i.e. **~56 us of fixed
cost per task** (about 22 ms of the 60 ms wait over ~400 tasks per core). It does not become a lever:
the model's Linears are strictly sequential (qkv -> attention -> o -> gate/up -> down), so there is no
independent pair to merge as the down K-tiles were, and the geometry is already at its legal maximum
(one task per core at m=128, which this run confirms is the faster cut).

**Prefill task geometry makes no difference (swept, all bitwise-equal) - RETRACTED, see above.** Against the per-shape wait
counters (about 1500 samples per run, prompt 128), three geometries were compared with the first two
generated tokens matching the reference in every arm:

| prefill geometry | wait | qkv | o | gate/up | down |
| ---------------- | ---: | --: | -: | ------: | ---: |
| 3 parts (one task per core) | 60.8 ms | 4.17 | 3.72 | 28.85 | 19.45 |
| 6 parts (two chained per core) | 60.2 | 4.17 | 3.66 | 28.54 | 19.10 |
| 2x64 rows (`FORCE_MROWS64`) | 60.0 | 4.22 | 3.68 | 28.57 | 18.91 |

All within 1.3%, i.e. noise: the prefill wait is the weight stream and the arithmetic, not how the
tile is cut. No variant is shipped; the default geometry stays.

**The prefill wait is not clock-bound either (per-shape counters at both clocks).**

| prefill wait | 1 GHz | 600 MHz |
| ------------ | ----: | ------: |
| total        | 59.0 ms | 60.0 ms |
| qkv 1152x896 | 4.01 | 4.18 |
| o 896x896    | 3.66 | 3.64 |
| gate/up 9728x896 | 27.95 | 28.58 |
| down 896x4096 | 18.67 | 18.95 |
| TTFT         | 117 | 119 |

A 1.67x compute clock buys 1.0 ms of 60, so the prefill limit is the CNA/CBUF data path, not the MAC
clock. `final3`'s 113.37 implies ~54 ms of prefill wait, which no clock this board validates reaches;
a prefill-at-1-GHz / decode-at-600 split would land at ~117 ms and is not worth its complexity or the
1 GHz instability. 600 MHz stays.

**A larger prefill K tile wedges the board (k=4864, one tile, measured).** The reference archive
reports a CBUF wall at k<=11264, so a single unpadded k=4864 tile for the down projection looked
legal: at m=64 the bank formula gives `0x2a` (two weight banks), not the `0x1b` floor that the
tree's own note records as the timeout case. It is not legal on this board: the ioctl returns -EIO,
three `NPU job timed out` lines appear in the kernel log, and the machine **rebooted**. `k=4096` at
m=64 (banks `0x48`) is the real wall for this recipe. After the reboot the stock module auto-loaded
(the 32768-byte build has no `rocket_npu_clk_hz` parameter), the patched `rocket-parallel-r7.ko` had
to be re-inserted, and the CPU `performance` governors plus the 5/6/7 IRQ affinity had to be re-applied
— all of which are runtime state.

**A per-phase clock split (1 GHz prefill / 600 MHz decode) is not viable.** Its ceiling was measured
by running the whole 3+3 at 1 GHz, which is exactly what the prefill half would see: the kernel logs
the rate applied and reading back, but the run landed at **TTFT 1434.38 ms and decode 2.55 tok/s
with identical greedy ids** — the array computed the right answer roughly ten times slower, i.e. the
NPU did not actually run at 1 GHz. Earlier 1 GHz runs gave 117-119 ms with a 9% decode regression;
together that is two failure modes (silent ~10x slowdown, and the measured host regression) around a
1-2 ms prefill gain. Since the best case (117 ms) is still +3.2% against 113.37 and the failure case
is a 12x regression, the split is not implemented: switching the shared SCMI clock inside the submit
path is precisely the operation this board's notes record as hard-locking, and it would not reach
parity even when it works. 600 MHz stays.

**The prefill wait is 73% row-scaled, and that part is not the weight stream.** Holding the weights
constant and varying only the row count isolates the two halves: prompt 8 and prompt 128 stream the
same 477 MB. Fitting `wait(m) = W + C*m/128` to the measured 18.90 ms (m=8) and 60.0 ms (m=128)
gives

| part | time | rate |
| ---- | ---: | ---: |
| weight stream `W` | 16.2 ms | 29.5 GB/s, at the ~30 GB/s ceiling |
| row-scaled `C` | 43.8 ms | 73% of the wait |

So the stream is already optimal and `final3`'s "implied 41 GB/s" was an artifact of attributing the
whole wait to the weights. The 44 ms row-scaled part is the real target, and it is **not the MAC
array**: a 1.67x compute clock moves the whole wait by 1.0 ms. If it were MACs it would be running at
2.92 TFLOP/s of the 3.7 TFLOP/s peak a 600 MHz 3-core part implies, i.e. 79% — yet it does not
scale with that clock, so it is a fixed-rate data-path cost (CNA/CBUF feed and DPU output), and the
only register that touches it, the CBUF bank count, corrupts the output (measured) or reboots the
board at larger K (measured). That is a driver/silicon path, not another userspace knob.

**Per-task timing in the driver: a prefill task is 6.5x its I/O, so it is not I/O-bound.** The driver
timestamps every task from the submit that starts it to the completion that retires it
(`ktor`/`ktime_get` into `rocket_task_ns` and `rocket_task_cnt`, readable as module params). A warm
run (two warmups plus one trial, gen 1) gives, per core, 831 tasks at a mean of **239.7 us**, and the
per-core totals (187-218 ms over three prefills, ~66 ms each) match the measured 60 ms prefill wait,
so the instrumentation is consistent. An average task streams 574 KB of weights (19 us at 29.5 GB/s)
and writes ~500 KB of DPU output (17 us): **36 us of I/O against 240 us measured, 6.5x**. The
weight-DMA and DPU-write terms are therefore ~15% of a task; the rest is the CNA/CBUF feed and the
compute, which is exactly the part the 1.67x clock did not move (1.0 ms of 60).

**Per-shape attribution: no prefill shape is anomalous.** Per-shape wait divided by the task geometry
each plan emits (per core, 600 MHz):

| shape | us/task | MMAC/task | KB/task | TMAC/s | GB/s |
| ----- | ------: | --------: | ------: | -----: | ---: |
| qkv 1152x896 | 174.2 | 44.0 | 344 | 0.253 | 3.10 |
| o 896x896 | 151.7 | 34.3 | 268 | 0.226 | 2.78 |
| gate/up 9728x896 | 1190.8 | 371.8 | 2905 | 0.312 | 3.83 |
| down 896x4096 | 263.2 | 78.4 | 1225 | 0.298 | 4.94 |
| head 151936x896 | 660.0 | 6.5 | 6474 | 0.010 | 9.85 |

The four compute shapes all sit at 37-51% of the 0.614 TMAC/s a 600 MHz core implies (0.226-0.312,
a 1.35x spread), so there is no single shape running slow. The head is the only bandwidth-bound one
and it is at the 29.5 GB/s aggregate ceiling (9.85 GB/s x 3), which is why it costs just 4.6 ms. A
uniform fraction of peak that does not move with a 1.67x clock is a shared fixed-rate feed, not
per-shape tuning.

**DATA_REUSE confirms the per-task cost is the CBUF activation refill - and is unsafe globally.**
Setting `CNA_CBUF_CON0` bit 12 (the notes' DATA_REUSE, an operand the checkout had never set) on every
INT8 task gives:

| | prefill wait | qkv | o | gate/up | down | head | TTFT | ids |
| - | -----------: | --: | -: | ------: | ---: | ---: | ---: | --- |
| baseline | 59.8 ms | 4.06 | 3.67 | 28.15 | 19.18 | 4.68 | 118 | ok |
| DATA_REUSE | **52.2 ms** | 3.09 | 2.63 | 27.48 | **14.27** | 4.68 | **110** | **wrong** |

The 7.6 ms saved is the skipped input-feature refetch, so the ~56 us per-task constant measured
earlier **is** the CBUF activation fill (down, whose tasks differ in rows/K, loses 4.9 ms while
producing wrong numbers). The bit is only valid where consecutive tasks on a core share the input -
here the one-row head (7 column slices) and the decode gate/up chain - and single-task-per-core
submits have nothing to reuse. Applied globally it corrupts, as the ids show. Not shipped; the
sound gain is confined to the head (~0.3 ms) and needs per-plan gating.

**Why the 7.6 ms DATA_REUSE win cannot be made legal at this geometry.** The bit only skips a fill
that is *repeated* for the same input. Counting distinct inputs per core per prefill submit:

| submit | tasks/core | distinct inputs | fills today | fills with reuse |
| ------ | ---------: | --------------: | ----------: | ---------------: |
| qkv / o / gate-up (m=128, 3 column parts) | 1 | 1 | 1 | 1 |
| down merged (2 row halves + k=768) | 3 | 3 | 3 | 3 |
| head (7 column slices of one row, m=1) | 7 | 1 | 7 | 1 |

Only the head repeats a fill, and its fill is one row (~1 KB, a few us), so a gated bit is worth well
under 0.1 ms there. Broadening the tasks (more column parts per core) does not reduce distinct inputs
either: it splits the same activation into more slices, so the fill is still paid once per input and
the narrower tiles only add chain IRQs - measured earlier as +4.0 ms for a 2x task count. The global
bit's 7.6 ms came from skipping *required* fills, which is why the ids were wrong.

**A per-plan DATA_REUSE gate is not safe and not worth anything (measured).** The bit was then set
only where a plan chains more than one task per core with the same `lhs` (the head's column slices
and the decode gate/up pair): greedy ids still differ, and TTFT is 119.70/119.84/119.14 against
120.07/120.61/119.53 without it - the predicted sub-0.5 ms, inside noise. The selection is proof that
"same lhs" is not sufficient either: those chains differ in more than the column range, so the
hardware's "resident input" is not the same operand. DATA_REUSE is therefore unusable in this model
in any form; reverted.

**Two geometry sweeps were invalid; only the row-split result stands.** The column-split arms
(`PREFILL_PARTS`) never applied - the knob had been removed when the earlier experiment was reverted,
so `hasattr` fell back to 3 and both arms ran 3636 tasks, which the driver's task counter shows
directly. The same mistake invalidated the `FORCE_MROWS64` arm of the first "flat geometry" sweep.
Only the re-run of the row split is valid, and it is the one measurement that shows a cost: 3636 ->
4275 tasks, prefill wait 60.4 -> 64.4 ms. So a task does cost ~56 us, but the "column split is free"
half of that comparison is unestablished and should not be relied on.

**The six-part column split is not implemented in the plan path (IndexError).** Re-running the
column-split experiment with the knob verified applied (`PREFILL_PARTS = 6` printed by the process)
raises `IndexError: tuple index out of range` while building the plan: the prefill plan and its
dequantise only handle the part counts the recipe emits (three, or a single part), so the experiment
that would separate "cost per task" from "cost per task height" needs that path implemented first.
The row-split result therefore remains the only established one, and the shipped state is unchanged:
`run25` re-runs at TTFT 119.47/119.20 with decode 49.75/49.82 and identical ids.

**Six column parts, finally measured: extra tasks cost time in both directions.** The plan-path
IndexError was `int8_task_plan` telling `_encode_task_chain` that the *part* count was the *core*
count, so six parts asked for six lanes and the submit-table lookup overflowed; capping it at `cores`
made the arm run. Per-shape prefill wait (two prefills):

| wait | 3 parts (1 task/core) | 6 parts (2 tasks/core) |
| ---- | --------------------: | ---------------------: |
| qkv 1152x896 | 4.09-4.23 | 5.41-5.54 |
| o 896x896 | 3.63-3.65 | 4.94-5.09 |
| gate/up 9728x896 | 28.45-28.55 | 27.24-27.90 |
| down 896x4096 | 19.00-19.25 | 19.02-20.26 |
| total | 60.2 | 61.4-63.3 |

So columns (+1.2 to +3.1 ms) and rows (+4.0 ms) both cost time when the task count doubles: the ~56 us
is **per task**, not per task height, and one task per core at m=128 is already the optimum. That also
kills the "single input-resident task per core over all K tiles" idea, which would need *fewer* tasks
than the legal maximum. Reverted.

**Wide-tile column parts: six is the optimum (swept).** With the `min(cores, parts)` chain path
working, the gate/up part count was swept above six. Eight is illegal (8 tasks do not divide by 3
cores: `Unbalanced Rockchip matrix task chains`), and the legal points are worse past six:

| parts | gate/up wait | prefill total |
| ----: | -----------: | ------------: |
| 6 | **27.19 ms** | **58.7 ms** |
| 9 | 29.76 | 61.7 |
| 12 | 28.24 | 60.3 |

The shipped rule stays at six, worth -1.14 ms of TTFT (118.82 -> 117.68).

**The merged down chain does not benefit from a column split (measured, reverted).** Giving each of
its three sources six column parts instead of three (18 tasks instead of 9, six per core) makes the
`down` wait **18.85 -> 25.23 ms** and the prefill total 58.0 -> 65.0: a deep k=4096 tile pays the
per-task fill twice and gets no CBUF-fit gain in return. The six-part rule therefore stays gated on
`n >= 4096` (gate/up only), where the tiles are wide enough for the fit to dominate.

**The `n >= 4096` gate is correct even with the fixed chain path (re-widened and measured).** The
earlier qkv/o losses were re-measured after the `min(cores, parts)` fix by widening the six-part rule
to every prefill shape:

| shape | 3 parts | 6 parts |
| ----- | ------: | ------: |
| qkv 1152x896 | 4.18 | **5.36** |
| o 896x896 | 3.60 | **4.98** |
| gate/up 9728x896 | 27.2 | 27.04 |
| prefill total | 58.0-58.7 | 61.2 |

Narrow tiles pay the ~54 us per-task fill without the wide tile's CBUF-fit gain, so the gate stays at
`n >= 4096` (gate/up only). No prefill shape in this model both benefits and is left out.

**The per-task fill does not depend on task height (measured directly).** The gate/up shape was run
with the same six column parts at m=128 and at m=64 (`FORCE_MROWS64`), reading the driver's
`rocket_task_ns`/`cnt` in both arms:

| gate/up, six parts | wait | tasks (3 runs) | mean task |
| ----------------- | ---: | ------------: | --------: |
| m=128 | 27.26 ms | 3843 | 197.2 us |
| m=64 | **30.57 ms** | **4275** | 188.4 us |

The +3.3 ms for +432 tasks (48 more per prefill per core) is ~69 us of fill per extra task, while the
task's own time barely moves. So the constant is per dispatch, independent of the activation height:
a taller-K / narrower-N layout would add tasks and lose, and the only lever is fewer tasks, which the
one-to-two-per-core geometry already minimises.

**The DATA_REUSE audit selects the case that already failed.** Dumping the baked registers of the
only chains that carry more than one task per core (gate/up at six parts; the head) shows they are
already maximally shareable: every task's register program carries the same lhs address
(`0x1070 = 0x1000000`), the same row count (`0x1084` high half) and the same K; only the weight and
output offsets differ, by construction in `_int8_matmul_body`. So "set bit 12 only where consecutive
tasks share lhs and rows" is exactly the condition the earlier gated arm applied - and it corrupted
the ids. There is no tighter legal subset to find: the qualifying plans are the ones that failed,
which means the bit's behaviour on this program is not the notes' simple "skip the refetch" model
(it rewrites `CNA_CBUF_CON0` per task, and reuse depends on the bank state the rewrite changes).

**Raising the scheduler credit limit cannot touch the fused path (code and trace).** The inline
submit calls `rocket_fast_arm` -> `rocket_job_hw_submit` straight from the ioctl; `credit_limit` is an
argument to the `drm_sched` instance the *legacy* submits use, and a trace of this driver contains
**zero** `drm_sched_job_run` events. The three lanes already run concurrently on three cores, and
consecutive fused submits are strictly dependent, so there is no queued job to overlap the fill with.
The 54-69 us fill is serialised *inside* a core's task chain by the hardware, which is the same wall
the PC task-chaining experiment (neutral) and the DATA_REUSE audit (corrupts) hit.

**The DATA_REUSE failure is not a bank-coupling artefact (register dump).** The hypothesis was that
the bit fails because the program rewrites `CNA_CBUF_CON0` per task, so a chain with the bank field
held constant would be safe. Dumping `0x1040` from every task of the six-part gate/up chain shows the
field is *already* constant - `0x0084` (eight weight banks, four data) on all six parts, because the
formula has no `n` term and only `k` and `m` enter it:

| part | n | CNA_CBUF_CON0 |
| ---: | -: | ------------: |
| 0-4 | 1632 | 0x0084 |
| 5 | 1568 | 0x0084 |

So "constant banks plus bit 12" is exactly the configuration the gated arm already used, and it
corrupted the ids. Neither gating nor bank constancy makes the bit legal on this program.

**The DATA_REUSE bit is legal on non-first chain tasks only (and worth ~0.2 tok/s).** A single-shape
diagnostic settled the mechanism: with bit 12 on *every* task of a 128x9728x896 call, **all 1,245,184
elements differ** - a first task has nothing resident, so the CNA skips its input load. Setting the
bit only on tasks that follow another on the same core makes that call **bitwise identical**
(0 differing elements), and the model keeps identical greedy ids. Shipped; TTFT 117.68 -> 117.64 ms,
decode 49.84 -> 50.06 tok/s. The gain is small because only gate/up (2 tasks per core) and the head
chain have a follow-on task to reuse for; single-task-per-core submits have none.

**Six parts is zero-sum once reuse is legal (re-measured).** With the non-first DATA_REUSE rule
shipped, the earlier qkv/o losses disappear - qkv 4.16 -> 4.31, o 3.78 -> 3.78, gate/up 25.51 ->
25.73, down 18.48 -> 19.07, total 56.5 -> 57.3 ms - so six parts for every shape is neutral-to-worse
and the gate stays at `n >= 4096`. The result is the clean statement of why the fill cannot be
amortised by splitting: a split *adds* one task (one fill) per core and legal reuse *saves* one fill
per core, so the two cancel exactly. The fill is conserved under splitting, not hidden.

**The head chain gains nothing from reuse (measured).** The head is built through
`int8_task_plan_multi` (seven column-tile sources), which until now carried no reuse bit at all - so
the reviewer's suspicion was right that it was not receiving it. Setting bit 12 on its follow-on
tasks (the correct per-core rule: reuse iff the previous task on that core reads the same activation)
moves the head from 4.53 to 4.71 ms of prefill wait, i.e. nothing: the head is bandwidth-bound at the
29.5 GB/s stream ceiling and its "input" is a single 1 KB row, so skipping its refetch saves no time.
Reverted; the reuse that pays is the gate/up pair (25.5 vs 27.2 ms).

**Per-shape fill attribution (computed from the measured waits and each plan's geometry).**

| shape | us/task | TMAC/s | fill/task | fill share | fill total |
| ----- | ------: | -----: | --------: | ---------: | ---------: |
| qkv 1152x896 | 175.0 | 0.25 | 60 us | 34% | 1.44 ms |
| o 896x896 | 154.2 | 0.22 | 60 us | 39% | 1.44 ms |
| gate/up 9728x896 | 531.2 | 0.35 | 60 us | 11% | 2.88 ms |
| down 896x4096 | 256.9 | 0.31 | 60 us | 23% | 4.32 ms |
| head 151936x896 | 657.1 | 0.01 | 60 us | 9% | 0.42 ms |
| total | | | | | 10.5 ms of 56.5 |

The largest *share* is the narrow pair (o 39%, qkv 34%) but they are only 1.4 ms each because there
is one task per layer; the largest *absolute* is `down` at 4.3 ms, whose three tasks per core (two
64-row halves because m<=64 above k=2048, plus the k=768 tile) each read a different input, so reuse
cannot apply. Making it reuse-legal by splitting columns is the +6.4 -> -0.27 ms zero-sum case already
measured. A driver-side (m,n,k) tag on the fast submit would sharpen these numbers but cannot change
the ranking: the fill is spread over every shape, with no single recoverable block.

**1 GHz is neutral with the current configuration (measured).** The full 3+3 at 1 GHz with the
K-tile merge, six-part wide gate/up and legal DATA_REUSE: TTFT 118.05/117.64/117.45 (median 117.64)
against 117.64 at 600 MHz, decode 49.93 vs 50.06, greedy ids identical. The run was clean (no silent
slowdown), so the clock applied - and it moves TTFT by 0.00 ms while costing 0.13 tok/s of decode.
The optimizations added since the last 1 GHz test removed the clock-sensitive dispatch component, so
a prefill-only clock split would trade decode for nothing. 600 MHz stays.

**The down's internal split needs the driver tag, and cannot change the outcome.** Since the K-tile
merge the down's two tiles live in ONE submit keyed (128, 896, 4096), so the per-shape counter already
covers both and `K_TILE_SKIP_SECOND` can no longer ablate them (measured: 18.90-18.99 ms either way).
A driver-side (m,n,k) tag would refine which of its three tasks per core owns the ~4.3 ms, but the
decision is already determined: the two 64-row halves are forced by the `m <= 64 above k=2048` wall,
the three tasks read different activations so reuse is illegal by construction, and the only
reuse-legal layout - the column split - is measured zero-sum (-0.27 ms). "Fewer tasks" is blocked by
that wall and "share an activation" is blocked by the conservation law; a tag cannot unblock either.

**Driver-side bucket timing: the down is its two k=4096 halves, and WEIGHT_REUSE is illegal too.**
Bucketing every task by (tasks-per-core, index in that core's chain) gives the per-shape split
(one 128-token prefill, three runs):

| bucket | tasks | mean | total |
| ------ | ----: | ---: | ----: |
| qkv/o | 1688 | 123.7 us | 208.7 ms |
| gate/up first task | 640 | 239.1 us | 153.0 ms |
| gate/up follow-on (input reuse) | 647 | **160.5 us** | 103.8 ms |
| down half 0 (k=4096) | 206 | 303.9 us | 62.6 ms |
| down half 1 (k=4096) | 207 | 310.1 us | 64.2 ms |
| down k=768 | 207 | 130.4 us | 27.0 ms |

The input-reuse bit saves **78.6 us per follow-on task** (239.1 -> 160.5), which is the fill measured
directly. The down is dominated by its two k=4096 row halves (14.6 of 18.9 ms); the k=768 tile is
only 3.1 ms. Those halves read different rows but the SAME weight tile, so WEIGHT_REUSE (bit 13) is
the right operand for them: it takes the down from 18.48 to **16.11 ms** (-2.37 ms) and the prefill to
54.4 ms - but the generated ids are wrong, exactly as the input bit was before the first-task fix.
So the fast-down configuration exists in this chain but is not yet legal; both bits need their own
first-task/exact-operand rule, and the input bit's rule (non-first, same activation) does not transfer.

**WEIGHT_REUSE (bit 13) bisect: every placement corrupts.** The placement of bit 13 on the down's
two same-weight row halves was swept on the model with the ids gate (two prefills per arm):

| WREUSE_MODE | prefill | down | ids |
| ----------- | ------: | ---: | --- |
| 0 none (control) | 57.0-57.2 | 18.97-19.25 | ok |
| 1 follow-on only | 55.0-55.4 | 16.39-16.50 | wrong |
| 2 leader only | 54.3-54.6 | 16.21-15.94 | wrong |
| 3 both | **51.7-52.0** | **13.52-13.53** | wrong |

All three placements are faster - "both" is worth 5.5 ms on the down and 5.3 ms of prefill - and all
three change the result, including the leader-only arm where the declaring task reuses nothing. That
rules out a placement rule of the bit-12 kind (whose fix was "never on the first task"): bit 13 does
not mean "keep the weight tile resident" for this register program. Reverted.

**Bit 13 characterised element-wise: the declaring task gets wrong weights.** On a single
128x896x4864 merged call, diffed against the no-bit arm:

| WREUSE_MODE | wrong rows | share | max abs diff |
| ----------- | ---------- | ----: | -----------: |
| 1 follow-on (bit on h1) | 64-127 (exactly h1) | 44.6% | 9.67 |
| 2 leader (bit on h0) | 0-63 (exactly h0) | 50.0% | 16.9 |
| 3 both | all 128 | 100% | 19.6 |

The corruption is always **the task that carries the bit**, over all of its rows - not a stale tile or
a scale-row shift. So bit 13 means "my weight tile is already resident, do not load it", and it is
honoured unconditionally: in the down's chain h0 does load the tile, yet h1 with the bit still gets
garbage, i.e. the weight tile is **not retained across tasks**. That is consistent with the bank field
being shared between weight and data banks: each task's data-bank use evicts the weights. The 5.3 ms
"win" was therefore the skipped load itself, not a real reuse. Bit 13 is unusable on this program;
reverted.

**The six-part down split is neutral in time and wrong in ids (full 3+3).** The configuration only
measured per-shape before was run end to end with legal input reuse: TTFT 118.08/117.59/117.27 (median
117.59) against 117.43 for the shipped build - no gain - and the generated ids differ, so the reuse
rule does not hold across the down's row-half/K-tile sources even when restricted to a source's own
column pairs. Reverted; the shipped build is unchanged.

**Bit 13 under a batched PC kick: identical failure.** Re-testing weight reuse inside ONE
`TASK_NUMBER = task_count` kick (no intervening completion IRQ, module `rocket-parallel-r8.ko` with the
shim's batched flag) reproduces the IRQ-rearmed result exactly: mode 1 gives rows 64-127 wrong, 44.6%,
max abs diff 9.668. So the weight tile is not retained across tasks under either dispatch mechanism,
and the 5.3 ms that bit 13 would buy is unreachable. Reverted.

**Element-wise diff of the six-part down split: 98.4% of the output differs.** On the single
128x896x4864 merged call, the six-part chain against the shipped chain gives

    112,896 / 114,688 elements differ (98.4%), all 128 rows, all 896 columns, max abs diff 10.56

That is not a localized rows/columns pattern, so it is not a reuse-rule misfire that a restriction can
repair: the six-part task order no longer matches the order the dequantise walks its parts in, i.e. the
split needs its own chain+dequantise implementation. Its timing is neutral regardless (full 3+3:
117.59 vs 117.43 median), so there is no gain behind that work. Reverted.

**Batching with the legal input bit: no change (measured).** With the batched PC kick
(`TASK_NUMBER = task_count`, module `rocket-parallel-r8.ko`) and the shipped six-part gate/up plus
legal DATA_REUSE: gate/up 25.47 ms, down 18.87, prefill total 56.7 against 25.51 / 18.48 / 56.5
non-batched, first tokens identical. Removing the inter-task completion IRQ entirely changes nothing,
so the 78.6 us/task the reuse recovers is the CBUF load itself, not the dispatch around it. Reverted.

**Mesa supplies the missing bit-13 precondition: the WHOLE weight tile must be resident.** Fetching
the cited `rkt_task.c` (absent locally) settles it. Mesa's CBUF is `CBUF_BANKS = 12`, `CBUF_BANK_SIZE =
32768`, i.e. 384 KiB, and `rkt_split_tasks` enables `reuse_weights_cbuf` only when
`weights_banks_required + 1 < CBUF_BANKS`; otherwise it explicitly sets it false. The requirement is
the entire weight tile: `ceil(weight_bytes / 32768) + 1` banks. For our down part (298 x 4096 = 1.19
MiB) that is 39 banks against a 12-bank buffer, so Mesa would set `reuse_weights_cbuf = false` and
never emit bit 13 for this task at all. When it does apply, it submits every task of the operation to
one core in one job and sets the bit for `task_num > 0` (`rkt_regcmd.c`), which is exactly the
placement that was swept. The bit therefore asserts "the whole tile is resident"; at 1.19 MiB it
cannot be, the CNA honours the assertion anyway, and the 5.3 ms was the skipped load. This also
matches the reference note's own `+1%` (noise) for `nMt=2` on a tile small enough to fit. Same wall
forbids m=128 at k=4096: the 128 x 4096 input is 512 KiB against 384 KiB of CBUF, which is why the
down is two 64-row tasks.

**m=128 above k=2048 is refused by the bank partition, not by the recipe alone (measured).**
With the validator relaxed and the down built as one m=128, k=4096 task, the arm with the m=64
partition (`0x48`, 4 weight / 8 data) runs but rows 0-63 are exact while rows 64-127 are wrong
(57,344 of 114,688 elements, 50.00%). The formula's own partition at this geometry is `0x1b`
(1 weight / 11 data), and that arm times out on all three cores ("NPU fast job timed out"; the
cores refuse new jobs until reload). So the second 64-row group needs the 11 data banks, and the
only 12-bank split at m=128, k=4096 is the 1/11 one the core refuses. The 2x64 row split is
therefore a hardware wall, and the down's ~105 MB of weights is streamed twice per prefill.
Reverted.

**The vendor PC task-array chain: located, not reproducible without librknnrt (measured).**
The vendor driver commits a PC job with a 40-byte `struct rknpu_task` array, writes
`PC_DMA_BASE_ADDR`, and `TASK_NUMBER = task_number`; only the last task's interrupt mask is armed
(`rknpu_job.c: rknpu_job_subcore_commit_pc`). Our fast path instead writes one regcmd and takes an
IRQ per task. A chain implementation was built in the experimental module: descriptors filled from
the job's tasks, one coherent page mapped into the file's IOMMU domain at a `drm_mm` IOVA,
`TASK_CON = 0x7003`, last-task interrupt. Every arm tried (`enable_mask` 0, 1, 7; int_mask
last-only and all) times out on all three cores, with `NPU fast job timed out` and
`rk_iommu ... Disable paging request timed out`, and the cores then refuse new jobs until reload.
The descriptor's flags/enable_mask/regcfg_amount units are written by librknnrt, which is not in
the read-only archive, so the chain cannot be completed from this checkout. Reverted to `r7`.

**Post-reboot confirmation (run42) and the chain-fault aftermath.** The PC task-array test wedged the
driver, so a reboot was required. After it, `/tmp` was restored from `~/opencode-backup` (clang-18
and the driver build tree), `rocket-parallel-r7.ko` re-inserted at 600 MHz, all three cores probed,
CPUs 4-7 set to `performance`, IRQs 85/86/87 pinned to CPUs 5/6/7, and `smoke_matmul` printed
`max_abs_err=0.0000 rel=0.00000`. One 3+3 starting at 56.4 C then measured:

| qwen2-05b, 3+3 | TTFT ms | decode tok/s | prefill replay ms |
| -------------- | ------: | -----------: | ----------------: |
| run42 trial 1 | 118.21 | 38.59 | 117.78 |
| run42 trial 2 | 117.25 | 49.96 | 116.86 |
| run42 trial 3 | 140.21 | 46.79 | 139.78 |
| run42 median | 118.21 | 46.79 | 117.78 |
| `final3` | 113.37 | 49.2111 | - |

Greedy ids are identical in all three trials and `problems=[]`, so the shipped code is unchanged.
The run was warm (56.4 -> 58.2 C, the third trial starting at 58.2) and has two clear outliers:
trial 1 decode 38.59 tok/s with a normal 117.78 ms prefill, and trial 3 a 139.78 ms prefill
replay with 140.21 ms TTFT. Neither is a code path change; both are logged here rather than
averaged away. The valid cool-state confirmations remain run31 (117.64/118.58/116.58, decode
50.06/50.07/50.10) and run36 (117.45/117.41, decode 49.92/49.94).

**Chain-fault aftermath (for the crash analysis).** After the PC task-array timeout, the three
cores refused new jobs. `rmmod rocket` then segfaulted and `insmod` returned `Device or resource
busy`. Manual unbind/bind of the platform devices produced
`drm_sched_init: scheduler already initialized!` (`probe with driver rocket failed with error -22`)
on fdab and `Unbalanced pm_runtime_enable!` on fdad, leaving the driver unremovable. A reboot
recovered all three cores (probe log: core 0/1/2 at 600 MHz, smoke test 0.0000). The submit that
triggered it is the PC task-array chain described above; the descriptor fields librknnrt writes
are still the open question.

**1 GHz cool run (run43): the steady-state trial reaches 114.91 ms.** With `rocket-parallel-r7.ko` at
1 GHz (all three cores read back 1000000000 Hz) and `--cool-to 55`, one 3+3 measured:

| qwen2-05b, 3+3 at 1 GHz | TTFT ms | decode tok/s | start temp |
| ----------------------- | ------: | -----------: | ---------: |
| trial 1 | 149.46 | 46.78 | 47.2 C |
| trial 2 | 140.07 | 47.22 | 52.7 C |
| trial 3 | **114.91** | **49.74** | 55.5 C |
| `final3` | 113.37 | 49.2111 | - |

Greedy ids are identical in all three trials and `problems=[]`. Trials 1-2 are 1 GHz settling
transients (the clock/OPP ramp), not the steady state: the third trial is 2.7 ms better than the
600 MHz best (117.64) and only **1.54 ms above final3**, with decode 0.53 tok/s above it. The
device wait at 1 GHz is ~51.6 vs 56.5 at 600 MHz, so the remaining gap is host/steady-state, not
the MAC clock. A longer 1 GHz stabilization is the remaining measurement to run on this tree; the
vendor-driver port below is the alternative path.

**Vendor-driver port attempted and reverted (the board crashed).** The `rkllm` branch's
`ops_rockchip.py` talks to the vendor `rknpu` driver (`/dev/dri/card1`,
`DRM_IOCTL_RKNPU_SUBMIT`), not the mainline `rocket` accel device. The archive's vendor driver
needs BSP-only `soc/rockchip/rockchip_iommu.h` and does not build on 6.18. GitHub's
`antonioacg/rknpu-rk3588` (vendor rknpu 0.9.8, DKMS, tested on Armbian 6.18.22 / Orange Pi 5 Pro)
is a mainline port; its module built here (`rknpu.ko`), its offline boot-DTB overlay was applied,
and the mainline `rocket` was blacklisted. The board then crashed and rebooted twice during the
bring-up. The pristine DTB was restored from
`/boot/dtb/rockchip/rk3588s-orangepi-5.dtb.mainline-bak`, the blacklist removed, and the stock
mainline `rocket` is loaded again (`/dev/accel/accel0`). The vendor module is not installed, not
auto-loaded, and the port is abandoned on this board without a serial-recovery setup. No further
NPU submits are run at the user's instruction.

**Security note on the vendor-driver port.** `antonioacg/rknpu-rk3588` is GPL-2.0 third-party
code (the vendor `rknpu` 0.9.8 driver via `w568w/rknpu-module`); its own README tracks a
pre-upstream security/memory audit as issue #2, so it is **not audited**. The module was built
here but never loaded or installed; the boot-DTB overlay was applied as root and is the crash
point. A kernel module runs with full kernel privilege: do not treat this port as safe. No
obvious malicious behavior was seen in the scripts read (`apply-overlay.sh` backs up and merges
the DTB; `build-module.sh` copies/patches/builds; `install-dkms.sh` was not run), but that is not
a security guarantee. The in-tree mainline `rocket` is the reviewed path and is what this board
runs. Any retry needs a serial console, a full source review, and a backup boot. Static
review: [vendor-rknpu-audit.md](vendor-rknpu-audit.md).

**12-row Q8_0 checkpoint set.** The reference gate's twelve Q8_0 models are being fetched in the
background to `~/models` by `extra/rockchip/download_models.py`; this board has 9.3 GiB free
against roughly 25 GiB of Q8_0 files, so the script is size-aware, downloads smallest-first, and
skips what does not fit. See [models.md](models.md). No NPU submit is involved.

**Controlled 1 GHz re-test (run44): the 114.91 did not survive the cool-to protocol.** Six warm-ups,
three measured trials, cool-to 55, `rocket-parallel-r7.ko` at 1 GHz (all three cores read back
1000000000 Hz):

| run44, 1 GHz | TTFT ms | decode tok/s | start temp |
| ---------- | ------: | -----------: | ---------: |
| trial 1 | 152.05 | 47.52 | 49.9 C |
| trial 2 | 149.43 | 47.14 | 48.1 C |
| trial 3 | 140.96 | 34.77 | 53.6 C |
| median | 149.43 | 47.14 | - |

Ids are identical and `problems=[]`. The first measured trial started at 49.9 C, so the slowdown is
not thermal. The log shows the fast state is real but does not survive the cooling gap: back-to-back
warm-ups 5 and 6 are **115.74 and 116.48 ms**, and run43's third trial is **114.91 ms**, while every
trial that follows a cool-to idle is 140-152 ms. The driver parks the shared NPU clock at 200 MHz
on the last core's runtime-suspend (`rocket_autosuspend_ms` defaults to 1000), and a cool-to 55 gap
is long enough to suspend; the next prefill pays the resume/ramp. That is a clock-hold/PM problem,
not a proven 1 GHz silicon wall. **The 1 GHz parameter path is not a valid row until the clock is
held and measured in-run.** The stable row remains 600 MHz run31 at **117.64 ms / ~50 tok/s**; vs
final3 113.37 the net gap is 4.27 ms, which the cmac25 decomposition puts at device +6.4 ms offset
by host -1.7 ms and outside -0.4 ms. The host is not the gap (it is already ~1.7 ms better than
`final3`'s); the remaining safe lever is device fill/tiling at 600 MHz, starting with gate/up, which
is 4.2 of the 6.4 ms. The vendor driver remains unsafe/unaudited and crashed this board.

**Clock caveat: the "1 GHz" runs were requests, not verified clocks.** run43/run44 set
`rocket_npu_clk_hz=1000000000`; the mainline reports record `npu_cur_hz`, `npu_governor` and
`npu_clock_drift_hz` as `None` (the mainline kernel has no NPU devfreq node), and the only
readback is at probe. A 1 GHz request that did not produce 1 GHz-class prefill is not evidence
that the silicon cannot do 1 GHz: the vendor cmac24/cmac25 rows record 1 GHz + `rknpu_ondemand`
at start/end and measure device 50.1 ms on the same register program. Measure the core clock
during a job before drawing a clock conclusion. The controlled test is to keep the three NPU
devices runtime-resumed (`power/control=on`) across the cool-to gap, or otherwise hold the
clock/voltage vote, then re-run the same protocol; that separates the resume penalty from the
true 1 GHz row. Sample the actual SCMI clock during the run with:

```bash
sudo sh -c 'while :; do grep scmi_clk_npu /sys/kernel/debug/clk/clk_summary; sleep 0.1; done' \
  > /tmp/npu_clk.log &
```

At idle on 2026-12-08 it read `scmi_clk_npu ... 200000000` while the module parameter said
600 MHz: the parameter is the resume target, not the running rate.

**Parity was reached on the cmac25 vendor stack (reported 2026-12-08).** A separate source tree
(HEAD `81a9ded0f`, not this checkout and not on `origin`) measured qwen2-0.5B at 1 GHz / 120
prefill submits / 450 tasks at **TTFT 113.30 ms, decode 49.33 tok/s**, identical ids and
`problems=[]`: 0.07 ms under `final3` and 0.12 tok/s above it, with the 12-row gate 12/12. The
summed decomposition is device 50.1 + host 62.77 + outside 0.43 = 113.30. Against the mainline
600 MHz row (56.5 + 61.1 + 0.04 = 117.64) the deficit is device **+6.4 ms**, offset by host
**-1.7 ms** and outside **-0.4 ms**. The per-shape probe puts two thirds of the device gap in
gate/up (21.29 vs 25.5 ms), one fifth in down (17.17 vs 18.5 ms), and 0.9 ms in qkv/o/head; the
mainline host is already better than `final3`'s. Prefill is fill/tiling-bound, not clock-bound
(400 MHz is worth 6.4 ms, 1.13x), so the mainline row at the stable 600 MHz configuration is
still 117.64 ms unless the per-call fill/tiling matches the vendor's. Record with provenance:
[results/parity-2026-12-08-cmac25.md](results/parity-2026-12-08-cmac25.md).

**What the remaining TTFT is.** An IRQ-gap trace across a whole run gives, per
core, p50 70 us and p99 1.24 ms between NPU completions, i.e. the prefill host
work is spread over the submits, not stacked in one kernel. The warm-prefill
split is NPU wait 60.5 ms against 6.5 quantise + 12.6 dequantise + 1.1 submit +
~40 ms of CPU kernels, so the gap to 113.37 is a few percent of both halves, not
one dispatch cost. Levers measured and excluded: NPU clock (above), DDR (already
2112), PC task chaining, task count, CBUF banks, cache-sync size (4.4 ms of the
whole prefill), and dequantise vector width (documented 0.9998x, latency-bound).

### Crash record (2026-12-07)

- The board rebooted during the follow-up probes. After reboot:
  `simple_add.py` prints `SUBMIT ret=0` and `ADD ... PASS`; uptime was 2 min.
- No crash log survived: `dmesg` returns **0 lines** for this user (restricted),
  `/sys/fs/pstore` is empty, and there is no previous-boot journal.
- Last recorded commands (opencode session DB, local time):
  - `01:07:23` `ab_int8.py`: ~200 raw INT8 jobs built outside the real plan,
    each ~516 ms (the 500 ms DRM scheduler timeout) -> ~3.5 min of repeated
    timeouts/resets. Prime suspect.
  - `01:12:28` `probe_hist.py`: qwen2 quick model run (valid jobs).
  - `01:13:27` synthetic `NPULinear` 896x896 test (valid jobs).
  - `01:14:33` read-only `grep` of the fused source. Reboot ~01:16, so no NPU
    command was running at the instant of the crash.
  - The shim draft (`extra/rockchip/rocket_shim.c`, all-NUL after the crash)
    was never executed; its tool call was not persisted.
- `PC_OPERATION_ENABLE=0x1d` had also been probed earlier; those ad-hoc probes
  are suspended.
- `/tmp` (userspace clang, GGUF checkpoints, probe binaries) was wiped by the
  reboot. The four model reports under `docs/rknpu/results/` survived.
- Next work happens at the desk: build the driver patch and port the fused
  submit, not by submitting ad-hoc jobs to the running NPU.

### Kernel fix (prepared, needs root)

This is a **backport of the upstream RFC v4 series by Midgy BALON**:

- `[RFC PATCH v4 4/9] accel: rocket: Reset the NPU before detaching the IOMMU on timeout`
- `[RFC PATCH v4 5/9] accel: rocket: Keep the IOMMU domain attached across jobs`

Links: <https://lists.freedesktop.org/archives/dri-devel/2026-June/573829.html>,
<https://lists.infradead.org/pipermail/linux-rockchip/2026-June/072162.html>.
The series was posted for RK3568 support and **is not merged** in v6.18 or
current master (master still attaches per job), so this is a local backport to
the v6.18 tree: `core->attached_domain` holds the `rocket_iommu_domain` with a
kref, the IRQ handler no longer detaches, reset quiesces the NPU first and then
drops the domain, and `rocket_core_fini` stops the scheduler before teardown.

Apply against the matching Armbian `6.18.24-current-rockchip64` source tree:

```bash
cd ~/linux-6.18.24
patch -p1 < <this-repo>/docs/rknpu/patches/0001-rocket-cache-iommu-attach.patch
make olddefconfig
make -j4 M=drivers/accel/rocket modules
sudo rmmod rocket
sudo insmod drivers/accel/rocket/rocket.ko
```

Loading the module needs root (this account has no passwordless sudo), and the
module must be built from the same source/config to keep the vermagic
`6.18.24-current-rockchip64 SMP preempt mod_unload aarch64`. The patch is
single-context oriented: it keeps one domain attached per core and switches on
demand, which matches the single-owner NPU lock this harness uses.

Levers, in order of expected gain: (1) the NPU clock (081, see below), (2) the
persistent-IOMMU patch for the submit wait, (3) batched submit, (4) batch
independent matmuls into one job. The fused C submit port is done.

### Clock fix (Greg's 081, backportable to 6.18)

The NPU compute clock boots at 200 MHz and mainline `rocket` never raises it
(no NPU devfreq; the DT pins `assigned-clock-rates = <200000000>`). Setting it
from userspace or the DT on an unpowered domain wedges SCMI, so the only safe
place is inside `rocket_device_runtime_resume()`.

Greg Ordinary's series has the ready patch:
`081-rocket-drv-npu-clk.patch` (plus `082` for voltage, a no-op at <=600 MHz,
and `089` for holding clocks by name). A dry run shows **081 and 089 apply to
the v6.18 sources with small offsets**; `095` needs adaptation for 6.18.

Build and load (idle before `rmmod`; never pin `power/control`):

```bash
cd ~/linux-6.18.24
for p in 081-rocket-drv-npu-clk 082-rocket-drv-npu-volt 089-rocket-drv-clocks-by-name; do
  patch -p1 < <patches>/rocket/$p.patch
done
make olddefconfig
make -j4 M=drivers/accel/rocket modules
sudo rmmod rocket
sudo insmod drivers/accel/rocket/rocket.ko rocket_npu_clk_hz=600000000
```

600 MHz is the validated operating point (~1.43x); the driver parks back to
200 MHz on runtime-suspend, so the pin is safe. Raising beyond 600 MHz needs the
voltage patch and is not worth it on this board (measured 1 GHz: 17.16 vs 16.95 tok/s).

#### Clock-prep script on mainline

`~/prepare_clocks_rk3588.sh` (backup `.bak`) was made mainline-aware:

- CPU cpuidle disable + `performance` governor, and the GPU `fb000000.gpu`
  devfreq pin, still apply.
- The NPU has no `fdab0000.npu` devfreq node. The script reports and validates
  the `rocket_npu_clk_hz` module parameter (must be >= 600 MHz) instead of
  writing a devfreq node.
- The DDR `dmc` devfreq node is absent; that step is skipped rather than failed.

`--check` on this host: NPU param `1000000000` (1 GHz module loaded), DDR
skipped, GPU 300 MHz / 1 GHz, CPUs on `ondemand` until the script runs as root.
Usage: `sudo ~/prepare_clocks_rk3588.sh` (or `--check` / `--status`, read-only).
The NPU clock itself is still controlled only by `insmod ... rocket_npu_clk_hz=...`.

With 081+089 and the IOMMU patch, the remaining qwen2 gap is split between the
clock (now fixed), the per-submit wait, and the ~1.5 ms host per-call cost. The
fused submit port is already in; batched submit (`086`) is the next kernel
lever but needs its uAPI and a userspace flag.

#### Built module (2026-12-07)

Patched `rocket.ko` is preserved outside `/tmp`:

- source tree: `~/linux-6.18.24` (vanilla v6.18.24 + patches, built)
- module: `/home/orangepi/rocket-6.18.24/rocket.ko` (also in the tree at `drivers/accel/rocket/rocket.ko`)
- sha256: `c77f7cc7c5ab7b793996f2b3f9a8405884d1dd21cb0f8fab4862f858bb3267d6` (rebuilt in `~/linux-6.18.24`)
- vermagic: `6.18.24-current-rockchip64 SMP preempt mod_unload aarch64`
- param: `rocket_npu_clk_hz` (e.g. `600000000`; `0` = stock 200 MHz)
- experimental 1 GHz build (adds 082 voltage): `/home/orangepi/rocket-6.18.24/rocket-1ghz.ko`,
  sha256 `a7182126252cce0bf30c07f1543ec6b6491ae20edb15b640a6b87db2474f08c6`

**Recommendation:** keep the 600 MHz module (`rocket.ko`) as the default. 600 is the
validated safe point; 1 GHz needs 0.85 V from the voltage patch, with V/f risk.

Measured 1 GHz A/B on qwen2-05b (same 3+3 protocol):

| clock | TTFT | decode |
| ----- | ---: | -----: |
| 600 MHz | 201.65 ms | 16.9519 tok/s |
| 1 GHz (082 voltage) | 191.67 ms | 17.1601 tok/s |

That is ~5% TTFT and ~1.2% decode — the path is dispatch-bound, as the
`~/rockchip-npu-notes/perf/clock.md` measurements predicted (900 MHz gave zero over
600). The 1 GHz build is not worth its V/f risk; reload `rocket.ko` with
`rocket_npu_clk_hz=600000000`.

Built from vanilla stable `v6.18.24` + `/boot/config-6.18.24-current-rockchip64`
with `CONFIG_LOCALVERSION="-current-rockchip64"`, then 081 (clock), 089
(clocks-by-name) and the 6.18 IOMMU backport. `KBUILD_MODPOST_WARN=1` was
needed because no full-kernel `Module.symvers` exists; with `CONFIG_MODVERSIONS`
and module signing both off, the symbols resolve at load time.

Load (root, idle first; never pin `power/control`):

```bash
sudo rmmod rocket
sudo insmod /home/orangepi/rocket-6.18.24/rocket.ko rocket_npu_clk_hz=600000000
lsmod | grep rocket
```

Expected: NPU compute clock 600 MHz under load (parks at 200 MHz idle), plus the
IOMMU keep-attach. Then rerun the local qwen2 row and compare against the fused
5.399 tok/s. If the module refuses to load (e.g. the board's Armbian build has
different driver internals), rebuild from the Armbian source tree instead; the
vermagic is already correct, and there are no symbol CRCs.

## Driver differences (from `~/rk3588/README.md`)

| Aspect        | rknpu (vendor)                          | rocket (upstream 6.18)                    |
| ------------- | --------------------------------------- | ----------------------------------------- |
| IOCTL prefix  | `DRM_IOCTL_RKNPU_*`                     | `DRM_IOCTL_ROCKET_*`                      |
| Memory alloc  | `MEM_CREATE` -> DMA addr + GEM handle   | `CREATE_BO` -> GEM handle + mmap offset   |
| Submit model  | packed task buffer, user builds address | job arrays, structured job descriptors    |
| Cache sync    | `MEM_SYNC`                              | `PREP_BO` / `FINI_BO`                     |
| Fence         | `fence_fd = -1` (none)                  | `dma_fence` + `sync_file` (ignored here)  |
| Multi-core    | core mask + `subcore_task`              | `drm_sched` per-core entities             |
| Timeout       | userspace retry loop (best effort)      | DRM scheduler, hard 500 ms, reset         |
| Build mode    | builtin in the vendor kernel            | module, can `rmmod` after a hang          |

Register-level programming (NC1HWC2, weight packing, CNA/CORE/DPU setup) is
identical across both drivers.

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

The gate command is:

```bash
CK=<downloads-root> T_START=60 COOL_TO=66 MIN_FREE_MB=9216 PREFIX=final \
  extra/rockchip/pinned_12_regress.sh
```

## Post-reboot state and re-provisioning

The 2026-12-07 reboot wiped `/tmp`, so the userspace clang tree, the GGUF
checkpoints and the probe binaries are gone. The four model reports under
`docs/rknpu/results/rocket-*` survived. Disk is 12 GB free of 29 GB — enough
for a local row or two, not the full ~25 GB set.

Re-provision without root:

```bash
# userspace clang-18
mkdir -p /tmp/opencode/clang && cd /tmp/opencode/clang
apt-get download clang-18 libclang-cpp18 libllvm18 libclang-common-18-dev \
  libclang1-18 llvm-18-linker-tools
for d in *.deb; do dpkg-deb -x "$d" root; done
ln -sf clang-18 root/usr/bin/clang
export PATH=/tmp/opencode/clang/root/usr/bin:$PATH
export LD_LIBRARY_PATH=/tmp/opencode/clang/root/usr/lib/aarch64-linux-gnu

# the local qwen2 row (507 MiB, sha256 834f4115ad5a836c9f17716b1577290fda96de3deb881ba45a4d5476fd202e96)
# Keep it out of /tmp: a reboot wipes tmpfs and both this checkpoint and the clang tree with it.
mkdir -p ~/models/qwen2-05b
curl -L --fail -o ~/models/qwen2-05b/qwen2-0_5b-instruct-q8_0.gguf \
  https://huggingface.co/Qwen/Qwen2-0.5B-Instruct-GGUF/resolve/main/qwen2-0_5b-instruct-q8_0.gguf
# The debs must be extracted and `clang` symlinked, and clang needs the matching LD_LIBRARY_PATH.
mkdir -p /tmp/opencode/clang/root && cd /tmp && apt-get download clang-18 libclang-cpp18 libllvm18 \
  libclang-common-18-dev libclang1-18 llvm-18-linker-tools
for d in /tmp/*.deb; do dpkg-deb -x "$d" /tmp/opencode/clang/root; done
ln -sf clang-18 /tmp/opencode/clang/root/usr/bin/clang
ln -sf clang++-18 /tmp/opencode/clang/root/usr/bin/clang++
```

Then `simple_add.py` and `smoke_matmul.py` must pass before any timed run. The
remaining 8 checkpoints still need more disk and are out of scope for the
local-first work.

## Plan to run the 12 models on the rocket driver

Current state: the GEMM transport works (smoke + synthetic linear shapes) and
Phase 1/2 are implemented; the gate now reaches the missing checkpoints. The
plan below is ordered by dependency.

### Implementation status

| Item | State | Evidence |
| ---- | ----- | -------- |
| Per-domain rocket fd (one 4 GiB IOMMU domain each) | done | `ROCKCHIP` and `ROCKCHIP:1` matmuls both `rel=0.00000`; counters aggregate `0 -> 1 -> 3` |
| Aperture guard (4 GiB minus 64 MiB reserve) | done | forced budget of 8 KiB makes a 16 KiB alloc raise `MemoryError` |
| Timeout/error mapping (500 ms scheduler, `PREP_BO`) | done | `TimeoutError` with geometry; domain poisoned |
| Shared counters across domains | done | `Device["ROCKCHIP"].submit_count` includes domain 1 |
| Rocket-aware preflight | done | `preflight_rk3588.sh` prints `GO` on `/dev/accel/accel0` |
| Rocket-aware 12-row gate | done | `pinned_12_regress.sh` passes clocks/preflight, stops at `MISSING CHECKPOINT` |
| Model rows on rocket (4/12) | done | qwen2-05b, qwen3-06b, qwen35-08b, tinyllama; full 3+3, `problems=[]` |
| 10x gap isolated | done | host-side per-Linear work; raw path 5.96 ms vs fused 2.58 ms |
| Fused submit ported to rocket | done | `rocket_shim.c` + callbacks; qwen2 699.69 -> 544.10 ms, 4.36 -> 5.40 tok/s |
| Driver/fused fix | pending | needs root for the module; fused submit port at the desk |
| Models, storage, CPU compiler | re-provision | `/tmp` wiped by the reboot; clang-18 debs + qwen2 GGUF restore from the commands above; other rows need disk |

### Phase 0 — host prerequisites

1. **Storage.** The 12 Q8_0 GGUFs are ~25 GB in total (qwen35-4b alone is
   ~4.3 GB), and packed fp16 NPU weights are ~2 bytes/parameter, so the 4B row
   stages ~9.8 GiB. The eMMC has 12 GB free after the cleanup; local rows fit,
   the full set needs a USB/NVMe disk via `CK`.
2. **CPU compiler + venv.** `bench_llm.py` runs the host graph with
   `DEV=CPU`; that needs clang/LLVM. The userspace clang-18 debs above restore
   it without root. `~/rk3588/.venv` is broken.
3. **Health.** `python3 ~/rk3588/examples/kernel_6_18/simple_add.py` and
   `python3 extra/rockchip/smoke_matmul.py` must pass before timing.

### Phase 1 — backend changes (rocket semantics)

1. **One rocket fd per domain.** Each DRM file gets its own rocket IOMMU
   domain, and the rk3588 IOMMU geometry is `aperture_end = DMA_BIT_MASK(32)`
   (4 GiB, `drivers/iommu/rockchip-iommu.c`). The vendor backend spreads packed
   weights over `ROCKCHIP:0..15` domains; the current port shares one fd, so all
   weights would share one 4 GiB window and the 4B row cannot fit. Change
   `_hardware()` to be cached per `domain:int`, open a separate
   `/dev/accel/accel*` fd per `RockchipDevice:n`, and keep the submit lock
   process-wide.
2. **Shared counters.** `bench_llm.py` reads `Device["ROCKCHIP"].submit_count`
   / `task_count` / `submit_seconds`. With per-domain fds these counters must
   still aggregate across domains (as the vendor singleton did), otherwise NPU
   time is under-reported.
3. **4 GiB budget.** Keep `npu_linear._Domains` but validate each domain's
   command/task/activation/scratch bytes against the 4 GiB aperture, not just
   the 3 GiB weight budget. Add an early `MemoryError` naming the row when a
   layer cannot fit.
4. **500 ms timeout.** The rocket DRM scheduler kills any job over 500 ms and
   resets the NPU. Bound each submit (N/K tiles and row tiles) to a safe
   fraction of that; on `TimeoutError`, poison the domain and stop that row
   instead of retrying into a reset storm.
5. **Sync/error handling.** `PREP_BO` is the wait point; treat `ETIMEDOUT` /
   `EBUSY` as a failed job, never close an fd with a job in flight.

### Phase 2 — scripts

1. `extra/rockchip/preflight_rk3588.sh`: accept `/dev/accel/accel0` (vendor
   `card1` is absent); replace the `RKNPU: soft reset` counter with rocket
   timeout/error checks; the NPU devfreq node (`fdab0000.npu`) does not exist
   on this kernel (only `fb000000.gpu`), so make the clock line informational
   or use `clk_summary` when run as root.
2. `extra/rockchip/pinned_12_regress.sh`: make the interpreter configurable
   (`PY=${PY:-.venv/bin/python}`), drop the vendor reset counter, keep the
   thermal/page-cache protocol unchanged.
3. Confirm `bench_replay_c.py`, `bench_dsocr.py`, and `npu_linear.py` have no
   other `/dev/dri` or `RKNPU_*` assumptions.

### Phase 3 — model provisioning

Download the 12 Q8_0 files into `$CK/<slug>/` (same names the gate expects),
verify each SHA-256 against the ledger, and start with the small rows
(`qwen2-05b`, `qwen3-06b`, `tinyllama`, `qwen35-08b`) before the 2B/4B ones.

### Phase 4 — validation ladder

1. `simple_add.py` (health).
2. `smoke_matmul.py` 64x64x64.
3. Synthetic linears at model widths (`1x256x768`, `1x2560x2560`,
   `1x9216x2560`, ...) to catch 500 ms and domain issues cheaply.
4. One small model: `qwen2-05b` with a short prompt, 1 warmup + 1 run.
5. Small half of the table, then the full `pinned_12_regress.sh` gate.

### Phase 5 — results

Run `extra/rockchip/pinned_table.py`, store `report.json` per row, and update
this doc with which rows pass on rocket. Note that the mainline kernel here has
no NPU devfreq node, so the NPU may run at its boot clock; numbers are
correctness/fit evidence until the clock situation is resolved
(`~/rockchip-npu-notes/perf/clock.md`).

### Acceptance criteria

- All 12 rows write a complete `report.json` (3 trials) with `--npu`, no board
  reboot, and non-zero NPU counters; or a row is explicitly documented as
  infeasible under the 4 GiB/domain and 500 ms limits with the failing geometry.


**Verified 600 MHz run (`run45`, 2026-12-08).** The three NPU platform devices were held
runtime-resumed (`power/control=on`) and the actual SCMI clock was sampled at 20 Hz through a
6+3/cool-to-55 run: `scmi_clk_npu` read **600000000 in 647/647 samples**, so the 200 MHz park was
absent. The row is TTFT **119.19 / 119.25 / 135.89** (median **119.25**), decode **48.98 / 47.14 /
48.39**, ids identical, `problems=[]`, prefill 97 submits / 519 tasks. The first two trials are
119.19/119.25; the third is an outlier. Holding 600 MHz did **not** improve TTFT — `run31` remains
the best stable row at **117.64** (3+3, no cool-to). This is direct evidence that the clock is not
the 4.27 ms gap. Clock log: `results/rocket-qwen2-05b-parallel/r45-600-clock/npu_clk.log`.

**Verified held 1 GHz run (`run46`, 2026-12-08).** Reloaded r7 at 1 GHz, held the three NPU
domains runtime-resumed, and sampled the SCMI clock at 20 Hz: **1166/1166 samples read
1000000000**, and the driver logged the 0.85 V rail. TTFT **117.31 / 116.85 / 116.99** (median
**116.99**), decode **49.0507 / 49.1895 / 49.0665** (median **49.0665**), ids identical,
`problems=[]`, prefill 97 submits / 519 tasks. A real 1 GHz is only **0.65 ms** better than the
600 MHz `run31` (117.64), and decode is 0.14 tok/s below `final3`'s 49.2111. The earlier 149/141
rows were the 200 MHz park, not a 1 GHz result. **1 GHz is closed as a parity lever**; the gap is
the cmac25 plan/lowering. Clock log: `results/rocket-qwen2-05b-parallel/r46-1ghz-held/npu_clk.log`.

**The cmac25 450-task geometry was reproduced on mainline and rejected (`run47`–`run50`).**
The vendor per-shape handoff shows the 69-task difference is the gate/up 3-part vs six-part split
(23/69 vs 23/138), not the down: the down is 207 tasks in both (cmac25 46 submits = K4096 23/138 +
K768 23/69; mainline one merged submit 23/207). The two changes were isolated at 600 MHz
(6+3/cool-to-55, NPU held, clock sampled; ids identical, `problems=[]`):

| gate/up | down | submits/tasks | TTFT median | decode median | clock |
| --- | --- | ---: | ---: | ---: | --- |
| 6-part | merged (shipped) | 97 / 519 | **119.25** (`run45`) | 48.39 | 647/647 600 MHz |
| 3-part | merged | 97 / 450 | 122.32 (`run49`) | 49.51 | 632/632 600 MHz |
| 3-part | split | 120 / 450 | 122.48 (`run47`) | 49.52 | 611/611 600 MHz |
| 6-part | split | 120 / 519 | 121.24 (`run50`) | 49.38 | 612/612 600 MHz |

The shipped six-part/merged geometry is the best controlled row. The 3-part gate/up costs **+3.1 ms**;
the down split costs **+2.0 ms**; both together **+3.2 ms**. The full 450 row at 1 GHz (`run48`) is
also slower at **120.36** than shipped `run46` **116.99**. The best stable row remains `run31`
**117.64** (3+3, no cool-to). The 450-task geometry is **not** the mainline lever; the cmac25
50.99 ms device time is the vendor driver/execution. Reverted; the shipped 97/519 path is restored.
Logs: `results/rocket-qwen2-05b-parallel/r45` … `r50`.
