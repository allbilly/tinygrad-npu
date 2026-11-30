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
