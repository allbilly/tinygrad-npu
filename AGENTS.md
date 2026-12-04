# Notes

- Run tests with `-n12`: `python -m pytest test/null/test_dtype.py -x -q -n12`
- Typecheck: `python -m mypy tinygrad/`. Lint: `python -m ruff check .`
- Read `./tinygrad/viz/README.md` for profiling and debugging rewrite rules.
- Do not amend commits. Make a new commit if a force push would be needed.
- tinygrad has userspace PCI drivers for AMD and NVIDIA GPUs. Do not insert the kernel modules.

## This checkout

`~/pr/tinygrad` is the only worktree on main. Do not create worktrees or experiment subfolders.

| where | what lives there |
| --- | --- |
| `extra/rockchip/kernels/{cpu,npu}/` | the kernels and plans this port ships, split by target |
| `extra/rockchip/` | entry points (`bench_*.py`, `run_ref.py`, `pinned_table.py`), transforms (`thread_split.py`), timing (`decode_measure.py`), and the one-off probes |
| `tinygrad/runtime/ops_rockchip.py`, `autogen/rockchip.py` | the device and its register map |
| `tinygrad/llm/kernels/replay_c.py` | C emission and segment replay - dispatch, not a kernel |
| `docs/rknpu/` | the written record; results under `results/` |

`~/oNPU`, `~/tinygrad`, `~/tg-decode-all` and the other `~/tg-*` trees are **archives**: read them for
evidence and design, never write to them, never import their trees into this one.

| archive | what it is |
| --- | --- |
| `~/oNPU` | the harness and the recipe: `onpu/worker.py`, `runtime.py`, `app.py`, `rockchip_options.py` |
| `~/tinygrad` | the tree most published rows came from, protocol 3 warm-ups + 10 measured |
| `~/tg-qwen35-pack-signature-fix` | the Qwen3.5 4B/2B rows' tree: `1b2a5db` plus a 4-file dirty patch whose diff sha256 is the real identifier (`7f87f221...`) |
| `~/tg-commit` | the Qwen3-VL 2B row's tree, clean at `1b2a5db` |
| `~/tg-decode-all` | `retime_with_profile.py`'s default - a harness that failed for these models (`complete: false`, `"cycle detected in assign graph"`), not the measured tree |
| `~/vlm-bench` | data only: GGUF checkpoints under `baseline-20261021/` and run logs |

**Reproduce with the recorded command, verbatim.** Every archive run writes its argv to `receipt.json`
(`.command`). A hand-built line that dropped five GDN flags made prefill run eager (35,200 submits
instead of 475) for five runs (`mistake.md` M22). A submit count that differs by more than a few percent
means a different configuration, not a different machine.

Source epochs are partly gone: 26-33 source pins per cohort no longer reproduce, so the command is exact
but the tree it pinned is not on disk. The archive's Qwen3.5 gate is 52-55 C and **fails by being too
cold** (the board idles at 51.8, and its own 0.8B attempt timed out with zero in-band samples): warm the
board into the band before starting, and do not read that timeout as "impossible". Protocols differ per
cohort (3+10, 1+3, 3+3) - always quote the protocol with the number. Per-model detail:
`docs/rknpu/results/repro-paths-{a,b,c}.md`.

## Running

- Interpreter: `~/pr/tinygrad/.venv/bin/python` (3.12, numpy, tinygrad installed editable). No other venv,
  no system python, no `PYTHONPATH`.
- Baseline device: the model runs on the CPU host with every `nn.Linear` offloaded to the NPU GEMM
  (`bench_llm.py --npu`). `DEV=ROCKCHIP` is the NPU device alone; `DEV=CPU` alone is a reference, not the
  baseline.
- Smoke test: `.venv/bin/python extra/rockchip/smoke_matmul.py` must print
  `max_abs_err=0.0000 rel=0.00000`. Run it after any crash.
- Preflight before timing anything: `extra/rockchip/preflight_rk3588.sh` prints GO or NO-GO with the
  reason (clocks, device node, submit lock, orphans, memory, boot-time NPU resets).

## Hazards — read before touching the device

- **One owner.** The device takes `/tmp/rk3588_npu_submit.lock` and opens `/dev/dri/card1`. One NPU
  process at a time.
