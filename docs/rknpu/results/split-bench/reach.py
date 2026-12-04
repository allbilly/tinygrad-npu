#!/usr/bin/env python3
"""Does `thread_split.transform` actually reach the decode kernels in the shipped path?

Not inferable from timings: the capture matches a PROGRAM's source against what the compiler saw,
and a transformed source no longer matches, so a missing row is ambiguous between "not transformed"
and "transformed". This dumps every source the transform sees (`thread_split.DUMP_DIR`) and then
checks the dumped text for the split markers. Unambiguous either way.

  CACHELEVEL=0 DEV=CPU:CLANG python docs/rknpu/results/split-bench/reach.py
"""
import pathlib, sys
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import re
ANSI = re.compile(r"\x1b\[[0-9;]*m")
import decode_measure as dm
import thread_split as TS

DUMP = HERE / "dumped"
TS.DUMP_DIR = DUMP
# Reproduce `dump_decode_kernels.py`'s install order exactly: capture.observe_actual wraps
# ClangCompiler.compile_cached FIRST, then thread_split installs *inside* it, then
# capture.observe_original wraps the outside. The capture tool is the only instrument that has ever
# seen the decode E_*/r_* sources, so if the transform reaches them anywhere, it reaches them here.
import importlib
D = importlib.import_module("extra.rockchip.dump_decode_kernels")
from tinygrad.runtime.support.compiler_cpu import ClangCompiler
from tinygrad.llm.kernels import replay_c as RC
# ClangCompiler overrides `compile`, so patching the base `Compiler.compile` never intercepted it.
# This is the lowest entry that actually produces bytes for this tree.
from tinygrad.runtime.support.compiler_cpu import ClangCompiler as _CC
_compile = _CC.compile
def _compile_patched(self, src):
  return _compile(self, TS.transform(src))
_CC.compile = _compile_patched

# The renderer is upstream of every compile path (compile_cached, replay_c's own clang call, and
# anything else). Transforming its output is what makes the split reach the generated kernels.
from tinygrad.renderer.cstyle import CStyleLanguage
_render = CStyleLanguage.render
def render(self, uops):
  return TS.transform(_render(self, uops))
CStyleLanguage.render = render
cap = D.CompilerSources()
ClangCompiler.compile_cached = cap.observe_actual(ClangCompiler.compile_cached)
TS.install()
ClangCompiler.compile_cached = cap.observe_original(ClangCompiler.compile_cached)
RC.MAX_CALLS_PER_SEG = 1
RC.REPLAY_SOURCE_OUT = None
RC.install()
import importlib
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native"); sys.modules["attn_native"] = AN
from kernels.npu import npu_linear as NL
from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
workload = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
out = model(Tensor(list(workload.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
for i in range(3):
  out = model(out, (var.bind(len(workload.prompt_ids) + i),), tp).realize()

# Do the decode's generated kernels execute here at all? A CALL_TRACE answers "executed from a
# cache" vs "never executed", which the compile hook alone cannot distinguish.
trace: list = []
RC.CALL_TRACE = (trace, lambda: (0.0, 0, 0))
try:
  out = model(out, (var.bind(len(workload.prompt_ids) + 9),), tp).realize()
finally:
  RC.CALL_TRACE = None
import collections as _c
names = _c.Counter(ANSI.sub("", c.name) for c in trace)
print("traced decode step:", dict(names.most_common(8)))

want = list(TS.THREAD_SPLIT)
print(f"\n{'kernel':<16}{'in THREAD_SPLIT':>16}{'dumped':>9}{'has _part/rk_run':>18}")
for name in want:
  f = DUMP / f"{name}.c"
  body = f.read_text() if f.exists() else ""
  print(f"{name:<16}{'yes':>16}{str(f.exists()):>9}{str('_part' in body and 'rk_run' in body):>18}")
print(f"dumped sources: {len(list(DUMP.glob('*.c')))}; HITS {TS.HITS}; NOOP {TS.NOOP_HITS}")
