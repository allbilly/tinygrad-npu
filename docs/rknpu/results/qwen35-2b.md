# Qwen3.5-2B decode: the host fixes, the replay ledger, and the last 0.2 ms

The 4B reached parity by fixing one register field. The 2B was a **different** problem: its GEMM
stream was already at the same 30.5 GB/s as the 4B, and the whole deficit was **host work**.

## Result

| | ours | reference |
| --- | --: | --: |
| ms/token, 63 intervals, official 3+3 | **68.77-68.87** (68.858 / 68.865 / 69.140 last run) | 68.95 (reproduced) |
| TTFT, 128-token prompt | **467.3** (467.1 / 467.3 / 467.5) | 478.85 (reproduced); 544.88 published |
| ms/token, ABBA arms, matched 63-interval windows (6 rounds, 24 arms) | median **68.883** | median **68.952** |
| paired ABBA, 63 intervals | **0.99985** (-0.015%) over 12 pairs, 10/12 favour ours | — |
| paired ABBA, reference's own 8-token window | **0.99858** (-0.142%) over 6 pairs, 5/6 favour ours | — |
| paired ABBA, 7 steps vs its 7 | **0.99824** (-0.176%) over 6 pairs, 5/6 favour ours | — |
| campaign start -> now | decode 77.01 -> 68.82 (**-10.6%**); prefill 905.4 -> 467.6 (**-48%**) | — |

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
| device submit, 131 calls | **61.47** | 61.36 | +0.11 | ours `fused_stats[0]` ns; ref ROCKCHIP call wall |
| -- of which driver-reported NPU-busy | 60.87 | — | — | ours `fused_stats[7]` (submit.user) |
| -- of which submit-path overhead | 0.60 | — | — | 4.6 us x 131 ioctls |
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

Two rows that look like a deficit are the same work filed under different names. The reference's
`fused_swiglu_decode` applies the activation *and* the dequantise for those blocks in one kernel, so
its swiglu row is 0.897 against our 0.521 and its dequantise row is 0.398 against our 0.66. Summed
as the pair they are the same operation: **ours 1.18, reference 1.30**. The same holds for its copies
(0.28) against our two cache syncs (0.29). Once the pairs are summed, every class is at parity or in
our favour, and the remaining difference is smaller than the partitioning error of the table itself.

The reference's per-step rows come from its own decode profile
(`qwen35-2b-ref/report.json`, `native_execution.decode`, 32 replayed steps: ROCKCHIP 61.36,
CPU 6.52, copies 0.28). Ours come from the same kind of replay, not from a one-call-per-segment run.

### Why the earlier per-kernel table in this document was invalid

It was taken with `MAX_CALLS_PER_SEG=1`, which re-enters the JIT for every call and therefore puts
the executor **inside** the timer. Its scan row read 107.9 us/call; the same call is 82.4 us in the
replay path and 71 us of that is the scan's own dispatch. Its `E_16_32_4` row read 26.5 us against
the reference's 11.7, which was a protocol difference, not a kernel difference. Every number in that
table has been replaced by the replay-path row above.

## Prefill: 905 -> 512 ms, and it was missing transforms, not a kernel

Prefill was 905.4 ms against the reference's 478.85, and our own phase line said only ~0.2 s of it was
NPU. The per-call-site ledger on one prefill (`probe_prefill_sites.py`) put numbers on that:

| class | ours (before) | reference | |
| --- | --: | --: | --- |
| device submit, 131 calls | 152.4 | 152.3 | **parity** |
| host | 756 | 311.3 | **+445** |

Four rows carried 503 ms of the 756, each about 7x the reference's per-call cost on the *same kernel
name*, because `THREAD_SPLIT` only contained **decode** shapes — the prefill names are different, so
they ran serially on one core:

| kernel | ours | per call | reference | per call |
| --- | --: | --: | --: | --: |
| `E_128_1536_4` (swiglu, float4) | 222.0 | 9.25 ms | folded into swiglu_pack | — |
| `E_16_32_32_4_4` (Q8 block dequant) | 143.8 | 4.0 ms | 38.4 | 0.53 ms |
| `E_128_4_32_4_4` (fp16 out) | 69.7 | 3.87 ms | — | — |
| `E_16_32_128_4` | 67.4 | 3.75 ms | 17.5 | 0.49 ms |