- **`k <= 4096` is a hard wall for this register recipe.** `m=1, n=2560, k=9216, cores=3` makes
  `DRM_IOCTL_RKNPU_SUBMIT` return `TimeoutError [Errno 110]`, logs `RKNPU: soft reset, num: 6`, and can
  reboot the board: the `banks` formula collapses to its `0x1b` floor at 18 groups
  (`177 - 15*(18-1) = -78`, clamped). `ffn_down` (k=9216) stays split into three K tiles; 323 submits
  per forward is the floor. Do not add a smoke shape above k=4096 and do not run one by hand. The
  reference's measured CBUF wall of 11264 does **not** transfer here: do not raise
  `_int8_supported_depth` above 4096 (`extra/rockchip/kernels/npu/npu_linear.py`).
- **An invalid submit wedges the board, and a wrong pointer is enough.** `probe_kdepth.py` passed a
  device DMA address where the fused C function dereferences a CPU pointer (`w_scale` is read by the CPU,
  the weight by the NPU); the driver logged `RKNPU: soft reset, num: 6` eight times. For every buffer,
  decide CPU address (`buf.addr`) vs device (`buf.dma`) before the call.
- **Reboots are submit correctness, not heat.** Temperature reached 85 C during normal runs without a
  reboot. Cooling matters for timing validity, not stability.
- **After any wedge or reboot: check orphans and the lock before starting again**, and re-pin the clocks
  (a reboot resets all three domains to `ondemand` / 528 MHz / 300 MHz). `fuser /tmp/rk3588_npu_submit.lock`
  and `pgrep -af bench_` first; kill by explicit PID.
- **Memory is a hazard on this host.** The 4B's ~5.5 GiB RSS after packing is not its peak. Release
  cached CPU buffers between linears during packing. The sweep requires 9216 MiB of `MemAvailable`
  before the 4B row; that gate alone does not guarantee enough memory throughout the load.

## Measurement

**Clocks first, before and after.** `cat /sys/class/devfreq/dmc/cur_freq` must be `2112000000` and
`/sys/devices/system/cpu/cpufreq/policy6/scaling_governor` must be `performance`. DDR at 528 MHz is
8.45 GB/s instead of 33.79 - a 4x error that looks like a regression. Pin with
`/home/orangepi/oNPU/scripts/prepare_clocks_rk3588.sh` (root; `sudo -n` does not work here).

**Hold the band across trials.** `--cool-to MAX_C` blocks before every measured trial until the sensor is
at or below the ceiling. Without it a run's own load walks the band upward inside the run and the last
trial pays: qwen35-4b read 1212.9 / 1251.7 / 1402.4 ms at 79.5 -> 83.2 C, a 15.6 % spread that is the
board. With it the same row is 0.1 %.

**Protocol: 3 warm-ups + 3 measured, 128-token prompt, 64 greedy decode tokens.** With 1+3 the first
measured trial is still warming; across nine retimed models the last trial was 6.7-15.7x faster than the
median of three, so a 1+3 median is a first-trial artifact. Quote the stabilized number and say that it is
the stabilized one. Report every trial and the median; never pick a trial post hoc without a
pre-registered stabilization rule.

**An A/B needs an in-process ABBA.** `bench_llm` invocations are separate processes, so comparing two of
them wall-to-wall attributes a thermal ramp to whichever arm ran later. Measured cost of getting this
wrong: `par-dq-3plus3` "regressed" +27.7 ms and `par-dq-big-3plus3` +11.57 ms, both neutral under the fair
method (0.9998x, 0.8 % spread).

- Both arms inside one process, interleaved `A,B,B,A`, temperature read before every trial.
- If the variant is baked into generated source, drop the PROGRAM/PLAN caches between arms.
- Report paired ratios, per-arm spread and the temperature range; a single-arm spread above ~20 %
  invalidates the pair. Reference implementation: `extra/rockchip/ab_fused_host.py`.
- A 3+3 is the right gate for an absolute number and the wrong tool for a comparison.

**Two runs are not a control.** qwen2-05b read 116.6 / 120.5 / 121.7 / **121.2 on the original tree again**
- ~4 % between runs while 0.2 % inside one. A two-run comparison would have "proved" a 3.5 % regression
from a pure file move. Alternate the arms and compare pairs.

