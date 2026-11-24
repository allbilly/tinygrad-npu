#!/usr/bin/env python3
"""The standard 3+3 for DeepSeekOCR with its expert projections on the NPU.

`bench_replay_c` does not install the NPU expert plans, so this wraps `Transformer.from_gguf` and calls
`moe_npu.install_npu_experts(model)` on any model that has MoE blocks, then runs the ordinary protocol.

The hook is decode-only (`T == 1`), so prefill is still the CPU path and TTFT is unchanged; the number
this measures is decode. Against the CPU path's 40.1 ms step (24.93 tok/s) the smoke read 29.6 ms.

  python docs/rknpu/results/dsocr-npu/bench_dsocr_npu.py --ckpt .../DeepSeek-OCR-Q8_0.gguf \
    --name deepseekocr-3b-npu --out docs/rknpu/results/deepseekocr-3b-npu --npu \
    --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3
"""
from __future__ import annotations

import pathlib, sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip"))

import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c  # noqa: E402
replay_c.install()

import moe_npu  # noqa: E402
import npu_linear as NL  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402

# `--q8-experts` installs the packed-Q8 CPU bodies instead of the NPU plans. The install runs after
# `prepare_linears` (all weight handling done) and frees the f16 expert copies it replaces.
Q8_EXPERTS = "--q8-experts" in sys.argv
if Q8_EXPERTS: sys.argv.remove("--q8-experts")
_orig_prepare = NL.prepare_linears


def _prepare(model, *a, **kw):
  result = _orig_prepare(model, *a, **kw)
  if Q8_EXPERTS and any(hasattr(b, "ffn_gate_exps") for b in getattr(model, "blk", [])):
    import q8_experts
    n = q8_experts.install_q8_experts(model)
    print(f"[q8] installed packed Q8_0 expert bodies on {n} layers", flush=True)
  return result


NL.prepare_linears = _prepare

_orig_from_gguf = M.Transformer.from_gguf


def _from_gguf(gguf, *a, **kw):
  model, kv = _orig_from_gguf(gguf, *a, **kw)
  if not Q8_EXPERTS and any(hasattr(b, "ffn_gate_exps") for b in getattr(model, "blk", [])):
    import os
    layers = int(os.environ.get("NPU_LAYERS", "0")) or None   # diagnostic knob; default = all
    n = moe_npu.install_npu_experts(model, layers=layers)
    print(f"[npu] installed expert plans on {n} layers (NPU_LAYERS={layers})", flush=True)
  return model, kv


M.Transformer.from_gguf = staticmethod(_from_gguf)

from bench_llm import main  # noqa: E402

if __name__ == "__main__":
  if "--npu" not in sys.argv:
    raise SystemExit("bench_dsocr_npu.py requires --npu, or every trial reports 0 submits")
  raise SystemExit(main(replay_installed=True))
