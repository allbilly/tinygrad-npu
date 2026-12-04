#!/usr/bin/env python3
"""Who compiles `r_16_32_4` and `E_80_32_64_4`? Print the Python stack at compile time.

Both kernels dequantise a Q8_0-packed weight byte by byte inside generated C (32 scalar byte loads
per block), which is why 2 KB costs 34 us and one 1.25 MB write costs 1.57 ms. To replace them we
need the model op that emits them, and the kernel name alone does not say.

  python docs/rknpu/results/identify-kernels/identify.py
"""
import pathlib, sys, traceback

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path[:0] = [str(ROOT / "extra/rockchip"), str(ROOT)]
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.runtime.support.compiler_cpu import ClangCompiler  # noqa: E402

WANT = ("r_16_32_4", "E_80_32_64_4", "E_262144_4", "r_640_4_64_4")
seen: dict[str, int] = {}
_orig = ClangCompiler.compile_cached


def hooked(self, src: str):
  for name in WANT:
    if f"void {name}(" in src and seen.get(name, 0) < 1:
      seen[name] = seen.get(name, 0) + 1
      print(f"\n=== {name} compiled by:", flush=True)
      frames = traceback.extract_stack()[:-1]
      hits = [f for f in frames if any(k in f.filename for k in
                                       ("model.py", "npu_linear", "attn_native", "scan_native",
                                        "tensor.py", "function.py"))]
      for frame in (hits or frames)[-8:]:
        print(f"  {pathlib.Path(frame.filename).name}:{frame.lineno} in {frame.name}: {frame.line}", flush=True)
  return _orig(self, src)


ClangCompiler.compile_cached = hooked

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
kv, _ = gguf_parse(CKPT)
model, _ = Transformer.from_gguf(CKPT, max_context=160)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 159)
ids = [1] * 8
model(Tensor(ids, dtype="int32").reshape(1, len(ids)), (var.bind(0),), tp).realize()
model(Tensor([1], dtype="int32").reshape(1, 1), (var.bind(8),), tp).realize()
print(f"\nseen: {seen}; missing: {[w for w in WANT if w not in seen]}")
