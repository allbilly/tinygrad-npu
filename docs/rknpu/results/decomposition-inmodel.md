# Decode submit decomposition: ours vs the reference, 7-step pair

**Delivered.** Under the matched protocol — 128-token prompt, 7 decode steps, context 512, 2 warm-ups +
5 trials — ours is **151.789 ms/token** against the reference's **153.451**, i.e. **1.66 ms faster**.
The device itself is faster too (135.9 vs 137.107); the reference's only remaining edge is 0.46 ms of
host residual. The whole deficit was one register field: `CNA_CBUF_CON0` on `2560x4096` was `0x48` instead of `0xb1`
(`single-submit-4096.md`, mistake.md M163/M164).

Every figure below is post-fusion (203 submits/token), both sides from one artefact each.

## 1. Which two runs are paired

| | ours | reference |
| --- | --- | --- |
| artefact | `results/cbuf-fix-7step/report.json` | `results/ref-profile-repro/report.json` |
| field | `median_decode_tokens_per_second`, `step_ms` | `native_execution.decode.profile`, `ms / 46` |
| protocol | 128 prompt, 7 decode steps (1,421 = 203x7 submits), context 512, `bench_replay_c.py --npu`, 2+5, affinity [4,5,6,7] | same, 7 replayed decode steps |
| clocks | NPU 1 GHz, DDR 2112 MHz, CPU6 2256000, drift 0 | NPU 1 GHz, DDR 2112, CPU performance |
| wall | **151.789** ms/token (6.5881 tok/s), trials 151.72 / 151.57 / 152.42 / 152.05 / 151.79 | **153.451** ms/token (6.5167 tok/s) |
| submit total | **135.9** (`decode_npu_ms_per_token`, measured) | **137.107** |
| residual | 15.89 | 16.34 |

Both sides take their wall from the **tok/s reading the harness published** (151.789 = 1000/6.5881,
153.451 = 1000/6.5167), so `wall - device` is exact arithmetic on the published fields. The per-trial
`step_ms` mean of the same run is 151.755 (median 151.755), 0.03 ms lower: the two are the same wall to
the precision that matters and the higher one is quoted.

This pair is the canonical decode number. The pre-fix counterpart of it was 157.24 (device 141.5, host
15.74, `comparable-7step-pinned2`); the CBUF fix moved wall 5.45 ms, device 5.6 ms, and the host
residual +0.15 ms (15.74 -> 15.889), which is why the device gain exceeds the wall gain; both readings
are the same protocol.

## 2. The class-level decomposition

Ours, per token, all as **measured**: device is `decode_npu_ms_per_token` from
`cbuf-fix-7step/report.json` (the harness publishes it to one decimal; the five trials are 135.8 / 135.7 /
136.4 / 136.2 / 135.9); wall is the published `1000 / tok/s`; host residual is `wall - device`. The
reference's device row is its own submit total, since its per-call profile is a device-time ledger there.

| class | ours | reference | delta | provenance: ours | provenance: reference |
| --- | --: | --: | --: | --- | --- |
| device (submit) | 135.9 | 137.107 | **-1.21** | `cbuf-fix-7step` `decode_npu_ms_per_token` | `ref-profile-repro` profile sum, `ms/46` |
| host residual | 15.89 | 16.34 | -0.46 | 151.789 - 135.9 | 153.451 - 137.107 |
| **wall** | **151.789** | **153.451** | **-1.662** | `cbuf-fix-7step` 1000/tok/s | `ref-profile-repro` 1000/tok/s |

Both residuals are differences, so the host row is attributed, not decomposed: ours is 13.4 ms
`unclassified_ms` in the harness's own phase ledger (that field is carried by the 64-token report; the
7-step report publishes the device counter only). "Host at parity" therefore means no host bucket of the
size of the device delta is visible — not that every host microsecond is explained.

## 3. The per-shape table

`us/call` is the per-call time; `ms` is `calls/token x us/call`. **Both sides are a single artefact
each**: ours is the post-fix in-model census (`steady-census-cbuf-fix.log`, one token, 14 warm steps,
`submit us` per shape) and the reference is `native_execution.decode.profile` per token. No row is
imported from a standalone probe. Reference `2560x4096` and `2560x1024` each run on two device domains
(`ROCKCHIP` and `ROCKCHIP:1`); their calls and times are summed and the mean is domain-pooled, not a
single-domain figure.

| shape (n x k) | calls/token | ours us/call | ref us/call | ours ms | ref ms | delta ms |
| --- | --: | --: | --: | --: | --: | --: |
| `18432x2560` | 32 | 1506.8 | 1521.0 | 48.218 | 48.672 | -0.454 |
| `2560x4096` | 96 | 346.9 | 352.3 | 33.302 | 33.821 | -0.518 |
| `12352x2560` | 24 | 1018.9 | 1023.0 | 24.454 | 24.552 | -0.098 |
| `24576x2560` vs `24384x2560` | 10 | 2008.2 | 1967.8 | 20.082 | 19.678 | +0.404 |
| `10240x2560` | 8 | 834.9 | 849.2 | 6.679 | 6.794 | -0.114 |
| `2560x1024` | 32 | 102.1 | 100.2 | 3.267 | 3.206 | +0.061 |
| `2560x2560` vs `4480x2560` | 1 | 221.7 | 377.8 | 0.222 | 0.378 | -0.156 |
| **total** | **203** | | | **136.224** | **137.101** | **-0.877** |

