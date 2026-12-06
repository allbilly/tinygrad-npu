# ANE matmul offload

Minimal Apple ANE GEMM baseline: every eligible `nn.Linear` runs on the ANE,
everything else stays on the CPU host. The runtime is the direct-register M1
implementation in `~/ane` (set `ANE_REF` to override).

```sh
cd /home/asahi/tinygrad-npu
PY=~/ane/.venv/bin/python

# CPU reference
DEV=CPU PYTHONPATH=. "$PY" extra/ane/bench_llm.py \
  --model ~/.cache/ane-models/Qwen3.5-0.8B-Q8_0.gguf \
  --prompt-tokens 32 --decode-tokens 8

# ANE (requires /dev/accel/accel0). Pin to the M1 performance cores: the
# default schedutil governor puts the CPU kernels on the efficiency cores and
# costs ~25% (9.4 vs 12.4 tok/s prefill).
taskset -c 4-7 env DEV=CPU PYTHONPATH=. "$PY" extra/ane/bench_llm.py \
  --model ~/.cache/ane-models/Qwen3.5-0.8B-Q8_0.gguf \
  --prompt-tokens 32 --decode-tokens 8 --ane --warmup 3 --runs 3

# Device matmul check (one ANELinear through the full ANE path)
PYTHONPATH=. "$PY" extra/ane/smoke_matmul.py --k 1024 --n 1024 --rows 1

# Hardware-free pin for the device and Linear walk
PYTHONPATH=. python -m pytest test/unit/test_ops_ane.py -n0
```

Files:

- `ane_linear.py` — `ANELinear`, `replace_linears`, `prepare_linears`, and the
  CPU helper kernels. `ANELinear` builds one graph program per plan submission.
- `bench_llm.py` — prefill/decode timing for one GGUF.
- `smoke_matmul.py` — NumPy comparison before loading a model.
- `tinygrad/runtime/ops_ane.py` — the `ANE` device: buffers and allocator, the
  plan registry, the program, the scaling wrapper and device lifetime.
- `test/unit/test_ops_ane.py` — mock-runtime coverage for the device, including
  the native entry point, chunking, `TinyJit` replay and close/reopen.

The docs, driver setup and measured baseline are in `docs/ane/`. The measured
ANE numbers predate the device backend and have not been re-benchmarked on the
M1.
