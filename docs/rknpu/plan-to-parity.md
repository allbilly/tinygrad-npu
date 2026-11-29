# Plan: from 8/12 to on par with oNPU

State at `dd0e04d79`: **8/12** (`ahead of oNPU on both`). Three certified gains this session —
`qwen2-05b` 46.44→47.52, `tinyllama` 26.27→26.47, `qwen3-06b` 39.26→39.86 — and no row closed. All numbers
below are measured; every gate is the two-run check this session validated (submit count + logits hash).

## Phase 0 — settle the reference, because two of the four verdicts are unproven

The published cells are not all reproducible and one has no recorded configuration at all. Until this is
settled, "on par" is being judged against numbers of unknown provenance.

| row | recorded configuration | status |
| --- | --- | --- |
| `tinyllama` | `~/tg-minicpm4-retime-candidate` @ `1107c67b2`+`b98eee00` | **reproduced: 25.0 vs published 27.04 (-7.5%)** |
| `qwen2-05b` | `~/tg-retime-pack-fix` @ `1107c67b2`+`b98eee00`, ckpt `a07bd33b`, `--tile-columns 24576 --chunk-size 128`, 3+5 | **not yet run** (my two attempts used the wrong checkpoint, then the wrong flags - M376) |
| `qwen3-06b` | **none** - no artifact directory in either retime cohort | cannot be settled from the archive |
| `gemma4-e2b` | coldstart artifacts only, no measured retime | cannot be settled |

**Action 0.1** — run `qwen2-05b` on `~/tg-retime-pack-fix` with ckpt `Qwen2-0.5B-Instruct-Q8_0.gguf`
(`a07bd33b`), `--tile-columns 24576 --chunk-size 128`, 3+5. Two outcomes, both actionable:
- ≈48.78 → our −2.6% is a real kernel deficit; continue Phase 1 unchanged.
- ≈45.1 (−7.5% like tinyllama) → our 47.52 is **already ahead** of the live reference; the row is a staleness
  artefact and the table should say so rather than chase it.

**Action 0.2** — for `tinyllama`, decide the basis. Against the published 27.04 we are −2.1%; against the
reference as it runs today (25.0) we are **+5.8%**. Both are true; the table must state which it uses.

## Phase 1 — the one row that is reachable: `qwen3-06b` (9th row)

Gap **0.385 ms** (25.088 → 24.703). Three measured items sum to almost exactly that:

| item | worth | cumulative step | tok/s |
| --- | --: | --: | --: |
| now | - | 25.088 | 39.86 |
| head chain (6 groups → 1 submit) | 0.105 | 24.983 | 40.03 |
| fp16 arm's unrecovered shortfall | 0.240 | 24.743 | 40.42 |
| head tail chained too | 0.021 | 24.722 | 40.45 |
| target | | 24.703 | 40.48 |

It ends **0.02 ms (0.08%) short** — inside that row's 1.5% trial spread, i.e. a parity-in-band result of the
same kind already recorded for `qwen3-vl-2b`. Steps, in order:

1. **Head chain** — the slice route (`954a8f963`): thread `plan_out` through `_fused_plan`, build one
   `col_tiles` plan over the head's six 24384-wide groups in `head_argmax` with `col_wdma` from
   `self.head_dma` (landed, inert, `6f1113dfc`) and scales from `self.head_scale` (`017a6e953`), slice the
   raw buffer into six pieces plus the 5632 tail, and pass them unchanged to `argmax_tiles`.
   Gate: submits 119 → 114, `logits_sha256=cb30e918…` unchanged, hit counter non-zero.
2. **Recover the fp16 shortfall** — the arm saves 0.39 ms where the pooled bench predicts 0.63. The gap is
   the only unexplained number in the row; measure the 28 calls at the row's key count with the pool idle vs
   loaded before changing anything.
3. 3+3 in the 68–70 °C band, commit if ≥ 40.48 or record as parity-in-band if within the measured spread.

## Phase 2 — `qwen2-05b` and `tinyllama`: no measured lever reaches them

| row | gap | head chain | remainder | only known path |
| --- | --: | --: | --: | --- |
| `qwen2-05b` | 0.544 ms | 0.105 | **0.44** | attention: `nh=7/dim=64` is outside the fp16 arm, and the generalised hoist measured **1.00×** there |
| `tinyllama` | 0.945 ms | 0.105 | **0.84** | none measured |

For `qwen2-05b` the remainder is one class — decode attention — with a measured 1.00× result. A new idea is
required there (a two-head-group kernel for `nh=7` that splits 4+3, or a KV layout that halves the re-read),
and it should be benched in isolation against the current kernel before any wiring, with the same tolerance
question settled first (fp16 arithmetic is not bitwise: max rel diff 3.2e-3).

## Phase 3 — `gemma4-e2b`: a device problem, not a kernel problem

Prefill 553.0 vs 479.1 ms (**+15.4%**), device at **1.94 TFLOP/s against a 6 TOPS recipe ceiling**, and the
alternate 6144-column tile measured **21% worse** in model. Nothing host-side bears on it. The only paths
that move it are structural:

- **4-bit weight body** — halves the bytes each submit reads. No `_matmul_body` variant exists for it; this is
  a new device format, multi-session, and must be gated per-shape before it touches the table.
- **Or accept the cell**: it is the one row where the published number may simply be out of reach for this
  recipe.

## The honest ceiling of this plan

- **9/12** is achievable: `qwen3-06b` with the head chain and the fp16 shortfall recovered, as parity-in-band.
- **10–11/12** requires a *new* attention idea for `qwen2-05b` and something unmeasured for `tinyllama`.
- **12/12** requires the 4-bit weight body (or asynchronous submit with a two-stream forward, which changes
  what a row measures).

Every step above has a measured gate and a known cost. None of it needs a decision from the user except the
last: whether a parity-in-band result counts as "on par", and whether a row's meaning may change.

## Method rules that cost the most time this session, to be followed in the plan

1. Read the faulting instruction before building behavioural arms — the K-merge bug was found in one gdb
   store offset after five refuted theories.
2. Enumerate every artifact directory matching a model before saying a published cell cannot be reproduced
   (M376).
3. Take the configuration from the model's own receipt/manifest, never from a neighbouring model's.
4. Gate every change with submit count + logits hash in the same commit; three activations failed silently
   because they were written before the gate existed.

## Phase 0 addendum: the reference checkpoints are NOT the files on disk

Recovered from Codex history after being told to dig deeper - my earlier "cannot be settled" was a claim
about my search, not the archive (M376, again):

| model | published checkpoint sha256 | source of that value |
| --- | --- | --- |
| `qwen2-05b` | `a07bd33b…` | `retime-20261114/qwen2-0.5b/report.json` |
| `qwen3-06b` | `6782193c…` | Codex session constant `QWEN3_PREFILL_CHECKPOINT` |
| `gemma4-e2b` | `bb145c0e…` | `oNPU/checkpoints/manifests/Gemma4-E2B.json` |

`oNPU/checkpoints/manifests/Qwen3-0.6B.download.json` records yet another hash (`9465e63a…`), so for this
model there are at least three distinct checkpoints in play: the download manifest, the published prefill
row, and the file in `vlm-bench`. A row cannot be settled until the published hash is matched to a file that
exists, so the first question for every cell is "do we have the published checkpoint at all", asked before
any flags.

## Phase 0 correction: the Qwen3-0.6B *prefill* cell used an f16 checkpoint, and we have it

Digging again located the published hash on disk:

```
6782193c…  1,509,347,168 B  /home/orangepi/qwen3-bench/matched/roofline/gpu/Qwen3-0.6B-matched-f16.gguf
9465e63a…    639,446,688 B  the Q8_0 file every qwen3-06b run in this repo has used
```

The Codex constant that names it is `QWEN3_PREFILL_CHECKPOINT`, and the arithmetic confirms the name: a
1.51 GB checkpoint at the published 40.48 tok/s decode would be 61 GB/s, above the 33.79 GB/s bus, so it
cannot have produced the decode cell. It is the **prefill** checkpoint.

Consequences for the row, which must be stated in the table rather than hidden:

- our **prefill 180.0 ms** was measured on Q8_0 against a published **184.83 ms** from an f16 model 2.4x
  larger, so our prefill lead is flattered and not like-for-like;
