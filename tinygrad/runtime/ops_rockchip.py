"""Blocking RK3588 FP16 matrix multiplication through the existing RKNPU driver.

This device executes explicit matrix kernels. Other model operations stay on the
chosen CPU/OpenCL device. Command buffers and packed weights survive JIT replay.
The register recipes are retained from the branch-1500 streaming experiments.
"""
from __future__ import annotations
import array, contextlib, ctypes, fcntl, functools, mmap, os, struct, threading, time, weakref
from dataclasses import dataclass, replace
from typing import Any, Protocol
from tinygrad.device import Allocator, BufferSpec, BufferStorage, Compiled, Device, Program
from tinygrad.renderer.rockchip import compile_int8_cmac
from tinygrad.renderer import TinyELF
from tinygrad.helpers import ceildiv, from_mv, getenv, round_up, to_mv
from tinygrad.runtime.autogen import rockchip as rk
from tinygrad.runtime.support.system import FileIOInterface
from tinygrad.renderer.cstyle import ClangRenderer

_FINITE_HALF_SOURCE = '''typedef unsigned short Half8 __attribute__((aligned(1),ext_vector_type(8)));
static __attribute__((always_inline)) int all_finite_half(const unsigned short *src,unsigned long count) {
  unsigned long i=0;
  Half8 invalid=(Half8)0;
  for(;i+8<=count;i+=8) {
    Half8 bits=*(const Half8*)(src+i);
    invalid|=(bits&(Half8)0x7c00)==(Half8)0x7c00;
  }
  if(__builtin_reduce_or(invalid))return 0;
  for(;i<count;i++)if((src[i]&0x7c00)==0x7c00)return 0;
  return 1;
}'''


@functools.cache
def _finite_program():
  cpu = Device['CPU']
  renderer = ClangRenderer(replace(cpu.renderer.target,renderer='CLANG'))
  source = _FINITE_HALF_SOURCE+'''int finite_half(const unsigned short *src,unsigned long count) {return all_finite_half(src,count);}'''
  program:Any = cpu.runtime(TinyELF(renderer.compiler.compile_cached(source),'finite_half',renderer.target,()))
  program.fxn.restype = ctypes.c_int
  return program


def _cmd(target:int, reg:int, value:int=0) -> int: return (target<<48)|((value&0xffffffff)<<16)|reg


# Complete FP16 matrix state, retaining the ordering of qualified RKLLM captures.
# Unused fields are cleared so batched/decode transitions need no platform reset.
_MATMUL_REGISTERS = (
  (0x201,(0x1040,0x1104,0x1100,0x100c)), (0x1001,(0x4004,)),
  (0x201,(0x100c,0x1010,0x1014,0x1020,0x1024,0x1028,0x102c,0x1030,0x1034,0x1038,0x1040,0x1044,0x104c,0x1050,
          0x1054,0x1058,0x105c,0x1060,0x1064,0x1068,0x1070,0x1074,0x1078,0x107c,0x1080,0x1084,0x1088,0x1100,
          0x1104,0x1110,*range(0x1140,0x1188,4))),
  (0x801,(0x3010,0x3014,0x3018,0x301c,0x3030)),
  (0x1001,(0x400c,0x4010,0x4014,0x4020,0x4024,0x4030,0x4034,0x4038,0x403c,*range(0x4040,0x408c,4),
           *range(0x4090,0x40b0,4),0x40c0,0x40c4,*range(0x4100,0x4130,4))))


