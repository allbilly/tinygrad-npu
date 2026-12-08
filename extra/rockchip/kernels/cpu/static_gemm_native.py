"""Prepared AltUp projections with FP16 weights and FP32 accumulation.

Ported from the reference tree's `tinygrad/llm/kernels/rockchip_static.py`
(sha256 `ccf2dcec8560017821d51d39e282f133ccb2b7eb84e0fb0aafc4812f9b1fdf0b`) and
`rockchip_static.c` (sha256 `04e7539678968204b48ac5e4d466ca38c06fb4f7c1d600ff20b8ffe24129ed50`),
the row the Gemma3n production recipe pins with `ONPU_STATIC_GEMM_ROWS=8`. The `.c` body is
copied byte-for-byte; only the renderer location, the pool hook and the module path are adapted
to this tree. The kernel reads an 8-column-blocked FP16 table (`(n/8, k, 8)`) and accumulates
each dot product over `k` in FP32.

`prepare` snapshots one bounded FP16 CPU matrix. `configure` installs the two AltUp projection
hook lists on a Gemma3n model; `gemma3n._decode` still runs `x @ w.T` when a hook is absent, so
an unsupported model keeps the generic graph. Prepare before JIT capture: the packed table is
captured as a constant input.
"""
from __future__ import annotations
import functools, math
from dataclasses import replace
from pathlib import Path
from typing import Callable

from tinygrad import Tensor, dtypes
from tinygrad.helpers import getenv
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp
from kernels.cpu.scan_native import _renderer

_HERE = Path(__file__).resolve().parent
# The .c bodies live at extra/rockchip/ because probes outside this package read them there;
# inside kernels/cpu the wrapper sits two levels below that directory.
_SRC = _HERE.parent.parent
MAX_CAPACITY = 4096
# Production recipe's 8-row prepared GEMM. 4 vs 8 is bitwise (check_static_gemm); the
# wall-time difference is the reason the recipe pins 8. No env flag: the config is the code.
STATIC_GEMM_ROW_BLOCK = 8
MAX_DIMENSION = 4096
MAX_BYTES = 256 * 1024**2


def _pool_ready() -> bool:
  try:
    import thread_split
    return thread_split.pool_ready()
  except Exception:
    return False


def _pooled_source(source: str) -> str:
  """Replace the C pthread fan-out with this tree's in-process pool dispatch."""
  start = source.index('  Work work[4];unsigned long ids[3];int created[3];')
  end = source.index('\n}', start)
  replacement = '''  Work work[4];
   for(int i=0;i<4;i++)work[i]=(Work){out,x,w,rows,k,n,padded,blocks*i/4*8,blocks*(i+1)/4*8};
   void *args[4]={work,0,0,0};
   if(RK_DISPATCH(static_pool_callback,args,4)!=0)for(int i=0;i<4;i++)worker(work+i);'''
  source = source[:start] + replacement + source[end:]
  needle = 'static void static_gemm('
  assert source.count(needle) == 1, 'static_gemm moved'
  callback = 'static void static_pool_callback(void **args,int unused,int group) {\n  (void)unused;worker(((Work*)args[0])+group);\n}\n'
  return source.replace(needle, callback + needle)


def _eight_row_source(source: str) -> str:
  """Emit an 8-row block ahead of the 4-row one; each output keeps the same depth order."""
  statements = ['    for(;row+8<=rows;row+=8) {']
  statements += ['      F4 ' + ','.join(f'l{i}={{0}},h{i}={{0}}' for i in range(8)) + ';']
  statements += ['      const float ' + ','.join(f'*x{i}=x+(size_t)(row+{i})*k' for i in range(8)) + ';']
  statements += ['      for(int depth=0;depth<k;depth++) {',
                 '        const __fp16 *wptr=w+(size_t)(column/8)*k*8+depth*8;',
                 '        F4 lo=__builtin_convertvector(*(const H4*)wptr,F4),hi=__builtin_convertvector(*(const H4*)(wptr+4),F4);']
  statements += [f'        l{i}=l{i}+x{i}[depth]*lo;h{i}=h{i}+x{i}[depth]*hi;' for i in range(8)]
  statements += ['      }', '      float *p=out+(size_t)row*n+column;']
  statements += [f'      put(p+{i}*n,l{i},left<4?left:4);if(left>4)put(p+{i}*n+4,h{i},left-4);' for i in range(8)]
  statements += ['    }']
  needle = '    for(;row+4<=rows;row+=4) {'
  assert source.count(needle) == 1, '4-row block moved'
  return source.replace(needle, '\n'.join(statements) + '\n' + needle)


