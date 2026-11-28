# Running oNPU: the recovered flag set

The reference engine (`~/oNPU` + a backend tree) is not invoked with a bare `python -m onpu`. Its published
rows were produced by a long env prefix plus ~25 CLI flags, and those flags exist nowhere in this repo. They
were recovered by parsing **1,407 codex session files** (97 unique `ONPU_` variables, 573 CLI flags seen) and
cross-checked against `~/oNPU/scripts/bench/retime_model.sh` and the staged cohort's `build_command.py`.

**opencode's storage contains none of them**: 2,841 part files under `~/.local/share/opencode/storage/part`,
zero matches for `ONPU_`, sessions dated Mar-Apr 2026. Do not look there again.

Related: `supported-models.md` records **why the recovered command still cannot execute today** (source
drift: 19 of 333 staged pins differ, and `benchmark_inference.py:295` passes `decode_tile_columns=` to a
`configure()` in `rockchip.py:385` that no longer accepts it). This document is the flag reference only.

## 1. The three recovered command lines

**Gemma3n cohort (20261103)** - the template closest to a plain decoder run:

```
ONPU_REPLAY_PROFILE=0 ONPU_SHARED_HOST_POOL=0 ONPU_PREFILL_CPU_TUNING=0 ONPU_CPU_PREFILL_LAYOUT=0
ONPU_EXP2_FAST_PATH=1 ONPU_CPU_TOKEN_INPUTS=1 ONPU_ZERO_PAD_VIEWS=0 ONPU_REPLAY_BORROW_OUTPUTS=0
ONPU_REPLAY_BORROW_BATCH=0 ONPU_REPLAY_NATIVE_FROM=0 ONPU_REPLAY_NATIVE_FROM_LARGE=0
ONPU_CPU_DECODE_POOL=1 ONPU_INT8_SDK_PREFILL=0 ONPU_FFN_PACKED_UPLOAD=0 ONPU_CPU_GQA_PREFILL=0
ONPU_INT8_EXPERT_DEPTHS=0 ONPU_INT8_SMALL_DEPTH=0 ONPU_INT8_HADAMARD=0 ONPU_SWIGLU_BATCHED_PACK=0
ONPU_SWIGLU_K_SPLIT=0 ONPU_NORM_QUANT=0 ONPU_STATIC_PREFILL=0 ONPU_REPLAY_SCALAR_COPY=1
ONPU_REPLAY_DEDUP_GUARDS=1 ONPU_ASYNC_IRQ_WAKE=0 ONPU_GDN_DIRECT_DECODE=0 ONPU_GDN_DECODE_PREP_POOL=0
ONPU_GDN_PREP_POOL=0 ONPU_INT8_DECODE_NARROW_CBUF=1 ONPU_EXP2_SCALE_BITS=1
ONPU_NPU_DOMAINS=3 ONPU_NPU_DOMAIN_BYTES=3221225472
  taskset -c 4-7 python driver.py --device CPU --precision int8 --prefill on --decode on --context 512 \
    --tokens 64 --warmups 3 --runs 3 --chunk-size 128 --tile-columns 24576 --fuse-projections \
    --native-replay --fused-qkv --cpu-norm --split-down --cpu-fast-softmax --cache-cleaning \
    --wake-helper --share-projection-weights --cpu-pool --fused-ffn --defer-weight-realization
```

**MiniCPM3 cohort (20261101)** - same NPU pair, `--tile-columns 24384`, adds
`--file-backed-cpu-weights --trim-preparation-cache --cpu-mla-weights --cpu-mla-attention
--cpu-mla-projections --cpu-mla-pack-once --cpu-mla-decode-pool`, and
`ONPU_INT8_NATURAL2304=1 ONPU_CPU_MLA_PROJECTION_POOL=1 ONPU_SWIGLU_PREFILL_ROWS=4
ONPU_FFN_PACKED_UPLOAD=1 ONPU_MLA_CAUSAL_WORK=1 ONPU_REPLAY_NATIVE_FROM=1`.

