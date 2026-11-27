# RKLLM per-operation timing evidence inventory

Read-only research, no benchmarks run. Every line cites `path:line`, a symbol address, or a string offset in the
shipped binary. "Res" = the finest stage the evidence can resolve a single inference into.

## 1. Verdict (one line)

**An RKLLM kernel-level column is NOT obtainable.** RKLLM's finest exposed timing is **per-stage** (prefill and
generate totals per request, `rkllm.h:282-291`), and its only finer artefact is a **per-`(dom, task_number)`
device class** ioctl trace that carries **no kernel name** and whose own summary states "task_number is not an
operator identifier". Nothing on this machine maps an RKLLM submit to a named GEMM/attention/norm op.

---

## 2. Artefact / API table

| artefact / API | path:line (or symbol / string offset) | timing it provides | usable for kernel-level comparison |
|---|---|---|---|
| `RKLLMPerfStat` struct | `rkllm.h:282-291` (`prefill_time_ms` :286, `prefill_tokens` :287, `generate_time_ms` :288, `generate_tokens` :289, `memory_usage_mb` :290) | whole-request, split into **prefill** and **generate** totals only | **NO** — two stages, no op inside them |
| `RKLLMResult.perf` field | `rkllm.h:302` | same struct, delivered via the result callback | **NO** — same granularity |
| `LLMResultCallback` / `RKLLMCallback.result_callback` | `rkllm.h:319`, `rkllm.h:327` | per-token callback (fires per generated token) giving text/token_id + `perf`; no per-op hook | **NO** — per-token, not per-op |
| `rkllm_print_timings` (exported, **undeclared**) | `.so` sym `0x1c0fd0`; format strings at file offsets `5f67f0` "Model init time (ms)", `5f6808/5f6888` header, `5f6838` "Tokens per Second", `5f6850` "Time per Token (ms)", `5f6868` "Tokens", `5f6870` "Total Time (ms)", `5f6880` "Stage", `5f68b8` "Prefill", `5f68f8` "Generate", `5f6930` "Peak Memory Usage (MB)" | prints exactly: init time, and a 2-row stage table (Prefill, Generate) × {Tokens, Total Time, Time/Token, Tok/s} + peak memory | **NO** — confirmed by disassembly `0x1c0fd0-0x1c1228`; 2 stages only |
| `rkllm_get_timings` (exported, **undeclared**) | `.so` sym `0x1c1230` (AArch64 args x0..x5; writes 5 out-params at `0x1c1284-0x1c1294`) | same stage/init/memory figures as struct fields, via raw ABI; the 5th out-param reads a per-process file (`0x1c1298 fopen`) and `strstr`-scans it (VmHWM logic, fmt `5f6920`) | **NO** — same two stages |
| `rkllm_print_memorys` (exported, undeclared) | `.so` sym `0x1c1330` | memory only | **NO** — not time |
| `rkllm_accuracy_analysis` (exported, undeclared) | `.so` sym `0xd2140` | accuracy/dump, not timing | **NO** — not time |
| `RKLLM_LOG_LEVEL` env var | `.so` string `0x5e4d38`; PDF `doc/Rockchip_RKLLM_SDK_EN_1.3.1.pdf` p.60: `1` = "only TTFT, TPS, and memory usage data", `2` = "in addition to performance data, also prints cache length and more details" | whole-request TTFT/TPS/memory (+ cache length at level 2) | **NO** — documented as TTFT/TPS/memory; no per-op level |
| `LLAMA_TRACE`, `RKNN_LOG_LEVEL` env strings | `.so` strings (present in binary) | logging hooks inherited from the llama.cpp/ggml base; no documented per-op timer output | **NO** — no per-op timing template found in the binary (see §2a) |
| RKLLM ioctl submit trace (local capture) | `~/vlm-bench/rkllm-target-reproduction-20261106/runs/chatglm-instrumented-20261107-v2/rknpu_submit.jsonl` line 1: fields `task_number,core_mask,hw_elapse_time_ns,entry_ns,return_ns`; summary `submit-summary.json` `interpretation_warning` | per-submit **device** span `hw_elapse_time_ns` and host blocking span; summarised **per task_number** (3/6/9/12/24) per decode step | **PARTIAL → NO for kernel join**: device classes by task count exist and sum to the wall, but there is **no op name**. `submit-summary.json` states: `"task_number is not an operator identifier"`. A kernel-level join (named GEMM/attn) is impossible |
| RKLLM submit geometry capture (registers) | `~/oNPU/analysis/minicpm3/rkllm-regs/submits/run1.jsonl` line 1: `{flags,timeout,start,number,counter,prio,dom,mask,tobj,subcores}` | task geometry / domain / core mask per submit; command words decodable but per-submit, not per-op-labelled | **NO** — geometry and register words, no op name; per-op mapping would require manual reverse-engineering per model |
| Local RKLLM bench harness output | `~/vlm-bench/rkllm-target-reproduction-20261106/rkllm_bench_official.cpp:22-29` (prints `p.prefill_time_ms`, `p.generate_time_ms`, `p.generate_tokens`, `p.memory_usage_mb`), `:15-16` (first_token_ms via `steady_clock`) | per-request prefill_ms/tps, decode_ms/tps, first_token_ms (=TTFT) | **NO** — TTFT + decode totals; same as `RKLLMPerfStat` |
| RKLLM report JSON (generated) | `~/vlm-bench/rkllm-target-reproduction-20261106/runs/abba-chatglm-A1/rkllm-chatglm3-greedy.json` — `protocol`, `clocks_before`, `clocks_after`, `stdout` containing the `rkllm_print_timings` table | per-run TTFT/decode/tok-s + clocks + protocol | **NO** — whole-request numbers, not kernel |
| Scheduler CPU-time accounting | `~/oNPU/scripts/measure_cpu_time.py:9` ("CPU-seconds actually burned per token, independent of any ioctl tracer"); used for RKLLM via `--engine rkllm` (`:25`) | **host** CPU-seconds per token for the whole RKLLM process | **NO** — one host aggregate, no per-op label |
| RKLLM CPU `perf` samples | skill `cpu-isa.md:38-41` (`perf record -e cpu-clock:u`) | host CPU samples of RKLLM's process; symbol-level only if symbols exist (binary is **stripped**, see §2b) | **NO** — stripped `.so` has no symbol names; samples cannot be attributed to named kernels |

