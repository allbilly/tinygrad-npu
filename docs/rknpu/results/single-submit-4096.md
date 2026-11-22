# The 2560x4096 row: the CBUF bank count was the whole gap

**Resolved.** The row that carried the entire decode deficit was running with `CNA_CBUF_CON0 = 0x48`
(72 banks) instead of `0xb1` (1 data bank, 11 weight banks). The condition that selects `0xb1` tested
`n`, which in `_int8_matmul_body` is the **part width**, not the Linear's output width: 2560 splits
into `864/864/832`, so `n==512 or n>=1024` never fired. Every earlier document here asserted "same
`0xb1` CBUF as the reference" by reading the reference's branch without checking which branch our
per-part width takes (mistake.md M163).

The reference has the **same parts** (`864/864/832`) and reaches `0xb1` through a third clause our
port dropped:

```python
or n in NARROW_DECODE_WIDTHS and getenv('ONPU_INT8_DECODE_NARROW_CBUF', 0)   # 832, 864 are in the set
```

with `ONPU_INT8_DECODE_NARROW_CBUF=1` exported in its run.sh (mistake.md M164). Its prefill rows are
unaffected by design: the override is `m==1` only, and `m=64` / `m=128` prefill use the formula
(`0x48` / `0x1b`), which both trees still share.

## The measurement

Same process, same weights, same input, only `CBUF_BANKS_OVERRIDE` changed
(`cbuf-340-replicate.log`), alternating arms:

| arm | CBUF | device time |
| --- | --- | --: |
| shipped before the fix | `0x48` | 397.8 / 398.6 µs |
| `0xb1` | `0xb1` | 340.2 / 340.1 µs |

Bitwise parity at the kernel: `max|diff| 0.0`, `equal True` (`/tmp` probe, reproduced in-model by the
gate below). The bank field is `(weight banks)<<4 | (data banks)`. The only values observed to wedge
at `k=4096` are weight 1 and 0 — emitted by a mis-encoded sweep, with the driver logging `soft reset,
num: 6` — and weight 4 ran at 398.7 us, so 4..12 is the range the A/B knob permits. Weight 3 is
untested; the guard is around a diagnostic global, not a claim about the register's limits.

In-model, with the frozen reference captured at `0x48`:

```
step 0   8ea1b032100af4d4  abs-sum 382432  max 18.5406  argmax 314
GATE OK
```

The model is byte-identical; only the prefetch allocation changed.

## The result

Matched protocol — 128-token prompt, 7 decode steps (1,421 = 203x7 submits), context 512,
`bench_replay_c.py --npu`, 2 warm-ups + 5 trials, clocks pinned, affinity [4,5,6,7]:

| | before (`comparable-7step-pinned2`) | after (`cbuf-fix-7step`) |
| --- | --: | --: |
| ms/token trials | 157.48 / 157.39 / 156.89 / 157.24 / 157.02 | **151.72 / 151.57 / 152.42 / 152.05 / 151.79** |
| median | 157.24 | **151.789** |
| device | 141.5 | **135.9** |
| host residual | 15.74 | 15.89 |
| reference | 153.451 | 153.451 |

So the decode target is met on the protocol the reference's number was taken on: **151.79 vs 153.451,
1.66 ms faster**. Device is 135.9 against 137.1. The host *residual* is 15.889 against 16.344
(−0.455), but that is wall-minus-device on both sides: the reference's own profile classifies 15.459 of
its 16.344 (CPU+copies) and leaves 0.884 unexplained, while this tree's 7-step report carries no host
ledger. So the residual comparison favours us; a like-for-like *classified* host comparison is not
available and is not claimed.

## What this retires

- "The reference's in-model 340-346 µs is unexplained": it was `0xb1` against our `0x48`. The
  standalone probe read ~397 in *this* tree because it ran the same 864-wide parts that fell through
  to `0x48`; the reference runs the **same** parts and reaches `0xb1` through its narrow-width clause
  plus `ONPU_INT8_DECODE_NARROW_CBUF=1` (M164).
- The core-count, page-size, domain, contiguity and padding negatives below still stand, but they were
  all searching for a difference that was in one register field.
- The K-split work is unaffected: it remains unshippable (repack changes logits, M162) and, with this
  fix, unnecessary — the single submit now beats the split's own 367 µs pair at 340 µs.

## Negative results that still stand

| variable | measurement |
| --- | --: |
| cores 1 / 2 / 3 (pinned) | 397.2 / 398.1 / 399.0 µs → bandwidth-bound, not parallelism |
| domain 0 vs 1 | 398.0 vs 397.5 |
| allocation pad 0 / 256 MB / 1 GB | 399.2 / 399.3 / 396.3 |
| preceding shipped-shape call | +0.3 / +0.3 / +1.2 µs |
| reference page sizes (`smaps.json`) | `{"4/4": [2260, 283]}` — 4 KB, same as ours |