**Qwen3 prefill A/B (20261105)** - `ONPU_BENCHMARK_CHECKPOINT_SHA256=6782193c...`,
`ONPU_PREFILL_UCLAMP=0`, `ONPU_SWIGLU_PACK_STATIC_LAYOUT=1`, `ONPU_REPLAY_BORROW_OUTPUTS=1`,
`ONPU_REPLAY_BORROW_BATCH=1`, `ONPU_REPLAY_NATIVE_FROM=1`, `taskset -c 4-7`.

## 2. The staged cohorts (published cells)

`staged/<cohort>/build_command.py` is the authority for the cells quoted in `benchmark.md`. It emits:

```python
env = {ONPU_EVIDENCE_RUN: run_token, ONPU_CASE: slug, ONPU_REPLAY_PROFILE: "0",
       DEBUG: "0", VIZ: "0", PROFILE: "0",
       PYTHONPATH: f"{R}:{A}", PYTHONUNBUFFERED: "1",
       PARALLEL: "8", OMP_NUM_THREADS: "1", OPENBLAS_NUM_THREADS: "1"}
argv = ["taskset", "-c", "0-3", f"{A}/.venv/bin/python", "probe.py", report]
```

Two details that matter: the staged cohorts pin to **`taskset -c 0-3`** (the A55 little cores) while the
retime script uses **`-c 4-7`** (A76), and `PARALLEL=8` with `OMP_NUM_THREADS=1`. Across all sessions the
affinity split is `0-3` ×1892, `1-3` ×592, `4-7` ×326 - so **the affinity is part of the protocol and must be
quoted with any reference number**.

## 3. `ONPU_` variables, grouped

**NPU memory / domains** - the pair that changes what fits on the device:

| var | canonical | meaning |
| --- | --- | --- |
| `ONPU_NPU_DOMAINS` | `3` | split the NPU into N domains (3 × 3 GiB used for DSOCR/Gemma4) |
| `ONPU_NPU_DOMAIN_BYTES` | `3221225472` | 3 GiB per domain |
| `ONPU_NPU_DECODE` / `ONPU_NPU_PREFILL` | `on` / `npu_prefill` | phase routing |

**Replay** (the compiled-C replay that our tree also uses):

| var | canonical | meaning |
| --- | --- | --- |
| `ONPU_REPLAY_PROFILE` | `0` | profiling off (non-zero inflates timing) |
| `ONPU_REPLAY_NATIVE_FROM` | `1` | replay from the native segment |
| `ONPU_REPLAY_NATIVE_FROM_LARGE` | `1` | same, large kernels |
| `ONPU_REPLAY_BORROW_OUTPUTS` | `1` | reuse output buffers instead of allocating |
| `ONPU_REPLAY_BORROW_BATCH` | `1` | borrow in batches |
| `ONPU_REPLAY_SCALAR_COPY` | `1` | scalar copy path |
| `ONPU_REPLAY_DEDUP_GUARDS` | `1` | dedupe guards |
| `ONPU_REPLAY_EXTRA_PACK_ALIAS`, `ONPU_REPLAY_EXTRA_PACK_NATIVE_CLEAN`, `ONPU_REPLAY_COMPILE_LOG` | `1` / - / path | pack aliasing, clean native, compile log |

**INT8 kernels:** `ONPU_INT8_SDK_PREFILL=0`, `ONPU_INT8_NATURAL2304=1`, `ONPU_INT8_DECODE_NARROW_CBUF=0|1`,
`ONPU_INT8_EXPERT_DEPTHS=0|1`, `ONPU_INT8_SMALL_DEPTH=0`, `ONPU_INT8_HADAMARD=0`,
`ONPU_INT8_EXPERT_DEPTHS` (gates the NPU expert path).

**Host pools / scheduling:** `ONPU_CPU_DECODE_POOL=1`, `ONPU_CPU_MLA_PROJECTION_POOL=1`,
`ONPU_SHARED_HOST_POOL=0|1`, `ONPU_HOST_POOL_WFE=0|1`, `ONPU_DECODE_HOST_WFE=0|1`, `ONPU_ASYNC_IRQ_WAKE=0`,
`ONPU_PREFILL_CPU_TUNING=0|1`, `ONPU_CPU_PREFILL_LAYOUT=0|1`, `ONPU_CPU_TOKEN_INPUTS=1`,
`ONPU_PREFILL_UCLAMP=0`, `ONPU_STATIC_PREFILL=0`, `ONPU_STATIC_GEMM_ROWS=8`, `ONPU_HEAD_LEASE=1`,
`ONPU_GDN_DOWN_LEASE=1`.

