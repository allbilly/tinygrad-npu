# The 155.5 ms residual in the Qwen3.5-4B prefill: what it actually is

**Answer.** The residual is real, it is reproducible to 1.4%, and it is **not** model-level Python,
not graph construction, and not dispatch in the sense `execprobe` measured. It is
**`exec_kernel`'s per-program re-resolution of the captured linear**: for each of the 1,006
programs, on every prefill, the executor re-walks the UOp graph, builds transient `Buffer` view
objects and `BufferStorage` records, creates 2 `MMIOInterface` memory maps to read a device signal
that is always already satisfied, and merges six dicts — then throws all of it away and rebuilds it
for the next program. 132.6 ms of the 155.1 ms is inside `exec_kernel` outside the kernel call.

It is addressable: the archive's positional-replay path (`attrib34`) already hits all 1,006 calls
from a pre-bound `(rt, args, gsz, lsz)` tuple and reports `non_program_ms` of 20.4 instead of 154.2.
But it is **not enough on its own** to reach 1.2 s — see [Verdict](#verdict).

## Method, and why the previous attribution missed it

`compare-ours-vs-ref.md` derives 155.5 ms as `prefill wall - sum(program durations)`. A residual is
a quantity, not a cause, and two attempts to name the cause failed for opposite reasons:

| attempt | why it could not see the answer |
| --- | --- |
| `probe_executor.py` (`execprobe`) | its `rewrite` bucket wraps `pm_exec.rewrite`, which **contains** `exec_kernel` and therefore the kernel call. It could only split off the 10.7 us of loop bookkeeping *around* `rewrite`, so the 132 us of Python *inside* it was invisible. |
| `attrib34` replay A/B | the replay removes the cost, but the A/B compared trial 3 (`bare`) against trial 5 (`replay-only`) while the machine was still converging: `bare` 2040.4 → `replay-only` 1895.9. The 144.5 ms "win" is not separable from a 7% convergence drift. |

This probe (`extra/rockchip/prof_prefill.py`) closes that hole by wrapping `exec_kernel` itself, so

```
exec_kernel_python = exec_kernel_total - CPUProgram.__call__
```

is an exact, same-trial subtraction. Everything below is measured in one process:

- 3 warm-ups, then `bare, inst, inst, bare` × 2 rounds (ABBA), so the observer effect is bracketed
  instead of assumed away.
- Exact `perf_counter` timers around each step of a faithful copy of `realize.run_linear`, plus
  `CPUProgram.__call__` (pack / fxn), plus `exec_kernel`.
- A **separate** profile window: 8 more prefills with `py-spy record -f speedscope -r 400`,
  self-attached after load so the 67 s model load does not dominate the samples.

One benchmark process held the NPU for the whole task. `fuser /tmp/rk3588_npu_submit.lock` was empty
beforehand, no `bench_llm` was running, and one process was used throughout.

## Conditions

| item | value |
| --- | --- |
| command | `PARALLEL=0 DEV=CPU:CLANG .venv/bin/python extra/rockchip/prof_prefill.py --ckpt …Qwen3.5-4B-Q8_0.gguf --out docs/rknpu/results/prof` |
| prompt / programs | 128 tokens, 1,006 CPU programs, 355 NPU submits — identical to the 1,402.60 ms baseline |
| config | `thread_split.install()` (same as `bench_threaded`), `--npu` fused INT8 Linear |
| clocks | NPU 1,000,000,000 (min==max), DDR 2,112,000,000, `policy4/6` `performance` @ 2,256,000 — verified immediately before the run |
| temperature | 54.5 °C at start, 71.2 → 73.9 °C across the timed trials |
| prefill wall today | **1,450.4 ms** median of 4 instrumented trials (baseline condition was 1,402.60 at 61.9-64.7 °C) |
| concurrency | one 1-2 s `clang -c` from another session's `check_fused_src.py` landed at 15:23:23, inside the **profile** window only. It cannot move the exact timers (which finished before it), and py-spy traced only this pid (`-p`, no `-s`), so it is a fraction of a second of CPU contention on top of a window already declared +22% perturbed. |

`sanity.json` and `check_fused_src.py` in this directory are **not** from this task; they were left
by the coordinating session and are untouched. The working tree also carried that session's
`PARALLEL_DEQUANT` work in `extra/rockchip/kernels/npu/npu_linear.py`; it defaults to `False` and its serial
branch emits the committed source verbatim (`_fused_source`: `pool is None` → `par_prelude=""`,
`par_dispatch=f"{planes}"`, `par_group=""`), so the fused Linear executed here is the baseline one.

**Deviation from the suggested `bench_threaded.py --quick` shape, stated deliberately.**
`--quick` is a 16-token prompt with no warm-up and is documented as "never quote a
`--quick` number as a measurement". A 16-token graph has different shapes and a different program
mix, so it cannot attribute a 128-token prefill's residual. This probe keeps the same prompt,
`DEV`, `PARALLEL`, `--npu`, checkpoint and `thread_split` config as the baseline, and adds only the
instrumentation — that is the minimum change that answers the question, and it uses the same single
NPU owner.

## The table

Instrumented trials, median of 4 (`wall` 1,451.2 / 1,450.4 / 1,445.5 / 1,450.7 — 0.4% spread).
Milliseconds are measured; the split *within* the `exec_kernel` row is modelled from py-spy sample
proportions applied to that row's measured total (see [Profile](#the-profile)).

| # | consumer | ms | % of 1,402.60 | addressable? |
| --: | --- | --: | --: | --- |
| 1 | CPU program wall — `pack` 3.9 + `fxn` 1,290.7 (includes the 423 ms blocked NPU ioctl) | 1,294.9 | 92.3% | not this row; it is the denominator |
| 2 | `exec_kernel` — UOp graph re-resolution (`UOp.buffer`, `_resolve`, `replace`, `unwrap_multi`, `get_call_arg_uops`, `cached_property`) | 52.0 | 3.7% | **yes** |
| 3 | `exec_kernel` — `Buffer` / `BufferStorage` / memoryview construction (`Buffer.allocate`, `to_mv`, `MMIOInterface`, `Buffer.view`) | 32.5 | 2.3% | **yes** |
| 4 | `exec_kernel` — own bytecode (var_vals dict merges, arg list, `unwrap_multi`/`zip`, `launch_dims`) | 22.1 | 1.6% | **yes** |
| 5 | `track_stats` — `GlobalCounters` + `estimate_uop` + `get_call_kernels` + `sym_infer` | 14.4 | 1.0% | **yes**, by not updating counters on a JIT replay |
| 6 | `Device["CPU"].synchronize()` per program — timeline + error-state `MMIOInterface` re-created to read a signal that is already satisfied | 11.7 | 0.8% | **yes**, and it is a one-line skip |
| 7 | `exec_kernel` remainder / long tail (incl. the `PatternMatcher` match, ≈2.7) | 14.3 | 1.0% | partly |
| 8 | `without_after` + loop residual (outside `rewrite`) | 2.0 | 0.1% | no |
| 9 | outside `run_linear` — `_prepare_jit_inputs` + `CapturedJit` prologue | 5.8 | 0.4% | no |
| | **residual total (= wall − sum(program))** | **154.8** | **11.0%** | ~147 of it |

Per-trial residual: **154.7 / 155.5 / 153.7 / 155.8 ms** — median 155.1, spread 1.4%. Rows 2-7 are
the one exact bucket `rewrite − CPUProgram.__call__` = 132.6 ms, split by py-spy proportions;
adding the three exact buckets (14.4 + 2.0 + 5.8) gives 154.8, which is the identity
`132.6 + 14.4 + 2.0 + 5.8`. The 0.3 ms against the 155.1 median is because each row's median is
taken independently across the four trials.

### Why 155 ms is a fixed cost and does transfer to 1,402.60

The same residual appears at two very different machine states, with the same 1,006 programs:

| source | prefill wall | sum(programs) | residual | config |
| --- | --: | --: | --: | --- |
| `progcost/report.json` `instrumented-b` | 2,549.7 | 2,395.5 | **154.2** | stock path, no `thread_split` |
| this run, 4 trials | 1,450.4 | 1,294.9 | **155.1** | stock path, `thread_split` |

Program time moved 1.85x and the residual did not move. That is the signature of a per-program
Python cost, and it is why the archive's cross-run subtraction (a 2,549.7 ms run's program sum
against the 1,402.60 ms wall) happened to land on the right number despite being an invalid
comparison. One correction to the earlier note: the prefill non-rewrite executor cost is
**16.2 us/program** (0.5 + 14.3 + 1.5), not 10.7 — the 10.7 was a 6,719-call average including
decode, whose shapes are cheaper to estimate.

