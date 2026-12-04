# Review: `k-split-gate.md` and `decomposition-inmodel.md`

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Adversarial, read-only audit. Every number below was either recomputed from the named artefact with a
short command or taken verbatim from the measured record supplied with the brief. Nothing was run on
the NPU. No existing file was edited.

Settling artefacts:

| short name | path |
| --- | --- |
| census | `docs/rknpu/results/steady-census-submit.log` (submit-only block) |
| ref profile | `docs/rknpu/results/ref-profile-repro/report.json` (`native_execution.decode.profile`, `runs` 46) |
| 7step | `docs/rknpu/results/steady-7step/report.json` |
| fused2 | `docs/rknpu/results/steady-fused2/report.json` |
| frozen gate ref | `docs/rknpu/results/k-split/ref/fused.json` |
| ledger | `mistake.md` M134-M139 and the guard table |

---

## Doc 1 — `docs/rknpu/results/k-split-gate.md`

### K1 — blocker: five of the six INVALID gate rows exist only in this document

- location: §2 "Bisect: one layer is enough to fail", table rows `all 32`, `first 16`, `first 8`,
  `first 4`, `{1,5}`; and the `{1}` row.
- quoted:
  > `| all 32 (1,5,...,125) | 6d68a3eb0343050d | 382062 | INVALID |`
- conflicting values: none. The problem is provenance. `grep -rl` over `docs/` and `extra/` finds the
  hashes `6d68a3eb0343050d`, `071b5cd2f1f00661`, `a58e8a0cbd42fc78`, `3ed33e5b9230ea05`,
  `2c9c2306bac8af13` and `0d7c1118a043e85a` **only inside this markdown file**. The control hashes have
  an artefact (`docs/rknpu/results/wordload-render/parity/ctl1.log`, `gate_off.json`, `gate_sp.json`,
  `gate_wl2.json`, `ctl2.log`, all byte-identical to the doc). The six split arms have no log at all.
- artefact that should settle it: `decode_gate.py` writes a step table; save each arm's output (e.g.
  `docs/rknpu/results/k-split/gate-<arm>.log`) and cite the path beside the row.
- recommended fix: add a `log` column to the §2 table naming one committed file per arm, or mark the
  six rows "transcribed from the session, no saved log".

### K2 — blocker: the probe output is not in any artefact either

- location: §3 "Probe: the split is self-consistent, the unsplit is not equal to it", the fenced block;
  and §5 line "`DEV=CPU:CLANG .venv/bin/python extra/rockchip/run_split_probe.py`".
- quoted:
  > `SPLIT_PROBE layer=1 n=2560 scale=0.0155481054`
  > `  unsplit==split    False max|diff|=0.263119`
- conflicting values: the only committed probe log is `docs/rknpu/results/k-split/inmodel-probe.log`,
  which holds the **superseded** pre-correction output (`probe tiles prepared: [(0, 0)]`,
  `SPLIT_PROBE c0=0 k_offset=0 max|diff|=28.6952 elementwise_equal=False`, the M135 stale-read
  number). A `grep` for `unsplit==split` or `SPLIT_PROBE layer=` across `docs/` returns only the doc
  itself.
- artefact that should settle it: a captured stdout of `run_split_probe.py` with the layer-keyed
  probe.
- recommended fix: commit the corrected probe stdout to `docs/rknpu/results/k-split/` and cite it in
  §3; delete or rename `inmodel-probe.log` so the 28.6952 line cannot be mistaken for current output.

### K3 — blocker: §5's reproduction recipe does not reproduce the probe in §3

- location: §5 Reproduction, fenced block.
- quoted:
  > `# probe (sets K_SPLIT_4096, K_SPLIT_DEPTHS = None, SPLIT_PROBE = True; keeps K_SPLIT_LAYERS = {1})`
  > `DEV=CPU:CLANG .venv/bin/python extra/rockchip/run_split_probe.py`
- conflicting values: `extra/rockchip/run_split_probe.py` sets `K_SPLIT_4096 = True`,
  `K_SPLIT_DEPTHS = None`, `SPLIT_PROBE = True` and **does not touch `K_SPLIT_LAYERS`**, so the run
  inherits the working-tree constant `K_SPLIT_LAYERS: set[int] | None = {1}`
  (`extra/rockchip/kernels/npu/npu_linear.py:1018`). With `K_SPLIT_DEPTHS = None` the split fires on every
  4096-deep tile and `K_SPLIT_PRIVATE` defaults `True` (line 1019). So "keeps `{1}`" is true only
  because of an uncommitted constant, not because the script sets it.
  The gate reproduction in the same block has the mirror problem: it shows an assignment
  (`K_SPLIT_4096 = False` / `= True; K_SPLIT_DEPTHS = {4096}; K_SPLIT_LAYERS = {1}; K_SPLIT_PRIVATE = True`)
  where `decode_gate.py` has no such flags, so the only executable form is "hand-edit
  `npu_linear.py:1011-1019` (`K_SPLIT_4096`, `K_SPLIT_DEPTHS`, `K_SPLIT_LAYERS`, `K_SPLIT_PRIVATE`) first". At the current file state that edit makes the documented control
  line (`K_SPLIT_4096 = False`) not what the tree contains.