**SwiGLU / GeLU / FFN:** `ONPU_SWIGLU_PREFILL_ROWS=4`, `ONPU_SWIGLU_K_SPLIT=0`,
`ONPU_SWIGLU_BATCHED_PACK=0|1`, `ONPU_SWIGLU_CHANNEL_SCRATCH=0|1`, `ONPU_SWIGLU_C4_PREFETCH=0|1`,
`ONPU_SWIGLU_PACK_STATIC_LAYOUT=0|1`, `ONPU_GELU_PACK_STATIC_LAYOUT=1`, `ONPU_FFN_PACKED_UPLOAD=0|1`,
`ONPU_FFN_SCRATCH_TRANSPOSE=0|1`, `ONPU_FFN_GPU=0`, `ONPU_FFN_K2_PROFILE=1`, `ONPU_FFN_K2_MAXBITS=1`,
`ONPU_NORM_QUANT=0`, `ONPU_NATIVE_NORM_FUSION=0|1`.

**Math:** `ONPU_EXP2_FAST_PATH=1`, `ONPU_EXP2_SCALE_BITS=1`, `ONPU_TANH_SINGLE_UPLOAD=1`.

**MLA / attention (MiniCPM3, DeepSeek-style):** `ONPU_MLA_CAUSAL_WORK=1`, `ONPU_MLA_FUSED_SOFTMAX=1`,
`ONPU_MLA_QK_SOFTMAX=1`, `ONPU_MLA_FUSED_ATTN=1`, `ONPU_MLA_FUSED_QUERY=1`, `ONPU_MLA_HEAD_BLOCK=4`,
`ONPU_MLA_PROJ_BLOCKED=1`, `ONPU_MLA_PV_HEAD_REUSE=1`, `ONPU_ATTN_FP16_NPU=1` (default-OFF in the shipped
build), `ONPU_EXPERIMENTAL_INT8_QK=1`.

**GatedDeltaNet / RWKV:** `ONPU_GDN_DIRECT_DECODE=0`, `ONPU_GDN_DECODE_PREP_POOL=0`,
`ONPU_GDN_PREP_POOL=0`, `ONPU_GDN_DECODE_SPIN=1`, `ONPU_RWKV_DECODE_SPIN=1`,
`ONPU_SHORTCONV_STATIC_PREFILL=1`.

**Evidence / case selection** (what makes a run attributable): `ONPU_EVIDENCE_RUN=<token>`,
`ONPU_CASE=<slug>`, `ONPU_CURRENT_CASE=<slug>`, `ONPU_BENCHMARK_CHECKPOINT_SHA256=<sha256>`,
`ONPU_PROBE_DRY_RUN=1`, `ONPU_STARTUP_TRACE=1`, `ONPU_ZERO_PAD_VIEWS=0|1`, `ONPU_PROFILE=<profile>`,
`ONPU_VISION_GPU=<idx>`, `ONPU_BACKEND=%h/tinygrad`, `ONPU_DRIVER_FROM=<dir>`.

## 4. CLI flags (benchmark_inference.py)

Used in essentially every recovered run, with the harness's own help where it is not obvious:

