# Qwen3.5-2B decode: the host fixes, the replay ledger, and the last 0.2 ms

The 4B reached parity by fixing one register field. The 2B was a **different** problem: its GEMM
stream was already at the same 30.5 GB/s as the 4B, and the whole deficit was **host work**.

## Result

| | ours | reference |
| --- | --: | --: |
| ms/token, 63 intervals, official 3+3 | **68.772** (68.795 / 68.763 / 68.772) | 68.95 (reproduced) |
| ms/token, ABBA arms (3 rounds) | median 68.94 (68.80-69.21) | median 68.75 (68.69-68.81) |
| paired ABBA, ours/reference | **1.0020** (+0.20%), 1/5 pairs favour ours | — |
| campaign start -> now | 77.01 -> 68.77 (**-10.7%**) | — |

Protocol for both arms: 128-token prompt, 63 decode intervals, context 512, pinned clocks (NPU 1 GHz,
DDR 2112 MHz, CPU4/6 2256000), affinity [4,5,6,7], 2 warm-ups + 3 measured trials. The reference is
`docs/rknpu/results/qwen35-2b-ref/run.sh`; ours is `bench_replay_c.py` with `--expect-submits 131`.
The reference's own trial spread in these arms is 0.12 ms; ours is 0.41 ms, so a single-tree median
cannot decide the last 0.2 ms — only the paired ratio can, and it says +0.20%.

## The replay-path ledger (this is the one to trust)

Per step, from counters inside the code that runs: the fused C's own `fused_stats`, `librkpool`'s
dispatch accounting, and a per-call-site timer inside the emitted replay program
(`extra/rockchip/probe_replay_sites.py`, `probe_fused_decode.py`, `probe_pool_account.py`). Wall 68.64.

| class | ours | reference | delta | provenance |
| --- | --: | --: | --: | --- |
| device submit, 131 calls | **61.58** | 61.36 | +0.22 | ours `fused_stats[0]` ns; ref ROCKCHIP call wall |
| quantise | 0.33 | 0.25 | +0.08 | ours `fused_stats[4]`; ref `rockchip_quantize` |
| dequantise | 0.66 | 0.40 | +0.26 | ours `fused_stats[6]`; ref `rockchip_dequantize` |
| cache syncs (262 ioctls) / copies | 0.29 | 0.28 | +0.01 | ours `fused_stats[5]`; ref copy rows |
| scan, 18 calls | 1.48 | 1.61 | -0.13 | ours replay site; ref profile row |
| attention, 6 calls | 0.39 | 0.51 | -0.12 | " |
| swiglu pack, 24 | 0.52 | 0.90 | -0.38 | " |
| `E_512_4`, 128 vs 110 | 0.53 | 0.68 | -0.15 | " |
| `E_16_32_4`, 36 | 0.39 | 0.43 | -0.04 | " |
| `r_16_32_4`, 54 | 0.44 | 0.40 | +0.04 | " |
| `E_62080_4`, 1 | 0.40 | 0.37 | +0.03 | " |
| `E_6144_4`, 18 | 0.31 | 0.23 | +0.08 | " |
| other CPU kernels | 0.67 | 0.65 | +0.02 | " |
| outside every replay call site | 0.66 | 0.79 (residual) | -0.13 | ours measured; ref = wall - profiled |

Profiled total: **ours 67.98, reference 68.16**. The two are 0.18 ms apart with opposite signs in
different rows, and the reference's device column contains its own host work while ours does not, so
the classification uncertainty (+-0.6) is larger than the difference. **The ledgers cannot resolve
the last 0.2 ms; the paired wall can, and it does.**

The reference's per-step rows come from its own decode profile
(`qwen35-2b-ref/report.json`, `native_execution.decode`, 32 replayed steps: ROCKCHIP 61.36,
CPU 6.52, copies 0.28). Ours come from the same kind of replay, not from a one-call-per-segment run.

### Why the earlier per-kernel table in this document was invalid