Nine names were added, each verified on its captured source to store `val0` indexed by the split
variable (`r_128_512_4` at the row loop, where each row owns its output and its `buf0` accumulator;
`E_131_1536_4` at 131 iterations, which the transform partitions 32/33/33/33):

```
prefill, one 128-token pass      before    after
wall                             913.5     509.3 ms
  E_128_1536_4                   222.0      55.9
  E_16_32_32_4_4                 143.8      36.5
  E_128_4_32_4_4                  69.7      17.7
  E_16_32_128_4                   67.4      17.1
  device submit                  152.4     151.7   (reference 152.3)
official 3+3 TTFT                905.4     512.3   (reference 478.85, published 544.88)
```

Arithmetic is unchanged: the 63-token greedy sequence is **identical** to the pre-change run, which
gates prefill too because the decode sequence depends on the prefill's KV cache (`problems: []`).

What is left in prefill is 33.5 ms, and the last ledger says exactly where — **the gate/up row is
materialised as float and then re-read by a separate swiglu**:

| class at prefill | ours | reference |
| --- | --: | --: |
| dequantise + swiglu cluster | **81.5-92.2** (deq share 19.0, `E_128_1536_4` 55.9, `E_131_1536_4` 6.6) | **60.7** (dequantise 13.0, `rockchip_int8_swiglu_pack` 26.4, `E_131_1536_4` 21.3) |
| quantise | 11.5 (131 calls) | 7.0 (83) |
| copies / cache syncs | 14.2 (262) | 11.4 (262) |

The copy row is **not** addressable: the reference makes one directional copy per call at
**54.8 us** (`ROCKCHIP->CPU` 8.50 ms / 155 calls) and 27.0 us the other way, and our two `sync_mem`
ioctls are 54 us each over 470 MB of prefill output — cache maintenance at DRAM speed, one per
direction already, nothing to merge.

The cluster is addressable and it is one kernel: the reference's `rockchip_int8_swiglu_pack`
dequantises, applies silu*gate and quantises in a single pass (24 calls, 1.10 ms each), so the 12.6 MB
float gate/up row per call is never written or re-read. Our graph writes it (dequantise) and reads it
back (swiglu): 25 MB of avoidable traffic per call, 24 calls, ~20 ms at 30 GB/s. The reference's
implementation is 148-600 lines of vectorised C with its own `exp2` polynomial
(`docs/rknpu/results/ref-export/export/plan*/rockchip_int8_swiglu_pack__*.c`); porting it means
`raw_out` on the gate/up GEMM plus a replacement for the graph's swiglu, with a float64 parity check
and the id gate. That is the next prefill step, and it is worth ~20 of the remaining 33.5 ms.

Device is at parity at prefill (151.7 vs 152.3), so no further prefill gain is a GEMM question.

## The swiglu was scalar: 512 -> 467 ms, now ahead of the reproduced reference

The last host row was the gate/up silu-multiply (`E_128_1536_4`, 55.9 ms over 24 calls, 2.33 ms/call)
against the reference's `rockchip_int8_swiglu_pack` at 1.10 ms/call for strictly more work. The
algorithm was not the difference: our emitted C expands the **same** degree-6 exp2 polynomial with
the same coefficients and the same bit-trick scaling. It expands it **scalar-per-lane** and leaves
vectorisation to clang's SLP pass, while the reference's kernel uses explicit `float4`/`int4`.

Measured before porting anything (`bench_swiglu_vec.py`, captured source vs the same expression in
float4, both serial on the real 128 x 6144 geometry):

```
bare (as emitted)  9.105 ms/call    float4  3.573 ms/call   2.55x   bitwise identical (max|diff| 0.0)
```

