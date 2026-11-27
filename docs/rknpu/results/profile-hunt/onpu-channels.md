# Every channel by which the oNPU reference can emit per-kernel timing

Read-only research. Scope: `~/pr/tinygrad` (ours), `~/tinygrad` (the tree the reference rows were
measured from), `~/oNPU` (the reference harness and recipe), and `/home/orangepi/vlm-bench` (data).

Every claim below cites `file:line`. Nothing here was executed.

**Path note, verified by `find`/`ls` (important for reading the citations):**
- `~/tinygrad/tinygrad/llm/kernels/{rockchip.py, rockchip_replay.py (626 lines), rockchip_gpt2_decode.py,
  rockchip_decode.py, rockchip_shared_pool.py, rockchip_vision_pipeline.py}` and
  `~/tinygrad/extra/rockchip/benchmark_inference.py` exist **only** in `~/tinygrad` (the tree the
  reference rows were measured from). Verified by `ls` of the same six paths in both trees: all ABSENT
  under `~/pr/tinygrad`, all PRESENT under `~/tinygrad`.
- `~/pr/tinygrad` (**ours**) has **no** `tinygrad/llm/kernels/rockchip.py`, **no**
  `rockchip_gpt2_decode.py`, **no** `DecodeLoop`, and **no** `extra/rockchip/benchmark_inference.py`.
  Its `tinygrad/llm/kernels/rockchip_replay.py` is a **different, 1040-line** file: `NativeReplay`
  profiling switch is at `:428` and the `ONPU_REPLAY_CALLS_OUT` write at `:974`, and it has **one**
  `profile_ns` accumulation site (`:964`) with no scalar-decode counterpart.
- The Gemma4 decode path under study runs in `~/tinygrad` through `~/.venv/bin/python -m onpu.worker`
  (`run_ref.py:23` `BACKEND = ~/tinygrad`, `:98-99`). So the executing code is `~/tinygrad`'s; the
  `~/pr/tinygrad` copy is not the one that ran.

Unless a citation is explicitly prefixed `~/pr/tinygrad/`, `~/oNPU/` or `~/vlm-bench/`, a bare
`rockchip.py:N` / `rockchip_replay.py:N` / `rockchip_gpt2_decode.py:N` / `benchmark_inference.py:N`
means **`~/tinygrad/tinygrad/llm/kernels/…`** for the first three and
**`~/tinygrad/extra/rockchip/benchmark_inference.py`** for the last.

---

## 1. When `NativeReplay` is constructed, and whether Gemma4 satisfies it

### The construction site

`NativeReplay` is only ever built from `RockchipCapturedJit.__call__`:

```
rockchip_replay.py:606  def __call__(self, input_uops, var_vals):
rockchip_replay.py:607    if DEBUG>=2 or PROFILE or self.reason is not None: return super().__call__(...)   # bail-out
rockchip_replay.py:608    warming = not self.warmed
rockchip_replay.py:609    if warming: result = super().__call__(...)                                         # 1st call: eager
rockchip_replay.py:613    if self.native is not None and not self.native.valid(concrete): self.native = None
rockchip_replay.py:615      try: self.native = NativeReplay(self.linear,concrete,var_vals,self.cleaner)
rockchip_replay.py:616      except (UnsupportedReplay,KeyError,AssertionError) as exc:
rockchip_replay.py:617        self.reason = str(exc)                                                            # gives up permanently
```

So the guard, in full, is four conjunctive conditions:

1. **`RockchipCapturedJit` must wrap the jit.** `rockchip.py:771-789`:
   ```
   rockchip.py:771  if native_replay and getattr(selected,'captured',None) is not None:
   rockchip.py:773    if not isinstance(selected.captured,RockchipCapturedJit):
   rockchip.py:789      selected.captured = RockchipCapturedJit(selected.captured,cleaner,program_transform=transform)
   ```
   `native_replay` is a `configure()` keyword (`rockchip.py:386`), passed from the CLI
   `--native-replay` (`benchmark_inference.py:67`).
2. **Not `DEBUG>=2`, not `PROFILE`, and no prior refusal** — `rockchip_replay.py:607`.
3. **The 2nd+ call.** The first call is eager warming (`:608-611`); the replay is built on the
   following call (`:614-615`).
4. **`NativeReplay.__init__` must not raise `UnsupportedReplay`** — `rockchip_replay.py:136`
   (`non-CPU inputs`), `:148-149` (`no NPU work`), `:183` (`non-call graph entry`), `:189`
   (`unsupported call body`), `:200` (`no prepared NPU work`), `:201` (`mutable matrix weights`).

