# deepseekocr-3b prefill, layer by layer, and why its NPU lever is rejected

The row's prefill is host-bound: the device reports **28.5 ms** of a 605-720 ms TTFT, and the rest is
the packed-Q8 expert GEMM on the CPU. This file measures where the time sits per block, and records
the one lever that can move it, which does not work as written.

## Class table, shipped path

`DEV=CPU .venv/bin/python extra/rockchip/dsocr_prefill_sites.py`, one 128-token prefill:

| class | ms | calls | share |
| --- | --: | --: | --: |
| GEMM (expert + projections) | 496.74 | 106 | 83.8 % |
| elementwise | 35.20 | 184 | 5.9 % |
| attention | 10.59 | 12 | 1.8 % |
| other | 0.22 | 36 | 0.0 % |
| attributed | 593.0 | 429 | 98 % |
| wall | 605.6 | | |

The expert GEMM alone is `q8_grouped_768_896_1280` at 297.14 ms over 22 calls plus
`q8_grouped_768_1280_896` at 160.14 ms over 11 calls: **457.3 ms, 75.5 % of the wall**. That is
29 G MAC in 457 ms, 127 GFLOP/s on the four A76 cores, which is near what the cores can do.

## Per block, ours

`DEV=CPU .venv/bin/python extra/rockchip/dsocr_prefill_layers.py 3`, one attention marker per block,
13 intervals, median of 3:

| Interval | Covers | ours (ms) |
| -------: | ------ | --------: |
| 0 | prologue (embedding + blk 0 head) | 14.21 |
| 1 | blk 0 rest + blk 1 head | 8.26 |
| 2 | blk 1 rest + blk 2 head | 50.44 |
| 3 | blk 2 rest + blk 3 head | 50.43 |
| 4 | blk 3 rest + blk 4 head | 52.16 |
| 5 | blk 4 rest + blk 5 head | 53.50 |
| 6 | blk 5 rest + blk 6 head | 53.83 |
| 7 | blk 6 rest + blk 7 head | 53.34 |
| 8 | blk 7 rest + blk 8 head | 52.57 |
| 9 | blk 8 rest + blk 9 head | 52.91 |
| 10 | blk 9 rest + blk 10 head | 53.11 |
| 11 | blk 10 rest + blk 11 head | 52.81 |
| 12 | blk 11 rest + head | 57.76 |
| **total** | | **605.31** |

**Layer 0 is not the problem.** Block 0 is dense (the Q8 expert bodies cover 11 blocks), so interval
1 is 8.26 ms. Blocks 1-11 are 50.4-53.8 ms each, and each of those is one expert GEMM pair plus
attention. The 457 ms of expert GEMM is spread evenly over exactly those blocks, so no single block
is an outlier to fix: L0 is already the cheapest block in the model, and L1 through L11 all sit at
the same cost.

## The reference column does not exist for this model

This is a property of the record, not a gap in the search. Every deepseek benchmark JSON in the
reference archive was checked for a prefill call profile:

```
benchmark-deepseek-cpu-experts-candidate-v1.json   prefill_runs=3  profile_entries=0
benchmark-deepseek-cpu-experts-control-v1.json     prefill_runs=3  profile_entries=0
benchmark-deepseek-cpu-experts-profile-v1.json     prefill_runs=1  profile_entries=0
benchmark-deepseek-cpu-prefill-r6-candidate-v1.json prefill_runs=3 profile_entries=0
... 25 files, every one prefill profile_entries=0
```

Its profiler ran on **decode** only (`deepseekocr-profile-v1.json` has `decode.profile` with 35
entries and `prefill.profile` empty), its `CPU_programs` carry labels and bindings without durations,
and no ordered call ledger for this model exists on disk. A per-layer reference column would need its
stack run with `ONPU_REPLAY_CALLS_OUT`, which has not been done.

So the layer-by-layer comparison the method calls for cannot be made against this reference. What can
be compared is the total, and one derived average: 564.2 ms over 12 blocks is **47.0 ms per block**,
which is an average and not a layer. Against it, blocks 1-11 at 50.4-53.8 are 3.4-6.8 ms above the
average each, and intervals 0 and 1 at 14.21 and 8.26 are well inside it. Ours totals 605.3 against
the reference's measured **564.2 ms** at 79.5-82.2 °C and its published **617.6 ms**, so the row is
7.3 % behind the reference's best and 2.0 % ahead of its published cell, our run at 77.6 °C.

## The CPU GEMM was attacked and is at its structure's ceiling

Two experiments, both measured in model:

| attempt | before | after |
| --- | --: | --: |
| hoist the four scale broadcasts out of the 12-row loop | 297.14 ms (22 calls) | 294.80 ms |
| whole wall under that change | 605.6 ms | 601.9 ms |

0.8 %, inside the run-to-run spread, and reverted: the compiler had already hoisted the `vdupq`, so
the change removed nothing. The result that matters is why: `thread_split` reports
`transforms applied: {'q8_grouped': 4}`, so the expert GEMM is already split across the four A76
cores, and its instruction mix is 2 `sdot` + 1 `vcvt` + 1 `vfma` per block because each Q8 block
carries its own scale. That caps the structure at half of SDOT peak. Measured 65 G MAC/s against a
144 G MAC/s ceiling is **90 % of it**. Beating 13.5 ms per call needs a numerics-changing
requantisation (one scale per row instead of per block), not blocking or threading, and that owes a
relative-RMS gate.

