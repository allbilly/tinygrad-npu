# The split could never have won: `rk_run` waited on `wfe`

The decode thread split was measured at +15% slower in one clean run (`ab-thread-split-3.log`) and
reverted, on the conclusion "parallelism does not pay for these kernels". That conclusion was wrong,
and the reason is in our dispatcher.

## 1. The dispatch floor, with no work in the parts

`pool_cost.c` dispatches a **no-op** part 1, 2 and 3/4 ways through `librkpool.so`, back to back so
the workers stay warm, best of five runs of 2000 dispatches:

| groups | before | after | part work in the same test |
| --: | --: | --: | --- |
| 1 | 0.24 us | 0.24 us | 26.9 us |
| 2 | **39.4 us** | **0.38 us** | 27.2 us |
| 3 | **84.6 us** | **0.55 us** | 27.4 us |
| 4 | **150.3 us** | **0.61 us** | 27.5 us |

The "part work" column is a small loop of 20 000 rounds in each part: four parts take the same
27.5 us as one, so the pool does scale ~4x once dispatch is not the bottleneck.

Before the fix, four groups cost **150 us of pure dispatch**. Every generated decode kernel in this
tree is 27-73 us. Splitting one could therefore never win: it paid 150 us to save 15-55. That is the
whole of the +15% verdict, and it also explains why the split bench's first run read a flat ~145 us
for kernels of 27, 45, 49 and 60 us — the number was the pool, not the kernels.

## 2. Why the wait cost 150 us

`rk_run` finished with:

```c
for (int i = 0; i < workers; i++)
  while (__atomic_load_n(&rk_slot[i].done, __ATOMIC_ACQUIRE) == 0) __asm__ volatile("wfe");
```

`wfe` sleeps until an event. The caller issues one `sev` before running its own part, and the workers
**never signal when they finish**, so if a worker completes before the caller's own part, the
caller's `wfe` is waiting for an event that nobody will send — it wakes on the next timer interrupt.
A no-op part is the worst case (workers finish instantly, caller has nothing to do), which is why the
floor was so clean and so large.

The reference does the opposite, in `rockchip_pool.c`: `await_exit` spins and issues `sev` every 64
ticks. Ours now does the same:

```c
for (int i = 0; i < workers; i++) {
  unsigned tick = 0;
  while (__atomic_load_n(&rk_slot[i].done, __ATOMIC_ACQUIRE) == 0) {
    if (!(tick++ & 63)) __asm__ volatile("sev" ::: "memory");
    else __asm__ volatile("" ::: "memory");
  }
}
```

The spin is bounded by the work the caller is waiting for, so it cannot outlive the dispatch.

## 3. What the split is worth once dispatch is free

`bench_kernel.py` takes a kernel's **exact captured source**, compiles it bare and through
`thread_split.split_source`, runs both ABBA in one process on identical buffers, and requires the
outputs to be bitwise equal. `x` is bare/split; spread is over round medians.

| kernel | split loop | bare us | split us | x | bitwise | spread |
| --- | --: | --: | --: | --: | --- | --- |
| `r_16_32_4` | 0 | 26.7 | 16.5 | **1.62** | yes | 0.7% / 4.6% |
| `E_1024_4` | 0 | 45.1 | 25.0 | **1.81** | yes | 0.9% / 1.8% |
| `E_2_16_32_4` | 1 | 48.8 | 26.9 | **1.82** | yes | 0.5% / 9.4% |
| `E_8_32_4_4` | 0 | 59.8 | 33.0 | **1.82** | yes | 0.2% / 2.2% |
| `E_8192_4` | 0 | 33.0 | 20.2 | **1.64** | yes | 6.5% / 11.1% |
| `E_3072_3` | 0 | 37.9 | 21.2 | **1.78** | yes | 0.5% / 5.5% |
| `E_16_64_4` | 0 | 48.0 | 26.2 | **1.83** | yes | 0.2% / 4.4% |
| `E_8192_3` | 0 | 8.8 | 7.3 | 1.21 | yes | 4.8% / 1.5% |
| `E_640_4` | 0 | 12.1 | 11.8 | 1.02 | yes | 0.7% / 2.6% |
| `r_640_4` | 0 | 9.2 | 8.7 | 1.06 | yes | 1.0% / 4.6% |
| `E_80_32_64_4` | 0 | 63.9 | -- | -- | -- | harness fault |