## The profile

`py-spy record -f speedscope -r 400 -t`: **5,145 samples, 0 errors**, all on the MainThread.
Artifacts: `pyspy-prefill.speedscope.json` (open in speedscope.app) and `prof.folded` (standard
folded stacks for any flame-graph renderer).

py-spy only samples **on-CPU** threads — verified on a toy: 4 s of sleep contributed 0 of 573
samples at 200 Hz — so a share is a share of on-CPU time, not of wall. Its use here is therefore to
*rank and name* what fills the gap; the absolute ms above come from the exact timers.

| check | value |
| --- | --- |
| in-program samples | 4,392 / 5,145 = 85.4% |
| gap samples | 753 / 5,145 = 14.6% |
| gap share implied by the exact timers | 155.1 / 1,450.4 = 10.7% of wall |
| on-CPU total implied by 753 samples at the 400 Hz rate | ~1,060 ms, i.e. ~390 ms blocked (the NPU ioctl) |
| in-program CPU implied | ~907 ms vs **874 ms** measured (`fxn` 1,290.7 − 423.4 blocked + `pack` 3.9) |
| `track_stats` share of the gap | py-spy 7.3% vs exact 9.3% |

The two methods agree within 4% on the in-program CPU time, which is the justification for using
py-spy proportions inside the one bucket (`exec_kernel` Python) that has no exact sub-timer.