The reference's own CPU-prefill cohort was checked for a transferable idea and does not provide one:
its `r6` candidate beat its control (1202 → 1134 ms, −5.7 %) but both sit far above the published
617.6 ms cell, so they are a different epoch.

## Where the 457 ms sits, and why tuning cannot close it

The expert GEMM runs at 65 G MAC/s (29 G MAC in 457 ms). The kernel is not naive: it uses `sdot` with
four independent chains, a prefetch of the next block group, and per-lane f32 accumulation, and its
own comment records the stream at 2.0 GB/s with the core at 30 % of sdot peak, waiting on loads.
Twelve activation rows per expert is the arithmetic intensity, so the ceiling is the load-to-compute
mix, not a missing instruction. Closing the 5 ms per block against the reference average means
rewriting the grouped inner loop, not changing a flag or a call site.

## The NPU expert plan, measured and rejected

`npu_experts_prefill.py` installs a T>1 plan for the expert GEMM: one body per expert at the router's
per-expert row count, template-selected per slot. Measured with 3 warm-ups + 3 runs:

| trial | TTFT (ms) |
| ---: | --: |
| 1 | 6581.8 |
| 2 | 12828.0 |
| 3 | 329.6 |

Spread 38x, so the run is invalid and its median (6581.8) is not a number. The mechanism is visible
in the phase counters the plan prints at exit: **198 calls, 58,188 ms of phase time**, about 294 ms
per call, against a CPU GEMM that does the same work in 13.5 ms per call. The plan's own call path is
21x more expensive per call than the work it replaces, so the third trial's 329.6 ms cannot be the
NPU path running fast; at 198 calls it is the CPU path.

Rejected on timing, before any numerics gate. Numerics were never reached, so nothing is claimed
about them.

What would make this row faster is not a flag: it needs the per-expert submit path to cost tens of
microseconds rather than hundreds of milliseconds, which means the template copy and the three
address patches have to happen without a per-call recompile or a per-call synchronisation. Until
then the CPU Q8 expert GEMM at 127 GFLOP/s is this row's floor, and 605 ms is close to it.

## The per-row-scale requantisation was built and loses

The reviewer's route: requantise every block of a weight row onto that row's largest block scale,
accumulate int32 across all k, one convert per row. Implemented as `pack_q8_rowscale` plus a
`q8_grouped_rs` kernel that keeps four activation rows per weight pass with two int32 chains each,
wired into `Q8Plan.grouped`. Measured in model, same probe:

| kernel | ms (22 calls) | ms/call |
| --- | --: | --: |
| shipped block layout | 294.80 | 13.40 |
| row-scale `q8_grouped_rs` | **761.74** | **34.62** |
| whole prefill wall | 605.6 | **1296.8** |

2.6x slower, so it fails on timing and was reverted without a numerics run. A second version kept
the shipped kernel's 12-row weight reuse, one int32 accumulator per activation row, and was worse
still: `q8_grouped_rs12_768_896_1280` read **850.85 ms** against 294.80, wall 1417.3. The reason is
the accumulator, not the scale: `facc[{pairs}]` is a 12 KB stack array, so the shipped kernel updates
each row's accumulator once per four-block group (10 updates per row per j) while the row-scale
version, converting once per row, has to update an int32 accumulator once per block (40 updates). Four
times the accumulator traffic buys back less than the 48 converts and fmas per group that it removes.
Inlining the activation loads, so the live set is 12 accumulators + 2 weight vectors + 2 temporaries
instead of 12 live pointers on top, changed nothing: **851.13 ms**, identical to the pointer version.

Three row-scale builds now measure 761.74 / 850.85 / 851.13 ms against 294.80. The register budget is
the wall, and it is arithmetic: 12 int32 accumulators plus the 12 activation pointers plus the weight
vectors exceed 32 NEON registers, so either the accumulators spill (money paid per block) or the
pointers are reloaded per operand (money paid per sdot). The shipped kernel avoids the choice by
holding the weights in registers and keeping the 12 float accumulators in memory, updated once per
four-block group. That is why the block layout wins on this core, and no rearrangement of the
row-scale loop escapes the budget. The cause is structural
rather than a bug: the shipped kernel iterates 12 activation rows inside each weight load, so one
weight pass serves twelve dots. Batching four rows to keep the register file inside 32 NEON registers
drops that reuse to four, and the extra operand loads cost more than the 4 vcvt + 4 vfma per block
that the row scale removes. The block layout is the better trade on this core.

With the kernel route measured and lost, the per-layer reference column is the remaining route.

## The reference prefill profile was attempted and its DSOCR path does not emit one

`extra/rockchip/run_ref.py` drives `python -m onpu.worker` and can set `ONPU_REPLAY_PROFILE` and
`ONPU_REPLAY_CALLS_OUT`. Three attempts:

| attempt | result |
| --- | --- |
| `run_ref.py` as written (its hardcoded Qwen3.5-4B environment) | worker exits before `ready` |
| `--recipe auto`, which leaves the worker's own per-checksum recipe alone | `ready: DeepSeek OCR context=512 after 87.4 s`, prefill 46.5 s, **no `calls.jsonl` written** |
| the same with the ledger path made absolute | same: no ledger |