@functools.cache
def _program(out: UOp, inp: UOp, packed: UOp, capacity: int, rows: int, depth: int, columns: int,
             pooled: bool, row_block: int) -> UOp:
  if type(row_block) is not int or row_block not in (4, 8):
    raise ValueError('Invalid static GEMM row block')
  # This tree's CPUProgram passes one packed `void *args` pointer (see `kernels/cpu/scan_native`),
  # while the reference tree passes typed arguments. The row count is baked because this tree's
  # CPU HCQ batch builder fails on the reference's separate scalar-store sibling kernel
  # (`compiler_llvm.py:53`, `%reg_0` type mismatch); concrete rows keep the static kernel the only
  # call in the graph. Only the entry is adapted; `static_gemm` below is the reference body.
  source = (_SRC / 'static_gemm.c').read_text() + f'''
void rockchip_cpu_static_gemm(void *args) {{
  float *out = *(float**)args;
  const float *input = *((const float**)args + 1);
  const __fp16 *weight = *((const __fp16**)args + 2);
  static_gemm(out,input,weight,{rows},{depth},{columns},4);
  for(unsigned long i=(unsigned long){rows}*{columns};i<{capacity*columns}UL;i++)out[i]=0;
}}
'''
  if row_block == 8:
    source = _eight_row_source(source)
  links: tuple[tuple[str, str], ...] = ()
  if pooled:
    import thread_split
    source, links = thread_split.POOL_PRELUDE + _pooled_source(source), thread_split.DATA_LINKS
  inputs = (out, inp, packed)
  sink = UOp.sink(*inputs, arg=KernelInfo('rockchip_cpu_static_gemm'))
  renderer = _renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2), data_links=links)
  return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=inputs), UOp(Ops.SOURCE, arg=source),
                                         UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(source))))


def _apply(x: Tensor, *, source: Tensor, packed: Tensor, columns: int, depth: int, pooled: bool) -> Tensor:
  rows = math.prod(x.shape[:-1])
  capacity = math.prod(x.max_shape[:-1])
  # A symbolic row count would need the reference's scalar count buffer, whose sibling store this
  # tree's CPU HCQ path cannot compile (see `_program`); keep the generic matmul for that case.
  if (x.device != 'CPU' or x.dtype is not dtypes.float or x.ndim < 2 or x.shape[-1] != depth
      or not isinstance(rows, int) or not isinstance(capacity, int) or not 1 <= rows <= capacity <= MAX_CAPACITY):
    return x @ source.T
  out = Tensor.empty(*x.max_shape[:-1], columns, device='CPU', dtype=dtypes.float).custom_kernel(
    x.pad_to(x.max_shape).contiguous(), packed,
    fxn=lambda o, a, w: _program(o, a, w, capacity, rows, depth, columns, pooled,
                                 STATIC_GEMM_ROW_BLOCK))[0]
  return out.shrink(tuple((0, n) for n in (*x.shape[:-1], columns)))


def prepare(weight: Tensor, *, pooled: bool | None = None) -> Callable[[Tensor], Tensor]:
  """Snapshot immutable weights before JIT capture; prepare again after changing them.

  `pooled=None` uses the in-process pool when `thread_split.install()` has loaded it, and the
  C pthread fan-out otherwise. Both paths run the same arithmetic on the same table.
  """
  if (weight.device != 'CPU' or weight.dtype is not dtypes.half or weight.ndim != 2
      or not all(isinstance(n, int) and 1 <= n <= MAX_DIMENSION for n in weight.shape)):
    raise ValueError('Static CPU projections require a bounded FP16 CPU matrix')
  if pooled is None:
    pooled = _pool_ready()
  if type(pooled) is not bool or pooled and not _pool_ready():
    raise ValueError('Pooled static projections require the in-process CPU pool')
  columns, depth = weight.shape
  assert isinstance(columns, int) and isinstance(depth, int)
  packed = weight.pad(((0, (-columns) % 8), (0, 0))).reshape(-1, 8, depth).permute(0, 2, 1).contiguous().realize()
  # A partial retains the cache without adding derived tensors to state_dict.
  return functools.partial(_apply, source=weight, packed=packed, columns=columns, depth=depth, pooled=pooled)


def configure(model, enabled: bool = True) -> int:
  """Prepare AltUp's static projections before tracing the model's JITs."""
  if type(enabled) is not bool:
    raise ValueError('Static CPU projection selection must be a bool')
  names = (('altup_proj', 'altup_input_projections'), ('altup_unembd_proj', 'altup_output_projections'))
  if not enabled:
    for _, hook in names:
      if hasattr(model, hook):
        delattr(model, hook)
    return 0
  tables = [getattr(model, name, None) for name, _ in names]
  weights = [table.get('weight') if isinstance(table, dict) else None for table in tables]
  if any(not isinstance(w, Tensor) or w.device != 'CPU' or w.dtype is not dtypes.half or w.ndim != 3
         or not all(isinstance(n, int) and 1 <= n <= MAX_DIMENSION for n in w.shape) for w in weights):
    return configure(model, enabled=False)
  typed_weights = [w for w in weights if isinstance(w, Tensor)]
  if sum(w.nbytes() for w in typed_weights) > MAX_BYTES:
    return configure(model, enabled=False)
  count = 0
  for (_, hook), weight in zip(names, typed_weights):
    branches = weight.shape[0]
    assert isinstance(branches, int)
    setattr(model, hook, [prepare(weight[index]) for index in range(branches)])
    count += branches
  return count
