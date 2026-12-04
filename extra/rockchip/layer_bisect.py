#!/usr/bin/env python3
"""Layer-truncation bisection: per-layer cost against N=1..32, with counter-based splits.

The reference spends 1,199.94 ms over 32 layers (37.5 ms/layer). If our deficit is uniform the
ttft-vs-N slope is constant; if it is concentrated, the slope bends.

Truncating `model.blk` invalidates the captured JIT, so each N gets a fresh TinyJit (the same
object the constructor builds) -- otherwise every N would silently run the full 32-layer graph.
"""
import argparse, pathlib, sys
import numpy as np
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split; thread_split.install()
from tinygrad import Tensor
from tinygrad.engine.jit import TinyJit
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL
CKPT="/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
PROMPT=("The history of the printing press begins with movable type in East Asia. "*12)
def temp():
  try: return float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text())/1000
  except OSError: return float("nan")
ap=argparse.ArgumentParser(); ap.add_argument("--ns",default="1,2,4,8,16,32"); a=ap.parse_args()
kv,_=gguf_parse(CKPT); tok=SimpleTokenizer.from_gguf_kv(kv); ids=tok.encode(PROMPT)[:128]
model,_=Transformer.from_gguf(CKPT,max_context=160)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
full=list(model.blk); dev=None
import tinygrad
from tinygrad import Device
dev=Device["ROCKCHIP"]; hw=dev.hw
pt=Tensor(ids,dtype="int32").reshape(1,128); tp=Tensor([0.0]); vs=UOp.variable("start_pos",0,150).bind(0)
print(f"{'N':>3} {'ttft ms':>9} {'ms/layer':>9} {'submit':>8} {'quant':>7} {'dequant':>8} {'temp':>6}")
for N in [int(x) for x in a.ns.split(",")]:
    model.blk = full[:N]
    model.prefill_jit = TinyJit(model.forward)      # force a re-capture for this depth
    NL._FUSED_PROGRAMS.clear(); NL._FUSED_PLANS.clear(); NL._FUSED_PLANS.clear()
    model(pt,(vs,),tp).realize()                     # warm-up / capture
    b=[hw.fused_stats[i] for i in (0,4,6)]
    import time; t=temp(); t0=time.perf_counter(); model(pt,(vs,),tp).realize(); ms=(time.perf_counter()-t0)*1e3
    d=[hw.fused_stats[i]-b[j] for j,i in enumerate((0,4,6))]
    print(f"{N:3} {ms:9.1f} {ms/N:9.2f} {d[0]/1e6:8.1f} {d[1]/1e6:7.1f} {d[2]/1e6:8.1f} {t:6.1f}", flush=True)