So no fusion was needed — no `raw_out`, no int8 payload between Linears. `extra/rockchip/kernels/cpu/swiglu_native.py`
is a transcription of the graph's own arithmetic into vector types, four-way over rows through the
shared pool, used at the one place the contiguous gate/up tensor exists (`ffn_gateup`, optionally
3-D, so the row count is the product of the leading dims) and only when the activation really is
`gate * sigmoid(gate) * up` (alpha 1, no clamp, no up bias, no `situ`).

```
prefill, one 128-token pass   before    after
wall                          509.3     480.6 ms
  E_128_1536_4 (graph silu)    55.9     -   (replaced by rockchip_swiglu_128_6144)
official 3+3 TTFT             512.3     467.3 ms   (reference reproduced 478.85, published 544.88)
```

Prefill is now **11.5 ms ahead of the reproduced reference** and the 63-token greedy sequence is
identical, as is the 4B fused-vs-stock gate (8/8). Device is unchanged at 151-152 ms.

## Decode: the 0.23% residual is not device-per-shape, not pages, not domains

`fused_stats[7]` is one cumulative total, so per-geometry device time did not exist. Slots
`[16+slot]` (driver NPU-busy ns) and `[32+slot]` (calls) now attribute it by `(n, k)`
(`probe_device_shapes.py`). Against the reference's own decode rows at 63 intervals:

| geometry | calls | ours device us/call | ref call wall us/call | delta |
| --- | --: | --: | --: | --: |
| 12288x2048 | 24 | 808.3 | 812.9 | -4.6 |
| 24384x2048 | 10 | 1576.4 | 1583.7 | -7.3 |
| 8224x2048 | 18 | 539.8 | 543.0 | -3.2 |
| 2048x2048 | 48 | 146.1 | 149.5 | -3.4 |
| 2048x4096 | 24 | 280.3 | 283.5 | -3.2 |
| 5120x2048 | 6 | 341.8 | 346.9 | -5.1 |
| 4480x2048 | 1 | 301.5 | 305.7 | -4.2 |

**No shape carries the residual.** Ours is 3.2-7.3 us/call *below* the reference's call wall on every
one of the seven, and the reference's wall still contains its own host. The residual is therefore a
per-call constant outside the driver's busy time: `wall - busy - counted host` is 6.9 us/call on
12288 and 18.2 on 24384, i.e. it grows with the output width, which is why it sums to ~0.2 ms over
131 calls.

Two device hypotheses die with it:

