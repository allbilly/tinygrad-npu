"""Do the two engines see the same input and produce the same output?

The reference ran `prompt128.txt`, whose token ids are saved in `ref-gemma4-body/input_ids.json`,
and greedy-decoded `"This is a very accurate and concise desc..."`. Our row harness uses synthetic
ids, so no comparison has ever been possible. This feeds the reference's own ids to our model and
prints the greedy continuation, which is the premise every timing comparison rests on.

  DEV=CPU .venv/bin/python extra/rockchip/probe_same_ids.py [tokens]
"""
from __future__ import annotations

import json, pathlib, sys
sys.path.insert(0, "/home/orangepi/pr/tinygrad/extra/rockchip")
import decode_measure  # noqa: F401
import thread_split; thread_split.install()
import numpy as np
from kernels.npu import npu_linear as NL
from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
# Prefer the ids the reference actually tokenised (dumped by the probe); the file in the results
# tree is filler.
_ids_path = pathlib.Path("docs/rknpu/results/ref_ids.jsonl")
if _ids_path.exists():
    cands = [json.loads(l) for l in _ids_path.read_text().splitlines() if l.strip()]
    pick = next((c for c in cands if len(c["ids"]) == 128 and "Rockchip" in c["text"]), None) or \
           max(cands, key=lambda c: len(c["ids"]))
    ids = pick["ids"]
    print(f"ids from {_ids_path} (text {pick['text'][:50]!r}, {len(ids)} tokens)")
else:
    ids = json.loads(pathlib.Path("docs/rknpu/results/ref-gemma4-body/input_ids.json").read_text())
n = int(sys.argv[1]) if len(sys.argv) > 1 else 8
kv, _ = gguf_parse(CK)
try:
    tok = SimpleTokenizer.from_gguf_kv(kv)
except Exception:
    tok = None
model, _ = Transformer.from_gguf(CK, max_context=512)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
var = UOp.variable("start_pos", 0, 511)
TEMPERATURE = 0.0
out = model(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), TEMPERATURE).realize()
import numpy as _np
print(f"first-step output: shape {tuple(out.shape)} value {int(out.item())} "
      f"-> {vocab[int(out.item())]!r}")
gen = []
for i in range(n):
    nxt = int(out.item())
    gen.append(nxt)
    # the harness feeds the previous LOGITS back, with the next position bound
    out = model(out, (var.bind(len(ids) + i),), TEMPERATURE).realize()
print("prompt ids (first 8):", ids[:8], "len", len(ids))
print("greedy ids:", gen)
vocab = kv["tokenizer.ggml.tokens"]
pieces = [vocab[i] for i in gen]
print("greedy pieces:", pieces)
print("greedy text (vocab join):", repr("".join(pieces).replace("\u2581", " ")))
if tok is not None:
    try: print("greedy text:", repr(tok.decode(gen)))
    except Exception as e: print("greedy text: <decode failed>", e)
else:
    print("greedy text: <tokenizer preset unsupported; compare ids instead>")