### 2a. Why no per-op template exists in the binary

`strings` over the 7.6 MB stripped `librkllmrt.so` finds exactly one timing table — the stage table
(offsets `5f6808…5f6970`). The only per-op-looking strings are `"op %d fatal error"` and
`"Bad layer %d for tensor %s"`, both error/validation messages, not timers. No format specifier of the form
`layer %d … ms` / `op %d … ms` exists.

### 2b. Confirmed by oracles already on this host

The prior investigation reached the same conclusion independently and is the strongest oracle, because it
was written by the same project that measured local RKLLM:

- `~/.codex/skills/onpu-rkllm-performance/references/phase-tables-and-forecasts.md:29-32` —
  "the ioctl trace carries only `dom / core_mask / task_number / hw_ns / t0_ns / t1_ns`. There is **no
  kernel name in it**, so a per-kernel rival host breakdown is unobtainable; but per-`(dom,task_number)`
  **device** classes *are* obtainable and sum exactly to the measured burst (183.3 + 146.5 + 14.9 + 34.3 =
  **379.0 ms**, matching the independently measured wall−host)."
- `~/.codex/skills/onpu-rkllm-performance/references/local-evidence.md:339` — "RKLLM exposes no per-phase
  labels (closed library), so its NPU/host split is not externally obtainable — only totals are comparable."

### 2c. PDF / doc confirms the same limit

`doc/Rockchip_RKLLM_SDK_EN_1.3.1.pdf`: TOC lists `3.2.16 Model Performance Data Callback` (p.55) and
`3.3.3 Monitor inference performance and Log Viewing` (p.59). §3.2.16 (p.55-56) documents **only**
`RKLLMPerfStat` (prefill/generate totals + memory). §3.3.3 (p.60) documents **only** `RKLLM_LOG_LEVEL=1|2`
(TTFT/TPS/memory, cache length). No section documents a per-operator or per-layer timing API. The V1.2.1
changelog "Added return of model inference performance statistics" (p.3) is exactly this `RKLLMPerfStat`.

---

## 3. `.rkllm` model files on disk

`find ~ -iname "*.rkllm"` returns **10** files (none is Gemma4):

