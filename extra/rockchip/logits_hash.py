#!/usr/bin/env python3
"""SHA-256 of the prefill logits, with and without the compiled-C replay.

The archived results/parity/nosplit hashes predate the ffn_down OOB fix, so they cannot gate a
change on this tree. The valid comparison is replay vs no-replay here: same model, same weights,
same prompt, one warm-up, then hash the last-token logits.
"""
import hashlib, os, pathlib, sys
import numpy as np
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split; thread_split.install()
mod = None
if os.environ.get("NO_REPLAY") != "1":
    from tinygrad.llm.kernels import replay_c as mod
    mod.NATIVE = True
    mod.install()
from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL
CKPT="/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
PROMPT=("The history of the printing press begins with movable type in East Asia. "*12)
kv,_=gguf_parse(CKPT); tok=SimpleTokenizer.from_gguf_kv(kv); ids=tok.encode(PROMPT)[:128]
model,_=Transformer.from_gguf(CKPT,max_context=160)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
pt=Tensor(ids,dtype="int32").reshape(1,128); tp=Tensor([0.0]); vs=UOp.variable("start_pos",0,150).bind(0)
model(pt,(vs,),tp).realize()                       # warm-up / capture
out = model(pt,(vs,),tp).realize().numpy()
last = np.asarray(out).reshape(-1)[-4096:].astype(np.float32)
h = hashlib.sha256(np.ascontiguousarray(last).tobytes()).hexdigest()[:16]
print(f"ARM {'replay' if mod else 'stock'}  logits_sha256_16 {h}  finite={np.isfinite(last).all()}")
