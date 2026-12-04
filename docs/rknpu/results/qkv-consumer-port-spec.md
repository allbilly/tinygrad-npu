# The consumer port, corrected: fuse the Q/K chain into attention, do not feed attention planes

The plan's last lever was "make the consumer read the int32 planes so the fp32 buffer is never
produced". The premise is wrong, and the code says so: the qkv projection's output is not read by
attention. It goes through reshape, optional qk-norm and rope first (`model.py:845-857`):

```
q, k, v = qkv[..., :qw], qkv[..., qw:qw+kw], qkv[..., qw+kw:qw+kw+vw]
if self.config.qk_norm == self.config.head_dim: q, k = _rms_apply(...), _rms_apply(...)
q = apply_rope(q[..., :rope_dim], freqs).cat(q[..., rope_dim:], dim=-1)
```

So there is no consumer that reads the projection buffer directly. A port would have to move rope,
qk-norm and the KV-cache write **into** the attention kernel — the same work the graph does today in
separate elementwise kernels. That is the real target, and the per-kernel ledger names its size.

## The measured target list

One 128-token prefill, shipped arm, ordered site log
(`extra/rockchip/probe_prefill_sites.py`, raw in `pack-classes/sites.log`):

| kernel | ms | calls | ms/call | what it is |
| --- | --: | --: | --: | --- |
| `rockchip_linear_128_12288_1536` | 169.86 | 55 | 3.09 | gate/up + the wide projections (fused call, host included) |
| `rockchip_linear_64_1536_4096` | 104.19 | 82 | 1.27 | down (fused call) |
| `rockchip_attn_128_512` | 43.38 | 35 | 1.24 | our attention kernel |
| **`E_524288_3`** | **30.43** | **20** | **1.52** | Q-side elementwise over 128 x 4096 (rope / norm / cat) |
| `rockchip_linear_128_1536_2048` | 27.87 | 43 | 0.65 | qkv/o family (fused call) |
| **`E_32_512_3_4`** | **21.25** | **175** | 0.12 | K/V-side elementwise, 5 per layer |
| `rockchip_gelu_128_6144` | 17.48 | 15 | 1.17 | the FFN activation the pack replaces |
| `rockchip_linear_128_1536_512` | 13.52 | 35 | 0.39 | |
| **`r_128_384_4`** | **9.59** | **175** | 0.05 | rope rotation, 5 per layer |
| `E_8_128_64_4` | 4.70 | 28 | 0.17 | |
| `E_8192_4` | 3.83 | 35 | 0.11 | |
| `rmsnorm_256` + `rmsnorm_512` | 5.53 | 65 | 0.09 | |

The three bold rows plus `E_8_128_64_4`/`E_8192_4` are **70.0 ms** of Q/K-side graph work that the
reference does inside its attention kernel, and that the 43.38 ms attention row does not include.
Attack that chain, not the dequantise:

* its size (70.0 ms) is larger than the total prefill gap (70.9 ms) and much larger than the
  dequantise a port could remove;
* per layer it is ~2.0 ms, against L1's 1.65 ms gap;
* it is undoable by a *consumer* port because rope/norm must run per head and per token, exactly
  where the attention kernel already is.

## Why a plain consumer port could not have closed it

Even where a consumer does read a projection buffer (the residual stream, the rmsnorm), the saving is
only the fp32 **write**: the consumer still reads 4 B/element, int32 or fp32. At ~10 GB/s that is
0.08 ms per `n=1536, m=128` call, ~0.32 ms/layer for four calls — 11 ms per prefill, and the residual
stream has to be fp32 in any case because it accumulates across blocks.

## The fusion, and its gates

`attn.c` already owns the KV cache write (`_update_cache` and the `.cat` are in the graph today) and
the attention walk. The fused form would take the qkv planes plus their row scales and column scales,
apply `(v*a)*w` under `fp contract(off)`, run qk-norm and rope per head, write the fp16 cache, and
continue into the existing QK/softmax/PV. Gates, in order:

1. Element-wise: plane dequant + rope + norm equals the graph's `q` bitwise, per head, at `m=128`
   and `m=1`.
2. Kernel: attention output bitwise against the current path on identical inputs.
3. Model: logits `ab0fd5e8`, 297 submits / 1302 tasks, and `--which none` at the same thermal state.
4. Timing: in-process ABBA with the hook in both arms; a delta below the control's 2.2 ms spread is
   not a measurement.

## Rejected on the way here

* **Dual pack** (two groups, one dispatch): bitwise on both payloads, 1.10-1.25x **slower** than the
  shipped two dispatches (`pack-dual-rewrite.md`).
* **`SKIP_DQ` ablation**: invalid, it leaves the output buffer unwritten and the garbage activations
  slow every downstream kernel (wall 608 vs 508; M607).
* **Plane-fed attention without the rope/norm fusion**: does not exist — attention never sees the
  projection buffer (M608).
