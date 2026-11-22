# Large delta rows, one by one: source and measured decomposition

> **All "ours" figures below are pre-fusion captures** (283/259 submits, 173-176 ms instrumented
> walls). The shipped tree is **203 submits/token** at **151.789 ms/token** (matched 2+5). The
> `ffn_down 2560x4096` row that this document was built around is now **0.52 ms ahead** of the
> reference (346.9 us in-model vs 352.3), not +4.90: it ran at CBUF `0x48` instead of `0xb1`
> (`single-submit-4096.md`, M163/M164). Read every "+4.90" below as the pre-fix reading it is; the
> per-kernel rows remain valid as readings of their own captures.

Ours: four gated captures of the same workload. Three of them (`fast3`, `split3`, `chained`) carry
283 submits / 801 tasks in the fast state (`cal` 5.37-5.38) with the memory gate passing on both
sides; the `qkv` capture is structurally different (259 submits / 729 tasks) and read `cal 6.49`
(contended), so its wall is unusable:

| capture | wall | mem gate | temp | rows | note |
| --- | --: | --- | --- | --: | --- |
| `decode-kernels-fast3` | 176.38 | 18.5 -> 18.1 | 64.7 C | 56 | before the attention change; the only capture with elementwise and reduce rows |
| `decode-kernels-split3` | 173.19 | 18.4 -> 18.4 | 61.0 -> 61.9 C | 26 | after |
| `decode-kernels-chained` | 174.34 | 18.9 -> 18.8 | 61 -> 63 C | 26 | after, one pass later |
| `decode-kernels-qkv` | (493.68, unusable) | 18.5 -> 18.7 | 61.0 -> 61.9 C | 24 | **qkv+gate fused: 259 submits, 729 tasks**; `cal` 5.38 -> 6.49 |

The `fast state` label above refers to the memory probe, which was later shown to measure the
harness's own churn rather than a host state (M116). The capture level is set by the CPU cluster
the process runs on, and all four captures ran on an A76; the shipped wall at that level is
**167.3 ms** pinned (M118), and the 173-176 totals carry each capture's own instrument loop.

**The two post-change captures do not carry the full row set.** `decode-kernels-split3` and
`decode-kernels-chained` each have 26 rows and **zero** `elementwise` and **zero** `reduce` rows —
their `class_ms` holds only fused INT8 Linear, GDN scan, attention, other and replay copy/fill — while
`decode-kernels-fast3` has 56 rows over all seven classes (elementwise 22 rows, reduce 8). The
capture joins a PROGRAM's source to what the compiler saw, so a transformed source no longer matches
and those rows are dropped. Per-class numbers therefore come from `fast3`; the only classes a
post-change capture retains for comparison are attention (`split3`) and GDN scan (`split3`, `chained`).
Those two rows also move between the post-change captures (attention 0.898 vs 0.901, scan 4.514 vs
4.448) with no code change between them, so a class row is a per-capture reading and not a stable
per-token cost.

The fused `qkv` capture is structurally different, not just noisier: `rockchip_linear_1_4096_2560`
and `rockchip_linear_1_8192_2560` are replaced by one `rockchip_linear_1_12288_2560` (21 + 3 calls),
which is the reference's own qkv+gate width, and submits fall 283 -> 259. It also drops
`E_262144_4` along with the rest of the elementwise class. Its wall is unusable (`cal 6.49`,
contended), so the -0.71 ms recorded for this fusion still has no clean wall here.

**The same row loss is why the attention change has no wall number.** In `split3` the attention kernel
is present and reads **0.898 ms for 8 calls** (`rockchip_attn_1_512`), but there is no `E_262144_4`
row to subtract from; in `fast3` the same kernel reads 2.465 ms and the cast row 2.052 ms. The
post-change attention reading is not stable across captures either: `chained`, the same code one pass
later, reads 0.901, and `decode-kernels-fallback` reads 0.983.