- our **decode 39.86** and the published **40.48** are plausibly both Q8_0, so that comparison stands;
- to make the prefill column honest, either run our tree on `Qwen3-0.6B-matched-f16.gguf` or restate the cell
  as "ours Q8_0 vs reference f16".

This is the third checkpoint discovery in this phase (qwen2 `a07bd33b` present, gemma4 `bb145c0e` present,
qwen3 `6782193c` present but a different file than the one in use), and it came from searching the filesystem
rather than from declaring the cell unsettleable.

## Phase 0 correction 2: OpenCode history is NOT empty - the earlier "do not look there" was wrong

`onpu-rerun-flags.md` states that OpenCode's storage contains no `ONPU_` names and should not be searched
again. That was a conclusion from the old `part` table. The current database
(`~/.local/share/opencode/opencode.db`, 1.46 GB) has `session_message` and `session_part` tables and they
carry these exact checkpoints:

```
session_message.data   a07bd33b -> 90 rows   bb145c0e -> 55 rows   6782193c -> 87 rows
session_part.data      a07bd33b -> 72        bb145c0e -> 33        6782193c -> 65
```

So the flag/command history for the published rows exists in **both** Codex and OpenCode, and the note that
sent later searches away from OpenCode should be struck. What the Gemma4 rows contain is mostly analysis text
rather than a launch line, but one excerpt is directly useful: the harness being cited lives in
`~/tinygrad/extra/rockchip/benchmark_inference.py`, not `~/pr/tinygrad` - i.e. the published Gemma4 row was
measured from the `~/tinygrad` tree, which matches the ledger's own statement that `~/tinygrad` is the tree
most published rows came from.

Rule to add to the plan: before declaring any source exhausted, check the *current* schema of every history
store (both agents) for the artefact's own identifier - here a checkpoint hash - and verify the store's
table names rather than trusting a note written against an older layout.

## Phase 2 addition: the reference decode runs a `DecodeLoop`; our tree has no such construct

Recovered from OpenCode history (which this repo wrongly told future sessions to ignore):

```
"exist only in ~/tinygrad (the tree the reference rows were measured from).
 ~/pr/tinygrad (ours) has no tinygrad/llm/kernels/rockchip.py, no rockchip_gpt2_decode.py,
 no DecodeLoop, and no extra/rockchip/benchmark_inference.py."
reference decode = benchmark_inference with ONPU_REPLAY_PROFILE=1 and --scalar-decode-loop;
DecodeLoop accumulates into native.profile_ns (rockchip_gpt2_decode.py:78-81)
```

So the reference's decode is a **loop-level construct** (`DecodeLoop`) that the published rows were measured
with, and our tree has no equivalent. The ledger previously closed this route on an estimate - "a C DecodeLoop
recovers at most 0.15-0.78 ms/token, so it cannot flip any row" - derived by subtracting a device time from a
step time, never by implementing or measuring the construct.

That is not a closed lever: it is an **unmeasured one**, and it is the only identified mechanism that
addresses the three decode rows' shared signature (per-call overhead: 21 us/submit on the NPU, ~28 us/attention
call, 11.8-11.9% of device time on qwen3-06b/qwen2-05b). Two steps before any implementation:

1. read `~/tinygrad/tinygrad/llm/kernels/rockchip_gpt2_decode.py` `DecodeLoop` and state what it does that our
   per-op dispatch does not - one read, no device time;
2. measure the reference's own `report.json` `native_execution.decode.profile` for qwen2-05b (the artifact
   exists), which reports the split the reference actually sees.

If (1) shows it only removes Python dispatch that `replay_c` already removes, the estimate stands and the item
closes with evidence rather than subtraction. If it shows something else, it is the missing lever.

## Phase 2, resolved by reading the code: the reference decodes 64 tokens inside ONE C call

`~/tinygrad/tinygrad/llm/kernels/rockchip_gpt2_decode.py:13-45` builds and compiles:

```c
int gpt2_decode_loop(int *out,int token,int position,int count,U64 *stats,U64 *done) {
  for(int i=0;i<count;i++) {
    int error=((int(*)(long long,long long,U64*))<replay>)(position+i,token,current);
    if(error)return error;
    token=*((volatile int*)<output_address>);      // next token read back IN C
    out[i]=token; (*done)++;
    if(token==<stop>)break;
  }
}
```

So the reference runs the whole 64-token decode **without returning to Python**: one C frame loops, calls the
native replay program per step, and reads the argmax result straight out of the output buffer to feed the next
step. Our tree returns to Python after every token to read the logits and feed the token back.

That is not the "0.15-0.78 ms of per-step scheduling" the ledger estimated by subtraction. It is the whole
per-token Python round-trip, and our measured host column is **2.8-3.9 ms per step (13-15%)** on the three
trailing decode rows - larger than every remaining gap (0.384 / 0.544 / 0.945 ms). A `DecodeLoop` port is
therefore the first lever all session that is *sized above* the gaps it would close, and it applies to
`qwen2-05b`, `qwen3-06b` and `tinyllama` at once.

Scope, in order:
1. port the loop shape: one C function that calls the replay program `count` times and reads the token from
   the output buffer, so the 64-token loop never crosses into Python;
2. it changes the measured cell's host accounting but not its arithmetic, so the gate is the logits hash plus
   the generated ids for a fixed prompt (both already used here);
3. expected: up to the full host column, but bounded by bill of materials - measure the step, do not assume.

## DecodeLoop port: the ABI is NOT the blocker (correcting the previous entry)

The prior note said our replay entry is a ctypes thunk with no addressable code pointer, so the reference's
`((int(*)(...))fxn)(...)` cannot be transcribed. That is true of `rt.fxn`, but the emitted segment body does
not use `rt.fxn` at all - it bakes the raw address and makes a plain indirect call:

```c
body.append(f"  {stores} ((void(*)(void *)){addr}ULL)(a);")     # replay_c.py:558-563
```

with `a[]` a stack array of the packed argument values (`stores` writes them) and `addr` a literal. So the
port reuses the existing shape:

