# Qwen3.5-2B decode: where the 2B lost 7.9 ms, and what is left

The 4B reached parity by fixing one register field. The 2B is a **different** problem: its GEMM
stream was already at the same 30.5 GB/s as the 4B, and the whole deficit was **host work**.

## The measurement

| | ours (before) | ours (now) | reference |
| --- | --: | --: | --: |
| ms/token, 63 intervals, ctx 512 | 77.01 | **69.36** | 68.95 (ABBA median 68.81) |
| device (submit) | 61.62 | 61.65 | 61.77 |
| host | 15.2 | **6.95** | 6.80 |
| tok/s | 12.99 | 14.42 | 14.50 |

Protocol: 128-prompt, 63 decode intervals (matching the reference's 64-token row), context 512,
pinned clocks, affinity [4,5,6,7]. Ours from `qwen35-2b-63step*` reports; the reference from its own
`benchmark_inference` profile (`qwen35-2b-ref/report.json`, 32 replayed steps), which is the first
time its 2B shape table has been captured rather than inferred from the table's rate.

**Device is at parity** (61.65 vs 61.77, i.e. ours is marginally ahead), and every GEMM shape is
within 2%: 12288x2048 814.7 vs 811.8 us, 24576x2048 1603.5 vs 1611.6, 8224x2048 545.3 vs 543.3,
2048x2048 150.3 vs 149.8, 2048x4096 284.5 vs 284.6, 5120x2048 344.2 vs 345.0. So the 4B CBUF class
of defect is **absent** here.

## The three host fixes, all verified

1. **Attention was not using the fused kernel at all.** `attn_native` baked `H=16, KVH=4, D=256`
   into `attn.c` and `supported()` required that exact tuple, so the 2B's `(8,2,256)` fell back to a
   decomposed path: two dynamic-shape reduces (`r_8_(start_pos+1)_64_4`, `r_8_64_4_(start_pos+1)`)
   costing **3.71 ms** against the reference's fused `rockchip_cpu_attention` at **0.51 ms**.
   Parameterized the three constants and the `1/sqrt(D)` literal per geometry; kernel checked against
   a float64 reference at **6-9e-08** for both (16,4,256) and (8,2,256).
   Result: **−3.80 ms** (`qwen35-2b-63step-attn`: 73.21).
2. **`E_16_32_4` and `E_512_4`** were not in `THREAD_SPLIT`. Both write disjoint outputs (outer
   `Lidx0` with a per-row scalar; `val0 + Lidx0*4` float4 stores). Added: **−2.23 ms**
   (`-63step-split`: 70.98).
3. **`E_64_32_64_4`** stores to `val2 + (Lidx1_0<<13) + (Lidx1_1<<8) + (Lidx2<<2)`, unique per
   iteration. Added: **−0.77 ms** (`-63step-split2`: 70.21).
4. **`E_16_32_4` split at loop 1** rather than loop 0: 70.21 -> **70.13**, ids identical
   (`-63step-e16b`). Small but consistent across three trials (70.13 / 70.27 / 70.07).

Generated ids are identical between steps 1→2 and 2→3, so the two splits are model-exact. Step 0→1
(attention) flips one greedy token at index 1; the kernel matches float64 to 6e-08, so that flip is
an fp32 near-tie, not a defect.

4. **Packed-Q8 embedding** (`extra/rockchip/embedding_native.py`): the shipped `nn.Embedding` path
   is tinygrad's O(vocabulary) `_embedding_fwd`, which the census attributed 1.25 ms/token to. The new
   kernel reads the checkpoint's Q8_0 bytes directly (`table + token*(width/32)*34`, 34-byte blocks)
   and writes only the requested rows; bitwise identical to the old path (`max|diff| 0.0`), ids
   unchanged, and it removes `E_64_32_64_4` from the graph (`rockchip_q8_embed_1_2048` replaces it).
   **−0.60 ms** (69.53 / 69.77 across two runs). The 4B gate still passes with it enabled
   (`8ea1b032100af4d4`), so the 4B gets it too.

## The paired ABBA verdict, and the last 0.5 ms

A single-tree median cannot resolve 0.6 ms against a 1.4 ms spread, so the two were run as paired
arms, `ref, ours, ours, ref`, three rounds, each arm its own process (2 warm-ups + 3 trials, 63
intervals). `extra/rockchip/abba_2b.sh` + `abba_report.py`, log `abba-2b.log`:

```
round   ref1   ours1   ours2    ref2     r1      r2
    1  68.77   69.43   70.91   68.77  1.0096  1.0311
    2  68.89   69.55   70.39   68.82  1.0097  1.0227
    3  69.07   69.62   69.65   68.75  1.0080  1.0131
cross pairs: 0/6 ours faster; median ratio 1.0114 (+1.14%)
```

So the gap is **real, not thermal noise**, and the reference is far more stable in this harness
(68.75-69.07 across six arms) than we are. After the replay hot-loop fix below, our best median is
**69.42**, i.e. **+0.9%** against the ABBA's reference median of 68.81.

The replay hot-loop fix: `CReplay.run` did `getattr(self.lib, payload)` and set `restype` on every one
of the 131 C calls per step; the entry points are now resolved once per plan. **69.53 -> 69.42** and
the 70.37 outlier (device 62.5) disappeared. Two further candidates were measured and **dropped**:
caching the 131 input pointers (arr 0.51 -> 0.34 ms, wall unchanged) and gating the per-call
`Device[...]` counter (neutral).

### Word-load rewrite for the 2B's `E_16_32_4`

`E_16_32_4` assembles floats from four consecutive bytes
(`bit_cast(float, b0 + (b1<<8) + (b2<<16) + (b3<<24))`) with 32 scalar byte loads per inner
iteration. The tree already has that rewrite for the 4B's `E_2_16_32_4`; adding the 2B name makes it
fire at **16 sites** on the captured source (`qwen35-2b-src/E_16_32_4.c`), bit-exact by construction.
Census: 26.5 -> **18.7 us/call**; in-model 69.42 -> **69.36** with identical ids. Loop 0 pairs worse
with the rewrite (69.49), so loop 1 stays.

### The scan's true share: 3.16 ms, not 1.94 (ablation)

The census's per-call timers understate the scan. Ablating it (stub returning zeros, same call
sites, `probe_scan_ablate.py`):