- artefact that should settle it: the argv/env of the probe and gate runs (a `receipt.json`), or
  `run_split_probe.py` setting `NL.K_SPLIT_LAYERS` explicitly.
- recommended fix: make `run_split_probe.py` set `NL.K_SPLIT_LAYERS = {1}` itself and record the
  constant values it ran with; state in §5 that the gate arms are constant edits, not flags, and name
  the lines.

### K4 — major: "locates the direction" overclaims; the probe cannot distinguish three of its own four hypotheses

- location: title line 6-7 ("the probe result that **locates the direction** of the defect"), the
  opening bullet of §3's Reading ("Its own chain is not the defect"), and §4 forward reference
  ("**Expect one of**" / "the remaining defect is on the split's **input side**").
- quoted:
  > `So the remaining defect is on the split's **input side**: the row scale and/or the codes written for the 4096-deep payload.`
- conflicting values: the probe measures four booleans, `planes==expected`, `output==expected`,
  `unsplit==split`, `unsplit==host`. It cannot say *which side* is wrong, because the control gate
  (§1, `GATE OK` at `K_SPLIT_4096=False`) establishes only that the **unsplit shipped path** matches
  the frozen reference, which is a fact about the shipped binary, not about the probe's deferred
  unsplit call. The doc's own §4 table lists `scales differ`, `first 2048 codes equal, second 2048 differ`,
  `all codes differ` and `codes equal, scale equal` as still-undiscriminated, i.e. §4 itself concedes
  the location is unknown. Additionally the deferred arm passes `full, full_sc` from
  `pack_weight_int8` (`npu_linear.py:1108-1115`, `1460`), which is a *different packed payload* from
  the one the split consumed, so `unsplit==host False` is equally consistent with "the unsplit used a
  different weight pack" — not an activation-quantisation statement. The claim is also weakened by the
  doc itself: `planes==expected` is circular (M139), and `output==expected` reuses the same codes.
- artefact that should settle it: the §4 payload diff.
- recommended fix: replace "locates the direction" with "narrows the failing set to (a) the split's
  payload or (b) the deferred unsplit arm's own pack; the §4 diff discriminates".

### K5 — major: "the deferred off arm … on the same realized activation" is unset not shown, and the M139 control is not proven to have run

- location: §3 method 3 and the Reading.
- quoted:
  > `3. the **deferred off arm**: packed_matmul_int8_fused on the **same realized activation**, run after the forward (the off arm cannot run inside the @function capture).`
- conflicting values: `dump_split_probe()` runs `packed_matmul_int8_fused(act, full, full_sc, …)` where
  `act` is `dense` captured at schedule time (`npu_linear.py:1206-1210`, `1455-1460`). The doc asserts
  "the same realized activation" and "the buffer is still held" but no assertion in the probe checks
  that `dense`'s buffer was not rewritten by a later layer before `dump_split_probe()` runs; M139's
  lesson is exactly that a post-capture read of a reused buffer is not the live value. The private
  payload/plane buffers are asserted (that was the M135/M138 fix); the activation is not.
- artefact that should settle it: a version/identity assertion on `dense` printed beside the probe line.
- recommended fix: print `id(dense)` and its buffer version at schedule and at dump time in the probe,
  or state explicitly that the activation was not version-checked.

### K6 — major: "A diagnostic diff built inside … " — §2's "One split layer changes the logits by ~1.4%" is derived from one arm only, and ~1.4% is right while the causal sentence is not

- location: §2 closing paragraph.
- quoted:
  > `One split layer changes the logits by ~1.4% in abs-sum; the greedy token diverges only at step 2.`
- conflicting values: recomputed `(382432-377059)/382432 = 1.4045%` → "~1.4%" is **confirmed**. But the
  stated consequence is not in the record: the gate output supplied records only step 0 for `{1}`
  (`GATE INVALID`) — the step-2 token divergence is not in any artefact and is not in the measured
  record given to this review. And the change is not monotone in layer count (`first 8` moves abs-sum
  by +0.58%, `first 4` by −0.54%, `all 32` by −0.10%), so "one layer changes the logits by ~1.4%" is a
  single observation, not a rate.
