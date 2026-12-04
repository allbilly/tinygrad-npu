#!/usr/bin/env python3
"""Time the three regions of CapturedJit.__call__ over one warm prefill.

The profile arithmetic leaves 83.13 ms outside every counter. Because the prefill JIT captures the
whole forward, run_linear is entered once, so that remainder can only be jit.py's own work:
_prepare_jit_inputs, run_linear, and the per-forward `_symbolic_ret` substitute(walk=True).
"""
import pathlib, sys
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split; thread_split.install()
if len(sys.argv) > 1 and sys.argv[1] == "replay":
    from tinygrad.llm.kernels import replay_c as RC
    RC.install()
from tinygrad import Tensor
import tinygrad.engine.jit as J
from tinygrad.engine.jit import JIT_TIMES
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
for _ in range(3): model(pt,(vs,),tp).realize()
for k in JIT_TIMES: JIT_TIMES[k]=0.0
J.JIT_PROFILE=True
import time; t0=time.perf_counter(); model(pt,(vs,),tp).realize(); wall=(time.perf_counter()-t0)*1e3
J.JIT_PROFILE=False
print(f"mode {'replay' if 'RC' in dir() else 'stock'}")
print(f"wall                 {wall:8.2f} ms")
for k in ("prep_ms","run_linear_ms","symbolic_ret_ms"):
    print(f"{k:20} {JIT_TIMES[k]:8.2f} ms")
print(f"outside all three    {wall-sum(JIT_TIMES[k] for k in ('prep_ms','run_linear_ms','symbolic_ret_ms')):8.2f} ms")
