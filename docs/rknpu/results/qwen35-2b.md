# Qwen3.5-2B decode: where the 2B lost 7.9 ms, and what is left

The 4B reached parity by fixing one register field. The 2B is a **different** problem: its GEMM
stream was already at the same 30.5 GB/s as the 4B, and the whole deficit was **host work**.

## The measurement

| | ours (before) | ours (now) | reference |
| --- | --: | --: | --: |
| ms/token, 63 intervals, ctx 512 | 77.01 | **70.13** | 68.95 |
| device (submit) | 61.62 | 61.65 | 61.77 |
| host | 15.2 | 8.5 | 6.80 |
| tok/s | 12.99 | 14.26 | 14.50 |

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

## What is left: +1.26 ms

| row | ours | reference | delta |
| --- | --: | --: | --: |
| `E_16_32_4` (36 calls) | 0.85 | 0.42 | +0.43 |
| scan (18 calls) | 1.86 | 1.60 | +0.26 |
| `r_16_32_4` (54) | 0.63 | 0.42 | +0.21 |
| `E_512_4` (127) | 0.83 | 0.68 | +0.15 |
| `r_512_4_64_4` (1) | 0.26 | 0.12 | +0.14 |
| `E_6144_4` (18) | 0.33 | 0.23 | +0.10 |
| `E_2048_3` (24) | 0.54 | — (its swiglu 0.89) | −0.35 |

The single biggest remaining item is structural: the reference has a **token-input Q8 embedding
kernel** (`cpu_packed_q8_embedding`, 1 call, **2.2 us**) selected by `ONPU_CPU_TOKEN_INPUTS=1`. Our
tree has no such kernel; it runs an in-graph O(vocab) mask (`E_64_32_64_4`, now 0.5 ms after the
split) and `--embd` is *worse* (81.10 ms) because the host-side row tensor deoptimises the replay
path. Porting the reference's gather is the next lever and should be worth ~0.5-1.0 ms.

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