**Capture-to-capture spread is ~2.8 ms** (173.19-176.38), and the attention change is projected at
-3.2 ms (2.052 + 1.200) from the kernel-level numbers, which is the same order as the spread, so the
wall does not resolve it: 173.19 flatters the projection and 176.38 erases it. A wall claim needs an
interleaved ABBA, which the memory gate has not permitted (`1/6` valid pairs the one time it ran,
`attn-port/ab-fp16.log`; every other attempt refused at 5.8-8.9 GB/s). The kernel-level numbers do
stand on their own captures: 2.465 -> 0.898 ms, and the 2.052 ms cast kernel absent afterwards.

| row | ours | ref | delta | status |
| --- | --: | --: | --: | --- |
| device `ffn_down` 2560x4096 | 39.68 | 33.96 | **+5.72** (pre-fusion; pre-fix 403.4) | superseded: 403.4 vs 352.3 us, `decomposition-inmodel.md` |
| elementwise family | 13.73 | 8.34 | **+5.39** | decomposed, split measured per kernel, reach unknown |
| attention (post-change, kernel-level) | 0.898 | 0.45 | +0.45 | open: wall unresolved |
| GDN scan | 5.94 | 4.16 | +1.78 | open, identical source |
| reduce family | 2.54 | 0.79 | +1.74 | decomposed, split measured |
| fused wrapper host | 3.43 | 1.64 | +1.79 | decomposed, not the lever |

---

## 1. `ffn_down` 2560x4096 — pre-fusion +5.72; current +4.901, attributed to the row

32 Linears per token (`ssm_out` x24, `attn_output` x8) of shape `(2560, 9216)`. `K_TILE = 4096` is a
hard CBUF limit, so each Linear is **three K-tiles** -- 4096, 4096, 1024 -- and 32 x 3 = **96 submits**
of the `1_2560_4096` kernel. Each submit covers the full 2560 columns with **3 tasks**, one per core
(864/864/832 columns), so 96 x 3 = 288 tasks. The generated kernel contains exactly one submit block
(`number=3`, `mask=0x7`), and the capture's eight rows add to calls = submits = 96, tasks = 288.

Two earlier readings of this count were wrong and are withdrawn: that the 96 were three **n-parts**
per GEMM (n-parts are the three *tasks*), and that they were **redundant** repeats of a whole GEMM.
**The reference's 96 is not the same quantity.** Its `ref-calls-count1.jsonl` records one line per
replay of a *multi-token* scalar decode loop, aggregated per label: `1_2560_4096` appears 585 times
over 18 replays = **32.5 per replay**, i.e. roughly one per Linear of that shape, not three. So on
their side the 96 is a label count across tokens, while ours is 96 submits in one traced token
(64 `ffn_down` K-tiles + 32 `ssm_out`/`attn_output` GEMMs). Per GEMM both trees issue **1 submit with
3 tasks**; what may differ is the K-tile size, because their CBUF recipe tolerates a deeper K per
submit than ours (`K_TILE = 4096` here, and `k=9216` in one submit resets this board). That
difference, not the 96, is the one worth measuring.

Per token the row moves 755 MB (32 x 23.6 MB): ours 39.68 ms = **19.0 GB/s**, theirs 33.96 ms =
**22.2 GB/s**; per submit 402 vs 354 us for the same 10.49 MB, i.e. 26.1 against 29.6 GB/s.

| quantity | ours | theirs |
| --- | --: | --: |
| per GEMM (3 submits of 864/864/832 columns) | 3 x 411.8 = 1235.4 us | 345 us |
| per submit, own share of the weight | 411.8 us | 347.9 us |
| DMA floor at 33.79 GB/s for 3.5 MB per submit | 103 us | 103 us |
| of which blocking ioctl | 402.2 us | 352.9 us |

`per submit` is the row's own `us/call`; the GEMM row is the sum of its three submits. The 864 columns
are `variance_dim / 3`; 832 is the remainder of 2560, so `n` is **not** divisible by 32 for that part.
The weight each submit carries is `2 x 864 x 4096` or `2 x 832 x 4096` bytes = **3.5 MB** (a third of
the 20.97 MB GEMM), so each submit moves 3.5 MB in 402 us, i.e. **8.7 GB/s** against the reference's
9.9 GB/s and the 33.79 GB/s ceiling. The `rockchip_linear_1_2560_4096` rows differ only in how many of
the 32 GEMMs each compiled source serves (29/29/21 = the three block groups), not in geometry.

