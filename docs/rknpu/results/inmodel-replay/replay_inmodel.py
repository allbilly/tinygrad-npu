#!/usr/bin/env python3
"""Replay one in-model kernel on its own argument buffers.

The in-model penalty is the last unexplained number: `E_2_16_32_4` costs 49.1 us isolated but 102 us
in-model, uniformly, and cold weights (+7%), denormals (1.0005) and data dependence (1.33x) are all
excluded. Two explanations remain:

  (a) the effective data/environment is the cause -- replaying the kernel on the *model's own bytes*
      should reproduce ~102 us;
  (b) the in-model kernel differs from the captured source (the capture predates the attention and
      qkv changes) -- replaying the captured source should stay near ~50 us.

`Compiled.per_call` stores, for every call, the descriptor list that produced its arguments, so the
exact pointers are recoverable at run time. This arms on the first `run` after warm-up, copies every
buffer the kernel will read, then compiles the captured source and times it on those copies.

  make -C docs/rknpu inmodel-replay
"""
from __future__ import annotations
import ctypes, pathlib, statistics as st, sys, time

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "docs/rknpu/results/split-bench"))
import decode_measure as dm

import thread_split

thread_split.install()
from tinygrad.llm.kernels import replay_c as RC

RC.REPLAY_SOURCE_OUT = None
RC.MAX_CALLS_PER_SEG = 1
RC.install()

import bench_kernel as BK
from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
TARGET = "E_2_16_32_4"
CAP = 1 << 20          # the kernel reads ~64 KB; 1 MB keeps the layout without copying a whole tensor

arm = {"on": False}
sets: list[dict] = []
orig_run = RC.Compiled.run


def run(self, ctx, opaque_runner):
  if arm["on"]:
    arm["on"] = False
    for entry in self.per_call:
      if entry[0] == "store": continue          # per_call mixes stores in; `names` only covers calls
      _, ast, descs = entry
      if ast.src[0].arg.function_name != TARGET: continue
      slots = []
      for d in descs:
        if d[0] == "b":
          b = ctx.input_uops[d[1]].buffer
          # run() passes `buf + b.offset + descriptor offset`; omitting b.offset shifts every read
          base = b.get_buf(b.device) + getattr(b, "offset", 0) + d[2]
          n = min(CAP, max(0, b.nbytes - d[2]))
          slots.append(("b", ctypes.string_at(base, n), n))
        elif d[0] == "v":
          slots.append(("v", int(ctx.var_vals[d[2]]), 0))
        else:
          slots.append(("c", int(d[2]), 0))
      if len(sets) < 64:
        sets.append({"slots": slots})
  return orig_run(self, ctx, opaque_runner)


RC.Compiled.run = run


def main() -> int:
  w = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
  model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
  out = model(Tensor(list(w.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  pos = len(w.prompt_ids)
  for _ in range(14): out = model(out, (var.bind(pos),), tp).realize(); pos += 1
  arm["on"] = True
  out = model(out, (var.bind(pos),), tp).realize()
  print(f"captured {len(sets)} in-model argument sets for {TARGET}", flush=True)
  if not sets: return 1

  src = BK.source_for(TARGET).read_text()
  lib = BK.build(src, "inmodel", TARGET)
  # rebuild numpy views over the captured bytes so the kernel sees the model's own data
  import numpy as np
  times, firsts, ok = [], [], True
  for s in sets:
    keep = [np.frombuffer(b, dtype=np.uint8) for kind, b, n in s["slots"] if kind == "b"]
    it = iter(keep)
    arr = (ctypes.c_void_p * len(s["slots"]))()
    for i, (kind, val, n) in enumerate(s["slots"]):
      arr[i] = next(it).ctypes.data if kind == "b" else val
    ts = []
    evict = np.ones(64 << 20, np.uint8)      # 64 MB: larger than L3, so each call starts cold
    for k in range(9):
      if k % 2: evict[:] = k                # evict between calls, never inside the timed region
      t0 = time.perf_counter(); getattr(lib, TARGET)(ctypes.c_void_p(ctypes.addressof(arr)))
      ts.append((time.perf_counter() - t0) * 1e6)
    times.append(st.median(ts))
    firsts.append(ts[0])            # first touch of this layer's bytes, which is what the model pays
  times.sort()
  q = lambda p: times[min(len(times) - 1, int(p * len(times)))]
  print(f"replayed on the model's own bytes: min {times[0]:.1f}  p25 {q(.25):.1f}  med {st.median(times):.1f}  "
        f"p75 {q(.75):.1f}  max {times[-1]:.1f} us", flush=True)
  firsts.sort()
  print(f"first touch per set: min {firsts[0]:.1f}  med {st.median(firsts):.1f}  max {firsts[-1]:.1f} us", flush=True)
  print(f"isolated reference (synthetic buffers): 48.7 us    in-model measured: 102 us", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
