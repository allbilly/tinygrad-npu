# Decode submit decomposition: ours vs the reference, 7-step pair

This replaces sections 5 and 6 of `decomposition-vs-ref.md`, which paired a pre-fusion 283-submit
capture with a 7-step reference profile and kept a withdrawn 4096 claim. Every figure here is
post-fusion (203 submits/token), both sides from one artefact each, and the table is quoted as the
**7-step pair**: ours 157.55 vs the reproduced reference 153.451.

## 1. Which two runs are paired

| | ours | reference |
| --- | --- | --- |
| artefact | `results/steady-census-submit.log` | `results/ref-profile-repro/report.json` |
| field | `submit us` per shape, one token | `native_execution.decode.profile`, `ms / 46` |
| protocol | one warmed token, submit-scope counters | 2 warm-ups + 5 trials, 46 replayed decode steps |
| wall | **157.55** ms/token (`steady-7step`, 6.3471 tok/s) | **153.451** ms/token (`median_decode_tps` 6.5167) |
| submit total | **141.231** (census's own full-precision sum) | **137.107** |
| residual | 16.32 | 16.34 |

The per-shape table comes from a **one-token census**, not from the `steady-fused2` 3+3 run. The
certified run is a different state and is *not* mixed in: `steady-fused2` is 158.021 with
`phases_ms.submit_ms` **141.688** (trials 141.688 / 141.865 / 141.565), i.e. a submit gap of
**+4.58** against the same reference. That is the same gap measured 0.46 ms apart in the submit
total; the per-shape attribution below belongs to the census pair, and the certified pair is quoted
only with its own number. Two protocols, two totals, both named.

The certified run's 16.33 residual also carries **13.89 ms `unclassified_ms`**, so "host at parity"
(section 3) is a statement about equal residuals, not a measured host breakdown.

## 2. The closed table

`us/call` is the per-call time; `ms` is `calls/token x us/call`. Reference `2560x4096` and
`2560x1024` each run on two device domains (`ROCKCHIP` and `ROCKCHIP:1`); their calls and times are
summed and the mean is domain-pooled, not a single-domain figure.

| shape (n x k) | calls/token | ours us/call | ref us/call | ours ms | ref ms | delta ms |
| --- | --: | --: | --: | --: | --: | --: |
| `18432x2560` | 32 | 1498.1 | 1521.0 | 47.94 | 48.67 | -0.73 |
| `12352x2560` | 24 | 1014.7 | 1023.0 | 24.35 | 24.55 | -0.20 |
| `2560x4096` | 96 | 403.4 | 352.3 | 38.73 | 33.83 | **+4.90** |
| `24576x2560` vs `24384x2560` | 10 | 2002.4 | 1967.8 | 20.02 | 19.68 | +0.35 |
| `10240x2560` | 8 | 835.9 | 849.2 | 6.69 | 6.79 | -0.11 |
| `2560x1024` | 32 | 102.3 | 100.2 | 3.27 | 3.21 | +0.07 |
| `2560x2560` vs `4480x2560` | 1 | 223.1 | 377.8 | 0.22 | 0.38 | -0.16 |
| **total** | **203** | | | **141.23** | **137.11** | **+4.12** |

Per-row `ms` are `calls x` the printed per-call time, so their sum (141.226) differs from the
census's own full-precision total (141.231) by 0.005 ms; the total row uses the census total. Against
the measured wall gap of **+4.10** (157.55 - 153.451) the submit decomposition accounts for
**+4.12**, i.e. it closes to 0.03 ms.

One row does all the damage: `2560x4096` is **+4.90 ms**; the other six rows sum to **-0.78 ms**.

Two rows are not identical shapes:

- `24576x2560` ours vs `24384x2560` reference;
- `2560x2560` ours vs `4480x2560` reference.

Both are the LM head: `10 x 24384 + 4480 = 248320` and `10 x 24576 + 2560 = 248320`, the model's
vocabulary width, so each side covers the same head with different piece widths. The last row is
**not cost-comparable** either (1.69x the time for 1.75x the bytes); it is kept only so the table has
all 203 calls/token rather than a silently pruned remainder, and it cannot move the total.

## 3. Host residual

| | ours | reference |
| --- | --: | --: |
| submit total | 141.231 | 137.107 |
| wall | 157.55 | 153.451 |
| residual (wall - submit) | **16.32** | **16.34** |

The two residuals agree to 0.02 ms, so the 4.1 ms gap is entirely submit-side **at this level of
decomposition**. This is not a host kernel breakdown: the certified run's residual contains 13.89 ms
it does not classify, and the census's wall is unusable (275.74 ms with tracing). The claim is that
no host bucket of the size needed (4.9 ms) is visible in the residual, not that every host
microsecond has been accounted for.

## 4. The one row, and what its fix actually buys

`2560x4096` is 96 calls/token, 27% of our submit total, and **+4.90 ms of the +4.12 ms gap**.

The fix is a split into two 2048-deep submits sharing one row scale. Its cost is now measured
**in-model**, not projected:

| quantity | value | nature |
| --- | --: | --- |
| shipped row, in-model | 403.4 us/call, 38.726 ms | measured (`steady-census-submit.log`) |
| split pair, all 96 tiles, in-model | **367.0 us/call, 35.232 ms** | measured (`k-split/census-split-all.log`) |
| submit total after the split | **137.741 ms** | measured (same log) |
| wall after the split | **154.06 ms** | **projected** (137.741 + 16.32 residual) |
| against 153.451 | **+0.61 ms** | **projected** |
| split pair, standalone ABBA | 442.7 us vs full 481.5 us | measured (`k-split/split-pair-time.log`) |

So the split's **ceiling is 3.49 ms**, not the 4.8 ms that a 176.7 us standalone half implied. That
figure does not reproduce: the logged standalone pair is 442.7 us against a full of 481.5 us
(ratio 0.919), and in-model the pair is 367.0 against 403.4 (ratio 0.910). The two ratios agree; the
old 176.7/353.4 pair has no artefact and is withdrawn.

The consequence is decisive: **the split alone cannot reach 153.** It leaves the row at
**+1.41 ms** against the reference (`35.232` vs `33.825`) while the other six rows are **-0.78**, so
the net after a perfect split is **+0.63 ms**. To match 153.451 the split pair would need
**360.4 us/call** (a further 6.6 us, 1.8%); to match 153.20 it would need **358.1 us** (8.9 us). The
reference reaches 352.3 us with a **single** 4096 submit, which is faster than our two-submit pair:
that single-submit gap (403.4 vs 352.3) is now the binding constraint, not the split.

The split is also not shipped because its in-model bitwise gate is INVALID with one layer
(`K_SPLIT_LAYERS={1}`). The cause is **not located**: the probe's earlier input-side claim was
withdrawn when the off arm's payload scale proved to be a different activation (0.0156404 vs
0.0155481, 487/4096 codes), so the comparison was invalid. The gate control, the bisect and the probe
are in `k-split-gate.md`; the gate log is `k-split/gate-split1.log`.

## 5. What this table does not say

- It is not a wall decomposition of the census run: the census wall is 275.74 ms because the trace
  inflates host and array work; its submit counters are valid, the wall is not.
- It does not join per-kernel names across trees. Only same-shape rows are compared, at submit
  scope, with the same call counts.
- It does not claim the reference is at its ceiling, and it does not mix the certified 158.021 run
  into the 7-step table.
