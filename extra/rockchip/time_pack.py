#!/usr/bin/env python3
"""Time the fused pack on real ffn-tail shapes, and the four passes it replaces, same data."""
import ctypes, pathlib, statistics as st, subprocess, sys, tempfile, time
import numpy as np
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import pack_ffn_tail as PACK

def build(src, name):
  d = pathlib.Path(tempfile.mkdtemp()); (d/"k.c").write_text(src)
  so = d/"lib.so"
  r = subprocess.run(["clang","-shared","-fPIC","-O2","-o",str(so),str(d/"k.c")],capture_output=True,text=True)
  assert r.returncode == 0, r.stderr[:400]
  return ctypes.CDLL(str(so)), d

def timeit(fn, n=30):
  fn()
  ts=[]
  for _ in range(n):
    t0=time.perf_counter(); fn(); ts.append((time.perf_counter()-t0)*1e3)
  return st.median(ts)

def main():
  for M,N in ((64,9216),(128,9216)):
    rng=np.random.default_rng(0)
    g=np.ascontiguousarray(((rng.random((M,N))-0.5)*20).astype(np.float32))
    u=np.ascontiguousarray(((rng.random((M,N))-0.5)*20).astype(np.float32))
    y=np.zeros((M,N),np.float32); codes=np.zeros((M,N),np.int8); scales=np.zeros(M,np.float32)
    # four-pass equivalent: silu (swiglu.c form) + quantise, on materialised fp32
    sw_src=(HERE/"swiglu.c").read_text().replace("N_ELEM",str(M*N))
    sw,_=build(sw_src,"swiglu")
    def four_pass():
      a=(ctypes.c_void_p*3)(y.ctypes.data,g.ctypes.data,u.ctypes.data); sw.rk_swiglu(a)
      largest=np.abs(y).max(axis=1); sc=np.maximum(largest/127.0,1e-8).astype(np.float32)
      codes[:] = np.clip(np.rint(y/sc[:,None]),-127,127).astype(np.int8); scales[:]=sc
    t4 = timeit(four_pass)
    # the fused pack
    src=PACK.emit(M,N); lib,_=build(src,"pack")
    gi=np.ascontiguousarray((rng.random((M,N))*2000-1000).astype(np.int32))
    ui=np.ascontiguousarray((rng.random((M,N))*2000-1000).astype(np.int32))
    gs=np.full(M,0.001,np.float32); gw=np.full(N,0.001,np.float32)
    scratch=np.zeros(3*M*N,np.float32); co=np.zeros((M,N),np.int8); so_=np.zeros(M,np.float32)
    args=(ctypes.c_void_p*9)(gi.ctypes.data,gs.ctypes.data,gw.ctypes.data,ui.ctypes.data,
                             gs.ctypes.data,gw.ctypes.data,co.ctypes.data,so_.ctypes.data,scratch.ctypes.data)
    tp = timeit(lambda: lib.rockchip_ffn_pack(args))
    print(f"M={M} N={N}: four-pass {t4:6.3f} ms   fused pack {tp:6.3f} ms   delta {tp-t4:+6.3f} ms")
  return 0

if __name__ == "__main__":
  raise SystemExit(main())