1. emit one C function holding `U64 a[N]`, filled by the same `stores` (once);
2. per iteration rewrite only the slots that carry `position` and `token`;
3. call `((void(*)(void *))addr)(a)` - exactly what the segment already does;
4. read the next token from the output buffer address (`_FusedInt8Plan.out.addr` / the segment's out buffer).

What is genuinely missing is only the **slot map**: which index in `a[]` holds `position` and which holds
`token` for a given segment. That is derivable at emit time from `descs_raw` (the same list that produces
`args`), so the loop can be emitted with the two indices baked in as literals.

Gate stays: `logits_sha256=cb30e91817239109ffd0a5870046e128` plus generated ids for a fixed prompt, then 3+3.

## Sizing the DecodeLoop before writing it: 0.138 ms/token, not the whole host column

Measured directly - the per-token work a C loop removes that our loop does in Python, on the row's own
vocabulary size:

```
copy logits (151,936 fp32) + numpy argmax : 0.138 ms
copy alone                                : 0.066 ms
```

Against the gaps that is **36% of qwen3-06b (0.384), 25% of qwen2-05b (0.544), 15% of tinyllama (0.945)**.

Correction to the earlier claim: the DecodeLoop does **not** recover the whole 2.8-3.9 ms host column. That
column is dominated by CPU kernels - attention alone is 1.49 ms on qwen3-06b and 4.08 ms on tinyllama - which
a decode loop does not touch. What it removes is the token round-trip: logits copy, argmax, tensor
construction and the `.realize()` hop, of which 0.138 ms is measured here and the Python-call remainder is
not.

So the port is worth having and is not sufficient alone: it closes 25-36% of two gaps, which combined with the
head chain (0.105) and the fp16 shortfall (0.24) is the first combination that could plausibly close
`qwen3-06b` (0.384) end to end.

## qwen2-05b: the published cell's own numbers, and the corrected DecodeLoop size

The published `141.62 ms / 48.78 tok/s` cell is not a CLI run. It is `docs/benchmark-qwen-current-api-20261102.json`,
whose row points at the HTTP-API report
`~/vlm-bench/baseline-20261021/main-task-20261023/qwen-current-api-20261102-v2/results/qwen2.json`. That report records,
per request (10 measured, 3 warm-ups, stock governors, backend `/home/orangepi/tinygrad`):

| field | value |
| --- | --- |
| `npu_submissions` | **8152**, identical in all 10 requests |
| `completion_tokens` | 64 |
| decode submits per token | **(8152 - 24) / 64 = 127** if prefill is one submit per layer |
| `ttft_ms` | median 141.6 (127.8 - 178.5) |
| `decode_tps` | median 48.778 (47.44 - 48.83) |
| step from `total_seconds` | **20.17 - 20.75 ms/token** |
| `generation_mode` | `ordinary`, `scalar: True` in the entry |

So the reference is **not** winning on submit count. It makes **127 submits/token** where our tree now makes **103**,
and it is still 0.9 ms/token faster. The decomposition follows:

| class | ours (pinned) | reference (stock governors) |
| --- | --: | --: |
| kernels | 16.0 ms | ~17.5 ms (implied: 20.17 - 127x21 us) |
| per-submit fixed | 2.16 ms (103 x 21 us) | 2.67 ms (127 x 21 us) |
| host (non-kernel) | **2.8 ms** | **~0** - the 64 tokens run inside one C frame |
| step | 21.04 ms | 20.17 ms |

Our kernels and our submit count are both *better* than the reference. The deficit is entirely the host column, and the
reference's host is near zero because `scalar: True` compiles the decode loop into C.

**This corrects `75ed9c4c5`.** That note sized the DecodeLoop at 0.138 ms (the logits copy + argmax) and concluded it "does
not recover the whole 2.8-3.9 ms host column". The 2.8 ms column is: attention CPU kernels ~0.53 ms (2.5% of step) plus
**~2.27 ms of Python round-trip per token**. A C loop removes the round-trip, not the attention. So the lever is
**~2.3 ms/token**, i.e. **4x qwen2-05b's 0.544 ms gap**, and the 0.138 ms figure was only the part that is easy to measure
in isolation.

Gate unchanged: `logits_sha256=cb30e91817239109ffd0a5870046e128`, generated ids, then 3+3 in the 52-55 C band.

## qwen2-05b: the manifest's own number does not reproduce either (measured today)

Ran the reference's recorded launcher verbatim — `retime_model.sh qwen2-0.5b` with
`TREE=/home/orangepi/tg-retime-pack-fix`, and verified the tree before the run:

```
git rev-parse HEAD                 1107c67b268ca3b7bee7f6b20b2de892046e54fe
git diff | sha256sum               b98eee0061aea3995cc738e7daf61a76c8dd146e58ecc29db020715eb30bd929  (== manifest)
checkpoint                         Qwen2-0.5B-Instruct-Q8_0.gguf  a07bd33b...158ff
protocol                           3 warm-ups + 5 measured, 128 in / 64 out, ctx 512
```

| source | prefill | decode |
| --- | --: | --: |
| `retime-20261114/qwen2-0.5b/run_manifest.json` (recorded 2026-11-14, same tree+diff) | 150.7-151.4 ms | **43.18-43.78 tok/s** |
| the same launcher today (`ref-qwen2/retime-verbatim/report.json`) | 151.4 ms | **37.249 tok/s** (42.38 / 37.25 / 34.79 / 40.52 / 34.93) |
| published cell (`benchmark-qwen-current-api-20261102.json`) | 141.62 ms | **48.78 tok/s** |

Temperature: 59 C at start, 70 C at end today; the manifest recorded 51 -> 63 C. The trial sequence falls as the board
heats (42.4 first, 34.8 last), so today's gap is thermal in part — but it means **43.4 is not reproducible on demand**,
and the published 48.78 comes from a different harness again (`scalar: True`, backend `~/tinygrad`, stock governors,
3+10 HTTP requests, 8152 submits per 64-token request).

## qwen2-05b class decomposition against the published cell

The published report records `npu_submissions = 8152` for 64 decode tokens; subtracting one prefill submit per layer
(24) gives **127 submits/token**. Ours is 103. Per-submit cost is the measured 21 us.

| class | ours | reference (published) | delta | provenance |
| --- | --: | --: | --: | --- |
| kernels | 16.0 ms | ~17.5 ms (implied) | -1.5 ms | ours: per-shape probe x calls; ref: step - 127x21 us |
| per-submit fixed | 2.16 ms (103) | 2.67 ms (127) | -0.51 ms | measured 21 us/submit |
| host / per-token round-trip | **2.8 ms** | **~0** (C loop, `scalar: True`) | **+2.8 ms** | ours: step - device; ref: 64 tokens in one frame |
| **step** | **21.04 ms** | **20.17 ms** | **+0.87 ms** | |

Ours is better on both sub-classes we control — faster kernels and 24 fewer submits — and still loses, because the
reference pays nothing per token on the host. That is the row in one table: `qwen2-05b` is a host-loop row, not a
kernel row.

## qwen2-05b: the checkpoint difference is metadata only - no confound

M376 recorded that our certified row ran `checkpoints/Qwen2-0.5B/qwen2-0_5b-instruct-q8_0.gguf` (`834f4115`) while the
published cell ran `Qwen2-0.5B-Instruct-Q8_0.gguf` (`a07bd33b`). Measured now:

```
same tensor names (290)          True
byte differences                 11,184 of 531,065,536   (0.0021%)
all differences below            6,000,000 B  -> 0 above 6 MB
tokenizer ids for the same text  identical
```

The weights are byte-identical from the data section onward; the differences are the `general.name` string and the
tokenizer/metadata block. So the two checkpoints are the same model for timing purposes and **the -2.6% is not a
checkpoint artefact**. One real difference remains: our certified argv uses `--gen 63` where the reference decodes 64.

## REPRODUCED: the published qwen2-05b decode cell is 48.86 tok/s live

Ran the published cell's own harness (not a CLI approximation): `python -m onpu --backend ~/tinygrad`, model imported
and loaded with `profile ROCKCHIP, context 512, npu_prefill/npu_decode auto`, then 3 warm-ups + 10 measured
`/v1/chat/completions` requests with the published fixture. Script and raw report:
`docs/rknpu/results/ref-qwen2/api-repro/repro_api.py`, `.../report.json`.

| | published cell | live reproduction | delta |
| --- | --: | --: | --: |
| decode tok/s (median of 10) | 48.78 | **48.863** | +0.17% |
| step from `total_seconds` | 20.17-20.75 ms | **20.146 ms** | -0.02 ms |
| `npu_submissions` / 64-token request | **8152** | **8152** | exact |
| TTFT (median) | 141.62 ms | **103.30 ms** | -38.3 ms |
| placement | `scalar: True` | `scalar_decode_loop ready, nonstream_batch 32` | same |
| temperature | 78.5 -> 81.3 C, stock governors | 75.8 -> 78.5 C, pinned | hotter/better clocks |

The submit count matching exactly at 8152 is the strongest evidence that this is the same configuration, not a lookalike.

### What the reproduction changes about the row

1. **Decode is confirmed: 48.86 live, and we are at 47.52 -> -2.7%.** The published 48.78 is not a paper number.
2. **Prefill moves the other way.** The published TTFT of 141.62 was measured with DDR at 528 MHz at the start of the
   request (`clocks_before` in its own trial record), so it is a clock-limited number. At pinned DDR the same
   configuration reads **103.30 ms**, while our certified prefill is **136.9 ms**. Against the published cell we look
   *ahead* on prefill; against the same configuration at the same clocks we are **+33.6 ms, or 32.5% slower**.
3. So `qwen2-05b` is not one gap but two, and the larger one is prefill, which the published table hid.

### The per-class target, now from both sides at the same clocks

| class | ours | reference (live) | delta |
| --- | --: | --: | --: |
| decode step | 21.04 ms | 20.15 ms | +0.89 ms |
| of which kernels | 16.0 ms | ~17.5 ms (implied) | -1.5 ms |
| of which per-submit (103 vs 127 x 21 us) | 2.16 ms | 2.67 ms | -0.51 ms |
| of which host / per-token round-trip | **2.8 ms** | **~0** | **+2.8 ms** |
| prefill TTFT | 136.9 ms | 103.30 ms | **+33.6 ms** |

## The DecodeLoop premise is wrong for this tree: the Python glue is 0.31 ms/token

Measured the certified qwen2-05b decode loop by phase (`extra/rockchip/host_split.py`,
`docs/rknpu/results/qwen2-05b-host/host_split.json`, 63 tokens, 8 warm-ups, median):

| phase | median ms | p10 | p90 |
| --- | --: | --: | --: |
| `item_prev` (read previous token) | 0.071 | 0.069 | 0.084 |
| `embd` (gather row) | 0.000 | 0.000 | 0.001 |
| **`call`** (`model(...)` -> TinyJit) | **20.954** | 20.804 | 21.533 |
| `realize` | 0.026 | 0.025 | 0.029 |
| `item_new` (read this token) | 0.218 | 0.212 | 0.228 |
| step | 21.274 | 21.121 | 21.849 |

Everything is inside `model(...)`. The glue a C decode loop would remove - reading the token, the
`.realize()` hop, reading it back - is **0.315 ms/token**, not 2.8. The rest of the "host" column is
inside the captured call: the CPU kernels (attention, norms, swiglu, embedding, argmax) that run
between NPU submits, plus the TinyJit dispatch.

**This retires the DecodeLoop as the plan's main lever for `qwen2-05b`** (and by the same measurement,
for the other decode rows). It was sized at 2.3 ms by subtracting attention from the host column;
the direct measurement says the removable part is 0.3 ms. The 0.138 ms logits+argmax figure was
right about the order of magnitude and the 2.3 ms figure was wrong.

