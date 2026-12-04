"""Prefill logits hash for an arbitrary checkpoint: same model, weights and prompt, replay arm.

The shipped gate (extra/rockchip/logits_hash.py) is hardcoded to the 4B. This runs the same code path
on a smaller checkpoint so the packing-cleanup change can be compared against the stashed tree cheaply.
"""
import hashlib
import pathlib
import sys

import numpy as np

sys.path.insert(0, str(pathlib.Path("extra/rockchip").resolve()))
import thread_split  # noqa: E402

thread_split.install()
from tinygrad.llm.kernels import replay_c as mod  # noqa: E402

mod.NATIVE = True
mod.install()
mod.REPLAY_SOURCE_OUT = None
import tinygrad.llm.model as M  # noqa: E402
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.llm.tokenizer import SimpleTokenizer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

M.LOGITS_OUT = True
CKPT = sys.argv[1]
PROMPT = "The history of the printing press begins with movable type in East Asia. " * 12
kv, _ = gguf_parse(CKPT)
tok = SimpleTokenizer.from_gguf_kv(kv)
ids = tok.encode(PROMPT)[:128]
model, _ = Transformer.from_gguf(CKPT, max_context=160)
NL.fuse_linears(model)
NL.replace_linears(model)
NL.prepare_linears(model)
pt = Tensor(ids, dtype="int32").reshape(1, 128)
tp = Tensor([0.0])
vs = UOp.variable("start_pos", 0, 150).bind(0)
model(pt, (vs,), tp).realize()  # warm-up / capture
out = model(pt, (vs,), tp).realize().numpy()
last = np.asarray(out).reshape(-1)[-4096:].astype(np.float32)
print("HASH", hashlib.sha256(np.ascontiguousarray(last).tobytes()).hexdigest()[:16],
      "finite", np.isfinite(last).all(), flush=True)
