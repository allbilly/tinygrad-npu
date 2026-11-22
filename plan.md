# Qwen3.5-4B on RK3588: reach reference decode latency

**Target: ≤153.451 ms/token on the reproduced short decode workload.** The reference achieves it
without K-splitting (`k_split_layers: 0`). The next experiment is to align the timed intervals, then
explain why the reference's *unsplit* `2560×4096` call gets faster inside the model. No candidate has
passed correctness and demonstrated the required wall improvement.

## Starting point

| Workload (ms/token) | Ours | oNPU reference | RKLLM |
| :------------------ | ---: | -------------: | :---- |
| Short, 128 prompt, 2 warm-ups + 5 trials | **157.24 median** (best 156.89) | 153.451 | No matched short run |
| Long, 64 outputs | 158.021 (certified 3+3) | 157.344 (gated 1+3) | ~160.77 (published 6.22 tok/s; context only) |

These are separate runs, not paired wins. The matched protocol is 128 prompt, **7** decode steps
(1,421 = 203x7 submits), context 512, `bench_replay_c.py --npu`, 2 warm-ups + 5 trials, pinned
clocks. Its tightest run is **157.24** (trials 157.48 / 157.39 / 156.89 / 157.24 / 157.02, device
141.5, host 15.74, 63.8 -> 68.4 C); an earlier run of the same protocol at 68-73 C measured 161.546
with per-trial device 142.3-148.0, i.e. a hot-state outlier, not a different configuration. The gap
to 153.451 is therefore **+3.79 ms**, of which device +4.4 and host -0.6. Do not apply the short target to the long run. For clock comparisons, our benchmark policy
is pinned, the historical oNPU benchmark used adaptive governors, and RKLLM published maximum clocks;
record the *actual* clocks of both arms for new results.
See [target provenance](docs/rknpu/results/target-provenance.md) and
[our certified report](docs/rknpu/results/steady-fused2/report.json).

| Class (ms/token) | Ours | Reference | Delta | Provenance |
| :--------------- | ---: | --------: | ----: | :--------- |
| `2560×4096` submits | 38.73 | 33.83 | +4.90 | 96 calls/token; warmed one-token census vs 46-step reference profile |
| Other submits | 102.50 | 103.28 | −0.78 | Same profiles; all remaining shapes combined |
| All submits | 141.231 | 137.107 | +4.124 | Full-precision totals; 203 calls/token |
| Wall less submits | 16.32 | 16.34 | −0.02 | Short wall minus profile total; inferred across captures |
| Wall, matched 7-step/512 | **161.546 median, 158.308 best trial** | 153.451 | **+8.10 / +4.86** | `comparable-7step-512` vs `ref-profile-repro`, both pinned clocks |

The one shape is large enough to explain the gap at the matched protocol. The residual is **not** a measurement of
individual host kernels. Keep [the shape-by-shape decomposition](docs/rknpu/results/decomposition-inmodel.md)
as the drill-down; use `extra/rockchip/dump_decode_kernels.py` for emitted source and per-call timings.
Use clean replay for wall time, not the traced census.

## Execution order and decision gates

1. **Make the baseline comparable.** Replay the recorded reference argv. Use the same checkpoint,
   prompt IDs, context, greedy policy and first-token boundary in ours. Log output positions,
   timestamps and submit-count deltas at both ends: eight outputs must yield seven timed intervals
   and, on the unchanged unsplit route, 1,421 timed submits. Save every trial, affinity, tree/dirty
   diff, flags, clocks and temperature. Run A/A to establish the wall noise floor. If the window
   correction changes the gap, replace the budget before optimizing.
2. **Find what makes the reference's single submit fast in-model — currently exhausted.** Driver
   `hw_elapse_time` for the target shape is **340.95 µs** in the reference model versus **396.2 µs**
   in ours; the standalone reference reads **397.1 µs**. These are device readings, distinct from
   blocking-submit wall. Closed by measurement: registers and CBUF are identical; domain,
   contiguity, IOVA offset and page size account for ~6 µs; a 0/256/1024 MB allocation pad moves it
   by **≤3 µs**; a preceding shipped-shape call moves it by **≤1.2 µs**; one core is 943 µs and two
   cores are not a legal layout. No software knob in this tree reproduces the reference's 340-346 µs,
   so the row is reported as an **unexplained in-model state difference**, not an open software
   task. Reopen only with a measurement that reproduces it under a controlled swap
   ([single-submit evidence](docs/rknpu/results/single-submit-4096.md)).
3. **Treat K-split as a fallback, not the route the reference uses.** The all-tile census reduces
   submit time from 141.231 to 137.741 ms/token. **154.06 ms/token is a projection** assuming the
   entire 3.49 ms transfers to wall; even then it misses the target by ~0.61 ms. Keep it disabled.
   One captured split call matches unsplit bitwise on its actual input; the model gate still fails.
   Before investigating allocator corruption, repair the diagnostic control:
   - In `extra/rockchip/npu_linear.py`, packing appends two 2048 halves; the `SPLIT_ALLOC_ONLY`
     branch passes only the first `weight` to `packed_matmul_int8_fused`, then takes `i += 2`.
     Also, `K_SPLIT_LAYERS` filters paired execution but not initial half-packing. The
     [failed gate](docs/rknpu/results/k-split/gate-alloc-only.log) therefore **does not isolate
     allocation** from changed computation.
   - Preserve the original full packed weight, scales and prefill route for all layers. Compare
     identical full-K execution with/without constructing an unused private split plan for one
     tile. Prove the same weight bytes, K coverage, call sequence and output. Only if *that*
     control diverges, trace buffer lifetimes and overlapping live ranges. If it passes, test
     executing the split at layer 1, then all eligible tiles (`K_SPLIT_DEPTHS=None`); require
     bitwise model logits and negative controls at each gate. For boundary dumps key by executed
     call, layer, tile and position: first/last buffer per layer loses repeated pieces.