The recipe mattered: the 4B block sets `ONPU_INT8_EXPERT_DEPTHS=0` and `ONPU_CPU_TOKEN_INPUTS=1`,
while deepseekocr's registry entry wants `=1` and `=0`. With the worker's own recipe it loads and
prefills; but `ONPU_REPLAY_CALLS_OUT` is honoured by `rockchip_replay.py`, and this model's DSOCR
path does not go through it, so no per-call file appears. The 46.5 s is the profiled run and is not
a timing.

A per-layer reference column therefore needs either an instrument added to the reference's DSOCR
execution path, or the model run through the replay path it does not use here. Both are reference-side
work, not a flag, and neither has been done.

## The reference per-block probe, and why its numbers are not a column

The reference's prefill is Python-driven (`for index, block in enumerate(self.blk)`, its
`tinygrad/llm/model.py`), so its block loop can carry a timer. Done on a copy
(`cp -a ~/tinygrad/tinygrad /home/orangepi/ref-probe/tinygrad`, never in the archive), realizing each
block so the timer sees compute rather than graph construction, driven by `run_ref.py --backend
/home/orangepi/ref-probe`. Two calls, stderr:

```
call 1: [1504.97, 3271.17, 365.75, 366.52, 366.89, 366.57, 366.25, 366.48, 367.11, 366.56, 367.07, 366.81]
call 2: [ 550.71, 2594.53, 173.94, 174.02, 173.32, 173.74, 173.91, 174.14, 173.85, 173.85, 173.96, 174.20]
```

Blocks 2-11 are flat, which is what a homogeneous MoE stack should look like. Blocks 0 and 1 are
dominated by compilation and first execution: 1.5 s and 3.3 s on the first call, and block 1 still
2.6 s on the second. A column built from this would report that the model's cost is in block 1, which
is a compile artefact. Realizing per block also breaks the captured execution the shipped path uses,
so the shares are of an eager forward, not of the 564.2 ms cell.

A usable reference column needs the timer inside the mechanism that actually runs its prefill. Its
`ONPU_REPLAY_CALLS_OUT` ledger is that mechanism for the gemma4 rows, and the DSOCR path does not use
it. Producing the column therefore needs a reference-side port of that ledger onto the DSOCR path,
which is not a flag and has not been done.

### Why the ledger cannot simply be switched on for this model

`ONPU_REPLAY_CALLS_OUT` is written inside `NativeReplay`'s per-call recording
(`tinygrad/llm/kernels/rockchip_replay.py`, the `if path := os.getenv(...)` block next to
`self.labels`). The DSOCR prefill does not run through `NativeReplay`, so the variable is never read
on that path and no file appears. Porting the ledger onto DSOCR therefore means routing its prefill
through the native replay, which is a reference-side change to how the model executes, not an
instrument bolted onto its block loop. The eager per-block probe measured earlier is the only
reference-side split available without that port, and it is compile-dominated.

### Execution-layer hooks tried on the probe copy

| hook | where | result |
| --- | --- | --- |
| `exec_kernel` | `tinygrad/engine/realize.py` | 6 atexit dumps, every one `calls: 0` |
| `exec_hcq` reaches `exec_kernel` with `devices=` | same file | same, empty |
| `CPUProgram.__call__` | `tinygrad/runtime/ops_cpu.py` | no dump with calls |

The probe copy is `/home/orangepi/ref-probe` (a copy, never the archive). The reference loaded and
prefilled under all three (TTFT 46.4 s under profiling, prompt 128), so the run happens; none of these
three functions is on its path. Its DSOCR expert work therefore executes through a mechanism this
epoch does not route through `exec_kernel`, `exec_hcq` or `CPUProgram`, most likely a ccall-based
replay of its own. The per-layer reference column needs that mechanism located and timed, which is a
deeper read of the reference's DSOCR path than a hook.

### The execution-layer ledger works; the warm prefill is not yet separable

The reason the first three hooks were empty: this epoch runs kernels in the worker pool's child
processes (`realize.py` calls `get_worker_pool()`), so the parent's list stays empty and the children
are killed without `atexit`. Hooking `CPUProgram.__call__` and writing one JSON line per call, per
pid, with a flush, produces a ledger:

| run | calls | result |
| --- | --: | --- |
| unwarmed (`--warmups 0`) | 6559 | TTFT 46.7 s, compile-dominated |
| warmed (`--warmups 1`) | 6666 | warmup 46.6 s, then one trial (the 1+1 protocol, superseded) |

That run is the reference reproducing its own cell: **549.67 ms at 3+3 against the published 564.2**,
on this board, with `--recipe auto` leaving its per-checksum recipe intact.

The block split is not yet available. `E_20480_4` appears **11 times with a perfect period of 25**,
which is the block structure of the warmup graph, and `E_320_4` appears 12 times spanning the warmup
at ~12 s per interval. Both markers sit in the compile phase; the 565 ms warm prefill is a small tail
of the same ledger and no name marker tested lands on its blocks. Isolating it needs a phase boundary
emitted by the worker at the start and end of each request, which is the next instrument: the ledger
records execution order but not which request a call belongs to.

## L0/L1 against the reference, first comparison

The reference's warm prefill is cluster 54 of the timestamped ledger: **404 calls, 578 ms span,
489.5 ms of call sums**, against our 429 calls and 605.3 ms. It segments into 12 blocks at
`CPU:r_toks_320_4_10_32_4`, which occurs exactly 12 times in that cluster. Ours segments at its
attention call. Our spreads are from 5 trials of `dsocr_prefill_layers.py`.

