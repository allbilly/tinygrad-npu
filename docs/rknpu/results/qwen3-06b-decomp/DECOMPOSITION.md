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

## Attention is not the lever (measured, not argued)

Before editing `attn_headgroup`, the arm that would actually change the arithmetic at D=128 was measured:

| arm | decode | step | delta |
| --- | --: | --: | ---: |
| base | 40.35 tok/s | 24.782 ms | - |
| `f16pv` (16-wide fp16 PV, `RK_F16 && RK_VHOIST2`) | 40.40 tok/s | 24.749 ms | **0.13%** |

That is inside the row's 0.2% spread, so the one non-bitwise PV arm is **not** a lever. The bitwise option,
`SOFTMAX_VEC` (four-wide exp, off by default), covers only ~7% of a 51.1 us call. At D=128 the QK/PV loops are
fp16->fp32 **convert-bound at ~1 MAC/cycle** (per key: 32 converts for 64 FMA, with the K widen already hoisted for
`nh == 2`), which is why neither a hoist nor a vectorised exp can reach the 0.6-0.87 ms gap.

Also note the base arm now reads **24.782 ms (40.35 tok/s)**, better than the 25.06 ms certified cell - the cell
predates the current tree. Against the reproduced reference (24.187 ms) the live gap is **0.60 ms**, not 0.87.

## The 0.87 ms is executor dispatch, not token glue (measured)

`host_split.py`, 63 decode tokens:

| phase | median ms | p10 | p90 |
| --- | --: | --: | --: |
| `item_prev` (read previous token, forces the sync) | 0.072 | 0.070 | 0.084 |
| `embd` | 0.000 | 0.000 | 0.001 |
| `call` (`Transformer.__call__` + executor) | ~24.6 | - | - |
| `realize` | 0.018 | 0.017 | 0.022 |
| `item_new` | 0.165 | 0.156 | 0.204 |
| **step** | **24.851** | 24.634 | 25.147 |

So the glue outside the model call is **0.255 ms**, not 0.87. The residual sits inside `call`, and the replay stat
names it:

```
segs 0.0   exec_ms 24.6   c_ms 0.0   py_ms 0.0   calls_c 0.0   calls_py 0.0   fell_back 0.0
```

**RETRACTED: qwen2 builds zero segments here too.** Running the same `host_split.py` on qwen2-05b gives
`segs 0.0, exec_ms 19.9, calls_c 0.0, fell_back 0.0` as well, and step 20.458 (`call` 20.184). The "6 segments / 342
inlined calls" figure was from an older run with different flags and does not describe this harness. So replay capture
is **not** the difference between the two rows, and the mechanism below is withdrawn (`M458`).

What the two rows actually differ in:

| | qwen2-05b | qwen3-06b |
| --- | --: | --: |
| step | 20.458 | 24.851 |
| `call` | 20.184 | ~24.6 |
| glue (item_prev + realize + item_new) | 0.273 | 0.255 |
| elementwise kernel calls/token | 195 | 255 |
| site sum | 20.771 | 24.194 |
| step - site sum | **0.086** | **0.588** |

### Which launches, exactly

| site | qwen3-06b | qwen2-05b | what it is |
| --- | --: | --: | --- |
| `r_16_32_4` | 28 | 0 | qk-norm reduce, q (16 heads x 32 float4 = head_dim 128) |
| `E_16_64_2` | 28 | 0 | qk-norm scale, q |
| `r_8_32_4` | 28 | 0 | qk-norm reduce, k (8 KV heads) |
| `E_8_64_2_2` | 28 | 0 | qk-norm scale, k |
| `E_256_4` | 86 | 74 (as `E_224_4`) | misc elementwise |
| `r_256_4` | 57 | 49 (as `r_224_4`) | misc reduce |
| `E_14_32_2`, `E_2_32_2_2`, `E` | 0 | 72 | qwen2's own norm ops |

**The extra launches are Qwen3's qk-norm**: 112 of the 255 (4 x 28), two kernels per projection per layer, and qwen2
has none. Net +60 after qwen2's own 72.

A candidate fusion was checked and **excluded**: `model.NORM_IN_QUANT` is eligible at `dim=1024` and already has an
in-process parity + A/B harness (`ab_norm_quant.py`), but its gate is `hasattr(self, "attn_qkv") and x.shape[1] == 1`
- it folds the **pre-attention** norm into the quantise, not qk-norm. It cannot remove these launches.