| flag | value | meaning |
| --- | --- | --- |
| `--checkpoint` `--input` | paths | gguf + a token fixture of exactly `--target` length |
| `--device` `--precision` | `CPU` `int8` | host placement + weight format |
| `--prefill` `--decode` | `on` `on` | phase selection; `auto` lets the engine choose |
| `--context` `--tokens` | `512` `64` | cache and generated tokens |
| `--warmups` `--runs` | `3` `3` (or 5) | protocol |
| `--chunk-size` | `128` | prefill chunk |
| `--tile-columns` | `24576` (24384 MiniCPM3) | NPU tile width; our wrapper caps at 4096/core |
| `--decode-tile-columns` | default `None` | decode-specific tile width |
| `--fuse-projections` | on | combine compatible projections |
| `--share-projection-weights` | on | shared packed INT8 combined projections |
| `--fused-qkv` / `--fused-qkv-without-norm` | on | fuse q/k/v preparation |
| `--native-replay` | on | compiled-C replay |
| `--cpu-norm` | on | norm on CPU |
| `--split-down` | on | split the down projection |
| `--cpu-fast-softmax` | on | vectorised softmax |
| `--cpu-attention` | on | attention on CPU |
| `--cpu-pool` / `--cpu-prefill-pool` | on | host thread pools |
| `--fused-ffn` | on | fused FFN |
| `--fused-gelu-ffn` `--fused-gelu-sdk-prefill` `--fused-erf-gelu-ffn` `--cpu-gelu` `--cpu-erf-gelu` | per model | GeLU variants (`gemma4` needs the last two, `phi3`/`gemma3n` `--cpu-gelu`) |
| `--fused-swiglu-ffn` `--fused-swiglu-decode` | per model | SwiGLU variants |
| `--npu-experts` (+ `--npu-expert-cpu-layers`, `--npu-expert-cpu-down-layers`, `--npu-expert-activation-residual`, `--npu-expert-weight-residual`) | DSOCR | the NPU expert path; `probe.py:43` requires 11 blocks, 0 CPU expert layers |
| `--cache-cleaning` `--wake-helper` | on | cache maintenance, worker wake |
| `--defer-weight-realization` | on | materialise CPU weights only when consumed |
| `--file-backed-cpu-weights` | on (MiniCPM3) | borrow packed file mappings |
| `--trim-preparation-cache` | on (MiniCPM3) | release unused prep buffers |
| `--scalar-decode-loop` `--scalar-decode-batch` | per model | bounded native greedy loop, batch 1/2/4/8/16/32 |
| `--report` | path | **required**; without it the parser exits |

## 5. The tree matters: run it against `~/tg-decode-all`, not `~/tinygrad`

`retime_model.sh` defaults `TREE=/home/orangepi/tg-decode-all`, and that is not incidental. The harness and
`configure()` must come from the same source epoch, and only one tree still has both:

| tree | `configure()` accepts `decode_tile_columns` | harness runs |
| --- | --- | --- |
| `~/tinygrad` | **no** (0 occurrences) | dies with `TypeError: configure() got an unexpected keyword argument 'decode_tile_columns'` |
| `~/tg-decode-all` | **yes** (10 occurrences) | works |

`tg-decode-all` has no venv and is not a git checkout, so run it with the tinygrad venv and an explicit
PYTHONPATH (verified to resolve `tinygrad` to that tree):

```bash
cd <writable out dir>
env ONPU_REPLAY_PROFILE=0 ONPU_NPU_DOMAINS=3 ONPU_NPU_DOMAIN_BYTES=3221225472 ... DEV=CPU HALF=1 \
    PYTHONPATH=/home/orangepi/tg-decode-all PYTHONDONTWRITEBYTECODE=1 \
  taskset -c 4-7 /home/orangepi/tinygrad/.venv/bin/python -m extra.rockchip.benchmark_inference \
    --checkpoint <gguf> --input <128-token fixture> --device CPU --precision int8 --prefill on \
    --decode on --context 512 --tokens 64 --warmups 3 --runs 3 --chunk-size 128 --tile-columns 24576 \
    --fuse-projections --native-replay --fused-qkv --cpu-norm --split-down --cpu-fast-softmax \
    --cache-cleaning --wake-helper --share-projection-weights --cpu-pool --fused-ffn \
    --defer-weight-realization --report report.json
```

`--report` is required or the parser exits. Artefacts: `ref-qwen2-flags/`, `ref-gemma4-flags/`.

## 6. Reproducing: what is and is not possible

- The **command** is fully known (above).
- The **published cohort** is not re-runnable: `probe.py:23` asserts 333 source pins and 19 differ today.
- The **general harness** is not re-runnable either: `benchmark_inference.py:295` passes
  `decode_tile_columns=` to `configure()` in `rockchip.py:385`, which no longer accepts it.
- Therefore the published table is the only stable reference, and any comparison must name the protocol
  (affinity, chunk, warm-ups/runs) because the two protocols in use differ in all three.
