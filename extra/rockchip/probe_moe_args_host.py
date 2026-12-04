#!/usr/bin/env python3
"""Host-side dump of DeepSeekOCR's two expert-kernel argument arrays.

Kernel-side instrumentation is impossible (a libc call fails to relocate: "unknown relocation type
278"), and the emitted source only shows that args[2] is read as 64 ints. The eager pass calls every
compiled kernel through CPUProgram.__call__, whose `args` are the buffer addresses, so the layout can
be read from Python with ctypes before the replay plan takes over.

  python extra/rockchip/probe_moe_args_host.py <gguf>

Prints, once per target kernel: the four addresses, the 64 ints at args[2], the first activation
floats, the first weight bytes and the output before the body runs.
"""
from __future__ import annotations

import ctypes, pathlib, sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()

from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.runtime.ops_cpu import CPUProgram
from kernels.npu import npu_linear as NL

TARGETS = ("r_896_6_40_32", "r_320_6_4_28_32")
seen: set[str] = set()
_orig = CPUProgram.__call__


def probe(self, *args, **kwargs):
  if self.name in TARGETS and self.name not in seen:
    seen.add(self.name)
    addrs = [int(a) for a in args]
    print(f"=== {self.name}  nargs={len(addrs)}  addrs={[hex(a) for a in addrs]}", flush=True)
    if len(addrs) >= 3:
      ints = (ctypes.c_int * 64).from_address(addrs[2])
      print("  ints[64]:", list(ints), flush=True)
      ints16 = (ctypes.c_int * 16).from_address(addrs[2])
      print("  ints[0:16]:", list(ints16), flush=True)
    if len(addrs) >= 2:
      xs = (ctypes.c_float * 16).from_address(addrs[1])
      print("  act[0:16]:", [round(v, 6) for v in xs], flush=True)
    if len(addrs) >= 4:
      ws = (ctypes.c_ubyte * 16).from_address(addrs[3])
      print("  w[0:16]:", list(ws), flush=True)
    os_ = (ctypes.c_float * 8).from_address(addrs[0])
    print("  out[0:8] before:", [round(v, 6) for v in os_], flush=True)
  return _orig(self, *args, **kwargs)


CPUProgram.__call__ = probe

ckpt = sys.argv[1] if len(sys.argv) > 1 else \
  "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
kv, _ = gguf_parse(ckpt)
from tinygrad.llm.tokenizer import SimpleTokenizer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")
try:
  ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
except Exception:
  arch = kv["general.architecture"]
  vocab = kv.get("tokenizer.ggml.tokens") and len(kv["tokenizer.ggml.tokens"]) or kv[f"{arch}.vocab_size"]
  ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]

model, _ = Transformer.from_gguf(ckpt, max_context=512)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp = Tensor([0.0])
var = UOp.variable("start_pos", 0, 511)
out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
print(f"[probe] eager prefill done; targets seen: {sorted(seen)}", flush=True)
if len(seen) < len(TARGETS):
  pos = len(ids)
  for _ in range(4):
    out = model(out, (var.bind(pos),), tp).realize(); pos += 1
print(f"[probe] decode steps done; targets seen: {sorted(seen)}", flush=True)