def _matmul_body(m:int, n:int, k:int, lhs:int, rhs:int, dst:int, row_major:bool=False) -> tuple[int, ...]:
  """FP16 streaming with native weights; explicit row-major mode follows the captured RKLLM layout."""
  banks = ceildiv(m*k*2, 32768)
  if not (1 <= m <= (128 if row_major else 64) and 32 <= k <= (512 if row_major else 4096)
          and 32 <= n <= (8192 if m==1 else 4096) and k%32 == n%32 == 0 and banks <= 4):
    raise ValueError(f"Unsupported Rockchip matmul geometry {(m, n, k)}")
  if row_major and n>512:raise ValueError('Unqualified row-major FP16 output width')
  C, O, D = 0x201, 0x801, 0x1001
  # Qualified GPT-2 streaming geometries from the reference register sweeps.
  grains = {(768,256):32,(768,768):8,(768,1024):2,(3072,256):4,(768,8192):4}.get((k,n),2) \
    if m==1 and getenv('ONPU_GPT2_TUNE',1) else 2
  regs = ((D,rk.REG_DPU_S_POINTER,0xe), (C,rk.REG_CNA_CONV_CON1,(2<<4)|(2<<7)),
    (C,rk.REG_CNA_CONV_CON2,grains<<4), (C,rk.REG_CNA_CONV_CON3,9), (C,rk.REG_CNA_DATA_SIZE0,(m<<16)|1),
    (C,rk.REG_CNA_DATA_SIZE1,((k-1)<<16)|k), (C,rk.REG_CNA_DATA_SIZE2,m), (C,rk.REG_CNA_DATA_SIZE3,m),
    (C,rk.REG_CNA_WEIGHT_SIZE0,k*2*n), (C,rk.REG_CNA_WEIGHT_SIZE1,k*2),
    (C,rk.REG_CNA_WEIGHT_SIZE2,(1<<24)|(1<<16)|n), (C,rk.REG_CNA_CBUF_CON0,((12-banks)<<4)|banks),
    (C,rk.REG_CNA_CBUF_CON1,m*k//32), (C,rk.REG_CNA_CVT_CON0,11), (C,rk.REG_CNA_CVT_CON1,1<<16),
    (C,rk.REG_CNA_CVT_CON2,1<<16), (C,rk.REG_CNA_CVT_CON3,1<<16), (C,rk.REG_CNA_CVT_CON4,1<<16),
    (C,rk.REG_CNA_FEATURE_DATA_ADDR,lhs), (C,rk.REG_CNA_DMA_CON0,(15<<16)|15), (C,rk.REG_CNA_DMA_CON1,m*4),
    (C,rk.REG_CNA_DMA_CON2,(-3*m)&0x0fffffff), (C,rk.REG_CNA_FC_DATA_SIZE0,(m<<16)|1), (C,rk.REG_CNA_FC_DATA_SIZE1,k),
    (C,rk.REG_CNA_DCOMP_ADDR0,rhs), (O,rk.REG_CORE_MISC_CFG,(2<<8)|1), (O,rk.REG_CORE_DATAOUT_SIZE_0,m-1),
    (O,rk.REG_CORE_DATAOUT_SIZE_1,n-1), (O,rk.REG_CORE_RESERVED_3030,0), (D,rk.REG_DPU_FEATURE_MODE_CFG,(15<<5)|(2<<1)),
    (D,rk.REG_DPU_DATA_FORMAT,(5<<29)|(2<<26)|2), (D,rk.REG_DPU_DST_BASE_ADDR,dst), (D,rk.REG_DPU_DST_SURF_STRIDE,m<<4),
    (D,rk.REG_DPU_DATA_CUBE_WIDTH,m-1), (D,rk.REG_DPU_DATA_CUBE_HEIGHT,0),
    (D,rk.REG_DPU_DATA_CUBE_NOTCH_ADDR,0), (D,rk.REG_DPU_DATA_CUBE_CHANNEL,((n-1)<<16)|(n-1)),
    (D,rk.REG_DPU_BS_CFG,0x53), (D,rk.REG_DPU_BS_OW_CFG,(3<<8)|(3<<5)|(3<<2)|2),
    (D,rk.REG_DPU_WDMA_SIZE_0,n-1), (D,rk.REG_DPU_WDMA_SIZE_1,m-1), (D,rk.REG_DPU_BN_CFG,0x53),
    (D,rk.REG_DPU_EW_CFG,0x383), (D,rk.REG_DPU_OUT_CVT_SCALE,1), (D,rk.REG_DPU_SURFACE_ADD,m*4<<4))
  values = {(target,reg):value for target,reg,value in regs}
  if row_major:
    capacity=1<<((131072//(k*2)).bit_length()-1)
    values.update({(C,0x100c):0x20000120,(C,0x1010):16*min(m+1,capacity),
      (C,0x1020):(1<<16)|m,(C,0x1028):1,(C,0x1044):k//32,
      (C,0x107c):k//8,(C,0x1080):0,(C,0x1084):(1<<16)|m,
      (O,0x3014):(m-1)<<16,(D,0x4024):16,(D,0x4030):0,(D,0x4034):m-1,
      (D,0x4038):((n//4-1)<<16)|(n//4-1),(D,0x405c):(m-1)<<16,(D,0x40c0):0x40})
  return tuple(_cmd(target,reg,values.get((target,reg),int((target,reg)==(D,rk.REG_DPU_EW_CVT_SCALE_VALUE))))
               for target,registers in _MATMUL_REGISTERS for reg in registers)


def round_up_parts(n:int, width:int) -> tuple[tuple[int,int],...]:
  """The one column split `_matmul_parts` produces for an explicit per-task width."""
  return tuple((offset,min(width,n-offset)) for offset in range(0,n,width))


# EXP-A (task width). `None` is today's behaviour: the split comes from `cores` and is then forced to
# 1 or 3 parts. An int from `round_up_parts(n, ROCKCHIP_TASK_PARTS)` is used verbatim, which is the
# only way to emit 2 parts (1280+1280) or 1 (2560) over distinct core masks without touching the CBUF
# recipe: `cores` still selects only the core mask and the subcore table, and `_encode_task_chain`
# derives `per_core = tasks // active_cores`. An int here makes `cores` redundant, because the part
# count alone fixes active_cores, so callers must not mix the two.
ROCKCHIP_TASK_PARTS: int|None = None


def _matmul_parts(m:int, n:int, k:int, cores:int, int8:bool=False,
                  parts:tuple[tuple[int,int],...]|None = None) -> tuple[tuple[int,int],...]:
  if (override := parts if parts is not None else
      round_up_parts(n, ROCKCHIP_TASK_PARTS) if ROCKCHIP_TASK_PARTS else None) is not None:
    parts = override
  else:
    # 2 cores is legal at m=1 (n<=8192 per core) and is the only way to widen the per-core column
    # slice of the narrow 2560-wide decode row (864 each at 3 cores, 1280 at 2). It used to
    # collapse to one part, which is why it read as unsupported.
    if cores not in (1,2,3) or not 0<n<=(8192 if m==1 else 4096)*cores: raise ValueError('Invalid Rockchip core assignment')
    parts = round_up_parts(n, round_up(ceildiv(n,cores),32))
    if len(parts) not in (1,2,3): parts = ((0,n),)
  for _,columns in parts:
    _int8_matmul_body(m,columns,k,0,0,0,columns) if int8 else _matmul_body(m,columns,k,0,0,0)
  return parts


# INT8 K depths the CNA accepts without padding to a 512 multiple. 896 and 1280 are the expert/hidden
# widths (DeepSeekOCR's experts, Qwen2-0.5B's hidden), and they sum the same 32-wide tiles followed by
# zero tiles under the padded recipe, so the accumulator is bit-identical: `check_natural_depth.py`
# asserts that equality at m=1 and m=6, and against float64. Removing the pad takes 12-14% of the
# weight bytes off the DRAM-bound decode step; the reference ships the same two depths.
_INT8_NATURAL_DEPTHS = frozenset((576,768,896,1152,1280,2304))


def _int8_padded_depth(k:int) -> int:
  """Physical K for an INT8 task: the natural depth when qualified, else a 512 multiple."""
  return k if k in _INT8_NATURAL_DEPTHS else round_up(k,512)


def _int8_supported_depth(k:int) -> bool:
  # 4096 is a real wall for this recipe, not the conservative cap the reference reports.
  # Measured: k=9216 at m=1, n=2560, cores=3 times out (DRM_IOCTL_RKNPU_SUBMIT, Errno 110)
  # because `banks` collapses to its 0x1b floor at 18 groups. So ffn_down stays split into
  # three K tiles, and 323 submits per forward is the floor for this recipe.
  return k in _INT8_NATURAL_DEPTHS or (512<=k<=4096 and k%512==0)


def _int8_matmul_body(m:int, n:int, k:int, lhs:int, rhs:int, dst:int, stride:int) -> tuple[int, ...]:
  """INT8 x INT8 -> INT32. `lhs` points at the activation payload, past its fp32 scale header.

  `n` is this program's output width; `stride` is the row stride of the output buffer, which
  must be the FULL width when several cores write column ranges into one buffer (0x403c packs
  stride in the high half and width-1 in the low half).
  """
  if not (1<=m<=(128 if k<=2048 else 64) and _int8_supported_depth(k)
          and 32<=n<=(8192 if m==1 else 4096) and n%32==0 and stride==n):
    raise ValueError(f"Unsupported Rockchip INT8 matmul geometry {(m, n, k)} stride={stride}")
  bindings = (dst,lhs,rhs)
  m,n,k,slots = compile_int8_cmac(m,n,k)
  lhs,rhs,dst = (bindings[s] for s in slots)
  capacity = 1 << ((131072//k).bit_length()-1)
  groups = ceildiv(k,512)
  banks = max(0x1b, 177-15*(groups-1)-15*groups*(ceildiv(m,64)-1))
  # One-row wide-K decode needs a single data bank; retain eleven weight banks, which
  # matches the captured RKLLM single-row decode CBUF_CON0=0xb1 across k=768/2560/4096.
  #
  # `n` here is the PART width, not the Linear's: 2560 splits into 864/864/832, so the old
  # `n==512 or n>=1024` test never fired for the 4096 row and it ran at 0x48 (72 banks).
  # Measured on 2560x4096: 0x48 = 397.8/398.6 us, 0xb1 = 340.2/340.1 us, bitwise identical.
  # The reference splits identically and reaches 0xb1 through its narrow-width clause
  # (`n in NARROW_DECODE_WIDTHS` plus ONPU_INT8_DECODE_NARROW_CBUF=1), which this port dropped;
  # that, not a different split, is why the "same CBUF" claim was wrong (M163/M164). Its prefill
  # rows keep the formula (0x48 at m=64; m=128 is refused at k=4096) because the override is m==1 only.
  # MiniCPM4's 1024-column down projection splits 352/352/320. In-model ABBA:
  # 3.732 rather than 4.152 ms/token in those submits, with identical greedy IDs.
  if m==1 and k in (3584, 4096) and (n>=512 or n in (320,352)): banks = 0xb1
  # A/B knob only: the field is (weight banks)<<4 | (data banks), so valid values are 0x41..0xc1.
  # Nothing shipped sets it; it exists to test whether more weight banks prefetch the 4096 stream.
  if CBUF_BANKS_OVERRIDE is not None and m==1 and k in (1024,2048,3584,4096):
    w = CBUF_BANKS_OVERRIDE
    # Field layout is (weight banks)<<4 | (data banks): 0xb1 is 11 weight, 1 data. The only
    # bank values observed to wedge at k=4096 were weight 1 and 0 (a mis-encoded sweep emitted
    # 0x11/0x01 and the driver logged `soft reset, num: 6`); weight 4 (0x41) ran at 398.7 us.
    # Weight 3 is untested, so the knob is held to the range that has actually run: 4..12.
    # (This is a guard around a diagnostic global, not a claim about the register's limits.)
    if not 4 <= w <= 12: raise ValueError(f"weight banks must be 4..12, got {w}")
    banks = (w << 4) | 1
  C, O, D = 0x201, 0x801, 0x1001
  values = {
    (D,0x4004):0xe,(C,0x100c):1<<29,(C,0x1010):16*min(m+1,capacity),(C,0x1014):9,
    (C,0x1020):(1<<16)|m,(C,0x1024):((k-1)<<16)|k,(C,0x1028):1,(C,0x102c):m,
    (C,0x1030):k*n,(C,0x1034):k,(C,0x1038):0x1010000|n,(C,0x1040):banks,
    (C,0x1044):ceildiv(k,64),(C,0x104c):11,
    **{(C,r):1<<16 for r in (0x1050,0x1054,0x1058,0x105c)},
    (C,0x1070):lhs,(C,0x1078):0xf000f,(C,0x107c):k//16,(C,0x1084):(1<<16)|m,
    (C,0x1088):k,(C,0x1110):rhs,
    (O,0x3010):1,(O,0x3014):(m-1)<<16,(O,0x3018):n-1,
    (D,0x400c):0x1e4,(D,0x4010):0x80000000,(D,0x4020):dst,(D,0x4024):16,
    (D,0x4034):m-1,(D,0x4038):((stride//4-1)<<16)|(n//4-1),
    (D,0x403c):((stride-1)<<16)|(n-1),(D,0x4040):0x53,(D,0x4050):0x7fc,
    (D,0x4058):n-1,(D,0x405c):(m-1)<<16,(D,0x4060):0x53,(D,0x4070):0x383,
    (D,0x4078):1,(D,0x4084):1,(D,0x40c0):0x80}
  return tuple(_cmd(t,r,values.get((t,r),0)) for t,registers in _MATMUL_REGISTERS for r in registers)


# A/B only; weight banks 4..12 for m=1, k in (2048,4096). Nothing ships with it set. Measured at
# k=4096: 0x48 -> 0xb1 is 397.8 -> 340.2 us, which is why 0xb1 is the shipped rule for that depth. At
# k=2048 the same move is NEUTRAL (probe_cbuf_decode.py A,B,B,A: default 68.721/68.645, 0xb1
# 68.736/68.749, every GEMM row within +-0.02 ms), so k=2048 keeps the formula and the reference's
# 1.5% per-column advantage is NOT a CBUF difference.
CBUF_BANKS_OVERRIDE: int | None = None
ALLOC_LOG: list[tuple[int, int]] | None = None   # set by a diagnostic to trace device allocations
PLAN_ALLOC: "Callable[[RockchipDevice, int], RockchipBuffer] | None" = None
TASK_ALLOC: "Callable[[RockchipDevice, int], RockchipBuffer] | None" = None


def _encode_task_chain(dev:'RockchipDevice', bodies:tuple[tuple[int, ...], ...],
                       active_cores:int) -> tuple['RockchipBuffer', 'RockchipBuffer', int, int, tuple[tuple[int, int], ...]]:
  """Lay `bodies` out as one command buffer plus one task array.

  Returns (cmd, task, tasks, core_mask, subcores). Shared by `RockchipMatmul.prepare` and
  `int8_task_plan`, so the fused INT8 Linear submits a byte-identical chain from its own C
  function instead of re-deriving the encoding.
  """
  tasks = len(bodies)
  if tasks%active_cores: raise ValueError('Unbalanced Rockchip matrix task chains')
  per_core = tasks//active_cores
  total_words = sum(round_up(len(b)+4,2) for b in bodies)
  # Optional build-time arena for the command buffer. Its size depends on the task count, so a
  # split plan (6 bodies) and an unsplit plan (3) would otherwise ask the device allocator for
  # different sizes at capture time, moving every later mapping (mistake.md M150).
  alloc, talloc = PLAN_ALLOC, TASK_ALLOC
  cmd = alloc(dev, round_up(total_words*8,4096)) if alloc else dev.allocate(round_up(total_words*8,4096))
  task = (talloc(dev, max(4096,tasks*ctypes.sizeof(rk.struct_rknpu_task))) if talloc else
          dev.allocate(max(4096,tasks*ctypes.sizeof(rk.struct_rknpu_task)),rk.RKNPU_MEM_KERNEL_MAPPING))
  ctypes.memset(cmd.addr,0,cmd.size)
  words, offset = to_mv(cmd.addr,cmd.size).cast('Q'), 0
  descs = (rk.struct_rknpu_task*tasks).from_address(task.addr)
  for i,body in enumerate(bodies):
    next_task = i+1 if (i+1)%per_core else None
    tail:tuple[int, ...] = ((_cmd(rk.TARGET_PC_REG,rk.REG_PC_BASE_ADDRESS,(cmd.dma+(offset+round_up(len(body)+4,2))*8)&0xfffffff0),
             _cmd(rk.TARGET_PC_REG,rk.REG_PC_REGISTER_AMOUNTS,ceildiv(len(bodies[next_task]),2)+1)) if next_task is not None else
            (_cmd(1,0),_cmd(rk.TARGET_PC_REG,rk.REG_PC_REGISTER_AMOUNTS)))
    tail += (_cmd(rk.TARGET_VERSION,0),_cmd(rk.TARGET_PC,rk.REG_PC_OPERATION_ENABLE,0xd))
    words[offset:offset+len(body)+4] = array.array('Q',body+tail)
    descs[i] = rk.struct_rknpu_task(0,0,0xd,0x300,0x1ffff,0,len(body),0,cmd.dma+offset*8)
    offset += round_up(len(body)+4,2)
  # Driver convention (rknpu_job.c rknpu_get_task_number): use_core_num 1-2 reads
  # subcore_task[core_index]; 3 reads subcore_task[core_index + 2]. The zero prefix is that offset.
  if active_cores==1:
    subcores = ((0,tasks),)
  elif active_cores==2:
    subcores = ((0,tasks//2),(tasks//2,tasks//2),(0,0),(0,0),(0,0))
  else:
    subcores = ((0,0),(0,0),*((i*(tasks//3),tasks//3) for i in range(3)))
  dev.sync(cmd,rk.RKNPU_MEM_SYNC_TO_DEVICE)
  dev.sync(task,rk.RKNPU_MEM_SYNC_TO_DEVICE)
  return cmd, task, tasks, (1<<active_cores)-1, subcores


TASK_LOG: list | None = None   # probe only: record (m, n, k, tasks) per plan

# Ordered SDK reset/configuration writes, ported verbatim from the reference's
# tinygrad/runtime/support/rockchip_int8.py (oRKLLM register reference). The SDK split-row body
# exists because a 128-row, 4096-wide INT8 task at k=1536 runs the CNA's native 16-channel input
# block with a different CBUF allocation: the reference measures it as its `rockchip_int8_128_
# 12288_1536_sdk` family (55 prefill calls on Gemma4), where this tree submits the plain body.
# The arithmetic is the same INT8 GEMM, so a correct port is bitwise at the same geometry.
_SDK_SPLIT_REGISTERS = (
  (0x201,0x1040),(0x201,0x1104),(0x201,0x1100),(0x201,0x100c),(0x1001,0x4004),(0x201,0x100c),
  (0x201,0x1010),(0x201,0x1014),(0x201,0x1020),(0x201,0x1024),(0x201,0x1028),(0x201,0x102c),
  (0x201,0x1030),(0x201,0x1034),(0x201,0x1038),(0x201,0x1040),(0x201,0x1044),(0x201,0x104c),
  (0x201,0x1050),(0x201,0x1054),(0x201,0x1058),(0x201,0x105c),(0x201,0x1060),(0x201,0x1064),
  (0x201,0x1068),(0x201,0x1070),(0x201,0x1074),(0x201,0x1078),(0x201,0x107c),(0x201,0x1080),
  (0x201,0x1084),(0x201,0x1088),(0x201,0x1100),(0x201,0x1104),(0x201,0x1110),(0x201,0x1140),
  (0x201,0x1144),(0x201,0x1148),(0x201,0x114c),(0x201,0x1150),(0x201,0x1154),(0x201,0x1158),
  (0x201,0x115c),(0x201,0x1160),(0x201,0x1164),(0x201,0x1168),(0x201,0x116c),(0x201,0x1170),
  (0x201,0x1174),(0x201,0x1178),(0x201,0x117c),(0x201,0x1180),(0x201,0x1184),(0x801,0x3010),
  (0x801,0x3014),(0x801,0x3018),(0x801,0x301c),(0x801,0x3030),(0x1001,0x400c),(0x1001,0x4010),
  (0x1001,0x4014),(0x1001,0x4020),(0x1001,0x4024),(0x1001,0x4030),(0x1001,0x4034),(0x1001,0x4038),
  (0x1001,0x403c),(0x1001,0x4040),(0x1001,0x4044),(0x1001,0x4048),(0x1001,0x404c),(0x1001,0x4050),
  (0x1001,0x4054),(0x1001,0x4058),(0x1001,0x405c),(0x1001,0x4060),(0x1001,0x4064),(0x1001,0x4068),
  (0x1001,0x406c),(0x1001,0x4070),(0x1001,0x4074),(0x1001,0x4078),(0x1001,0x407c),(0x1001,0x4080),
  (0x1001,0x4084),(0x1001,0x4088),(0x1001,0x4090),(0x1001,0x4094),(0x1001,0x4098),(0x1001,0x409c),
  (0x1001,0x40a0),(0x1001,0x40a4),(0x1001,0x40a8),(0x1001,0x40ac),(0x1001,0x40c0),(0x1001,0x40c4),
  (0x1001,0x4100),(0x1001,0x4104),(0x1001,0x4108),(0x1001,0x410c),(0x1001,0x4110),(0x1001,0x4114),
  (0x1001,0x4118),(0x1001,0x411c),(0x1001,0x4120),(0x1001,0x4124),(0x1001,0x4128),(0x1001,0x412c),
)


def int8_sdk_bodies(m:int, n:int, k:int, lhs:int, rhs:int, dst:int, stride:int) -> tuple[tuple[int, ...], ...]:
  """SDK split-row INT8 bodies: `m` rows in two tasks (84 then 44 at k=1536), native lhs layout.

  `lhs` must be in the SDK 16-channel block layout, element (r,c) at
  `(c//16*m + r)*16 + c%16` bytes, and `dst` in the DPU's native (n/4, m, 4) int32 layout.
  Each returned body is one task; the caller chains them. Ported from the reference; `rows*k`
  drives the CBUF allocation, which is what differs from `_int8_matmul_body`.
  """
  widths = (4096, 1888, 1856) if k == 1536 else (4096, 1024, 352, 320)
  if m != 128 or k not in (1536, 2048) or n not in widths or stride != n:
    raise ValueError(f"Unqualified split SDK INT8 geometry {(m, n, k)} stride={stride}")
  result = []
  for offset, rows in ((84, 44), (0, 84)) if k == 1536 else ((64, 64), (0, 64)):
    words = _int8_matmul_body(rows, n, k, lhs + offset*16, rhs, dst + offset*16, stride)
    # `_cmd` packs reg in the LOW 16 bits and the value in bits 16..47. Decoding it the other
    # way round produced 31 wrong registers of 108 and wedged the NPU (M521).
    values = {(w >> 48, w & 0xffff): (w >> 16) & 0xffffffff for w in words}
    banks = ceildiv(rows*k, 32768)
    values.update({(0x201,0x1040): ((12-banks) << 4) | banks, (0x201,0x1010): 32,
                   (0x201,0x1020): (rows << 16) | 1, (0x201,0x1028): rows,
                   (0x201,0x1044): rows*k//64, (0x201,0x107c): m, (0x201,0x1080): m-rows,
                   (0x201,0x1084): (rows << 16) | 1, (0x801,0x3014): rows-1,
                   (0x1001,0x4024): m*16, (0x1001,0x4030): rows-1, (0x1001,0x4034): 0,
                   (0x1001,0x4038): 0, (0x1001,0x405c): rows-1, (0x1001,0x40c0): m*128})
    result.append(tuple(_cmd(t, r, values.get((t, r), 0)) for t, r in _SDK_SPLIT_REGISTERS))
  return tuple(result)


def int8_sdk_task_plan(dev:'RockchipDevice', m:int, n:int, k:int, out_dma:int, lhs_dma:int, rhs_dma:int,
                       ) -> tuple['RockchipBuffer', 'RockchipBuffer', int, int, tuple[tuple[int, int], ...],
                                  tuple[tuple[int, int], ...]]:
  """Six-task chain for the SDK split-row body: 3 column parts x (84 + 44 rows) at k=1536.

  Only the qualified Gemma4 gate/up geometry is accepted. The output planes are the DPU's native
  (n/4, m, 4) int32 layout per part, at `out_dma + offset*m*4`, and the caller's dequantise must
  read that layout (`npu_linear` emits the matching index only for `key.sdk`).
  """
  if (m, n, k) != (128, 12288, 1536):
    raise ValueError(f"Unqualified SDK prefill chain {(m, n, k)}")
  parts = ((0, 4096), (4096, 4096), (8192, 4096))
  bodies = tuple(body for offset, width in parts
                 for body in int8_sdk_bodies(m, width, k, lhs_dma, rhs_dma + offset*k, out_dma + offset*m*4, width))
  cmd, task, tasks, core_mask, subcores = _encode_task_chain(dev, bodies, 3)
  return cmd, task, tasks, core_mask, subcores, parts


def pick_sdk_hw(m:int, k:int) -> tuple[int, int, int] | None:
  """(h, w, db) for the 2D SDK INT8 body, or None when the shape is outside its gates.

  The 2D form describes the lhs as an (h, w) surface with m = h*w and sets 0x1080 = w*(h-1);
  `int8_sdk_2d_body` is bit-exact with `_int8_matmul_body` on the shapes this accepts. The gates
  are the vendor ones: m*k <= 262144 caps the CBUF double buffer at 8, w*k <= 131072 caps one
  line group, and (w*k) % 64 keeps the 64-byte line whole. Decode (m=1) is outside the gate.
  """
  if m < 8 or (m & 3) or m*k > 262144: return None
  db = ceildiv(m*k, 32768)
  if not 1 <= db <= 8: return None
  for h in (1, 2, 4, 8):
    if m % h: continue
    w = m//h
    if w >= 8 and w*k <= 131072 and (w*k) % 64 == 0:
      return h, w, db
  return None


def int8_sdk_2d_body(m:int, n:int, k:int, lhs:int, rhs:int, dst:int, stride:int,
                     h:int, w:int, db:int, reuse:bool) -> tuple[int, ...]:
  """2D SDK INT8 body: blocked 16-channel lhs -> (n/4, m, 4) int32 planes.

  Starts from `_int8_matmul_body` so the binding slots and every unchanged register stay
  identical, then rewrites the surface geometry. `w` is the surface width (m = h*w), `n` is this
  program's output width. `reuse` sets cbuf0 bit 12 so a later N tile on the same core reuses the
  resident lhs tile instead of refetching it.
  """
  words = _int8_matmul_body(1, n, k, lhs, rhs, dst, n)
  values = {(word >> 48, word & 0xffff): (word >> 16) & 0xffffffff for word in words}
  max_lines = (db*32768)//(w*k)
  grains = 16*min(h + 1, max(2, max_lines))
  cbuf0 = ((12 - db) << 4) | db | ((1 << 12) if reuse else 0)
  values.update({
    (0x201,0x1010): grains,
    (0x201,0x1020): (w << 16) | h,
    (0x201,0x1028): w,
    (0x201,0x102c): m,
    (0x201,0x1040): cbuf0,
    (0x201,0x1044): (w*k)//64,
    (0x201,0x107c): w,
    (0x201,0x1080): w*(h - 1),
    (0x201,0x1084): (w << 16) | h,
    (0x801,0x3014): ((h - 1) << 16) | (w - 1),
    (0x1001,0x4024): m*16,
    (0x1001,0x4030): w - 1,
    (0x1001,0x4034): h - 1,
    (0x1001,0x4038): 0,
    (0x1001,0x403c): ((n - 1) << 16) | (n - 1),
    (0x1001,0x405c): ((h - 1) << 16) | (w - 1),
    (0x1001,0x40c0): m*128,
  })
  return tuple(_cmd(t, r, values.get((t, r), 0)) for t, r in _SDK_SPLIT_REGISTERS)


def int8_sdk_task_plan_2d(dev:'RockchipDevice', m:int, n:int, k:int, cores:int, out_dma:int,
                          lhs_dma:int, rhs_dma:int,
                          parts:tuple[tuple[int,int],...]|None = None
                          ) -> tuple['RockchipBuffer', 'RockchipBuffer', int, int,
                                     tuple[tuple[int, int], ...], tuple[tuple[int, int], ...]]:
  """One INT8 matmul planned with the 2D SDK body. Same contract as `int8_task_plan`."""
  hw = pick_sdk_hw(m, k)
  if hw is None: raise ValueError(f"2D SDK body rejected {(m, n, k)}")
  h, w, db = hw
  parts = _matmul_parts(m, n, k, cores, int8=True, parts=parts)
  bodies = tuple(int8_sdk_2d_body(m, width, k, lhs_dma, rhs_dma + offset*k,
                                  out_dma + offset*m*4, width, h, w, db, False)
                 for offset, width in parts)
  cmd, task, tasks, core_mask, subcores = _encode_task_chain(dev, bodies, len(parts))
  return cmd, task, tasks, core_mask, subcores, parts


def int8_task_plan(dev:'RockchipDevice', m:int, n:int, k:int, cores:int, out_dma:int, lhs_dma:int,
                   rhs_dma:int, parts:tuple[tuple[int,int],...]|None = None, sdk2d:bool = False
                   ) -> tuple['RockchipBuffer', 'RockchipBuffer', int, int,
                              tuple[tuple[int, int], ...], tuple[tuple[int, int], ...]]:
  """Command buffer, task array and part table for one INT8 matmul at explicit device addresses.

  `lhs_dma` points past the payload's fp32 scale header and `rhs_dma` already includes the
  output-column offset, exactly as `RockchipMatmul.prepare` computes them. The caller owns
  the returned buffers and must `dev.free` them. `parts` overrides the split (EXP-A); `cores`
  then no longer describes the task count, so `_encode_task_chain` takes the part count instead.
  """
  parts = _matmul_parts(m,n,k,cores,int8=True,parts=parts)
  hw = pick_sdk_hw(m, k) if sdk2d else None
  if hw is not None:
    h, w, db = hw
    bodies = tuple(int8_sdk_2d_body(m, width, k, lhs_dma, rhs_dma + offset*k,
                                    out_dma + offset*m*4, width, h, w, db, False)
                   for offset, width in parts)
  else:
    bodies = tuple(_int8_matmul_body(m,n,k,lhs_dma,rhs_dma+offset*k,out_dma+offset*m*4,n) for offset,n in parts)
  cmd, task, tasks, core_mask, subcores = _encode_task_chain(dev,bodies,len(parts))
  if TASK_LOG is not None: TASK_LOG.append((m, n, k, tasks, tuple(parts)))
  return cmd, task, tasks, core_mask, subcores, parts


def int8_task_plan_multi(dev:'RockchipDevice', sources:tuple[tuple[int,int,int,int,int,int], ...],
                         sdk2d:bool = False
                         ) -> tuple['RockchipBuffer', 'RockchipBuffer', int, int,
                                    tuple[tuple[int, int], ...], tuple[tuple[tuple[int,int], ...], ...]]:
  """One submit carrying several INT8 matmuls that read *different* activations.

  `sources` is `(m, n, k, lhs_dma, rhs_dma, out_dma)` per Linear. This works because
  `_int8_matmul_body` bakes its own lhs/rhs/dst into the register program: verified that two bodies
  differing only in lhs differ in **1 word of 108**, and that each body contains its own lhs address.
  So no register or encoding change is needed -- `_encode_task_chain` already lays out arbitrary
  bodies, requiring only `tasks % active_cores == 0`.

  Every source must use 3 cores (3 parts each), so two sources give 6 bodies = 2 tasks per core.
  The saving is the measured **0.920 ms fixed cost per submit**: merging two submits into one is
  worth ~0.92 ms, and halving a 603-submit prefill is worth ~0.28 s.

  Each source's output goes to a distinct `out_dma`; callers that want one buffer must give disjoint
  column ranges. Parity is column-for-column, because each output column depends only on its own
  weight tile and its own K reduction order.
  """
  per_source: list[list[tuple[int, ...]]] = []
  part_tables: list[tuple[tuple[int, int], ...]] = []
  prev_sdk_key: tuple[int, int, int, int, int] | None = None
  for si, (m, n, k, lhs_dma, rhs_dma, out_dma) in enumerate(sources):
    parts = _matmul_parts(m, n, k, 3, int8=True, parts=round_up_parts(n, round_up(ceildiv(n, 3), 32)))
    # The body takes this PART's width for both `n` and `stride` (the validator requires stride==n).
    # Passing the full n made the fused qkv (n=8192) illegal: n<=4096 when m>1.
    hw = pick_sdk_hw(m, k) if sdk2d else None
    if hw is not None:
      h, sw, db = hw
      # Reuse the resident lhs only when the previous source on this core read the same address.
      # Column tiles share the lhs; K tiles and row halves do not.
      cur_key = (lhs_dma, h, sw, k, db)
      reuse = (prev_sdk_key is not None and cur_key == prev_sdk_key)
      prev_sdk_key = cur_key
      per_source.append([int8_sdk_2d_body(m, w, k, lhs_dma, rhs_dma + offset*k,
                                          out_dma + offset*m*4, w, h, sw, db, reuse)
                         for offset, w in parts])
    else:
      prev_sdk_key = None
      per_source.append([_int8_matmul_body(m, w, k, lhs_dma, rhs_dma + offset*k,
                                           out_dma + offset*m*4, w) for offset, w in parts])
    part_tables.append(parts)
  # `_encode_task_chain` links task i -> i+1 while (i+1) % per_core, so bodies must be grouped BY CORE:
  # core 0's tasks for every source, then core 1's, ... Appending per source instead would chain two
  # column ranges of the same core, which is a different (and wrong) task sequence.
  bodies: list[tuple[int, ...]] = [per_source[src][core]
                                   for core in range(3) for src in range(len(per_source))]
  if len(bodies) % 3: raise ValueError(f'unbalanced merged chain: {len(bodies)} tasks over 3 cores')
  cmd, task, tasks, core_mask, subcores = _encode_task_chain(dev, tuple(bodies), 3)
  return cmd, task, tasks, core_mask, subcores, tuple(part_tables)


@dataclass(frozen=True)
class RockchipBuffer:
  addr: int
  dma: int
  size: int
  meta: Any


class RockchipAllocator(Allocator['RockchipDevice']):
  def _alloc(self, size:int, options:BufferSpec) -> BufferStorage: return BufferStorage(self.dev.allocate(size))
  def _free(self, storage:BufferStorage, options:BufferSpec): self.dev.free(storage.buf)
  def _copyin(self, dest:RockchipBuffer, src:memoryview):
    self.dev.check_healthy()
    ctypes.memmove(dest.addr, from_mv(src), src.nbytes)
    dest.meta.version += 1
    self.dev.sync(dest, rk.RKNPU_MEM_SYNC_TO_DEVICE)
  def _copyout(self, dest:memoryview, src:RockchipBuffer):
    self.dev.sync(src, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    ctypes.memmove(from_mv(dest), src.addr, dest.nbytes)
  def _offset(self, buf:RockchipBuffer, size:int, offset:int): return replace(buf, addr=buf.addr+offset, dma=buf.dma+offset, size=size)


class RockchipMatmul:
  groups = 1
  dynamic_weights = False
  def __init__(self, dev:RockchipDevice, obj:TinyELF):
    self.dev = dev
    self.m, self.n, self.k, self.cores = struct.unpack('<4I', obj.lib[:16])
    self.rhs_offset = struct.unpack('<I',obj.lib[16:20])[0] if len(obj.lib)>=20 else 0
    self.lhs_offset = struct.unpack('<I',obj.lib[20:24])[0] if len(obj.lib)>=24 else 0
    self.split_k = bool(struct.unpack('<I',obj.lib[24:28])[0]) if len(obj.lib)>=28 else False
    self.int8 = bool(struct.unpack('<I',obj.lib[28:32])[0]) if len(obj.lib)>=32 else False
    self.itemsize = 1 if self.int8 else 2
    # Multi-source descriptor: `<8I` header then N x `<5I` = (n, k, lhs_offset, rhs_offset, out_offset).
    # Absent for every program emitted today, so the single-source path below is unchanged.
    self.sources: tuple[tuple[int, int, int, int, int], ...] = ()
    if len(obj.lib) > 32:
      count = (len(obj.lib) - 32) // 20
      self.sources = tuple(struct.unpack('<5I', obj.lib[32+20*i:52+20*i]) for i in range(count))
    self.parts:tuple[tuple[int,int],...]
    if self.split_k:
      if self.cores!=3 or self.k%96: raise ValueError('Invalid Rockchip K split')
      _matmul_body(self.m,self.n,self.k//3,0,0,0)
      self.parts = ((0,self.n),)*3
    else: self.parts = _matmul_parts(self.m,self.n,self.k,self.cores,self.int8)
    self.bufs:tuple[RockchipBuffer, ...] = ()
    self.owned:list[RockchipBuffer] = []
    self.weight_version:tuple[int,int]|None = None
    dev.programs.add(self)

  def close(self):
    for buf in self.owned: self.dev.free(buf)
    self.owned.clear()
    self.bufs = ()

  def update_inputs(self, lhs:RockchipBuffer, rhs:RockchipBuffer): pass

  def prepare(self, out:RockchipBuffer, *ins:RockchipBuffer):
    if self.sources:
      # One submit carrying one matmul per source: each body already embeds its own lhs/rhs/dst, so
      # only the bodies differ from the single-source case. `_encode_task_chain` needs no change.
      for buf in (out,)+tuple(ins): self.dev.check_domain(buf, out, ins[0])
      self.close()
      self.bufs = (out,)+tuple(ins)
      bodies = []
      for i, (n_i, k_i, lhs_off, rhs_off, out_off) in enumerate(self.sources):
        lhs_b, rhs_b = ins[2*i], ins[2*i+1]
        # The last argument is the STRIDE = this part's width, not the full n. The single-source
        # path gets this by rebinding `n` in `for offset, n in parts`; passing the full width here
        # encoded wrong channel counts (0x9ff instead of 0x35f), which gave wrong output at N=2 and
        # an invalid submit -- NPU job timeout, soft reset num: 6 -- at N=1.
        bodies.extend(_int8_matmul_body(self.m, w, k_i, lhs_b.dma+lhs_off,
                      rhs_b.dma+rhs_off+offset*k_i*self.itemsize,
                      out.dma+out_off+offset*self.m*4, w)
                      for offset, w in _matmul_parts(self.m, n_i, k_i, self.cores, True,
                                                      parts=round_up_parts(n_i, round_up(ceildiv(n_i, 3), 32))))
      self.tasks = len(bodies)
      self.cmd, self.task, self.tasks, self.core_mask, self.subcores = _encode_task_chain(
        self.dev, tuple(bodies), 1 if self.tasks == 1 else 3)
      self.owned.extend((self.cmd, self.task))
      return
    lhs, rhs = ins
    self.dev.check_domain(out,lhs,rhs)
    if (out.size<self.m*self.n*4*(3 if self.split_k else 1) or lhs.size<self.lhs_offset+self.m*self.k*self.itemsize
        or rhs.size<self.rhs_offset+self.n*self.k*self.itemsize):
      raise ValueError('Rockchip matrix kernel exceeds its bound buffers')
    self.close()
    self.bufs = out, lhs, rhs
    parts = self.parts
    if self.split_k:
      part = self.k//3
      bodies = tuple(_matmul_body(self.m,self.n,part,lhs.dma+self.lhs_offset+i*self.m*part*self.itemsize,
        rhs.dma+self.rhs_offset+i*self.n*part*self.itemsize,out.dma+i*self.m*self.n*4) for i in range(3))
    elif self.int8:
      # Each core writes a dense (m, part_width) plane at offset*m int32 elements; the host
      # scatters the planes into (m, n). There is no register that makes a column-split core
      # write into a wider row-major buffer: 0x4038/0x403c carry channel counts, not a stride.
      bodies = tuple(_int8_matmul_body(self.m,n,self.k,lhs.dma+self.lhs_offset,
        rhs.dma+self.rhs_offset+offset*self.k*self.itemsize,out.dma+offset*self.m*4,n) for offset,n in parts)
    else:
      bodies = tuple(_matmul_body(self.m,n,self.k,lhs.dma+self.lhs_offset,
        rhs.dma+self.rhs_offset+offset*self.k*self.itemsize,out.dma+offset*self.m*4) for offset,n in parts)
    self.tasks = len(bodies)
    self.cmd, self.task, self.tasks, self.core_mask, self.subcores = _encode_task_chain(
      self.dev, bodies, 1 if self.tasks==1 else 3)
    self.owned.append(self.cmd)
    self.owned.append(self.task)

  def __call__(self, *args:RockchipBuffer, global_size=(1,1,1), local_size=(1,1,1), wait=False, timeout=None):
    out, *ins = args
    lhs, rhs = (ins[0], ins[1]) if self.sources else (ins[0], ins[1])
    with self.dev.lock:
      self.dev.check_healthy()
      if (out,)+tuple(ins) != self.bufs: self.prepare(out, *ins)
      check = _finite_program()
      self.update_inputs(lhs,rhs)
      version = rhs.meta.obj_addr,rhs.meta.version
      if not self.int8 and (self.dynamic_weights or version != self.weight_version):
        count = getattr(self,'weight_groups',self.groups)*self.n*self.k
        if not check.fxn(ctypes.c_void_p(rhs.addr+self.rhs_offset),ctypes.c_ulong(count)):
          raise ValueError('Rockchip matmul requires finite FP16 weights')
        self.weight_version = version
      # New cacheable GEM pages can carry dirty zeroes: clean before the NPU writes,
      # otherwise the following invalidation can overwrite its result with zeroes.
      if out.meta.cpu_clean_version!=out.meta.version: self.dev.sync(out,rk.RKNPU_MEM_SYNC_TO_DEVICE)
      start = time.perf_counter()
      try:
        rk.DRM_IOCTL_RKNPU_SUBMIT(self.dev.fd,flags=rk.RKNPU_JOB_PC|rk.RKNPU_JOB_BLOCK|rk.RKNPU_JOB_PINGPONG,timeout=6000,
          task_start=0,task_number=self.tasks,task_counter=0,priority=0,task_obj_addr=self.task.meta.obj_addr,
          iommu_domain_id=self.dev.domain,task_base_addr=0,hw_elapse_time=0,core_mask=self.core_mask,fence_fd=-1,
          subcore_task=(rk.struct_rknpu_subcore_task*5)(*(rk.struct_rknpu_subcore_task(*s) for s in self.subcores)))
      except OSError as exc:
        self.dev.poisoned = True
        if hasattr(exc,'add_note'):
          exc.add_note(f'Rockchip geometry M={self.m}, N={self.n}, K={self.k}, cores={self.cores}')
        raise
      self.dev.submit_count += 1
      self.dev.task_count += self.tasks
      elapsed = time.perf_counter()-start
      self.dev.submit_seconds += elapsed
      return elapsed if wait else None

  def __del__(self):
    if hasattr(self,'owned'): self.close()

class RockchipProgram(Program['RockchipDevice']):
  """A kernel can occur in many layers; retain each layer's bound command buffers."""
  def __init__(self, dev:RockchipDevice, obj:TinyELF, links:dict[str,Program]|None=None):
    self.dev, self.obj = dev, obj
    self.bindings:dict[tuple,RockchipMatmul] = {}

  def __call__(self, *args:RockchipBuffer, global_size=(1,1,1), local_size=(1,1,1), wait=False, timeout=None):
    key = tuple((id(buf.meta),buf.addr,buf.size) for buf in args)
    if (plan := self.bindings.get(key)) is None: plan = self.bindings[key] = RockchipMatmul(self.dev,self.obj)
    return plan(*args,global_size=global_size,local_size=local_size,wait=wait,timeout=timeout)

class PreparedNPUResource(Protocol):
  def close(self) -> None: ...

class _RockchipHardware:
  def __init__(self):
    self.owner = open('/tmp/rk3588_npu_submit.lock','a')
    try:
      fcntl.flock(self.owner,fcntl.LOCK_EX|fcntl.LOCK_NB)
      self.fd = FileIOInterface(os.getenv('ROCKCHIP_DRM','/dev/dri/card1'),os.O_RDWR)
      rk.DRM_IOCTL_RKNPU_ACTION(self.fd,flags=rk.RKNPU_ACT_RESET,value=0)
    except BaseException:
      self.owner.close()
      raise
    self.lock = threading.Lock()
    self.poisoned, self.users = False, 0
    self.submit_count = self.task_count = self.allocation_count = 0
    # Wall time spent inside blocking submits, so a run can separate device time from host time.
    self.submit_seconds = 0.0
    # The fused INT8 Linear submits from its own C function, so its counters live in this
    # process's memory and the C side accumulates into them. The slot meaning is fixed by
    # _fused_source in extra/rockchip/npu_linear.py: [4] is quantise, [5] is the two cache
    # syncs, [6] is dequantise.
    # [3] is the rkpool hit counter -- without it a refused dispatch is indistinguishable from a
    # working one, which is how a 64 ms lever sat recorded as "inert" (mistake.md M68).
    # [7] is the driver's hw_elapse_time, i.e. NPU-busy, to split the ioctl wall in [0].
    # [8]-[12] are fused submits per weight shape, chosen in _fused_source from the plan's host
    # Linear width: [8] 2560, [9] 9216, [10] 24576, [11] 10240, [12] everything else. They sum to
    # [1] by construction, which is how the capture's per-kernel submit count is checked against the
    # driver's counter instead of trusted.
    # 64 slots, per (n,k) geometry (slot = _SHAPE_IDS[(n,k)]):
    #   [16+i] driver-reported NPU-busy ns   [24+i] submit ioctl wall ns
    #   [32+i] quantise ns                  [40+i] cache-sync ns
    #   [48+i] dequantise ns                [56+i] call count
    # Per-shape attribution is otherwise impossible: stats[0..7] are cumulative totals, and the
    # dequantise and syncs scale with the output width, so dividing them by the call count would
    # attribute a 24384 call with a 12288 average.
    self.fused_stats = (ctypes.c_uint64 * 96)()  # submit_ns, submits, tasks, pool_hits,
    #                                             quantise_ns, sync_ns, dequantise_ns, hw_ns,
    #                                             submits_2560, submits_9216, submits_24576,
    #                                             submits_10240, submits_other, dequant_pool_hits,
    #                                             [14]-[15] spare

_hardware_lifetime_lock = threading.Lock()

@functools.cache
def _hardware() -> _RockchipHardware: return _RockchipHardware()


class RockchipDevice(Compiled):
  def __init__(self, device:str):
    self.domain = int(device.partition(':')[2] or '0')
    if not 0<=self.domain<16: raise ValueError('Rockchip memory domain must be between 0 and 15')
    with _hardware_lifetime_lock:
      try: self.hw = _hardware()
      except BlockingIOError: raise RuntimeError('Rockchip NPU is owned by another worker') from None
      self.hw.users += 1
    self.fd, self.lock, self.owner = self.hw.fd, self.hw.lock, self.hw.owner
    self.released, self.mapped_bytes = False, 0
    self.allocations:dict[int,RockchipBuffer] = {}
    self.programs:weakref.WeakSet[PreparedNPUResource] = weakref.WeakSet()
    try: super().__init__(device,RockchipAllocator(self),RockchipProgram)
    except BaseException:
      self.finalize()
      raise

  @property
  def poisoned(self) -> bool: return self.hw.poisoned
  @poisoned.setter
  def poisoned(self, value:bool): self.hw.poisoned = value
  @property
  def submit_count(self) -> int: return self.hw.submit_count + self.hw.fused_stats[1]
  @submit_count.setter
  def submit_count(self, value:int): self.hw.submit_count = value
  @property
  def task_count(self) -> int: return self.hw.task_count + self.hw.fused_stats[2]
  @task_count.setter
  def task_count(self, value:int): self.hw.task_count = value
  @property
  def allocation_count(self) -> int: return self.hw.allocation_count
  @allocation_count.setter
  def allocation_count(self, value:int): self.hw.allocation_count = value
  @property
  def submit_seconds(self) -> float: return self.hw.submit_seconds + self.hw.fused_stats[0] * 1e-9
  @submit_seconds.setter
  def submit_seconds(self, value:float): self.hw.submit_seconds = value
  @property
  def fused_stats_addr(self) -> int: return ctypes.addressof(self.hw.fused_stats)

  def check_domain(self, *bufs:RockchipBuffer):
    if any(buf.meta.iommu_domain_id!=self.domain for buf in bufs): raise ValueError('Rockchip matrix buffers cross memory domains')

  def check_healthy(self):
    if self.released: raise RuntimeError('This worker released its NPU ownership')
    if self.poisoned: raise RuntimeError('Rockchip NPU submission failed; reset the device before reloading')

  def reset(self): rk.DRM_IOCTL_RKNPU_ACTION(self.fd,flags=rk.RKNPU_ACT_RESET,value=0)

  def allocate(self, size:int, flags:int=0) -> RockchipBuffer:
    self.check_healthy()
    if ALLOC_LOG is not None: ALLOC_LOG.append((size, flags))
    size = max(4096,round_up(size,4096))
    meta = rk.DRM_IOCTL_RKNPU_MEM_CREATE(self.fd,size=size,flags=flags|rk.RKNPU_MEM_NON_CONTIGUOUS|
                                      rk.RKNPU_MEM_CACHEABLE|rk.RKNPU_MEM_IOMMU_LIMIT_IOVA_ALIGNMENT,iommu_domain_id=self.domain)
    try:
      mapping = rk.DRM_IOCTL_RKNPU_MEM_MAP(self.fd,handle=meta.handle)
      addr = self.fd.mmap(0,size,mmap.PROT_READ|mmap.PROT_WRITE,mmap.MAP_SHARED,mapping.offset)
    except Exception:
      rk.DRM_IOCTL_RKNPU_MEM_DESTROY(self.fd,handle=meta.handle,obj_addr=meta.obj_addr)
      raise
    meta.version = 0
    meta.cpu_clean_version = -1
    self.allocation_count += 1
    self.mapped_bytes += size
    buf = RockchipBuffer(addr,int(meta.dma_addr),size,meta)
    self.allocations[meta.obj_addr] = buf
    return buf

  def sync(self, buf:RockchipBuffer, flags:int):
    self.check_healthy()
    # Initial pages can contain dirty zeroes anywhere in a shared allocation.
    # Later host writes are confined to the copied range and cleaned immediately.
    initial = bool(flags&rk.RKNPU_MEM_SYNC_TO_DEVICE and buf.meta.cpu_clean_version<0)
    offset,size = (0,buf.meta.size) if initial else (buf.dma-int(buf.meta.dma_addr),buf.size)
    rk.DRM_IOCTL_RKNPU_MEM_SYNC(self.fd,flags=flags,obj_addr=buf.meta.obj_addr,offset=offset,size=size)
    if flags&rk.RKNPU_MEM_SYNC_TO_DEVICE: buf.meta.cpu_clean_version = buf.meta.version

  def free(self, buf:RockchipBuffer):
    if (owned:=self.allocations.get(buf.meta.obj_addr)) is None or owned.meta is not buf.meta: return
    FileIOInterface.munmap(owned.addr,owned.size)
    if not self.poisoned:
      with contextlib.suppress(OSError): rk.DRM_IOCTL_RKNPU_MEM_DESTROY(self.fd,handle=buf.meta.handle,obj_addr=buf.meta.obj_addr)
    del self.allocations[buf.meta.obj_addr]
    self.mapped_bytes -= owned.size

  def synchronize(self, timeout=None): self.check_healthy() # Every submission is blocking.

  def finalize(self):
    if self.released: return
    with self.lock:
      for program in list(self.programs): program.close()
      if hasattr(self,'allocator'): self.allocator.free_cache()
      # Live Tensor storage can outlast the device. Drop every VMA/GEM reference
      # while ownership is held; later allocator callbacks become harmless.
      for buf in list(self.allocations.values()): self.free(buf)
      with _hardware_lifetime_lock:
        self.hw.users -= 1
        self.released = True
        if self.hw.users==0:
          rk.DRM_IOCTL_RKNPU_ACTION(self.fd,flags=rk.RKNPU_SET_IOMMU_DOMAIN_ID,value=0)
          os.close(self.fd.fd)
          del self.fd.fd
          fcntl.flock(self.owner,fcntl.LOCK_UN)
          self.owner.close()
          _hardware.cache_clear()
