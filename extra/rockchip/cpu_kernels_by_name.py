#!/usr/bin/env python3
"""Per-kernel-name CPU time over one warm 128-token prefill, and the reference's matching row.

The counter-based decomposition leaves 785.9 ms of non-fused CPU kernels against a reference
691.2, plus ~124 ms that my named list does not account for. This itemises it directly by wrapping
CPUProgram.__call__ (which covers every CPU kernel, fused ones included) and bucketing by name.
"""
import collections, pathlib, statistics as st, sys, time
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split; thread_split.install()
from tinygrad import Tensor
from tinygrad.runtime.ops_cpu import CPUProgram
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
acc=collections.defaultdict(lambda:[0,0.0]); on=[False]
orig=CPUProgram.__call__
def wrapped(self,*a,**k):
    if not on[0]: return orig(self,*a,**k)
    t0=time.perf_counter(); r=orig(self,*a,**k); d=(time.perf_counter()-t0)*1e3
    b=acc[self.name]; b[0]+=1; b[1]+=d
    return r
CPUProgram.__call__=wrapped
for _ in range(3): model(pt,(vs,),tp).realize()
acc.clear(); on[0]=True
t0=time.perf_counter(); model(pt,(vs,),tp).realize(); wall=(time.perf_counter()-t0)*1e3
on[0]=False; CPUProgram.__call__=orig
fused=sum(v[1] for k,v in acc.items() if k.startswith("rockchip_linear_"))
print(f"wall {wall:.1f} ms   cpu kernels {sum(v[1] for v in acc.values()):.1f}   fused {fused:.1f}   non-fused {sum(v[1] for k,v in acc.items() if not k.startswith('rockchip_linear_')):.1f}")
print(f"{'kernel':38} {'calls':>6} {'ms':>9}")
import json
pathlib.Path("docs/rknpu/results/cpu_by_name.json").write_text(json.dumps({k:{"calls":v[0],"ms":v[1]} for k,v in sorted(acc.items(), key=lambda kv:-kv[1][1])}, indent=1))
for k,(c,ms) in sorted(acc.items(), key=lambda kv:-kv[1][1])[:20]:
    tag="" if not k.startswith("rockchip_linear_") else "  (fused)"
    print(f"{k[:38]:38} {c:6} {ms:9.2f}{tag}")