**This paragraph's register claim was wrong and is the reason the row stayed open.** It said the
emitted program was "byte-identical: 31 of 31 registers equal, `CBUF_CON0 = 0xb1` both". That
comparison could not see the difference for two independent reasons: done at the Linear width
(`n=2560 >= 1024`) both trees emit `0xb1`, and done at the executed part width (`n=864`) without the
reference's `ONPU_INT8_DECODE_NARROW_CBUF=1` both trees emit `0x48`. Only the reference's actual
combination — part width 864 **and** its narrow-width env — emits `0xb1` while ours emitted `0x48`
(M163/M164/M165). The task encoding and the three-part core split are identical; the CBUF field was
not. So the program *was* the difference, and the call form is not: routing this shape through the raw `packed_matmul_int8` path
instead of the fused wrapper measured **255.7 ms against 171.2 ms** and cannot run prefill at all, so
the wrapper is worth 84 ms and is not removable.

The shape does not account for the excess either. Per submit the excess over the DMA floor is 300 us
(403.4 vs 103) at a geometry, call count and per-call weight bytes identical to the reference's, and the
flags and placement are identical. What stands is: the program is identical, the flags and placement
are identical, and those 300 us per submit are unattributed — more than the reference's whole 245 us
above its floor. Localising that needs a driver trace, which needs root.

The width lever exists but the model cannot use it: fusing two `n=2560` GEMMs into `n=5120` saves
~136 us per pair, and there is no pair — the 32 Linears of this shape are one per block with
different inputs.

---

## 2. Elementwise family — 13.73 ms, and the `exp2` is the kernel

411 calls in the fast capture. Its eighth-largest row was `E_262144_4` (8 calls, 2.052 ms) — the KV
cast, deleted since (see the attention row), which is why the class is 13.73 ms here and would be
11.68 now. The seven that remain: `E_2_16_32_4` x2 (48 calls, 3.456 ms), `E_1024_4` (24, 1.688),
`E_8_32_4_4` (24, 1.648), `E_3072_3` (32, 1.077), `E_8192_4` (24, 0.668), `E_16_64_4` (8, 0.394).

### What the source says

These are not plain elementwise passes. Every one carries tinygrad's inline `exp2` polynomial with
its IEEE guards, per element, scalar:

```c
/* E_2_16_32_4, captured source, the store, verbatim (line 3 of the file) */
*((float4*)((((float*)(val0))+((Lidx0_0<<11)+alu0+alu2)))) = (float4){(((alu4/(1.0f+alu39))/val4)*0.0883883461356163f),(((alu11/(1.0f+alu43))/val4)*0.0883883461356163f),(((alu18/(1.0f+alu47))/val4)*0.0883883461356163f),(((alu25/(1.0f+alu51))/val4)*0.0883883461356163f)};

/* where each alu39 is the full guarded polynomial */
float alu45 = (((alu19<128.0f)==0) ? ((float)(__builtin_inff()))
             : ((((((((((0.00015359208919107914f*alu44)+0.0013392627006396651f)*alu44)
                      +0.009618384763598442f)*alu44)+0.055503472685813904f)*alu44)
                      +0.24022644758224487f)*alu44)+0.6931471824645996f)*alu44)+1.0f)
               * __builtin_bit_cast(float, (int)(((alu34+127)<<23)))
               * __builtin_bit_cast(float, (int)((((cast2-alu34)+127)<<23))));
float alu46 = ((alu19<-150.0f) ? 0.0f : alu45);
float alu47 = (alu20 ? ((float)(__builtin_nanf(""))) : alu46);
```

So each element pays: the 7-term polynomial, two exponent `bit_cast`s, two range compares with
selects, and a NaN select — to compute `1/(1+exp(-x))`, the GDN gate. The byte loads next to it are
the Q8-dequantised weights, fetched via `rk_pack_load4` (the shipped `WORD_LOAD` rewrite).

