# k=4096 split: retired — negative value, and unshippable bitwise

**The split is retired.** The single `n=2560, k=4096` submit is **340.2 us/call** after the `0xb1`
CBUF fix, and the split's own in-model pair is **367.0 us/call**: the split is **+26.8 us/call**,
**+2.57 ms/token** (`decomposition-inmodel.md` §5). It also cannot ship bitwise — the repack-only
control shows the parity failure is in the weight layout, not the split arithmetic (§2). The old
"154.06 with the split" ceiling was a projection against the pre-fix 403.4 us row and is not a live
route (see §4). Decode is already at **151.79 ms/token against the reference's 153.451**
(`cbuf-fix-7step/report.json`).

This document records the cost, the gate, the controls that make the failure attributable, and the
probe results, so that the work is not repeated. It supersedes the earlier probe claims (M135, M137,
M138, M140) and the 176.7 us projection.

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

The same control, re-run after the CBUF fix, prints the identical hashes (`k-split/gate-cbuf-fix.log`):

```
step 0   8ea1b032100af4d4  abs-sum 382432  max 18.5406  argmax 314
GATE OK
```

so the `0xb1` bank change is byte-identical to the pre-fix model and the frozen reference is still
the right control for every arm below.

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

### The true single-layer test: INVALID, and the size says arithmetic

With packing honouring `K_SPLIT_LAYERS`, the `{1}` arm splits layer 1 and leaves the other 31 on their
single full-K tile (`gate-pool-split1true.log`):

```
step 0   e49f44550e38a365  abs-sum 379587  max 18.6901  argmax 314
control  8ea1b032100af4d4  abs-sum 382432  max 18.5406  argmax 314
```

The abs-sum moves **0.74%** and the max logit **0.81%**. That is not an allocation effect (the
all-32 arm is byte-identical across two allocation regimes), and it is far too large for fp32
summation order (which is ~1e-6), which pointed at the split's quantisation path.

### The repack-only control: the split arithmetic is exonerated, the layout is not inert

`SPLIT_ALLOC_ONLY` with the packing fix executes the **exact full-K tile** for layer 1 (and every
other layer stays full-K), while layer 1's weights are still packed as two halves plus the stashed
full copy. Its logits (`gate-repack-only.log`):

```
repack-only  e49f44550e38a365  abs-sum 379587  max 18.6901
true {1}     e49f44550e38a365  abs-sum 379587  max 18.6901
control      8ea1b032100af4d4  abs-sum 382432  max 18.5406
```

The repack-only arm and the true split arm are **byte-identical**, and the repack-only arm executes
no split GEMM. So the 0.74% shift comes from **how layer 1's weight buffers are laid out**, not from
the split's arithmetic. Two consequences:

- the split's math is exonerated at three levels (kernel-level comparison, layer-1 dump, and this
  control);
- **bitwise parity across a repack is unattainable** here, because merely moving the same weight
  values to different addresses changes the logits. A uniform shift does not (the arena test was
  inert), but a change in *adjacency* does, which is the signature of a read that crosses a buffer
  boundary. That is a real defect worth finding on its own, and it is why no repack-based change,
  including this split, can be shipped on the bitwise gate.

### The per-tile geometry dump: uniform, so not the mechanism

Every split plan in the all-32 arm reports the same parameters (`k-split/plan-geometry.log`):

```
distinct 1: (m=1, n=2560, k=2048, depth_in=4096, split_k=2048, payload_stride=4096,
             plane_slots=2, payload_offset=0)
```

So the quantiser scans the full 4096 with one row scale on every tile, both windows are at `+0` and
`+2048`, and both plane slots exist. There is no per-half scale in the construction, and the
per-tile hypothesis is refuted.

Ruled out by measurement, in this tree state:

- standalone `_fused_split_pair` vs `packed_matmul_int8_fused` at exactly 2560x4096, stride 4096:
  **byte-equal**, fp16 and fp32, `max|diff| 0`;
- private payload/plane buffers: **identical hash**, so pooling is not the cause;
- `PAYLOAD_REUSE=False`: **no-op** — `_row_key` returns `None` unconditionally, so this switch
  never executed and excluded nothing (M138).

## 3. Probe: the split is bitwise correct on its actual input

The probe runs with `K_SPLIT_LAYERS={1}`, `SPLIT_PROBE=True`, private buffers for the split plan,
and a params[11] dump of the dequantised output. It compares, after the forward:

1. the two int32 planes against `W @ codes` from the payload **the split itself read**;
2. the C's dequantised output against `planes * a_scale * w_scale` (host);
3. a **deferred off arm**: `packed_matmul_int8_fused` built on the construction-time `dense` tensor
   after the forward (the off arm cannot run inside the `@function` capture).

The first run's off arm was invalid, because it read the construction-time tensor rather than the
replay activation: its payload showed act scale **0.0156403799** against the split's
**0.0155481054** with **487/4096** codes differing, so its `max|diff| 0.263119` compared two
activations, not two GEMMs (M140). The split's C now copies the input floats it reads to `params[12]`,
and re-running the probe against the split's own dumped input gives:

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