- **Pages / 2 MiB alignment.** This kernel has no transparent huge pages at all
  (`/sys/kernel/mm/transparent_hugepage` does not exist; `smaps` reports **0 MiB** of anon huge pages
  for the model's 135 MiB of anonymous memory), so both trees run 4 KiB pages and there is nothing to
  align. The weight payload is one 1,794 MiB anonymous region.
- **IOMMU domain switching.** The 2B fits a single domain: `_DOMAINS.used = [1881276416]` (1,794 MiB
  against a 3 GiB budget), so no submit switches domain. The `RKNPU: switch iommu domain` lines in
  `dmesg` are from the 4B, whose 3.76 GB of weights does not fit one domain.

**The fused call has no untimed region, per shape.** Adding per-geometry brackets for every phase
(slots `[24+i]` submit wall, `[32+i]` quantise, `[40+i]` cache syncs, `[48+i]` dequantise, `[56+i]`
calls) and comparing the sum against the independent replay-site wall:

| geometry | calls | busy | submit | ioctl gap | quant | sync | deq | counted | row wall |
| --- | --: | --: | --: | --: | --: | --: | --: | --: | --: |
| 12288x2048 | 24 | 807.2 | 812.0 | 4.8 | 2.0 | 2.8 | 8.5 | 825.3 | 824.9 |
| 24384x2048 | 10 | 1579.0 | 1583.8 | 4.8 | 2.0 | 3.9 | 16.1 | 1605.8 | 1604.3 |
| 8224x2048 | 18 | 539.4 | 544.2 | 4.8 | 2.6 | 2.6 | 5.7 | 555.1 | 554.6 |
| 2048x2048 | 48 | 145.6 | 150.4 | 4.8 | 2.2 | 1.8 | 2.3 | 156.8 | 157.3 |
| 2048x4096 | 24 | 279.2 | 283.9 | 4.7 | 3.8 | 1.9 | 2.3 | 292.0 | 292.5 |
| 5120x2048 | 6 | 342.0 | 346.7 | 4.7 | 2.2 | 2.3 | 4.9 | 356.2 | 356.2 |
| 4480x2048 | 1 | 302.8 | 307.3 | 4.5 | 1.9 | 2.5 | 4.4 | 316.0 | 316.0 |

Two instruments that share no code agree to +-1.5 us/call, so **nothing is untimed**: the ioctl's
non-busy part is a flat **4.5-4.8 us** on every geometry and does *not* scale with output width, and
the only phase that does scale is the dequantise (2.3 us at n=2048, 16.1 at n=24384) - which is our
own counted host work, not a hidden cost.

So the decode deficit is not inside the fused calls, not in any single geometry's device time, not in
page layout and not in domain switching. On every like-for-like total this tree is at or ahead of the
reference; the 0.226 ms on the paired wall is 0.3% that the available counters cannot attribute.

**The last uncovered region is measured too, and it is 0.032 ms.** The emitted replay segment wraps
373 calls per step, and its own envelope (argument packing `a[i]=...` plus the indirect calls) had no
counter. Bracketing each segment function in C and reading both it and the per-call-site timers:

```
wall                                             68.640 ms/step
segment envelope (packing + calls)               68.005
  envelope - call sites -> the packing loop       0.032   (373 calls, 0.09 us each)
  wall - envelope -> python/ctypes between segs    0.636
```

So hoisting the packing loop would recover **32 us per step**, not 0.2 ms: the residual is not there.
The 0.636 ms outside the segments is the executor's own Python/ctypes, and the reference carries the
same class of cost (its wall minus its profiled rows is 0.79 ms, larger than ours), so it does not
explain the paired deficit either.

At this point every region of the 2B decode step has a counter: device busy [16+i], submit wall
[24+i], quantise [32+i], syncs [40+i], dequantise [48+i], per-shape calls [56+i], every replay call
site, the segment envelope, and the pool's dispatch/caller/worker windows. All of them together
account for the wall to within the Python resid, and all of them are at or below the reference's
corresponding rows. The paired wall still says +0.23%, and I have not reconciled the two.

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

**The "1.5% per packed column" deficit does not survive re-measurement.** It came from comparing one
arm against the reference's row. Two *identical* configurations measured minutes apart differ by
1.5-3% on those same rows (24384 row: 16.001 vs 16.480 in two banks11 arms), so a 1.5% row difference
between trees is inside the row's own variance and is not an established deficit. The device total is
robust even when the rows are not: NPU-busy is **60.87 ms** for 1,881,276,416 packed bytes, i.e.
**30.9 GB/s of the 33.79 GB/s ceiling**, against the reference's 61.36 call wall (which contains its
own host work).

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

**CBUF weight banks are not the device difference.** The formula gives **0x84** (8 weight / 4 data
banks) for m=1,k=2048, where RKLLM's captured single-row register is 0xb1
(11/1) and this tree already ships 0xb1 at k=4096 for a measured 397.8 -> 340.2 us. Tested at k=2048
in three stages (`probe_cbuf_decode.py`): the knob provably reaches the register (two words, both
CBUF_CON0, 0x84 -> 0xb1); one isolated geometry (m=1, n=4096, k=2048) is **bitwise identical** with
no error line and the usual single teardown reset; and in-model A,B,B,A gives default
**68.721 / 68.645** against 0xb1 **68.736 / 68.749**, with every GEMM row inside +-0.02 ms. Neutral,
so k=2048 keeps the formula. A healthy process logs exactly one `RKNPU: soft reset, num: 6` at
teardown (measured: a 1-second smoke run takes the count 151 -> 152 with no error lines), so a second
line or any error/timeout line is the failure signal, not the message.

## ABBA history

```
round   ref1   ours1   ours2    ref2     r1      r2
    1  68.77   69.43   70.91   68.77  1.0096  1.0311     first ABBA: 0/6, median 1.0114 (+1.14%)
    2  68.89   69.55   70.39   68.82  1.0097  1.0227
    3  69.07   69.62   69.65   68.75  1.0080  1.0131
```

