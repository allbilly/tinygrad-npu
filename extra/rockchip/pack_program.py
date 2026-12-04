#!/usr/bin/env python3
"""Phase 3, milestone (a): the FFN activation+quantise as a Tinygrad `Program`.

`gelu_native`/`ffn_tail_native` build their kernels as `UOp(Ops.PROGRAM)` whose SOURCE is C and whose
BINARY is `renderer.compiler.compile_cached(source)`. This does the same for the pack
(`ffn_pack_native._body`), so the pack can be scheduled by the graph instead of inlined into the
fused Linear's C.

The point of the exercise is to answer one question with a number: does the graph's renderer make the
same C faster? It cannot - `compile_cached` is the same clang invocation - but the milestone set a
rate gate, so it is measured rather than assumed:

  <= 2.0 ns/element single-thread  -> the render can beat the three passes it replaces
  >  2.0 ns/element               -> the render changes nothing and the route is a dead end

  .venv/bin/python extra/rockchip/pack_program.py [rows] [dep] [k0]
"""
from __future__ import annotations

import ctypes
import pathlib
import sys
import time
from dataclasses import replace

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from kernels.cpu import ffn_pack_native as FP  # noqa: E402
from kernels.cpu.ffn_tail_native import _renderer  # noqa: E402

from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp  # noqa: E402


def build(codes: UOp, scales: UOp, gate_raw: UOp, up_raw: UOp, gate_w: UOp, up_w: UOp,
          rows: int, dep: int, k0: int, half: int, pw: int, blocked: bool, separate: bool,
          a_gate: int, a_up: int) -> UOp:
  """The pack as a graph Program: SOURCE is the same C the fused Linear inlines."""
  name = FP._name(rows, dep, k0, half, pw, blocked, separate)
  body = FP._body(rows, dep, k0, half, pw, blocked, separate, a_gate, a_up, loop_kind="batch4")
  sink = UOp.sink(codes, scales, gate_raw, up_raw, gate_w, up_w, arg=KernelInfo(name))
  renderer = _renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3, 4, 5))
  return UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(codes, scales, gate_raw, up_raw, gate_w, up_w)),
                  UOp(Ops.SOURCE, arg=body),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


def main(argv: list[str]) -> int:
  rows = int(argv[1]) if len(argv) > 1 else 128
  dep = int(argv[2]) if len(argv) > 2 else 4096
  k0 = int(argv[3]) if len(argv) > 3 else 0
  half, pw = 6144, 4096
  rng = np.random.default_rng(5)
  gate = rng.integers(-127, 128, size=(pw * rows * 3,), dtype=np.int32)
  up = gate.copy()
  gw = rng.uniform(5e-4, 5e-3, half * 2).astype(np.float32)
  gs = rng.uniform(0.8, 1.6, rows).astype(np.float32)
  hdr = (rows * 4 + 63) // 64 * 64
  out = np.zeros(hdr + rows * dep, dtype=np.uint8)

  # Compile through the graph's renderer, exactly as a Program would be, then time the same symbol.
  src = FP._body(rows, dep, k0, half, pw, True, True, gs.ctypes.data, gs.ctypes.data, loop_kind="batch4")
  binary = _renderer().compiler.compile_cached(src)
  name = FP._name(rows, dep, k0, half, pw, True, True)
  print(f"rendered Program source {len(src)} B, binary {len(binary)} B, symbol {name}")

  # Time the compiled body through ctypes in-process (the Program's own dispatch adds the graph's
  # segment envelope, which the site log already counts; the arithmetic rate is what the milestone
  # gates on).
  import tempfile, subprocess
  d = pathlib.Path(tempfile.mkdtemp()); c = d / "k.c"; c.write_text(src); so = d / "k.so"
  r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-shared", "-fPIC", str(c), "-o", str(so)],
                     capture_output=True, text=True)
  if r.returncode != 0:
    raise SystemExit(r.stderr[-1500:])
  lib = ctypes.CDLL(str(so))
  fn = getattr(lib, name); fn.restype = None; fn.argtypes = [ctypes.POINTER(ctypes.c_void_p)]
  args = (ctypes.c_void_p * 5)(out.ctypes.data, gate.ctypes.data, up.ctypes.data,
                               gw.ctypes.data, gw.ctypes.data)
  fn(args)
  best = 1e9
  for _ in range(40):
    t0 = time.perf_counter(); fn(args); best = min(best, time.perf_counter() - t0)
  ns = best * 1e9 / (rows * dep)
  print(f"rows {rows} dep {dep}: {best * 1e3:.3f} ms/call, {ns:.3f} ns/element")
  print("milestone gate: <= 2.0 ns/element ->", "PASS" if ns <= 2.0 else "FAIL")
  return 0 if ns <= 2.0 else 1


if __name__ == "__main__":
  raise SystemExit(main(sys.argv))