```
baseline    median 68.95 ms   [68.96, 68.93, 69.03, 68.95, 68.93]
scan no-op  median 65.80 ms   [65.94, 66.87, 65.78, 65.79, 65.80]
scan share +3.16 ms/step      (census said 1.94)
```

Per call that is **176 us against the reference's 88.7** — a factor of two — and the reference's row is
**1.60 ms/step**. So the scan is the largest remaining row by a wide margin: **1.56 ms**, more than
the 0.4 ms the wall gap implies, and the difference must be coming from somewhere else in our favour.

**The source is identical and the dispatch is excluded.** `recurrent.c` is byte-identical (491 lines,
empty diff), the pool handshake is 61 us, and sending the scan through `AttentionPool` changes the
step by 0.2 ms at most. A 2x per-call difference with the same source, the same 18 calls and the same
4-way split is not explained by anything measured here. JIT-captured scaling (`probe_scan_heads.py`,
which removes the 11.8 ms eager overhead):

```
heads 16: 160.7 / 145.4 us per call   (~9-10 us/head)
heads  8: 121.6 us per call           (15.2 us/head)
```

Doubling the heads costs only ~40 us, so **~100 us per call is fixed entry/dispatch, not arithmetic**;
the reference's 88.7 is near our floor for 16 heads.

The 4-way split is not the problem and must stay: going serial costs **+3.31 ms/step**
(`probe_scan_pooled.py`, same model and steps, only `scan_native.POOLED` differs):

```
pooled=True   68.99 ms   [69.05, 69.22, 68.98, 68.94, 68.99]
pooled=False  72.30 ms   [72.30, 72.30, 72.23, 72.33, 72.26]
```

