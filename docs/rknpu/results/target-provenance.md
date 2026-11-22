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

The reproducible form of that recipe is **153.451** (`ref-profile-repro`, 6.5167 tok/s), and it is now
the number this tree is measured against. **It is met:** ours is 151.789 on the same protocol.

## The protocols, kept apart

Every row that is still quoted names its artefact and its protocol. The reference has three live
readings and they are 4.04 ms apart, which is why a comparison never crosses rows.

| artifact | protocol | tok/s | ms/token | nature |
| --- | --- | --: | --: | --- |
| `ref-profile` | 2+5 trials, 7 decode steps, 46-run device profile | 6.5233 | 153.30 | measured |
| **`ref-profile-repro`** | **2+5 trials, 128 prompt, 7 decode steps, context 512** | **6.5167** | **153.451** | measured, **the target** |
| reference gated retime (`ref-7step` 64-token) | 1+3, 128/64 | 6.3555 | 157.344 | measured |

Ours, each against the row it belongs to:

| run | protocol | tok/s | ms/token | vs its reference row |
| --- | --- | --: | --: | --- |
| **`cbuf-fix-7step`** | **2+5, 7 decode steps (1,421 submits), context 512, `bench_replay_c.py --npu`** | **6.5881** | **151.789** (best 151.57) | **-1.662 vs 153.451** |
| `cbuf-fix-64tok` | 3+3, 128/64 | 6.583 | **151.913** (151.913 / 151.761 / 180.264) | -5.431 vs 157.344 |
| `comparable-7step-pinned2` | 2+5, 7 decode steps, pre-CBUF-fix | 6.3599 | 157.24 | +3.789 vs 153.451 |

The 64-token ms/token is `median_decode_ms` 151.913 in the report, not a tok/s division; the 3+3 has
one unflagged outlier trial (180.264, `problems []`) whose cause is not established, and the median hides
it. The pre-fix row is kept only because it is the matched-protocol control that prices the CBUF fix at
5.45 ms; `steady-7step` (8 decode steps, context 152) and the hot-state run are deleted from this
document, since neither was ever like-for-like (mistake.md M143, M144).

Consequences:

1. **153.20 is not a 64-token decode target.** The reference's own 64-token runs are 156.95-157.34.
   Comparing a 64-token run to 153.30 compares the wrong protocols.
2. The reference's protocol-to-protocol spread is **157.344 - 153.451 = 3.893 ms**, so a comparison must
   name its protocol. Ours is faster on both: -1.662 on the 7-step protocol and -5.431 on the 64-token one.
3. The gap this document exists to explain is **closed**: **-1.662**, not a deficit.

## The two protocols now agree, and the earlier decay was a register

Both protocols count **203 submits per step** (`ref-profile`: 1,421 = 203 x 7; ours 7-step: 1,421 =
203 x 7; 64-token: 12,789 = 203 x 63), so per-step times are directly comparable:

| run | steps | tok/s | ms/step |
| --- | --: | --: | --: |
| `ref-profile-repro` 7-step | 7 | 6.5167 | **153.45** |
| `ref-profile` 46-run profile | 46 | 6.5233 | **153.30** |
| ours `cbuf-fix-7step` | 7 | 6.5881 | **151.79** |
| reference gated retime, 64-token | 63 | 6.3555 | **157.34** |
| ours `cbuf-fix-64tok` (best trial, 6.589 tok/s) | 63 | 6.583 | **151.91** |

The reference's 7-step advantage over its own long loop was 4.1 ms before the fix; with `0xb1` on
`2560x4096` our 7-step and 63-step readings differ by **0.12 ms**, so there is no short-loop start-up
effect left to explain on our side. The reference still shows its own 3.9 ms short-loop advantage, and
we are inside it on both readings.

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

## The submit split, post-fix

| per token, 7-step pair | ours | reference | delta | provenance |
| --- | --: | --: | --: | --- |
| device | **135.9** | 137.107 | **-1.21** | `cbuf-fix-7step` `decode_npu_ms_per_token`; `ref-profile-repro` profile sum |
| host residual | 15.89 | 16.34 | -0.46 | 151.789 and 153.451 minus the device column |
| wall | **151.789** | **153.451** | **-1.662** | both `1000 / tok/s` |

The `2560x4096` row is now **1.16 ms faster** than the reference's (340.2 us against 352.3), measured in
`cbuf-340-replicate.log` and gated bitwise (`GATE OK`, `8ea1b032100af4d4`,
`k-split/gate-cbuf-fix.log`). That single row is the whole gap. Full per-shape provenance:
`decomposition-inmodel.md`. The gain is one register field: `CNA_CBUF_CON0` was `0x48` because the `0xb1`
branch tested the part width (`864/864/832`) rather than the Linear's output width, and our port dropped
the reference's narrow-width clause (`n in NARROW_DECODE_WIDTHS` gated by `ONPU_INT8_DECODE_NARROW_CBUF`,
exported in its `run.sh`) that the reference uses to reach `0xb1` on the same parts (mistake.md M163,
M164).

The K-split of the same row is retired: its measured in-model pair is 367.0 us against the single
submit's 340.2, so it is **2.57 ms slower**, and it cannot ship bitwise because the repack arm
`e49f44550e38a365` matches the split arm while the control is `8ea1b032100af4d4` (M162). The reference's
own K-split was rejected for speed and its Qwen4B run has `k_split_layers: 0`. See `k-split-gate.md`.