Gap samples grouped by the step that owns them (753 total):

| owner | samples | share of gap |
| --- | --: | --: |
| `exec_kernel` | 576 | 76.5% |
| `run_linear` (`track_stats`, pattern match, loop) | 95 | 12.6% |
| `Buffer.__del__` / `deallocate` (`suppress_finalizing`) | 28 | 3.7% |
| `exec_kernel` wrapper's own body | 21 | 2.8% |

**It is not a start-up or a first-prefill effect.** Segmenting the 5,145 samples into the 8 profiled
prefills gives gap-per-prefill of 103 / 77 / 110 / 91 / 90 / 118 / 71 / 93 samples, and the
allocation samples are 26 / 19 / 32 / 23 / 26 / 39 / 22 / 23. Their positions inside each prefill are
flat across all ten deciles (15, 24, 19, 23, 24, 17, 20, 20, 27, 21), matching the in-program
samples (416 … 451). The cost is paid per program, uniformly, on every prefill.

## What worked and what did not

| item | outcome |
| --- | --- |
| `py-spy record -f speedscope -r 400 -p <own pid> -t` | **worked**, 5,145 samples / 0 errors, self-attached after load so the 67 s load does not swamp the profile |
| `py-spy` sharing a denominator with wall | **does not work** — it excludes sleeping threads, so the 423 ms blocked ioctl is not in the sample base. Proportions only. |
| `py-spy` without perturbation | **does not work** — the 8 profiled prefills ran 1,726-2,206 ms (median 1,767.9) against 1,450.4 ms uninstrumented, i.e. **+22%**. That is why no timing number is taken from the profile window. |
| exact `exec_kernel` timer | worked as a design, but the first version accumulated **seconds** into a nanosecond bucket and printed `0.0`. Fixed in `prof_prefill.py`; the aggregate is still `rewrite − CPUProgram.__call__`, which is what the table uses. |
| `PROFILE=1` / `cpu_events` | not needed — py-spy gave a real sampled stack graph, and `PROFILE` inflates CPU-bound kernels. |
| `cProfile` | not used; its absolute times are inflated and proportions were available from py-spy. |
| `--quick` protocol | rejected, see [Conditions](#conditions). |

## Verdict

**Is the 155.5 ms real?** Yes. 155.1 ms median over 4 ABBA-bracketed trials, 1.4% spread, and the
same value at a 1.85x different program time. It is 11.1% of the canonical prefill.

**Is it addressable?** Yes, and the biggest single item is `exec_kernel`'s UOp graph
re-resolution at **52.0 ms**, with `Buffer`/storage construction (32.5) and `exec_kernel`'s own
bytecode (22.1) close behind — 106.6 ms of the 132.6 ms is rebuilding, per program, a resolution the
JIT linear already fixed. All of it is per-call Python with no device interaction, so a pre-bound
replay tuple removes it, and `attrib34` already demonstrates the mechanism hitting 1,006/1,006
calls. `track_stats` (14.4) and the per-program `Device["CPU"].synchronize()` (11.7) are separate,
independently removable items. The floor that cannot be removed is ~8 ms
(`without_after` + loop + JIT input prep).

**Can this row plus lever 1 reach 1,200 ms?** Not this row alone — removing *all* 147 addressable
milliseconds leaves **~1,256 ms**, 56 ms short. The combination can, but the margin is carried by
lever 1, which is modelled, not measured:

| step | ms | basis |
| --- | --: | --- |
| canonical baseline | 1,402.60 | measured |
| − residual, fully removed (155.1 − 8 fixed) | 1,255.6 | measured residual, modelled fix |
| − fused host half parallelised (of 179.7: dequantize 106.7 + quantize ~49; syncs 23.8 unchanged) | 1,138.6 | **modelled** at perfect 4x |
| break-even needed from lever 1 | ≥ 56 | — |

So 1.2 s is plausible **iff** parallelising the fused host half delivers at least 48% of perfect 4x
scaling on its 155.7 ms of quantize + dequantize. That is a modest requirement, but it has never
been measured, and this report does not claim it. Two honest closing notes: the NPU device row is
already at parity (423.5 vs the reference's 428.0) and cannot contribute, and the residual is a
*fixed* cost, so it will not shrink as the kernels get faster — it becomes a larger share of the
prefill, not a smaller one.

## Corrections this measurement implies for other documents

Stated here rather than edited into `compare-ours-vs-ref.md`, which is not mine to rewrite:

1. "it is model-level Python, graph construction and allocation" — **graph construction is refuted**
   (`_TinyJit` does not re-run `forward` on a replay; `python_forward_ms` is 0.0, and `execprobe`
   already showed the wrapper never fires). Allocation is confirmed but is only 32.5 ms.
2. "Directly measured and refuted as a dispatch lever" — correct only for the 10.7 us of
   *loop* bookkeeping. The 132 us of `exec_kernel` Python was never in that measurement, because
   `probe_executor.py`'s `rewrite` bucket contains the kernel call.
3. The row should be labelled **executor re-resolution**, not "model-level Python", and its size is
   155.1 ms, of which ~147 is removable.

## Files

| file | what it is |
| --- | --- |
| `extra/rockchip/prof_prefill.py` | the probe: ABBA trials, exact per-step timers, self-attached py-spy window |
| `extra/rockchip/prof_summarize.py` | speedscope → text buckets + folded stacks; separates in-program from gap samples |
| `docs/rknpu/results/prof/report.json` | every trial, per-name program times, clock and temperature per trial |
| `docs/rknpu/results/prof/run.log` | the run as printed, including the py-spy invocation and its sample count |
| `docs/rknpu/results/prof/pyspy-prefill.speedscope.json` | 5,145-sample profile, 0 errors |
| `docs/rknpu/results/prof/prof.folded` | folded stacks for any flame-graph renderer |
| `docs/rknpu/results/prof/command.txt` | the exact command |
