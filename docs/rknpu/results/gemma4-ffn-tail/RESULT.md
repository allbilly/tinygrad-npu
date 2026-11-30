# Gemma4 FFN tail: one kernel from the INT8 planes

**Verdict: bit-exact, and a measured loss in its current shape. `FFN_TAIL_NATIVE` stays False.**

## What it does

`extra/rockchip/ffn_tail_native.py` reads the gate/up int32 planes, dequantises them with the fused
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

`prefill_sites.py`, same build, 128-token prefill:

| arm | tail kernels | activation kernels | GEMM class | wall |
| --- | --: | --: | --: | --: |
| tail off | 0 | `E_524288_3` 30.46 + `rockchip_gelu` 17.41 | 362.72 | 534.9 |
| tail on | **72.98** (20 x 2.64 + 15 x 1.35) | 0 | 351.28 | **583.8** |

`prefill_split.py` class split:

| class | off | on |
| --- | --: | --: |
| dequantise | 48.27 | **16.81** |
| sync | 19.05 | 24.72 |
| residual | 173.78 | 232.95 |
| wall | 541.69 | 566.26 |

So the fusion does what it promised on the dequantise class (**-31.5 ms**) and the 15 narrow blocks'
activation disappears, but the pack kernel is 73.0 ms for 86.5M elements (0.84 ns/element, the
fastest rate this tree has for that arithmetic) and the call's sync grows, so the prefill wall moves
**+24 to +49 ms**. It is break-even at best.

## Why it cannot win as written

The saving is the fp32 intermediate, and the pack kernel still has to *read* the same int32 planes the
dequantise read. Removing the in-call dequantise is worth 31.5 ms; re-reading those planes inside the
pack costs about that much again. A win needs the pack to run *inside* the submit's tail (no second
pass over the planes), which is a change to `_fused_source`, not a kernel behind it.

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