**Attribute by ablation, never by multiplication.** Stub one component and diff the total. Do not multiply
a per-call cost by a call count: it assumes the per-call cost is unchanged in-model, which is what keeps
failing. Two cases: "the scan is 0.88 s" was an isolated A/B (in-model 24.5 s, 85 % of prefill, and the
isolated repro ran 4x faster); "~15 ms per Linear launch" was the eager path (the JIT-captured path pays
0.79 ms).

**State the conditions with the number**: eager or JIT-captured, isolated or in-model, clocks pinned or
not, `DEBUG` or clean, warm or cold, which affinity. `DEBUG=2` inflates CPU-bound kernels up to 10x; use it
for names and ordering only, never timing. `PROFILE=1` collects viz events and prints no table here.

**`--quick` is not comparable to a 128-token baseline.** It sets `prompt=16, gen=8, runs=1, warmups=0`:
different prefill shapes (so `thread_split` reports `transforms applied: NONE`), the JIT capture inside
the measured trial (16.1 s where warmed prefill is 1.4 s), and `generated_ids` that cannot match a
128-token run. Only good for "does it crash".

**`generated_ids` is sampled - not a parity gate.** The baseline's own three runs diverge at token 0.

| gate | artifact | deterministic |
| --- | --- | --- |
| model logits | `logits_sha256_16` per trial (`inmodel_program_cost.py`, `results/parity/nosplit`) | yes |
| per-kernel boundary | `extra/rockchip/parity_fused_linear.py` (serial vs pooled emitter, bitwise) | yes |
| generated tokens | `report.json` `generated_ids` | no - smoke only |

**Pin to the A76 cluster.** `decode_measure.pin_big_cores()` runs at import in every harness. Unpinned,
EAS puts the decode thread on cpu0 and the host half is 3.5x slower: 167.3 ms/token at 4-7 against 233.5
at 0-3 with identical 544 us NPU time per submit. A number without `affinity` in `report.json` cannot be
compared.

**One number per quantity.** When a better run replaces an older one, overwrite the statement in place and
delete the old number. Do not leave a retraction footnote - keep at most one line saying why the old path
was rejected. Two values for the same quantity is how analyses fork.

## Reporting

Every measured number goes against the reference tree and RKLLM in the same turn. A number with no
comparison is a reading, not a result.

During optimization the comparison is a class-level table, kept as a file and updated the turn a number
changes, driven by its largest delta:

| class | ours | reference | delta | provenance (which protocol produced each column) |
| --- | --: | --: | --: | --- |

- Same classes, same units, a delta column, provenance per column. Two rows is not a decomposition; a
  per-kernel dump is evidence behind it, never the answer - this tree and the reference share one kernel
  name out of 31 and 36, so per-kernel joins are impossible.
- When two protocols give two totals, the table carries both and says why. Quoting one in place of the
  other is what makes successive answers look like different stories.
- A row stays open until its delta is closed by a paired measurement, not by an isolation benchmark:
  fills at 19.3 -> 4.2 ms moved the wall not at all, and a 27 %-faster attention kernel made decode 9.4 %
  slower.

Split decode into device and host; a blended tok/s hides the part that matters. Report
`decode_npu_ms_per_token` next to the rate and say which part is host. The fused call is a CPU program
(quantize -> sync -> blocking ioctl -> sync -> dequantize), so its wall is not device time: measured over
355 calls, submit 423.5 ms (device, also printed as `0.4s in npu`), dequantize 106.7, syncs 23.8,
quantize ~49. `bench_llm` prints the device part - compare that, not the blended row.

Qwen3.5 4B reference values, so they need not be re-derived. Prefill proxy is `128000 / TTFT(ms)`:

| metric | oNPU | RKLLM | source |
| --- | --: | --: | --- |
| TTFT, 128 tokens | 1263.09 ms | 2068.88 ms | `~/oNPU/benchmark.md:1179` |
| prefill proxy | 101.34 tok/s | 61.87 tok/s | `~/oNPU/benchmark.md:978` |
| decode | 6.48 tok/s | 6.22 tok/s | `~/oNPU/benchmark.md:1179` |
| decode step | 154.22 ms | - | 138.66 + 14.95 + 0.61 |
| - device | 138.66 ms | - | `~/oNPU/benchmark.md:1392` |
| - CPU kernels | 14.95 ms | - | `~/oNPU/benchmark.md:1392` |
| - copies / sync | 0.61 ms | - | `~/oNPU/benchmark.md:1392` |