In other words: **constructing `NativeReplay` requires only that the configured phase jit be
wrapped in `RockchipCapturedJit` and that the capture contain prepared NPU work.** There is no
model-family guard in `NativeReplay` itself.

### Does Gemma4 satisfy it? — YES, measured, and it was already done

The Gemma4 recipe sets `scalar_decode_loop: true` (`~/oNPU/onpu/rockchip_options.py:122`), and that
jit is what `benchmark_inference` registers as the decode phase:

```
benchmark_inference.py:287-289  if args.scalar_decode_loop: scalar_jit = prepare_scalar_decode(model)
benchmark_inference.py:292-293  jits = {'prefill':..., 'decode': scalar_jit if scalar_jit is not None else model.greedy_rollout_jit}
```

`prepare_scalar_decode` builds `TinyJit(step)` and stores it as `model.greedy_scalar_jit`
(`rockchip_decode.py:9-15`), which `in_phase` wraps as a **decode** phase — `greedy_scalar_jit` is in
the `('decode','greedy_scalar_jit')` entry of the loop at `rockchip.py:797-801`. The wrap is applied
at `rockchip.py:771-789`, and the `RockchipCapturedJit` is what `ScalarDecoder` reaches through
`self.captured` (`rockchip_decode.py:23-24`), then `DecodeLoop(self, ...)` (`:53`).

`DecodeLoop.__init__` asserts `self.native is not None` (`rockchip_gpt2_decode.py:20-21`), so its
existence is direct proof a `NativeReplay` was built on that Gemma4 decode jit.

Measured confirmation, in a Gemma4 artefact:

| artefact | field | value |
| --- | --- | --- |
| `.../gemma4-packed-profile-20261104-v1/results/profile.json` | `scalar_decode_loop.tokens` | `312` |
| same | `native_execution.decode.runs` | `312` |
| same | `native_execution.decode.reason` | `null` |
| same | `captured_calls.decode` | `{PROGRAM:CPU:1823, STORE:CPU:277, PROGRAM:ROCKCHIP:277, STORE:ROCKCHIP:277}` |
| same | `placement.cpu_exact_rows` | `true` |

312 decode replays = 312 tokens from the scalar loop, so the decode `NativeReplay` ran once per
token and never refused. The same is true of `gemma4-runtime-profile-20261104-v1` and
`gemma4-side-querynorm-profile-20261104-v1` (both `runs: 312`, `reason: null`).

**Correction to a claim already in the docs.** `docs/rknpu/results/supported-models.md:454-457`
states *"oNPU's per-call dump does not fire on the Gemma4 path … the Gemma4 decode wraps a
`RockchipCapturedJit` and never builds a `NativeReplay`"*. The first clause is true (§2, §4 below);
the second clause is false — `runs: 312` in the Gemma4 profile artefacts above is `NativeReplay`
executions. The `RockchipCapturedJit` wrapper is the **precondition** for `NativeReplay`, not a
barrier to it (`rockchip_replay.py:615`).

Note `shared_host_pool` and `fused_gelu_ffn_blocks` are **not** needed for this. The Gemma4 profile
runs above report `shared_host_pool: false` and `fused_gelu_ffn_blocks: 0` (`gemma4-packed-profile`…
`profile.json`, `placement`). They were run with the flags `--scalar-decode-loop --cpu-exact-rows
--fused-gelu-ffn` (staged `build_command.py:6`) and environment `ONPU_REPLAY_PROFILE='1'`
(`build_command.py:10`).

---

## 2. Channel table

Legend for "fires": whether that channel produces per-op timing for a **Gemma4 decode** under the
configuration recorded in the artefacts above.

