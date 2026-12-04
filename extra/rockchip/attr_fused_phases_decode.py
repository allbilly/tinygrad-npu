#!/usr/bin/env python3
"""The fused Linear's C-side counters across a DECODE window (m=1), per token.

`attr_fused_phases.py` reads the same counters over a 128-token prefill, and the prefill split does not
transfer: at m=1 the quantise is one row, the dequantise is n floats, and the fixed per-call cost dominates.
That fixed cost is the only lever left on the small-model decode deficits (Qwen2-0.5B is 1.15 ms/token
behind oNPU over 127 submits), and it is either cache maintenance (fixable in the C wrapper) or ioctl
setup (fixable only by fewer submits).

Counters (from the fused C): [0] submit ns, [1] calls, [2] tasks, [3] quant pool hits, [4] quantise ns,
[5] dequant pool hits, [6] dequantise ns. Residual = wall - submit - quantise - dequantise is the syncs plus
the call/setup overhead.

  DEV=CPU .venv/bin/python extra/rockchip/attr_fused_phases_decode.py <gguf> [steps]
"""
from __future__ import annotations

import pathlib
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  pin the A76 cluster before any worker exists
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()

from tinygrad import Device, Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = sys.argv[1]
STEPS = int(sys.argv[2]) if len(sys.argv) > 2 else 32


def main() -> int:
  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)
  pt = Tensor([1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)], dtype="int32").reshape(1, 128)
  tp = Tensor([0.0])
  vs = UOp.variable("start_pos", 0, 511).bind(0)
  for _ in range(3):
    out = model(pt, (vs,), tp).realize()
  tok = int(out.numpy().reshape(-1)[0]) if out.numpy().size else 1

  hw = Device["ROCKCHIP:0"].hw
  # One warm decode step first: the m=1 plans and their segments are emitted on the first such call.
  model(Tensor([[tok]], dtype="int32"), (UOp.variable("start_pos", 0, 511).bind(128),), tp).realize()

  base = [hw.fused_stats[i] for i in range(8)]
  pos = 129
  t0 = time.perf_counter()
  cur = tok
  for _ in range(STEPS):
    v = UOp.variable("start_pos", 0, 511).bind(pos)
    out = model(Tensor([[cur]], dtype="int32"), (v,), tp).realize()
    cur = int(out.numpy().reshape(-1)[0]) if out.numpy().size else 1
    pos += 1
  wall = (time.perf_counter() - t0) * 1e3
  d = [(hw.fused_stats[i] - base[i]) for i in range(8)]

  calls, tasks = d[1], d[2]
  # Slot map (npu_linear.py:755-756 and 729-745): [0] submit ns, [4] quantise ns, [5] BOTH cache-maintenance
  # syncs, [6] dequantise ns, [7] submit user ns. [5] is the sync, not a pool counter: reading it as
  # "dequant pool hits" is what the first version of this probe printed (7.7e6 "hits" of 4064 calls).
  submit, quant, deq, sync = d[0] / 1e6, d[4] / 1e6, d[6] / 1e6, d[5] / 1e6
  per = STEPS
  counted = submit + quant + deq
  print(f"decode window            {STEPS} steps, wall {wall:8.2f} ms = {wall/per:6.2f} ms/token")
  print(f"fused calls / tasks      {calls:6d} / {tasks:6d}   = {calls/per:6.1f} calls/token")
  print(f"  submit (device)        {submit:8.2f} ms  {submit/per:6.2f} ms/token  {100*submit/wall:5.1f}%  "
        f"{submit/calls*1e3:6.1f} us/call")
  print(f"  quantise (host)        {quant:8.2f} ms  {quant/per:6.2f} ms/token  {100*quant/wall:5.1f}%  "
        f"{quant/calls*1e3:6.1f} us/call")
  print(f"  dequantise (host)      {deq:8.2f} ms  {deq/per:6.2f} ms/token  {100*deq/wall:5.1f}%  "
        f"{deq/calls*1e3:6.1f} us/call")
  print(f"  syncs (both)           {sync:8.2f} ms  {sync/per:6.2f} ms/token  {100*sync/wall:5.1f}%  "
        f"{sync/calls*1e3:6.1f} us/call")
  print(f"  residual (setup)       {wall-counted-sync:8.2f} ms  {(wall-counted)/per:6.2f} ms/token  "
        f"{100*(wall-counted)/wall:5.1f}%  {(wall-counted)/calls*1e3:6.1f} us/call")
  print(f"quant pool hits          {d[3]} of {calls}")
  print(f"dequant pool hits        {d[13] if len(d)>13 else 'n/a'}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