The real split needs the fused Linear's own counters, which `prefill_split.py` reads per phase
(`fused_stats`: submit / quantise / dequantise / sync) for both prefill and decode.

## qwen2-05b per-kernel decomposition, ours vs the reference

Ours, from one instrumented decode step (`census_model.py`, `--segs 1`, so absolutes are inflated and only the
per-call column and the shares are used) plus the un-instrumented class split (`prefill_split.py`):

| kernel | calls | us/call | submit us/call | class |
| --- | --: | --: | --: | --- |
| `rockchip_linear_1_9728_896` gate/up | 24 | 305.2 | 294.6 | NPU, 28.6 GB/s |
| `rockchip_linear_1_896_4096` down (K-merged) | 24 | 190.0 | 179.8 | NPU, 22.9 GB/s |
| `rockchip_linear_1_24384_896` head | 6 | 720.7 | 714.3 | NPU, 30.4 GB/s (96% ceiling) |
| `rockchip_linear_1_1152_896` qkv | 24 | 56.4 | 50.7 | NPU, 18.3 GB/s (58%) |
| `rockchip_linear_1_896_896` o | 24 | 50.7 | 45.2 | NPU, 15.8 GB/s (50%) |
| `rockchip_linear_1_5632_896` head tail | 1 | 182.9 | 177.9 | NPU |
| `rockchip_attn_1_512` | 24 | 31.1 | 0 | CPU |
| `rockchip_swiglu_1_4864` | 24 | 23.3 | 0 | CPU |
| `rockchip_logits_argmax_7_151936` | 1 | 129.8 | 0 | CPU |
| `rockchip_q8_embed_1_896` | 1 | 2.3 | 0 | CPU |
| `E_*` / `r_*` (norms, residual) | 171 | ~0.02-0.05 | 0 | CPU |

Class split, un-instrumented, per decode token (`prefill_split.py`):

| class | ms | share |
| --- | --: | --: |
| submit (ioctl wall) | 18.31 | 80.7% |
| quantise (CPU, inside fused C) | 0.39 | 1.7% |
| dequantise (CPU, inside fused C) | 0.58 | 2.5% |
| cache syncs | 0.30 | 1.3% |
| residual = CPU kernels + dispatch | 3.11 | 13.7% |
| **step** | **22.68** | |

Inside the residual, the named CPU kernels are attention 0.75, swiglu 0.58 and argmax 0.13 = **1.46 ms**; the
remaining **1.65 ms** is executor/dispatch inside the captured call. Python glue outside the call is **0.315 ms**.

Reference, from the live reproduction and its own profile:

| quantity | value |
| --- | --- |
| submits / token | 127 (8152 = 64x127 + 24) |
| step | 20.15 ms |
| kernels seen in its profile | CPU reduce `r_14_28start_pos...` 618 us/call (its attention), `rockchip_int8_1_4096_1024` 149 us/call, `rockchip_int8_1_896_768` 181 us/call |
| per-kernel profile of the *published* build | not recorded anywhere in the archive (its `native_execution.decode.profile` is `[]`) |

The comparison that survives: ours makes **24 fewer submits** and pays **1.27 ms of fused-C CPU work + 1.46 ms of
named CPU kernels + 0.32 ms of glue**, and still loses 0.89 ms/token. So the deficit is not submit count, not kernel
width, and not Python glue - it is the **1.65 ms of in-call dispatch plus the 1.46 ms of CPU kernels**, against a
reference that runs its whole token inside one C frame with its CPU attention inside that frame.

## The decode graph does NOT run through the replay C path - that is the 1.65 ms

Measured `replay_c`'s own counters across 63 decode tokens (`host_split.py`, `host_split2.json`):

```
segs       0.0   per token
c_ms       0.0
py_ms      0.0
arr_ms     0.0
calls_c    0.0
exec_ms   20.6
```

Zero segments, zero C-side time. With the fused INT8 Linear installed, every Linear is its own CPUProgram and the
decode step is ~270 separate executor dispatches (97 fused Linears + 171 `E_*`/`r_*` + attention + swiglu + argmax),
not one replay frame.

That is the structural difference from the reference: its `scalar_decode_loop` runs the whole token inside one C
function whose kernel addresses are baked in, so it has **one** Python->C transition per token while we have ~270.
The 1.65 ms of in-call dispatch measured in the residual is this, and it is the only remaining lever large enough to
close 0.544 ms with margin.

**What this rules out, measured:** submit count (we have 24 fewer and lose), kernel width (our wide kernels are at
93-96% of the 31.3 GB/s ceiling), Python glue outside the call (0.315 ms), and the logits path (argmax is native,
0.13 ms).

**What it requires:** make the decode graph one `replay_c` segment (it currently emits none) so the whole token is one
C call. `replay_c` already emits `((void(*)(void*))addr)(a)` with the arguments packed in C - the gap is that the
fused Linear bypasses it, so the port has to wrap the fused-Linear call as a replay-callable kernel rather than
reimplementing it.

## Head chain: paired A/B done (2/3 pairs, median +0.62%)

Chain on (97 submits) against chain off (103 submits), same protocol, back to back:

| trial | on | off | ratio |
| --- | --: | --: | --: |
| 1 | 47.663 | 47.156 | 1.0108 |
| 2 | 47.617 | 47.324 | 1.0062 |
| 3 | 45.722 | 46.982 | 0.9732 (on ran 1-2 C hotter) |
| median | | | **1.0062** |

Predicted from 6 fewer submits at 21 us = 0.126 ms on 21.04 = +0.60%, and the median is +0.62%. `generated_ids` were
identical 63/63 in all three trials against the 103-submit baseline.

So `qwen2-05b` moves 47.52 -> ~47.6, **not** to 48.78. Its remaining gap is ~1.1 ms/token, and the row stays behind.

## The published config cannot be profiled through its own app - measured, not assumed