### Measured decomposition (ablation, ABBA, one process, spread 0.1-9%)

`expand` is the ablation's **residual**, not the saving: it is the time left after stubbing the
`(1+exp)` denominators, as % of full (`split-bench/ablate.py`). The `exp2` share is therefore
**`100 − expand`**, and the `exp2` us column below is that share applied to `full`.

| kernel | full us | no Q8 loads | residual after stubbing `(1+exp)` = `expand` | `exp2` share = 100 − expand | split (4-way) |
| --- | --: | --: | --: | --: | --: |
| `E_2_16_32_4` | 48.8 | **48.8 (100%)** | 18.9 (39%) | **29.9 (61%)** | **26.7 (55%)** |
| `E_1024_4` | 45.0 | 44.9 (100%) | 16.5 (37%) | **28.5 (63%)** | **25.3 (56%)** |
| `E_8_32_4_4` | 59.8 | 59.8 (100%) | 13.0 (22%) | **46.8 (78%)** | **32.9 (55%)** |
| `r_16_32_4` | 26.7 | 26.8 (100%) | 15.1 (57%) | **11.6 (43%)** | **16.3 (61%)** |
| `E_3072_3` | 37.8 | — | 10.5 (28%) | **27.3 (72%)** | **21.2 (56%)** |
| `E_16_64_4` | 48.0 | — | 7.5 (16%) | **40.5 (84%)** | **26.2 (55%)** |

Two facts, both measured:

1. **The Q8 byte loads are free.** Removing all 64/16 of them changes the time by 0% at 0.1-0.9%
   resolution. The dequantised feed is not the cost, so a NEON unpack would buy nothing here — the
   same conclusion the earlier scalar-unpack check reached from the other side (0.27 ms of a 1.57 ms
   kernel).
2. **The `exp2` path is 61-84% of the kernel** (`100 − expand`), 43% only for the reduce kernel
   `r_16_32_4`. Stubbing one denominator per element removes the polynomial and its guards, and the
   kernel drops to 16-57% of its time. These kernels are `exp`-bound, scalar, on one core.

### What it costs and what pays

At the fast capture's call counts these seven kernels are 10.74 ms (10.86 with `E_8192_3`); the split takes each
to 55-63%, i.e. **~4.7 ms/token** — a **projection** from the measured per-kernel ratios and call
counts, not a wall measurement. Numerically the split is exact (disjoint iteration space, verified
bitwise on every kernel), and it parallelises precisely the scalar `exp2` chain that dominates.

The reference gets the same effect two ways: `rockchip_softmax_vector` (NEON, from
`_fast_softmax_source`) and pooled dispatch at every size (`rockchip_cpu.py:244`). Ours has the pool
— now with a 0.6 us dispatch floor — but whether the transform that applies the split reaches these
kernels in-model is **unknown**, not settled. See §7.

---

## 3. Attention — kernel-level 2.465 -> 0.898 ms; the wall is unresolved

Full detail in `attn-port/FINDINGS.md`; the row in one table:

| stage | before | after | artefact |
| --- | --: | --: | --- |
| `kv.float()` cast, per token | 2.052 ms (`E_262144_4`, 8 calls) | **0** (no such kernel) | `capture.json` rows, `fast3` vs `split3` |
| attention kernel, 8 calls | **2.465 ms** (308 us/call) | **0.898 ms** (112 us/call) | `rockchip_attn_1_512` row, `fast3` vs `split3` |

Both columns are the captures' own per-call timers, and `split3` carries the attention kernel but no
`E_262144_4` row (see the capture table above), so the before column is `fast3`'s and there is no
post-change cast row to pair with it. Census, clean passes only (`attn-port/census.py`), reads attention
**1.200 ms** for the shipped arm against 2.401 ms for the frozen cast path — a different instrument
from the capture, so the two are quoted separately and not mixed.