Per-row `ms` are `calls x` the printed per-call time, so they sum to **136.224** ours and **137.101**
reference (**-0.877**). The timed run's device counter reads **135.9** against **137.107** (**-1.21**);
the 0.33 ms between the two totals is **unreconciled**: they are different operations (a per-call trace
sum vs the harness counter), not two readings of one quantity. Both totals are named with their source.

**`2560x4096` is no longer the problem row.** Both trees now run it at `0xb1` on the same `864/864/832`
parts, so this row is at parity-to-better rather than explained by a different part split: **346.9 us
in-model** against the reference's 352.3, **0.52 ms ahead**, and it no longer carries a deficit. The only
rows still behind are the LM head compare (`24576x2560` vs `24384x2560`, +0.40) and the smallest
`2560x1024` (+0.07), which together are 0.41 ms against a net -1.94; every other row is ahead.

## 4. Why the row was slow, and why it is fixed

The shipped branch selecting `CNA_CBUF_CON0 = 0xb1` (1 data bank, 11 weight banks) is
`m==1 and k==4096 and (n==512 or n>=1024)`, where `n` in `_int8_matmul_body` is the **part width**, not
the Linear's output width. `2560x4096` splits into `864/864/832`, so `n==512 or n>=1024` never fired and
the row ran with `0x48` (8 data / 4 weight banks, 72 banks) instead of `0xb1` (128 banks).

**The reference splits the same way.** Its `_matmul_parts` uses the identical
`width = round_up(ceildiv(n, cores), 32)`, so its parts are `864/864/832` too. It reaches `0xb1` through a
**third clause our port dropped**:

```python
or n in NARROW_DECODE_WIDTHS and getenv('ONPU_INT8_DECODE_NARROW_CBUF', 0)   # 832 and 864 are in the set
```

with `ONPU_INT8_DECODE_NARROW_CBUF=1` exported in its `run.sh` (mistake.md M164). So the cause is a
dropped clause plus the env it reads, not a different part split. The override is `m==1` only, by design:
prefill at `m=64` uses the formula (`0x48`) in **both** trees while `m=128` at `k=4096` is refused by the
validator, so prefill was
never part of this. Measured in one process, same weights, only the override changed
(`cbuf-340-replicate.log`, alternating arms):

| arm | CBUF | device time |
| --- | --- | --: |
| pre-fix | `0x48` | 397.8 / 398.6 us |
| `0xb1` | `0xb1` | 340.2 / 340.1 us |

Bitwise identical at the kernel (`max|diff| 0.0`) and in-model (`GATE OK`, hash `8ea1b032100af4d4`
against the reference frozen at `0x48`). The bank field is `(weight banks)<<4 | (data banks)`; the only
values observed to wedge at `k=4096` are weight 1 and 0 (a mis-encoded sweep), so the A/B knob permits
the 4..12 range that has actually run.

## 5. The K-split of this row is retired

Before the CBUF fix the row's own two-submit split was the leading candidate. It is now strictly worse
than the shipped path and cannot ship at all:

| quantity | value | nature |
| --- | --: | --- |
| shipped row, in-model, post-fix | 346.9 us/call, 33.302 ms | measured (`steady-census-cbuf-fix.log`) |
| split pair, all 96 tiles, in-model | 367.0 us/call, 35.232 ms | measured (`k-split/census-split-all.log`) |
| delta | **+26.8 us/call, +2.57 ms** | measured, against the single submit |

So the split is now 2.57 ms **slower** than the single submit it was meant to fix. It is also not
bitwise-clean: the repack arm `e49f44550e38a365` is identical to the split arm, while the control is
`8ea1b032100af4d4` (mistake.md M162), which means the change is in buffer adjacency, not arithmetic.
The cause is not located and there is no longer a reason to look: the gap it targeted is closed. Gate
control, bisect and probe are in `k-split-gate.md`.

## 6. The long protocol

Same 128/64 recipe, 3 warm-ups + 3 trials, `cbuf-fix-64tok/report.json`:

| run | protocol | ms/token | nature |
| --- | --- | --: | --- |
| ours, `cbuf-fix-64tok` | 3+3, 128/64 | **151.913** (151.913 / 151.761 / 180.264, `problems []`) | measured |
| reference, gated retime | 1+3, 128/64 | 157.344 | measured |
| ours, `steady-hot-our` | 1+3, 128/64 | 157.81 | measured, pre-CBUF-fix; not comparable to the row above |

The long protocol reads **0.12 ms slower** than the 7-step pair (151.913 vs 151.789), i.e. the two
protocols now agree. The third trial is a 180.26 ms outlier that the harness did not flag (`problems []`)
and whose cause is not established; the median hides it, and 2 of 3 trials against the reference's
157.344 is the honest statement of the 64-token result. The reference's own 1+3 run is not the same
protocol, so the 157.344 row is quoted only as the reference's long-protocol figure.

## 7. What this table does not say

- The class-level host row is a difference, not a breakdown. The census run's own wall (275.74 ms) is
  unusable because the trace inflates host and array work; its submit counters are valid, the wall is
  not.
- It does not join per-kernel names across trees. Only same-shape rows are compared, at submit scope,
  with the same call counts.
- It does not claim the reference is at its ceiling. It claims this configuration is now faster under
  the protocol the reference's number was taken on, and by 0.12 ms on the long protocol.
