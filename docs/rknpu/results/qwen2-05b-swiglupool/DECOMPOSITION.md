# qwen2-05b: reproduction, per-kernel decomposition, and two verified host wins

One table. `ours` is the qwen2-05b decode step from this tree; `reference` is the oNPU cell reproduced
through its own API. A cell with no reference number says so rather than being filled by derivation in
a row that would later be quoted as measured.

## Reproduction (the gate for any comparison)

`results/ref-qwen2/api-repro/report.json` — oNPU HTTP API on backend `~/tinygrad`, 3 warm-ups /
10 measured, 128-token prompt, 64 decode tokens.

| quantity | published | reproduced | verdict |
| --- | --: | --: | --- |
| decode | 48.78 tok/s | 48.863 tok/s | within spread |
| `npu_submissions` | 8152 | 8152 | exact |
| step | 20.50 ms | 20.466 ms | exact |
| TTFT | (table cell 141.6 ms) | 103.30 ms | the cell is beaten by its own reference |

The submit count decomposes exactly: `max_tokens=1` -> 151, `max_tokens=2` -> 278, so **24 submits for
the whole 128-token prefill** and **127 per decode token**; `24 + 64*127 = 8152`.

Our side is certified by `bench_replay_c.py`, argv recorded in `results/qwen2-05b-f16pv-mrows/report.json`.
Run on this tree at the start of this work it gives **47.95 tok/s** (`[47.8931, 47.9466, 47.9919]`), so
the 48.15 cell reproduces and that is the harness and argv to A/B with.

## The table

