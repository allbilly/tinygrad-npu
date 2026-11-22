# k=4096 split: cost, gate status, and what the probe proves

The split of the `n=2560, k=4096` Linear into two 2048-deep submits is measured **in-model** at
**367.0 us/call** against our shipped **403.4 us**, i.e. **-3.49 ms/token** (157.55 -> 154.06), not
the -4.8 ms implied by an unlogged 176.7 us standalone half. It is **not shipped**: the in-model
bitwise gate fails. This document records the cost, the gate, the control that makes the failure
attributable, and the probe that invalidated its own earlier comparison. It supersedes the earlier
probe claims (M135, M137, M138, M140) and the 176.7 us / 353.4 us projection.

Even if the gate passed, the split would **not** reach 153: it leaves the row at +1.41 ms against the
reference (35.232 vs 33.825 ms) and the net after the other rows at +0.63 ms. The binding constraint
is the reference's **single** 4096 submit at 352.3 us, which is faster than our two-submit pair.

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

## 2. Bisect: the per-layer rows were invalid, and why

All gates: `decode_gate.py --route logits --bitwise --tokens 128 --steps 3 --context 139`, split
depth `{4096}`, `K_SPLIT_LAYERS` as below.

**The per-layer rows in this table were not testing what they claimed.** Packing ignored
`K_SPLIT_LAYERS`: every depth-4096 tile was packed as two `k=2048` halves, so a layer *outside* the
selected set executed its two halves as **separate calls**, each dequantised (fp32 multiply by
`a*w_scale`) and summed afterwards. That sums in fp32 where the fused split sums int32 planes and
dequantises once, so the unselected layers were re-rounded. A `{1}` arm was therefore "layer 1 split
plus 31 layers re-rounded", and its INVALID result says nothing about layer 1.

| split layers | step-0 hash | abs-sum | interpretation |
| --- | --- | --: | --- |
| none (control) | `8ea1b032100af4d4` | 382432 | **GATE OK** |
| all 32 (`1,5,...,125`) | `6d68a3eb0343050d` | 382062 | the only arm where every 4096 tile used the fused split; still INVALID |
| first 16 / first 8 / first 4 / `{1,5}` / `{1}` | see logs | — | **VOID**: unselected layers re-rounded (packing bug above) |

The all-32 row is deterministic across allocation regimes: `6d68a3eb0343050d` before the build-time
arenas and again after them (`gate-pool-split32.log`), so it is not an allocation effect. With
`K_SPLIT_LAYERS` now honoured by packing, the single-layer test is `gate-pool-split1true.log`.

### The true single-layer test: still INVALID, and the size says arithmetic

With packing honouring `K_SPLIT_LAYERS`, the `{1}` arm splits layer 1 and leaves the other 31 on their
single full-K tile (`gate-pool-split1true.log`):

```
step 0   e49f44550e38a365  abs-sum 379587  max 18.6901  argmax 314
control  8ea1b032100af4d4  abs-sum 382432  max 18.5406  argmax 314
```

The abs-sum moves **0.74%** and the max logit **0.81%**. That is not an allocation effect (the
all-32 arm is byte-identical across two allocation regimes), and it is far too large for fp32
summation order (which is ~1e-6). A one-layer change that shifts logits by ~1% means the split's
*quantisation* is not the single full-depth scale on every layer, i.e. the exactness proved on the
layer-1 dump does not hold for the arm as a whole.

So the split is **not shippable**, and its 3.33 ms is not bankable. The next check, if it is ever
reopened, is to dump the activation scale of every split tile, not just layer 1's first tile: a
per-half scale is the only mechanism that produces this size.

### The repack-only control: the split is exonerated, the layout is not inert

`SPLIT_ALLOC_ONLY` with the packing fix executes the **exact full-K tile** for layer 1 (and every
other layer stays full-K), while layer 1's weights are still packed as two halves plus the stashed
full copy. Its logits (`gate-repack-only.log`):

```
repack-only  e49f44550e38a365  abs-sum 379587  max 18.6901
true {1}     e49f44550e38a365  abs-sum 379587  max 18.6901
control      8ea1b032100af4d4  abs-sum 382432  max 18.5406
```

The repack-only arm and the true split arm are **byte-identical**, and neither executes a split
GEMM. So the 0.74% shift is caused by **how layer 1's weight buffers are laid out**, not by the
split's arithmetic. Two consequences:

- the split's math is exonerated for the third time (kernel-level, layer-1 dump, and now this);
- bitwise parity across a repack is **unattainable in principle** here, because merely moving the
  same weight values to different addresses changes the logits. A uniform shift does not (the
  arena test was inert), but a change in *adjacency* does, which is the signature of a read that
  crosses a buffer boundary. That is a real defect worth finding on its own.

