# Large delta rows, one by one: source and measured decomposition

Ours: three gated captures of the same workload, all with 283 submits / 801 tasks, `cal` 5.37-5.38
and the memory gate passing on both sides:

| capture | wall | mem gate | temp | note |
| --- | --: | --- | --- | --- |
| `decode-kernels-fast3` | 176.38 | 18.5 -> 18.1 | 64.7 C | before the attention change |
| `decode-kernels-split3` | 173.19 | 18.4 -> 18.4 | 61.0 -> 61.9 C | after |
| `decode-kernels-chained` | 174.34 | 18.9 -> 18.8 | 61 C | after, one pass later |
| `decode-kernels-qkv` | (493.68, contended) | 18.5 -> 18.7 | 61 C | **qkv+gate fused: 259 submits, 729 tasks** |

The fused capture is structurally different, not just noisier: `rockchip_linear_1_4096_2560` and
`rockchip_linear_1_8192_2560` are replaced by one `rockchip_linear_1_12288_2560` (21 + 3 calls),
which is the reference's own qkv+gate width, and submits fall 283 -> 259. Its wall is unusable
(`cal 6.49`, contended), so the -0.71 ms recorded for this fusion still has no clean wall here.

**Capture-to-capture spread is ~2.8 ms**, and the attention change is predicted at -3.2 ms, so the
wall does not resolve it: 173.19 flatters it and 176.01 erases it. The kernel-level numbers do
resolve it (2.465 + 2.052 -> 1.200 ms per token, bitwise), but a wall claim needs an interleaved
ABBA, which the memory gate has not permitted (`1/6` valid pairs the one time it ran, every other
attempt refused at 5.8-8.9 GB/s).

| row | ours | ref | delta | status |
| --- | --: | --: | --: | --- |
| device `ffn_down` 2560x4096 | 39.68 | 33.96 | **+5.72** | open, needs driver visibility |
| elementwise family | 13.73 | 8.34 | **+5.39** | decomposed, split measured, blocked on reach |
| attention (post-change) | 1.20 | 0.45 | +0.75 | **closed** (was 4.43) |
| GDN scan | 5.94 | 4.16 | +1.78 | open, identical source |
| reduce family | 2.54 | 0.79 | +1.74 | decomposed, split measured |
| fused wrapper host | 3.43 | 1.64 | +1.79 | decomposed, not the lever |

---

## 1. `ffn_down` 2560x4096 — +5.72 ms, and it is 97.5% device

32 GEMMs per token (`ssm_out` x24, `attn_output` x8), each emitted as three parallel tasks; the
manifest's 96 rows are tasks, not GEMMs.

| quantity | ours | theirs |
| --- | --: | --: |
| per GEMM | 418 us | 345 us |
| DMA floor at 33.79 GB/s for 10.49 MB | 310 us | 310 us |
| above the floor | **108 us (35%)** | **35 us (11%)** |
| submit share of the row | **97.5%** (11.643 of 11.942 ms) | — |

The emitted register program is **byte-identical**: 31 of 31 registers equal across CNA/DPU/CORE,
`CBUF_CON0 = 0xb1` both, same task encoding, same three-part core split. So the program is not the
difference and neither is the call form: routing this shape through the raw `packed_matmul_int8` path
instead of the fused wrapper measured **255.7 ms against 171.2 ms** and cannot run prefill at all, so
the wrapper is worth 84 ms and is not removable.

What is left is the excess over the DMA floor, and it **scales with k**: +73 us at k=4096 against
+12 us at k=1024, i.e. ~1.1 us per k-block over `ceildiv(4096,64) = 64` blocks. A fixed per-submit
cost would be k-independent and would also show at k=1024, so the target is the per-k-block weight
fetch inside the CNA. Localising that needs a driver-side trace, which needs root. **Blocked.**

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

| kernel | full us | no Q8 loads | no `(1+exp)` denominator | residual | split (4-way) |
| --- | --: | --: | --: | --: | --: |
| `E_2_16_32_4` | 48.8 | **48.8 (100%)** | **18.9 (39%)** | 18.9 (39%) | **26.7 (55%)** |
| `E_1024_4` | 45.0 | 44.9 (100%) | **16.5 (37%)** | 16.4 (37%) | **25.3 (56%)** |
| `E_8_32_4_4` | 59.8 | 59.8 (100%) | **13.0 (22%)** | 13.0 (22%) | **32.9 (55%)** |
| `r_16_32_4` | 26.7 | 26.8 (100%) | **15.1 (57%)** | 15.2 (57%) | **16.3 (61%)** |
| `E_3072_3` | 37.8 | — | **10.5 (28%)** | — | **21.2 (56%)** |
| `E_16_64_4` | 48.0 | — | **7.5 (16%)** | — | **26.2 (55%)** |

