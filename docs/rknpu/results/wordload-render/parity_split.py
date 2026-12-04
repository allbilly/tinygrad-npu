#!/usr/bin/env python3
"""Boundary parity for the split+word-load variants, on the model's own argument buffers.

The earlier harness printed "0/0 compared sets" because its slot-kind test was wrong. This one prints
the kind histogram it actually captured, so a silent skip is visible, and compares the output buffer
of the current kernel against the transformed kernel (word loads + four-way split) on identical copies
of every captured argument set.

`generated_ids` is not a gate (sampled; the baseline's own runs diverge at token 0). This is the
boundary gate: same inputs, same buffers, byte comparison of the output.

  make -C docs/rknpu parity-split
"""
from __future__ import annotations
import collections, ctypes, pathlib, subprocess, sys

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
TARGETS = ("r_16_32_4", "E_2_16_32_4")
CAP = 1 << 20
arm = {"on": False}
captured: dict[str, list] = collections.defaultdict(list)
sources: dict[str, str] = {}
orig_run = RC.Compiled.run


def run(self, ctx, opaque_runner):
  if arm["on"]:
    arm["on"] = False
    for entry in self.per_call:
      if entry[0] == "store": continue
      _, ast, descs = entry
      try:
        name = ast.src[0].arg.function_name
      except Exception:
        continue
      if name not in TARGETS: continue
      sources.setdefault(name, ast.src[2].arg)
      slots = []
      for d in descs:
        if d[0] == "b":
          b = ctx.input_uops[d[1]].buffer
          base = b.get_buf(b.device) + getattr(b, "offset", 0) + d[2]
          n = min(CAP, max(0, int(getattr(b, "nbytes", 0)) - d[2]))
          slots.append(("b", ctypes.string_at(base, n)))
        elif d[0] == "v":
          slots.append(("v", int(ctx.var_vals[d[2]])))
        else:
          slots.append(("c", int(d[2])))
      captured[name].append(slots)
  return orig_run(self, ctx, opaque_runner)


RC.Compiled.run = run


def build(tag: str, name: str, src: str):
  c = pathlib.Path(f"/tmp/opencode/ps_{tag}_{name}.c"); so = pathlib.Path(f"/tmp/opencode/ps_{tag}_{name}.so")
  c.write_text(src)
  r = subprocess.run(["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
                      "-o", str(so), str(c), str(ROOT / "extra/rockchip/librkpool.so")],
                     capture_output=True, text=True)
  if r.returncode: raise SystemExit(f"{tag}/{name}: {r.stderr[:500]}")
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

  for name in TARGETS:
    sets = captured.get(name, [])
    if not sets or name not in sources:
      print(f"{name}: captured {len(sets)} sets, source {'yes' if name in sources else 'NO'}")
      continue
    kinds = collections.Counter(k for s in sets for k, _ in s)
    print(f"\n{name}: {len(sets)} sets, slot kinds {dict(kinds)}")
    cur = sources[name]
    rew = thread_split.transform(cur)
    print(f"  current: {'_part' in cur=} {cur.count('rk_pack_load4')} sites | "
          f"transformed: {'_part' in rew=} {rew.count('rk_pack_load4')} sites")
    A, B = build("cur", name, cur), build("tx", name, rew)
    fA, fB = getattr(A, name), getattr(B, name)
    compared = bad = 0; worst = 0.0
    for slots in sets:
      outs = []
      for fn in (fA, fB):
        keep = [np.frombuffer(v, np.uint8) for k, v in slots if k == "b"]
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
        if a.size == b.size: worst = max(worst, float(np.nanmax(np.abs(a - b))))
    print(f"  byte-equal on {compared-bad}/{compared} compared sets | worst |diff| {worst:g}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