`E_640_4`, `r_640_4` (12 and 9 us) and `E_80_32_64_4` are **not** added: the first two gain under
10%, which does not pay for a dispatch, and the third corrupted the harness heap because its arg
layout differs from what the bench infers. It stays unsplit until that is understood.

The eight entries above are in `thread_split.THREAD_SPLIT` with these ratios in the comments. None of
the eight names occurs in the reference's *prefill* profile, so the split is decode-only.

Applying the ratios to the fast capture's call counts:

| kernel | calls | before ms | after ms | saved |
| --- | --: | --: | --: | --: |
| `E_2_16_32_4` (both) | 48 | 3.456 | 1.90 | 1.55 |
| `E_8_32_4_4` | 24 | 1.648 | 0.91 | 0.74 |
| `E_1024_4` | 24 | 1.688 | 0.94 | 0.75 |
| `r_16_32_4` (both) | 48 | 1.808 | 1.12 | 0.69 |
| `E_3072_3` | 32 | 1.077 | 0.60 | 0.48 |
| `E_8192_4` | 24 | 0.668 | 0.41 | 0.26 |
| `E_16_64_4` | 8 | 0.394 | 0.21 | 0.18 |
| `E_8192_3` | 24 | 0.125 | 0.10 | 0.03 |
| **total** | 232 | **10.86** | **6.18** | **4.68** |

## 4. Reach: unproven, not absent

`thread_split.transform` is installed on `Compiler.compile_cached`, and `dump_decode_kernels.py`
reports per-kernel sources through it. Whether the eight entries above fire in a decode step is
**unknown**: nothing in this tree shows them failing to fire, and nothing joins a HITS record to the
kernel that actually ran.

`reach.py` sets `DUMP_DIR` (so every source the transform sees is written out) and runs prefill plus
three decode steps. Result, after also wrapping the base `Compiler` and the raw `compile`:

```
dumped sources: 9        # qz_row, E_1966080_8_4, argmax, scan, attn_row, 4 others
transforms applied: NONE # none of the 20 decode E_*/r_* names reached the transform
```

That output does not establish absence, for two reasons:

- **The transform demonstrably does reach these kernels.** Every captured decode source carries
  `rk_pack_load4`, the helper only `transform` emits (`row-sources/2-elementwise/*.c`), so a source
  rewritten by this transform is what ran at least once.
- **A missing row is ambiguous.** The capture joins a PROGRAM's source to what the compiler saw; a
  transformed source no longer matches, and the capture drops the row instead of marking it.
  `reach.py`'s own docstring says so. `decode-kernels-split3/capture.json` has 26 rows and **zero**
  elementwise rows for exactly this reason, not because the split was off.

The A/B arm history is where the "it does nothing" impression came from, and both runs are
uninterpretable:

- `ab-thread-split-3.log`: 5 memory/cal-valid pairs, `median 0.932, wins 0/5`. It was taken while
  the `wfe` dispatch stall of §1 was live — the split paid up to 150 us of dispatch per call, more
  than any kernel it split — so it is uninterpretable, not a refutation.
- `ab-thread-split.log`: the **base arm also reports transform hits** (`hits {'E_1024_4': 2,
  'E_262144_4': 2, 'E_3072_3': 1, 'E_8192_4': 1}` on the parity base arm and on all 8 measured
  base arms), so the control contained the treatment and this run compared two treated arms.

So the verdict on the shipped split is **unproven**: the per-kernel ratios in §3 are real and
bitwise, the in-model ratio is not measured. The old `+15%` verdict does not settle it either — that
run is the same `ab-thread-split-3.log` taken under the stall.

What is needed is a HITS-to-kernel join that survives the source rewrite (record the transformed
source in the capture as well), then a 3+3 protocol on the wall with the fixed dispatcher. The one
capture attempted with the split enabled is **not valid** and was deleted: it ran at
`cal 6.74` with mem 17.4 -> 8.2 GB/s, wall 205 ms, and no sources matched.