- artefact that should settle it: the per-step table for the `{1}` arm.
- recommended fix: cite the `{1}` step table for the step-2 divergence, and drop the "~1.4%" as a
  general statement or label it "for `{1}` only".

### K7 — major: the layer-1 / `1,5,...,125` / "129 linears" claim is asserted, not proven

- location: §2, table row `all 32 (1,5,...,125)` and the sentence after the table.
- quoted:
  > `The 32 depth-4096 linears are construction indices 1,5,9,...,125 (129 linears total).`
- conflicting values: recomputation from the code supports the arithmetic but not the doc's
  provenance. `NPULinear.__init__` assigns `layer_index = _LAYER_SEQ[0]; _LAYER_SEQ[0] += 1`
  (`extra/rockchip/kernels/npu/npu_linear.py:1084`), i.e. a **construction counter**, not a layer id, and
  `_LAYER_SEQ` is never reset (`grep _LAYER_SEQ` returns only line 1020 and 1084). `replace_linears`
  runs after `fuse_linears` in every harness (`decode_gate.py:460`), so the count depends on the fused
  model, and nothing records `_LAYER_SEQ` in an artefact. The stride of 4 is consistent with 4
  k=4096 linears per layer on 32 layers (`2560x4096` = 96 calls/token in both censuses,
  `3 x 96 / 96 = 3` parts per call, `_matmul_parts(1,2560,4096,3,True)` → 3), but "129 total" and
  "first 16 = layers 0-3" are unsupported by anything on disk. That the probe's `layer=1` is the
  same linear as gate index 1 is likewise asserted: the probe's `_probe_layer` is set from
  `self.layer_index` (line 1207), so they *are* the same variable — but no artefact prints the
  construction count or the map from index to module.
- artefact that should settle it: one line printing `NL._LAYER_SEQ[0]` and the `(layer_index, shape)`
  list after `prepare_linears` in the gate build.
- recommended fix: replace the parenthetical with "construction indices from `_LAYER_SEQ`, 129 total
  as printed by <artefact>", and add that line to the gate output.

### K8 — minor: "129 linears total" is 4 x 32 + a head, but the LM head is split too and is not in the 32

- location: same sentence.
- quoted: `(129 linears total)`.
- conflicting values: the census (later section) shows `24576x2560` (LM head tile) at 10 calls/token
  and `2560x2560` at 1, so at least one non-layer linear exists; a `3 x 96 / 3 = 32`-layer count of
  `128 + 1` implies exactly one extra. Plausible, but the doc never says which linear is the 129th, and
  it matters because that one is the only candidate for `K_SPLIT_LAYERS` indices outside `1..125`.
- artefact that should settle it: the `(layer_index, shape)` dump.
- recommended fix: name the 129th linear in the same sentence, or drop the numeral.

### K9 — minor: §1's control block omits nothing (all three steps match the artefact) but §1 does not cite the pre-existing identical control, which weakens "This control was missing"

- location: §1, after the block.
- quoted:
  > `This control was missing while the split was bisected.`
- conflicting values: none in the block (all 9 values match `wordload-render/parity/ctl1.log`
  exactly, see Verified). But five byte-identical copies of the same step table predate this run
  (`ctl1.log`, `ctl2.log`, `gate_off.json`, `gate_sp.json`, `gate_wl2.json` under
  `docs/rknpu/results/wordload-render/parity/`). Either the "control" is a re-print of those, in which
  case the sentence is right but the doc should say the table is a re-run of an existing control; or
  it is a fresh run with no log, which is K1.
- artefact that should settle it: the new run's own log.
- recommended fix: state whether §1 is a fresh run or a reproduction of `wordload-render/parity/ctl1.log`,
  and cite it either way.

### K10 — minor: §2's "Ruled out by measurement" list carries results whose logs are not all present

- location: §2 bullets 1-3.
- quoted:
  > `- standalone _fused_split_pair vs packed_matmul_int8_fused at exactly 2560x4096, stride 4096: **byte-equal**, fp16 and fp32, max|diff| 0;`
- conflicting values: the committed `docs/rknpu/results/k-split/parity.log` shows levels at
  `k_offset 0`, `k_offset 4096 stride 9216`, and `2560x9216` — **not** the `2560x4096, stride 4096`
  shape quoted. `k-split/gate.md` also claims "`byte-equal vs single tile: True max|diff| 0`" for
  2560x4096 with no log. So the bullet's shape is asserted from `gate.md`, whose evidence file does
  not contain it.
- artefact that should settle it: a parity log at 2560x4096/stride 4096.
- recommended fix: cite `k-split/parity.log` for what it contains and add the 2560x4096 case to it, or
  point at `gate.md` explicitly as the only source.

### K11 — minor: the cross-document pointer to the fix size contradicts the decomposition doc's own label

