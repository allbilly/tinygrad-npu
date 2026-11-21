# k=4096 split: gate status and what the probe now proves

The split of the `n=2560, k=4096` Linear into two 2048-deep submits is measured at **353.4 us**
(2 x 176.7) against our shipped **403.4 us**, worth **-4.8 ms/token** (157.55 -> ~152.7). It is
**not shipped**: the in-model bitwise gate fails. This document records the state of that gate,
the control that makes the failure attributable, and the probe result that locates the direction
of the defect. It supersedes the earlier probe claims (M135, M137, M138).

## 1. Control: the frozen reference is valid for this tree

`docs/rknpu/results/k-split/ref` was captured from the fused tree. Re-gating the **unmodified**
arm (`K_SPLIT_4096=False`, everything else as shipped) reproduces it:

```
step 0   8ea1b032100af4d4  abs-sum 382432  max 18.5406  argmax 314
step 1   fbbc97ceaa151b0f  abs-sum 381441  max 18.5246  argmax 3712
step 2   648d9f579f305e56  abs-sum 382887  max 18.9151  argmax 3712
GATE OK
```

This control was missing while the split was bisected. Without it, six INVALID results shared one
possible cause (a stale reference). With it, **the split is the variable**: the same tree, same
reference, same command, passes with `K_SPLIT_4096=False` and fails with it on.

## 2. Bisect: one layer is enough to fail

All gates: `decode_gate.py --route logits --bitwise --tokens 128 --steps 3 --context 139`, split
depth `{4096}`, private split buffers, `K_SPLIT_LAYERS` as below.

| split layers | step-0 hash | abs-sum | result |
| --- | --- | --: | --- |
| none (control) | `8ea1b032100af4d4` | 382432 | **GATE OK** |
| all 32 (`1,5,...,125`) | `6d68a3eb0343050d` | 382062 | INVALID |
| first 16 | `071b5cd2f1f00661` | 380658 | INVALID |
| first 8 | `a58e8a0cbd42fc78` | 384633 | INVALID |
| first 4 (`1,5,9,13`) | `3ed33e5b9230ea05` | 380365 | INVALID |
| `{1,5}` | `2c9c2306bac8af13` | 380542 | INVALID |
| `{1}` | `0d7c1118a043e85a` | 377059 | INVALID |

The 32 depth-4096 linears are construction indices `1,5,9,...,125` (129 linears total). One split
layer changes the logits by ~1.4% in abs-sum; the greedy token diverges only at step 2.

Ruled out by measurement, in this tree state:

- standalone `_fused_split_pair` vs `packed_matmul_int8_fused` at exactly 2560x4096, stride 4096:
  **byte-equal**, fp16 and fp32, `max|diff| 0`;
- private payload/plane buffers: **identical hash**, so pooling is not the cause;
- `PAYLOAD_REUSE=False`: **no-op** — `_row_key` returns `None` unconditionally, so this switch
  never executed and excluded nothing (M138).

## 3. Probe: the split is self-consistent, the unsplit is not equal to it

The probe now runs with `K_SPLIT_LAYERS={1}`, `SPLIT_PROBE=True`, private buffers for the split
plan, and a params[11] dump of the dequantised output. It compares, after the forward:

1. the two int32 planes against `W @ codes` from the payload **the split itself read**;
2. the C's dequantised output against `planes * a_scale * w_scale` (host);
3. the **deferred off arm**: `packed_matmul_int8_fused` on the **same realized activation**, run
   after the forward (the off arm cannot run inside the `@function` capture).

Result for layer 1's real activation:

```
SPLIT_PROBE layer=1 n=2560 scale=0.0155481054
  planes==expected True max|diff|=0
  output==expected True max|diff|=0
  unsplit==split    False max|diff|=0.263119
  unsplit==host     False
```

Reading:

- The split's GEMM, sum and dequant are **exactly** the arithmetic the host predicts from the
  payload the split used. Its own chain is not the defect.
- The **unsplit** kernel, on the same activation, produces something else (`0.263` max difference,
  ~1.4% of an output of magnitude ~18 — the same order as the gate's abs-sum change).
- `unsplit==host False` says the difference is already in the **activation quantisation**: the
  unsplit does not use the split's codes (or scale), or vice versa.
- The control gate says the **unsplit** arm is the one that matches the frozen reference. So the
  split's payload is the diverging input, not its GEMM.

So the remaining defect is on the split's **input side**: the row scale and/or the codes written
for the 4096-deep payload. The probe's `expected` is built from those same codes, which is why
"planes==expected" passed while the model diverged; the comparison that breaks the circularity is
the deferred unsplit arm.

## 4. Next discriminator

Dump both payloads after the forward and diff them:

- the split plan's private payload (codes at `+64`, scale in bytes 0-3);
- the pooled payload left by the deferred unsplit call on the same activation.

Expect one of:

| finding | meaning | fix |
| --- | --- | --- |
| scales differ | `depth_in` / row addressing differs between the paths | correct the split's row base or depth |
| first 2048 codes equal, second 2048 differ | the quantiser writes only the first half, or writes at the wrong stride | correct the qz window/stride |
| all codes differ | a different row or a different dtype path | correct `row_offset` / `in_half` |
| codes equal, scale equal | the difference is elsewhere in the unsplit arm | re-open the weight/dequant join |

Only after that: re-gate `{1}`, then all 32, then a paired 3+3 and the 7-step run before any claim
of 153.

## 5. Reproduction

```
# control
K_SPLIT_4096 = False
.venv/bin/python extra/rockchip/decode_gate.py --route logits --bitwise \
  --tokens 128 --steps 3 --context 139 --reference docs/rknpu/results/k-split/ref

# split, one layer
K_SPLIT_4096 = True; K_SPLIT_DEPTHS = {4096}; K_SPLIT_LAYERS = {1}; K_SPLIT_PRIVATE = True
# same command

# probe (sets K_SPLIT_4096, K_SPLIT_DEPTHS = None, SPLIT_PROBE = True; keeps K_SPLIT_LAYERS = {1})
DEV=CPU:CLANG .venv/bin/python extra/rockchip/run_split_probe.py
```

The diagnostic constants are working-tree only; the shipped configuration remains
`K_SPLIT_4096 = False`. The gate reference is `docs/rknpu/results/k-split/ref/fused.json`.