Ran the same API reproduction with `ONPU_REPLAY_PROFILE=1` (verified first that the flag is NOT in qwen2's
30-entry registry recipe, so the worker's `os.environ.update(required_environment)` cannot overwrite it):

```
complete: true    npu_submissions 8152    decode 48.17 tok/s (48.86 unprofiled, -1.4% for the counters)
metrics keys: ... no profile field
api.log lines mentioning profile/kernels: 0     worker output: nothing
```

So the app path yields the rate and the submit count but **no per-kernel table**. The archive's published report
declares `native_execution.decode.profile = []`, and the worker does not print or expose the labels it accumulates.
The only per-kernel reference data that exists is the retime build's profile (`ref-qwen2/kernel-profile.md`), which is
a different flag set and is quoted as shares only.

## tinyllama and qwen3-06b: in-model class split (first time for both)

`prefill_split.py`, `DEV=CPU`, 128-token prompt, 12 decode tokens, per-token averages:

| class | tinyllama | qwen3-06b |
| --- | --: | --: |
| submit (ioctl) | 34.15 (90.6%) | 21.12 (85.1%) |
| quantise | 0.25 | 0.19 |
| dequantise | 0.36 | 0.27 |
| cache syncs | 0.18 | 0.21 |
| residual (CPU kernels + dispatch) | 2.73 | 3.02 |
| **wall** | **37.67** | **24.82** |
| fused calls / tasks | 89 / 336 | 113 / 357 |

Their gaps are 0.80 ms (tinyllama) and 0.384 ms (qwen3-06b), so both need **20-25% of the non-submit column** or
another submit reduction - the same shape as `qwen2-05b`.

**A stale figure is retired here:** `kernel-decomposition.md` lists tinyllama attention at **4.08 ms** (8.5% of its
33.9 ms step). That is larger than the whole fresh residual (2.73 ms), so it cannot be current - it predates the
`FP16_ATTN` ship. Any lever sizing for tinyllama's attention must be re-measured; the figure is not usable.

qwen3-06b's own table lists attention 1.49 ms of a 25.09 ms step, which does fit inside its 3.02 residual, so that one
stands.

## VIZ=2 works, but the aggregate mixes prefill and decode

Ran tinyllama with `VIZ=2` (1 warm-up + 1 measured, 2 decode tokens). The tool saved its pkls and
`python -m tinygrad.viz.cli` lists the sources (`CPU`, `TINY`, `PYTHON:COPY`). The CPU top table is dominated by the
**prefill** shapes because both prefills are in the same profile:

| entry | total | calls |
| --- | --: | --: |
| `E_352_64_32_8_4` | 2623.62 ms | 22 |
| `r_2816_4_512_4` | 959.55 ms | 44 |
| `E_64_128_32_8_4` | 943.36 ms | 22 |
| `E_360448_32_2` | 775.63 ms | 22 |

Decode's CPU kernels (attention, swiglu, argmax at m=1) are each below 2% of that aggregate and therefore not
separable from it. `--interval` needs start/end markers, and `bench_replay_c`/`bench_llm` emit none; `-q` matches
rewrite sources, not kernel names.

So a decode-only `VIZ` timeline needs either a marker around the decode loop or `--prompt 1` (which changes the
shapes). That is the next instrumentation step, and it is why the 2.7-3.0 ms residual of the three decode rows is
still split only into "named CPU kernels 1.46 ms + rest" for qwen2-05b and not at all for tinyllama.

## Decode-only timeline via markers (the missing instrument, now working)

Added `profile_marker("decode_start"/"decode_end")` around the decode loop in `bench_llm.py`; they are no-ops
without `PROFILE`. Then `VIZ=2 ... && python -m tinygrad.viz.cli --interval decode_start decode_end -t 18 -s CPU`
gives the decode window alone, for the first time:

tinyllama, one token (sum 38.3 ms against a 37.7 ms step):

| kernel | ms | calls | share |
| --- | --: | --: | --: |
| gate/up `rockchip_linear_1_11264_2048` | 16.65 | 22 | 43.1% |
| down `rockchip_linear_1_2048_4096` | 8.92 | 22 | 23.1% |
| qkv `rockchip_linear_1_2560_2048` | 4.38 | 22 | 11.3% |
| o `rockchip_linear_1_2048_2048` | 3.64 | 22 | 9.4% |
| head `rockchip_linear_1_32000_2048` | 2.09 | 1 | 5.4% |
| attention `rockchip_attn_1_512` | **1.10** | 22 | 2.8% |
| swiglu `rockchip_swiglu_1_5632` | 0.68 | 22 | 1.8% |
| `E_512_4` + `r_512_4` | 0.77 | 113 | 2.0% |
| argmax | 0.12 | 1 | 0.3% |

**This retires the 4.08 ms tinyllama attention figure for good: the real decode attention is 1.10 ms/token**, 2.8% of
the step. The cross-check is the sum: 38.3 ms attributed against a 37.7 ms measured step.

Consequences for tinyllama's 0.80 ms gap:
- attention can yield at most ~1.1 ms total and is already 2.8% - not the lever the old table implied;
- the only kernel with real headroom is **down at 20.7 GB/s (66% of the 31.3 ceiling)**, 8.92 ms of the step;
- swiglu 0.68 ms plus the E/r 0.77 ms are the rest of the non-submit budget.

## tinyllama's `down` lever: the harness that would measure it is stale

`bench_splitk_merge.py` is the right instrument (it already carries the tinyllama `ffn_down, 2048 x 5632` geometry and
measures submit count + median device time per arm in one process), but it cannot run against this tree:

```
AttributeError: '_FusedKey' object has no attribute 'split_merged'
  bench_splitk_merge.py:150, in the MERGE_SPLIT_K arm check
grep split_merged extra/rockchip/npu_linear.py -> no match
```

The attribute is gone from the implementation. `MERGE_SPLIT_K` has been replaced by the `k2` field / two-window
`qz_row` / `k_accum` dequantise that the earlier session shipped, so the harness asserts on a plan-time discovery that
no longer exists. It is not a bug in the model: the tail is already merged inside the `k2` plan.

**Next step, precise:** add `(2048, 4096)` to `_SHAPE_IDS` and read `fused_stats[16+slot]` in model, which splits
submit from kernel for that geometry without touching the plan API; or port `bench_splitk_merge.py` to `k2`
(`km.k2 != 0` in place of `km.split_merged`).

## Correction: tinyllama's `down` is at 96% of ceiling, not 66% - every kernel is at ceiling

The per-shape counters (`_SHAPE_IDS` already carries `(2048,4096)` as slot 4, so no edit was needed) read over a
tinyllama decode, per token:

| geometry | calls/token | submit us/call | bytes (incl. merged tail) | GB/s | % of 31.3 |
| --- | --: | --: | --: | --: | --: |
| `o` 2048x2048 (slot 3) | 22 | 145.2 | 4.19 MB | 28.9 | 92% |
| `down` 2048x4096 (slot 4) | 22 | 381.9 | **11.53 MB** (k=4096 + merged 1536) | **30.2** | **96%** |
| `qkv` 2560x2048 (slot 6) | 22 | 178.4 | 5.24 MB | 29.5 | 94% |
| gate/up 11264x2048 | 22 | 757 | 23.07 MB | 30.5 | 97% |

The previous entry called `down` "20.7 GB/s, 66% of ceiling" by dividing by the **visible k=4096** only and ignoring
the `k2`-merged 1536-deep tail that rides the same submit. With the tail counted it is 30.2 GB/s, i.e. at the ceiling
like every other kernel.

**So tinyllama has no kernel headroom at all.** Its step is 37.5 ms = submit 34.12 (90.9%) + non-submit 3.4 ms
(attention 1.10, swiglu 0.68, `E_/r_` 0.77, argmax 0.12, quant+dequant+sync 0.79). Its 0.80 ms gap can only come
from that non-submit column, and the largest two items there are attention (1.10) and swiglu (0.68).

## Scoping the swiglu fusion for tinyllama decode: the existing kernel does not cover this shape

`pack_ffn_tail.py` is the bit-exact fused silu(gate)*up kernel, and it is the natural tool for tinyllama's measured
0.68 ms swiglu launch. It does **not** cover the decode case as it stands:

| requirement | prototype |
| --- | --- |
| m = 1 (decode) | `time_pack.py` only exercises `(64, 9216)` and `(128, 9216)`; no m=1 path |
| plane parts for the geometry | `parts = ((0,864),(864,864),(1728,832)) if n == 2560 else ((0, n),)` - only n=2560 is split correctly |
| tinyllama gate/up | n = **11264** (gate 5632 + up 5632) in one shallow Linear, width 5632 per half |

So the 0.68 ms is real and addressable, but the fusion needs a decode-shaped variant: m=1, n=11264, with the gate and up
halves' plane layout taken from the plan that actually runs (the dequantise emitter's `parts` for that geometry), not
from the prototype's baked table.

Gate on `generated_ids` against the certified tinyllama run, then a 3+3 in the 68-70 C band, and only point
`pinned_table.py` at it if decode exceeds 27.04 tok/s.

## The exact layout a decode-shaped swiglu fusion must walk (implementation map)

`_matmul_parts(m=1, n=11264, k=2048, cores=3, int8=True)` gives

