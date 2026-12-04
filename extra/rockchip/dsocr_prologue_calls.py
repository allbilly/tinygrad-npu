#!/usr/bin/env python3
"""Name the calls inside interval 0 of the DSOCR prefill.

Interval 0 is everything before block 0's attention, and it is the one interval where this tree is
behind the reference (+10.43 ms against a 0.56 ms spread). `SITE_SEQUENCE` records every call's
duration in execution order, so the interval can be listed rather than inferred from a per-site table
that aggregates by name.

  DEV=CPU python extra/rockchip/dsocr_prologue_calls.py
"""
from __future__ import annotations

import ctypes, pathlib, sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure  # noqa: E402,F401
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
RC.SITE_TIMING = True
RC.SITE_SEQUENCE = True
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from kernels.npu import q8_experts  # noqa: E402

CKPT = ("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/"
        "DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf")


def main() -> int:
  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  q8_experts.install_q8_experts(model)
  # The input must be a realized contiguous buffer, as `bench_llm` builds it. A lazy view is staged on
  # every forward and the JIT realizes that stage through `Tensor.export`, which substitutes into every
  # in-scope Tensor: measured 12.1 ms per prefill here, and it lands entirely in interval 0 (M619 fixed
  # this in the harness; this probe and its siblings still had the lazy input).
  ids = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128).contiguous().realize()
  tp, vs = Tensor([0.0]), UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs,), tp).realize()
  model(ids, (vs,), tp).realize()   # warm replay, populate the site table
  libs = [ctypes.CDLL(c.lib_path) for c in RC.COMPILED]
  names = [None] * len(RC.SITE_SLOTS)
  for nm, slot in RC.SITE_SLOTS.items(): names[slot] = nm

  def drain():
    ns = (ctypes.c_uint64 * 4096)(); sites = (ctypes.c_int * 4096)(); n = ctypes.c_int(0)
    for lib in libs:
      if hasattr(lib, "replay_sequence"): lib.replay_sequence(ns, sites, ctypes.byref(n))

  def read():
    out = []
    ns = (ctypes.c_uint64 * 4096)(); sites = (ctypes.c_int * 4096)(); n = ctypes.c_int(0)
    for lib in libs:
      if not hasattr(lib, "replay_sequence"): continue
      lib.replay_sequence(ns, sites, ctypes.byref(n))
      out.extend((int(ns[i]), int(sites[i])) for i in range(n.value))
    return out

  drain()
  model(ids, (vs,), tp).realize()
  seq = read()
  first = next((i for i, (_, s) in enumerate(seq) if names[s] and "attn" in names[s]), None)
  if first is None: raise SystemExit("no attention site in the sequence")
  print(f"interval 0 ends at call {first} (first attention site: {names[seq[first][1]]})")
  print(f"{'idx':>4} {'ms':>8}  kernel")
  total = 0.0
  for i, (ns, s) in enumerate(seq[:first]):
    total += ns / 1e6
    print(f"{i:4d} {ns / 1e6:8.3f}  {names[s]}")
  print(f"interval 0 total {total:.3f} ms over {first} calls")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