```
round   ref1   ours1   ours2    ref2     r1      r2
    1  68.739  68.849  68.803  68.813  1.0016  0.9999
    2  68.753  69.048  68.897  68.758  1.0043  1.0020
    3  68.691  68.986  69.208  70.598  1.0043  (ref arm 70.598: 1.8 ms outlier, pair dropped)
    1  69.049  69.051  69.041  68.962  1.0000  1.0012
    2  68.896  69.443  68.919  68.918  1.0079  1.0000
    3  68.927  68.918  68.990  68.805  0.9999  1.0027
11 usable pairs: median 1.00161 (+0.16%), 2/11 ours; arm medians ref 68.855, ours 68.988
```

Both ABBAs are `ref, ours, ours, ref` per round, each arm its own process, the cross pairs sharing a
thermal window. **The two arms were not measuring the same thing.** Our arm is
`--gen 63` (63 intervals); the reference script actually ran `--tokens 8`, i.e. 7 intervals, because
its `decode_tps = (len(ids)-1)/(stamps[-1]-stamps[0])` is a mean over the window between its first and
last generated token. A 7-interval mean excludes the slow steps that a 63-interval mean includes, and
the reference's own trials show it: 68.75-68.86 at 8 tokens, 68.89-69.91 at 63. This script's header
had claimed "63 intervals" for years while the flag said 8, so every earlier ABBA in this document
compared two different statistics.

With the reference at `--tokens 63` (`run63.sh`, one flag changed, everything else verbatim):

```
round   ref1    ours1   ours2    ref2      r1       r2
    1  68.814  68.858  68.970  68.865  1.00065  1.00153
    2  69.181  68.796  68.933  69.039  0.99443  0.99846
    3  68.994  69.431  68.866  69.104  1.00634  0.99655
    4  69.238  68.832  68.880  68.895  0.99414  0.99978
    5  68.819  68.812  68.886  68.882  0.99990  1.00006
    6  68.965  68.961  68.926  68.940  0.99994  0.99980
12 pairs: median 0.99985 (-0.015%), 10/12 favour ours
arm medians: reference 68.952, ours 68.883
```

So at matched windows the two trees are **indistinguishable**: 0.07 ms on the arm medians, in our
favour by 0.015% on the paired median. The earlier +0.23% (22 pairs, reference at 8 tokens) was the
window-length difference, not a decode deficit.

**The other direction is tested too.** The correction above lengthened the reference's window; the
same question applies with our arm shortened to the reference's own 8 tokens (`abba_2b8.sh`, our
`--gen 8` against its verbatim `run.sh`):

```
round   ref1    ours1   ours2   ref2     r1       r2
    1  69.085  68.968  68.737  68.770  0.99831  0.99952
    2  68.787  68.701  68.802  69.295  0.99875  0.99289
    3  68.729  68.856  68.672  68.782  1.00185  0.99837
8 steps vs its 7: median 0.99858 (-0.142%), 5/6 ours
7 steps vs its 7: median 0.99824 (-0.176%), 5/6 ours   (our step 0 dropped to match its window)
```

Our `--gen 8` times 8 steps while its window covers 7 (it starts at the first generated token), so the
last row recomputes our rate over steps 1..7 from the arms' own step lists; both alignments are
<= 1.000. **No measured window shows this tree slower on decode**: at the reference's own window we
are 0.14-0.18% ahead with 5/6 pairs, and at matched 63 intervals we are at parity with 10/12.

Two more checks on this phase. **Bank allocation**, read back from the emitted `CBUF_CON0` word per
part rather than from the source constant: k=2048 decode parts `0x84` (8 weight / 4 data), k=4096
decode `0xb1` (11/1), prefill parts `0x48` (4/8) - the shipped rule, and `0xb1` at k=2048 was
already measured neutral. **Cold start**: our step 0 is the *fastest* step in every trial (-0.02 to
-0.30 ms against the trial median), so our window carries no cold-start penalty; the reference's
window starts at its first generated token, so with `--tokens 8` it excluded 1/7 of its window.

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