| interval | reference (ms) | ours (ms) | gap | our spread | verdict |
| --: | --: | --: | --: | --: | --- |
| 0, prologue | 3.95 | 14.38 | **+10.43** | 0.56 | **behind, outside spread** |
| 1, dense block | 20.87 | 8.33 | −12.54 | 0.14 | ahead, outside spread |
| 2-11, MoE blocks | 31.7-32.6 | 50.4-53.8 | +18.5 to +21.5 | | behind |
| 12, head | 142.26 | 57.76 | −84.50 | | ahead |
| total | 489.5 | 607.5 | +118.0 | 12.3 | |

**L0 is the first block whose gap exceeds its spread**: +10.43 ms against a 0.56 ms spread, so it is
not on par and it is the target the method selects. L1 is the opposite: 12.54 ms ahead against a
0.14 ms spread, so block 0's work is already well inside the reference's.

The gap is not Python graph construction. `model(ids, ...)` and `.realize()` were timed separately:
**build 605.8 ms, realize 0.02 ms**, three times over, because this model's custom kernels execute
during the forward call. Interval 0's 14.38 ms is therefore work before block 0's attention, and the
next step is to name the calls inside it rather than assume.

### What interval 0 actually contains, and a correction

`SITE_SEQUENCE` gives per-call durations in execution order. Interval 0 is **8 calls totalling
1.62 ms**: the packed embedding gather (0.071), a 40960 elementwise (0.040), a 128x320 reduce (0.146),
one E, a 32x320 elementwise (0.052), `rockchip_linear_128_3840_1280` (0.822), and two 10x128x64x2
elementwise (0.147, 0.342). So **12.76 ms of the 14.38 ms is not kernel time**: it is the executor and
allocation work before block 0's attention. The reference's interval 0 is 3.95 ms, so its
corresponding overhead is about 2-3 ms.

That corrects something this file said earlier. The claim "the expert GEMM is at 90 % of its
structure's ceiling" is true of our structure but not of the machine: the reference's MoE blocks run
at **31.7-32.6 ms where ours run at 50.4-53.8**, so its expert GEMM is about 1.6x faster than ours on
the same model and the same board. 90 % of our own ceiling and 1.6x behind another implementation
cannot both be the last word, and the measured comparison is the one that counts. The target for this
row is therefore 1.6x on the expert GEMM, not a few percent.

## The reference's expert GEMM, read and costed

`tinygrad/llm/kernels/rockchip_experts.py` in the probe copy, `rockchip_cpu_expert`:

```c
tile = prefill_rows                                  /* 4 or 6 activation rows per weight load */
M4 w = convertvector(*(const H4*)(base + k*16 + v*4))  /* fp16 weights, 16 columns per step */
a[r][v] += broadcast(x[r][k]) * w[v]                 /* outer product, no dequantisation */
for (block = group; block < columns/16; block += groups)  /* 4 threads split by COLUMN block */
```

Its ledger confirms the consequence: the reference's DSOCR prefill is **entirely CPU** (6666 calls,
not one NPU submit; `RockchipMatmul.__call__` was hooked and never fired), and its MoE block is
32.6 ms, of which the expert reductions are 27.2 ms.

Two mechanisms give it the 1.6x, and neither is a tiling tweak:

| | ours (Q8) | reference (fp16) |
| --- | --: | --: |
| weight bytes per matrix | 78.0 MB | 146.8 MB |
| three matrices x 11 layers | **2.51 GB** | **4.73 GB** |
| per-block conversion | int32 -> float per 32-element block | none, weights are already float |
| rows per weight load | 12 | 4 or 6 |
| thread split | by expert, which routing makes uneven | by output column block, even |

The int8 path cannot adopt it: the per-block scale is the format, and the conversion is what the
reference does not pay. Porting means repacking 4.73 GB of fp16 expert weights (up from 2.51 GB),
feeding float activations instead of the quantised codes, and a new kernel with the outer-product
structure and the column split. That is a format change with its own numerics gate, not a patch to
`q8_grouped`, and it has not been implemented.

What is established: the target is real (32.6 against 52.2 ms per MoE block on the same board), it is
CPU-side, and the mechanism is those two things. What is not established: that the 4.73 GB fits
alongside the rest of this row, which needs a memory check before any of it is built.

## The fp16 port was built and measured: 7.6x slower, because the splitter refuses it

Built as specified: `pack_f16_experts` in the reference layout (experts, columns/16, k, 16), float
activations, and `q8_grouped_f16` as an outer product with 16-column tiles, four activation rows per
weight pass and the outer loop over column blocks. Memory was checked first: the row goes from
~6.7 GiB to ~8.9 GiB with 4.73 GB of fp16 experts, against 14.7 GiB available.

| build | ms / 22 calls | ms per call |
| --- | --: | --: |
| shipped int8 `q8_grouped` | **294.80** | **13.40** |
| fp16 outer product, two nested loops | 2248.76 | 102.22 |
| fp16, flat job loop | 2238.41 | 101.75 |
| fp16, flat loop with a literal bound | 2237.66 | 101.71 |

The cause is in the transform log: `transforms applied` never lists `q8_grouped_f16`, so the kernel
runs on one core while the shipped one is split four ways. Two restructurings (flat job loop, literal
bound) did not change that. Even divided by four the fp16 kernel would be ~560 ms, still behind the
int8 path, so the naively ported structure is not the reference's speed even before threading.

