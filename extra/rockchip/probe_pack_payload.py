#!/usr/bin/env python3
"""Per-block payload diff between the pack arm and the shipped quantiser, inside the model.

The pack arm's logits differ from the shipped path by relative RMS 0.0396, and both proposed causes
were refuted: the shipped quantiser is per K group (`npu_linear.py:2076` `depth_in = min(k, depth -
k_offset)`), and the pack is bitwise with `ffn_tail_native`, which is bitwise at the model logits.
This names the block instead of guessing: it runs one prefill and dumps every down plan's payload
(scales + codes) keyed by the plan's geometry, so the two arms can be compared byte for byte.

The payload is written on the CPU before the submit, so a difference here is a difference in the
codes; if every payload matches, the logits difference is outside the FFN (the arm's
`ple_gather_calls` 2 -> 4 is then the lead).

  DEV=CPU .venv/bin/python extra/rockchip/probe_pack_payload.py off /tmp/off.json
  DEV=CPU .venv/bin/python extra/rockchip/probe_pack_payload.py on  /tmp/on.json
"""
from __future__ import annotations

import ctypes
import hashlib
import json
import os
import pathlib
import struct
import sys

sys.path.insert(0, "/home/orangepi/pr/tinygrad/extra/rockchip")
import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
import thread_split  # noqa: E402

thread_split.install()

from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.llm.tokenizer import SimpleTokenizer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")


def main(arm: str, out_path: str) -> int:
  if arm == "on":
    NL.FFN_PACK_NATIVE = True
  if os.environ.get("PACK_POOL", "1") == "0":
    NL.PACK_POOL = False
  kv, _ = gguf_parse(CK)
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:128]
  except Exception:
    vocab = len(kv["tokenizer.ggml.tokens"])
    ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(CK, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model)
  NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
  prompt = Tensor(ids, dtype="int32").reshape(1, -1)
  for _ in range(2):
    model(prompt, (var.bind(0),), tp).realize()
  model(prompt, (var.bind(0),), tp).realize()

  records = []
  for plan in NL._FUSED_PLANS.values():
    key = getattr(plan, "key", None)
    if key is None or not hasattr(plan, "payload"):
      continue
    if key.raw_out:            # gate/up planes, not a quantised activation
      continue
    size = plan.payload.size
    blob = ctypes.string_at(plan.payload.addr, size)
    header = key.header
    # Every row's activation scale: `header/4` floats, contiguous. The whole-buffer sha is invalid
    # (pooled tails keep stale bytes), so the scales and a code sample are the comparable region.
    nscale = max(1, header // 4)
    scales = struct.unpack(f"{nscale}f", blob[:nscale * 4])
    scales_sha = hashlib.sha256(blob[:nscale * 4]).hexdigest()[:16]
    records.append({
        "key": [key.m, key.n, key.k, key.k_offset, key.column_offset, key.depth_in],
        "packed": key.pack is not None,
        "pack_geom": list(key.pack) if key.pack is not None else None,
        "sha": hashlib.sha256(blob).hexdigest()[:16],
        "size": size,
        "scales": list(scales),
        "scales_sha": scales_sha,
        "codes_probe": list(blob[header:header + 64]),
        "row_codes": {str(r): list(blob[header + r * key.k: header + r * key.k + 32]) for r in (16, 17)},
    })
  # The pack geometry the model actually passes, which the offline checker has to match. A wrong
  # `pw` or `separate` here reads different columns and moves a row's max without moving most codes.
  geoms = sorted({tuple(r["pack_geom"]) for r in records if r["pack_geom"] is not None})
  print(f"{arm}: pack geometries in use: {geoms}", flush=True)
  pathlib.Path(out_path).write_text(json.dumps(records, indent=1) + "\n")
  raws = sorted({(getattr(pl.key, "n", None), getattr(pl.key, "m", None))
                 for pl in NL._FUSED_PLANS.values()
                 if getattr(pl, "key", None) is not None and getattr(pl.key, "raw_out", False)})
  print(f"{arm}: raw_out (n, m) plans: {raws}", flush=True)
  print(f"{arm}: {len(records)} payloads, {sum(r['packed'] for r in records)} packed, wrote {out_path}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main(sys.argv[1], sys.argv[2]))