```
step = round_up(ceildiv(11264, 3), 32) = 3776
parts = ((0, 3776), (3776, 3776), (7552, 3712))
```

so the plane buffer is **column-part blocked**, and the gate/up halves straddle it:

| part | columns | contents |
| --- | --- | --- |
| 0 | 0 .. 3775 | gate only |
| 1 | 3776 .. 7551 | gate 3776..5631 **and** up 5632..7551 |
| 2 | 7552 .. 11263 | up only |

A fused kernel writing `out[j] = silu(g[j]) * u[j]` for `j < 5632` therefore needs: part 0 for `j < 3776`, part 1 for
`3776 <= j < 5632` (gate) while `u[j]` for those same `j` lives at offset `j + 5632` inside **part 2** (`j+5632` in
7552..11263) or part 1 for the first 1920 up columns; and `j >= 3776`'s `u` is in part 2 throughout. The dequantise
emitter writes `dst[dst_col + offset + j]` per part, so the fused loop has to carry both a gate index and an up index
per part rather than one `j`.

That is the whole difficulty: not the silu (proven bit-exact in `swiglu.c`), but the two-index walk across a part-blocked
buffer. A naive `out[j] = plane[j] * plane[j+5632]` reads the wrong columns for every `j` in part 1.

Gate: `generated_ids` against the certified tinyllama run, then 3+3 in 68-70 C, and `pinned_table.py` only if decode
exceeds 27.04 tok/s.

## Correction: at m=1 the plane layout is flat - the fusion is a post-pass, not a cross-part walk

My previous entry said the fused loop needs "a gate index and an up index per part" because the parts are column
blocks. Re-reading the emitted addressing fixes that:

```
src  = draw + g*(m*n) + (dst_col+offset)*m + row*width      // row = 0 at m=1
dst  = dout + t*n + (dst_col+offset) + j
```

At **m = 1** every term with a row index vanishes (`row = 0`, `t = 0`), so the plane buffer is one contiguous int32 per
column: address = `draw + col`. The `parts` only decide which submit writes which column range; they do not change the
address formula.

So the fused write is exactly

```c
// inside the existing per-part loop, with gcol = dst_col + offset + j
if (gcol < 5632) out[gcol] = silu((float)draw[gcol] * a * dw[gcol])
                             * ((float)draw[gcol + 5632] * a * dw[gcol + 5632]);
```

The only subtlety is using the **global** column `gcol`, not the local `j` - using `j` reads 5632 columns too early for
every column in part 1 (the error my previous note described as a layout problem, when it is an index bug).

That makes the fusion a post-pass appended to the emitted dequantise for the gate/up geometry: the separate
`rockchip_swiglu_1_5632` launch (0.68 ms/token on tinyllama) disappears, the dequantise work is unchanged, and the
numerics are the same two fp32 multiplies plus the `swiglu.c` silu that is already bit-exact.

## tinyllama's gate baseline is `tinyllama-ktiles`, not `tinyllama-11b` - they are different arms

Three tinyllama reports on disk, and only one is the certified row:

| report | decode tok/s | submits | first ids |
| --- | --: | --: | --- |
| `tinyllama-ktiles` (**the table's SRC**) | **26.4682** | 90 | `29871, 29896, 29900, ...` |
| `pinned-tinyllama` | 26.1947 | - | `29871, 29896, 29900, ...` |
| `tinyllama-11b` | 25.4097 | - | `29896, 29929, 29929, ...` |

`pinned_table.py` maps `"tinyllama": "tinyllama-ktiles"`, and the certified band is 67.5-70.2 C. A swiglu gate run
must compare `generated_ids` against **`tinyllama-ktiles/report.json`** and be certified in that band. `tinyllama-11b`
is not the same arm - its ids differ at token 0 - so gating against it would fail for a reason unrelated to the change.

## Swiglu fusion implemented (was: specified only)

The dequantise now writes `silu(gate)*up` itself for a fused gate/up geometry at m=1, removing the separate
`rockchip_swiglu_1_5632` launch (0.68 ms/token on tinyllama).

How it is wired:
- `_FusedKey.swiglu` + `_fused_plan(swiglu=)` + `_FusedInt8Plan.swiglu` (only honoured at m == 1), and the plan's
  returned shape is `(rows, n/2)` in that case.
- `SWIGLU_GEOM: set[(n, k)]` in `npu_linear`, populated by `prepare_linears` for any Linear with
  `columns == 2 * tile and columns >= 4096` (which is what `fuse_linears` leaves behind), and honoured inside
  `_fused_plan`, so no call site had to change.
- The post-pass runs **after** every part has written its columns, so it needs no cross-part indexing - just
  `out[i]` and `out[i+half]`. That sidesteps both traps recorded earlier (`j` vs `gcol`, and the unwritten up value).
- It carries a scalar copy of `swiglu.c`'s exp2 polynomial (same constants, division not reciprocal, same
  NaN/inf/-150 clamps) and `model.py` skips `_swiglu_gated` when `ffn_gateup.swiglu_fused` is set.

