"""Blocking RK3588 FP16 matrix multiplication through the existing RKNPU driver.

This device executes explicit matrix kernels. Other model operations stay on the
chosen CPU/OpenCL device. Command buffers and packed weights survive JIT replay.
The register recipes are retained from the branch-1500 streaming experiments.
"""
from __future__ import annotations
import array, contextlib, ctypes, errno, fcntl, functools, glob, mmap, os, struct, threading, time, weakref
import numpy as np
from dataclasses import dataclass, replace
from typing import Any, Protocol
from tinygrad.device import Allocator, BufferSpec, BufferStorage, Compiled, Device, Program
from tinygrad.renderer import Renderer, TinyELF


class RockchipRenderer(Renderer):
  """Placeholder for the device registry: this backend's programs ship SOURCE+BINARY from
  extra/rockchip/npu_linear.py, so no UOp is ever rendered here."""
  def render(self, uops): raise RuntimeError("Rockchip matmul programs must carry a BINARY payload")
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


class _HostFiniteHalf:
  """Host-side finite check; clang is not installed on this board, so scan the mapped BO with numpy."""
  def fxn(self, ptr, count):
    addr, n = getattr(ptr,'value',ptr), getattr(count,'value',count)
    words = np.ctypeslib.as_array((ctypes.c_uint16*n).from_address(addr))
    return 1 if not np.any((words & 0x7c00) == 0x7c00) else 0

@functools.cache
def _finite_program(): return _HostFiniteHalf()


# rk3588 rk-iommu sets aperture_end = DMA_BIT_MASK(32); one rocket DRM file gets one such domain.
# Command/task/scratch/activation BOs share the window with the packed weights, so keep a reserve.
_ROCKET_APERTURE = 4 << 30
_ROCKET_APERTURE_BUDGET = _ROCKET_APERTURE - (64 << 20)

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


