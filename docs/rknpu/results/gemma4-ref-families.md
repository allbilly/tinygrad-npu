# Gemma4-E2B prefill: per-family comparison, both engines on the same timer

Every number here is measured. Ours comes from `results/gemma4-prefill-sites/run-sdk.log` (fused-call
wall, which is host plus device per call, 982 calls, 493.5 ms attributed). The reference's comes from
`results/gemma4-ref-timing/samples-prefill+1.json`, the six-field `LD_PRELOAD` samples of its own
one-output request joined to the saved label order: `busy` is the driver's `hw_elapse_time`, `ioctl`
is the blocking submit, and `gap` is the interval from that submit's return to the next entry.

The four-field receipts used until now could not be compared with our `submit_seconds`, because the
reference recorded only driver-busy time and our counter is blocking ioctl wall. Both engines now
report the same quantity: `ioctl − busy` is 3.32 ms over the whole reference prefill, so the two
counters agree to 1.4 % on this body.

## The reference's prefill, per family

| family (m, n, k) | submits | busy ms | ioctl ms | gap ms | ioctl/call | total/call |
| --- | --: | --: | --: | --: | --: | --: |
| 64, 1536, 4096 (down) | 164 | 82.26 | 83.76 | 18.42 | 0.511 | 0.623 |
| 128, 12288, 1536 (gate/up, SDK) | 55 | 94.27 | 94.59 | 57.73 | 1.720 | 2.770 |
| 128, 1536, 2048 | 43 | 19.61 | 19.89 | 18.35 | 0.463 | 0.889 |
| 128, 256, 1536 (PLE) | 35 | 3.81 | 4.07 | 5.38 | 0.116 | 0.270 |
| 128, 1536, 512 | 35 | 10.04 | 10.74 | 10.88 | 0.307 | 0.618 |
| 128, 2048, 1536 | 16 | 4.92 | 5.01 | 27.52 | 0.313 | 2.033 |
| 128, 2560, 1536 | 12 | 4.34 | 4.42 | 22.07 | 0.369 | 2.208 |
| 1, 24576, 1536 (head) | 10 | 12.08 | 12.12 | 0.00 | 1.212 | 1.212 |
| 128, 4096, 1536 | 4 | 2.14 | 2.17 | 13.55 | 0.542 | 3.930 |
| 128, 5120, 1536 | 3 | 1.95 | 1.96 | 11.04 | 0.655 | 4.333 |
| **whole prefill** | **379** | **237.29** | **240.61** | **189.14** | | |

`TTFT` for that request was 434.55 ms, so 4.80 ms sits outside the first-to-last submit span.
Its 64-output trials measured 434.09 / 436.10 / 440.86, median 436.10, against the historical
target 437.36.

## What the same families cost us

| family | ours (wall, host+device) | reference (ioctl + gap) | delta |
| --- | --: | --: | --: |
| gate/up 128, 12288, 1536 (55 calls both) | 134.42 | 152.32 | **−17.9** |
| down 64, 1536, 4096 (our 82 calls against its 164) | 103.14 | 102.18 | +1.0 |
| PLE 128, 256, 1536 (35 calls both) | 6.96 | 9.45 | −2.5 |
| attention (CPU, 35 calls) | 56.98 | inside its gaps | not separable |
| elementwise `E_524288_3` (20 calls) | 30.40 | inside its gaps | not separable |
| norms `E_32_512_3_4` + `r_128_384_4` (175 calls each) | 23.26 | inside its gaps | not separable |

On the two GEMM families where the call count matches, we are **ahead by 17.9 ms** and level. The
loss is not in a projection: it is spread over the interval between submissions, which for us
measures 275.47 ms and for the reference 189.14 to 195.75 ms.

## Why that interval is dearer for us

Our own counters split the 277 ms outside our submits (`prefill_split.py`, shipped tree):