`ours` is the current certified step. The host sub-rows are the pre-optimisation census values (which
sum to 2.781, matching that run's 20.771 − 17.990 exactly); the two rows that changed carry their
**measured bench delta**, not a re-derived site number.

| class | ours | reference | delta | provenance |
| --- | --: | --: | --: | --- |
| **device** — 97 NPU submits/token | 18.100 | ~18.60 | −0.50 | ours: bench `npu X ms/token`. ref: **derived** (127 x 20.5 us + 500 MB / 31.3 GB/s), not measured |
| host — attention `rockchip_attn_1_512` | 0.784, **−0.088** | not separable | — | census site, 24 calls, 32.7 us/call; delta from `48.6321 -> 48.8419 tok/s` |
| host — swiglu `rockchip_swiglu_1_4864` | 0.555, **−0.294** | not separable | — | census site, 24 calls, 23.1 us/call; delta from `47.9466 -> 48.6321 tok/s` |
| host — fused-call: quant 0.18 + dequant 0.28 + syncs 0.19 | 0.812 | not separable | — | site wall minus `submit_ms`, 97 calls |
| host — elementwise `E_224_4`(74) `r_224_4`(49) `E_14_32_2` `E_2_32_2_2` `E` | 0.437 | not separable | — | replay site counters |
| host — argmax `rockchip_logits_argmax_7_151936` | 0.193 | not separable | — | replay site counters, 1 call |
| **host total** | **2.374** | **~1.55** | **+0.82** | ours: step − device = 20.474 − 18.100. ref: 20.466 − 18.60, **derived** |
| **step** | **20.474** | **20.466** | **+0.008** | ours: 48.8419 tok/s certified. ref: 48.863 tok/s reproduced |

Row sum check (pre-optimisation): 0.784 + 0.555 + 0.812 + 0.437 + 0.193 = 2.781 = 20.771 − 17.990.
Current host 2.374 = 2.781 − 0.294 − 0.088 − (0.025, run-to-run) = 20.474 − 18.100.

The reference column carries one measured number (the step) and two derived ones (device, host). The
derivation assumes the 20.5 us/submit and 31.3 GB/s constants hold for the reference's shapes. If they
do not, the reference's host is not 1.55 - so **the deficit is established at 0.008 ms/step and its
attribution to host is a hypothesis**. Our 2.374 ms of host is measured either way.

## The two wins

**1. swiglu (`47.9466 -> 48.6321 tok/s`, −0.294 ms/step).** `swiglu_native.py` contained a pooled arm
that splits the float4 lane loop for a single row — the decode case — but `_build` gated the pool on
`rows >= THREADS`, false at decode, so the arm was unreachable and all 2*4864 lanes ran serial. The
gate contradicted the arm's own comment ("the measured cost of that is 26 us per decode call").
Forcing it on segfaulted at once: it passed `j * 4, (j + 1) * 4` where `sw_row_range` indexes
`gate[j]` as float4, so later groups ran 4x past the buffer. An unreachable arm is untested code.

**2. attention `nh == 3` hoist (`48.6321 -> 48.8419 tok/s`, −0.088 ms/step).** qwen2 has 14 query
heads over 2 KV heads, and the 4-way pool split gives each call 3 or 4 heads. `nh == 4` and `nh == 2`
convert the shared K row once per key; `nh == 3` fell to the generic branch and re-widened it once per
query head. Added the hoisted case, bitwise by construction (each head keeps its own ascending-d F4 sum).

| check | result |
| --- | --- |
| pooled vs serial swiglu, `half=4864`, same source | `bitwise_identical=True`, max abs diff 0, 4864/4864 lanes |
| `nh == 3` hoist vs generic, `(h=6, kvh=2, D=64)`, tok 1 | `bitwise True`, 0 differing lanes (`bench_attn_hoist_nh.case`) |
| swiglu in-model site cost, 24 calls | 23.1 -> **6.9 us/call** |
| certified 3+3, `bench_replay_c.py`, same argv and band | 47.9466 -> 48.6321 -> **48.8419 tok/s**, device 18.1 ms in all three |

Final trials: `[48.8419, 48.8735, 48.7867]`, spread 0.18%. Published 48.78, reproduced reference
48.863. So this row is **on par, not ahead**: +0.13% over the published cell and −0.04% against the
reproduced reference, both inside the row's own spread.

A repeat of the same tree (`results/qwen2-05b-noflag-check`, same argv, 69.3 C) reads
`[48.9358, 48.9541, 48.7448]`, median 48.94, ttft 130.1 — so the cell sits at **48.84–48.94**,
+0.3% over the published cell and +0.15% over the reproduced reference. The 48.84 run stays the
certified cell because it is the first one and the lower one; quoting 48.94 alone would be cherry-picking.

## No flag is required

Both fixes are unconditional in the committed tree (`49e3d35bf`):

- `swiglu_native.py` has **no env or flag reads**; `_build` takes `_pool_addr()` unconditionally and
  falls back to serial only if the dispatch call itself returns non-zero.
- the `nh == 3` arm in `attn.c` is plain C, not behind `#if`, and is exercised by the 4-way group split.
- `DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0` is the bench protocol used for every row, not
  something these changes need.

The shipped `attn.c` is bitwise equal to the previous commit at qwen2's real geometry
`(h=14, kvh=2, D=64, tok=1)`: `bitwise True`, 0 differing lanes, max diff 0.0 — a direct check of the
file, not of a generated transform.

## What is left

0.008 ms of step. The largest remaining host item is the fused-call trio (0.812 ms: quantise 0.18,
dequantise 0.28, syncs 0.19) across 97 calls, then the elementwise kernels (0.437) and attention
(0.696). All are inside the row's spread now; a further claim on this row needs a change that moves
the step by more than ~0.04 ms to be visible at all.

## Traps this file exists to prevent

- **A/B with the harness that produced the cell.** `bench_llm.py` is the non-replay path: host ~33 ms
  per token against 2.7 on `bench_replay_c.py`, so it swamped a 0.4 ms effect and produced a false
  refutation of a change that is in fact worth 1.4% (`M450`).
- **The census's `wall 53.06 ms, attributed 20.77` and the probe's `wall 25.55 ms, outside 5.667` are
  harness walls, not steps.** Only the attributed site sums compare across probes; only the bench's
  `decode tok/s` is the row's number.
- **A standalone `custom_kernel` harness reported 1336 us/call for a 23 us kernel** — that is per-call
  Python, not the kernel (`M451`).
- **The isolated attention harness read the hoist as `1.00x` at 0.03 ms resolution** while the in-model
  bench measured +0.43%; the isolated number could not resolve the effect (`M452`).
