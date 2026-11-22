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
| ours, `steady-7step` (2+5) — **not comparable, see below** | 8 decode steps, context 152, `argv`/`context` unrecorded | 6.3471 | 157.55 |
| ours, `comparable-7step-pinned2` (2+5, pinned, 63.8-68.4 C) | 7 decode steps (1,421 submits), context 512, `bench_replay_c.py --npu` | **6.3599** | **157.24** (best 156.89) |
| ours, `comparable-7step-512` (hot state, 68-73 C) | same protocol | 6.1902 | 161.546 (hot-state outlier) |
| ours, 64-token (`steady-hot-our`, 1+3) | 128/64 | 6.3369 | 157.81 |
| ours, certified 3+3 | 128/64 | 6.3284 | 158.02 |

Consequences:

1. **153.20 is not a 64-token decode target.** The reference's own 64-token runs are 156.95-157.34.
   Comparing our 158.02 to 153.30 compares a 64-token run to a 7-step run.
2. Under the 64-token protocol the two trees are within **0.3-0.5%** (157.34 vs 157.81).
3. **The +4.10 ms gap is withdrawn.** It compared the reference's 2+5 run at 7 decode steps and
   context 512 with `steady-7step`, which ran **8** decode steps (1,624 submits = 203x8, against the
   reference's 1,421 = 203x7) at context **152** (the code default `prompt+gen+16`; the report recorded
   no `context` or `argv`). Those are different amounts of work, so no gap may be quoted from them.
   The matched protocol is 128 prompt, **7** decode steps, context 512, 2 warm-ups + 5 trials through
   `bench_replay_c.py --npu`; it measures **161.546** median (158.308 best trial, device 142.3-148.0,
   host 16.0), so the matched gap against 153.451 is **+8.10 ms** at the median and **+4.86** at the
   best trial. The 5-trial median at 7 steps is dominated by 3-5 ms host/NPU jitter (per-trial
   158.3-164.0), which is a property of this short window, not of the model.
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
