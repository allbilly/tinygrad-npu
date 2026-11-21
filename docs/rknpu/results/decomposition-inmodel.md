# Decode submit decomposition: ours vs the reference, closed

This replaces sections 5 and 6 of `decomposition-vs-ref.md`, which paired a pre-fusion 283-submit
capture with a 7-step reference profile and kept a withdrawn 4096 claim. Every figure here is
post-fusion (203 submits/token), both sides from one artefact each, and the total closes against
the measured wall gap.

## 1. Conditions

| | ours | reference |
| --- | --- | --- |
| artefact | `results/steady-census-submit.log` | `results/ref-profile-repro/report.json` |
| field | `submit us` per shape, one token | `native_execution.decode.profile`, `ms / 46` |
| calls/token | 203 | 203 |
| affinity | CPU 4-7 (`affinity [4, 5, 6, 7]`) | CPU 4 (`cpu_affinity`) |
| clocks | pinned before the run; the census log itself prints affinity only | `initial_clocks`: NPU 1 GHz, DDR 2112 MHz, CPU6 2256000 |
| protocol | one warmed token, submit-scope counters | 2 warm-ups + 5 trials, 46 replayed decode steps |
| wall | 157.55 ms/token (`steady-7step`, 2+5) | 153.451 ms/token (`median_decode_tps` 6.5167) |

The census's `linear-wall` row is 144.03 ms and its submit-only total is 141.23 ms, so the submit
column is the blocked ioctl and the wall column contains host work. Both sides are compared at
**submit scope**; host is compared separately in section 3.

## 2. The closed table

`us/call` is the per-call time; `ms` is `calls/token x us/call`. Reference `2560x4096` and
`2560x1024` each run on two device domains (`ROCKCHIP` and `ROCKCHIP:1`); their calls and times are
summed before the per-call mean.

| shape (n x k) | calls/token | ours us/call | ref us/call | ours ms | ref ms | delta ms |
| --- | --: | --: | --: | --: | --: | --: |
| `18432x2560` | 32 | 1498.1 | 1521.0 | 47.939 | 48.672 | **-0.733** |
| `12352x2560` | 24 | 1014.7 | 1023.0 | 24.353 | 24.553 | **-0.200** |
| `2560x4096` | 96 | 403.4 | 352.3 | 38.726 | 33.825 | **+4.901** |
| `24576x2560` vs `24384x2560` | 10 | 2002.4 | 1967.8 | 20.024 | 19.678 | +0.346 |
| `10240x2560` | 8 | 835.9 | 849.2 | 6.687 | 6.794 | -0.106 |
| `2560x1024` | 32 | 102.3 | 100.2 | 3.274 | 3.208 | +0.066 |
| `2560x2560` vs `4480x2560` | 1 | 223.1 | 377.8 | 0.223 | 0.378 | -0.155 |
| **total** | **203** | | | **141.226** | **137.107** | **+4.120** |

The measured wall gap is **+4.10 ms** (157.55 vs 153.451). The submit-scope decomposition accounts
for **+4.12 ms**. One row does all the damage: `2560x4096` is **+4.90 ms**; the other six rows sum
to **-0.78 ms**.

Two rows are not identical shapes and are labelled so:

- `24576x2560` ours vs `24384x2560` reference;
- `2560x2560` ours vs `4480x2560` reference.

Both rows are the LM head: `10 x 24384 + 4480 = 248320` and `10 x 24576 + 2560 = 248320`, the
model's vocabulary width, so each side covers the same head with different piece widths. The rows
contribute 20.0 ms and 0.22 ms respectively, so neither can move the total materially; they are kept
so the table has all 203 calls/token rather than a silently pruned remainder.

## 3. Host is at parity

| | ours | reference |
| --- | --: | --: |
| submit total | 141.226 | 137.107 |
| wall | 157.55 | 153.451 |
| residual (wall - submit) | **16.32** | **16.34** |

The 4.1 ms gap is entirely submit-side. There is no host claim to chase: the two residuals agree to
0.02 ms even though the reference's host arithmetic runs in a different tree.

## 4. The one row that matters

`2560x4096` is 96 calls/token, 27% of our submit total, and **+4.90 ms of the +4.12 ms gap**
(the other rows are net negative).

Measured fix, already on this board: the same GEMM as two 2048-deep submits costs **176.7 us** each,
i.e. **353.4 us** per call against 403.4, and 353.4 is within 1.1 us of the reference's 352.3 mean.
Applying it to all 96 calls:

| quantity | value | nature |
| --- | --: | --- |
| submit total after the split | 136.43 ms | **projected** from the measured 176.7 us |
| wall after the split | **152.75 ms** | **projected** (submit + 16.32 host) |
| against the reference | -0.70 ms | **projected** |

The row is measured; the total is a projection and is labelled one. The split is not shipped
because its in-model bitwise gate fails; the cause is now localised to the split's input side
(the activation codes/scale, not the GEMM or dequant) and is recorded with the control in
`k-split-gate.md`.

## 5. What this table does not say

- It is not a wall decomposition of the Census run: the census wall is 275.74 ms because the
  trace inflates host and array work; its submit counters are valid (the `linear-wall` 144.03 ms row
  tracks the fast state), the wall is not.
- It does not join per-kernel names across trees. Only same-shape rows are compared, at submit
  scope, with the same call counts.
- It does not claim the reference is at its ceiling. It claims the gap to the reference, and the
  gap is one row.
