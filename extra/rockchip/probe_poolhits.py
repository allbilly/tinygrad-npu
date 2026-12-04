#!/usr/bin/env python3
"""Did the in-kernel rk_run call actually reach the pool? Reads fused_stats[3]."""
import pathlib, sys
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split; thread_split.install()
from kernels.npu import npu_linear as NL
from tinygrad import Device, Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
CKPT="/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
PROMPT=("The history of the printing press begins with movable type in East Asia. "*12)
kv,_=gguf_parse(CKPT); tok=SimpleTokenizer.from_gguf_kv(kv); ids=tok.encode(PROMPT)[:128]
model,_=Transformer.from_gguf(CKPT,max_context=160)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
NL.PARALLEL_DEQUANT=True; NL._FUSED_PROGRAMS.clear(); NL._FUSED_PLANS.clear()
dev=Device["ROCKCHIP"]; hw=dev.hw
pt=Tensor(ids,dtype="int32").reshape(1,128); tp=Tensor([0.0])
vs=UOp.variable("start_pos",0,150).bind(0)
labels = {4:"sync_to", 5:"sync_from", 6:"dequant", 7:"quantise"}
for i in range(3):
    before = list(hw.fused_stats)
    model(pt,(vs,),tp).realize()
    d = [hw.fused_stats[j]-before[j] for j in range(len(before))]
    print(f"prefill {i}: pool_hits={d[3]:4d}  submit={d[0]/1e6:7.1f} ms  "
          + "  ".join(f"{labels[j]}={d[j]/1e6:6.1f}" for j in (7,4,5,6)), flush=True)
    if i == 2:
        tot = (d[0]+d[4]+d[5]+d[6]+d[7])/1e6
        elems = 88.53e6
        print(f"  host half (quant+syncs+dequant) = {(d[7]+d[4]+d[5]+d[6])/1e6:.1f} ms")
        print(f"  dequant bandwidth = {elems*8/(d[6]/1e9)/1e9:.1f} GB/s  (peak 33.79)")