### The per-tile geometry dump: uniform, so not the mechanism

Every split plan in the all-32 arm reports the same parameters (`k-split/plan-geometry.log`):

```
distinct 1: (m=1, n=2560, k=2048, depth_in=4096, split_k=2048, payload_stride=4096,
             plane_slots=2, payload_offset=0)
```

So the quantiser scans the full 4096 with one row scale on every tile, both windows are at `+0` and
`+2048`, and both plane slots exist. There is no per-half scale in the construction, and the
per-tile hypothesis is refuted. The remaining difference is **execution state introduced by the
second submit**, which no host-side parameter explains.

**Ceiling, independent of that defect:** even a bitwise-perfect split leaves the row at 35.23 ms
against the reference's 33.83, i.e. **154.06**, and the whole-call wall saving is 3.33 ms. The
reference reaches 153.451 with `k_split_layers: 0`. The split is therefore a fallback worth at most
1.3 ms of the gap, never the route to the target.

Ruled out by measurement, in this tree state:

- standalone `_fused_split_pair` vs `packed_matmul_int8_fused` at exactly 2560x4096, stride 4096:
  **byte-equal**, fp16 and fp32, `max|diff| 0`;
- private payload/plane buffers: **identical hash**, so pooling is not the cause;
- `PAYLOAD_REUSE=False`: **no-op** — `_row_key` returns `None` unconditionally, so this switch
  never executed and excluded nothing (M138).

## 3. Probe: the split is self-consistent; the off arm was invalid

The probe runs with `K_SPLIT_LAYERS={1}`, `SPLIT_PROBE=True`, private buffers for the split plan,
and a params[11] dump of the dequantised output. It compares, after the forward:

1. the two int32 planes against `W @ codes` from the payload **the split itself read**;
2. the C's dequantised output against `planes * a_scale * w_scale` (host);
3. a **deferred off arm**: `packed_matmul_int8_fused` built on the construction-time `dense` tensor
   after the forward (the off arm cannot run inside the `@function` capture).

Result for layer 1:

```
SPLIT_PROBE layer=1 n=2560 scale=0.0155481054
  planes==expected True max|diff|=0
  output==expected True max|diff|=0
  unsplit==split    False max|diff|=0.263119
  unsplit==host     False
  act scale split=0.0155481054 off=0.0156403799 equal=False
  codes unequal=487/4096 first=0
```

Log: `k-split/probe-payloaddiff.log`.

Reading:

- `planes==expected` and `output==expected` prove only that the split's GEMM, sum and dequant are
  consistent with the payload the split itself used. They do not prove the split equals the unsplit.
- The `unsplit==split` and `unsplit==host` lines are **invalid as a comparison**. The payload diff
  added after that run shows the off arm's activation scale is **0.0156403799** against the split's
  **0.0155481054**, with **487/4096** codes differing from index 0. The deferred arm read a
  different activation (the construction-time tensor, not the replay buffer), so `0.263119` is two
  activations, not two GEMMs.
- Therefore the earlier "input side" localisation is **withdrawn**. The gate still says the split
  changes the logits; the probe no longer says where.

### The input dump: the split is bitwise correct on its actual input

The split's C now copies the input floats it reads to `params[12]`. Re-running the probe:

```
SPLIT_PROBE layer=1 n=2560 scale=0.0155481054
  planes==expected True max|diff|=0
  output==expected True max|diff|=0
  input==construction False max|diff|=0.323242
  unsplit==split True  max|diff|=0
  unsplit==host  True
  act scale split=0.0155481054 off=0.0155481054 equal=True
  codes unequal=0/4096
```

So:

- the construction-time tensor is **not** the executed activation (0.323 apart); that is why the
  earlier off arm was invalid, and it confirms the payload-scale mismatch;
- on the activation the split **actually read**, the unsplit kernel gives **exactly** the split
  result (`max|diff| 0`) and both equal the host product;
- the codes are identical (0/4096 differ).

The split's arithmetic, quantisation and delivery are therefore **proven correct**. The gate failure
is **not** in the split's computation. Log: `k-split/probe-inputdump.log`.

The layer-1 output comparison confirms it on the **gate's own prompt** (128 tokens, context 139;
the earlier oracle-prompt run was the wrong input, M142):

```
layer1 split   (1, 2560)
layer1 control (1, 2560)
bitwise equal True   max|diff| 0   equal 2560/2560
```