The splitter's guard is a name list, and `q8_grouped` is registered as `"q8_grouped": 2` with the note
"j: output rows, disjoint per thread and balanced for any routing", so the shipped kernel is already
split by output column, which is the balance the reference gets from its pool. Registering
`q8_grouped_f16` would let the splitter run, and it cannot rescue the port:

| | ms / 22 calls |
| --- | --: |
| fp16, serial (measured) | 2237.66 |
| fp16 with an ideal four-way split | 559.4 |
| shipped int8, split | **294.80** |

A perfect four-way split leaves fp16 1.9x behind, and all eight cores would only reach about 280 ms, a
tie rather than a win. The fp16 port's problem is per-core efficiency (about 3x the reference's),
not its threading, so the pool callback is not the missing mechanism.

What the reference has that this harness does not is an explicit `parallel_fn` pool callback that
`rockchip_cpu_expert` calls itself. Our kernel parallelism comes from the source splitter, and the
splitter does not accept this body. A port therefore needs either the splitter taught this kernel or
the pool callback wired into a generated C body, both of which are changes to the threading path
rather than to the expert math.

Reverted. Five expert designs have now been measured against the shipped 294.80 ms: row-scale 761.74
and 850.85, row-scale with inlined loads 851.13, the NPU plan at 294 ms per call, and this fp16 port
at 2237.66.

## The per-core gap is 1.44x, not 3x

Forced to one thread, the shipped kernel reads **52.12 ms per call** (1146.62 ms over 22) against
13.40 on four, a 3.89x scaling, so its split is essentially perfect and threading is not the gap.

The reference's MoE block carries 27.16 ms of expert reductions measured on four threads, so its
per-core cost is `27.16 x 4 / 3 = 36.2 ms` per GEMM. Against our 52.12 that is **1.44x**, and the
four-thread numbers agree: 13.40 against 9.07, 1.48x.

| | per GEMM, 4 threads | per GEMM, one core |
| --- | --: | --: |
| ours (int8 sdot, per-block scale) | 13.40 | 52.12 |
| reference (fp16 outer product) | 9.07 | 36.2 |
| ratio | 1.48x | 1.44x |

This corrects the earlier "3x per-core" statement, which divided the serial fp16 port's 2237.66 ms by
four without measuring either kernel alone. The real target on this class is 1.44x, worth about
12.4 ms per MoE block, or **~124 ms of the 605.3** if it were closed completely. The reference's
remaining block advantage is in its elementwise share, not only the GEMM.

## The 1.44x is not accumulator residency

The one mechanism the instruction counts pointed at was tested. `facc[{pairs}]` is a 12 KB stack
array written ten times per row per column, so a `c == 12` path was added with twelve named
`float32x4_t` accumulators, unrolled, keeping the block format and the per-block scales unchanged.

| build | q8_grouped, 22 calls |
| --- | --: |
| generic `facc[{pairs}]`, split on j | **294.80 ms** |
| twelve named accumulators, split on the k-block loop | 1175.17 ms |
| twelve named accumulators, split on j | 400.95 ms |

Worse on both, so the accumulator traffic is not the source of the 1.44x: holding the accumulators as
named locals costs more in code size and scheduling than the array costs in memory traffic.

The first row of that experiment also exposed a hazard worth keeping: inserting a branch changed which
loop `thread_split`'s recorded occurrence selected, and the split landed on the k-block loop, where
the iterations do not own disjoint outputs. `transforms applied` still said `q8_grouped: 4`, so the
transform log alone does not prove the split is correct; the loop identity has to be checked (`M631`).

Reverted. With the format, the threading, the scale handling and the accumulator residency each
measured and excluded, the 1.44x per-core gap has no remaining single-mechanism explanation that can be
tested without cycle counters, and `perf` is unavailable on this kernel (`perf_event_paranoid=2`, no
root).

## The reference's four-row tiling, transferred to the block format, also loses

`q8_grouped4` enumerates (expert, four-row tile) in one flat job loop, so every job owns disjoint
output rows and the split cannot race or split an accumulation. `transforms applied` confirms
`q8_grouped4: 4`, and the split is on the job loop by registration.

| build | up GEMM, 22 calls | down GEMM, 11 calls | wall |
| --- | --: | --: | --: |
| shipped `q8_grouped` | **294.80 ms** | 158.33 ms | 605.3 ms |
| `q8_grouped4`, four-row tiles | 313.00 ms | 156.59 ms | 618.5 ms |

Six percent worse on the up projection and level on the down one. The reason is in the traffic: a
four-row tile re-reads the expert's whole weight row set once per tile, so the up GEMM reads three
times what the twelve-row loop reads, and in the block format that cost is larger than the working-set
gain. The reference can afford it because its fp16 outer product carries sixteen columns per pass, so
its per-byte arithmetic is higher.

Reverted. Every mechanism that could be tested inside the block format has now been measured against
294.80 ms: row-scale 761.74 / 850.85 / 851.13, fp16 2237.66, register-resident accumulators 400.95,
four-row tiling 313.00. The NPU plan was 294 ms per call. The per-core gap of 1.44x has no tested
mechanism left that does not start from the fp16 format, and the fp16 format's own port needs the
reference's pool callback rather than the source splitter.

## fp16 with the reference's own pool: the thread fix works, the kernel still loses

The last untried combination was built: `q8_grouped_f16` now calls `rk_run` itself from the generated
C, with the entry at offset 0 and a part function striding the flat (expert, column-block) job loop by
four, exactly the reference's `parallel_fn` shape.

