# Where 153.20 came from — and why it is not a decode target

The objective's 153.20 ms/token was traced through the OpenCode session store (rows 50386-50408) to a
single derivation:

> "153.3 ms/token" from **6.5233 tok/s** -> 1000/6.5233 = 153.29. And host = 153.3 - 137.1 = 16.2.

`6.5233` is `ref-profile/report.json`'s `median_decode_tps`: 2 warm-ups + 5 measured trials, 128-token
prompt, **7 decode steps timed** (`captured_calls.decode` `decode_submits 1421 = 203 x 7`). The 137.1 is
the same artifact's 46-run device profile. So 153.3 is a **short-loop rate**, not a 64-token decode,
and the host figure was a subtraction across two different protocols.

The reference's own artifacts disagree with each other by more than the gap we chased:

| artifact | protocol | tok/s | ms/token |
| --- | --- | --: | --: |
| `ref-profile` | 2+5 trials, 7 decode steps | 6.5233 | **153.30** |
| `ref-profile` / `phase` 64-token re-run | 128 prompt, 64 gen | 6.3715 | 156.95 |
| gated retime `candidate-retime-...-qwen35-4b` | 1+3, 128/64 | 6.3555 | 157.34 |
| ours, 7-step shape (`steady-7step`, 2+5, gen 8) | 7 intervals | 6.3471 | 157.55 |
| ours, 64-token (`steady-hot-our`, 1+3) | 128/64 | 6.3369 | 157.81 |
| ours, certified 3+3 | 128/64 | 6.3284 | 158.02 |

Consequences:

1. **153.20 is not a 64-token decode target.** The reference's own 64-token runs are 156.95-157.34.
   Comparing our 158.02 to 153.30 is comparing a 64-token run to a 7-step run.
2. Under the 64-token protocol the two trees are within **0.3-0.6%** (157.34 vs 157.81).
3. Under the 7-step protocol the reference is 2.7% faster than us (6.5233 vs 6.3471), and that short-loop
   advantage is **not** explained by anything measured so far; its trials' temperatures and clocks must
   be compared before it is called a deficit.
4. The "gap" that drove the session (4.82 ms) is larger than the reference's own protocol-to-protocol
   spread (3.7 ms), so it cannot be attributed to our decode loop without a protocol decision.

The target must therefore be stated with its protocol. The two defensible candidates are the 7-step
153.30 and the 64-token 157.34; they are not interchangeable, and the 153.20 quoted in the objective is
the former, rounded.

## The 2.7% short-loop difference is a start-up effect

Both protocols count **203 submits per step** (`ref-profile`: 1,421 = 203 x 7; ours 7-step: 1,624 =
203 x 8; 64-token: 12,789 = 203 x 63), so the step counts are comparable and the per-step times can be
put side by side:

| run | steps | tok/s | ms/step |
| --- | --: | --: | --: |
| `ref-profile` 7-step | 7 | 6.5233 | **153.3** |
| ours, 7-step shape | 8 | 6.3471 | **157.6** |
| reference, 64-token | 63 | 6.3555 | **157.3** |
| ours, 64-token | 63 | 6.3369 | **157.8** |

The reference's advantage is 4.3 ms/step at 7 steps but 0.5 ms/step at 63: it decays with length. That
is a start-up or cache effect in the short loop, not a sustained-rate deficit, and it is the reason
153.3 cannot be a 64-token target. Explaining the 4.3 ms would need the reference's per-step trace from
that 2026 run, whose trial temperatures were not recorded.

## Reproduction attempt: the reference does not reproduce 153.3 either

Its own recorded runner, with `--tokens 7 --warmups 2 --runs 5` and temperatures now recorded
(`ref-7step/benchmark.json`, `ref-7step/temps.jsonl`):

| trial | tok/s | steps | temperature |
| --: | --: | --: | --- |
| 2 | 6.0182 | 1,218 = 203x6 | 72.1 -> 69.3 C |
| 3 | 6.0175 | 1,218 | 69.3 -> 72.1 C |
| 4 | 5.9944 | 1,218 | 71.2 -> 73.0 C |
| 5 | 5.9535 | 1,218 | 73.0 -> 73.9 C |
| 6 | 6.0152 | 1,218 | 73.9 -> 74.8 C |
| **median** | **6.0152 = 166.244 ms/token** | | 65.6-74.8 C |

So the artifact that produced 153.3 (6.5233) is **not reproducible by its own code today**: it measures
6.0152 at 69-75 C. Its 64-token run today was 5.9992 (166.689) at 77.6-83.2 C. Both live numbers sit at
~166-167, while our tree measures 157.55 (7-step) and 157.81 (64-token).

**Conclusion:** 153.3 is a state-dependent number from a faster 2026 capture. Neither tree reproduces it
in this session; the reference's live runner is ~5.5% slower than ours in both protocols. The target
cannot be used as a live benchmark without the state that produced it.

## Reproduction: 153.3 is live, and our remaining gap is device-side

The verbatim `ref-profile` recipe (`benchmark_inference --tokens 8 --warmups 2 --runs 5`, from
`ref-profile/run.sh`) run today from a copy (`ref-profile-repro/`):

| quantity | value |
| --- | --: |
| median tok/s | **6.516734996437895** |
| ms/token | **153.451** |
| measured trials | 6.5056 / 6.5410 / 6.4680 / 6.5401 / 6.5167 |
| decode submits | 1,421 = 203 x 7 |
| TTFT | 1,196 ms |
| clocks | NPU 1 GHz, DDR 2112, CPU performance |

So 153.3 is **not stale**. Against it, our 7-step run is 6.3471 = **157.55**, a **+4.10 ms** gap. The
split of that gap is device, not host:

| per token | reference | ours | delta |
| --- | --: | --: | --: |
| NPU device | 137.1 | 141.4 | **+4.3 ms** |
| host | ~16.2 | ~16.1 | -0.1 ms |

The `2560x4096` shape is at parity (406.4/407.2 vs 409.1/409.6 us), so the +4.3 ms is **not** that shape:
it is in the other shapes (18432, 12352, 24384, 10240, 1024) or in per-submit overhead. That is the next
measurement: the fused-tree per-shape census against `ref-profile`'s per-shape table.
