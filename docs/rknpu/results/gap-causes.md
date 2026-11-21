# Why this tree is +4.12 ms behind the reference, and why 153 is not delivered

The reference's decode is **153.451 ms/token** (6.5167 tok/s), reproduced with its verbatim
`ref-profile` recipe (`results/ref-profile-repro/report.json`; command in `reproduce-153.md`). Ours
is **158.021 ms/token** certified (3+3, `steady-fused2`) and **157.55** under the same 7-step
protocol (`steady-7step`, 6.3471 tok/s). The gap is **+4.10 ms**, and it is now decomposed to
**+4.120 ms** at submit scope.

The earlier 153.20 headline is not the reference measurement: it is `1000 / 6.5233`, a 7-step
figure from the reference's own loop. The 64-token gated artifact is **157.344**, and our
same-protocol 64-token value is **157.81** (+0.47 ms). Both protocols are quoted, never mixed
(`target-provenance.md`).

## The closed decomposition

One token, 203 submits on each side. Ours: `steady-census-submit.log`, `submit us` per shape.
Reference: `ref-profile-repro/report.json`, `native_execution.decode.profile`, per-token means of
`ms / 46`.

| shape (n x k) | calls | ours us | ref us | ours ms | ref ms | delta ms |
| --- | --: | --: | --: | --: | --: | --: |
| `18432x2560` | 32 | 1498.1 | 1521.0 | 47.939 | 48.672 | -0.733 |
| `12352x2560` | 24 | 1014.7 | 1023.0 | 24.353 | 24.553 | -0.200 |
| `2560x4096` | 96 | 403.4 | 352.3 | 38.726 | 33.825 | **+4.901** |
| `24576x2560` vs `24384x2560` | 10 | 2002.4 | 1967.8 | 20.024 | 19.678 | +0.346 |
| `10240x2560` | 8 | 835.9 | 849.2 | 6.687 | 6.794 | -0.106 |
| `2560x1024` | 32 | 102.3 | 100.2 | 3.274 | 3.208 | +0.066 |
| `2560x2560` vs `4480x2560` | 1 | 223.1 | 377.8 | 0.223 | 0.378 | -0.155 |
| **total** | **203** | | | **141.226** | **137.107** | **+4.120** |

Host is at parity: residual 16.32 ms ours (157.55 - 141.226) against 16.34 ms reference
(153.451 - 137.107). The gap is entirely submit-side, and one row carries it: `2560x4096` is
**+4.901 ms** while the other six rows net **-0.780 ms**. Full provenance and caveats:
`decomposition-inmodel.md`.

## What landed

- **Gate/up at `18432`** and **qkv+gate+alpha/beta at `12352`**: one submit per group instead of
  two and three. Both bitwise-gated, and the submit count fell **259 -> 203**, exactly the
  reference's 203/token.
- Valid same-session control: `steady-nofuse4` **160.505** (`problems []`, cooled 51.8 C start)
  against fused **158.021**, i.e. **-2.484 ms (1.0157x)**.
- The `2560x4096` row is now priced in-model at **403.4 us** against the reference's **352.3 us**
  mean (65 calls at 346.0 on one domain, 31 at 365.6 on the other).

## The one row, and why 153 is not delivered

The same GEMM as two 2048-deep submits costs **367.0 us in-model** (2 submits in one C call)
against 403.4. Split across all 96 tiles that is **-3.49 ms/token**, projecting **154.06 ms**
(labelled projected), not the 152.75 an unlogged 176.7 us standalone half implied. It is
**not shipped**:

- the in-model bitwise gate is **INVALID** with one layer split (`K_SPLIT_LAYERS={1}`,
  step-0 `0d7c1118a043e85a`, abs-sum 377059);
- the control with `K_SPLIT_4096=False` is **GATE OK** (`8ea1b032100af4d4`, abs-sum 382432), so the
  frozen reference is valid and the split is the variable;
- the deferred off-arm probe shows the split is self-consistent against its own payload
  (`planes==expected`, `output==expected`, `max|diff| 0`) but **not equal to the unsplit kernel on
  the same realized activation** (`unsplit==split False`, `max|diff| 0.263119`), and `unsplit==host
  False`.

The deferred off arm behind that comparison was then found to be invalid: its activation scale is
**0.0156403799** against the split's **0.0155481054**, with **487/4096** codes differing from index
0, so it read a different activation. The earlier "input side" localisation is **withdrawn**; the
split is INVALID and the cause is not yet located. The next measurement is an input dump from the
split's own C (`k-split-gate.md` section 4). Until the gate passes, the 4.8 ms is a projection and
the answer to "why not 153" is: **the only row large enough is measured but not correct in-model.**

The bound is now explicit: the split recovers 3.49 of the 4.12 ms and leaves **+0.61**; the other
six rows are already net faster than the reference. The remaining lever is the reference's **single**
4096 submit at 352.3 us against our 403.4 — faster than our two-submit pair — so 153 needs that
single-submit gap closed, not another split.

## Rejected levers, one line each

| lever | verdict |
| --- | --- |
| one task instead of three on `2560x4096` | **refuted**: 950.5 us as one task (11.0 GB/s) vs 405.7 us as three (25.8 GB/s) |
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

- `decomposition-inmodel.md` — the authoritative submit table.
- `k-split-gate.md` — the gate control, the bisect, the probe and the next discriminator.
- `target-provenance.md` — 153.20 vs 153.451 vs 157.344, with each protocol.
- `reproduce-153.md` — the verbatim reference command and expected output.
