#!/usr/bin/env python3
"""Per-geometry dequantise throughput for the real prefill shapes.

Aggregate dequantise is 11.1 GB/s while the same loop on the same pooled plane buffer reaches
23.8 GB/s standalone. The model's plans are built at capture time, so a __call__ wrapper sees
nothing during execution; instead each real (m,n,k) is built and driven directly, and the C-side
dequantise counter (fused_stats[6]) gives the dequantise time exactly.
"""
import pathlib, statistics as st, sys
import numpy as np
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split; thread_split.install()
from tinygrad import Device, Tensor
from kernels.npu import npu_linear as NL

GEOMS = [(64,9216,2560,64),(64,2560,4096,96),(64,8192,2560,24),(64,4096,2560,24),
         (64,10240,2560,8),(64,32,2560,96),(128,2560,1024,32),(1,24576,2560,10)]

def main():
  dev = Device["ROCKCHIP:0"]; hw = dev.hw
  rng = np.random.default_rng(0)
  print(f"{'geometry m_n_k':20} {'calls':>5} {'quant ms/c':>10} {'deq ms/c':>9} {'deq GB/s':>8}")
  tm=te=tqsum=0.0
  for m,n,k,calls in GEOMS:
    codes = rng.integers(-127,128,size=n*k,dtype=np.int16).astype(np.int8)
    w = dev.allocate(n*k); dev.allocator._copyin(w, memoryview(bytearray(codes.tobytes())))
    sc = (np.abs(rng.standard_normal(n)).astype(np.float32)/127.0)
    ws = dev.allocate(n*4); dev.allocator._copyin(ws, memoryview(bytearray(sc.tobytes())))
    x = Tensor(((np.arange(m*k,dtype=np.float32)%97)/97.0-0.5).reshape(m,k),device="CPU").contiguous().realize()
    NL._FUSED_PROGRAMS.clear(); NL._PLANE_POOL.clear(); NL._PAYLOAD_POOL.clear()
    plan = NL._FusedInt8Plan(dev,m=m,n=n,k=k,depth_in=k,cores=3,column_offset=0,row_stride=k,row_offset=0,
                             k_offset=0,weight_dma=w.dma,w_scale_addr=ws.addr)
    for _ in range(3): plan(x).realize()
    tq=[]; td=[]
    for _ in range(9):
      bq=hw.fused_stats[4]; bd=hw.fused_stats[6]; plan(x).realize()
      tq.append((hw.fused_stats[4]-bq)/1e6); td.append((hw.fused_stats[6]-bd)/1e6)
    q=st.median(tq); ms=st.median(td); e=m*n
    tm+=ms*calls; te+=e*calls; tqsum+=q*calls
    print(f"{f'{m}_{n}_{k}':20} {calls:5} {q:10.3f} {ms:9.3f} {e*8/ms/1e6:8.1f}")
  print(f"{'WEIGHTED AGGREGATE':20} {sum(g[3] for g in GEOMS):5} {tqsum:10.2f} {tm:9.2f} {te*8/tm/1e6:8.1f}")
  print(f"quantise total {tqsum:.2f} ms over the prefill; dequantise total {tm:.2f} ms")
main()