| build | ms / 22 calls | scaling |
| --- | --: | --- |
| fp16, serial (source splitter skipped it) | 2237.66 | 1x |
| fp16, self-called pool, 4 groups | **574.63** | 3.9x |
| shipped int8 `q8_grouped`, splitter on j | **294.80** | 3.9x |

The pool is real and it scales as well as the splitter does. The kernel is still **1.95x slower** than
the shipped int8 path, and 2.9x slower per GEMM than the reference's 9.07 ms on the same four threads.
So threading was one of the two missing pieces, and the body's per-core efficiency is the other: this
transcription of their loop, with our row grouping, reads the weight row set three times per expert
where their 16-column outer product amortises it.

Reverted. The combination is measured, not assumed, and it loses.

## The verbatim transcription also loses, which questions the target itself

The reference's loop was transcribed line for line: expert, column block, four-row tile, k; the
`count == 4` specialisation with no per-k branches and a guarded tail otherwise; the inline 16-column
fp16 conversion; and its own `rk_run` pool call.

| build | ms / 22 calls | per call |
| --- | --: | --: |
| shipped int8 `q8_grouped` | **294.80** | 13.40 |
| fp16, self-called pool, guarded loop | 574.63 | 26.12 |
| fp16, pool plus the `count == 4` fast path | 565.87 | 25.72 |

1.5 % better than the previous fp16 build and still 1.92x slower. With the loop nest, the branch
specialisation, the conversion and the threading all matching the reference, its speed does not
reproduce here.

That forces a question about the 32.6-vs-52.2 ms per-block figure this whole line of work started
from. Its expert share is four calls of different shapes (`r_toks_896_6_320_4` 13.46,
`r_toks_320_6_4_224_4` 8.91, `r_toks_448_4_320_4` 3.01, `r_toks_320_4_6_448_4` 1.78), while ours is
three GEMMs. Those are not the same decomposition, so "1.6x" and the 1.44x per core derived from it may
be comparing a different amount of work, not the same work done faster. The honest reading is that the
target was never established at the GEMM level; it was inferred from block totals that segment
differently.

Reverted.

## Equal work, checked from the reference's own bindings

The four "expert calls" per block were a segmentation artefact. The reference's own profile records
each prefill program's bindings, and the two shapes that matter carry:

| program | output | weight buffer | count | MACs |
| --- | --- | --- | --: | --: |
| `r_toks_896_6_320_4` | 688,128 f32 = 768x896 | 73,400,320 f16 = 64x896x1280 | 22 | 0.881 G each |
| `r_toks_320_6_4_224_4` | 983,040 f32 = 768x1280 | 73,400,320 f16 = 64x1280x896 | 11 | 0.881 G each |

22 gate/up and 11 down calls is two and one per layer, and 3 x 0.881 G = **2.642 G MAC per block**,
exactly what our `q8_grouped` calls compute. The work is identical, so the comparison is like-for-like
at the GEMM level and the block window was simply cutting across calls.

| GEMM | ours (ms, 4 threads) | reference, warm (ms) | ratio |
| --- | --: | --: | --: |
| gate + up, each | 13.40 | **6.66** (n=132) | **2.01x** |
| down | 14.54 | **8.65** (n=66) | **1.68x** |
| three GEMMs per block | 41.34 | 21.97 | 1.88x |

The reference numbers are medians over every warm occurrence in the run, not one block window. The
13.46 / 8.91 pair this table carried before came from the **compile phase**, where the same calls read
210.9 and 274.1 ms; mixing those with warm calls produced a false "parity on gate/up" and a false
"1.63x on down only". The real position is that our expert GEMM is **about 2x slower on gate/up and
1.68x on down**, roughly 19.4 ms per block and **~194 ms of the 605.3**.

**The 194 ms does not survive a direct test.** The reference's `rockchip_cpu_expert` was generated
from its own tree, compiled with `clang -O3 -march=armv8.2-a+dotprod -fPIC -shared`, and timed through
ctypes in our harness with its own pool address, fp16 weights, 768-pair routing and float activations:

| | 896x1280 (4 threads) | 1280x896 (4 threads) | serial control |
| --- | --: | --: | --: |
| reference `rockchip_cpu_expert` | 25.96 ms | 26.27 ms | 102.28 ms |
| our `q8_grouped` | **13.40 ms** | 14.54 ms | 52.12 ms |

Serial against parallel is 3.94x, so the pool really ran and 25.96 is a four-thread number. Our kernel
is **1.94x faster than the reference's own function in the same harness on the same data**, so the
6.66 ms warm medians in its ledger are not a property of this code in this environment. The ~2x gap,
and the 194 ms derived from it, are a context difference, not a kernel deficit. What those medians
measure cannot be established from here.

Also worth noting in the same table: our down GEMM is 8 % slower than our own up GEMM (14.54 against
13.40) for identical MACs, while the reference's down is 34 % *faster* than its up (8.91 against
13.46). Whatever favours n=1280, k=896 in their layout is absent from ours, and that asymmetry is the
concrete target.

## The down-shape asymmetry is not the prefetch either

The one concrete difference the shapes suggested was the prefetch guard: with 28 k-blocks, `b + 8 <
blocks` skips the prefetch on the last two groups, so prefetching one group ahead covers six of seven.