| # | channel | file:line | what it emits | fires for Gemma4 decode? |
| --: | --- | --- | --- | --- |
| 1 | `ONPU_REPLAY_PROFILE` (env, read in `NativeReplay.__init__`) | `~/tinygrad/tinygrad/llm/kernels/rockchip_replay.py:175` (`self.profiling = bool(getenv('ONPU_REPLAY_PROFILE',0))`); instrumentation at `:195-199`, `:208-209` | turns on `now()` around every replay statement, filling `stats[i+2]` per call. **Emits nothing by itself** (see #2). | **Enables the counters: YES.** It is the switch `profile_ns`/`profile_counts` require. But alone it prints nothing. |
| 2 | `NativeReplay.profile_ns` / `profile_counts` accumulation | `~/tinygrad/tinygrad/llm/kernels/rockchip_replay.py:572-575` | `self.profile_ns[label] += stats[i+2]`; `self.profile_counts[label] += 1`. In-memory only. | **Accumulates: YES** for the non-scalar path. |
| 2b | same accumulation via `DecodeLoop` | `~/tinygrad/tinygrad/llm/kernels/rockchip_gpt2_decode.py:78-81` (`n.profile_ns[label] += stats[i+2]`; `n.profile_counts[label] += executed`) | The **scalar-decode** path's per-token accumulation into the same `native.profile_ns`. | **YES** — this is the path Gemma4 takes (`rockchip_decode.py:49-54`). |
| 3 | `ONPU_REPLAY_CALLS_OUT` (env, per-call JSONL) | `~/tinygrad/tinygrad/llm/kernels/rockchip_replay.py:580-583` | one line per replay call: `{"calls":[[label,stats[i+2]],...]}` | **NO.** It is read **only** inside `NativeReplay.__call__` (`:580`). The scalar decode never enters `NativeReplay.__call__` — it calls the C `gpt2_decode_loop` directly (`rockchip_gpt2_decode.py:59`) and accumulates from `stats` at `:78-81`. `DecodeLoop` has no `CALLS_OUT` write. This is why `run_ref.py --profile` produced no file. |
| 4 | `ONPU_REPLAY_PROFILE_OUT` (env, cumulative JSONL) | **absent from `~/tinygrad`** — `grep -rn PROFILE_OUT ~/tinygrad/tinygrad` returns nothing. Exists only in patch trees: `~/oNPU/patches/tg-decode-all-20261109/rockchip_replay.py:580`, `~/oNPU/patches/tg-decode-all-20261110-session2/tinygrad/llm/kernels/rockchip_replay.py:580`, `~/oNPU/patches/tg-main-tree-20261110-commits/...patch:2230` | `{"labels":…,"ns":…,"counts":…,"submits":…,"tasks":…}` per call | **NO** — same placement constraint as #3 (inside `NativeReplay.__call__`), and it does not exist in the tree the reference rows were measured from. |
| 5 | `report['native_execution'][phase]['profile']` (report key) | `~/tinygrad/extra/rockchip/benchmark_inference.py:432-438` (**`~/pr/tinygrad` has no `extra/rockchip/benchmark_inference.py`** — verified absent) | per-phase list of `{"name", "ms", "calls"}` read from `jit.captured.native.profile_ns.most_common()` (`:436-437`) | **YES.** With `--scalar-decode-loop`, `jits['decode']` is `scalar_jit` (`:293`), so `jit.captured.native` is the decode `NativeReplay` and its `profile_ns` was filled by `DecodeLoop` (`gpt2_decode.py:78-81`). This is the artefact described in §3. |
| 6 | `captured_calls` (report key) | `benchmark_inference.py:430-431` | `{phase: Counter(f'{op}:{device}' for call in jit.captured.linear.src)}` — device-level call counts, **no times** | Fires, but emits **no per-op timing** — counts by device only. |
| 7 | `report['scalar_decode_loop']` | `benchmark_inference.py:427-429` | `{"batch": …, "tokens": decoder.loop.tokens}` | Fires (token count only). Not per-op. |
| 8 | `prepare_scalar_decode` ingress | `rockchip_decode.py:9-15` | wraps `TinyJit(step)`; no timing | n/a |
| 9 | `DecodeLoop` counters `stats[j]` | `~/tinygrad/tinygrad/llm/kernels/rockchip_gpt2_decode.py:25-33`, `:54-61` | `stat_count = 2+len(n.calls) if n.profiling else 2` (`:25`); accumulates `current[j]` per token (`:33`) into `stats` | Fires; **in-process only** — `stats` are added to `n.submit_count`/`n.task_count` (`:60-61`) and `profile_ns` (`:78-81`). Never serialised. |
| 10 | worker `done` event metrics | `~/oNPU/onpu/worker.py:1012-1030` | `prompt_tokens, cached_tokens, completion_tokens, ttft_ms, total_seconds, decode_tps, first_token_ms, decode_timing_basis, prefill_tps, device, allocated_bytes, generation_mode, speculation_routing` (`:1012-1021`); `npu_submissions` (`:1025`); optional `speculation` (`:1023`), vision timings (`:1026-1029`) | **NO per-op fields.** Only `npu_submissions` is NPU-related, and it is a count (`Device["ROCKCHIP"].submit_count - npu_before`, `:1025`). |
| 11 | `/api/status` → `last_metrics` | `~/oNPU/onpu/runtime.py:188-190` stores `{**event["metrics"], "id", "model", "profile", "context", "created", "model_path"}`; served at `runtime.py:335` (`"last_metrics": self.last_metrics`) via `app.py:193-199` | the same dict as #10, plus session metadata. `"profile"` is the **ONPU profile name** (e.g. `"ROCKCHIP"`), not a kernel profile — see `runtime.py:188` `"profile": self.profile` and the sample in `~/oNPU/docs/benchmark-gemma-attention-profile-verification-v1.json` `…runtime.last_metrics.profile = "CL"`. | **NO.** Confirmed key list of a real `last_metrics`: `prompt_tokens, cached_tokens, completion_tokens, ttft_ms, total_seconds, decode_tps, prefill_tps, device, allocated_bytes, generation_mode, speculation_routing, id, model, profile, context, created, model_path` — the same as #10. |
| 12 | `/api/metrics` | `~/oNPU/onpu/app.py:418-420` (`return {"metrics": store.list("metrics", 200)}`) | the last 200 stored `metrics` records (same schema as #10) | **NO.** No per-op field is stored (`runtime.py:190` stores `self.last_metrics`, built from `done`'s metrics at `:188`). |
| 13 | `/api/logs` | `~/oNPU/onpu/app.py:201-203` (`{"lines": list(runtime.logs)}`) | stderr/stdout text lines (`runtime.py:205-207`) | **NO** by construction. Would only echo something that was already printed. |
| 14 | `rockchip_vision_pipeline.statistics()` → `kernels_ms` | `/home/orangepi/tinygrad/tinygrad/llm/kernels/rockchip_vision_pipeline.py:160-172` (reading `native.profile_ns` at `:166`) — **I read this file at the `~/tinygrad` path, not `~/pr/tinygrad`; `ls ~/pr/tinygrad/tinygrad/llm/kernels/` shows no `rockchip_vision_pipeline.py`, so the `~/pr/tinygrad/` prefix in an earlier draft of this row was wrong** | per-label `ms` for the **vision** stages | **NO.** It reads `stage.jit.captured.native` for the *vision* pipeline stages only (`:161-167`); the baseline device is the text decoder. The only consumer of `profile_ns` in `~/pr/tinygrad` (`grep -rn profile_ns ~/pr/tinygrad/tinygrad` → this one site plus the accumulators). |
| 15 | recipe `ONPU_REPLAY_PROFILE` value | `~/oNPU/onpu/rockchip_options.py:145` (large/Qwen35 branch), `:183` (Gemma3N branch) — **the Gemma4 branch `:127-171` sets `"ONPU_REPLAY_PROFILE": "0"` at `:145`** | forces the profiler **off** when the worker adopts the recipe | **BLOCKS it, for the worker path.** `~/oNPU/onpu/worker.py:326` `os.environ.update(required_environment)` overwrites any inherited `ONPU_REPLAY_PROFILE=1` with the recipe's `"0"`. Guard `:323-325` raises only if the recipe is already pinned via `ONPU_CPU_INT8_CHECKPOINT`, so a plain inherited `1` is silently overwritten. |
| 16 | `run_ref.py --profile` | `/home/orangepi/pr/tinygrad/extra/rockchip/run_ref.py:90-97` | sets `ONPU_REPLAY_PROFILE=1` (`:95`) and `ONPU_REPLAY_CALLS_OUT` (`:96`) before launching `python -m onpu.worker` (`:99-100`) | **NO — two independent blocks.** (a) `worker.py:326` overwrites `ONPU_REPLAY_PROFILE` back to `0` for Gemma4 (`rockchip_options.py:145`). (b) Even with profiling on, the scalar decode never reaches `NativeReplay.__call__`, so `CALLS_OUT` (`:580`) never executes. This is why no `ref-calls.jsonl` exists (`~/pr/tinygrad/docs/rknpu/results/ref-calls.jsonl` is absent). |
| 17 | `summarize_ref_calls.py` | `/home/orangepi/pr/tinygrad/extra/rockchip/summarize_ref_calls.py:1-57` | aggregates a `CALLS_OUT` JSONL into per-label totals (`:42-44`) | **NO** — it is a reader of #3 and has nothing to read. |
| 18 | `ref_call_rollup.py` | `/home/orangepi/pr/tinygrad/extra/rockchip/ref_call_rollup.py:1-48` | rolls up `CALLS_OUT` into the 4 classes | **NO** — same reason as #17. |
| 19 | `ref_kernel_profile.py` (CPUProgram `__call__` timing) | `/home/orangepi/pr/tinygrad/extra/rockchip/ref_kernel_profile.py:94-110` (`stats` keyed by `CPUProgram` name), `:128-139` (`bi.observe`) | per-`CPUProgram` `{calls, ms}` between `observe('begin')` and `observe('first')` | **NO for Gemma4 decode as written**: it measures only the **prefill** window (`begin`..`first`, `:128-138`) and is hardwired to the Qwen3.5 4B checkpoint (`:33`, `:36`, `TREE` at `:32`). Decode is not in its window. The mechanism (monkey-patching `CPUProgram.__call__`) is not model-specific and would fire on any model, but this script's scope excludes decode. |
| 20 | `attr_by_name.py`/`attr-by-name` ledger | `/home/orangepi/pr/tinygrad/extra/rockchip/attr_by_name.py:1-25` (docstring: `MAX_CALLS_PER_SEG = 1`, `RC.COLLECT_STATS`) | in-model per-kernel `by_name` | Fires only **for our tree** — it instruments our replay C (`RC = replay_c`, `:20`), not the reference. Produces our Gemma4 decode ledger (§3), not the reference's. |

### The `~/pr/tinygrad` copy of the replay has the same two switches at different lines

`grep -n "ONPU_REPLAY_CALLS_OUT\|self.profiling = bool" ~/pr/tinygrad/tinygrad/llm/kernels/rockchip_replay.py`
gives `:428` (`self.profiling`) and `:974` (`ONPU_REPLAY_CALLS_OUT`); `:964` is its only `profile_ns`
accumulation. It has no `DecodeLoop`, no `rockchip_gpt2_decode.py`, and no scalar decode path in the
file. So a fix to *this* file's line numbers would not affect the reference (which runs `~/tinygrad`),
and a fix to *this* file's scalar-decode behaviour is moot because the scalar loop is not in it.

### Which env/CLI switches exist, in total

Searched `~/pr/tinygrad`, `~/tinygrad`, `~/oNPU` for `ONPU_REPLAY_PROFILE`, `ONPU_REPLAY_CALLS_OUT`,
`ONPU_REPLAY_PROFILE_OUT`, `profile_ns`, `profile_counts`, `last_metrics`, `/api/metrics`,
`perf`, `trace`, `census`:

- **`ONPU_REPLAY_PROFILE`** — `rockchip_replay.py:175` (only read site in `~/tinygrad` and
  `~/pr/tinygrad`); recipe off-switches at `~/oNPU/onpu/rockchip_options.py:145,183`.
- **`ONPU_REPLAY_CALLS_OUT`** — `~/tinygrad/tinygrad/llm/kernels/rockchip_replay.py:580` (only read site in `~/tinygrad`; `~/pr/tinygrad/.../rockchip_replay.py:974` in our copy).
- **`ONPU_REPLAY_PROFILE_OUT`** — **not in `~/tinygrad` at all**; only in `~/oNPU/patches/…` (three copies).
- **`last_metrics`** — `~/oNPU/onpu/runtime.py:42,188,190,335`; `~/oNPU/onpu/static/app.js:92`
  (the web UI reads `status.runtime.last_metrics`).
- **`/api/metrics`** — `~/oNPU/onpu/app.py:418-420`.
- No switch named `perf`, `trace` or `census` exists in the reference's on-Opus code for per-op
  timing. `census` appears only as our tooling (`~/pr/tinygrad/extra/rockchip/census_model.py`), which
  instruments our tree.
- `PROFILE` (tinygrad's own `PROFILE=1`) is explicitly excluded by `rockchip_replay.py:607`
  (`if DEBUG>=2 or PROFILE … return super().__call__(…)`) — turning it on **disables** native replay
  rather than enabling per-op timing.

---

## 3. Existing per-kernel / per-op artefacts

### 3a. For the reference (oNPU) on Gemma4 — YES, they exist

These are **reference-engine, Gemma4, per-kernel** decode breakdowns. They are the `native_execution`→
`profile` output of #5, transcribed into `~/oNPU/docs`.

| path | keys carrying per-kernel data | model |
| --- | --- | --- |
| `~/oNPU/docs/benchmark-gemma4-current-profile-20261104.json` | `phase_profile.prefill.profile` (55 rows), **`phase_profile.decode.profile` (42 rows)** each `{name, ms, calls}` | Gemma4-E2B, sha `bb145c0e…` |
| `~/oNPU/docs/benchmark-gemma4-runtime-profile-20261104.json` | **`decode_ms_per_step`** (42 name→ms), `prefill_ms_per_request` (50) | Gemma4-E2B |
| `~/oNPU/docs/benchmark-gemma4-packed-profile-20261104.json` | **`decode_ms_per_step`** (41), `prefill_ms_per_request` (48) | Gemma4-E2B |
| `~/oNPU/docs/benchmark-gemma4-side-querynorm-profile-20261104.json` | **`decode_ms_per_step`** (41), `prefill_ms_per_request` (48) | Gemma4-E2B |

Raw reports feeding these (also present, 110-114 KB each):

| path | keys |
| --- | --- |
| `~/vlm-bench/baseline-20261021/main-task-20261023/gemma4-current-profile-20261104-v1/results/profile.json` | `native_execution.decode.profile` (42), `native_execution.decode.runs = 312`, `captured_calls`, `placement`, `scalar_decode_loop` |
| `…/gemma4-runtime-profile-20261104-v1/results/profile.json` | same shape; `decode.runs = 312` |
| `…/gemma4-packed-profile-20261104-v1/results/profile.json` | same; `decode.runs = 312`, `reason: null`, `shared_host_pool: false`, `cpu_exact_rows: true` |
| `…/gemma4-side-querynorm-profile-20261104-v1/results/profile.json` | same; `decode.runs = 312` |

Top of the Gemma4 reference **decode** profile (`benchmark-gemma4-current-profile-20261104.json`,
`phase_profile.decode.profile`), for orientation only — not a result of this task:

| kernel | ms (2 measured reqs, 126 decode steps) | calls |
| --- | --: | --: |
| `ROCKCHIP:rockchip_int8_1_24576_1536` | 4897.70 | 3780 |
| `ROCKCHIP:rockchip_int8_1_1536_4096` | 2699.11 | 10332 |
| `ROCKCHIP:rockchip_int8_1_12288_1536` | 1202.28 | 1890 |
| `CPU:rockchip_cpu_attention` | 993.82 | 4410 |
| `ROCKCHIP:rockchip_int8_1_1536_2048` | 763.52 | 5418 |
| `CPU:rockchip_cpu_gelu_gate` | 580.77 | 4410 |

Caveats these files state themselves:
- `benchmark-gemma4-current-profile-20261104.json` `status`: *"complete native diagnostic; not
  unprofiled comparison"*; `workload`: 3 warm-ups + **2** measured.
- The same file's `profile_scope` (in the raw report): *"Counters cleared before measured request 0;
  two measured requests, warmups excluded."*
- `benchmark-gemma4-packed-profile-20261104.json` `scope`: *"Diagnostic native profiling… Not speed or
  API measurement."*
- These profiles were taken **without** `ONPU_SHARED_HOST_POOL` and with `fused_gelu_ffn_blocks: 0`;
  the current Gemma4 recipe (`rockchip_options.py:107-171`) sets `ONPU_SHARED_HOST_POOL: "1"` and
  `sdk_gelu_prefill: true`. So the kernel *names* in these artefacts reflect the 2026-11-04 placement,
  not the current recipe's.

### 3b. For the reference on **other** models — the artefacts the previous session referenced

| path | keys | model — **not Gemma4** |
| --- | --- | --- |
| `~/pr/tinygrad/docs/rknpu/results/ref-profile/report.json` | `native_execution.decode.profile` (39 rows), `native_execution.decode.runs = 46` | **Qwen3.5-4B** (`checkpoint: …/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf`, sha `10cc391b…`) |
| `~/pr/tinygrad/docs/rknpu/results/decode-kernels-*/capture.json` (16 dirs) | `rows[]`, `class_ms`, `conditions.checkpoint_sha256`, `wall` | **Qwen3.5-4B** (`conditions.checkpoint_sha256 = 10cc391b…`) |
| `~/pr/tinygrad/docs/rknpu/results/ref-kernels/kernel-profile.json` | `fastest_prefill.kernels` — **empty `{}` for trials 3,4**; `checkpoint_sha256 = 10cc391b…` | **Qwen3.5-4B** |
| `~/pr/tinygrad/docs/rknpu/results/ref-kernels/counts.txt`, `per-call.md`, `FINDINGS.md` | `counts` per kernel (`1695 calls`, 34 distinct) | **Qwen3.5-4B** (see `FINDINGS.md` "plan 0 = decode") |
| `~/pr/tinygrad/docs/rknpu/results/ref-kernels-all/ALL-49-KERNELS.md` | 49 prefill kernels | **Qwen3.5-4B** |
| `~/pr/tinygrad/docs/rknpu/results/ref-calls-count1.jsonl` | `{"calls":[[label,ns],…]}` (18 lines) | **Qwen3.5-4B**-era; `CALLS_OUT` format (#3) |

**There is no `decode-kernels-*` or `ref-kernels` equivalent for Gemma4 under `~/pr/tinygrad/docs`** —
those are all Qwen3.5-4B. The Gemma4 equivalents live in `~/oNPU/docs` and `~/vlm-bench/…/results`
(§3a).

### 3c. For our tree — Gemma4 per-kernel decode ledger (ours, not the reference)

| path | keys |
| --- | --- |
| `~/pr/tinygrad/docs/rknpu/results/attr-by-name/gemma4-decode-current.json` | `by_name` (37 kernels → `{ms, calls}`), `total_by_name_ms = 124.01`, `wall_ms = 151.31`, `outside_run_linear_ms`, `fused_linear_ms`, `non_linear_ms` |
| `~/pr/tinygrad/docs/rknpu/results/attr-by-name/inmodel_by_name_gemma4.json` | same schema |

Produced by `attr_by_name.py` against our replay C (`attr_by_name.py:15-20`), not the reference.

Other Gemma4 reports in our tree (`results/gemma4-current`, `gemma4-dbg`, `gemma4-e2b`,
`gemma4-e2b-final`, `gemma4-e2b-fused`, `gemma4-e2b-decsplit`, …) carry only aggregate fields
(`median_decode_tokens_per_second`, `npu_submits`, `decode_npu_ms_per_token`, clocks, temperatures) —
no per-kernel rows (verified: `gemma4-e2b-decsplit/report.json` key list has no `by_name`,
`profile`, `rows` or `native_execution`).

### 3d. Other model families with a reference per-kernel artefacts (context)

- `~/oNPU/docs/benchmark-gemma3n-host-kernels-20261103.json`, `benchmark-gemma3n-*` — Gemma3n per-kernel rows
  exist too, but for the **Gemma3n** checkpoint (`7cdd95b2…`), not Gemma4.
- `~/pr/tinygrad/docs/rknpu/results/ref-phase2/report.json` — Qwen3.5-4B prefill.

---

## 4. The server (`python -m onpu`, :8080) — no per-op route

Every route in `~/oNPU/onpu/app.py`:

| route | line | per-op timing? |
| --- | --: | --- |
| `/health` | `:170` | no |
| `/` | `:174` | no |
| `/api/login`, `/api/logout` | `:178`, `:187` | no |
| `/api/status` | `:193-199` | **no** — `runtime.status()` (`runtime.py:324-335`) returns `last_metrics`, which is the `done`-event dict (#10): no per-op field |
| `/api/logs` | `:201-203` | no (text lines) |
| `/api/profiles/check` | `:205-210` | no (device discovery) |
| `/api/models*` | `:212-268` | no |
| `/api/settings` (GET/PUT) | `:270-280` | no |
| `/api/downloads*` | `:282-313` | no |
| `/api/huggingface/*` | `:315-331` | no |
| `/v1/models`, `/v1/chat/completions` | `:333`, `:352` | no per-op |
| `/api/chat/stop` | `:413` | no |
| `/api/metrics` | `:418-420` | **no** — returns the last 200 stored `metrics`, same schema as #10 |
| `/api/benchmarks` (GET/POST), `/api/benchmarks/{key}/cancel` | `:451`, `:455`, `:469` | no per-op |

`last_metrics` is written only from the `done` event's `metrics` (`runtime.py:186-190`) and the `metrics`
dict is built at `worker.py:1012-1030` — keys listed in #10/#11. **No route emits per-kernel or
per-op timing**, and none is even produced by the worker to be exposed.

Additionally the worker **strips** the only per-op-capable switch for Gemma4:
`~/oNPU/onpu/rockchip_options.py:145` `"ONPU_REPLAY_PROFILE": "0"`, applied by
`worker.py:326 os.environ.update(required_environment)`.

---

## 5. Recommendation — cheapest way to get the reference's per-kernel Gemma4 decode breakdown

**The cheapest way is not to run anything: the reference's Gemma4 decode per-kernel breakdown
already exists** in four artefacts (§3a). Read
`~/oNPU/docs/benchmark-gemma4-current-profile-20261104.json` → `phase_profile.decode.profile`
(42 rows of `{name, ms, calls}`), and cross-check its raw report's
`native_execution.decode.profile` in `…/gemma4-current-profile-20261104-v1/results/profile.json`
(`runs: 312`). State its scope verbatim when quoting: 3 warm-ups + **2** measured, 126 decode steps,
*"not unprofiled comparison"*, and taken with `shared_host_pool: false` / `fused_gelu_ffn_blocks: 0`,
so the names reflect the 2026-11-04 placement, not the current recipe.

If a **current-recipe** reference Gemma4 decode profile is required (the four existing ones predate
`ONPU_SHARED_HOST_POOL` and `sdk_gelu_prefill`), the cheapest path is **not** `run_ref.py --profile`
(blocked twice, #16) and **not** the `/api` server (#4). It is the same route the 2026-11-04 runs
took: `benchmark_inference` with `ONPU_REPLAY_PROFILE=1` and `--scalar-decode-loop`, then read
`report.json` `native_execution.decode.profile` (`~/tinygrad/extra/rockchip/benchmark_inference.py:432-438`).
This works because `DecodeLoop` accumulates into `native.profile_ns`
(`~/tinygrad/tinygrad/llm/kernels/rockchip_gpt2_decode.py:78-81`) and `jits['decode']` is the scalar jit
(`~/tinygrad/extra/rockchip/benchmark_inference.py:293`). **It cannot be run from `~/pr/tinygrad`**: that
tree has no `extra/rockchip/benchmark_inference.py`, no `DecodeLoop`, and no `rockchip.py`.

Two things that would need to change, and the exact line for each — **do not change them here**:

1. **To make `run_ref.py --profile` work at all** (worker path), the recipe's off-switch has to stop
   overwriting the inherited value:
   - `~/oNPU/onpu/rockchip_options.py:145` — `"ONPU_REPLAY_PROFILE": "0"` in the Gemma4 environment
     (overwritten into the process by `~/oNPU/onpu/worker.py:326` `os.environ.update(required_environment)`).
2. **To make the per-call dump (`ONPU_REPLAY_CALLS_OUT`) fire on the scalar-decode path**, the write
   must also exist in `DecodeLoop.__call__`, because that path never executes `NativeReplay.__call__`:
   - Add the `ONPU_REPLAY_CALLS_OUT` write next to the existing accumulation at
     `~/tinygrad/tinygrad/llm/kernels/rockchip_gpt2_decode.py:78-81` (which currently only updates
     `n.profile_ns`/`n.profile_counts` at `:80-81`). The mirror to copy is
     `~/tinygrad/tinygrad/llm/kernels/rockchip_replay.py:580-583`.

Neither change is needed to obtain a table: option (0), reading `phase_profile.decode.profile`, is
free. If both changes are made, the cheapest is still (0) — a new run costs one full reference load
(`supported-models.md:411` records a 306.9 s load for its `run_ref.py` attempt; the 2026-11-04
`benchmark_inference` profiles in §3a report `load_seconds 7.046` + `prepare_seconds 34.113` in
`gemma4-current-profile-20261104-v1/results/profile.json`, i.e. about 41 s to first measured request), plus the one-load-per-boot IOVA constraint at
`supported-models.md:445-447`.

---

## 6. Summary of the correction this report establishes

| statement | evidence |
| --- | --- |
| The Gemma4 decode **does** build a `NativeReplay` | `gemma4-*-profile-20261104-v1/results/profile.json` `native_execution.decode.runs = 312`, `reason: null`; `DecodeLoop.__init__` asserts `native is not None` (`rockchip_gpt2_decode.py:20-21`) |
| `ONPU_REPLAY_CALLS_OUT` does **not** fire on the scalar path | read site `rockchip_replay.py:580` is inside `NativeReplay.__call__`; scalar path calls the C loop at `gpt2_decode.py:59` and only accumulates to `profile_ns` at `:78-81` |
| The reference's **per-kernel Gemma4 decode profile exists** | §3a, four files |
| The server exposes **no** per-op timing | `app.py:193-199`, `:418-420`; `runtime.py:186-190`, `:324-335`; `worker.py:1012-1030` |
| `run_ref.py --profile` fails for **two** independent reasons | recipe overwrite `rockchip_options.py:145` via `worker.py:326`; scalar path never reaches `:580` |