| component | ms |
| --- | --: |
| dequantise | 63.63 |
| quantise | 21.64 |
| syncs | 20.56 |
| CPU kernels, dispatch and everything else | 171.59 |

Remove the first three and the remainder is 171.6 ms, which is below the reference's whole interval.
Our CPU kernels are therefore not the problem; the fp32 round trip between a projection and the next
quantise is. The reference writes int8 codes from its pack pass
(`rockchip_int8_gelu_pack`, 35 of its 379 submits) and never materialises the fp32 activation.

That is why each pack attempt has been measured rather than assumed: the pack replaces
dequantise + activation + quantise with one pass over the int32 planes, and its cost is a 4x read
amplification from the SDK plane layout, 16 B read per 2 KB step consuming a 64 B line
(`results/gemma4-dequantise-and-pack.md`). Those attempts lost by 12.4 to 12.6 ms; the wide GELU
variant lost 4.9 ms. Closing 76.5 ms needs that layout problem solved, not another kernel tweak.

## Reproduce

```bash
cc -O2 -shared -fPIC extra/rockchip/ref_gemma_probe/ioctl_probe.c \
   -o extra/rockchip/ref_gemma_probe/ioctl_probe.so -ldl
.venv/bin/python docs/rknpu/results/ref-gemma4-body/repro_body.py \
   --out-dir docs/rknpu/results/gemma4-ref-timing
.venv/bin/python docs/rknpu/results/ref-gemma4-c/compare.py
```

`compare.py` prints the same-timer totals and, when a run supplies kernel C, the per-kernel shape
diff (vector width, divides, transcendentals, loop count) for the names both engines share. The C
dump is not required for the table above: two attempts to capture the reference's `NativeReplay`
source produced nothing because the worker does not run the app's `sitecustomize` (M562).

## Attention, kernel against kernel

Both attention kernels are emitted, never run, by
`results/ref-gemma4-attn/emit_and_compare.py`. The reference's is
`rockchip_cpu_attention` from `~/tinygrad`'s `rockchip_cpu._attention_rows` at 8 queries per block,
`channel_tile=2`; ours is `rockchip_attn_128_512` from `extra/rockchip/attn.c`.

| property | reference | ours |
| --- | --: | --: |
| emitted bytes | 4,788 | 41,863 (all arms) |
| queries per block | 8 | 8 |
| float4 operations | 76 | 150 |
| half-vector operations | 6 | 58 |
| scalar `expf` softmax | 1 | 0 |
| vector `exp2` polynomial | 0 | 13 |

The two kernels are the same shape: eight queries share each K load, and both accumulate PV in
vector lanes. Ours carries more arithmetic per source line because it holds every arm behind `#if`,
and its softmax is a vectorised `exp2` polynomial where the reference calls scalar `expf`. Every
mechanism the reference uses here, we have either shipped or measured: the per-row causal guard split
(`PVSPLIT`, +6.96 ms), the shared K load across queries, and the vector softmax already on.

`bench_both.py` compiles both kernels for that geometry, runs them on one core over the same
causal range (row *i* sees keys `0..i`), and times 30 reps each:

| kernel | mean ms | best ms | checksum |
| --- | --: | --: | --: |
| ours `rockchip_attn_128_512` | **4.281** | 4.268 | −2809.470 |
| reference `rockchip_cpu_attention` | 5.026 | 5.019 | −2809.470 |

The identical checksum proves both compute the same function over the same range; ours is **1.17x
faster**. The numbers reconcile with the in-model census: 4.28 ms serial over four groups divided by
the pool's measured 2.6x is 1.65 ms per call, against the 1.63 ms the site log reports, and the
reference's 5.03 ms serial is its 2.1-2.3 ms per call inside the 74.5 to 82.3 ms of gaps.

So the reference's CPU attention is slower than ours and it still wins the body, because it does not
pay the fp32 round trip per projection. Any further work on our attention is work on the wrong half
of the gap.