It was taken with `MAX_CALLS_PER_SEG=1`, which re-enters the JIT for every call and therefore puts
the executor **inside** the timer. Its scan row read 107.9 us/call; the same call is 82.4 us in the
replay path and 71 us of that is the scan's own dispatch. Its `E_16_32_4` row read 26.5 us against
the reference's 11.7, which was a protocol difference, not a kernel difference. Every number in that
table has been replaced by the replay-path row above.

## The three host fixes, all verified

1. **Attention was not using the fused kernel at all.** `attn_native` baked `H=16, KVH=4, D=256`
   into `attn.c`, so the 2B's `(8,2,256)` fell back to a decomposed path: two dynamic-shape reduces
   costing **3.71 ms** against the reference's fused kernel at **0.51**. Parameterized the three
   constants per geometry; kernel checked against a float64 reference at **6-9e-08** for both
   geometries. **-3.80 ms** (73.21).
2. **`E_16_32_4` and `E_512_4`** were not in `THREAD_SPLIT`. Both write disjoint outputs. Added:
   **-2.23 ms** (70.98). A third, `E_64_32_64_4`, added **-0.77 ms** (70.21); `E_16_32_4` split at
   loop 1 rather than loop 0 gave 70.13.
3. **Packed-Q8 embedding** (`embedding_native.py`): the shipped `nn.Embedding` path is tinygrad's
   O(vocabulary) `_embedding_fwd`, 1.25 ms/token by the census. The new kernel reads the
   checkpoint's Q8_0 bytes directly, writes only the requested rows, is bitwise identical to the old
   path, and removes `E_64_32_64_4` from the graph. **-0.60 ms** (69.53).

Plus the replay's C-entry cache (resolve each of the 131 entry points once per plan instead of
`getattr` + `restype` per call): **69.53 -> 69.42**, and the 70.37 outlier disappeared.

## The head tiling: 24576 -> 24384

The lm_head (248320 columns) is the only layer wider than `TILE`, and `TILE=24576` is exactly
3 x 8192, the per-core prefill width. The reference tiles at **24384** (3 x 8128): same bytes, and its
rows are faster — 15.81 vs 16.245 ms for the ten wide tiles and 0.310 vs 0.191 ms for the tail, i.e.
16.12 vs 16.436 ms/step for the head. `TILE = 24384` (`npu_linear.py`, 24384 % 32 == 0) measures
**16.043 + 0.320 = 16.363**, a **-0.07 ms/step** gain in the replay probe and **-0.19 ms** on the
official 69-protocol (68.965 -> 68.772 with identical greedy ids).

The tiling is not the whole story: per packed column the reference is still 1.5% faster at the same
tiling (64.8 vs 65.8 ns), and the same 1.5-2% appears on every GEMM shape while the packed weight
bytes are identical (1,881,276,416). That is a device-side DRAM-efficiency difference on the same
shapes, not a kernel or graph difference, and it is the largest identified remaining item (~0.9 ms
if fully closed). No mechanism for it has been found.

## What the ledger closed (each was a hypothesis, each is now measured)

**The scan is not the gap.** Its C entry is 82.4 us/call in-model (18 calls, 1.48 ms/step) against
the reference's 1.61 — ours is *faster*. `recurrent.c` is byte-identical (491 lines, empty diff).

**Ablating the scan overstates it by 2x.** The stub (zeros out, state untouched) saves 3.16 ms/step
(`probe_scan_ablate.py`) while the scan's own wall is 1.48, because removing it also removes its
share of DRAM traffic and the interference that costs the neighbouring NPU submits. Ablation is a
bound on "what would the step save", never a component's cost.

**The pool's dispatch is not the problem, and its 95x was an affinity bug.** `rkpool` reports 242
dispatches per step; the mean dispatch is 13.0 us, the scan's own is 71 us, and an empty dispatch is
77 us. The 6598 ms step that made the pool look broken was `AttentionPool.__enter__` narrowing the
*main thread* to CPU4: `cpu4 pin only` reproduces 6578 ms, and with that narrowing removed the pool
and rkpool are indistinguishable (69.2 vs 69.0).

