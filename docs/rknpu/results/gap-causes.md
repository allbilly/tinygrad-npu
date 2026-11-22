# Why this tree used to be +4.12 ms behind the reference, and why it is now 1.66 ms ahead

The reference's decode is **153.451 ms/token** (6.5167 tok/s), reproduced with its verbatim
`ref-profile` recipe (`results/ref-profile-repro/report.json`; command in `reproduce-153.md`). Ours is
**151.789 ms/token** on the same protocol — 128-token prompt, 7 decode steps (1,421 = 203x7 submits),
context 512, `bench_replay_c.py --npu`, 2 warm-ups + 5 trials, clocks pinned, affinity [4,5,6,7]
(`results/cbuf-fix-7step/report.json`). The gap is **-1.662 ms**: the objective is delivered.

**One register field did it.** `CNA_CBUF_CON0` on the `2560x4096` row read `0x48` (8 data / 4 weight
banks) instead of `0xb1` (1 data / 11 weight banks). The selection branch
`m==1 and k==4096 and (n==512 or n>=1024)` tests `n`, which in `_int8_matmul_body` is the **part width**,
and 2560 splits into `864/864/832`, so neither clause fired.

The reference splits identically (`864/864/832`) and reaches `0xb1` through a **third clause our port
dropped**: `n in NARROW_DECODE_WIDTHS and getenv('ONPU_INT8_DECODE_NARROW_CBUF', 0)`, with 832 and 864 in
that set and `ONPU_INT8_DECODE_NARROW_CBUF=1` exported in its `run.sh` (mistake.md M164). The override is
`m==1` only, so prefill is the formula in both trees: `0x48` at `m=64`, and `m=128` is rejected outright at
`k=4096` (`m<=64` when `k>2048`), so no `0x1b` prefill value exists for this depth. Measured in
one process, alternating arms (`cbuf-340-replicate.log`):
`0x48` = 397.8 / 398.6 us, `0xb1` = 340.2 / 340.1 us, bitwise identical, and in-model `GATE OK` with
hash `8ea1b032100af4d4` (`k-split/gate-cbuf-fix.log`; mistake.md M163).

## The class-level decomposition

One number per class, each with the protocol that produced it. Ours is a 2+5 7-step run; the reference's
device row is its 46-run profile summed per token.

| class | ours | reference | delta | provenance: ours | provenance: reference |
| --- | --: | --: | --: | --- | --- |
| device (submit) | 135.9 | 137.107 | **-1.21** | `cbuf-fix-7step` `decode_npu_ms_per_token` | `ref-profile-repro` profile sum, `ms/46` |
| host residual | 15.89 | 16.34 | -0.45 | 151.789 - 135.9 | 153.451 - 137.107 |
| **wall** | **151.789** | **153.451** | **-1.662** | `cbuf-fix-7step` 1000/tok/s | `ref-profile-repro` 1000/tok/s |

Both residuals are differences, so the host row is attributed rather than decomposed. The pre-fix pair
on the identical protocol was 157.24 (device 141.5, host 15.74, `comparable-7step-pinned2`): the fix
moved 5.45 ms of wall, of which 5.6 ms is device.

## The submitted GEMMs, per shape

`us/call` is per call; `ms` is `calls/token x us/call`. Ours from the **post-fix in-model census** (`steady-census-cbuf-fix.log`, `submit us` per shape, one
token, 14 warm steps); reference from `ref-profile-repro/report.json`,
`native_execution.decode.profile`, per-token means of `ms / 46`.

| shape (n x k) | calls | ours us | ref us | ours ms | ref ms | delta ms |
| --- | --: | --: | --: | --: | --: | --: |
| `18432x2560` | 32 | 1506.8 | 1521.0 | 48.218 | 48.672 | -0.454 |
| `2560x4096` | 96 | 346.9 | 352.3 | 33.302 | 33.821 | -0.518 |
| `12352x2560` | 24 | 1018.9 | 1023.0 | 24.454 | 24.552 | -0.098 |
| `24576x2560` vs `24384x2560` | 10 | 2008.2 | 1967.8 | 20.082 | 19.678 | +0.404 |
| `10240x2560` | 8 | 834.9 | 849.2 | 6.679 | 6.794 | -0.114 |
| `2560x1024` | 32 | 102.1 | 100.2 | 3.267 | 3.206 | +0.061 |
| `2560x2560` vs `4480x2560` | 1 | 221.7 | 377.8 | 0.222 | 0.378 | -0.156 |
| **total** | **203** | | | **136.224** | **137.101** | **-0.877** |