State the clock basis every time, because it decides which way the gap moves:

| | clocks |
| --- | --- |
| ours | pinned: NPU 1 GHz, DDR 2112 MHz, CPU6 2256000 |
| oNPU ref | adaptive governors, no sudo tuning (`benchmark.md:1329`) |
| RKLLM | published at maximum clocks |

A reference running at adaptive clocks and still winning means our gap is understated.

## Method - copy `metal_kernels`, do not invent one

`https://github.com/allbilly/metal_kernels` is the working method for this class of problem. Its rules,
in order:

1. **Profile the reference engines first**, before any change. Here: run `~/oNPU` on the model under
   study and diff its call path against ours, rather than searching for wins by local measurement.
2. **Compute speed-of-light from measured bandwidth and quote the percentage.** Ours is
   `4.2 GB/token / 33.79 GB/s = 124 ms -> 8.04 tok/s`; at 1.51 we are 19 % of SOL, which says the gap is
   not the matmul before any kernel work.
3. **Paired A/B in ABBA rounds**, comparing cross-engine pairs as ratios, because the ratio cancels
   thermal and DVFS drift.
4. **Report wins as pair counts** ("9/10"), not medians. A median hides a configuration that wins half
   the time.
5. **Ablate to find the cause, then fix the route, not the kernel.** Its oMLX prefill was 4.4 % behind
   and the cause was the attention route: gating it off measured +5.6 %, 10/10.
6. **Name the existing entry point and say why it cannot be used, before building anything.** Four of
   this project's mistakes were building a thing that already existed. If you cannot name the entry
   point, you have not looked.
7. **Retract invalid measurements explicitly** in the document rather than quietly superseding them.

The failure this prevents: writing a kernel to fix a cause that was never located - a fused per-Linear
kernel was built before ablation showed the scan was 85 % of prefill.

## Code and repository hygiene

- A model's import of a kernel module is identity-sensitive: `attn_native` and
  `extra.rockchip.kernels.cpu.attn_native` (or the old `extra.rockchip.attn_native`) are different module
  objects, and a toggle flipped on one is invisible to the model (`mistake.md` M103). After any move,
  rewrite bare names, dotted paths and `importlib` strings together, then grep that the old path is gone.
  These imports often sit inside `try/except ImportError` fallbacks, so a stale path degrades silently
  instead of failing.
- No config flags: derive config or use a module constant with the measurement in a comment.
- Results JSON is gitignored (`.gitignore:73`). A document that cites a `report.json` must either commit
  it with `git add -f` or name the command that regenerates it; do not leave a table whose provenance
  cannot be read.
- A sweep must write a full per-row log. A `grep` in the pipe buffers, so a crash loses the stage: the
  qwen35-4b row rebooted the board once and left no report and no trial line.

## Tooling

- `.venv/bin/py-spy` 0.4.3 records real flame graphs with `record -f speedscope -o out.json -- <cmd>`,
  which launches the child itself. `ptrace_scope` is absent on this kernel, so same-user tracing works.
- `perf` is not installed and `perf_event_paranoid` is 2; hardware sampling needs root.
- REA `flameox` is not in `rea-agents` 6.7.0 (the newest for Node 24.12.0) and 6.8+ needs Node >= 24.22.1.
  Do not upgrade Node: `nvm alias default 24` would repoint PATH away from `v24.12.0/bin`, where `dsh`
  and `dst` live.
- `cProfile` is for proportions only (absolute times inflated); direct timers for exact milliseconds.
- `extra/rockchip/bench_llm.py` writes `report.json`; `pinned_table.py` reads one `report.json` per row
  (`--fresh --prefix <p>` judges one sweep alone).

## Writing

- Fix table spacing so columns read in plain text.
- **Never use a date in a filename under `docs/rknpu/`.** Name a document by what it contains
  (`reference-qwen35-4b.md`, `decode-rea.md`), not by when it was written. Two dated copies of one
  subject become two answers.
- Keep changes as an uncommitted working-tree diff unless asked to commit. When asked: small, focused,
  one subject per commit, no amends.

## Opencode

- Interactive session: plan, do not run tasks without approval.
- Goal session: do the work with the suggested actions, do not ask questions - except deleting non-cache
  files, which needs explicit approval.
- Subagents are available for teammates and roles; all documentation-review work goes to a subagent.