- location: header lines 3-4.
- quoted:
  > `worth **-4.8 ms/token** (157.55 -> ~152.7)`
- conflicting values: `decomposition-inmodel.md` §4 projects **152.75** wall and **136.43** submit. The
  two docs quote different derivations (157.55 → 152.7 rounds to 152.75, consistent) but neither says
  which number is the 96-call replacement. Recomputed from the census total rather than from the table
  sum, the projection is 152.755; from the table, 152.75. Consistent, but only by luck of rounding.
- artefact that should settle it: `steady-census-submit.log` total line (141.231).
- recommended fix: state the derivation once, "157.55 − 4.07 = 152.7 → 152.75 using the census total
  141.231", and cross-reference it.

---

## Doc 2 — `docs/rknpu/results/decomposition-inmodel.md`

### D1 — blocker: the `ref ms` column and the delta column are both wrong, because the deltas were computed in us and the ms column from a different pair of values

- location: §2 table, rows `12352x2560`, `2560x4096`, `2560x1024`, and the total row.
- quoted:
  > `| 12352x2560 | 24 | 1014.7 | 1023.0 | 24.353 | 24.553 | **-0.200** |`
  > `| 2560x4096 | 96 | 403.4 | 352.3 | 38.726 | 33.825 | **+4.901** |`
  > `| 2560x1024 | 32 | 102.3 | 100.2 | 3.274 | 3.208 | **+0.066** |`
  > `| **total** | **203** | | | **141.226** | **137.107** | **+4.120** |`
- conflicting values, recomputed from the census and the ref profile (calls x us/call, 3 dp):
  - `12352x2560`: ref = 24 x 1023.0 us = **24.552**, delta = **-0.199**; doc says 24.553 / -0.200.
  - `2560x4096`: ref = 96 x 352.3 us = **33.821**, delta = **+4.906** (or +4.905 with 3-dp products);
    doc says 33.825 / +4.901.
  - `2560x1024`: ref = 32 x 100.2 us = **3.206**, delta = **+0.067**; doc says 3.208 / +0.066.
  - total: **137.101** / **+4.125** (3-dp products; exact 137.1006 / +4.1257). Doc says
    137.107 / +4.120.
  The +4.901 in the `2560x4096` row is net of a 0.005 that belongs to another row — the deltas
  individually round to +4.906, and the doc's own prose in §4 repeats "+4.90".
- artefact that should settle it: `steady-census-submit.log` (ours) and
  `ref-profile-repro/report.json` (`ms/46`), multiplied.
- recommended fix: recompute every row as `calls x us/call` to one precision and carry 137.101 /
  +4.125 in the total; the `2560x4096` row becomes +4.906.

### D2 — major: "The submit-scope decomposition accounts for +4.12 ms" against a measured +4.10 over-states the closure by 0.03 ms and hides a 0.005 ms source

- location: §2 first paragraph after the table, and §1 table `wall` row.
- quoted:
  > `The measured wall gap is **+4.10 ms** (157.55 vs 153.451). The submit-scope decomposition accounts for **+4.12 ms**.`
- conflicting values: the measured wall is the 7step median `1000 / 6.3471 = 157.552`, so the gap is
  **+4.101**. The decomposition is **+4.1257** exact. The doc's own numbers give a residual of
  +0.024 ms, which it rounds to "closes". It also quotes 157.55 where the artefact gives 157.552 (and
  the trial spread 157.49 / 157.537 / 157.552 / 157.582 / 157.868). Separately the census **prints**
  `submit-only total: 141.231`, while the table sums to 141.226 — a 0.005 that the doc never mentions
  and that matches exactly the error in D1's delta column.
- artefact that should settle it: `steady-7step/report.json` (`median_decode_tokens_per_second`
  6.3471) and the census's printed total line.
- recommended fix: write "141.226 (sum of rows) / 141.231 (census print), reference 137.101, gap
  +4.125 against a measured +4.101 (residual 0.024 ms)".

### D3 — major: the "calls/token 203 = 203" claim is asserted, not established, and one of the two 203s is an assumption about a 46-step replay

- location: §1 Conditions table, `calls/token` row; §2 preamble.
- quoted:
  > `| calls/token | 203 | 203 |`
- conflicting values: ours is counted (`steady-7step` `npu_submits[*].decode_per_token = 203.0`, and
  the census lists 203 linear calls). The reference figure is derived: the ref profile entries all
  divide exactly by 46 (verified: zero entries with `calls % 46 != 0`), so 203 = calls/46, a linear
  decode with no growth term — consistent, but that is a partition argument the doc does not make.
  It matters because M134's target 157.345 is at `--tokens 8`/64 gen and M136's 153.451 at
  `--tokens 8`/8 gen; the doc compares a 5-trial x 8-token measurement against a 64-token measurement
  and says nothing about whether per-call submit time is token-position dependent.