- the construction-time tensor is **not** the executed activation (0.323 apart), which is why the
  first off arm was invalid;
- on the activation the split **actually read**, the unsplit kernel gives **exactly** the split
  result (`max|diff| 0`) and both equal the host product;
- the codes are identical (0/4096 differ).

Log: `k-split/probe-inputdump.log`. The split's arithmetic, quantisation and delivery are therefore
exact; the model-level difference is the layout effect of §2, not the split.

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

## 3c. In-model cost: the split is 2.57 ms slower than the shipped submit

The split's pair was measured at two depths (`k-split/census-split.log`, `k-split/census-split-all.log`).
Both censuses ran against a **pre-fix** 403.4 us row, which was itself the `0x48` CBUF defect (M163),
so only the split's own 367.0 us transfers; the single-submit column below is the post-fix
measurement:

| configuration | 4096-family calls | us/call | total ms/token | nature |
| --- | --- | --: | --: | --- |
| shipped, no split, post-fix | 96 x `2560_4096` | **346.9** | **33.302** | in-model `steady-census-cbuf-fix.log`; the standalone probe reads 340.2 |
| split **every** 4096-deep tile | 96 x `2560_2048` | 367.0 (2 submits) | 35.232 | measured, `k-split/census-split-all.log` |
| split depth-4096 Linears only | 64 x `2560_4096` + 32 x `2560_2048` | 404.7 / 370.6 (2 submits) | 143.316 (96 calls) | measured on the **pre-fix** 403.4 row, `k-split/census-split.log`; historical, not a candidate |

The all-tile split is **+26.8 us/call**, i.e. **+2.57 ms/token** slower than the single submit it
was meant to fix. A standalone ABBA (`k-split/split-pair-time.log`) gives full 481.5 us vs pair
442.7 us (ratio 0.919) on the pre-fix 403.4 us row; it corroborates the 0.91 ratio, nothing more.

## 4. What was tried before the layout effect was isolated

Kept because each closed a route that would otherwise be re-tested.

- **The layer-level bisect.** The first 129-layer comparison was invalid, and the call-count check
  found why: layers `0,4,8,...,124` are called **3 times** at m=1 (capture/replay) and layer 128
  (lm_head) **22 times** (vocab pieces), while the 32 split layers are called once. The plan cache
  bakes the **first** dump buffer, so a last-write-wins dump read buffers that were never written.
  The reported "first divergence at layer 4" was that artefact. The corrected comparison uses
  first-wins and is in `k-split/layers2-*.npz`. The allocated-but-unsplit arms then showed that the
  allocation alone (`0d7c1118a043e85a`, three arms with two different GEMMs) changes the logits,
  which is the same defect the repack control later pinned to buffer adjacency (M149, M150, M162).
- **The "leaves the row at +1.41 ms" ceiling.** 403.4 -> 367.0 was projected to leave the row at
  35.232 ms against the reference's 33.825, which was the reason the split looked worth a gate at
  all. Both sides of that projection were pre-fix: after the `0xb1` fix the row is **32.659** against
  **33.821**, 1.16 ms *ahead*. The projection is deleted rather than corrected to a smaller number —
  there is nothing left for a split to reach.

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
`K_SPLIT_4096 = False`, and no code path in the shipped tree enables the split. The gate reference is
`docs/rknpu/results/k-split/ref/fused.json`; the post-fix gate is `k-split/gate-cbuf-fix.log`.

## Appendix: the two-submit merge, and why it was not worth building

Before the retirement was re-read, the two submits of a shared-scale split were merged into one
`int8_task_plan_multi` chain (two sources x 3 cores = 6 bodies) to remove one submit's fixed cost. It
built correctly - `split_k=2048 split_merged=True tasks=6 | split: tasks=3`, i.e. the submit's `number`
field doubles as it must - and it was then **reverted unmeasured**, because this path ships disabled:
`K_SPLIT_4096 = False`, `paired` requires `part.shape[0] == 1 and K_SPLIT_4096`, and §1 above already
prices the split at **+26.8 us/call**. A merge that makes a retired path marginally less bad is dead
code, and it would have changed the submit count of nothing.

**The trap it exposed, which is not specific to this path.** `_FUSED_PLANS` is keyed on the *argument
tuple* (`m, n, k, depth_in, cores, column_offset, row_stride, row_offset, k_offset, plane_offset,
split_k, weight_b_dma, ...`). A feature selected by a module constant alone is **not** in that key, so
an A/B that toggles the constant and rebuilds with identical buffers gets the **first arm's plan
object back** - measured: `merged.split_merged=True, split.split_merged=True`, same object, and the
"split" arm silently re-measured the merged configuration. `_FusedKey` carries the flag and so does the
emitted C, but the plan cache short-circuits before either is consulted.

So any arm that differs only by a module constant must either clear `_FUSED_PLANS` between arms or vary
a real argument. This is the same failure as the PROGRAM/PLAN reuse rule in AGENTS.md, with the
mechanism written down: a silent second-arm reuse produces two identical readings, which then look like
a clean null result rather than a broken experiment.
