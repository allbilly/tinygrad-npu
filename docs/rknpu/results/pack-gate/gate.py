#!/usr/bin/env python3
"""Logits gate for the FFN pack, at the row's own prefill geometry.

The pack changes the down projection's input from "graph quantise of an fp32 activation" to "int8
codes written by the pack kernel", so its gate is the model's logits, not a digest of a buffer.
`loop_band` is additionally claimed bitwise against `loop_onepass`, which this checks directly: if
the two pack loops produce the same logits as each other and differ from the no-pack path by less
than the row's relative-RMS bar, then the loop change is numerically inert and only the pack's own
numerics remain to judge.

  DEV=CPU python docs/rknpu/results/pack-gate/gate.py off|pack|band
"""
from __future__ import annotations

import hashlib
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[4]  # the checkout root
sys.path.insert(0, str(ROOT / "extra" / "rockchip"))
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
import numpy as np  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

MODE = sys.argv[1] if len(sys.argv) > 1 else "off"
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
IDS = ROOT / "docs/rknpu/results/ref-gemma4-body/input_ids.json"

NL.FFN_PACK_NATIVE = MODE in ("pack", "band")
NL.FFN_PACK_SEPARATE = "wide" in MODE
NL.FFN_PACK_NATIVE = MODE.startswith("pack") or MODE.startswith("band")
NL.PACK_ONEPASS = True
NL.PACK_POOL = False
NL.PACK_BAND = MODE == "band"

model, _ = Transformer.from_gguf(CKPT, max_context=512)
NL.fuse_linears(model)
NL.replace_linears(model)
NL.prepare_linears(model)
ids = __import__("json").loads(IDS.read_text())
assert len(ids) == 128, len(ids)
prompt = Tensor(ids, dtype="int32").reshape(1, 128)
pos = UOp.variable("start_pos", 0, 150).bind(0)
tp = Tensor([0.0])
out = model(prompt, (pos,), tp).realize()
logits = out.numpy()[-1].astype(np.float64)
print(f"mode {MODE}  pack={NL.FFN_PACK_NATIVE} band={NL.PACK_BAND}")
print(f"logits_sha256_16 {hashlib.sha256(out.numpy()[-1].tobytes()).hexdigest()[:16]}")
np.save(f"/home/orangepi/pr/tinygrad/docs/rknpu/results/pack-gate/logits-{MODE}.npy", logits)
print(f"argmax {int(logits.argmax())}  sum {logits.sum():.6f}")