- artefact that should settle it: the raw `profile[].calls` list (present) plus a statement that all
  entries are multiples of `runs`.
- recommended fix: add "reference: every profile entry's `calls` is a multiple of 46 (203 exact)".

### D4 — major: the doc's premise that the wall gap lives in submits contradicts the artefact it cites as the wall

- location: §3 "Host is at parity" and §5 last bullet.
- quoted:
  > `The 4.1 ms gap is entirely submit-side. There is no host claim to chase: the two residuals agree to 0.02 ms even though the reference's host arithmetic runs in a different tree.`
- conflicting values: the doc's `ours wall` (157.55) is `steady-7step` — the replay-C fast path. That
  artefact carries its own per-phase split, and in the same tree at `steady-fused2` (median 158.021,
  certified) the **submit** phase is 141.688 ms of a 158.021 wall, i.e. 13.89 ms unclassified
  host/replay overhead. The two-census comparison in the doc's §4 computes exactly the same "submit is
  88-90% of wall" ratio for both sides (141.226/157.55 = 89.6%; 137.107/153.451 = 89.3%), so
  "residual equal" is a property of the identity `wall − submit = wall x (1 − ratio)`, not an
  independent host measurement. That is M94/M101's unit warning. The doc cannot claim a host
  comparison at parity while also saying (§1) that the census wall "contains host work" and (§5) that
  the census wall is inflated. The reference's host `unclassified_ms` is **13.891** in the fused2
  trail (`partial_decode_wall_per_token`), i.e. the reference also has ~13.9 ms of unclassified host,
  but that comes from the fused2 report, not from `ref-profile-repro`.
- artefact that should settle it: the ref profile's `partial_decode_wall_per_token` if present — it is
  not in `ref-profile-repro/report.json` (only `profile`, `runs`, `native_execution`); and
  `steady-fused2/report.json` for ours.
- recommended fix: label §3 "residual = wall − int8-submit; equal by construction to within 0.03 ms;
  host is not separately measured on either side", and drop "there is no host claim to chase".

### D5 — major: §4's "Measured fix, already on this board" collapses a standalone kernel timing into an in-model claim, which M133/M137 forbid in this exact row

- location: §4.
- quoted:
  > `Measured fix, already on this board: the same GEMM as two 2048-deep submits costs **176.7 us** each, i.e. **353.4 us** per call against 403.4`
- conflicting values: 403.4 us is the **in-model** census submit (`steady-census-submit.log`); 176.7 us
  is a **standalone** measurement. M137's whole content is that this pairing failed for this exact
  shape: the reference's standalone probe read 409.1/409.6 us against its in-model 346.0/365.6 us, and
  this project's own `docs/rknpu/results/shape-pair/abba.log` reads `OUR 406.4 / 407.2` standalone
  against the same 403.4 in-model — a ~1-3% gap in the safe direction. That is small, so the
  projection is probably fine, but the doc presents a mixed-instrument ratio as "measured" without
  naming the two instruments (AGENTS "every comparison column names its instrument").
- artefact that should settle it: an in-model census with the split on.
- recommended fix: relabel "standalone 176.7 us vs in-model 403.4 us; the split's in-model submit is
  unmeasured", and note `shape-pair/abba.log` as the instrument-gap bound.

### D6 — major: the split row's "within 1.1 us of the reference" compares different reference numbers in the two docs

- location: §4 ("within 1.1 us of the reference's 352.3 mean") vs `mistake.md` M137.
- quoted:
  > `353.4 is within 1.1 us of the reference's 352.3 mean`
- conflicting values: M137 records the reference's in-model readings as **346.0 us (65/token, domain
  0) and 365.6 us (31/token, domain 1)** for `2560x4096`. The doc's 352.3 is the **mean over the two
  domains summed** (recomputed: (2990/46 x 346.0 + 1426/46 x 365.6)/96 = 352.3 — exactly). So both are
  right, but the doc never says 352.3 is a domain-pooled mean, and against the domain split the
  projected 353.4 is +7.4 us slower on 65 calls and −12.2 us faster on 31.
- artefact that should settle it: the raw `native_execution.decode.profile` (two `2560x4096` entries,
  2990 and 1426 calls).
- recommended fix: "353.4 vs 352.3 pooled over both domains (346.0/365.6 separately)".

### D7 — minor: the LM-head arithmetic is right, but "so each side covers the same head" is unproven, and the two tile widths are not alike in cost

- location: §2 bullets after the table.
- quoted:
  > `Both rows are the LM head: 10 x 24384 + 4480 = 248320 and 10 x 24576 + 2560 = 248320, the model's vocabulary width, so each side covers the same head with different piece widths.`
