from __future__ import annotations
import functools
from tinygrad.codegen import create_linear
from tinygrad.codegen.opt import Opt, OptOps
from tinygrad.codegen.opt.postrange import Scheduler
from tinygrad.dtype import dtypes
from tinygrad.helpers import Target, prod
from tinygrad.renderer import Renderer
from tinygrad.renderer.tc import TensorCore
from tinygrad.uop.ops import AxisType, Ops, UOp

_K = tuple(f"k{i}" for i in range(5))
_N = tuple(f"n{i}" for i in range(4))
CMAC = TensorCore(dtypes.int8, dtypes.int32, ((), _K), ((), _K+_N), ((), _N))

class RockchipCmacRenderer(Renderer):
  tensor_cores = [CMAC]

  def lower(self, ast:UOp) -> tuple[int, int, int, tuple[int, ...]]:
    sched = Scheduler(ast, self)
    sched.apply_opt(Opt(OptOps.TC, 0, (0, 0, 1)))
    end, = sched.ast.src
    store, *outputs = end.src
    dst, reduction = store.src
    if (end.op, store.op, reduction.op, reduction.arg) != (Ops.END, Ops.STORE, Ops.REDUCE, (Ops.ADD, 0)):
      raise ValueError("expected a single reduced WMMA store")
    atom, depth = reduction.src
    if atom.op is not Ops.WMMA or atom.arg[:3] != (CMAC.dims, CMAC.dtype_in, CMAC.threads):
      raise ValueError("expected a scheduled CMAC")
    a,b,acc = atom.src
    if not all(x.op is Ops.INDEX and x.src[0].op is Ops.PARAM for x in (a,b,dst)) or acc.op is not Ops.STACK or any(x.val != 0 for x in acc.src):
      raise ValueError("CMAC needs two buffer inputs and a zero accumulator")
    ranges = {r.arg:r for r in sched.rngs}
    bits = {name:ranges[key] for name,(key,_) in zip(CMAC.base_upcast_axes(), atom.arg[3][1], strict=True)}
    outer = [r for r in outputs if r.axis_type is not AxisType.UPCAST]
    col, = (r for r in outer if r in b.ranges)
    rows = [r for r in outer if r in a.ranges]
    row, = rows or [UOp.const(0)]
    m,n,k = int(row.vmax+1), int(col.vmax+1)*16, int(depth.vmax+1)*32
    # Reconstruct each operand's logical coordinates using its actual fragment slots.
    # Match the complete index expressions: a transpose or a shifted slice must not
    # compile to the same register program just because its buffer has the same size.
    def coord(base:UOp, names:tuple[str, ...], mapping:dict[str, str]) -> UOp:
      for name in reversed(names): base = base*2 + bits[mapping.get(name, name)]
      return base
    ra, rb = CMAC.relabel()
    ak, bk, bn, dn = coord(depth,_K,ra), coord(depth,_K,rb), coord(col,_N,rb), coord(col,_N,{})
    expected = (row*k+ak, (bn//32)*(32*k)+(bk//32)*1024+(bn%32)*32+bk%32, row*n+dn)
    def terms(expr:UOp): return sorted(t.key for t in expr.simplify().split_uop(Ops.ADD))
    for idx, wanted in zip((a,b,dst),expected):
      if terms(idx.src[1]) != terms(wanted): raise ValueError(f"unsupported CMAC index {idx.src[1].render()}")
    return m,n,k,tuple(x.src[0].arg.slot for x in (a,b,dst))

@functools.cache
def compile_int8_cmac(m:int, n:int, k:int) -> tuple[int, int, int, tuple[int, ...]]:
  # Runtime DMA addresses bind to these formal buffers after compilation.
  def param(slot, dtype, shape):
    return UOp.param(slot,dtype,prod(shape),device="ROCKCHIP").replace(op=Ops.EXTERN).reshape(shape)
  a = param(1,dtypes.int8,(m,1,k))
  b = param(2,dtypes.int8,(n//32,k//32,32,32)).permute((0,2,1,3)).reshape((1,n,k))
  out = param(0,dtypes.int32,(m,n))
  dot = (a.cast(dtypes.int32)*b.cast(dtypes.int32)).sum(-1)
  call, = create_linear(out.after(out.store(dot)).sink()).src
  rows,cols,depth,slots = RockchipCmacRenderer(Target("ROCKCHIP")).lower(call.src[0])
  return rows,cols,depth,tuple(call.src[1+s].arg.slot for s in slots)