| # | path | bytes | date |
|---|---|---|---|
| 1 | `/home/orangepi/qwen3-bench/models/qwen3-0.6b_w8a8_rk3588.rkllm` | 958,986,684 | Oct 4 00:34 |
| 2 | `/home/orangepi/qwen3-bench/matched/Qwen3-0.6B-fp16-1core.rkllm` | 1,514,186,724 | Oct 4 02:38 |
| 3 | `/home/orangepi/qwen3-bench/matched/Qwen3-0.6B-fp16-3core.rkllm` | 1,523,785,364 | Oct 4 04:23 |
| 4 | `/home/orangepi/vlm-bench/vendor/text-w8a8.rkllm` | 208,315,164 | Oct 19 00:05 |
| 5 | `/home/orangepi/vlm-bench/vendor/text-w8a8-ctx8192.rkllm` | 221,917,076 | Oct 20 15:58 |
| 6 | `/home/orangepi/vlm-bench/parity/sdk-export-smoke128/synthetic-w8a8-opt0-ctx512.rkllm` | 22,708,668 | Oct 21 10:16 |
| 7 | `/home/orangepi/vlm-bench/rkllm-target-reproduction-20261106/artifacts/LFM2.5-VL-450M-w8a8-opt0-normal1-ctx512.rkllm` | 500,308,324 | Nov 6 08:00 |
| 8 | `/home/orangepi/vlm-bench/rkllm-target-reproduction-20261106/artifacts/LFM2.5-VL-450M-text-w8a8-opt1-ctx512.rkllm` | 500,308,324 | Nov 7 02:28 |
| 9 | `/home/orangepi/vlm-bench/rkllm-target-reproduction-20261106/artifacts/chatglm3-6b-rk3588-w8a8-opt0.rkllm` | 6,533,268,804 | Nov 6 06:12 |
| 10 | `/home/orangepi/vlm-bench/rkllm-target-reproduction-20261106/artifacts/MiniCPM3-4B_RK3588_w8a8.rkllm` | 4,510,237,828 | Nov 6 06:07 |

- **No Gemma4 `.rkllm` exists.** The only Gemma4 build present is llama.cpp source
  (`~/rkllama/oRKLLM_llama.cpp-rockchip/src/models/gemma4.cpp`), not RKLLM.
- The toolkit is `linux_x86_64` only (`~/.local-converter/rkllm_toolkit-1.3.1-cp310-cp310-linux_x86_64.whl`);
  this host is `aarch64`, so a Gemma4 `.rkllm` cannot be produced locally.

---

## 4. `benchmark.md` — how the numbers were produced

Full protocol text is only the 3-line header, `~/rkllm/benchmark.md:3-5`:

> `- This performance data were collected based on the maximum CPU and NPU frequencies of each platform.`
> `- The script for setting the frequencies is located in the scripts directory.`
> `- All models should be converted with optimization_level set to 0 to enable optimized runtime performance.`

The RK3588 w8a8 table itself is `benchmark.md:9-31` (columns: Model, Model Size, Dtype, Seqlen=128,
New_tokens=64, TTFT(ms), Tokens/s, memory(MB)). A multimodal sub-table at `benchmark.md:134+` adds
"img-encoder" / "audio-encoder" stage splits, with `benchmark.md` closing note: "The img-encoder and
audio-encoder runs inference on RKNN with FP16, tested using all NPU cores." `grep` for
protocol/warmup/repeat/median/average/clock finds **nothing beyond lines 3-4**. So `benchmark.md` does **not**
state a warm-up count, repeat count, or statistical rule; it states only max clocks + `optimization_level=0`.
(The frequency script it refers to is `~/rkllm/scripts/fix_freq_rk3588.sh`; per project notes its policy4/6
value 2352000 is wrong for this board.)

---

## 5. Session-history search (codex + opencode)

- **Codex** `~/.codex/sessions` (17 GB, 1411 `*.jsonl`): 315 files mention `rkllm`. Filtering to the perf-table
  signature (`Tokens per Second|Time per Token|prefill_time_ms|generate_time_ms|Model init time`) leaves **23**
  files; inspection shows they are the header text (`rkllm.h` echoed in prompts), llama.cpp `eval time=` regex
  parsers, or narrative — **no captured per-op RKLLM table**. The real RKLLM run JSONs are on disk (§2), and
  the `onpu-rkllm-performance` skill (`~/.codex/skills/onpu-rkllm-performance/`) documents the method and the
  "no kernel name in the ioctl trace" limit (§2b).
- **Opencode** `~/.local/share/opencode/opencode.db` (1.4 GB): `part` table search for the same signatures
  returns 9 rows, all false positives (blog/webfetch text, none is RKLLM output). No RKLLM per-op table.
- No artefact in either store carries a per-op / per-layer RKLLM timing table.

---

## 6. What a kernel-level RKLLM column would require (all missing)

1. An op identifier on each submit. The driver/runtime provides none: the trace has `task_number`/`core_mask`
   only, and `submit-summary.json` states `task_number` is not an operator identifier (`:interpretation_warning`).
2. A GEMM/attention/norm label per submit. `RKLLMPerfStat`, `rkllm_print_timings`, `rkllm_get_timings`, and
   `RKLLM_LOG_LEVEL` all stop at the prefill/generate stage boundary.
3. A Gemma4 `.rkllm` (or any target `.rkllm`) plus an x86_64 toolkit to convert on a board that can actually
   equal our model. None exist for Gemma4; ten non-Gemma `.rkllm` exist for other models.

A **per-stage** RKLLM column (prefill ms, decode ms, TTFT, decode tok/s) is obtainable today for the 10 local
models and is already measured (e.g. `rkllm-chatglm3-greedy.json`). That is not kernel-level.
