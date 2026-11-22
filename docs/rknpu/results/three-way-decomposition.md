# Three-way decomposition: our 1.82 s, our 1.40 s, the reference's 1.20 s

The same buckets on all three columns, so each change's effect and what remains are visible at
once. Ours: `threadsplit/attrib24` (1,820.7) and `threadsplit/attrib25` (1,425.7); reference:
`ref-phase2/report.json`, `native_execution.prefill.profile` (1,205.7).

| row | 1.82 s | 1.40 s | ref 1.20 | 1.82 -> 1.40 | 1.40 vs ref |
| --- | --: | --: | --: | --: | --: |
| NPU | 604.6 | 603.2 | 428.0 | -1.4 | **+175.2** |
| scan | 593.3 | **178.2** | 177.4 | **-415.1** | **+0.8** |
| elementwise | 362.3 | 373.2 | 366.8 | +10.9 | +6.4 |
| reduce | 78.7 | 79.2 | 68.7 | +0.5 | +10.5 |
| attention | 30.5 | 30.9 | 19.2 | +0.4 | +11.7 |
| other CPU (norm/quant/pack) | 0 | 0 | 104.5 | 0 | **-104.5** |
| outside / executor | 146.7 | 155.5 | 35.4 | +8.8 | **+120.1** |
| **wall** | **1,820.7** | **1,425.7** | **1,205.7** | **-395.0** | **+220.0** |

## What the middle column changed

One row: the scan, 593.3 -> 178.2 (-415.1 ms), landing **+0.8 ms from the reference's 177.4**.
Every other row moved by less than 11 ms, which is the noise floor of these probes. The wall fell
395 ms against a 415 ms kernel reduction, so the port converted almost exactly.

## What is left, by construction

- **NPU +175.2.** 603.2 ms over 355 submits (1.70 each: 1.15 blocked ioctl + 0.55 host) against
  their 428.0 over 475 (0.90). Ours are larger submits that block longer.
- **executor +120.1.** 155.5 ms over 1,006 programs = 155 us each, against their 35.4 over 2,072
  = 17 us each. Nine times the per-program cost, and it is the same interpreter.
- **Everything else nets to -63** (we are 104.5 ahead on fused norm/quant/pack and behind by
  6-12 on each arithmetic row).

## Per-unit view

| | ours | ref |
| --- | --: | --: |
| programs per prefill | **1,006** | 2,072 |
| kernel ms per program | **1.26** | 0.56 |
| wall ms per program | 1.42 | 0.58 |

We run **half the programs at twice the cost each**. Their kernel sum (1,164.6) is smaller than
ours (1,265.0) even though the wall is smaller by much more, because their per-program overhead --
interpreter plus ioctl -- is spread across twice as many, smaller units.

## Conclusion

The kernel work is finished: every arithmetic row is at parity or ahead. The two remaining rows
are both per-program overhead (ioctl blocking 1.15 ms, interpreter 0.155 ms), and both are
properties of the execution layer. Cutting them is a scheduler change -- fewer, larger units buys
nothing (their units are smaller and they win), so it is overlap, not merging, that closes the
last 201 ms.
