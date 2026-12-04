"""Why does the decode step report `segs 0`? Print replay_c's own rejection reasons per node."""
import sys, pathlib
HERE=pathlib.Path("extra/rockchip").resolve(); sys.path.insert(0,str(HERE))
import decode_measure as dm
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.install()
from tinygrad import Tensor
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL
ck=sys.argv[1]
ids=list(dm.Workload.read(HERE/"oracle-prompt.json").prompt_ids)
model,_=Transformer.from_gguf(ck, max_context=512)
NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
tp,var=Tensor([0.0]), UOp.variable("start_pos",0,511)
RC.stats.update({"linear":0,"segs":0,"calls_c":0,"calls_py":0,"fell_back":0,"built":0})
model(Tensor(ids,dtype="int32").reshape(1,len(ids)),(var.bind(0),),tp).realize()
RC.stats.update({"linear":0,"segs":0,"calls_c":0,"calls_py":0,"fell_back":0,"built":0})
for i in range(3):
  model(Tensor([100+i],dtype="int32").reshape(1,1),(var.bind(len(ids)+i),),tp).realize()
print("stats:", {k:v for k,v in RC.stats.items() if k in ("linear","segs","calls_c","calls_py","fell_back","built","segments")})
print("reasons:", RC.stats.get("reasons"))
