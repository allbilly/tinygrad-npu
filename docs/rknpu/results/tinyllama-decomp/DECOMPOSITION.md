# tinyllama decode: reproduction status and per-kernel decomposition

## The cell, and whether it reproduces

Published cell: **235.18 ms TTFT / 27.04 tok/s decode**. Ours: 26.40 tok/s (step 37.879 ms), certified in
`results/cert-mrowsoff-tinyllama`, trials `[26.404, 26.270, 26.407]`.

The reference does **not** reach it on this board, and the reason is now pinned.

**The cell's backend epoch no longer exists.** The published cohort
(`docs/benchmark-tinyllama-generic-runtime-20261031.json` -> `cohorts[1]`) points at
`tinyllama-generic-api-v2/results/tiny-api.json`, which pins its backend source file by file in
`source_before` and asserts `source_before == source_after`. Its settings are explicit:

```
profile tinyllama-1.1b-context512   scalar: true   decode_wait: true   embedding: true
backend_slug candidate              backend_stage tinyllama-generic-runtime-v1
R = /home/orangepi/tinygrad         fixture tiny-128.json (sha of input_ids 9f35ffebbd73)
```

Its launcher (`staged/tinyllama-generic-api-v2/probe.py`) is the same command and the same load call this tree uses,
and it **asserts** `scalar_decode_loop.ready` plus `decode_host_event_wait == true` — the scalar decode loop and
decode-event waits are what the cell measures, and the CLI route at 25.0 never had them.

Against that pin set today:

| check | result |
| --- | --- |
| pinned backend files | 311 |
| changed since the publication | **32** |
| recoverable from `~/tinygrad` git history (any ref) | **15** |
| **not found anywhere in history** | **17** |

The 17 that are gone are the decode path itself: `rockchip.py`, `rockchip_decode.py`, `rockchip_embedding.py`,
`rockchip_gelu_ffn.py`, `rockchip_prepare_pool.py`, `rockchip_recurrent.c`, `rockchip_recurrent.py`,
`rockchip_replay.py`, `rockchip_shared_pool.py`, `model.py`, and seven more.

So tinyllama's published 27.04 is **not reproducible from this tree**, and not because of temperature or protocol:
the backend it was measured on was never committed and 17 of its changed files have no recorded content. The
current-epoch reference reads 25.0. Our 26.40 is 5.6% ahead of that and 2.4% behind a number produced on a tree
that no longer exists.

