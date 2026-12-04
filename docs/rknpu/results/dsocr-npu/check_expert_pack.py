#!/usr/bin/env python3
"""Can DeepSeekOCR's Q8 expert kernel run on the CPU again?

Recorded DSOCR row (3973.34 / 24.93) rests on the generated Q8 body `r_896_6_40_32` and the
`moe_q8` rewrite of it. On this tree the experts take `x @ weight[sel]` instead: `moe_q8` reports no
hits, prefill is 79 s and a decode step 0.6 s. `ExpertWeights.__call__` picks `moe_linear` only when
`amd_custom_kernels_supported(device)` is true, which is false for CPU, and `set_quantized()` (the
`find_packed` recovery of the Q8 blocks from the dequant graph) only runs inside that branch.

This probe forces that predicate true for CPU and reports whether the packed form is recovered, whether
the Q8 kernel is emitted, and what the step costs. It changes no module source.

  python docs/rknpu/results/dsocr-npu/check_expert_pack.py
"""
from __future__ import annotations

import pathlib, sys, time

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401
import thread_split; thread_split.install()

import tinygrad.llm.kernels.amd as AMD  # noqa: E402

_orig = AMD.amd_custom_kernels_supported


def _cpu_too(device) -> bool:
  d = device[0] if isinstance(device, tuple) else device
  return True if d is not None and d.split(":")[0] == "CPU" else _orig(device)


AMD.amd_custom_kernels_supported = _cpu_too
# `moe_linear` asks whether the device is CDNA; a CPU is trivially not, but `_is_cdna` reads an AMD
# target and raises. Same predicate, CPU branch.
_orig_is_cdna = AMD._is_cdna


def _is_cdna_cpu(device) -> bool:
  d = device[0] if isinstance(device, tuple) else device
  return False if d is not None and d.split(":")[0] == "CPU" else _orig_is_cdna(device)


AMD._is_cdna = _is_cdna_cpu

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"


def main() -> int:
  kv, _ = gguf_parse(CK)
  ids = [1] + [(i * 37 + 11) % (len(kv["tokenizer.ggml.tokens"]) - 1) + 1 for i in range(7)]
  model, _ = Transformer.from_gguf(CK, max_context=64)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  e = model.blk[1].ffn_gate_exps
  print(f"before: ggml_type {getattr(e, 'ggml_type', None)} packed {hasattr(e, 'packed')}", flush=True)
  tp = Tensor([0.0])
  var = UOp.variable("start_pos", 0, 63)
  t0 = time.perf_counter()
  out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  print(f"prefill({len(ids)}) {time.perf_counter()-t0:.2f} s  ggml_type {getattr(e, 'ggml_type', None)} "
        f"packed {hasattr(e, 'packed')}", flush=True)
  print(f"moe_q8 hits: {thread_split.MOE_HITS}", flush=True)
  for step in range(2):
    t0 = time.perf_counter()
    out = model(out, (var.bind(len(ids) + step),), tp).realize()
    print(f"decode {step} {1000*(time.perf_counter()-t0):.1f} ms", flush=True)
  return 0


if __name__ == "__main__":
  sys.exit(main())