- conflicting values: the arithmetic is **confirmed** (`248320` both sides; the ref report's own
  `cpu_q8_embedding.vocabulary = 248320`, `width = 2560`). The mapping is not: `24576x2560` is
  `min(TILE, n)` at `TILE = 24576` (`npu_linear.py:1175`, `width = 24576 if part.shape[0] == 1`), so
  10 tiles **plus** the 2560 remainder is a construction fact for ours; the reference's
  `--tile-columns 24384` (from `ref-profile-repro/run.sh`) gives 10 x 24384 + 4480 — also a
  construction fact. But the doc calls the remainder "2560x2560 vs 4480x2560" a same-class row and
  subtracts the two directly: 377.8 / 223.1 = **1.693x** for 1.75x the bytes, i.e. the reference's
  smaller head tile is *not* 1.75x ours — the row's −0.155 delta is a genuinely different shape
  (4480 is above the 4096 per-core width at `k=2560`, `_matmul_parts(1,4480,2560,3,True)` →
  1504/1504/1472). Meanwhile the `24576x2560` row is bandwidth-consistent (ours 2002.4 us /
  reference 1967.8 us = 1.0176x against 1.0079x the bytes, recomputed).
- artefact that should settle it: `ref-profile-repro/run.sh` (`--tile-columns 24384`) and
  `npu_linear.py:1175` (`width = 24576 if part.shape[0] == 1`) with `TILE = 24576` (line 26).
- recommended fix: keep both rows, but state the cost ratio (1.69x against 1.75x bytes) so the
  −0.155 is not read as parity, and cite `--tile-columns 24384` for the reference mapping.

### D8 — minor: the provenance block is incomplete for the reference

- location: §1 Conditions table.
- quoted:
  > `| protocol | one warmed token, submit-scope counters | 2 warm-ups + 5 trials, 46 replayed decode steps |`
- conflicting values: `ref-profile-repro/report.json` has `warmups: 2`, `runs: 5`,
  `native_execution.decode.runs: 46`, i.e. "2 warm-ups + 5 trials" is right, and 46 steps is right,
  but the doc does not give the reference's token count (8, from `run.sh --tokens 8`) while giving
  ours (`steady-7step` `generated_tokens: 8` — also 8, so they match). The doc also does not give the
  reference tree (`/home/orangepi/tg-qwen35-pack-signature-fix`, per `run.sh` `TREE=`), which AGENTS
  requires since that tree is a dirty-patch configuration, not a commit.
- artefact that should settle it: `ref-profile-repro/run.sh` and `report.json`.
- recommended fix: add `tokens/trial` and `tree` to the Conditions table for the reference column.

### D9 — minor: `ours` provenance is `kind: quick-check` with 8 generated tokens, and the doc does not say so

- location: §1 Conditions table, `ours` column.
- quoted:
  > `| artefact | results/steady-census-submit.log | results/ref-profile-repro/report.json |`
  > `| wall | 157.55 ms/token (steady-7step, 2+5) | 153.451 ms/token (median_decode_tps 6.5167) |`
- conflicting values: the 7step report's `kind` is `quick-check`, `prompt_tokens` 128,
  `generated_tokens` 8, `warmups` 2, `runs` 5, `trial_temperature_c` 67.5-71.2 "C, and its
  `generated_ids` are identical across all five trials (`[1754, 2081, 539, ...]`). AGENTS says a
  `--quick` number is never comparable to a 128-token baseline — here it is a 128-token prompt with 8
  generated tokens, so the label is cosmetic, but the doc must say the token count, which it does not.
- artefact that should settle it: `steady-7step/report.json` (`kind`, `generated_tokens`).
- recommended fix: add `generated tokens: 8` to the Conditions table for ours.

### D10 — minor: "the other six rows sum to -0.78 ms" is arithmetically right only after the error in D1

- location: §2.
- quoted:
  > `the other six rows sum to **-0.78 ms**`
- conflicting values: recomputed with corrected 3-dp rows: −0.733, −0.199, +0.346, −0.107, +0.067,
  −0.155 = **−0.781**. With the doc's own printed rows: −0.733, −0.200, +0.346, −0.106, +0.066, −0.155
  = **−0.782**. Both round to −0.78, so this sentence is fine; it is the row-level values in D1 that
  are not.
- artefact that should settle it: same as D1.
- recommended fix: no change once D1 is fixed.

### D11 — minor: "residual 16.32 vs 16.34" (b) — confirmed arithmetic, one rounding statement

- location: §3 table, `residual (wall - submit)` row.
- quoted:
  > `| residual (wall - submit) | **16.32** | **16.34** |`
