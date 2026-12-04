#!/usr/bin/env python3
"""Print the runtime geometry the wide FFN pack is built with.

The one-pack form depends on three numbers that no document can be trusted for: the activation
depth (`pack.half`), the plane width (`pack.pw`), and whether gate/up are one buffer or two
(`pack.separate`). A wrong `half` scans past the planes; a wrong `stride` makes groups 1/2 read
group 0. This prints them from the model itself, plus every packed down plan's window.

  DEV=CPU .venv/bin/python extra/rockchip/probe_packwide_geometry.py
"""
from __future__ import annotations

import json
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))

import thread_split  # noqa: E402

thread_split.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402

from kernels.npu import npu_linear as NL  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
IDS = HERE.parents[1] / "docs/rknpu/results/ref-gemma4-body/input_ids.json"


def main() -> int:
  NL.FFN_PACK_NATIVE = True
  NL.PACK_BATCH4 = True
  NL.FFN_PACK_WIDE = True
  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)

  seen: set = set()
  real = NL.ffn_gateup_activation

  def wrapped(linear, x, half=0):
    out = real(linear, x, half)
    if isinstance(out, tuple):
      pack = out[1]
      key = (pack.rows, pack.half, pack.pw, pack.blocked, pack.separate)
      if key not in seen:
        seen.add(key)
        print(f"pack rows={pack.rows} half={pack.half} pw={pack.pw} blocked={pack.blocked} "
              f"separate={pack.separate}", flush=True)
    return out

  NL.ffn_gateup_activation = wrapped
  import tinygrad.llm.model as LM
  LM.FFN_TAIL_ACTIVATION = wrapped

  ids = json.loads(IDS.read_text())[:128]
  prompt = Tensor(ids, dtype="int32").reshape(1, 128)
  temperature = Tensor([0.0])
  pos_zero = UOp.variable("start_pos", 0, 511).bind(0)
  model(prompt, (pos_zero,), temperature).realize()

  rows = []
  for plan in NL._FUSED_PLANS.values():
    k = plan.key
    if k.pack is not None:
      rows.append((k.k, k.k_offset, k.payload_stride, k.m, k.m_rows, k.row_stride))
  for r in sorted(set(rows), key=lambda t: (t[0], t[1], t[2])):
    print(f"down k={r[0]} k_offset={r[1]} payload_stride={r[2]} m={r[3]} m_rows={r[4]} "
          f"row_stride={r[5]}", flush=True)
  print(f"distinct down geometries: {len(set(rows))}")
  print(f"pack geometries: {len(seen)}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
