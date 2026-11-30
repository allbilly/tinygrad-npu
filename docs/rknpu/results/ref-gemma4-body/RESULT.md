# Gemma4-E2B: the reference's prefill body, measured on this board

**Result: the reference's prefill is 102 submits / 163.6 ms of device time. Ours is 297 / 277.7 ms.
Host is at parity - ours is 12.0 ms faster. The whole 102.1 ms TTFT gap is the device body.**

Both engines at the row's own 128-token prompt, checkpoint sha256 `bb145c0e…`, zero cached tokens.
The reference ran through its own HTTP API with the recipe it selects by checkpoint checksum
(`onpu.rockchip_options`, profile `gemma4-e2b-shared-prefill-context512`), so no flag was retyped.

| class | ours | reference | delta | provenance |
| --- | --: | --: | --: | --- |
| prefill wall (TTFT) | 539.46 | **437.36** | +102.10 | ours: 3+3 certified `cert-mrowsoff-gemma4b`; ref: 3 measured after 2 warm-ups, 437.36 / 436.81 / 437.41 |
| prefill device | 277.7 | **163.6** | +114.1 | ours `prefill_npu_ms` (297 submits, 1137 tasks); ref `hw_elapse_time` summed over 102 submits |
| prefill host | 261.8 | 273.8 | -12.0 | wall minus device, same runs |
| prefill submits | 297 | 102 | +195 | same |
| decode device / token | 78.8 | 75.75 | +3.05 | 282 against 277 submits/token |
| decode tok/s | 11.35 | 11.48 | -0.13 | |
| request submits (128/64) | 18345 | 17830 | +515 | ours = 297 + 64 × 282; ref from its own metrics |

Walls at 68-75 C, clocks pinned (NPU 1 GHz, DDR 2112 MHz, cpu6 2256000 performance) for both.

## How the reference's submits were read

A Python hook on `rk.DRM_IOCTL_RKNPU_SUBMIT` sees **0** of the reference's submits: its native
replay compiles C that calls libc `ioctl` directly. `extra/rockchip/ref_gemma_probe/ioctl_probe.c`
is an `LD_PRELOAD` shim that wraps libc `ioctl`, reads request 0x41, and keeps the driver's own
`hw_elapse_time` (the field our `fused_stats[7]` accumulates), a monotonic timestamp and
`task_number`. `docs/rknpu/results/ref-gemma4-body/repro_body.py` snapshots it with `SIGUSR2` at
request boundaries, then decomposes:

```
submits(1 token) = prefill + 1 decode token
submits(2 tokens) - submits(1 token) = one decode token = 277 submits
prefill = 379 - 277 = 102
device prefill = 239.35 - 75.75 = 163.6 ms
```

## Two traps this run cost, both recorded

1. **The first version of the runner sent 50 prompt tokens.** Its own metrics said
   `prompt_tokens=50`; at 50 rows the projection families pad to 64 and the m=128 shapes never
   run. It produced `102 submits / 164.3 ms` - the same *count* as the correct run, which is
   exactly why a count alone cannot be trusted. The runner now asserts
   `prompt_tokens == 128 and cached_tokens == 0` per trial and fails closed (M519).
2. **The reference's own diagnostic component profile is not a budget**: its components sum to
   more than the cell they explain (`benchmark.md`, "instrumented diagnostic costs"). Only the
   driver's own submit counters are used here.

## What this changes

The row needs 60.38 ms of the 102.1 ms gap; matching the reference's body would put us at
**425.8 ms**, 53.3 ms inside 479.08, with our host untouched. No host optimisation is required and
none should be attempted first: the four floor calculations in `plan-to-parity.md` still bound the
host at ~20 ms, and the reference's own host is slower than ours.

