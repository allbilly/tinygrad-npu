# Gemma4-E2B prefill: the outside-submit interval, reconciled by measurement

Two instruments on the same tree, run back to back, counters pinned (NPU 1 GHz, DDR 2112 MHz, cpu6
2256000 `performance`):

| instrument | what it times | wall |
| --- | --- | --: |
| `prefill_split.py` (driver counters) | submit, quantise, dequantise, sync, and the remainder | 496.14 ms |
| `prefill_sites.py` (`SITE_TIMING`, per call) | every call, host plus device, by name | 533.5 ms, 525.4 attributed |

The 21 ms between them is the decode that the certified trials run between prefills; both harnesses
measure a prefill-only window after warm-ups, so the split is what matters, not the absolute.

## The counters close the wall exactly

| component | ms | share |
| --- | --: | --: |
| submit (blocking ioctl) | 238.28 | 48.0 % |
| dequantise | 62.69 | 12.6 % |
| quantise | 21.65 | 4.4 % |
| syncs | 15.99 | 3.2 % |
| residual (everything else) | 157.53 | 31.8 % |
| **wall** | **496.14** | |

## The residual is reconciled by named brackets, and `SITE_TIMING` is not inflated here

| bracket | ms | calls | us/call |
| --- | --: | --: | --: |
| `rockchip_attn_128_512` (CPU attention) | 55.40 | 35 | 1,583 |
| `E_524288_3` (wide FFN activation) | 30.40 | 20 | 1,520 |
| `rockchip_gelu_128_6144` (narrow FFN activation) | 17.41 | 15 | 1,161 |
| `E_32_512_3_4` (norm apply, fused residual) | 16.62 | 175 | 95 |
| `r_128_384_4` (norm reduce) | 9.13 | 175 | 52 |
| `E_8_128_64_4` | 4.66 | 28 | 166 |
| `E_8192_4` | 3.80 | 35 | 109 |
| `rmsnorm_256` | 3.67 | 52 | 71 |
| `E_8_128_128_2` | 3.49 | 28 | 125 |
| `E_1120_64_4_4` | 2.54 | 1 | 2,541 |
| remaining small kernels and the 360.6 ms of fused-call walls | see below | | |

The named CPU brackets sum to **147.1 ms over 564 calls** against a counter residual of **157.5 ms**,
a ratio of 0.93. So the per-call instrument does **not** inflate the CPU class on this tree; the
~10 ms it does not see is the executor's dispatch between brackets, which is the expected shape.

Fused-call walls from the same census: gate/up `128_12288_1536` 174.24 ms over 55 calls against 94.3
of its device time, down `64_1536_4096` 102.41 over 82, `128_1536_2048` 27.66 over 43,
`128_1536_512` 13.75 over 35, and the head 12.37 over 10.

## What the reconciliation says to attack, and what was already measured against it

The largest named bracket is CPU attention at 55.4 ms, and it is **already faster than the
reference's** kernel at the same geometry and causal range (4.275 against 5.048 ms per layer,
identical checksum). Next are the two activations, 30.40 + 17.41 = 47.8 ms, whose fusions are the
measured losses: `FFN_GELU_QUANT` +4.90 ms host, the pack +12.57 ms, and the pack is 1.36x slower than
the graph shape it would replace in isolation. Then the norm pair, 29.4 ms, closed by
`results/abba-blocknorm` (+4.20 ms, 0/3, 350 native calls fired).

What remains unmeasured is only the ~10 ms of dispatch and copies outside every bracket, and the
15.99 ms of syncs, which the reference also pays (20.44 ms per request). Neither is of the size the
76.5 ms gap needs.

Reproduce:

```bash
DEV=CPU .venv/bin/python extra/rockchip/prefill_split.py \
  --ckpt /home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf \
  --prompt 128 --gen 8 --context 512 --json-out docs/rknpu/results/gemma4-prefill-split.json
DEV=CPU .venv/bin/python extra/rockchip/prefill_sites.py \
  /home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf
```

## The two remaining items are now bounded, and one of them has a real deficit

**Dispatch and copies, bounded.** The census attributes 525.4 ms of its own 533.5 ms wall, so
everything outside every bracket (segment transitions, COPY operations, sampling) is **8.1 ms** for
the whole prefill. That is the ceiling for the dispatch and copy work; it cannot absorb 76.5 ms.

**Syncs, and this one is a measured deficit.** Same prepass, both receipts:

| engine | sync ms | submits | ms per submit |
| --- | --: | --: | --: |
| ours (prefill) | 15.99 | 297 | 0.0538 |
| reference (one-output prefill) | **3.91** | 379 | 0.0103 |

The reference does the same cache maintenance for five times less per submit. Its emitter explains
how: `NativeReplay` replaces a sync with a bounded EL0 `clean_from` on the exact written view when the
NPU wrote it, the view is 64 B aligned and at most 16 MB, and no CPU kernel intervened, and it keeps
the ioctl everywhere else (`cleaner` for uploads is separately limited to 1 MB with an exact upload
record). So ~12 ms is theoretically recoverable here, and it is the only measured deficit left below
100 ms anywhere in the decomposition.

Our one attempt at the general form (`SYNC_NATIVE`, both directions, all plans) wedged the device with
four `soft reset, num: 6` before any trial, and the cause was never established (a cache fault should
corrupt data, not wedge a task, so that attempt may have had a second defect). A guarded retry that
changes **only** FROM_DEVICE, keeps every TO_DEVICE ioctl, and applies the reference's size, alignment
and ownership conditions is the only remaining experiment of this size. It is worth ~12 ms: real, and
eight times too small to reach 437.36 on its own.

**The bound, stated plainly.** 8.1 ms of dispatch plus 15.99 ms of syncs is 24.1 ms of the 76.5 ms
gap, and both cannot be removed at once (dispatch is what runs the calls). No combination of what
remains reaches the target.