- conflicting values: none. Verified: `157.55 − 141.226 = 16.324`; `153.451 − 137.107 = 16.344`. With
  the corrected reference total 137.101 the reference residual is 16.350, so the gap becomes 0.026 ms,
  still "agree to 0.03 ms", not 0.02.
- artefact that should settle it: as above.
- recommended fix: after D1, write "16.32 vs 16.35 (0.03 ms apart)".

### D12 — minor: §5's "275.74 ms because the trace inflates host and array work" is not supported by the log

- location: §5 first bullet.
- conflicting values: the census log prints `reconcile: calls 158.93 + probe 1.42 + arr 0.52 + py 0.00
  = 160.87 ms; residual to wall 114.87 ms`. The doc attributes the 114.87 ms to "host and array work";
  `arr` is 0.52 ms, so "array work" is not a term of the residual. The 114.87 is **unattributed**, and
  the census itself (`steady_census.py:63-72`) calls it "what is left".
- artefact that should settle it: `steady-census-submit.log` lines 3-5.
- recommended fix: "the residual 114.87 ms is unattributed (arr 0.52, probe 1.42, py 0.00)".

---

## Cross-doc findings

### X1 — blocker-level for the ledger: the 96 x 353.4 projection is a lever M133 withdrew as "at parity"

- location: `decomposition-inmodel.md` §4 table (136.43 / 152.75 / −0.70, correctly labelled
  **projected**) and `k-split-gate.md` header (−4.8 ms/token).
- quoted:
  > `| against the reference | -0.70 ms | **projected** |`
- conflicting values: `mistake.md` M133's closing paragraph records "the row itself was then measured
  at parity against the reference's own runtime (409.1/409.6 us vs our 406.4/407.2,
  `results/shape-pair/abba.log`), so the 4.58 ms was withdrawn". `shape-pair/abba.log` reproduces
  exactly that. Neither doc mentions this withdrawal or that the projection rests on a 176.7 us
  standalone figure, not on the ABBA. The projection is therefore a re-opening of a withdrawn lever
  without the artefact.
- artefact that should settle it: an in-model census with `K_SPLIT_4096=True`, or a paired ABBA of
  split-vs-fused on the shipped path.
- recommended fix: add one line to both docs — "M133 withdrew the 4.58 ms on `shape-pair/abba.log`;
  this projection is re-opened from a standalone 176.7 us and is unconfirmed in-model".

### X2 — stale contradictions against M134-M139

| doc claim | ledger | verdict |
| --- | --- | --- |
| target 153.451 / 6.5167 (`decomposition-inmodel.md` §1) | M134 says the gated retime is 6.3555 / **157.345**, and M136 says 153.3 was reproduced at 153.451 by `ref-profile/run.sh` | **Not a contradiction, but unstated.** The doc compares against the 153.451 harness without saying it is the `--tokens 8` child, 3.9 ms faster than the gated 64-token retime. Both are real; the doc must say which. severity: major |
| `max|diff| 28.6952` | M135 superseded it | doc never repeats it; the committed log `k-split/inmodel-probe.log` still does. severity: minor (K2) |
| "the split's payload is the diverging input" | M139: a probe that compares a path against arithmetic derived from that path proves self-consistency | the doc acknowledges the circularity in §3 last paragraph — compliant |
| `PAYLOAD_REUSE=False` no-op | M138 | doc cites it correctly |
| `{1}` probe keyed by layer | M138 "key it by layer identity and prove the stored dma equals the plan's" | probe keys by `self.layer_index`; **the "prove the stored dma equals the plan's" half is not shown** in the output. severity: minor |

### X3 — numbers that appear twice with different values

| quantity | doc 1 | doc 2 | settles as |
| --- | --- | --- | --- |
| ours wall | `157.55` (header) | `157.55` (§1, §3) | 157.552 (`1000/6.3471`), and 158.021 certified in `steady-fused2` — the doc uses the quick-check tree, the certified tree is 0.47 ms slower. Not flagged as an error but it should say which tree. |
| gap | "−4.8 ms/token" (header, 157.55 → ~152.7) | "−0.70 vs ref" (§4) | both are projections; consistent after rounding (152.755) |
| `2560x4096` delta | — | `+4.901` (table) vs `+4.90` (prose §2, §4) | +4.906 |
| submit total | census prints `141.231` | table says `141.226` | both true; must be stated as two numbers |

---

## Verified (independently recomputed)