**Decode spin is neutral.** Keeping the helpers spinning instead of parked on `wfe` measured
1.0006x and 1.0014x in an in-process A/B (`ab_pool_spin.py`) and cost +8 C per arm. The reference's
`ONPU_GDN_DECODE_SPIN` has no counterpart win here; reverted.

**The cache syncs are cheap.** Two `sync_mem` ioctls per fused call, 262 per step, **0.29 ms** total
(1.15 us each, `fused_stats[5]`).

**A four-way dequantise is a loss at decode.** The loop is 5.0 us per call on one core and a pool
dispatch costs ~10.5 us: enabling the pool with a column split measured dequantise 0.66 -> 0.77 ms
and pool total 3.09 -> 3.70 ms/step (wall 68.58 -> 68.89). The single-core loop is the floor at
0.72 ns/element.

## ABBA history

```
round   ref1   ours1   ours2    ref2     r1      r2
    1  68.77   69.43   70.91   68.77  1.0096  1.0311     first ABBA: 0/6, median 1.0114 (+1.14%)
    2  68.89   69.55   70.39   68.82  1.0097  1.0227
    3  69.07   69.62   69.65   68.75  1.0080  1.0131
```

```
round   ref1   ours1   ours2    ref2     r1      r2
    1  68.739  68.849  68.803  68.813  1.0016  0.9999     final ABBA: 5 usable pairs, median 1.0020
    2  68.753  69.048  68.897  68.758  1.0043  1.0020
    3  68.691  68.986  69.208  70.598  1.0043  (ref arm 70.598 excluded: 1.8 ms outlier)
cross pairs: 1/5 ours faster; median ratio 1.0020 (+0.20%)
```

Both ABBAs are `ref, ours, ours, ref` per round, each arm its own process, the cross pairs sharing a
thermal window. The first ABBA is the campaign's reference point; the second is this tree. **The gap
went from +1.14% to +0.20%, which is the reference's own trial spread (0.12 ms).** It is not a
demonstrated win, and it is not a measured loss beyond that spread.

## Negative results

| tried | result |
| --- | --: |
| `--embd` (hoisted row lookup) | **81.10** ms, +10.9: the replay path loses more than the mask costs |
| pointer cache for 131 replay inputs | arr 0.51 -> 0.34 ms, wall unchanged |
| `MAX_CALLS_PER_SEG` 64 -> 512 | neutral |
| TRACE-counter gating | neutral |
| explicit NEON dequantise (clang already vectorizes) | 69.48 vs 69.36, bitwise identical |
| pointer/segment/trace changes | all neutral, reverted |
| `AttentionPool` scan dispatch | 95x slower via its CPU4 pin; neutral without the pin |
| decode spin (helpers never park) | +0.10%, +8 C |
| 4-way column-split decode dequantise | dequantise 0.66 -> 0.77, pool 3.09 -> 3.70 |

## Reproduce

```
# ours, official protocol
PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/bench_replay_c.py \
  --ckpt .../Qwen3.5-2B/Qwen3.5-2B-Q8_0.gguf --npu --prompt 128 --gen 63 --context 512 \
  --warmups 3 --runs 3 --expect-submits 131 --out docs/rknpu/results/<name>

# the ledger
... probe_replay_sites.py <gguf> 10        # per-kernel, per-call-site, inside the replay
... probe_fused_decode.py <gguf> 12        # submit / quantise / syncs / dequantise / pool / rest
... probe_pool_account.py <gguf> 10        # rkpool dispatch, caller and worker windows

# the reference, and the paired test
bash docs/rknpu/results/qwen35-2b-ref/run.sh 3
bash extra/rockchip/abba_2b.sh             # ref, ours, ours, ref x 3 rounds
```

Gates: 4B fused-vs-stock greedy **16/16 identical** at `TILE=24384`
(`decode_gate.py --greedy --steps 16 --tokens 64`, then `--stock` with the same `--dir`); the 2B's
63-token greedy sequence is identical to the pre-tiling run.