| build | up GEMM | down GEMM |
| --- | --: | --: |
| `b + 8` guard (shipped) | **294.80 ms** | **159.80 ms** |
| `b + 4` guard | 304.62 ms | 161.93 ms |

Both regressed about 3 %, so the prefetch distance is not the asymmetry and the shipped form is the
better one. Reverted.

At this point the down GEMM's 1.63x against the reference (14.54 against 8.91) and our own 8 %
up/down asymmetry have each survived every structural hypothesis that can be tested from the source:
loop order, accumulator residency, row tiling, weight format, threading via the splitter and via the
reference's pool, and now prefetch distance. What remains is a per-instruction question, and this host
has no cycle counters available without root (`perf` absent, `perf_event_paranoid=2`).

## Row alignment is not the down-shape asymmetry

The down GEMM's weight row is 28 x 34 = 952 bytes, which is 8 mod 16, while the up GEMM's is
40 x 34 = 1360, which is 0 mod 16. Padding the prefill rows to 960 bytes (the up is already aligned, so
unchanged) tested that directly:

| build | up GEMM | down GEMM |
| --- | --: | --: |
| compact rows (shipped) | **294.80 ms** | **159.80 ms** |
| padded to 16-byte rows | 303.83 ms | 177.44 ms |

The down GEMM is 11 % worse padded and the up GEMM, whose stride did not change, read 303.83 against
294.80, which is the run-to-run band. Reverted.

Every structural hypothesis for the down GEMM's 1.63x has now been measured and excluded: loop order,
accumulator residency, four-row tiling, weight format, threading through the splitter and through the
reference's pool, the verbatim transcription, prefetch distance, and row alignment. What is left needs
per-instruction attribution the harness cannot give without cycle counters.

### The pair-gather explanation was tested and is not it

The reference reads pre-gathered contiguous pair rows (its input tensors are exactly 768 x k), while
this path indexes token rows through `rowmap`. Gathering `x[rowmap]` and passing an identity `rowmap`
made the rows contiguous without touching the kernel:

| build | up GEMM | down GEMM | wall |
| --- | --: | --: | --: |
| shipped | **294.80 ms** | **159.80 ms** | 605.3 ms |
| pair-gathered input | 317.97 ms | 156.99 ms | **42,041 ms** |

The gather itself fell into a slow path (42 s), and with the input contiguous the kernel did not
improve: 317.97 and 156.99, inside the shipped band. So the rowmap indirection is not the 2x, and this
test cannot even be run cheaply in this tree. Reverted.

With the corrected 2x target recorded, the mechanisms excluded are now: weight format, threading
(splitter and pool), loop nest, branch specialisation, accumulator residency, row tiling, prefetch
distance, row alignment, and now activation gather order. None of them is the 2x.

### Column unroll, the last ILP variant

Two output columns per pass, sharing each activation block and giving two independent
sdot->convert->fma chains:

| build | up GEMM (22 calls) | down GEMM (11) | wall |
| --- | --: | --: | --: |
| shipped | **294.80 ms** | **159.80 ms** | 605.3 ms |
| two columns per pass | 1090.95 ms | 557.75 ms | 1795.9 ms |

3.7x worse. The doubled accumulator arrays and weight registers cost far more than the halved
activation loads save, the same failure mode as the twelve-accumulator variant.

## The 3+3 on the standard prompt, and the certification

`bench_dsocr_npu.py --q8-experts --prompt 128 --gen 8 --context 512 --warmups 3 --runs 3`,
`docs/rknpu/results/dsocr-band/report.json`:

| trial | TTFT (ms) |
| --: | --: |
| 1 | 576.8 |
| 2 | 541.3 |
| 3 | 541.7 |
| **median** | **542 ms** |

Band 73.0-78.5 C. The reference was then run at the same protocol, 3 warm-ups + 3 trials on the same
128-token prompt (`ref-dsocr-prefill/run11.log`): **549.73 / 549.39 / 549.67, median 549.67 ms at
64.7 C**.

| | median | band | trials |
| --- | --: | --- | --- |
| ours | **542 ms** | 73.0-78.5 C | 3+3 |
| reference | 549.67 ms | 64.7 C | 3+3 |

**On par.** The 7.7 ms (1.4 %) margin sits inside our own trial spread of 35.5 ms (576.8 / 541.3 /
541.7), so the row is not ahead by the project's rule. Same prompt, same 3+3 protocol, ours 8-14 C
hotter. For the record under the project's stabilisation rule (quote the last trial, discard the
capture one): trials 2-3 are 541.3 / 541.7 against the reference's 549.39 / 549.67, about 8 ms apart
with 0.4 ms spreads on both sides. That reading is not used to claim ahead; the certified verdict is
on par.

The 605.3 ms this row carries in the twelve-row table was measured at 84-85 C, the sweep's own hot
band, and is not the number to certify the row on.

## Pre-registration for the 5-trial comparison

Written before the runs. Protocol: `bench_dsocr_npu --q8-experts --prompt 128 --gen 63 --context 512
--warmups 3 --runs 5` for this tree, and `run_ref --tokens 1 --warmups 3 --runs 5` for the reference,
same 128-token prompt. **Discard trial 1** (capture and first-execution). Compare the median of trials
2-5. Declare **ahead** only if the difference between the two medians exceeds the larger of the two
spreads (max minus min over trials 2-5); otherwise **on par**. Band is recorded for both and must
overlap or the result is void.