The row that carried the whole deficit is now **0.52 ms faster** than the reference's; the only rows
still behind are the LM head compare (+0.40) and the smallest shape (+0.06), 0.47 ms together. The
row total is 136.224 against 137.101 (**-0.88**), while the timed run's device counter reads 135.9
against 137.107 (**-1.21**); the 0.33 ms between the two totals is **unreconciled** — a per-call trace sum against the harness
counter, not two readings of one quantity — and both are named with their source.
Full provenance and caveats: `decomposition-inmodel.md`.

## What landed

- **The CBUF bank count on `2560x4096`** (above): 403.4 -> 340.2 us in-model, bitwise identical,
  5.45 ms of wall on the matched protocol, and it makes the device faster than the reference's
  (135.9 vs 137.1).
- **Gate/up at `18432`** and **qkv+gate+alpha/beta at `12352`**: one submit per group instead of
  two and three. Both bitwise-gated, and the submit count fell **259 -> 203**, exactly the
  reference's 203/token.
- Valid same-session control: `steady-nofuse4` **160.505** (`problems []`, cooled 51.8 C start)
  against fused **158.021**, i.e. **-2.484 ms (1.0157x)**. Both are pre-CBUF-fix and quoted only as
  that control.

## The K-split is retired

The row's own two-submit split was the leading candidate while the row ran at 403.4 us. It is now
strictly worse and cannot ship:

| quantity | value | nature |
| --- | --: | --- |
| single submit, in-model, post-fix | 346.9 us/call, 33.302 ms | measured (`steady-census-cbuf-fix.log`) |
| split pair, all 96 tiles, in-model | 367.0 us/call, 35.232 ms | measured (`k-split/census-split-all.log`) |
| delta | **+26.8 us/call, +2.57 ms** | measured, split against single |

Bitwise it does not clear either: the repack-only arm and the split arm are the same logits
(`e49f44550e38a365`) while the control is `8ea1b032100af4d4`, which means the change is in buffer
adjacency, not arithmetic (mistake.md M162). The cause is not located and is no longer worth locating:
the gap it targeted is closed, and the shipped single submit is faster than the reference's single
submit. Gate control, bisect and probe: `k-split-gate.md`.

## Rejected levers, one line each

| lever | verdict |
| --- | --- |
| one task instead of three on `2560x4096` | **refuted**: 950.5 us as one task (11.0 GB/s) vs 405.7 us as three (25.8 GB/s); the three-task geometry at `0x48` was itself the defect above |
| K-split of `2560x4096` into 2x2048 | **retired**: 367.0 us in-model against the shipped 340.2, and not bitwise-clean |
| qkv+gate at `n=12288` for prefill | -0.71 ms decode but **+15-22% prefill** |
| gate/up at 128 rows (`n=19456`) | **+14.7% prefill** |
| `PAYLOAD_REUSE` sharing | **no-op**: `_row_key` returns `None` unconditionally, so the flag never executed (M138) |
| `WORD_LOAD` as the cause of zero logits | both arms zero; the cause was the fp16 ABI (M99) |
| `weight[idx]` as a capture-safe gather | same O(vocab) mask in-model, 1.66 vs 1.59 ms |
| `custom_kernel` / `prog.call` for the embedding gather | 640-782 / 489 ms per token: the graph root defeats capture (M96, M97) |
| four-way split of elementwise kernels | ratio 1.0031 over 12 pairs; 8-97 us gathers do not scale |
| norm+quantise fusion | 0.66 ms modelled, below the 1.5-4.6% instrument floor |
| swiglu->quantise fusion | 0.83 ms modelled; `gated_activation` is already one fused kernel |

## References

- `decomposition-inmodel.md` — the authoritative submit table, class split and per-shape provenance.
- `single-submit-4096.md` — the CBUF measurement, the A/B and the negative results that bound it.
- `k-split-gate.md` — the gate control, the bisect, the probe, and why the split is retired.
- `target-provenance.md` — 153.20 vs 153.451 vs 157.344, with each protocol.
- `reproduce-153.md` — the verbatim reference command and expected output.
