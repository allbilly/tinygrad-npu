# qwen2-05b: reproduction, per-kernel decomposition, and the first verified host win

One table. `ours` is the qwen2-05b decode step from this tree; `reference` is the oNPU cell reproduced
through its own API. A cell that has no reference number says so rather than being filled by
derivation in a row that would later be quoted as measured.

## Reproduction (the gate for any comparison)

`results/ref-qwen2/api-repro/report.json` — oNPU HTTP API on backend `~/tinygrad`, 3 warm-ups /
10 measured, 128-token prompt, 64 decode tokens.

| quantity | published | reproduced | verdict |
| --- | --: | --: | --- |
| decode | 48.78 tok/s | 48.863 tok/s | within spread |
| `npu_submissions` | 8152 | 8152 | exact |
| step | 20.50 ms | 20.146 ms | exact |
| TTFT | (table cell 141.6 ms) | 103.30 ms | the cell is beaten by its own reference |

The submit count decomposes exactly: `max_tokens=1` -> 151, `max_tokens=2` -> 278, so **24 submits for
the whole 128-token prefill** and **127 per decode token**; `24 + 64*127 = 8152`.

The certified command for our side is `bench_replay_c.py` (not `bench_llm.py`), argv recorded in
`results/qwen2-05b-f16pv-mrows/report.json`. Run today on this tree it gives **47.95 tok/s**
(`[47.8931, 47.9466, 47.9919]`), so the 48.15 cell reproduces and the harness is the right one.

## The table

| class | ours | reference | delta | provenance |
| --- | --: | --: | --: | --- |
| **device** — 97 NPU submits/token | 18.100 | ~18.60 | −0.50 | ours: bench `npu X ms/token`. ref: **derived** (127 x 20.5 us + 500 MB / 31.3 GB/s), not measured |
| host — attention `rockchip_attn_1_512` | 0.784 | not separable | — | replay site counters, 24 calls, 32.7 us/call |
| host — swiglu `rockchip_swiglu_1_4864` | 0.165 (was 0.555) | not separable | −0.390 | same instrument, 24 calls, 23.1 -> 6.9 us/call |
| host — fused-call: quant 0.18 + dequant 0.28 + syncs 0.19 | 0.812 | not separable | — | site wall minus `submit_ms`, 97 calls |
| host — elementwise `E_224_4`(74) `r_224_4`(49) `E_14_32_2` `E_2_32_2_2` `E` | 0.437 | not separable | — | replay site counters |
| host — argmax `rockchip_logits_argmax_7_151936` | 0.193 | not separable | — | replay site counters, 1 call |
| **host total** | **2.46** | **~1.55** | **+0.91** | ours: step − device, cross-checked against the site sum 2.781 before the swiglu fix. ref: 20.146 − 18.60, **derived** |
| **step** | **20.563** | **20.146** | **+0.417** | ours: 48.632 tok/s certified. ref: 48.863 tok/s reproduced |

Row sum check (pre-fix census): 0.784 + 0.555 + 0.812 + 0.437 + 0.193 = 2.781 = 20.771 − 17.990.
Post-fix host 2.46 = 20.563 − 18.100, i.e. 0.294 ms of measured step gain against 0.390 ms of site
delta - the site counter over-predicts, so the step is the number banked.

The reference column carries one measured number (the step) and two derived ones (device, host). The
derivation assumes the 20.5 us/submit and 31.3 GB/s constants hold for the reference's shapes. If they
do not, the reference's host is not 1.55, so **the deficit is established at 0.417 ms/step and its
attribution to host is a hypothesis**. Our 2.46 ms of host is measured either way.

## The win, and the two defects it exposed

`swiglu_native.py` contained a pooled arm that splits the float4 lane loop for a single row - the
decode case - but `_build` gated the pool on `rows >= THREADS`, false at decode, so the arm was
unreachable and all 2*4864 lanes ran serial. The gate contradicted the arm's own comment ("the
measured cost of that is 26 us per decode call"). Forcing the arm on segfaulted at once: it passed
`j * 4, (j + 1) * 4` where `sw_row_range` indexes `gate[j]` as float4, so later groups ran 4x past the
buffer. An unreachable arm is untested code; both are fixed.

| check | result |
| --- | --- |
| pooled vs serial output, `half=4864`, same source | `bitwise_identical=True`, `max abs diff = 0`, 4864/4864 lanes |
| in-model site cost, 24 calls, same instrument that read 23.1 us | **6.9 us/call** |
| certified 3+3, `bench_replay_c.py`, same argv and band | **47.9466 -> 48.6321 tok/s**, ranges disjoint (`[47.8931,47.9919]` vs `[48.6023,48.6796]`) |
| device time across the pair | 18.1 ms both - the gain is host, as predicted |

Remaining: **0.417 ms/step**, of which the largest single item is attention at 0.784 ms. Its decode
path takes the generic `nh == 3` branch in `attn.c`, which re-widens the same K row once per query head
while the `nh == 2` and `nh == 4` branches convert once and share it (both already measured bitwise).
That is the next candidate, and it is worth ~0.1-0.15 ms by the same reasoning that just paid 0.294.

## Traps this file exists to prevent

- **A/B with the harness that produced the cell.** `bench_llm.py` is the non-replay path: host ~33 ms
  per token against 2.7 on `bench_replay_c.py`, so it swamped a 0.4 ms effect and produced a false
  refutation of a change that is in fact worth 1.4% (`M450`).
- The census's `wall 53.06 ms, attributed 20.77` and the probe's `wall 25.55 ms, outside 5.667` are
  harness walls, not steps. Only the attributed site sums compare across probes, and only the bench's
  `decode tok/s` is the row's number.
- A standalone `custom_kernel` harness reported 1336 us/call for a 23 us kernel: that is per-call
  Python, not the kernel (`M451`).