Kernel-internal decomposition (instrumented build, `used=146`, median of 30 calls; session output of
`attn-port/bench.py`, no artefact): score pass **152.0 us**, softmax **7.1 us**, value pass
**172.7 us** — summing to 331.8 us against the same instrument's 323.1 us serial mean, a 2.7% internal
disagreement. Identical across fp32, fp16 and local-accumulator variants, which is why the dtype work
alone was worth only 4.3%.

**What the 8-call split is worth at the wall is not measured.** The mechanism is dispatch, not
arithmetic: the reference runs four KV-group parts at every size (`pool_head_part`, `total >= 16`),
ours ran serial. The isolated `bench.py` arm measures 110.2 us split against 323.1 serial at used=146
(2.93x, and 3.16x at 512 keys, bit-exact because the groups write disjoint output rows) — **session
output, no artefact**: `bench.py` writes no log, so those four numbers are not reproducible from this
tree. The wall A/B that would have measured this is inconclusive and the split was not applied to
the shipped decode path by it: `ab-attn-decode-2.log` ends
`VERDICT: INCONCLUSIVE, NOT APPLIED` (split arms 175.10-175.32 at cal 5.40, serial arms 196.5-279.8,
one round with split slower at 245.29 vs 279.76 — a 2.4 ms kernel cannot move the wall 20-105 ms in
either direction).

---

## 4. GDN scan — +1.78 ms with the same source

`extra/rockchip/recurrent.c` is **491 lines, the same file as the reference's**
`rockchip_recurrent.c` (diffed: no content difference), and our wrapper already calls the pooled
entry with four groups:

```c
status = cpu_gated_delta_scan_pooled(out,q,k,v,beta,alpha,state,1,tokens,batch,heads,
                                     tokens,key_dim,value_dim,alpha_dim,NULL,
                                     (scan_parallel_fn)pool_address(), &status);
```

| | ours | theirs |
| --- | --: | --: |
| calls/token | 24 | 24 |
| per call | **247.7 us** | 173.5 us |
| total | 5.944 ms | 4.164 ms |

The inner loop is float4 over `value_dim` with a 4x4 transpose helper:

```c
for (int r = 0; r < value_dim; r += 4) {
  F4 predicted = {0,0,0,0}, decay = {alpha,alpha,alpha,alpha};
  ...
  transpose4(...);
}
```

Since the code is identical, the 1.4x cannot be arithmetic. The remaining candidates are the ones the
attention row just demonstrated: dispatch (now fixed at 0.6 us, so unlikely to be 74 us) and the
protocol of the pooled call — the manifest time is a single traced step, theirs is a 46-step mean.
**Not yet measured fairly**; a same-protocol re-measure is the first thing to do here before any code
changes.

---

## 5. Reduce family — +1.74 ms, 43% `exp2`

`r_16_32_4` (48 calls, 1.808 ms) at 26.7 us bare in isolation against 38.3 us in the capture, and
the reference's 10.0 us. Captured source, the whole kernel:

```c
void r_16_32_4(unsigned char* restrict args_24) {
  float buf0[1];
  unsigned long val0 = ..., val1 = ..., val2 = ...;
  for (int Lidx1 = 0; Lidx1 < 16; Lidx1++) {
    *(buf0+0) = 0.0f;
    for (int Lidx0 = 0; Lidx0 < 32; Lidx0++) {
      int alu1 = ((Lidx0<<6)+(Lidx1<<11));
      unsigned char val3 = (*(((unsigned char*)(val2))+(alu1+32768)));   /* Q8 weight byte */
      ...                                                              /* 32 of these per block */
      *(buf0+0) = ((*(buf0+0))+(val2_0*val2_0)+...);                   /* sum of squares */
    }
    *(((float*)(val0))+Lidx1) = __builtin_sqrtf((((*(buf0+0))*0.0078125f)+7.812499980275334e-09f));
  }
}
```