That probe also shows a protocol effect worth recording: its **5-step** pooled arm reads **68.99**,
at the target, while the same code under the 63-step harness reads 69.36. The step profiles are flat
(first7 vs last7: 69.2 vs 69.3-69.5), so this is not drift inside a run. A 63-step model loop with no
`.item()` and no harness bookkeeping measures **median 69.18 / mean 69.25** (first7 69.12, last7 69.60):

| measurement | ms/token |
| --- | --: |
| model loop, 63 steps, no extraction | 69.18 (mean 69.25) |
| harness, 63 steps | 69.36 |
| model loop, 5 steps | 68.94-68.99 |
| reference harness, 63 steps | 68.95 |

So the harness adds ~0.15-0.2 ms and the **model itself is ~69.2** — a gap of **~0.25 ms** against the
reference, smaller than the harness-to-harness 0.4. The 5-step figure is a warm-start artefact, not a
comparable measurement. The remaining question is therefore what that
fixed cost is, and it cannot be answered from Python: it needs a timestamp inside the kernel, which
requires exporting a symbol from the loaded `.so` — a mechanism this kernel loader does not expose
(the library is dlopen'd under a hashed name by `CPUProgram`, and a second `ctypes.CDLL` would get a
separate copy of the statics).

### Why the scan is still 18% behind, with the same source

`diff` of the two `recurrent.c` files is **empty** (491 lines each). The difference is dispatch: the
reference routes the scan through `AttentionPool`'s decode-spin address
(`pool.address if capacity==1 and ONPU_GDN_DECODE_SPIN else pool.prefill_address`,
`rockchip_recurrent.py:108`), while `scan_native.py` uses the generic `thread_split.pool_address()`.
Our tree has `AttentionPool` (`tinygrad/llm/kernels/rockchip_pool.py`, workers on CPU5-7, fast and
parked addresses), so this looked like the remaining scan lever: 18 x 107.9 us against 18 x 88.7.

**Diagnosis (`probe_scan_dispatch.py`, one scan call, three dispatch paths, identical inputs):**

```
rkpool   median 11803.3 us  hash 9557df160d5ddc93  pool_calls +0
fast     median 26659.3 us  hash 9557df160d5ddc93  pool_calls +23
parked   median 25118.0 us  hash 9557df160d5ddc93  pool_calls +23
```

Three facts from that: the pool **is** dispatched (`pool_calls` increments once per call), its output is
**bitwise identical** to rkpool's, and it costs **2.25x** the rkpool base per call even here. The probe
also shows its own limits: rkpool is 11.8 ms in this eager harness against 107.9 us in-model, so the
eager number is dispatch overhead, not the kernel — which means the pool's in-model cost (~360 ms per
call, from the 6.5 s/step) cannot be predicted by scaling this ratio. The defect is in the wake
protocol of the port, not in the scan: `idle_wait`/`wake_idle` are `wfe`/`sev` when
`ONPU_HOST_POOL_WFE=1` and a spin otherwise, and both policies were tried.

**Root cause of the 95x, found by instrumenting `parallel_work` and then separating the pin:**
the pool's own handshake is **61 us parked / 1.41 ms fast** with main and workers at ~58-60 us, so
the dispatch was never the problem. `AttentionPool.__enter__` also narrows the *main thread* to CPU4,
and that alone reproduces the whole penalty:

```
no pool (affinity 4-7)   [69.2, 69.5, 69.2] ms   median 69.2
cpu4 pin only            [6582.0, 6578.3, 6573.3] ms   median 6578.3
```

Our main thread runs the fused Linear's host half, so narrowing it to one core is fatal here. With
the narrowing removed, the pool and rkpool are indistinguishable:

```
no pool        [69.0, 69.0, 69.0]  median 69.0
pool, no pin   [69.2, 69.2, 69.1]  median 69.2
```