Two facts, both measured:

1. **The Q8 byte loads are free.** Removing all 64/16 of them changes the time by 0% at 0.1-0.9%
   resolution. The dequantised feed is not the cost, so a NEON unpack would buy nothing here — the
   same conclusion the earlier scalar-unpack check reached from the other side (0.27 ms of a 1.57 ms
   kernel).
2. **The `exp2` path is 43-84% of the kernel.** Stubbing one denominator per element removes the
   polynomial and its guards, and the kernel drops to 16-39% of its time. These kernels are
   `exp`-bound, scalar, on one core.

### What it costs and what pays

At the fast capture's call counts these seven kernels are 10.74 ms (10.86 with `E_8192_3`); the split takes each
to 55-63%, i.e. **~4.7 ms/token**. Numerically the split is exact (disjoint iteration space, verified
bitwise on every kernel), and it parallelises precisely the scalar `exp2` chain that dominates.

The reference gets the same effect two ways: `rockchip_softmax_vector` (NEON, from
`_fast_softmax_source`) and pooled dispatch at every size (`rockchip_cpu.py:244`). Ours has the pool
— now with a 0.6 us dispatch floor — but the transform that would apply the split is not reaching
these kernels. See §6.

---

## 3. Attention — 4.43 -> 1.20 ms, closed

Full detail in `attn-port/FINDINGS.md`; the row in one table:

| stage | before | after |
| --- | --: | --: |
| `kv.float()` cast, per token | 2.05 ms (`E_262144_4`, 8 calls) | **0** |
| attention kernel, 8 calls | 2.465 ms (308 us/call) | **1.200 ms** (150 us/call in-model) |
| **row total** | **4.43 ms** | **1.20 ms** |

Kernel-internal decomposition (instrumented build, `used=146`, 30 calls): score pass **152.0 us**,
softmax **7.1 us**, value pass **172.7 us** — and identical across fp32, fp16 and local-accumulator
variants, which is why the dtype work alone was worth only 4.3%.

The 2.93x came from dispatch, not arithmetic: the reference runs four KV-group parts at every size
(`pool_head_part`, `total >= 16`), ours ran serial. Measured 110.2 us split against 323.1 serial at
used=146 (3.16x at 512 keys), bit-exact because the groups write disjoint output rows.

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
the Q8 loads is free (100%), removing the sigmoid denominators takes it to 57%, the split to 61%
(16.3 us). The reference's 10.0 us is below our split, so theirs is doing less per element — but with
the family at 2.54 ms against 0.79, the split's 0.7 ms is the part that is already measured.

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

## 7. The one row that is measured but not live

The split is measured on all of these kernels and **none of it is in effect in the model**: the
transform that applies it never sees decode's generated kernels. `reach.py` dumps every source the
transform sees over prefill + 3 decode steps:

```
dumped sources: 9        # qz_row, E_1966080_8_4, argmax, scan, attn_row, 4 others
transforms applied: NONE # none of the 20 decode E_*/r_* names
```

It is not `Compiler.compile_cached`, not the base `Compiler`, and not raw `compile`; all three were
wrapped in that run. The 102 compiles in a whole run are all prefill-shaped, while decode executes 20
generated kernels per token from somewhere else. Finding that route is the prerequisite for the
4.7 ms in §2 and the 0.7 ms in §5, and it is a smaller job than any row above.

## Summary

| row | delta | is the source the explanation? | next |
| --- | --: | --- | --- |
| `ffn_down` 2560x4096 | +5.72 | no — registers identical, excess scales with k | driver trace (root) |
| elementwise | +5.39 | **yes** — 43-84% is the scalar `exp2` path | make the split reach (§7), 4.7 ms |
| attention | +0.75 | **yes** — dtype, materialisation, dispatch; closed | done |
| GDN scan | +1.78 | no — 491-line file is identical | same-protocol re-measure |
| reduce | +1.74 | partly — 43% `exp2`, 61% with the split | same reach fix, 0.7 ms |
| fused wrapper host | +1.79 | **no** — 12.1 us/call, raw path 84 ms worse | nothing |
