# Gemma4 FFN tail: one kernel from the INT8 planes

**Verdict: bit-exact, and a measured loss in its current shape. `FFN_TAIL_NATIVE` stays False.**

## What it does

`extra/rockchip/kernels/cpu/ffn_tail_native.py` reads the gate/up int32 planes, dequantises them with the fused
Linear's own expression (`(float)raw * a * w`, contraction off), applies the graph's `gelu_tanh`
float4 body, and writes fp32. It replaces the in-call dequantise plus the separate activation kernel
for gemma4's 35 FFN blocks.

Layouts handled: one buffer with both halves (the 15 blocks whose fused gate/up is <= 12288 wide) and
two buffers tiled at the gate width (the 20 blocks at 24576).

## Gates

| gate | result |
| --- | --- |
| kernel vs numpy, real geometries up to 128x12288 | max abs 2.8e-09 (the numpy `exp2` differs from the graph polynomial; this is a magnitude check) |
| planes vs the control dequantise (`probe_ffn_tail_block.py`) | **0.0 diff** after the part-blocked fix |
| model logits, tail off vs on, two repeats | **bitwise True, 0 of 262144 differ**, hashes repeat per arm |

## Measured cost, in-model

`prefill_sites.py`, same build, same script, one arm at a time (the earlier comparison was invalid:
`prefill_sites.py` writes a fixed JSON path, so the second run overwrote the "control"):

| kernel | off | on | delta |
| --- | --: | --: | --: |
| `rockchip_linear_128_12288_1536` (its dequantise removed) | 184.19 | 151.84 | **-32.35** |
| `rockchip_gelu_128_6144` (removed) | 17.35 | 0.00 | -17.35 |
| `rockchip_ffn_tail_128_12288_sep` | 0.00 | **52.74** | +52.74 |
| `rockchip_ffn_tail_128_6144` | 0.00 | **20.24** | +20.24 |
| `E_524288_3` | 30.45 (20 calls) | 30.12 (**55 calls**) | -0.33 |
| `rockchip_linear_128_256_1536` (not touched by the change) | 7.35 | 18.31 | **+10.96** |
| `E_32_512_3_4` | 14.33 | 17.84 | +3.51 |
| total attributed | 521.0 | 559.9 | **+38.9** |

`prefill_split.py` agrees on the class that moved: dequantise 48.27 -> 16.81 ms.

So the fusion removes **49.7 ms** of real work (32.35 of in-call dequantise + 17.35 of activation) and
costs **72.98 ms** in the pack kernel. Two further terms make it worse than that arithmetic:

- **`E_524288_3` did not disappear.** It went from 20 wide calls (1.52 ms) to 55 narrow ones
  (0.547 ms) at the same total. The graph's activation kernel was absorbing neighbouring elementwise
  work, so replacing it with a standalone kernel only redistributes that work, it does not remove it.
- **A 10.96 ms regression on `rockchip_linear_128_256_1536`**, a projection the change never touches:
  the extra plane buffer is allocated during capture, which moves every later device mapping (the
  `M150` hazard).

## Why it cannot win as written

Two independent reasons, both measured:

1. **The planes are in DRAM either way.** The NPU writes them and both the in-call dequantise and
   this kernel read them back. Moving the pack "inside the submit's tail" does not avoid that read;
   the only thing it can avoid is the fp32 intermediate, which this kernel already avoids.
2. **The graph's activation kernel is not just the activation.** Splitting it out exposes the
   elementwise work it had fused. A win needs the pack to *absorb the down projection's quantise as
   well*, so the whole tail (dequantise + activation + requantise) leaves the graph as one op -- and
   even then the arithmetic is marginal: 49.7 + ~13 (quantise) removed against ~73 of pack.

## Artifacts

- `gate.log`: two-arm logits comparison, `bitwise True`, 35 takeovers.
- `split-on.json`, `split-on2.json`: `prefill_split.py` with the tail on.
- `sites-on.log`: per-kernel table with `rockchip_ffn_tail_*` rows.
- Probes: `test_ffn_tail.py` (kernel vs numpy), `probe_ffn_tail_block.py` (planes vs control),
  `check_ffn_tail.py` (two-arm logits).

## Bugs this cost, all fixed and worth knowing

| symptom | cause |
| --- | --- |
| finite but wrong values on every pooled row, exact on the serial path | the pool helper decoded the packed args buffer where it receives the context array |
| segfault | baked scale pointer read from `args + 5/6` after the two scale tensors were removed from the call |
| max abs 10.4 against the control | the plane buffer is **part-blocked by core** (`parts=((0,4096),(4096,4096),(8192,4096))`), not row-major |
| `ALLOW_DEVICE_USAGE` assert in capture | `raw_out=True` builds a `from_blob` view on the first call; now scoped with `Context(ALLOW_DEVICE_USAGE=1)` |
| 72 recompiles per prefill | including `gelu_native._MATH` made thread_split key its transform on `gl_row_range`; the exp2 is now inlined and renamed |