A Q8-fed sum-of-squares scaled by **1/128** plus `eps`, then `sqrt` — an RMSNorm denominator for a
128-wide head. Ablation: removing
the Q8 loads is free (100%), stubbing the sigmoid denominators leaves 57% (`expand`), so the `exp2`
path is **43%** (`100 − expand`), and the split takes it to 61% (16.3 us). The reference's 10.0 us is
below our split, so theirs is doing less per element — but with
the family at 2.54 ms against 0.79, the split's 0.7 ms is the part that is already measured per
kernel and not yet shown at the wall.

---

## 6. Fused Linear wrapper host — +1.79 ms, and not the lever

The wrapper does quantise -> `sync_mem` -> blocking ioctl -> `sync_mem` -> dequantise in one C
function, so its wall contains host work. Slot-5 timers split it exactly
(`quantise + syncs + dequantise + ctypes = 3.425`, delta +0.0000):

| component | ours | theirs | delta |
| --- | --: | --: | --: |
| quantise | 0.874 | 0.465 | +0.409 |
| cache syncs (2/call) | 0.826 | — | +0.826 |
| dequantise | 1.236 | 0.551 | +0.685 |
| ctypes/entry residual | 0.489 | — | +0.489 |
| copies | 0.000 | 0.619 | -0.619 |
| **non-submit total** | **3.425** | **1.635** | **+1.79** |

At 12.1 us per call this is already the cheapest per-call path in the tree; no work here funds the
gap, and the raw alternative measured 84 ms worse. Listed for completeness, not as a lever.

## 7. The split: measured per kernel, reach unproven

The per-kernel split is measured (1.62-1.83x, bitwise) and **its in-model status is unknown, not
"inert" and not "never reaches"**. Nothing in the tree shows the transform failing to reach decode:
two facts from the audit say the opposite is at least as likely, and neither says it is proven.

- every captured decode source contains `rk_pack_load4`, the helper only `transform` emits
  (`row-sources/2-elementwise/*.c`), so the hook demonstrably reaches those kernels;
- the captures that looked "empty" dropped the `elementwise` and `reduce` rows entirely
  (`decode-kernels-split3/capture.json` has 26 rows, zero elementwise), because the capture joins a
  PROGRAM's source to what the compiler saw and a transformed source no longer matches. A missing
  row is therefore ambiguous between "not transformed" and "transformed" - which is exactly what
  `split-bench/reach.py`'s own docstring says.

The 4-way split's A/B verdict is **invalid, not refuted**. In `ab-thread-split.log` the **base arm
also reports transform hits** (`hits {'E_1024_4': 2, 'E_262144_4': 2, 'E_3072_3': 1, 'E_8192_4': 1}`
on the parity base arm and on every base arm), so the control contained the treatment and the run
compared two treated arms. The only clean run — `ab-thread-split-3.log`, control `HITS {}` on every
base arm, 5 valid pairs, median 0.932, wins 0/5 — was taken while the `wfe` dispatch stall was live
(`split-bench/FINDINGS.md`: a 4-group dispatch cost 150.3 us, now 0.61 us).

What is needed: a HITS-to-kernel join that survives the source rewrite (record the transformed source
in the capture as well), then the 3+3 protocol on the wall. Until then the split's value is a
per-kernel measurement, not a wall claim.

## Summary

| row | delta | is the source the explanation? | next |
| --- | --: | --- | --- |
| `ffn_down` 2560x4096 | **-0.52 current** (was +4.90 at CBUF 0x48) | fixed by the CBUF bank count; 346.9 vs 352.3 us | split cost in `k-split-gate.md`: in-model 367.0 us, 3.49 ms |
| elementwise | +5.39 | **yes** — `100 − expand` = 61-84% is the scalar `exp2` path | make the split reach (§7), 4.7 ms projected |
| attention | +0.75 | kernel-level: dtype and materialisation measured; the dispatch split's wall is unmeasured | 3+3 A/B on the wall |
| GDN scan | +1.78 | no — 491-line file is identical | same-protocol re-measure |
| reduce | +1.74 | partly — 43% `exp2` (`100 − expand`), 61% with the split | same reach fix, 0.7 ms |
| fused wrapper host | +1.79 | **no** — 12.1 us/call, raw path 84 ms worse | nothing |
