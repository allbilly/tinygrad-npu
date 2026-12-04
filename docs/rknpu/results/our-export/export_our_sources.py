#!/usr/bin/env python3
"""Export OUR decode-geometry kernels (source + object), for a direct diff against the reference set.

Same mechanism as `ref-export/ref_export_sources.py`: every PROGRAM carries its rendered text in
`src[2]` (Ops.SOURCE) and its object in `src[3]`, so no compiler hook is involved. Armed on the first
decode step after warm-up, one file per distinct kernel.

Output: `results/our-export/export/plan0/<name>__<sha>.c|.o`, directly comparable with
`results/ref-export/export/plan0/`.

  make -C docs/rknpu export-ours
"""
from __future__ import annotations
import hashlib, pathlib, re, sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
sys.path.insert(0, str(ROOT / "extra/rockchip")); sys.path.insert(0, str(ROOT))
import decode_measure as dm

import thread_split

thread_split.install()
from tinygrad.llm.kernels import replay_c as RC

RC.REPLAY_SOURCE_OUT = None
RC.install()

from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
OUT = HERE / "export" / "plan0"
arm = {"on": False}
rows: dict[str, tuple[str, bytes]] = {}
orig_run = RC.Compiled.run


def run(self, ctx, opaque_runner):
  if arm["on"]:
    arm["on"] = False
    for entry in self.per_call:
      if entry[0] == "store": continue
      _, ast, _d = entry
      try:
        name = re.sub(r"\x1b\[[0-9;]*m", "", str(ast.src[0].arg.function_name))
        src, obj = ast.src[2].arg, ast.src[3].arg
        if isinstance(src, str) and isinstance(obj, (bytes, bytearray)):
          rows.setdefault(name, (src, bytes(obj)))
      except Exception:
        continue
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
  OUT.mkdir(parents=True, exist_ok=True)
  for name, (src, obj) in rows.items():
    dg = hashlib.sha256(obj).hexdigest()[:12]
    (OUT / f"{name}__{dg}.c").write_text(src)
    (OUT / f"{name}__{dg}.o").write_bytes(obj)
  print(f"[our-export] {len(rows)} kernels -> {OUT}", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