## L0 was never behind: the probe re-realized its own input

The verdict in this file said interval 0 was the one layer behind (+10.43 ms against a 0.56 ms spread) and
that its 12.76 ms of non-kernel time was Python graph construction. That was wrong, and the cause was the
probe, not the model.

`bench_llm` builds its prompt as a realized contiguous buffer (`prompt_tensor = Tensor(ids)...contiguous()
.realize()`, with `M619` recording 21-22 ms per call for the lazy form). `dsocr_prefill_layers.py` passed a
lazy `Tensor(...).reshape(1, 128)` that is never realized: `Tensor.contiguous()` then stages it on every
forward, and `_prepare_jit_inputs` realizes that stage. The realize runs `Tensor.export`, which substitutes
the new storage into **every in-scope Tensor** through `_apply_map_to_tensors`, so a 128-element input paid
the same cost as the whole model's bookkeeping.

Same process, same model, same ids, only that difference:

| input | `_prepare_jit_inputs` |
| --- | --: |
| lazy `reshape(1, 128)` | 12.45 / 12.58 / 12.68 / 13.98 ms |
| realized once beforehand | 0.24 / 0.33 / 0.34 / 0.35 ms |

So `_prepare_jit_inputs` is O(live tensors), not O(input). Microbenchmark on a fixed 128-element lazy
input, varying only how many Tensors are alive:

| live Tensors | realize |
| --: | --: |
| 1 | 1.34 ms |
| 251 | 1.63 ms |
| 1001 | 2.94 ms |
| 4001 | 8.33 ms |

It is a tinygrad engine inefficiency (a realize that should cost microseconds walks the process), but it
is caller-avoidable: a JIT input is meant to be a buffer. `M619` fixed it in the harness; this probe and
`dsocr_prologue_calls.py`, `dsocr_prefill_sites.py` and `dsocr_prefill_ledger.py` still passed lazy input
and are now fixed the same way. An engine-side attempt (skip re-realizing an input already realized) does
not work: `tokens.contiguous()` inside `Model.__call__` produces a fresh uop every forward, so there is no
stable key to cache on, and the change was reverted rather than shipped unverified.

With the probe fixed, interval 0 is **1.93 ms (spread 0.36)** instead of 14.11.

## The reference marker, and the table on matched input

The reference column in the earlier table segmented at `CPU:r_toks_320_4_10_32_4` but the artefact behind
it was not stated. That call is the attention scores (`q @ k^T`: 10 heads x 32 x 320, 1.26 ms), once per
layer, 12 occurrences in the prefill cluster - so it is the same boundary this probe uses: the start of the
layer's attention. In cluster `386` of `calls-npu.jsonl.36811` (405 calls, 557.0 ms span) it sits at indices
17, 40, 74, 108, ... 380.

Both sides now use the same input (the reference's 128 tokenizer ids, sha256_16 `afc4bf647d4ab5f3`, first8
`[671, 3980, 294, 270, 20746, 3333, 12600, 418]`, no BOS) and the same boundary:

| interval | covers | reference (ms) | ours (ms) | gap | our spread |
| --: | --- | --: | --: | --: | --: |
| 0 | prologue (embedding + blk 0 attention) | 6.89 | 1.93 | **-4.96** | 0.36 |
| 1 | blk 0 rest + blk 1 head | 24.85 | 8.26 | -16.59 | 0.05 |
| 2 | blk 1 rest + blk 2 head | 37.29 | 48.03 | +10.74 | 0.20 |
| 3 | blk 2 rest + blk 3 head | 37.94 | 48.08 | +10.14 | 0.08 |
| 4 | blk 3 rest + blk 4 head | 37.93 | 47.91 | +9.98 | 0.31 |
| 5 | blk 4 rest + blk 5 head | 38.18 | 48.56 | +10.38 | 0.17 |
| 6 | blk 5 rest + blk 6 head | 37.85 | 47.93 | +10.08 | 0.21 |
| 7 | blk 6 rest + blk 7 head | 38.08 | 47.81 | +9.73 | 0.13 |
| 8 | blk 7 rest + blk 8 head | 38.09 | 47.92 | +9.83 | 0.27 |
| 9 | blk 8 rest + blk 9 head | 37.97 | 47.95 | +9.98 | 0.30 |
| 10 | blk 9 rest + blk 10 head | 37.92 | 48.11 | +10.19 | 0.13 |
| 11 | blk 10 rest + blk 11 head | 38.23 | 48.44 | +10.20 | 0.42 |
| 12 | blk 11 rest + head | 145.79 | 52.33 | **-93.46** | 1.07 |
| **total** | | **557.0** | **543.3** | **-13.7** | |

Ours: 5 trials, wall median 543.3 ms, 75.8 -> 82.2 C, `dsocr-layers-refprompt.json`. Reference: one measured
trial (cluster `386`, `run10.log` TTFT 565.27 ms, 65.6 C), so its column is one sample and carries no spread.

L0 is therefore **4.96 ms ahead**, the opposite of what this file said before the probe was fixed. What
remains behind is uniform and summary-level: each of the ten MoE intervals is +10.1 ms (379.5 against
480.7 over intervals 2-11), which the offsetting head interval (-93.5) more than repays. That is the next
target if this row is ever pushed past parity, and it is a summary-level difference, not a per-layer one:
no single block stands out, which is what a routing or layout difference between two MoE implementations
looks like rather than a defect in one layer.
