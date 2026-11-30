# qwen3-06b decode: per-kernel decomposition and where the 0.36 ms is

Cell: `results/cert-mrowsoff-qwen3-06b` — **39.90 tok/s**, step 25.06 ms, `npu 21.0 ms/token`, 113 submits/token,
trials `[39.8115, 39.9026, 39.9309]`, measured at 72.1 C (its band is 71–72 C). Reference cell 40.48 tok/s = 24.70 ms,
so the gap is **0.36 ms/token, entirely on the host side** (device 21.0 is at the same 92–97% of the bus ceiling that
closes for the other rows).

Instrument: `probe_decode_sites.py`, 32 steps, 28 layers.

| site | ms/step | calls | µs/call | of which NPU ioctl |
| --- | --: | --: | --: | --: |
| `rockchip_linear_1_6144_1024` (gate+up) | 6.347 | 28 | 226.7 | — |
| `rockchip_linear_1_151936_1024` (lm_head) | 4.987 | 1 | 4987 | — |
| `rockchip_linear_1_4096_1024` (qkv fused: 2048 q + 1024 k + 1024 v) | 4.405 | 28 | 157.3 | — |
| `rockchip_linear_1_1024_3072` (down) | 3.477 | 28 | 124.2 | — |
| `rockchip_linear_1_1024_2048` (o) | 2.540 | 28 | 90.7 | — |
| **`rockchip_attn_1_512`** | **1.431** | 28 | **51.1** | none |
| `E_256_4` + `E_16_64_2` + `E_8_64_2_2` + `r_256_4` + `r_16_32_4` + `r_8_32_4` | 0.737 | 86/28/28/57/28/28 | — | none |
| `rockchip_swiglu_1_3072` | 0.136 | 28 | 4.9 | none |
| `rockchip_logits_argmax_7_151936` | 0.130 | 1 | 130 | none |
| embed + `E` | 0.004 | — | — | — |
| **total sites** | **24.194** | 113 submits | | **21.00** |

## The host split

| class | ms | share of host |
| --- | --: | --: |
| attention | 1.431 | 45% |
| elementwise (6 sites, 255 calls) | 0.737 | 23% |
| in-call host (quant 0.20 + dequant 0.29 + syncs 0.22) | 0.710 | 22% |
| swiglu | 0.136 | 4% |
| argmax | 0.130 | 4% |
| sum | 3.144 | |

Host on the bench basis is `25.06 − 21.00 = 4.06` ms, so **0.87 ms sits outside the measured segments** — 10× the
comparable residual on qwen2-05b (0.086 ms). That is not yet attributed, and it is larger than the 0.36 ms gap, so it
must be attributed before attention is called the lever.

## What is already ruled out

- **swiglu is not the lever here.** `half=3072` is inside `swiglu_native`'s `single_ok` range and the pool gate fix
  applies, so it runs at **4.9 µs/call** — already pooled and cheap. (qwen2's was 23.1 before its fix.)
- **attention is not on an unhoisted arm.** qwen3-06b is 16 heads / 8 KV heads, so `MAXG = 2` and the 4-way pool split
  (`H*g/4` = 0, 4, 8, 12) gives each call 4 heads covering two KV heads at `nh = 2` — the branch that *is* hoisted.
  So the second qwen2 defect class does not exist on this row.
- **`MAXG` bounds are clean.** `sc[MAXG][CAP]` has 2 rows here; the `nh == 3` / `nh == 4` arms indexed past it and
  produced 3 `array-bounds` warnings. Both are unreachable when `MAXG < 4`, and the conditions now say so
  (`MAXG >= 4 && nh == 4`, `MAXG >= 3 && nh == 3`): warnings 3 → 0, bitwise unchanged at `(14,2,64)` and `(16,8,128)`.

## Where the 0.36 ms is, ranked

1. **Attention, 1.431 ms at 51.1 µs/call.** 4 heads × 129 keys × 128 dims (D=128, twice qwen2's) is ~132K MAC per call;
   at 51.1 µs that is **~5.2 GFLOP/s across four threads**, against ~9 GFLOP/s that one A76 thread reaches with F4.
   Roughly 5× headroom on the code's own instruction count, which is the same signature as qwen2's generic branch — but
   here the branch is the hoisted one, so the cost is in the softmax/PV that follows QK, not in the K widen.
2. **The 0.87 ms outside the segments.** Unattributed and larger than the gap; measure it before spending on attention.
3. Elementwise, 0.737 ms over 255 calls: 2.9 µs/call, i.e. dispatch-shaped rather than arithmetic.

Next: attribute the 0.87 ms (same segments, `segs` accounting), then ablate attention in-model
(`run_host_arm.py noattnd`) to confirm 1.431 transfers, before touching `attn.c` for D=128.