So the gate's INVALID result is **not** layer 1's output. The split's presence must perturb another
layer or the executor (buffer aliasing/schedule), or the gate reference is at fault. Files:
`k-split/layer1-gate-split.npy`, `k-split/layer1-gate-control.npy`.

The reference precedent in section 3b still stands: the construction can be exact, and its own
implementation delivers it as two separate programs with per-part payload copies.

For Qwen3.5-4B specifically, the reference's recorded retime receipt
(`candidate-retime-20261117-qwen35-4b/receipt.json`) shows:

- no `ONPU_INT8_K_SPLIT` in the command or in the 41-key effective environment;
- `metrics.measured_ids_identical: true`, which compares the **three measured runs with each other**,
  not against a stock or reference path;
- `timing_validity: PASS`.

So its Qwen4B number is **timing-valid, not bitwise-certified**, and its split is off. It has no
bitwise parity problem there because it runs neither the split nor a bitwise gate; our
`decode_gate --bitwise` is stricter than the reference's own acceptance.

## 3b. Reference precedent: its split is exact, and rejected for speed

The reference tree has the same construction. `tinygrad/llm/kernels/rockchip_int8.py` splits a padded
depth into K<=2048 parts when `ONPU_INT8_K_SPLIT` is set, reuses the full-depth quantisation scale,
copies the payload header plus the part's codes into a stand-alone payload per part
(`_split_payload`), runs one `raw_int8_matmul` program per part, and sums the int32 tensors before a
single dequantisation. Its own record (`~/oNPU/plan.md:1132-1134`):

> The exact INT8 K-split candidate was measured against a fresh ChatGLM3-6B control ... **Generated
> IDs match exactly**, but the candidate is slower: TTFT 2792 ms versus 2750 ms, prefill proxy 45.8
> versus 46.5 tok/s, decode 3.619 versus 3.708 tok/s. **K-split arithmetic is correct**; the extra
> two-task submission per projection raises decode submissions from 14,301 to 26,838.

`ONPU_INT8_K_SPLIT` defaults off, is excluded from the ChatGLM recipe, and has no Qwen3.5 entry in
`onpu/rockchip_options.py`. The 153.451 reproduction's own startup record
(`ref-profile-repro/run.log`) prints **`"k_split_layers": 0, "grouped_split_layers": 0`**, and its
`run.sh` exports no `ONPU_INT8_K_SPLIT`. That run therefore issues 96 single `2560_4096` submits;
the split is not part of the reference's Qwen4B number at all.

Consequences for this work:

- The construction **can** be bitwise-exact in the reference's delivery (separate per-part payloads,
  two programs). That does **not** prove our one-payload/two-window variant exact; our INVALID gate
  is a delivery difference relative to that design, not an arithmetic impossibility.
- The reference delivers it as two separate programs with per-part payload copies; ours is one fused
  C function with two submits into one payload. That is the first place to look.
- The reference's split lost on **speed** (submissions nearly doubled). Ours is measured at 353.4 us
  vs 403.4, so it wins on this row — but only an in-model measurement after the gate passes proves
  it, which is why the gate is not optional.

## 3c. In-model cost: 3.49 ms, not 4.8

Two logged censuses, same one-token harness as the baseline:

| configuration | 4096-family calls | submit us/call | submit total |
| --- | --: | --: | --: |
| shipped, no split | 96 x `2560_4096` | 403.4 | 141.231 |
| split depth-4096 Linears only | 64 x `2560_4096` + 32 x `2560_2048` | 404.7 / 370.6 (2 submits) | 143.316 |
| split **every** 4096-deep tile | 96 x `2560_2048` | **367.0** (2 submits) | **137.741** |

Logs: `k-split/census-split.log`, `k-split/census-split-all.log`. The all-tile split saves
**3.49 ms**; the depth-4096-only split saves 0.97 ms because the other 64 calls are 4096-deep tiles
of the 9216-deep ffn_down and are excluded by `K_SPLIT_DEPTHS={4096}`.

Projection with 16.32 residual: **154.06 ms**, i.e. +0.61 against 153.451. The row after the split is
35.232 ms against the reference's 33.825; to match the reference the pair needs 360.4 us, and to match
153.20 it needs 358.1 us. The reference does it with **one** 4096 submit at 352.3 us, which is faster
than our pair — that single-submit gap is the remaining lever, not the split.

A standalone ABBA (`k-split/split-pair-time.log`) gives full 481.5 us vs pair 442.7 us (ratio 0.919),
consistent with the in-model 403.4/367.0 (0.910), and `full==pair True max|diff| 0`. The old
176.7 us figure does not appear in any artefact and is withdrawn.