First evidence (4-token run): `generated_ids` `[29871, 29896, 29900, 29900]` **identical** to
`tinyllama-ktiles`, submits 89 (the head chain's -1, not this change - the removed kernel was CPU-side).

**Scope note:** the geometry test also matches `qwen2-05b` (9728 = 2x4864) and `qwen3-06b` (6144 = 2x3072), so all
three SiLU decode rows now run this path and each needs its own `generated_ids` gate and re-certification.

## Swiglu fusion: implemented, gate passed, measured slower - reverted (M380)

The fused post-pass worked exactly as designed: plan shape `(rows, n/2)`, the `rockchip_swiglu_1_5632` launch gone,
`generated_ids` `[29871, 29896, 29900, 29900]` identical to `tinyllama-ktiles`, tree reverted afterwards.

Certified 3+3, same 67.5-70.2 C band as the baseline:

| arm | trials | median |
| --- | --- | --: |
| baseline (`tinyllama-ktiles`) | 26.5078 / 26.3753 / 26.4682 | 26.4682 |
| fused | 26.2861 / 26.3515 / 26.4007 | **26.3515** |

0 of 3 trials better, TTFT 237.3 vs 230.2 ms. The removed 0.68 ms was not exposed time: the separate swiglu kernel ran
as a thread-split CPU kernel in its own slot, while the fused pass runs serially inside the C call and delays the next
submit. So the "0.68 ms prize" measured from the timeline was a launch duration, not headroom.

**This closes the swiglu route for tinyllama** (and by the same geometry, for qwen2-05b and qwen3-06b). The remaining
non-submit column is attention and the `E_/r_` norm/residual kernels, which have not been ablated.

## Attention is exposed, and the fast arm is already shipped

`ab_attn_decode.py` (real arms, `SPLIT_DECODE` on vs off, one process, ABBA), pointed at qwen3-06b:

```
split (shipped) 28.84 / 29.05 / 28.96 ms      serial 31.26 / 31.35 ms
ratios 1.0845 1.0809 1.0814 1.0801 1.0824     median 1.0814    wins 5/5
```

So attention is **not** hidden: changing its implementation moves the step by ~8% (~2.3 ms). That settles the
question the two failed ablations could not (M381) - and it also says the remaining 0.25 ms on qwen3-06b cannot come
from *this* attention, because the split arm is already the shipped one and nothing faster exists in the tree. The
reference's attention is far worse (618 us/call under profiling), so this row is not behind because of attention.

Next: the only row with no decomposition at all is `gemma4-e2b` (+15.4% prefill, 73.9 ms), so that is where the
remaining effort goes.

## gemma4-e2b prefill decomposition (first for this row)

`prefill_split.py --prefill-warm 2` (the earlier attempt measured 2013 ms because the first prefill also built its
plans inside the capture), 128-token prompt, 297 fused calls, 1137 tasks:

| class | ms | share |
| --- | --: | --: |
| submit (ioctl) | 269.95 | 48.1% |
| quantise | 22.96 | 4.1% |
| dequantise | 49.31 | 8.8% |
| cache syncs | 32.39 | 5.8% |
| residual (CPU kernels + dispatch) | **186.55** | **33.2%** |
| **wall** | **561.15** | |

The certified prefill is 553.0 ms against oNPU's 479.1, so the gap is 73.9 ms and **52% of this row's prefill is not
NPU time at all**. The three addressable CPU classes total 104.7 ms (dequantise 49.3 + syncs 32.4 + quantise 23.0),
and the residual is another 186.6 ms of CPU kernels and dispatch.

That is a different shape from the decode rows, where submit is 85-91%: gemma4's prefill moves 128 rows per Linear, so
the dequantise writes 128x the data and the cache syncs follow it. Halving the activation traffic (fp32 -> fp16
activations through the fused Linear) would touch ~105 ms of this table, more than the 73.9 ms gap.

Decode, for completeness (87.1 ms wall, 282 calls): submit 77.88 (89.4%), dequantise 0.98, syncs 0.58, residual 7.04.

## VIZ=2 does not scale to gemma4 - the profile is 620 MB in RAM-backed /tmp and arrives truncated

Added `prefill_start`/`prefill_end` markers to `bench_llm.py` (they work - the same mechanism isolated the decode
windows), then ran gemma4-e2b prefill under `VIZ=2`. The run completes (`report.json`, TTFT 12481 ms under
instrumentation), but the profile it writes is **620,522,911 bytes** to `/tmp/profile.pkl.orangepi`, and `/tmp` here is
tmpfs - RAM, 7.8 GB total. Both `viz.cli --interval` reads fail with

```
EOFError: Ran out of input
  serve.py:740 in load_pickle
```

i.e. the pickle is truncated, most likely because the writer was reclaiming memory while writing a 620 MB object on a
RAM filesystem during a 5+ GB model run.

So for gemma4-e2b the per-kernel split has to come from `RC.CALL_TRACE` (census-style, no pkl dump), which is the
instrument that already produced the per-kernel tables for the decode rows. Its own caveat applies: one op per segment
inflates absolutes, so shares and per-call values only.

The markers themselves are kept - they cost nothing without `PROFILE` and they are what made the decode windows
readable.

## gemma4-e2b prefill, per kernel (CALL_TRACE, no pickle)

`census_model.py --phase prefill` (warm prefill, then one traced prefill; one op per segment, so absolutes are
inflated - shares and per-call values only). Wall 584 ms, submit-only 281 ms.

| kernel | calls | wall us/call | submit us/call |
| --- | --: | --: | --: |
| `rockchip_linear_128_12288_1536` (gate/up) | 55 | **3468** | 2497 |
| `rockchip_linear_64_1536_4096` (down) | 82 | 1270 | 995 |
| `rockchip_linear_1_24384_1536` (head) | 10 | 1228 | 1206 |
| `rockchip_linear_128_4096_1536` | 4 | 905 | 557 |
| `rockchip_linear_128_8960_1536` | 1 | 1746 | 1088 |
| `E_32_35_8_8_4_4` (one call) | 1 | **8335** | 0 |
| `E_128_48_32_4_4` (one call) | 1 | 2232 | 0 |
| `r_65536_3_16` | 1 | 1154 | 0 |
| `E_32_512_3_4` | 175 | 92 | 0 |
| `r_128_384_4` | 175 | 57 | 0 |
| `E_8_128_128_2` | 28 | 271 | 0 |

Two classes, and only one is big:

1. **The 128-row linears, ~382 ms of wall** (submit 281). The dominant one, gate/up at 12288x1536, moves an 18.9 MB
   int8 weight in 2497 us of submit - **7.6 GB/s, 24% of the 31.3 ceiling** - while doing 4.8 GFLOP in 2.5 ms
   (**1.9 TFLOP/s against the 6 TOPS recipe**). So gemma4's prefill is compute-bound at m=128, about 3x off the
   recipe, and 55 calls of that shape are the 73.9 ms gap and more.
2. **The CPU side is only ~50 ms** (the four biggest single-shot elementwise kernels are 8.3, 2.2, 1.2, 0.8 ms; the
   rest is 175-call loops at 57-92 us). Halving all of it would not close the gap.

This closes the question the fp16/sync work raised: gemma4-e2b is **not** a CPU-traffic row, it is an m=128 NPU
efficiency row. The only measured attempt at that class (`PREFILL_TILE_W=6144`) was 21% worse, so the next step is a
tiling/geometry experiment on this specific shape, not another host-side change.

## qwen3-06b's argmax: the threads split PIECES, so the widest piece is scanned by one core

Needed to close this row: 24.96 -> 24.70 ms, i.e. **0.26 ms**. The decode timeline puts
`rockchip_logits_argmax_7_151936` at **0.253 ms** - essentially the whole gap.

Reading `logits_native.py`: `THREADS = 4` and the split is `for i in range(group, n, THREADS)`, i.e. **over the 7
tiles**, and the inner loop `for (int j = 0; j < widths[i]; j++)` is scalar. So thread 0 scans a 24384-wide tile
alone while the other three work on smaller tiles, and the cost is 151936 values in 253 us = **1.7 ns/value**, a
scalar scan.

Splitting **columns** across the four threads instead (per-thread partial max per tile, then the existing
index-ordered combine) should take it to ~65-80 us, saving **~175 us** - about two thirds of the gap. It is a
numerics-sensitive change (tie-breaking must stay lowest-index), which is why it needs the full id gate rather than a
quick timing run. Even at 65 us it leaves ~85 us short, so this row needs one more small item beside it - the
`E_16_64_2` / `E_8_64_2_2` / `r_16_32_4` / `r_8_32_4` rope+qk-norm cluster is 0.88 ms and is the only other CPU class
of the right size.

## tinyllama's submit floor is 89, and the reason the reference can go lower

`89 = 22 layers x 4 Linears + 1 head`. Inside a layer the four are strictly dependent (qkv -> attention -> o; gate/up
-> silu -> down), and the head is already one chained submit, so **89 is the floor for this architecture** - there is no
pair inside a layer that can share a submit.

The reference's 24-submit prefill (one per layer) is only possible because its swiglu never returns to the host: its
`rockchip_int8_swiglu_pack` does **dequantise + silu + quantise** in one kernel (the same description `bench_swiglu_vec`
gives it: 1.10 ms/call for 128x6144), so the down projection's payload is produced without a CPU boundary and the
layer's tasks can chain on the device.

Our tree crosses the CPU for swiglu, which forces a submit boundary between gate/up and down. That boundary is worth
**22 submits x 21 us = 0.46 ms** of tinyllama's 0.80 ms gap - and it is the only remaining item on that row that is
large enough.

Two ways to get it, both real changes:
1. `pack_ffn_tail.py` already emits dequant+silu+quantise and writes a down payload; wire it as the FFN-tail kernel and
   have the down plan run with its pre-supplied payload (`params[9] = skip_quantise` already exists). That removes the
   CPU round-trip and one kernel launch, but the submit boundary stays unless the pack itself is a device task.
2. Move the pack onto the NPU as a chained task, which is what the reference does - a much larger change.

So delta 1 alone buys ~1 launch + the fp32 round-trip (measured earlier at 0.68 ms launch for the swiglu *alone*, but
M380 showed that folding it into the dequantise serialised it and lost; a standalone pack kernel is the different arm
that has not been tried).

## Why the standalone pack kernel cannot close tinyllama's gap (before writing it)

The prescribed change replaces `rockchip_swiglu_1_5632` + the down projection's `qz_row` with one pack kernel that
writes the down payload. Its ceiling is arithmetic:

| item | saving |
| --- | --- |
| one kernel launch removed | ~0.02 ms |
| down's `qz_row` removed | **0.06 ms** - quantise is 0.25 ms/token across all 89 calls, and down is one of four Linears per layer |
| fp32 round-trip removed | ~90 KB/token, i.e. < 0.01 ms |
| submit boundary between gate/up and down | **0 unless the pack runs as a device task** - it is a CPU kernel, so the two submits stay |

So the pack is worth ~0.08 ms of a 0.80 ms gap. Worse, **M380 already removed this exact kernel** (by folding silu into
the gate/up dequantise) and the step got 0.4% *slower*, which says the swiglu's 0.68 ms is not exposed time at all.

The 0.46 ms in the previous entry assumes the layer's tasks chain on the device, which requires the pack to be an NPU
task (the reference's architecture), not a CPU kernel. So the honest split is:

* standalone pack kernel: ~0.08 ms, cannot close the row - do not build it for that reason;
* NPU-side chained pack: the only path to 0.46 ms, and it is a new device kernel plus a payload-lifetime change across
  two plans - a multi-session change, not a patch.

Both statements are measured/sized; the second is the only one worth starting.

## The "24 prefill submits" behind the 0.46 ms target is an inference, and unverified

`8152 = 64 x 127 + 24` was an arithmetic guess at how the published request splits between prefill and decode, and the
whole "the reference chains a layer into one submit" story rests on it. Two checks are negative so far:

- `MERGE_SUBMITS` does not exist anywhere in the published backend tree (`grep -rn MERGE_SUBMITS ~/tinygrad` -> no
  match), so nothing in the published code implements layer chaining;
- the direct measurement (one `max_tokens=1` request through the same API, whose `npu_submissions` would be
  prefill + 1 token) has not run: the probe's readiness handshake fails against the app's `/api/status` shape
  (`AssertionError` at the profile check, twice, with the server up and serving).

Until that number is read, the 0.46 ms device-chain target is **unproven** and must not be built against. The probe is
`docs/rknpu/results/ref-qwen2/prefill-submits/probe.py`; it needs its startup wait replaced with a fixed sleep (the
import call already queues behind readiness), then the two requests print `npu_submissions` for 1 and 2 tokens.

## MEASURED: the reference costs 127 submits per decode token and 24 per prefill - chaining is a prefill behaviour

The probe now runs (fixed 20 s wait, no profile-shape check) and returns, for the published configuration:

```
max_tokens=1 : 151 submits, prompt 128, ttft 100.76 ms
max_tokens=2 : 278 submits, prompt 128, ttft 100.54 ms, decode 47.16 tok/s
=> decode  = 278 - 151 = 127 submits/token
=> prefill = 151 - 127 = 24 submits for 128 tokens
```

So the `8152 = 64 x 127 + 24` inference was right, and it settles both halves:

1. **Prefill is one submit per layer** (24 for 24 layers) - the reference does chain a layer's work in prefill, which is
   a plausible part of why its live TTFT (103.3 ms) beats ours (136.9 ms).
2. **Decode is 127 submits/token, more than our 97 on qwen2-05b and 89 on tinyllama.** Layer chaining is *not* a
   decode behaviour of the reference; it spends more submits per token than we do and still wins 0.9 ms, because its
   host round-trip is zero and ours is not.

**This kills the 0.46 ms tinyllama device-chain target**: it would be a novel optimization, not a replication, and the
reference's own decode (127 submits, 20.15 ms) shows that fewer submits is not where its advantage lives. The prefill
chaining is real but belongs to a column where we are already ahead of the published cell.

## tinyllama: attention is exposed at >= 2.86 ms - 3.5x the row's 0.80 ms gap

`ab_attn_decode.py` pointed at tinyllama (real arms, one process, ABBA, temperature per trial):

```
serial 44.22 / 44.31 / 44.27 ms      split (shipped) 41.61 / 41.37 / 41.41 ms
ratios 1.0702 1.0661 1.0695 1.0628 1.0710 1.0691      median 1.0693      wins 6/6
```

Two things follow. The attention class is **exposed** - swapping its implementation moves the step by **2.86 ms** - and
that is **3.5x tinyllama's 0.80 ms gap**. It is the first class on any decode row measured larger than the gap it would
have to close, which makes a faster attention kernel the correct direction for this row (the rope cluster was 0.12 ms,
the submit column is at its 89 floor, the kernels are at 92-97% of ceiling).

The shipped arm is already `SPLIT_DECODE`, so the work is a *better* kernel, not a different flag: the split arm is
41.41 ms for 22 layers x 32 heads x d=64 at 512 context, i.e. ~1.9 ms/layer, against a KV-read bound of ~0.5 ms/layer
(512 x 4 kv-heads x 64 x 2 x 2 B = 524 KB at 33 GB/s = 16 us). So there is roughly 4x of arithmetic/latency headroom
inside the kernel itself, unlike the GEMMs which are at the memory ceiling.

## tinyllama's attention misses the fp16 arm by its own gate, and that is the lever

`attn_native.py:214`:

```python
f16 = bool(FP16_ATTN and kv.dtype is not dtypes.float and kv_heads and heads // kv_heads == 2
           and dim == 128)
```

| row | heads / kv_heads | ratio | dim | fp16 arm |
| --- | --- | --: | --: | --- |
| qwen3-06b | 16 / 8 | 2 | 128 | **yes** |
| tinyllama | 32 / 4 | 8 | 64 | **no** |
| qwen2-05b | 14 / 2 | 7 | 64 | **no** |

So tinyllama's decode attention runs the **fp32** path with an 8:1 GQA geometry, and the fp16 arm that already exists -
whose comment records "K loaded once per key for both heads" and 8-lane vectors - only covers the 2:1 / d=128 case.

That is the concrete headroom: an 8:1 / d=64 fp16 arm (one K/V load per key serving eight query heads, H8 vectors,
2-byte cache) is the same transformation the existing arm already does for two heads, and the A/B above says the class
is worth >= 2.86 ms exposed against a 0.80 ms gap. It is a source substitution in the same shape as `QK_NEW`/`PV_NEW`,
gated the same way (ids, then 3+3 at 67.5-70.2 C), not a new algorithm.

The d=64 H8 path needs 8 lanes of `__fp16` per 8 dims - d=64 gives 8 vectors per key, so the loop bound changes from
`d0 + 8 <= D_` to 8 iterations, and the two `qh` halves become eight.

## The gemma4 m=128 bank hypothesis is already handled in the code

Before spending a session on "a new recipe / CBUF bank arrangement", the source settles it (`npu_linear.py:1739`):

```
# 65536 is the FP16 CBUF bound (banks = ceil(m*k*2/32768) <= 4). The INT8
# recipe has no such limit: _int8_matmul_body accepts m<=128 at k<=2048 and
# m<=64 above that, exact at (64, 2560, 4096) in smoke_int8.py. Applying the
# FP16 bound to INT8 made a 128-token prefill take 8 weight passes instead
# of 2, which is why our prefill NPU time exceeds the reference's whole run.
row_tile = 128 if k_max <= 2048 else 64
```

gemma4's 12288x1536 is k<=2048, so m=128 is the **intended** geometry, `banks = 12` is legal for INT8, and the FP16
bound was deliberately not applied. The 1.9 TFLOP/s is the recipe's efficiency at that shape, not a mis-tiling - and
both subdivision axes (column width, row split) are already measured worse.

So the two candidate directions left in the plan are both closed by evidence rather than exhausted by effort:
* V-side hoist for nh==8: the K-side equivalent was flat (M388) for a mechanism that applies identically - the re-reads
  are L1 hits, and eight accumulator sets cost more registers than the V-side has to spare;
* gemma4 "new recipe": the shape is legal by design and both axes are refuted.

That leaves no lever in this tree that any measurement supports for the four trailing rows.

## V hoist for the nh==8 arm: a real, bitwise gain (3/3, +0.59%)

Unlike the K hoist (M388, flat because K lines are L1-hot), V is 512 KB/layer at 512 context, so the eight per-head
passes stream it from L2/L3. Hoisting the V load across the eight query heads (one load per key, d0 step 4 so eight
accumulators fit registers, j order unchanged) is bitwise:

| arm | trials | median |
| --- | --- | --: |
| baseline (`tinyllama-ktiles`) | 26.5078 / 26.3753 / 26.4682 | 26.4682 |
| V hoist | 26.6256 / 26.6449 / 26.6150 | **26.6256** |

Same 67.5-69.3 C, ids identical 63/63, paired **+0.44% / +1.02% / +0.55%**, median **+0.59%**. It does not flip the row
(27.04 needs +1.6%), but it is the first attention change that pays.

**Caveat before touching the table:** TTFT read 249.99 ms against 230.2 for the baseline, although this change cannot
touch prefill - prefill runs `attn_headgroup8`, a different function from the one edited. Tinyllama's TTFT has drifted
230 -> 238 -> 244 -> 250 across today's runs of unchanged prefill code, so the move is environmental, not attributable.
The row's prefill column must be re-measured before `pinned_table.py` points at this report.
