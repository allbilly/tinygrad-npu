# Qwen3.5-4B on RK3588: reach reference decode latency

**Target met: 151.789 ms/token on the reproduced short decode workload, against 153.451**
(`cbuf-fix-7step`, matched 2+5, pinned clocks, bitwise gate `8ea1b032100af4d4`). The gain came from one
register field: the `2560×4096` row was running `CNA_CBUF_CON0 = 0x48` because the `0xb1` condition
tested the part width (864) against `n>=1024`, so it never fired. With `0xb1` the row is 340 µs
instead of 398, the model is byte-identical, and decode device time is 135.9 against the reference's
137.1. See [single-submit](docs/rknpu/results/single-submit-4096.md) and mistake.md M163.

## Starting point

| Workload (ms/token) | Ours | oNPU reference | RKLLM |
| :------------------ | ---: | -------------: | :---- |
| Short, 128 prompt, 2 warm-ups + 5 trials | **151.789 median** (best 151.57) | 153.451 | No matched short run |
| Long, 64 outputs | **151.91 median** (3+3; trials 151.91 / 151.76 / 180.26) | 157.344 (gated 1+3) | ~160.77 (published 6.22 tok/s; context only) |

These are separate runs, not paired wins. The matched protocol is 128 prompt, **7** decode steps
(1,421 = 203x7 submits), context 512, `bench_replay_c.py --npu`, 2 warm-ups + 5 trials, pinned
clocks, affinity [4,5,6,7], clock drift 0. The CBUF fix moved it from **157.24** (device 141.5, host
15.74) to **151.789** (trials 151.72 / 151.57 / 152.42 / 152.05 / 151.79, device 135.9, host 15.89,
68.4-73.0 C), i.e. **1.66 ms faster than the reference** on its own protocol. Do not apply the short target to the long run. For clock comparisons, our benchmark policy
is pinned, the historical oNPU benchmark used adaptive governors, and RKLLM published maximum clocks;
record the *actual* clocks of both arms for new results.
See [target provenance](docs/rknpu/results/target-provenance.md) and
[our certified report](docs/rknpu/results/steady-fused2/report.json).

| Class (ms/token) | Ours | Reference | Delta | Provenance |
| :--------------- | ---: | --------: | ----: | :--------- |
| `2560×4096` submits | 33.30 | 33.82 | −0.52 | 96 calls/token; `steady-census-cbuf-fix.log` vs `ref-profile-repro` 46-step profile |
| Other submits | 102.92 | 103.28 | −0.36 | Same artefacts; all remaining shapes combined |
| All submits | 136.224 | 137.101 | −0.877 | Census submit-only total; 203 calls/token |
| Wall less submits | 15.889 | 16.344 | −0.455 | Wall minus device, both derived from their own run |
| Wall, matched 7-step/512 | **151.789 median** (best 151.57) | 153.451 | **−1.662** | `cbuf-fix-7step` vs `ref-profile-repro`, both pinned clocks |

No class is behind: the decode target is met on the reference's own protocol. The residual is **not** a
measurement of individual host kernels. Keep [the shape-by-shape decomposition](docs/rknpu/results/decomposition-inmodel.md)
as the drill-down; use `extra/rockchip/dump_decode_kernels.py` for emitted source and per-call timings.
Use clean replay for wall time, not the traced census.

## Method that produced the result

1. **A comparable baseline.** Reference argv verbatim, same checkpoint/prompt/context/greedy policy,
   8 outputs -> 7 decode intervals -> 1,421 submits, 2 warm-ups + 5 trials, pinned clocks, affinity
   recorded. The pre-fix baseline was 157.24 (after discarding two invalid predecessors: an 8-step run
   at context 152, and a hot-state 161.5).
2. **Decompose before optimizing.** Per-shape submit table: one row (`2560x4096`, 96 calls) carried
   +4.90 ms, every other row was at or better than the reference; host was at parity.
3. **Close the easy explanations.** Registers, layout, domain, contiguity, IOVA offset, page size,
   1 GB pads, preceding-call shape, core counts 1/2/3. All measured, none moved the row.
4. **Read what the code emits, not what it says.** The row was at CBUF `0x48` because the `0xb1`
   condition tested the part width. One branch, 58 us per call, 5.6 ms per token.
5. **Gate, then time.** Standalone parity (`max|diff| 0`), in-model bitwise gate against a reference
   frozen at the old value (`GATE OK`), then the matched 2+5 run.

## What closed the gap

| step | evidence | result |
| --- | --- | --- |
| matched 2+5 baseline | `comparable-7step-pinned2` | 157.24 ms/token, device 141.5 |
| core count 1/2/3 (pinned) | `corecount-probe-pinned.log` | 397.2 / 398.1 / 399.0 us -> bandwidth-bound |
| CBUF field actually emitted | M163 | `0x48`, not the `0xb1` every doc claimed |
| `0x48` vs `0xb1`, same process | `cbuf-340-replicate.log` | 397.8/398.6 vs 340.2/340.1 us, bitwise equal |
| in-model gate at `0x48` reference | `gate-cbuf-fix.log` | **GATE OK**, `8ea1b032100af4d4` |
| matched 2+5 after the fix | `cbuf-fix-7step` | **151.789 ms/token**, device 135.9, host 15.89 |

**Target met**: 151.789 vs 153.451, 1.66 ms faster on the reference's own protocol.

## Remaining work, in order

1. **Long protocol: done.** `cbuf-fix-64tok` (3+3, 64 tokens) median **151.91** (151.91 / 151.76 /
   180.26, `problems []`), against the reference's 157.344. The third trial is a 19% host/device
   outlier (NPU 141.5 vs 136.1/135.9 ms per token) with identical settle temperatures; the median is
   robust but a re-run would settle whether it is a machine hiccup or a state the short protocol
   never reaches.
2. **Retire the K-split line.** It was never shippable (repack alone changes logits, M162) and with the
   single submit at 340 us it is now slower than the split's own 367 us pair. Leave
   `K_SPLIT_4096=False`.
3. **Find the adjacency-sensitive read** (M162) when it matters: a pure weight repack shifts logits
   0.74%, which means some kernel reads across a buffer boundary. It does not affect the shipped path
   today, but it makes every bitwise gate layout-dependent.
4. Re-run the A/A null at the new speed before quoting any further single-run delta.

## Invariants

- Clocks pinned: NPU 1 GHz, DDR 2112 MHz, CPU6 2256000. Affinity must be [4,5,6,7]; every report
  records it and a wall number without it is not comparable.
- The CBUF bank field is `(weight banks)<<4 | (data banks)`. Fewer than 4 weight banks wedge the NPU.
- `k<=4096` per submit; `ffn_down` at logical `k=9216` stays tiled. Never submit `k=9216`.
