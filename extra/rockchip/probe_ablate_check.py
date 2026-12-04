"""Did the ablation patch actually reach the kernel? Compare 4 greedy ids with and without it."""
import sys, pathlib, hashlib
HERE=pathlib.Path("extra/rockchip").resolve(); sys.path.insert(0,str(HERE))
import decode_measure as dm
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC; RC.install()
import tinygrad.codegen as CG
import numpy as np
from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL
from kernels.cpu import attn_native as AN
ck=sys.argv[1]
QK, PV = AN.QK_NEW, AN.PV_NEW
QK_SKIP = """    for (int j = 0; j <= last; j++) { sc[0][j] = 0.0f; sc[1][j] = 0.0f; }"""
ids=list(dm.Workload.read(HERE/"oracle-prompt.json").prompt_ids)
model,_=Transformer.from_gguf(ck, max_context=512)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp,var=Tensor([0.0]), UOp.variable("start_pos",0,511)
def run(arm):
  AN.QK_NEW = QK_SKIP if arm=="skip" else QK
  AN._PROGRAM.clear(); CG.to_program_cache.clear(); model.prefill_jit.reset(); model.rollout_jit.reset()
  src = AN._source(1, 512, 16, 8, 128, False, True)
  lg=model(Tensor(ids,dtype="int32").reshape(1,len(ids)),(var.bind(0),),tp).realize().numpy()
  out=[int(lg.reshape(-1).argmax())]
  for i in range(3):
    lg=model(Tensor([out[-1]],dtype="int32").reshape(1,1),(var.bind(len(ids)+i),),tp).realize().numpy()
    out.append(int(lg.reshape(-1).argmax()))
  return hashlib.sha256(src.encode()).hexdigest()[:12], out
a=run("full"); b=run("skip")
print("full src", a[0], "ids", a[1])
print("skip src", b[0], "ids", b[1])
print("source changed:", a[0]!=b[0], " ids changed:", a[1]!=b[1])
