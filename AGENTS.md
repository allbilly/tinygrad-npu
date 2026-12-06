# Notes

- Always speak English only
- Run tests with `-n0` to prevent race conditions
- Run `python -m mypy tinygrad/` to typecheck
- Run `python -m ruff check .` to lint
- Read `./tinygrad/viz/README.md` for profiling and debugging rewrite rules
- Comments and docstrings are not counted in `sz.py`; keep them.
- Do not do amend commits. Always do a new commit if a force push to origin would be required.
- tinygrad has user space PCI drivers for AMD and NVIDIA GPUs. Do not insert the unneeded kernel modules.

## ANE work (this checkout)

This is the ANE worktree. ANE code lives in `tinygrad/runtime/ops_ane.py` (the
device) and `extra/ane/` (Linear policy, CPU helpers, benchmarks). Do not create
extra experiment subfolders; new ANE code goes there.

Treat `~/ane` as **read-only**: do not edit its sources. The runtime import in
`ops_ane.py` (`qwen35.ane`) and the documented kmod build/load steps are the
only allowed use; do not run its model runners. Results and logs belong in this
checkout, under `docs/ane/results/`.

### Running

- Interpreter: Python 3.11+ with NumPy and pytest. On the M1 use
  `~/ane/.venv/bin/python`; on the RK3588 dev host use
  `/home/orangepi/pr/tinygrad/.venv/bin/python`. Set `PYTHONPATH=.` when running
  from this worktree; it has no editable install of its own.
- Baseline device: the model runs on the CPU host with every eligible
  `nn.Linear` offloaded to the ANE GEMM (`bench_llm.py --ane`). `DEV=CPU` alone
  is the reference, not the baseline. `DEV=ANE` is the device itself.
- Hardware gate: `/dev/accel/accel0` plus `~/ane`. If either is absent,
  `ane_device()` raises `M1 ANE device is unavailable`; do not add a CPU
  fallback to `--ane`.
- Performance cores: pin the whole process with `taskset -c 4-7`. The default
  `schedutil` governor puts the CPU kernels on the efficiency cores and costs
  about 25% (9.4 vs 12.4 tok/s prefill).

### ANE device

- `tinygrad/runtime/ops_ane.py` is the `Compiled` device: `AneBuffer`/
  `AneAllocator`, `AnePlan`, `AneProgram` and `AneDevice`.
  `extra/ane/ane_linear.py` selects the Linears and builds the graph programs.
- The device has no renderer. It runs explicit FP16 GEMM programs only; every
  other op stays on the CPU. Do not add generic tensor kernels to it.
- Single owner: the reference runtime opens `/dev/accel/accel0`; run one model
  at a time. `ane_device()` returns the shared device; `close()` finalizes it,
  and a later `ane_device()` reopens it.
- Plans: FP16 weights, FP32 activations with power-of-two input scaling.
  Column chunks are `ANE_MAX_COLS` (16384), depth chunks are `ANE_MAX_DEPTH`
  (4096), and `ANE_BATCH` is 32 rows per submission. `ANE_MIN_DIM` (768) and
  `ANE_MAX_WEIGHT` (600M) are policy constants. These are recipe/reference
  bounds, not silicon maxima.
- The matmul is a normal graph program, so `TinyJit` captures and replays it.
  The row count is baked into the program payload; the benchmark forces
  `chunk_size=1`.
- Smoke test: `extra/ane/smoke_matmul.py` must match NumPy on the hardware
  gate. Hardware-free pin: `test/unit/test_ops_ane.py -n0`. Both must pass
  before and after backend changes.

### Timing protocol

- 32-token prompt, 8 greedy decode tokens, 1 warm-up + 3 measured, pinned to
  cpu4-7.
- Report every trial and the median. Do not pick a trial post hoc without a
  pre-registered stabilization rule.
- `extra/ane/bench_llm.py` implements this and writes JSON with `--out`.
- Record the output token IDs. The ANE row must match the CPU row for the
  prompt before a timing number is meaningful.
- The M1 has no clock pinning. Record host load and temperature, and do not
  publish a number as isolated performance without them.
- Numbers in `docs/ane/` that predate the device backend stay marked as such
  until they are re-measured on the M1.

### No config flags

- Derive config or use a module constant with the measurement in a comment; do
  not hide new behavior behind an env var. Existing `ANE_MIN_DIM` and
  `ANE_MAX_*` env overrides are diagnostic; a shipped run must work with the
  defaults.

### Docs

- `docs/ane/` is the source of truth. Update it in the same turn a measurement
  lands, a hypothesis changes, or a plan changes.
- Replace a superseded statement in place; do not append a correction below the
  old text. Keep one number per quantity. Separate measured from projected and
  label pre-restructure numbers.
- Markdown tables must have padded spacing for plain-text readability.

### Commits

- Keep changes as an uncommitted working-tree diff. Do not commit unless asked.
- If commits are requested: small, focused, one logical change per commit, no
  amend commits.

### Opencode

- In an interactive session, plan only; do not run tasks without approval.
- In a goal session, do all tasks with the suggested actions; do not ask
  questions except for explicit approval to remove non-cache files.
- Use subagents for doc review.

## Captain/review rule

- For line-cleanup or backend feature work, before implementation define the
  exact `sz.py` addition/deletion budget and name the replacement functions.
- Reject a generic framework or IR for a single operation. Any feature adding
  more than 250 executable lines, or remaining net-positive after cleanup,
  requires explicit user approval.
- Do not merge work that makes zero old code obsolete. Keep experiments in a
  persistent isolated worktree; promote only proven results, with small
  milestone commits when commits are authorized.
- Shared acceptance requires the production `Compiled`/`Program` path (never a
  hand-built matcher or render shortcut), no CPU/GPU numeric fallback for the
  ANE matmul, exact token parity against the CPU row,
  `test/unit/test_ops_ane.py -n0`, and pre/post
  `extra/ane/smoke_matmul.py` on the M1.
- Comments and docstrings are excluded from `sz.py` and should be retained.

## Git Commit Discipline

- One logical change per commit.
- Never bulk-commit unrelated features, optimizations, refactors or fixes.
- Separate generic tinygrad infrastructure changes from ANE-specific
  implementation.
- Separate prerequisite refactors from new functionality.
- Include relevant regression tests with each implementation commit.
- Keep benchmark results separate from implementation.
- Every integration commit must pass its relevant tests.
- Explicitly document dependencies between commits.
- Use `git add -p` to isolate changes when necessary.
- Review `git diff --cached` before every commit.
- Never rewrite published branch history without authorization.

A feature should be independently reviewable, revertible and cherry-pickable
together with its declared prerequisites.
