#!/usr/bin/env python3
"""Boundary parity: the current in-model kernel vs its word-load rewrite, on the model's own bytes.

`generated_ids` is sampled and cannot gate this (the ledger says so: the baseline's own runs diverge
at token 0). The rewrite must be bit-exact at the call boundary, so this captures the 48 real argument
sets of `E_2_16_32_4`, runs the current source and the `word_loads` variant on identical copies, and
compares the output buffer byte for byte.

  make -C docs/rknpu parity-wordload
"""
from __future__ import annotations
import ctypes, pathlib, subprocess, sys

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
sets: list[list[tuple[str, bytes]]] = []
src_holder: dict[str, str] = {}
orig_run = RC.Compiled.run


def run(self, ctx, opaque_runner):
  if arm["on"]:
    arm["on"] = False
    for entry in self.per_call:
      if entry[0] == "store": continue
      _, ast, descs = entry
      if ast.src[0].arg.function_name != TARGET: continue
      src_holder.setdefault("src", ast.src[2].arg)
      slots = []
      for d in descs:
        if d[0] == "b":
          b = ctx.input_uops[d[1]].buffer
          base = b.get_buf(b.device) + getattr(b, "offset", 0) + d[2]
          slots.append(("b", ctypes.string_at(base, min(CAP, max(0, b.nbytes - d[2])))))
        elif d[0] == "v": slots.append(("v", int(ctx.var_vals[d[2]])))
        else: slots.append(("c", int(d[2])))
      sets.append(slots)
  return orig_run(self, ctx, opaque_runner)


RC.Compiled.run = run


def build(tag: str, src: str):
  c = pathlib.Path(f"/tmp/opencode/par_{tag}.c"); so = pathlib.Path(f"/tmp/opencode/par_{tag}.so")
  c.write_text(src)
  r = subprocess.run(["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
                      "-o", str(so), str(c), str(ROOT / "extra/rockchip/librkpool.so")],
                     capture_output=True, text=True)
  if r.returncode: raise SystemExit(r.stderr[:600])
  return ctypes.CDLL(str(so))


def main() -> int:
  w = dm.Workload.read(ROOT / "extra/rockchip/oracle-prompt.json")
  model, _ = Transformer.from_gguf(CKPT, max_context=dm.CONTEXT)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, dm.CONTEXT - 1)
  out = model(Tensor(list(w.prompt_ids), dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
  pos = len(w.prompt_ids)
  for _ in range(4): out = model(out, (var.bind(pos),), tp).realize(); pos += 1
  arm["on"] = True
  out = model(out, (var.bind(pos),), tp).realize()
  print(f"captured {len(sets)} argument sets", flush=True)
  if not sets or "src" not in src_holder: return 1

  cur = src_holder["src"]
  rew = thread_split.word_loads(cur)
  print(f"current: {cur.count('rk_pack_load4')} sites | rewritten: {rew.count('rk_pack_load4')} sites", flush=True)
  A, B = build("cur", cur), build("rew", rew)
  fA, fB = getattr(A, TARGET), getattr(B, TARGET)
  bad = 0; worst = 0.0; compared = 0
  for i, slots in enumerate(sets):
    if not any(k == "b" for k, _ in slots): continue      # no buffer slots: nothing to compare
    outs = []
    for fn in (fA, fB):
      keep = [np.frombuffer(b, np.uint8) for k, b in slots if k == "b"]
      if not keep: break
      it = iter(keep)
      arr = (ctypes.c_void_p * len(slots))()
      for j, (k, v) in enumerate(slots):
        arr[j] = (next(it).ctypes.data if k == "b" else v)
      fn(ctypes.c_void_p(ctypes.addressof(arr)))
      outs.append(bytes(keep[0]))
    if len(outs) != 2: continue
    compared += 1
    if outs[0] != outs[1]:
      bad += 1
      a = np.frombuffer(outs[0], np.float32); b = np.frombuffer(outs[1], np.float32)
      worst = max(worst, float(np.nanmax(np.abs(a - b))))
  print(f"byte-equal on {compared-bad}/{compared} compared sets (of {len(sets)} captured) | worst |diff| {worst:g}")
  return 0 if bad == 0 else 2


if __name__ == "__main__":
  raise SystemExit(main())