The kernel for this already exists and is **unwired**: `extra/rockchip/kernels/cpu/rmsnorm_native.py` does exactly the
reduce+scale fusion ("the graph emits this as two kernels per call ... one kernel does both, with the graph's own
arithmetic, in its own order, to stay bitwise"). Its own self-test, run now:

```
rows 1   n 1024: bitwise True
rows 128 n 1024: bitwise False   max rel 4.35e-07
```

The qk-norm shape is `(1, 16 heads, 1, 128)` -> **rows 16, n 128**. Measured directly against the same graph
reference, at four shapes:

| rows | n | bitwise | max rel |
| --: | --: | --- | --: |
| 1 | 128 | **False** | 1.76e-07 |
| 16 | 128 | **False** | 1.48e-07 |
| 16 | 256 | **False** | 2.98e-07 |
| 128 | 1024 | **False** | 6.49e-07 |

So it is **not a bitwise fusion at any shape we need** - only `(1, 1024)` passes, which is the one case its self-test
covers. The difference is a last-bit denominator (`~1.5e-07` relative), i.e. a different reduction order inside
`rmsnorm`, and it changes with width.

That makes the qk-norm fusion a **numerics-changing** change, and it must be gated as one
(`logits_sha256` / `ppl_gate <= 1.005`), not by the bitwise gate this plan assumed. It is still worth ~0.28 ms *if* it can be run without per-call Python cost - and it cannot, measured:

| build | decode | step | device |
| --- | --: | --: | --: |
| graph's two kernels | 40.35 tok/s | 24.782 ms | 21.0 ms |
| `rmsnorm_native` wired at `model.py:786` | **32.08 tok/s** | **31.176 ms** | 21.0 ms |

Device is unchanged, so the fusion **added ~6.4 ms of host** - about 0.23 ms per call for 28 layers x 2 projections. A
`custom_kernel` that is not captured into the step is far slower than the two graph kernels it replaces, which is the
same failure mode as the swiglu pool arm (M462). The change was reverted; the ppl gate never mattered.

So this fusion is only viable if the kernel is reached from inside the captured step (the replay/segment path), not
from Python per layer. That is the same structural requirement as everything else that has worked on this board.

### The capture is real, and this is its accounting

The bench's own `[replay_c]` line (not `host_split`, which is a different harness and reports `segs 0`):

```
linear 3 · built 3 · segments 87 · calls_c 1699 · calls_py 336
reasons {'device PYTHON': 336} · arr_ms 7.73 · exec_ms 12543 · compile_ms 754
[thread_split] seen 37 · rewritten 5
```

Over 63 decode tokens: **27.0 calls/token run inside C segments, 5.3 calls/token fall to `device PYTHON`**. So the
captured program exists and carries most of the work; the qk-norm ops are among the ones outside it.

**The 5.3/token are host-device ops, not kernels outside a segment.** `replay_c.py:445` is the only producer of that tag:

```python
_reason(f"device {kind}")        # line 445
```

so `device PYTHON` means the op's **device is PYTHON** - the scheduler put it on the host, and `replay_c` inlines only
C kernels. The 336 are therefore scalar/eps/reshape-class host ops inside the captured linear (5.3 per token), not the
qk-norm pair sitting outside a segment.

That makes the fix an **algebra/scheduler** change, not a `replay_c` inclusion: remove or fold those host ops so they
stop costing a Python round-trip per token (e.g. pass `eps` as a kernel argument instead of a tensor op). ~0.28 ms is
still the prize, and `calls_py` is still the counter that proves recovery.

So the edit is narrow: **one kernel per qk-norm instead of two** (reduce + scale fused, 112 -> 56 launches), worth
~56 x 5 us = **0.28 ms**, bitwise if the same fp32 reduce order is kept. That covers half the 0.588 ms residual; the
other half is `E_256_4`/`r_256_4` (+20 launches), which are the same ops qwen2 already runs.

The glue is the same in both. The residual tracks the **count of tiny elementwise kernels** (255 vs 195): 60 extra
launches at ~5 us of Python dispatch each is the ~0.5 ms. That is the lever - fewer elementwise launches - not replay
capture, and not a kernel body.

The withdrawn text follows, retained only so the next reader does not repeat it:

~~qwen3-06b's decode builds zero replay segments.~~ Every one of its 113 submits per token is dispatched by the Python
executor, which is where the 0.6 ms goes. qwen2-05b differs: its decode builds **6 segments holding 342 inlined C
calls**, and its residual against the site sum is **0.086 ms** - an order of magnitude smaller, with 16 fewer submits.

That is the lever for this row, and it is not a kernel: get qwen3-06b's decode captured into `replay_c` so the 113
per-token dispatches become segments. Attention, swiglu, in-call host and elementwise are all at or near their
measured floors; this is the one class worth 0.6 ms.

## Where the gap is, ranked (superseded by the section above)

1. **Attention, 1.431 ms at 51.1 µs/call.** 4 heads × 129 keys × 128 dims (D=128, twice qwen2's) is ~132K MAC per call;
   at 51.1 µs that is **~5.2 GFLOP/s across four threads**, against ~9 GFLOP/s that one A76 thread reaches with F4.
   Roughly 5× headroom on the code's own instruction count, which is the same signature as qwen2's generic branch — but
   here the branch is the hoisted one, so the cost is in the softmax/PV that follows QK, not in the K widen.
2. **The 0.87 ms outside the segments.** Unattributed and larger than the gap; measure it before spending on attention.
3. Elementwise, 0.737 ms over 255 calls: 2.9 µs/call, i.e. dispatch-shaped rather than arithmetic.

Next: attribute the 0.87 ms (same segments, `segs` accounting), then ablate attention in-model
(`run_host_arm.py noattnd`) to confirm 1.431 transfers, before touching `attn.c` for D=128.
