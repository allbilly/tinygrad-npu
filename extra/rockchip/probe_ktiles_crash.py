import sys; sys.path.insert(0,'/home/orangepi/pr/tinygrad/extra/rockchip')
import numpy as np
from tinygrad import Tensor
from kernels.npu import npu_linear as NL
n,k=896,4864
W=(np.random.default_rng(5).standard_normal((n,k))*0.05).astype(np.float32)
def pack(w):
    c,s=(t.realize() for t in NL.pack_weight_int8(Tensor(w),"ROCKCHIP")); return c,s
ca,sa=pack(np.ascontiguousarray(W[:,:4096])); cb,sb=pack(np.ascontiguousarray(W[:,4096:]))
x=(np.random.default_rng(6).standard_normal((1,k))*0.3).astype(np.float32)
xt=Tensor(x).contiguous().realize(); dev=NL._device("ROCKCHIP")
sc=Tensor.cat(sa.reshape(-1), sb.reshape(-1)).contiguous().realize()
pl=NL._fused_plan(dev,1,n,4096,4096,3,0,k,0,0,ca,sc,False,payload_stride=k,plane_slots=2,weight_b=cb,k2=768)
print("BUILT tasks", pl.key.tasks, "out.size", pl.out.size, "out.addr", hex(pl.out.addr), "out.dma", hex(pl.out.dma),
      "payload.addr", hex(pl.payload.addr), "payload.dma", hex(pl.payload.dma), "wscale", hex(int(sc.uop.buffer._buf)), flush=True)
o=pl(xt).realize(); print("RAN", o.shape, flush=True)