Raw evidence: `report.json` (trials, per-request probe slices), `api.log`, `prompt128.txt`,
`ioctl.json` (the last request's submit samples).

## Reproducing the reference's numbers on this board

**The cell is beaten here, not merely reproduced.** Published oNPU 479.08; this board measures the
reference engine at **437.36 ms** (trials 437.36 / 436.81 / 437.41) with its own code and recipe.
The published run used adaptive governors (its own log shows DDR 528 MHz); this board is pinned at
NPU 1 GHz, DDR 2112 MHz, cpu6 2256000 `performance`, so 479.08 is a waypoint about 58 ms behind
what the same silicon does.

### 1. Read the recipe (authoritative, no NPU)

```bash
cd ~/pr/tinygrad
.venv/bin/python extra/rockchip/onpu_profiles.py gemma4-e2b
```

Prints the checksum-selected profile `gemma4-e2b-shared-prefill-context512`, the implied flags
(`--cpu-q8-embedding --cpu-q8-side-embedding --cpu-exact-rows --chunk-size 128
--file-backed-cpu-weights --scalar-decode-loop --fused-gelu-sdk-prefill --share-projection-weights
--tile-columns 24576 --trim-preparation-cache`) and the 43 `ONPU_*` variables, of which
`ONPU_INT8_SDK_PREFILL=1`, `ONPU_FFN_PACKED_UPLOAD=1`, `ONPU_SHARED_HOST_POOL=1`,
`ONPU_ASYNC_IRQ_WAKE=1` and `ONPU_DECODE_HOST_WFE=1` matter for this row.

### 2. Run the reference at the row's prompt (what produces 437.36 ms)

```bash
cd ~/pr/tinygrad
.venv/bin/python docs/rknpu/results/ref-gemma4-body/repro_body.py
```

That script starts, and the app applies the recipe itself by checkpoint checksum:

```bash
taskset -c 0-7 ~/oNPU/.venv/bin/python -m onpu --host 127.0.0.1 --port 8094 \
    --backend /home/orangepi/tinygrad --data-dir docs/rknpu/results/ref-gemma4-body/data
# env: PYTHONPATH=<probe>:~/tinygrad:~/oNPU  LD_PRELOAD=extra/rockchip/ref_gemma_probe/ioctl_probe.so
#      PROBE_IOCTL_OUT=...  ELAPSE_OUT=...
```

then drives the public API exactly as the cell does:

```
POST /api/models/import            {"path": ".../google_gemma-4-E2B-it-Q8_0.gguf"}
POST /api/models/<id>/load         {"profile":"ROCKCHIP","context":512,"realize":true,
                                    "npu_prefill":"auto","npu_decode":"auto","vision_gpu":true}
POST /v1/chat/completions          max_tokens=1, then 2, then 2 warm-ups + 3 measured at 64
                                   temperature 0, cache_prompt false, speculation off
```

The prompt is `prompt128.txt` (the row's own 470-character fixture, 128 tokens). The script asserts
`prompt_tokens == 128 and cached_tokens == 0` per trial and fails closed. Output: `report.json`
(TTFT, device ns, submits) and `samples-prefill+1.json` (per-submit timestamps for the host split).

### 3. The live artefact (461.72 ms) used a different driver

`docs/rknpu/results/onpu-gemma4-live/api_report.json` records
`provenance.runner_path = /home/orangepi/oNPU/scripts/bench/retime_api_exact.py`, i.e.

```bash
~/oNPU/scripts/bench/retime_api_exact.py <ckpt> <outdir> --target 128 --tokens 64
```

run against an app already listening on `127.0.0.1:8096`. Same workload, temperature 0.6 rather
than 0, and a different worker cohort: 461.72 ms, decode 11.088.

### 4. Do not use `run_ref.py` for this row

`extra/rockchip/run_ref.py` looks like the obvious driver, but it overrides the recipe
(`ONPU_INT8_SDK_PREFILL=0`, `ONPU_CPU_DECODE_POOL=0`, `ONPU_PREFILL_CPU_TUNING=1`, ...). It measures
a *different* configuration - 447.55 ms with `_sdk` absent - and must not be quoted as this row.
Only the app's checksum-selected recipe is the reference for gemma4-e2b.