def _int8_matmul_body(m:int, n:int, k:int, lhs:int, rhs:int, dst:int, stride:int,
                      in_stride:int = 0, reuse:bool = False) -> tuple[int, ...]:
  """INT8 x INT8 -> INT32. `lhs` points at the activation payload, past its fp32 scale header.

  `n` is this program's output width; `stride` is the row stride of the output buffer, which
  must be the FULL width when several cores write column ranges into one buffer (0x403c packs
  stride in the high half and width-1 in the low half).
  """
  if not (1<=m<=(128 if k<=2048 else 64) and _int8_supported_depth(k)
          and 32<=n<=(8192 if m==1 else 4096) and n%32==0 and stride==n):
    raise ValueError(f"Unsupported Rockchip INT8 matmul geometry {(m, n, k)} stride={stride}")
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
  # A one-row, k=4096 task needs one data bank; keep eleven weight banks so the
  # weight stream is prefetched. The old n>=512 gate never fired for the Qwen2-0.5B
  # down projection, whose three column parts are 320/320/256 wide and therefore
  # stayed at the formula's four weight banks (0x48). Measured on that shape:
  # 5.43 -> 4.57 ms/token over the 24 layers, generated tokens unchanged.
  if m==1 and k==4096: banks = 0xb1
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
  # CNA input row stride in bytes. It is `k` normally; a merged two-K-tile prefill plan keeps both
  # tiles' codes in one payload row, so a tile's rows are `payload_stride` apart, not `k`.
  irs = in_stride or k
  values = {
    (D,0x4004):0xe,(C,0x100c):1<<29,(C,0x1010):16*min(m+1,capacity),(C,0x1014):9,
    (C,0x1020):(1<<16)|m,(C,0x1024):((k-1)<<16)|k,(C,0x1028):1,(C,0x102c):m,
    (C,0x1030):k*n,(C,0x1034):k,(C,0x1038):0x1010000|n,
    (C,0x1040):banks | (1 << 12) if (DATA_REUSE and reuse) else banks,
    (C,0x1044):ceildiv(k,64),(C,0x104c):11,
    **{(C,r):1<<16 for r in (0x1050,0x1054,0x1058,0x105c)},
    (C,0x1070):lhs,(C,0x1078):0xf000f,(C,0x107c):irs//16,(C,0x1084):(1<<16)|m,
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
#: CBUF data reuse (CNA_CBUF_CON0 bit 12): a task that FOLLOWS another on the same core reuses the
#: resident input tile instead of refetching it. Only legal on non-first chain tasks - a first task
#: has nothing resident, and the bit there makes the CNA skip its input load (measured: 100% of the
#: elements wrong on a 128x9728x896 call). With that rule the single-shape output is bitwise
#: identical and the model's greedy ids are unchanged.
DATA_REUSE = True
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
    # Rocket (drivers/accel/rocket) fetches exactly regcfg_amount qwords, so the 4-qword PC tail
    # must be inside the count. The tail itself matches the working mainline gemm.py port:
    # PC_REGISTER_AMOUNTS=ceil_div(next_len,2)+1 and PC_OPERATION_ENABLE=(6<<1)|1 = 0xd for CNA.
    next_amount = ceildiv(len(bodies[next_task]),2)+1 if next_task is not None else 0
    next_addr = (cmd.dma+(offset+round_up(len(body)+4,2))*8)&0xfffffff0
    tail:tuple[int, ...] = (_cmd(rk.TARGET_PC_REG,rk.REG_PC_BASE_ADDRESS,next_addr if next_task is not None else 0),
                            _cmd(rk.TARGET_PC_REG,rk.REG_PC_REGISTER_AMOUNTS,next_amount),
                            _cmd(rk.TARGET_VERSION,0),_cmd(rk.TARGET_PC,rk.REG_PC_OPERATION_ENABLE,0xd))
    words[offset:offset+len(body)+4] = array.array('Q',body+tail)
    descs[i] = rk.struct_rknpu_task(0,4,0x18,(1<<8)|(1<<9),0x1ffff,0,len(body)+4,0,cmd.dma+offset*8)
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


def _decode_parts_count(m:int, n:int, k:int) -> int:
  # Rocket runs the slices of one job serially. Fewer kicks for Qwen2-0.5B's
  # decode projections; keep the existing geometry for other shapes.
  if m == 1 and (n,k) in {(1152,896), (896,896), (896,4096), (896,768)}: return 1
  if (m,n,k) == (1,9728,896): return 2
  return 3


def int8_task_plan(dev:'RockchipDevice', m:int, n:int, k:int, cores:int, out_dma:int, lhs_dma:int,
                   rhs_dma:int, parts:tuple[tuple[int,int],...]|None = None, *, parallel:bool=False
                   ) -> tuple['RockchipBuffer', 'RockchipBuffer', int, int,
                              tuple[tuple[int, int], ...], tuple[tuple[int, int], ...]]:
  """Command buffer, task array and part table for one INT8 matmul at explicit device addresses.

  `lhs_dma` points past the payload's fp32 scale header and `rhs_dma` already includes the
  output-column offset, exactly as `RockchipMatmul.prepare` computes them. The caller owns
  the returned buffers and must `dev.free` them. `parts` overrides the split (EXP-A); `cores`
  then no longer describes the task count, so `_encode_task_chain` takes the part count instead.
  """
  if not parallel and cores == 3 and parts is None: cores = _decode_parts_count(m,n,k)
  parts = _matmul_parts(m,n,k,cores,int8=True,parts=parts)
  # Only a task that follows another on the SAME core may reuse: the first task of every core's
  # chain has nothing resident, and a bit there makes the CNA skip its input load (100% wrong).
  _ppc = len(parts) // cores
  bodies = tuple(_int8_matmul_body(m,n,k,lhs_dma,rhs_dma+offset*k,out_dma+offset*m*4,n,
                                   reuse=(i % _ppc != 0)) for i,(offset,n) in enumerate(parts))
  # Parts are not cores: a plan with more parts than cores chains several tasks per core.
  cmd, task, tasks, core_mask, subcores = _encode_task_chain(dev,bodies,min(cores,len(parts)))
  if TASK_LOG is not None: TASK_LOG.append((m, n, k, tasks, tuple(parts)))
  return cmd, task, tasks, core_mask, subcores, parts


def int8_task_plan_multi(dev:'RockchipDevice', sources:tuple[tuple[int,int,int,int,int,int], ...], *, parallel:bool=False,
                         in_stride:int=0
                         ) -> tuple['RockchipBuffer', 'RockchipBuffer', int, int,
                                    tuple[tuple[int, int], ...], tuple[tuple[tuple[int,int], ...], ...]]:
  """One submit carrying several INT8 matmuls that read *different* activations.

  `sources` is `(m, n, k, lhs_dma, rhs_dma, out_dma)` per Linear. This works because
  `_int8_matmul_body` bakes its own lhs/rhs/dst into the register program: verified that two bodies
  differing only in lhs differ in **1 word of 108**, and that each body contains its own lhs address.
  So no register or encoding change is needed -- `_encode_task_chain` already lays out arbitrary
  bodies, requiring only `tasks % active_cores == 0`.

  Sources share a split count so that their per-part chains have the same length.
  The saving is the measured **0.920 ms fixed cost per submit**: merging two submits into one is
  worth ~0.92 ms, and halving a 603-submit prefill is worth ~0.28 s.

  Each source's output goes to a distinct `out_dma`; callers that want one buffer must give disjoint
  column ranges. Parity is column-for-column, because each output column depends only on its own
  weight tile and its own K reduction order.
  """
  per_source: list[list[tuple[int, ...]]] = []
  part_tables: list[tuple[tuple[int, int], ...]] = []
  cores = 3 if parallel else max(_decode_parts_count(m,n,k) for m,n,k,*_ in sources)
  for m, n, k, lhs_dma, rhs_dma, out_dma in sources:
    parts = _matmul_parts(m, n, k, cores, int8=True, parts=round_up_parts(n, round_up(ceildiv(n, cores), 32)))
    # The body takes this PART's width for both `n` and `stride` (the validator requires stride==n).
    # Passing the full n made the fused qkv (n=8192) illegal: n<=4096 when m>1.
    per_source.append([_int8_matmul_body(m, w, k, lhs_dma, rhs_dma + offset*k,
                                         out_dma + offset*m*4, w, in_stride=in_stride) for offset, w in parts])
    part_tables.append(parts)
  # `_encode_task_chain` links task i -> i+1 while (i+1) % per_core, so bodies must be grouped BY CORE:
  # core 0's tasks for every source, then core 1's, ... Appending per source instead would chain two
  # column ranges of the same core, which is a different (and wrong) task sequence.
  bodies: list[tuple[int, ...]] = [per_source[src][core]
                                   for core in range(cores) for src in range(len(per_source))]
  cmd, task, tasks, core_mask, subcores = _encode_task_chain(dev, tuple(bodies), cores)
  return cmd, task, tasks, core_mask, subcores, tuple(part_tables)


@dataclass(frozen=True)
class RockchipBuffer:
  addr: int
  dma: int
  size: int
  meta: Any

  # The compiled-C replay packs captured inputs as raw pointers; a fixed buffer contributes its
  # host mapping (the BO is mmap'd cacheable), so `buf + offset` must yield an int like CPU storage.
  def __add__(self, offset:int) -> int: return self.addr + offset
  def __radd__(self, offset:int) -> int: return offset + self.addr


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
      self.dev.sync(out,rk.RKNPU_MEM_SYNC_TO_DEVICE)  # rocket FINI_BO the write target like gemm.py
      start = time.perf_counter()
      try:
        # Rocket takes explicit in/out BO handle lists; the command and task BOs are inputs.
        # A buffer the device writes must not also be listed as an input.
        out_meta = out.meta
        in_metas, seen = [], set()
        for buf in (self.cmd, *ins):
          if buf.meta.handle in seen or buf.meta.handle == out_meta.handle: continue
          seen.add(buf.meta.handle); in_metas.append(buf.meta)
        rk.rocket_submit(self.dev.fd, self.task.addr, self.tasks, in_bos=in_metas, out_bos=(out_meta,))
      except OSError as exc:
        self.dev.poisoned = True
        note = f'Rockchip geometry M={self.m}, N={self.n}, K={self.k}, cores={self.cores}'
        if exc.errno in (errno.ETIMEDOUT, errno.EBUSY):
          raise TimeoutError(f'{note}: rocket scheduler reset the job after 500 ms') from exc
        if hasattr(exc,'add_note'): exc.add_note(note)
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

def _open_rocket_device() -> FileIOInterface:
  """Open the upstream rocket accel node (kernel 6.18); the vendor card1 node no longer exists."""
  if (path:=os.getenv('ROCKCHIP_DRM') or os.getenv('ROCKET_DEVICE')): return FileIOInterface(path,os.O_RDWR)
  last:OSError|None = None
  for candidate in (*sorted(glob.glob('/dev/accel/accel*')), *sorted(glob.glob('/dev/dri/renderD*')),
                    *sorted(glob.glob('/dev/dri/card*'))):
    try: return FileIOInterface(candidate,os.O_RDWR)
    except OSError as exc: last = exc
  raise last or FileNotFoundError('No Rocket device found')


class _RockchipHardware:
  """One rocket DRM file per memory domain: each file gets its own 4 GiB IOMMU aperture."""
  def __init__(self, domain:int):
    self.domain = domain
    self.fd = _open_rocket_device()
    self.lock = threading.Lock()
    self.poisoned, self.users = False, 0
    self.mapped_bytes = 0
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
_HARDWARE: dict[int, _RockchipHardware] = {}
_PROCESS_LOCK: Any = None
_PROCESS_LOCK_USERS = 0

def _retain_process_lock() -> None:
  global _PROCESS_LOCK, _PROCESS_LOCK_USERS
  if _PROCESS_LOCK is None:
    owner = open('/tmp/rk3588_npu_submit.lock','a')
    try: fcntl.flock(owner,fcntl.LOCK_EX|fcntl.LOCK_NB)
    except BlockingIOError:
      owner.close()
      raise RuntimeError('Rockchip NPU is owned by another worker') from None
    _PROCESS_LOCK = owner
  _PROCESS_LOCK_USERS += 1

def _release_process_lock() -> None:
  global _PROCESS_LOCK, _PROCESS_LOCK_USERS
  _PROCESS_LOCK_USERS = max(0, _PROCESS_LOCK_USERS-1)
  if _PROCESS_LOCK_USERS == 0 and _PROCESS_LOCK is not None:
    fcntl.flock(_PROCESS_LOCK,fcntl.LOCK_UN)
    _PROCESS_LOCK.close()
    _PROCESS_LOCK = None

def _hardware(domain:int) -> _RockchipHardware:
  """Return the domain's rocket file, opening it on first use. Caller holds _hardware_lifetime_lock."""
  if (hw:=_HARDWARE.get(domain)) is None:
    _retain_process_lock()
    try: hw = _HARDWARE[domain] = _RockchipHardware(domain)
    except BaseException:
      _release_process_lock()
      raise
  hw.users += 1
  return hw


class RockchipDevice(Compiled):
  renderers = [RockchipRenderer]
  def __init__(self, device:str):
    self.domain = int(device.partition(':')[2] or '0')
    if not 0<=self.domain<16: raise ValueError('Rockchip memory domain must be between 0 and 15')
    with _hardware_lifetime_lock: self.hw = _hardware(self.domain)
    self.fd, self.lock = self.hw.fd, self.hw.lock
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
  def submit_count(self) -> int:
    with _hardware_lifetime_lock: return sum(hw.submit_count + hw.fused_stats[1] for hw in _HARDWARE.values())
  @submit_count.setter
  def submit_count(self, value:int): self.hw.submit_count = value
  @property
  def task_count(self) -> int:
    with _hardware_lifetime_lock: return sum(hw.task_count + hw.fused_stats[2] for hw in _HARDWARE.values())
  @task_count.setter
  def task_count(self, value:int): self.hw.task_count = value
  @property
  def allocation_count(self) -> int:
    with _hardware_lifetime_lock: return sum(hw.allocation_count for hw in _HARDWARE.values())
  @allocation_count.setter
  def allocation_count(self, value:int): self.hw.allocation_count = value
  @property
  def submit_seconds(self) -> float:
    with _hardware_lifetime_lock:
      return sum(hw.submit_seconds + hw.fused_stats[0] * 1e-9 for hw in _HARDWARE.values())
  @submit_seconds.setter
  def submit_seconds(self, value:float): self.hw.submit_seconds = value
  @property
  def fused_stats_addr(self) -> int: return ctypes.addressof(self.hw.fused_stats)

  def check_domain(self, *bufs:RockchipBuffer):
    if any(buf.meta.iommu_domain_id!=self.domain for buf in bufs): raise ValueError('Rockchip matrix buffers cross memory domains')

  def check_healthy(self):
    if self.released: raise RuntimeError('This worker released its NPU ownership')
    if self.poisoned: raise RuntimeError('Rockchip NPU submission failed; reset the device before reloading')

  def reset(self): pass  # rocket has no reset UAPI; every submit below is blocking

  def allocate(self, size:int, flags:int=0) -> RockchipBuffer:
    self.check_healthy()
    if ALLOC_LOG is not None: ALLOC_LOG.append((size, flags))
    size = max(4096,round_up(size,4096))
    # rk3588 IOMMU geometry is DMA_BIT_MASK(32): one rocket file = one 4 GiB address space.
    if self.hw.mapped_bytes + size > _ROCKET_APERTURE_BUDGET:
      raise MemoryError(f"Rockchip domain {self.domain} is full: {self.hw.mapped_bytes} mapped + {size} > {_ROCKET_APERTURE_BUDGET}")
    meta = rk.DRM_IOCTL_ROCKET_CREATE_BO(self.fd,size=size)
    try: addr = self.fd.mmap(0,size,mmap.PROT_READ|mmap.PROT_WRITE,mmap.MAP_SHARED,meta.offset)
    except Exception:
      rk.DRM_IOCTL_GEM_CLOSE(self.fd,handle=meta.handle)
      raise
    meta.version = 0
    meta.cpu_clean_version = -1
    # The rocket driver owns one address space per file; keep the requested domain id for check_domain.
    meta.iommu_domain_id = self.domain
    self.allocation_count += 1
    self.hw.mapped_bytes += size
    buf = RockchipBuffer(addr,int(meta.dma_addr),size,meta)
    self.allocations[meta.obj_addr] = buf
    return buf

  def sync(self, buf:RockchipBuffer, flags:int):
    self.check_healthy()
    # Rocket syncs a whole GEM object: FINI_BO before the device reads it, PREP_BO after it writes.
    # PREP_BO also waits on the job's dma_fence; a timeout there means the job was reset.
    try: rk.rocket_sync(self.fd,flags,buf.meta.handle)
    except OSError as exc:
      if flags&rk.RKNPU_MEM_SYNC_FROM_DEVICE and exc.errno in (errno.ETIMEDOUT, errno.EBUSY):
        self.poisoned = True
        raise TimeoutError(f"Rockchip job did not complete in the 500 ms scheduler budget: {exc}") from exc
      raise
    if flags&rk.RKNPU_MEM_SYNC_TO_DEVICE: buf.meta.cpu_clean_version = buf.meta.version

  def free(self, buf:RockchipBuffer):
    if (owned:=self.allocations.get(buf.meta.obj_addr)) is None or owned.meta is not buf.meta: return
    FileIOInterface.munmap(owned.addr,owned.size)
    if not self.poisoned:
      with contextlib.suppress(OSError): rk.DRM_IOCTL_GEM_CLOSE(self.fd,handle=buf.meta.handle)
    del self.allocations[buf.meta.obj_addr]
    self.hw.mapped_bytes -= owned.size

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
          _HARDWARE.pop(self.domain, None)
          os.close(self.fd.fd)
          del self.fd.fd
          _release_process_lock()
