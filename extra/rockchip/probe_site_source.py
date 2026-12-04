#!/usr/bin/env python3
"""Name the big elementwise kernels: what does `E_524288_3` (30.4 ms, 20 calls) actually compute?

The site census prices classes, not operations. `E_524288_3` is the third-largest elementwise site in
the gemma4 prefill and has no obvious owner, so this probe schedules the prefill graph once without
`replay_c` (whose segments hide the individual kernels) and prints the source of every elementwise
kernel above a size threshold, with its input shapes and dtypes.

Usage: DEV=CPU .venv/bin/python extra/rockchip/probe_site_source.py [--ckpt PATH] [--min 262144]
"""
from __future__ import annotations

import argparse, collections, pathlib, re, sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))

import thread_split  # noqa: E402

thread_split.install()

from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.uop.ops import Ops, UOp  # noqa: E402


def kernel_of(u: UOp):
  """The kernel UOp inside a schedule item, or None."""
  stack = [u]
  while stack:
    x = stack.pop()
    if x.op is Ops.KERNEL:
      return x
    stack.extend(x.src)
  return None


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", default="/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/"
                                    "google_gemma-4-E2B-it-Q8_0.gguf")
  ap.add_argument("--prompt", type=int, default=128)
  ap.add_argument("--min", type=int, default=262144)
  ap.add_argument("--no-npu", action="store_true",
                  help="leave the linears as plain CPU GEMMs; the elementwise graph is identical "
                       "and no submit reaches the device (an eager NPU forward soft-resets it)")
  args = ap.parse_args()

  from tinygrad.llm.model import Transformer
  from kernels.npu import npu_linear as NL

  model, _ = Transformer.from_gguf(args.ckpt, max_context=512)
  if not args.no_npu:
    NL.fuse_linears(model)
    NL.replace_linears(model)
    NL.prepare_linears(model)

  ids = [int(x) for x in pathlib.Path("docs/rknpu/results/ref-gemma4-body/input_ids.json").read_text()
         .strip("[]").replace(",", " ").split()][:args.prompt]
  assert len(ids) == args.prompt, len(ids)
  prompt = Tensor(ids, dtype="int32").reshape(1, args.prompt)
  temperature = Tensor([0.0])
  v = UOp.variable("start_pos", 0, 511)
  pos = v.bind(0)

  out = model(prompt, (pos,), temperature)
  sched = out.schedule()

  names = collections.Counter()
  seen = set()
  for si in sched:
    k = kernel_of(si.ast)
    if k is None:
      continue
    info = k.arg
    name = getattr(info, "function_name", "?")
    names[name] += 1
    bufs = si.bufs
    numel = bufs[0].max_numel() if bufs else 1
    if numel < args.min or name in seen:
      continue
    seen.add(name)
    print(f"\n=== {name}  out numel {numel}  dtype {bufs[0].dtype if bufs else '?'}  "
          f"bufs {len(bufs)}  occurrences {names[name]}", flush=True)
    for i, b in enumerate(bufs):
      print(f"  buf[{i}] {b.dtype} shape {b.shape} bytes {b.max_numel()*b.dtype.itemsize}", flush=True)
    src = next((s.arg for s in k.src if s.op is Ops.SOURCE), "")
    if src:
      print("  --- source ---", flush=True)
      for line in src.splitlines():
        print("  " + line, flush=True)
  print("\nall elementwise kernel names over threshold:", flush=True)
  for name, n in names.most_common():
    if name.startswith("E_"):
      print(f"  {name:28s} x{n}", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