## 4. Next discriminator

The split's maths is now excluded. The only untested layer is the **model-level layer-1 output**:

1. dump the split plan's dequantised output (`params[11]`) for layer 1 in the split run;
2. add the same dump to the **unsplit** plan for layer 1 and run the control (`K_SPLIT_4096=False`)
   on the same prompt and token;
3. compare the two layer-1 outputs bitwise.

If they are identical, the gate failure is outside layer 1 (downstream graph or the frozen
reference) and the split can be re-gated with confidence; if they differ, the model is feeding or
consuming the split layer differently from the unsplit one, and that binding is the defect.

### The 129-layer comparison

All 129 Linears were dumped in the split arm (`K_SPLIT_DEPTHS={4096}`, `K_SPLIT_LAYERS=None`) and
the control on the gate's prompt:

```
layers 129, equal 6/129
first bad: layer 4 (1,2560) max|diff| 0.00516
           layer 5 (1,2560) max|diff| 0.01004
```

Layer **1** — the first split layer — is bitwise equal, and so are layers 0, 2, 3. The first
difference is at **layer 4**, which is **not** split (split indices are 1,5,9,...). The split kernel
is therefore exonerated; the divergence is a tiny perturbation that appears in an **unsplit** layer
after the split layer and then propagates.

That is not consistent with a wrong GEMM. It is consistent with one of: a dump-alignment artefact
(a layer called twice at m=1, where the cached plan keeps the first dump buffer), or a schedule/
buffer effect induced by the split plan's presence. The next two checks decide:

1. verify each layer is called once at m=1 in the decode step (duplicate keys would make the
   "last write wins" dump stale);
2. gate the **allocated-but-unsplit** arm: build the split plan but run layer 1 through the unsplit
   branch. If it reproduces the tiny divergence, allocation/schedule is the cause; if it passes,
   split execution is.

The first 129-layer comparison was invalid, and the call-count check found why: layers
`0,4,8,...,124` are called **3 times** at m=1 (capture/replay) and layer 128 (lm_head) **22 times**
(vocab pieces), while the 32 split layers are called once. The plan cache bakes the **first** dump
buffer, so a last-write-wins dump read buffers that were never written. The reported "first
divergence at layer 4" was that artefact (layer 4 is a 3-call layer; layer 6, which was equal, is a
once-called layer). The corrected comparison uses first-wins and is in `k-split/layers2-*.npz`.

### The allocated-but-unsplit arms: the split's arithmetic is not the cause

The first control ran the **first 2048 half** through a 4096-wide call (`i += 2` skipped the second
half), which is a different computation, so it tested nothing. It also built and **called** the split
plan, so "buffers exist" and "a split call entered the graph" were confounded. Both defects are fixed:
the full-K packed tile is now kept for the control (`_ALLOC_ONLY_FULL`), and `build_only=True`
constructs the plan without calling it.

With the exact full-K tile executed (`gate-alloc-only2.log`):

```
step 0   0d7c1118a043e85a  abs-sum 377059  max 18.2525  argmax 314
GATE INVALID
```

That hash is **identical to the split-`{1}` arm** (`0d7c1118a043e85a`, section 2) while the control is
`8ea1b032100af4d4`. A full-K GEMM and a 2x2048 split cannot produce identical logits by chance: the
value that changed the model is the **presence of the split call in the capture graph**, not the
split's arithmetic. Its own input dump already proved the arithmetic exact (`max|diff| 0`).

`gate-alloc-only3.log` builds the plan buffers **without** a call in the graph, and still produces
`0d7c1118a043e85a`. Three arms therefore agree exactly while executing two different GEMMs:

| arm | executed | step-0 hash |
| --- | --- | --- |
| control | full-K, no plan | `8ea1b032100af4d4` |
| plan built, no call | full-K | `0d7c1118a043e85a` |
| plan built + call | full-K | `0d7c1118a043e85a` |
| split `{1}` | 2x2048 | `0d7c1118a043e85a` |

**The allocation alone changes the model's logits.** The plan allocates 4,160 B of payload and
20,480 B of planes through `dev.allocate`; nothing else differs. So the gate's INVALID is not
evidence about the split at all, and it is not safe to say the split is "blocked by its own gate"
until the address-sensitive consumer is found: any two builds that allocate differently will fail a
bitwise comparison, whatever the kernel does.

Next: find the first layer whose output differs between the control and the alloc-only arm, keyed by
call index (the multi-call layers need all calls, M143). A 24 KB allocation shifting it means some
kernel reads a buffer whose contents depend on where the allocator placed the next mapping.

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
