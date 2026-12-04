# Gemma4-E2B: the reference's prefill body, measured on this board

**Gemma4-E2B is 66.88 ms behind the historical local reference: 504.24 ms versus 437.36 ms.**
The reference issues 379 submits through its first token, and our certified run issues 297.
The two receipts use different submit timers. They do not isolate the host or device share of the gap.

Both engines process 128 uncached tokens and use checkpoint `bb145c0e…`. Our benchmark uses synthetic
IDs, and the reference uses `prompt128.txt`.
The reference ran through its own HTTP API with the recipe it selects by checkpoint checksum
(`onpu.rockchip_options`, profile `gemma4-e2b-shared-prefill-context512`), so no flag was retyped.

| class                   | ours   | reference |  delta | provenance |
| ----------------------- | -----: | --------: | -----: | ---------- |
| prefill wall, ms        | 504.24 |    437.36 | +66.88 | Our 3+3 [`gemma4-pv8`](../gemma4-pv8/report.json) vs historical API median, 2+3. |
| blocking submit, ms     | 238.4  |         — |      — | Our median-wall trial, 297 submits. Reference receipt has no ioctl return timestamps. |
| driver busy, ms         |      — |    239.35 |      — | Separate historical one-output request, TTFT 437.38 ms. |
| prefill submits         |    297 |       379 |    −82 | Model forward through the first token. |
| decode, tok/s           |  11.38 |     11.48 |  −0.10 | Medians in the same respective 3+3 and 2+3 cohorts. |
| request submits, 128/64 | 18,063 |    17,830 |   +233 | 297 + 63 × 282 vs 379 + 63 × 277. |

Our trial temperatures span 73.9–77.6 °C. Both local cohorts ran on the pinned board. The
[audit](../gemma4-parity-audit.md) records the underlying receipt and the limits of the comparison.

## How the reference's submits were read

A Python hook on `rk.DRM_IOCTL_RKNPU_SUBMIT` sees **0** of the reference's submits: its native
replay compiles C that calls libc `ioctl` directly. `extra/rockchip/ref_gemma_probe/ioctl_probe.c`
wraps libc `ioctl`. New traces record both the driver's `hw_elapse_time` and the blocking ioctl
duration, as well as the entry timestamp, task count, core mask, and return code. The old traces
lack the duration and return code. `repro_body.py` snapshots the counter at request boundaries.
The saved one- and two-output traces show:

```
submits(1 output) = 379, through the first token; driver busy 238.70 ms
submits(2 outputs) - submits(1 output) = 277, one decode step
```

The prefill has 55 `rockchip_int8_128_12288_1536_sdk` gate/up submits, 164
`rockchip_int8_64_1536_4096` down submits, and 11 `m=1` submits for the output head. The replay
also includes 35 CPU attention calls, which do not submit to the NPU. The next 277 submits are all
`m=1`. The actual suffix of the two-output trace records 76.06 ms of driver busy.

## Two traps this run cost, both recorded

1. **The first version of the runner sent 50 prompt tokens.** Its own metrics said
   `prompt_tokens=50`; at 50 rows the projection families pad to 64 and the m=128 shapes never
   run. The 102 observed submits are from that shorter request. The runner asserts
   `prompt_tokens == 128 and cached_tokens == 0` per trial and fails closed (M519).
2. **The reference's own diagnostic component profile is not a budget**: its components sum to
   more than the cell they explain (`benchmark.md`, "instrumented diagnostic costs"). Only the
   driver's own submit counters are used here.

## What this changes

The newer one-output request has 460.29 ms TTFT and 238.70 ms driver busy. Its 221.58 ms remainder
includes blocking ioctl overhead, CPU kernels, and other wall time. Between submits, gaps measured
from entry minus busy time sum to 216.61 ms. Those gaps also include ioctl overhead. Use the
same-request TTFT and submit durations, and time the CPU calls independently before ranking
cross-engine savings.

Raw evidence: `report.json` (trials, per-request probe slices), `api.log`, `prompt128.txt`,
`ioctl.json` (the last request's submit samples).

## Reproducing the reference's numbers on this board

The published oNPU median is 479.08 ms. The historical local API median is **437.36 ms**, from
437.36 / 436.81 / 437.41 ms. The local median is 41.72 ms lower. The two cohorts had different
timing protocols and clock policies. The sibling `report.json` records a separate local run with a
434.85 ms median; use its traces for diagnosis, and keep 437.36 ms as the comparison target.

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

### 2. Run the reference at the row's prompt

```bash
cd ~/pr/tinygrad
cc -O2 -shared -fPIC extra/rockchip/ref_gemma_probe/ioctl_probe.c \
  -o extra/rockchip/ref_gemma_probe/ioctl_probe.so -ldl
.venv/bin/python docs/rknpu/results/ref-gemma4-body/repro_body.py \
  --out-dir docs/rknpu/results/gemma4-ref-timing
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
`prompt_tokens == 128 and cached_tokens == 0` per trial and fails closed. The new `report.json`
records the first-token breakdown for each request. Analyze its per-submit samples with
`family_reconcile.py`; the grouped gaps do not measure exclusive CPU kernel time.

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