So the scan has **no pool lever at all** in this tree: the 18% gap against the reference is not
dispatch, and the reference's `88.7 us` is not reachable by changing where the scan is sent. `probe_scan_dispatch.py`
and `probe_cpu4_pin.py` are the reproductions.

**It is not usable as ported.** Wiring the pool address into `scan_native` (with `set_pool`,
`_pool_address(tokens==1)`, and a program-cache key that includes the address) and entering
`with pool:` around the loop made a step **6598 ms** against 69.6 ms — 95x slower — with identical
token ids, so the arithmetic stayed right and the dispatch was wrong (workers not running /
parked-entry behaviour in this tree; `probe_scan_pool.py` is the reproduction). Reverted. The scan
lever is therefore **closed** until the pool port itself is fixed, and it is not counted in the
budget below.

## What is left: +0.4 ms, and it is the fused call's host tail

Ours charges quantise + two `sync_mem` + dequantise **inside** the fused C call, so they appear only
as `linear-wall - submit`: **1.54 ms** for 131 calls. The reference's unfused replay charges the same
work as separate kernels, which its profile totals at **0.93 ms** (dequantise 0.40 + quantise 0.25 +
copies 0.28). So the row is **+0.61 ms**, matching the wall gap, and it is the only remaining row with
real headroom:

| component | ours (inside the C call) | reference (separate kernels) |
| --- | --: | --: |
| quantise | ~0.41 | 0.25 |
| 2 x `sync_mem` / copies | ~0.42 | 0.28 |
| dequantise | ~0.74 | 0.40 |

Per call that is 5.6 us of dequantise against the reference's 3.8 us. **The obvious fix does not
work:** the dequantise loop was rewritten to explicit 4-wide NEON float4/int4 (same multiply order,
`contract(off)` already in force), it stayed bitwise identical on the 4B (`GATE OK`,
`8ea1b032100af4d4`) and on the 2B ids, and it measured **69.48 vs 69.36 — neutral**. Clang `-O2`
already auto-vectorizes `dst[j] = (float)src[j] * a * w_scale[...]` with restrict pointers, so the
row is not a vectorization gap; the per-call comparison is also not like-for-like (our 131 calls
against the reference's 107 dequantise calls over a different shape mix). Reverted.

| row | ours | reference | delta |
| --- | --: | --: | --: |
| `E_16_32_4` (36 calls) | 0.96 | 0.42 | +0.54 |
| scan (18 calls) | 1.94 | 1.60 | +0.34 |
| `r_16_32_4` (54) | 0.63 | 0.42 | +0.21 |
| `E_512_4` (127) | 0.83 | 0.68 | +0.15 |
| `r_512_4_64_4` (1) | 0.26 | 0.12 | +0.14 |
| `E_6144_4` (18) | 0.33 | 0.23 | +0.10 |
| `E_2048_3` (24) | 0.55 | — (its swiglu 0.89) | −0.34 |
| `rockchip_attn_1_512` (6) | 0.45 | 0.51 | −0.06 |
| `rockchip_q8_embed` (1) | ~0.00 | 0.00 | 0 |

Host is now 6.95 against the reference's 6.80, so the structural gap is closed; what remains is
per-call efficiency on two ops. `E_16_32_4` is 26.5 us against the reference's 11.7 for the same 36
calls, and the pooled scan is 107.9 against 88.7 us. Neither is a graph difference any more.

## Negative results

| tried | result |
| --- | --: |
| `--embd` (hoisted row lookup) | **81.10** ms, +10.9: the replay path loses more than the mask costs |
| split `E_64_32_64_4` before attention | n/a: measured only after, ids identical |
| scan `DIRECT_DECODE` | not applicable: needs `capacity==1`, ours is 256 |

## Reproduce

```
python extra/rockchip/census_model.py --ckpt .../Qwen3.5-2B-Q8_0.gguf --prompt 128 --context 512 --json-out /tmp/2b.json
bash docs/rknpu/results/qwen35-2b-ref/run.sh 3          # the reference's own report.json + profile
python extra/rockchip/compare_model_shapes.py --ref <ref calls> --ours <census log>
```
