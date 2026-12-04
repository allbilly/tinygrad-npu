# The dual pack rewrite: built, bitwise, slower — rejected

`loop_dual` was the plan's answer to the pack's in-model overhead: one scan of the 6144-wide
activation taking both down groups' row maxima, writing **two payloads** (each with its own header and
its own `k`-wide row stride), so the narrow block runs **one** pooled dispatch instead of two. The
layout argument held — separate regions mean every existing reader keeps stride = its own `k`. The
performance argument did not.

Everything below is measured on this tree, `DEV=CPU`, clocks pinned (NPU 1 GHz min = max, DDR
2112 MHz, CPU6 `performance` at 2256000).

## 1. The unit gate: bitwise on both payloads

`extra/rockchip/check_pack_dual.py` compiles the emitted `loop_dual` against the two single-group
`loop_batch4` builds the model ships, on the model's geometry (`rows=128 half=6144 pw=4096
blocked=True separate=False`, groups `(0,4096)` and `(4096,2048)`):

```
geometry rows=128 half=6144 pw=4096 blocked=True groups (0, 4096) + (4096, 2048) header=512
group 0 payload 524800 B: headers+524288 codes identical = True
group 1 payload 262656 B: headers+262144 codes identical = True
bytes differing: group 0 0/524800  group 1 0/262656
negative control (group 1 window shifted by -4 columns) differs = True
VERDICT: BITWISE
pooled group 0 == serial = True  pooled group 1 == serial = True
pooled dual == serial dual = True
```

The negative control is live: a group-1 pack over a window one column group early differs, so the
comparison can fail. The dual writer is correct and is exactly two single packs' output.

## 2. The timing gate: one dispatch is not cheaper than two

Same buffers, four row bands, real `rkq_dispatch` pool, best of 40:

| form | run 1 | run 2 | ns/element (run 1) |
| --- | --: | --: | --: |
| group 0 alone (`k=4096`) | 0.671 | — | 1.28 |
| group 1 alone (`k=2048`) | 0.327 | — | 1.25 |
| **shipped pair = two dispatches** | **0.997** | 3.838 | — |
| **dual = one dispatch** | **1.102** | 4.812 | 1.40 |
| dual / shipped pair | **1.1047x** | 1.2536x | |

Both runs agree on the sign; the absolute times are not stable across processes (load average 2.16,
66.5 °C, `kswapd0` active on the second run), so only the paired ratio within a run is quoted. The two
single-group dispatches cost ~1.0 ms for the whole block, and the dual — which does the same
arithmetic and writes the same bytes — costs 10-25% more.

Cause: `loop_dual`'s scratch is `4 rows x 6144 columns` = 98 KB, past this core's L1, while the two
single packs use 64 KB and 32 KB. Four-row batching over the longer scan thrashes the scratch that the
`loop_batch4` form keeps resident. The second dispatch is not the cost; the arithmetic is, and the
dual makes it worse.

**Verdict: rejected.** The plan's own step-2 stop condition ("if it is not faster, the rewrite has no
prize") fired. No wiring was done; `params[19]`, the second-payload binding and the group-1 skip are
not in the tree.

## 3. What the class counters say about the pack as shipped

`extra/rockchip/probe_pack_classes.py` reads the four classes the fused call always accumulates
(`stats[4]` quantise, `[5]` syncs, `[6]` dequantise, `[0]` submit ioctl), with `SITE_TIMING` off, one
128-token prefill, two warm-ups, three trials. Same process per arm, so this is an arm comparison,
not a thermal one; the eager harness runs ~145 ms above the replay row, so these are class deltas,
not the row's per-layer table.

| class | pack off | pack on | delta |
| --- | --: | --: | --: |
| quantise (the pack when on) | 21.9 | 47.0 | **+25.1** |
| syncs | 21.7 | 32.4 | **+10.7** |
| dequantise | 69.7 | 54.1 | **−15.7** |
| submit (device) | 238.8 | 230.4 | −8.4 |
| wall | 507.1-507.9 | 525.8-526.3 | **+18.5** |
| fused calls | 297 | 297 | 0 |

The pack removes **only 15.7 ms** of dequantise over the prefill, not the ~1.15 ms/block the
subtraction had assumed, and it pays +25.1 ms of its own arithmetic and +10.7 ms of payload sync for
it. In this harness it is a ~19 ms loss. In the replay harness (`abba-pack4-lane3`, the row's own
form) it is a 5.40 ms win, 3/3. **The sign of this change depends on the harness**, so it cannot be
quoted as a per-layer saving either way.

## 4. Consequences for the L1 row

* L1 is still **10.35 ms against 8.69** (+1.65). Nothing in this work changed the row.
* The pack's whole-row effect is ~1% (5.40 ms of 526), i.e. **~0.15 ms/layer at best**, and its
  one-block estimate (−0.51 ms) is below the identical-arms control spread of the harness that
  produced it (0.9959x = 2.2 ms). It is not a lever for a 1.65 ms gap.
* The remaining host classes are dequantise 1.99 ms/layer, quantise 0.63, syncs 0.62 (whole-prefill
  totals ÷ 35). Removing the dequantise of qkv/o and down is the only structural change left that
  targets them; the dual pack does not.

## Files

* `extra/rockchip/check_pack_dual.py` — bitwise + timing gate for the dual writer.
* `extra/rockchip/probe_pack_classes.py` — class counters per arm, no site timer.
* `extra/rockchip/kernels/cpu/ffn_pack_native.py` — `loop_dual` (correct and bitwise, unused).
* Raw logs: `docs/rknpu/results/pack-classes/off.log`, `off2.log`, `on.log`.
