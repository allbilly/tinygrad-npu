#!/usr/bin/env python3
"""Call the in-model kernel at its own address vs our build of the captured source, same arguments.

The open number: `E_2_16_32_4` costs 102 us in-model and 62.7 us when the captured source is replayed
on copies of the model's own bytes. Two candidates are left:

  (a) the in-model code or its placement -- calling `rt.buf.buf` should reproduce ~102 us;
  (b) the census context (per-call timer, CPU state) -- the same address should give ~63 us.

This calls both on the *same live argument buffers*: the in-model function by address, and a fresh
build of the captured source on identical copies. Nothing else differs.

  make -C docs/rknpu inmodel-addr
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

import numpy as np
import bench_kernel as BK
from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
TARGET = "E_2_16_32_4"
CAP = 1 << 20

arm = {"on": False}
calls: list[dict] = []
calls_blob: dict = {}
orig_run = RC.Compiled.run


def run(self, ctx, opaque_runner):
  if arm["on"]:
    arm["on"] = False
    for entry in self.per_call:
      if entry[0] == "store": continue
      _, ast, descs = entry
      if ast.src[0].arg.function_name != TARGET: continue
      raw, copy = [], []
      for d in descs:
        if d[0] == "b":
          b = ctx.input_uops[d[1]].buffer
          base = b.get_buf(b.device) + getattr(b, "offset", 0) + d[2]
          n = min(CAP, max(0, b.nbytes - d[2]))
          raw.append(("b", base))
          copy.append(("b", ctypes.string_at(base, n)))
        elif d[0] == "v":
          raw.append(("v", int(ctx.var_vals[d[2]]))); copy.append(("v", int(ctx.var_vals[d[2]])))
        else:
          raw.append(("c", int(d[2]))); copy.append(("c", int(d[2])))
      rt = RC._R.get_runtime("CPU", ast)
      # the program's own ELF bytes: the only way to see the in-model kernel's code, since the
      # compiler hook never sees its source (M115)
      try:
        blob = ast.src[3].arg
        if isinstance(blob, (bytes, bytearray)) and "elf" not in calls_blob:
          calls_blob["elf"] = bytes(blob)
        # `to_program` stores the rendered source as Ops.SOURCE in the PROGRAM, so the *current*
        # source is reachable without the compiler hook that M115 showed never fires for these
        src_uop = ast.src[2]
        if getattr(src_uop, "op", None) is not None and src_uop.op.name == "SOURCE" and "src" not in calls_blob:
          calls_blob["src"] = src_uop.arg
      except Exception:
        pass
      calls.append({"raw": raw, "copy": copy, "addr": rt.buf.buf})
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
  print(f"captured {len(calls)} calls, first at 0x{calls[0]['addr']:x}", flush=True)
  if not calls: return 1

  lib = BK.build(BK.source_for(TARGET).read_text(), "addrcmp", TARGET)
  ours_fn = getattr(lib, TARGET)
  theirs = ctypes.CFUNCTYPE(None, ctypes.c_void_p)(calls[0]["addr"])

  # Build every argument array once. Copy-arm page faults and allocation are then outside every timed
  # region, and both arms rotate over the same call sequence.
  raw_args, copy_args, keep = [], [], []
  for c in calls:
    a = (ctypes.c_void_p * len(c["raw"]))()
    for i, (kind, val) in enumerate(c["raw"]): a[i] = val
    raw_args.append(a)
    b = (ctypes.c_void_p * len(c["copy"]))()
    for i, (kind, val) in enumerate(c["copy"]):
      if kind == "b":
        arr = np.frombuffer(val, np.uint8); keep.append(arr); b[i] = arr.ctypes.data
      else: b[i] = val
    copy_args.append(b)

  def timeit(fn, arrays, reps=9):
    ts = []
    for r in range(reps):
      a = arrays[r % len(arrays)]
      t0 = time.perf_counter(); fn(ctypes.c_void_p(ctypes.addressof(a))); ts.append((time.perf_counter() - t0) * 1e6)
    return st.median(ts)

  a_in = timeit(theirs, raw_args)
  a_out = timeit(ours_fn, copy_args)
  a_in2 = timeit(theirs, raw_args)
  print(f"in-model function by address  : {a_in:7.2f} / {a_in2:7.2f} us/call", flush=True)
  print(f"our build on identical copies : {a_out:7.2f} us/call", flush=True)
  print(f"ratio {st.median([a_in, a_in2])/a_out:.2f}x   (census in-model 102 us, copies alone 62.7 us)", flush=True)
  if "src" in calls_blob:
    dest = pathlib.Path("/tmp/opencode/inmodel_E_2_16_32_4.c"); dest.write_text(calls_blob["src"])
    print(f"in-model SOURCE written: {dest} ({len(calls_blob['src'])} chars, has entry: {'void E_2_16_32_4' in calls_blob['src']})", flush=True)
  if "elf" in calls_blob:
    dest = pathlib.Path("/tmp/opencode/inmodel_E_2_16_32_4.o"); dest.write_bytes(calls_blob["elf"])
    print(f"in-model object written: {dest} ({len(calls_blob['elf'])} B)", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