4. **Decide on end-to-end results.** After the user pins clocks with
   `sudo /home/orangepi/oNPU/scripts/prepare_clocks_rk3588.sh`, verify clocks and A76 affinity.
   For each parity-passing change, interleave baseline/candidate ABBA in-process, resetting
   generated program/plan caches between arms and checking which route ran. Match input state and
   thermal band, record per-trial clocks/temperature, pair wins, ratios and wall deltas. Reject a
   change without a reproducible wall win beyond A/A noise. Confirm the winner on the exact short
   2+5 protocol against the reproduced reference; separately run the 64-output 3+3 gate, including
   real greedy output, bitwise logits and no paired TTFT regression. Report submit and residual
   beside wall. Claim parity only from the matched short wall result, never a sum of kernel savings.

## Measured budget for the remaining 3.79 ms (matched 2+5, pinned)

| lever | size | status |
| --- | --: | --- |
| k=4096 split, whole-call wall (379.9 vs 414.6 us, 96 calls) | −3.33 ms | **not bankable**: the true single-layer arm shifts logits 0.74%, so its arithmetic is not the full-depth quantisation it was proved to be on one tile |
| gated-delta scan | **0** | already shipped as `POOLED=True`; the ABBA measures the cost of turning it off (163.30 vs 171.61 ms, 6/6), not a gain |
| attention, ours 120.2 us x 8 vs reference 56.2 x 8 | −0.51 ms | cross-tree names differ (M122); unmeasured |
| **sum** | **−3.84 ms** | lands at 153.4 only if the split is fixed; nothing else is left |

With the tightened baseline the gap is 3.79 ms. The scan is already optimal, so the split's 3.33 is
the only lever of that size — and it is numerically broken (0.74%), leaving 154.0 as its ceiling even
when fixed. The remaining device gap is bandwidth-bound at 26.4 GB/s against the reference's 30.3.

So even the full sum does not clear the target with margin: the decisive lever is the missing 4.9 ms
of `2560x4096` device time, and no software knob found reproduces it. Report that as the bound
rather than a promise.

**Split status after the gate audit.** A 24 KB device allocation changes logits (M150), so the gate
compared allocation regimes until the plan's buffers were moved to build-time arenas and a
build-time task pool. With allocation eliminated, the all-32 arm is byte-identical across both
regimes (`6d68a3eb0343050d`), and the **true** single-layer arm — after fixing packing to honour
`K_SPLIT_LAYERS` (M152) — shifts abs-sum by **0.74%** (`e49f44550e38a365`). That size rules out fp32
summation order (~1e-6) and leaves a per-half quantisation scale. Dump every split tile's scale
before calling the split exact again; until then it stays off and its 3.33 ms is not counted.

## Post-reboot state (must be re-established before any absolute number)

- The board rebooted; clocks are **unpinned** again (`npu/min_freq` 300 MHz, `ddr` 528 MHz, `policy6`
  `ondemand`). Run `sudo /home/orangepi/oNPU/scripts/prepare_clocks_rk3588.sh` and re-check before
  quoting a ms/token figure. The bitwise gate is clock-independent and passes (`8ea1b032100af4d4`).
- `tinygrad/runtime/ops_rockchip.py` came back from the reboot with NUL bytes; restored from HEAD,
  compiles, and `smoke_matmul` prints `max_abs_err=0.0000`. Every `.py` was scanned for NUL bytes:
  none remain.

## The 2-core lever: geometry proven, timing still blocked

The 4096 row is the only slow one, and the only one where each of 3 cores gets a narrow column slice
(864/864/832). Two cores would give 1280 each. The driver source settles the layout: `core_mask` is
a bit per core, and `rknpu_get_task_number` reads `subcore_task[core_index]` for 1-2 cores but
`subcore_task[core_index + 2]` for 3, which is why the old table was 3-core only. `_matmul_parts` now
accepts 2 parts and `_encode_task_chain` emits the 2-core table.

**Measured at pinned clocks, and closed:** 1 / 2 / 3 cores all take **397.2 / 398.1 / 399.0 µs** and
are bitwise identical, so the row is **bandwidth-bound** (10.5 MB in 397 µs = 26.4 GB/s against a
33.79 GB/s bus), not parallelism-bound. The 2-core lever delivers nothing; the pre-reboot 300 MHz
readings are retracted (M157, M158). The one measured hint that 26.4 GB/s is not the memory system's
limit is that 2x2048 reaches 28.6 GB/s (the split's 367 µs), while the reference's single submit
reaches 30.3 GB/s. Closing that 15% is the whole target; it is an access-pattern question, not a
core-count one.

**Hardware constraint:** keep `k≤4096` per submitted tile; `ffn_down` at logical `k=9216` stays
tiled. Do not submit `k=9216` or reopen the task-width sweep.