| # | claim | recomputation | result |
| --- | --- | --- | --- |
| 1 | ours submit total 141.226 (a) | 32x1498.1 + 24x1014.7 + 96x403.4 + 10x2002.4 + 8x835.9 + 32x102.3 + 1x223.1 = 141226.3 us | **confirmed** |
| 2 | ref submit total 137.107 (a) | (1472x1521.0 + 1104x1023.0 + (2990+1426)x352.3 + 460x1967.8 + 368x849.2 + (1012+460)x100.2 + 46x377.8)/46 = 137.1006 ms | value right, **`12352x2560` ref ms 24.553 is wrong (24.552)** |
| 3 | delta total +4.120 (a) | 141.2263 − 137.1006 = +4.1257 | **refuted** (rounds to +4.126) |
| 4 | row deltas | −0.733 / −0.199 / +4.906 / +0.346 / −0.107 / +0.067 / −0.155 | three rows off by 0.001 (D1) |
| 5 | 203 + 203 calls (a) | census: 32+24+96+10+8+32+1 = 203; ref profile: every entry's `calls % 46 == 0`, sum/46 = 203 | **confirmed** |
| 6 | the two device domains are summed (a) | `ROCKCHIP:..._2560_4096` 2990 calls and `ROCKCHIP:1:..._2560_4096` 1426 calls, both /46 → 65 + 31 | **confirmed** |
| 7 | LM head arithmetic (a) | 10x24384+4480 = 248320; 10x24576+2560 = 248320; report `vocabulary` = 248320 | **confirmed** (mapping still unproven, D7) |
| 8 | host 16.32 (b) | 157.55 − 141.226 = 16.324 | **confirmed** |
| 9 | host 16.34 (b) | 153.451 − 137.107 = 16.344 | **confirmed**; 16.350 with the corrected 137.101 |
| 10 | 96 x 353.4 = 33.926 ms (c) | 33926.4 us; new total 141.226 − 38.726 + 33.926 = 136.426 | **confirmed** (136.43) |
| 11 | wall after split 152.75 (c) | 136.426 + 16.324 = 152.750 | **confirmed** |
| 12 | −0.70 vs ref (c) | 152.750 − 153.451 = −0.701 | **confirmed** |
| 13 | projection labels (c) | §4 table marks the three rows "**projected**" and the prose says "the total is a projection and is labelled one" | **confirmed** |
| 14 | control gate block (d) | step0 `8ea1b032100af4d4` / 382432 / 18.5406 / 314, step1 `fbbc97ceaa151b0f` / 381441 / 18.5246 / 3712, step2 `648d9f579f305e56` / 382887 / 18.9151 / 3712, `GATE OK` — matches the brief and `wordload-render/parity/ctl1.log` byte for byte | **confirmed** |
| 15 | `{1}` gate row (d) | `0d7c1118a043e85a`, 377059, INVALID | **confirmed** against the brief (no artefact, K1) |
| 16 | bisect rows (d) | all32 `6d68a3eb0343050d` 382062; first16 `071b5cd2f1f00661` 380658; first8 `a58e8a0cbd42fc78` 384633; first4 `3ed33e5b9230ea05` 380365; `{1,5}` `2c9c2306bac8af13` 380542 | **confirmed** against the brief (no artefact, K1) |
| 17 | probe block (d) | four lines, `planes==expected True max|diff|=0`, `output==expected True max|diff|=0`, `unsplit==split False max|diff|=0.263119`, `unsplit==host False` | **confirmed** against the brief (no artefact, K2) |
| 18 | "~1.4% abs-sum" | (382432 − 377059)/382432 = 1.4045% | **confirmed** |
| 19 | frozen ref identity | `k-split/ref/fused.json`: `arm fused`, `route logits`, `context 139`, `prompt_len 128`, `steps 3`, `prompt_ids_sha256 c4df755de5548784…`, matching the control log header | **confirmed** |
| 20 | 32 depth-4096 linears, stride 4 (f) | `_matmul_parts(1,2560,4096,3,True)` → 3 parts; 64 ffn_down + 24 ssm_out + 8 attn_output = 96 calls = 32 layers x 3 | **arithmetic consistent**, provenance unproven (K7) |
| 21 | "129 linears total" (f) | no artefact prints `_LAYER_SEQ`; `grep _LAYER_SEQ` shows it is never reset | **asserted, not proven** (K7) |
| 22 | layer 1 is the probed linear (f) | `_probe_layer` is assigned `self.layer_index` (`npu_linear.py:1207`), the same counter the gate's `K_SPLIT_LAYERS` tests | **consistent in code, not printed in any artefact** |
| 23 | census `linear-wall` 144.03 / submit 141.231 | log lines 6 and 30 | **confirmed** |
| 24 | 7step median | tps [6.3344, 6.3471, 6.3496, 6.3459, 6.3477], median 6.3471, → 157.552 ms | **confirmed** |
| 25 | ref median | `median_decode_tps` 6.516734996437895 → 153.4513 ms | **confirmed** |
| 26 | fused2 certified wall | `median_decode_ms` 158.020842, submits 141.688, unclassified 13.891 | **confirmed** |