This is the same class of finding the project already records for other cohorts ("source epochs are partly gone,
26-33 pins per cohort differ"): here it is 32, and the missing half is the decode loop.

## The reproduction attempt (fresh oNPU run, same protocol as the qwen2 cell)

`results/ref-tinyllama/api-repro/report.json`, 3 warm-ups + 10 measured, 128 in / 64 out, temp 0, port 8093:

| quantity | published | reference, current tree | ours |
| --- | --: | --: | --: |
| decode tok/s | **27.04** | **25.5395** | 26.40 |
| step ms | 36.98 | 38.544 | 37.879 |
| TTFT ms | 235.18 | **194.84** | 222.15 |
| `npu_submissions` | — | 7190 | — |
| temp °C | — | 74.846 - 81.307 | 66-69 |

**It does not reproduce — and not for a thermal reason.** The board ran at 74.8-81.3 °C, which is the same window in
which qwen2-05b reproduced exactly (75.769-78.538 °C, 48.863 against a published 48.78). Under identical protocol
conditions the reference lands 5.6% below its own published decode, while being **8% faster than its publication on
prefill** (194.84 vs 235.18 ms). One direction gained and the other lost: that is a decode-path change, not a clock
or protocol difference.

The pin-set audit above is the mechanism, and it is why this row cannot be closed by re-running anything.

**Consequence for judging this row.** By the project rule parity is judged against the published cell, so 27.04
stands as the target and we are 2.4% behind it. But the reference itself now reads 25.54 on this board, i.e. our
26.40 is **3.4% ahead of the reference as it exists today**. Both statements are true and this file carries both,
because "behind a published cell" and "behind the reference" have stopped meaning the same thing for this row.

## History dig: the epoch is not recoverable either

Searched both stores for the 17 decode-path files, by content hash and by path:

| search | result |
| --- | --- |
| codex sessions containing the pinned hash `2364a9582dce67b6` | **8** (Oct 30 - Nov 1, the publication window) |
| ... of those, containing a patch or source dump | **0** — all prose/manifest references |
| codex sessions with a `*** Update/Add File` patch for `rockchip_decode.py` | 2 (Oct 23, Nov 1) — neither reproduces the pin |
| opencode storage hits for `rockchip_decode.py` | **0** |
| `~/tinygrad` commits dated after the publication that "preserve … source snapshot" | 3 (Nov 13) — snapshot is *later*, 0 of 32 pins match |
| recoverable from any git ref, binary-hashed | **15 of 32**; the other **17** are the decode path |

**Corrected (M468).** "Exists nowhere" was too strong: that audit had searched only `~/tinygrad` and `~/oNPU` git plus the
session stores. Searching **all** archive trees on disk (`~/tg-*`, `~/*tinygrad*`, `staged/*runtime*`) recovers **16 of
the 32** changed pins, from `tg-per2-ARCHIVED` and `tinygrad-release-rk3588-20261115` — including
`rockchip_embedding.py`, `rockchip_int8.py`, `rockchip_cpu.py` and `gemma3n.py`.

The 16 that remain absent everywhere are the ones that decide a decode number:

```
rockchip_decode.py   rockchip_replay.py   rockchip.py   rockchip_shared_pool.py
rockchip_recurrent.{py,c}   rockchip_gelu_ffn.py   rockchip_prepare_pool.py   model.py
runtime/support/rockchip_int8.py
onpu/worker.py   onpu/runtime.py   onpu/app.py   onpu/rockchip_options.py
extra/rockchip/benchmark_inference.py
```

So two thirds of the pinned backend is recoverable from the trees, but the files themselves are not present anywhere on
disk in their pinned form.

**The code history, however, is recoverable (M470).** The codex session patches are *double-escaped* in the JSONL - a
literal `\n` survives `json.loads` - which is why every plain-text search found nothing. After normalising, the store
holds **20 full-file `*** Add File` blocks** for these filenames. None matches the pin on its own, because each file was
edited afterwards: the pinned state is the Add File content plus every subsequent `*** Update File` hunk in date order
up to 2026-10-31.

That is a mechanical reconstruction, not a guess, and it is the route to reproducing 27.04: replay the patch chain,
hash each candidate against `source_before`, and stop when the sha matches.

## Our per-kernel decomposition

`probe_decode_sites.py`, 32 steps, 22 layers, `device submit 34.84 ms`, `fused calls 89.0/step`.

| site | ms/step | calls | µs/call |
| --- | --: | --: | --: |
| `rockchip_linear_1_11264_2048` (gate+up) | 16.509 | 22 | 750.4 |
| `rockchip_linear_1_2048_4096` (down) | 9.038 | 22 | 410.8 |
| `rockchip_linear_1_2560_2048` (qkv fused: 2048 q + 256 k + 256 v) | 4.177 | 22 | 189.9 |
| `rockchip_linear_1_2048_2048` (o) | 3.469 | 22 | 157.7 |
| `rockchip_linear_1_32000_2048` (lm_head) | 2.453 | 1 | 2453 |
| **`rockchip_attn_1_512`** | **1.487** | 22 | **67.6** |
| `rockchip_swiglu_1_5632` | 0.224 | 22 | 10.2 |
| `E_512_4` + `r_512_4` + `E_32_32_2` + `E_4_32_2_2` + `E` | 0.324 | 157 | — |
| `rockchip_logits_argmax_2_32000` | 0.059 | 1 | 59 |
| embed | 0.002 | 1 | — |
| **total sites** | **37.743** | 89 submits | **34.84** |

Host = `37.743 − 34.84` = **2.90 ms**. Steps are 37.88 ms, so 0.14 ms is outside the segments (qwen2-05b's
comparable residual is ~0.09, qwen3-06b's 0.87 — tinyllama is the cleanest of the three).

| class | ms | share of host |
| --- | --: | --: |
| attention | 1.487 | 51% |
| in-call host (quant 0.25 + dequant 0.34 + syncs 0.18) | 0.775 | 27% |
| elementwise (5 sites, 157 calls) | 0.324 | 11% |
| swiglu (pooled, 10.2 us/call) | 0.224 | 8% |
| argmax | 0.059 | 2% |

## The lever

Gap to 27.04 is **0.90 ms/token** (`1/26.40 = 37.879`, `1/27.04 = 36.982`), and attention is **1.487 ms at
67.6 µs/call** — the highest per-call attention on the board, and 1.65× the whole gap.

tinyllama is 32 heads / 4 KV heads, so under the 4-way pool split (`H*g/4` = 0, 8, 16, 24) each call gets **eight
query heads over one KV head**: `nh == 8`. That is the branch `attn_headgroup` does **not** hoist — it has special
cases for `nh == 2`, `nh == 4` and (new) `nh == 3`, and `nh == 8` falls through to the generic per-head loop, which
re-widens the same K row once per query head. This is the same defect class that paid 0.088 ms on qwen2.

`RK_F16D` changes the arithmetic there (fp16 H8 QK, numerics-changing, needs a `ppl_gate`), so the
numerics-preserving candidate is an `nh == 8` hoist in fp32: one K widen per key feeding eight accumulators, bitwise
by the same argument as `nh == 2` / `nh == 4` (each head keeps its own ascending-d F4 sum).

Prerequisite, not yet done: an in-model ablation (`run_host_arm.py noattnd`, bracketed base → noattnd → base) to
confirm 1.487 transfers, since qwen3-06b's site value (1.431) understated its ablated cost (1.56-1.95).

## What the reference's own optimisation history says (dug from the session/artifact record)

The published cohort's prose names the mechanisms it used, and its `entry` asserts them:

```
static first-chunk capture · packed embedding · native scalar generation
exact activation scaling · shared FFN upload · decode event waits
entry: scalar true · decode_wait true · embedding true · profile tinyllama-1.1b-context512
```

Checked against this tree (`grep` over `tinygrad/` and `extra/rockchip/`):

| mechanism | in our RK3588 path? |
| --- | --- |
| packed / q8 embedding | **yes** (`embedding_native.py`) |
| scalar decode loop | no - only probes read the reference's flag |
| **decode event waits** (`decode_host_event_wait`) | **no** - only CUDA/OpenCL autogen |
| **async IRQ wake** | **no** |
| static first-chunk capture | **no** |
| shared FFN upload | **no** |

That is the answer to "how did the reference reach 27.04", and it is actionable rather than historical: every submit in
this tree is a **blocking ioctl** (`submit_seconds`), so host work cannot overlap device execution. The reference's
`decode_host_event_wait` + `async_irq_wake` do exactly that. It is the one named mechanism with a plausible bearing on
our trailing decode rows (tinyllama -1.1%, and the 0.6 ms host residual on qwen3-06b), and it is unimplemented here.

This does not make 27.04 reproducible - the files are still gone - but it names the lever the published engine used, which
is what the history was needed for.

### How the 27.04 cell was actually produced (from the session record)

```
| TinyLLAMA | 1.1B | W8A8 / INT8 projections + FP32 helpers | 128 | 64 | 243.93 / 235.18 | 24.43 / 27.04 |
Prefill proxy: 524.74 / 544.27 tok/s, with 13/20 requests above reference; decode ...
Selected medians lead; qualification/consistency remain open
```

So the cell is a **selected median over 20 requests**, with the record itself stating that qualification and consistency
"remain open". It is not a tight repeated measurement, which is a third independent reason the -1.1% should not be read as a
hard deficit (the other two: the epoch's decode loop is unrecoverable, and the current reference itself reads 25.54).

The optimisation method is a **placement list**, not a kernel trick: static first-chunk capture, packed embedding, native
scalar generation, exact activation scaling, shared FFN upload, decode event waits. We have the packed embedding and none of
the other five (`M478`).
