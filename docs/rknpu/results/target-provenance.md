# Where 153.20 came from: a 7-step figure, and what is live

The objective's **153.20 ms/token** was traced through the OpenCode session store (rows 50386-50408)
to one derivation:

> "153.3 ms/token" from **6.5233 tok/s** -> 1000/6.5233 = 153.297.

That is **153.30**, not 153.20. The 0.1 ms is not accounted for by the division; it is either a
rounding in the original session or a different capture, and it is not a 64-token figure. The
protocol behind 6.5233 is 2 warm-ups + 5 measured trials, 128-token prompt, **7 decode steps timed**
(`captured_calls.decode decode_submits 1421 = 203 x 7`, `ref-profile/report.json`). The 137.1 device
figure in the same derivation comes from that artefact's **46-run** profile, so the host figure
(153.3 - 137.1 = 16.2) was a subtraction across two protocols.

## The protocols, kept apart

| artifact | protocol | tok/s | ms/token |
| --- | --- | --: | --: |
| `ref-profile` | 2+5 trials, 7 decode steps | 6.5233 | **153.30** |
| `ref-profile` / `phase` 64-token re-run | 128 prompt, 64 gen | 6.3715 | 156.95 |
| gated retime `candidate-retime-...-qwen35-4b` | 1+3, 128/64 | 6.3555 | **157.34** |
| **`ref-profile-repro` (verbatim recipe, today)** | **2+5 trials, 128 prompt, 8 tokens** | **6.5167** | **153.451** |
| ours, 7-step shape (`steady-7step`, 2+5) | 7 intervals | 6.3471 | **157.55** |
| ours, 64-token (`steady-hot-our`, 1+3) | 128/64 | 6.3369 | 157.81 |
| ours, certified 3+3 | 128/64 | 6.3284 | 158.02 |

Consequences:

1. **153.20 is not a 64-token decode target.** The reference's own 64-token runs are 156.95-157.34.
   Comparing our 158.02 to 153.30 compares a 64-token run to a 7-step run.
2. Under the 64-token protocol the two trees are within **0.3-0.5%** (157.34 vs 157.81).
3. Under the 7-step protocol the reference is **6.5167 vs 6.3471**, i.e. **153.451 vs 157.55**,
   a **+4.10 ms** gap, and the verbatim recipe reproduced it today.
4. The reference's own protocol-to-protocol spread is **157.344 - 153.297 = 4.04 ms**, so a
   comparison must name its protocol; the +4.10 gap is quoted only against the 153.451 run.

## The 2.7% short-loop difference is a start-up effect

Both protocols count **203 submits per step** (`ref-profile`: 1,421 = 203 x 7; ours 7-step: 1,624 =
203 x 8; 64-token: 12,789 = 203 x 63), so per-step times are comparable:

| run | steps | tok/s | ms/step |
| --- | --: | --: | --: |
| `ref-profile-repro` 7-step | 7 | 6.5167 | **153.45** |
| ours, 7-step shape | 8 | 6.3471 | **157.55** |
| reference, 64-token | 63 | 6.3555 | **157.34** |
| ours, 64-token | 63 | 6.3369 | **157.81** |

The reference's advantage is 4.1 ms/step at 7 steps but 0.5 ms/step at 63: it decays with length.
That is a start-up or cache effect in the short loop, not a sustained-rate deficit.

## What does not reproduce, and what does

The **retime child** (`--tokens 7` / `--tokens 64`, 1+3, `ref-7step/benchmark.json`) reads
6.0152-5.9992 (166.2-166.7 ms/token) at 69-83 C. That is a different harness, not the
`ref-profile` recipe; its readings do not say the recipe is unreproducible.

The **`ref-profile` recipe does reproduce**, and its own startup record says
`"k_split_layers": 0, "grouped_split_layers": 0`:

| quantity | value |
| --- | --: |
| median tok/s | **6.516734996437895** |
| ms/token | **153.451** |
| measured trials | 6.5056 / 6.5410 / 6.4680 / 6.5401 / 6.5167 |
| decode submits | 1,421 = 203 x 7 |
| TTFT | 1,196 ms |
| clocks | NPU 1 GHz, DDR 2112, CPU performance |

## The +4.10 ms is submit-side, one row

| per token, 7-step pair | reference | ours | delta |
| --- | --: | --: | --: |
| submit | 137.107 | 141.231 | **+4.124** |
| residual (wall - submit) | 16.34 | 16.32 | -0.02 |

The `2560x4096` row is **+4.90 ms** (403.4 vs 352.3 us); the other six rows net **-0.78 ms**. The
certified 3+3 run is a different state — 158.021 with submit 141.688, i.e. **+4.58** — and is not
mixed into the 7-step table. Full provenance: `decomposition-inmodel.md`.

The split of that row is measured **in-model at 367.0 us** (2 submits) against 403.4, worth
**3.49 ms**, projecting **154.06** — still +0.61 above 153.451. It is **not shipped**: its in-model
bitwise gate is INVALID at one layer, and the probe's earlier input-side claim was withdrawn when its
off arm proved to be a different activation. The reference's own K-split is exact but was rejected
for speed, and its Qwen4B run has `k_split_layers: 0`. See `k-split-gate.md`.
