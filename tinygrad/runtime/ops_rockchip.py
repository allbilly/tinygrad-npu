from __future__ import annotations
import collections, ctypes, glob, mmap, os, time, weakref
from dataclasses import replace
import numpy as np
from tinygrad.device import BufferSpec, Compiled, LRUAllocator, Program, TinyELF
from tinygrad.helpers import from_mv, suppress_finalizing, to_mv
from tinygrad.renderer.rockchip import (RKBufferKind, RockchipRenderer, RockchipBoolRenderer, decode_image, patch_stage, emit_ew_stage,
  RKArg, RKGather, RKHostAddress, RKEWOp, _MAX_EW_ELEMS_FP16, _EW_CFG, _EW_STAGE_FP32_OUT)
from tinygrad.uop.ops import Ops
from tinygrad.runtime.autogen import rockchip as rk
from tinygrad.runtime.support.hcq import FileIOInterface, HCQBuffer

_PC_TAIL, _CMD_BUF_MIN, _TASK_BUF_MIN = 4, 65536, 16384
_CMD_PREFETCH_GUARD = mmap.PAGESIZE
_PC_DATA_AMOUNT_MAX = (1 << 16) - 1
_SUBMIT_RETRIES = max(0, int(os.getenv("ROCKCHIP_SUBMIT_RETRIES", "4")))
_MAX_EW_GROUP_OPS = 48
_MAX_FP32_EW_GROUP_OPS = 16
_TASK_DESC_BYTES = ctypes.sizeof(rk.struct_rknpu_task)

def _pc(target:int, reg:int, value:int=0) -> int: return (target << 48) | ((value & 0xffffffff) << 16) | reg
def _align_up(value:int, alignment:int) -> int: return (value + alignment - 1) & ~(alignment - 1)
def _task_command_bytes(body_qwords:int) -> int: return _align_up(body_qwords + _PC_TAIL, 2) * 8
def _pcchain_sizes(body_qwords:list[int]) -> tuple[int, int]:
  """Exact command and descriptor BO sizes for one PC-chain, including prefetch guard."""
  if not body_qwords or any(not 0 < amount <= _PC_DATA_AMOUNT_MAX for amount in body_qwords): raise ValueError("invalid EW PC-chain body")
  return sum(_task_command_bytes(amount) for amount in body_qwords)+_CMD_PREFETCH_GUARD, len(body_qwords)*_TASK_DESC_BYTES

class RockchipAllocator(LRUAllocator['RockchipDevice']):
  def _alloc(self, size:int, options:BufferSpec) -> HCQBuffer: return self.dev._gpu_alloc(size)
  def _copyin(self, dest:HCQBuffer, src:memoryview):
    self.dev._sync_buffer(dest, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    ctypes.memmove(int(dest.va_addr), from_mv(src), src.nbytes)
    self.dev._sync_buffer(dest, rk.RKNPU_MEM_SYNC_TO_DEVICE)
  def _copyout(self, dest:memoryview, src:HCQBuffer):
    self.dev._sync_buffer(src, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    ctypes.memmove(from_mv(dest), int(src.va_addr), dest.nbytes)
  def _as_buffer(self, src:HCQBuffer):
    self.dev._sync_buffer(src, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    return to_mv(int(src.va_addr), src.size)
  def _offset(self, buf:HCQBuffer, size:int, offset:int): return buf.offset(offset, size)
  def _free(self, buf:HCQBuffer, options:BufferSpec): self.dev._gpu_free(buf)

class RockchipProgram(Program['RockchipDevice']):
  def __init__(self, dev:'RockchipDevice', obj:TinyELF):
    self.dev, self.name, self.image = dev, obj.name, decode_image(obj.lib)
    self._scratch_offsets:list[int] = []
    self._scratch_size = 0
    for spec in self.image.scratch:
      self._scratch_size = _align_up(self._scratch_size, spec.alignment)
      self._scratch_offsets.append(self._scratch_size)
      self._scratch_size += spec.size
    self._scratch_arena:HCQBuffer|None = None
    self.scratch:tuple[HCQBuffer, ...] = ()
    self.submit_count = 0
    self._cmd_buf:HCQBuffer|None = None
    self._task_buf:HCQBuffer|None = None
    self._standalone_cmd_buf:HCQBuffer|None = None
    self._standalone_task_buf:HCQBuffer|None = None
    self._pcchain_bodies:tuple[tuple[int, ...], ...]|None = None
    self._scratch_ew_bodies:dict[tuple[RKEWOp, ...], tuple[tuple[int, ...], ...]] = {}
    dev._touch_program(self)
    self._ensure_scratch()

  def _ensure_scratch(self) -> None:
    if self._scratch_arena is not None or not self._scratch_size: return
    self._scratch_arena = self.dev._gpu_alloc(self._scratch_size)
    self.scratch = tuple(self._scratch_arena.offset(offset, spec.size)
      for offset,spec in zip(self._scratch_offsets, self.image.scratch))

  def _release_resources(self) -> None:
    self.scratch = ()
    for attr in ("_scratch_arena", "_cmd_buf", "_task_buf", "_standalone_cmd_buf", "_standalone_task_buf"):
      if (buf:=getattr(self, attr, None)) is not None:
        setattr(self, attr, None)
        self.dev._gpu_free(buf)
    self._pcchain_bodies = None
    getattr(self, "_scratch_ew_bodies", {}).clear()

  @suppress_finalizing
  def __del__(self):
    self._release_resources()
    self.dev._forget_program(self)

  def _dma(self, buf:HCQBuffer) -> int: return int(buf.meta.dma_addr)+int(buf.va_addr)-int(buf.base.va_addr)

  def _ensure_buffer(self, attr:str, size:int, minimum:int, flags:int=0) -> HCQBuffer:
    if (buf:=getattr(self, attr)) is None or buf.size < size:
      new = self.dev._gpu_alloc(max(size, minimum), flags)
      setattr(self, attr, new)
      if buf is not None: self.dev._gpu_free(buf)
      return new
    return buf

  def _job_bufs(self, cmd:HCQBuffer) -> tuple[list[HCQBuffer], list[HCQBuffer]]:
    """Rocket attaches write fences only to out_bos; a handle must not appear in both lists."""
    call = list(getattr(self, "_call_bufs", ()))
    def unique(bufs:list[HCQBuffer|None]) -> list[HCQBuffer]:
      seen, out = set(), []
      for buf in bufs:
        if buf is None or (handle:=buf.meta.handle) in seen: continue
        seen.add(handle)
        out.append(buf)
      return out
    outs = unique([*call[:1], getattr(self, "_scratch_arena", None)])
    out_handles = {buf.meta.handle for buf in outs}
    ins = [buf for buf in unique([cmd, *call[1:]]) if buf.meta.handle not in out_handles]
    return ins, outs or [cmd]

  def _submit(self, cmd:HCQBuffer, task:HCQBuffer, n:int, standalone:bool=False) -> None:
    del standalone
    def submit() -> None:
      in_bufs, out_bufs = self._job_bufs(cmd)
      # Only FINI the CPU-written command stream. Scratch/inputs were already FINI'd after host
      # gathers; a second FINI after PREP writes stale CPU cache over DPU results.
      self.dev._sync_buffer(cmd, rk.RKNPU_MEM_SYNC_TO_DEVICE)
      rk.submit(self.dev.fd_ctl, task, n, in_bos=[buf.meta for buf in in_bufs], out_bos=[buf.meta for buf in out_bufs])
      scratch = getattr(self, "_scratch_arena", None)
      waited = False
      for buf in out_bufs:
        if buf is scratch: continue
        self.dev._sync_buffer(buf, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
        waited = True
      if not waited and out_bufs: self.dev._sync_buffer(out_bufs[0], rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    for attempt in range(_SUBMIT_RETRIES+1):
      try:
        submit()
        break
      except TimeoutError:
        self.dev.timeout_retries += 1
        if attempt == _SUBMIT_RETRIES: raise
        self.dev.reset_npu()
    self.submit_count += 1
    self.dev.submit_count += 1
    self.dev.task_count += n

  def _submit_pcchain(self, bodies:list[tuple[int, ...]]) -> None:
    """Submit contiguous FP16 EW tasks as one blocking PC chain."""
    packed_bodies, n = tuple(bodies), len(bodies)
    if self._pcchain_bodies == packed_bodies and self._cmd_buf is not None and self._task_buf is not None:
      self._submit(self._cmd_buf, self._task_buf, n)
      return
    cmd_size, task_need = _pcchain_sizes([len(body) for body in bodies])
    offsets:list[int] = []
    words = 0
    for body in bodies:
      offsets.append(words)
      words += _align_up(len(body) + _PC_TAIL, 2)
    need = words * 8
    assert cmd_size == need+_CMD_PREFETCH_GUARD
    cmd = self._ensure_buffer("_cmd_buf", cmd_size, _CMD_BUF_MIN)
    task = self._ensure_buffer("_task_buf", task_need, _TASK_BUF_MIN, rk.RKNPU_MEM_KERNEL_MAPPING)
    self.dev._sync_buffer(cmd, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    self.dev._sync_buffer(task, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    ctypes.memset(int(cmd.va_addr), 0, cmd_size)
    base_dma = self._dma(cmd)
    for i, body in enumerate(bodies):
      base = offsets[i]
      ctypes.memmove(int(cmd.va_addr) + base*8, (ctypes.c_uint64 * len(body))(*body), len(body)*8)
      # REGISTER_AMOUNTS=0 terminates the chain. Keep its speculative base-address fetch inside the mapped
      # zero-filled guard page: RK3588 can otherwise race completion with an IOMMU read from address zero.
      next_addr = (base_dma + (offsets[i+1] if i+1 < n else words)*8) & 0xfffffff0
      next_amount = len(bodies[i+1]) if i+1 < n else 0
      tail = (_pc(rk.TARGET_PC_REG, rk.REG_PC_BASE_ADDRESS, next_addr),
              _pc(rk.TARGET_PC_REG, rk.REG_PC_REGISTER_AMOUNTS, next_amount),
              _pc(rk.TARGET_VERSION, 0), _pc(rk.TARGET_PC, rk.REG_PC_OPERATION_ENABLE, 0x18))
      ctypes.memmove(int(cmd.va_addr) + (base+len(body))*8, (ctypes.c_uint64 * _PC_TAIL)(*tail), _PC_TAIL*8)
      desc = rk.struct_rknpu_task(0, 4, 0x18, 0x300, 0x1ffff, 0, len(body)+_PC_TAIL, 0, base_dma+base*8)
      ctypes.memmove(int(task.va_addr) + i*_TASK_DESC_BYTES, ctypes.addressof(desc), _TASK_DESC_BYTES)
    self._pcchain_bodies = packed_bodies
    self._submit(cmd, task, n)

  def _submit_standalone(self, body:tuple[int, ...]) -> None:
    """Submit one stateful DPU stage with the direct PC tail used by the vendor examples."""
    commands = body + (_pc(rk.TARGET_PC, rk.REG_PC_OPERATION_ENABLE, 0x18),)
    cmd_size, task_need = len(commands)*8+_CMD_PREFETCH_GUARD, _TASK_DESC_BYTES
    cmd = self._ensure_buffer("_standalone_cmd_buf", cmd_size, _CMD_BUF_MIN)
    task = self._ensure_buffer("_standalone_task_buf", task_need, _TASK_BUF_MIN, rk.RKNPU_MEM_KERNEL_MAPPING)
    self.dev._sync_buffer(cmd, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    self.dev._sync_buffer(task, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    ctypes.memset(int(cmd.va_addr), 0, cmd_size)
    ctypes.memmove(int(cmd.va_addr), (ctypes.c_uint64 * len(commands))(*commands), len(commands)*8)
    desc = rk.struct_rknpu_task(0, 4, 0x18, 0x300, 0x1ffff, 0, len(commands), 0, self._dma(cmd))
    ctypes.memmove(int(task.va_addr), ctypes.addressof(desc), _TASK_DESC_BYTES)
    self._submit(cmd, task, 1, standalone=True)

  def _kick_fp16(self) -> None:
    """Rocket has no reset UAPI. One FP16 ADD restores DPU format after INT16 or a long EW chain."""
    if (kick:=getattr(self.dev, "_fp16_kick_buf", None)) is None:
      kick = self.dev._fp16_kick_buf = self.dev._gpu_alloc(64)
    saved_call, saved_counts = self._call_bufs, (self.dev.submit_count, self.dev.task_count, self.submit_count)
    self._call_bufs = (kick,)
    try:
      # ponytail: in-place ADD doubles fp16 to Inf after ~16 restores; rewrite finite ones every kick.
      self.dev._sync_buffer(kick, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
      ones = np.ones(32, dtype=np.float16)
      ctypes.memmove(int(kick.va_addr), ones.ctypes.data, ones.nbytes)
      self.dev._sync_buffer(kick, rk.RKNPU_MEM_SYNC_TO_DEVICE)
      arg = RKArg(RKBufferKind.ARG, 0)
      # stateful so BS/BN bypass and DATA_FORMAT overwrite leftover compare/FP32_OUT from long EW chains
      body = patch_stage(emit_ew_stage(arg, arg, arg, 8, _EW_CFG[Ops.ADD], stateful=True),
                         lambda _kind,_index: self._dma(kick))
      self._submit_standalone(body)
    finally:
      self._call_bufs = saved_call
      self.dev.submit_count, self.dev.task_count, self.submit_count = saved_counts
    self.dev._native_int16 = False

  def _run_int32_conversion(self, op:RKEWOp, address, buffer) -> None:
    """Widen/narrow exact integer lanes. Rocket DPU INT32_OUT drops tiles even one job at a time."""
    del address
    to_int32 = op.int32_output
    if to_int32 and op.lhs.kind is not RKBufferKind.SCRATCH:
      raise RuntimeError("INT32 EW conversion requires scratch input")
    source, dest = buffer(op.lhs.kind, op.lhs.index), buffer(op.dst.kind, op.dst.index)
    src_itemsize, dst_itemsize = (2, 1 if op.bool_output else 4) if to_int32 else (4, 2)
    source_need = op.lhs.addend+op.count*src_itemsize
    dest_need = op.dst.addend+op.count*dst_itemsize
    if source_need > source.size or dest_need > dest.size:
      raise RuntimeError(f"INT32 conversion exceeds buffer: source {source_need}/{source.size}, "
                         f"destination {dest_need}/{dest.size}; slots lhs={op.lhs.index} dst={op.dst.index}")
    self.dev._sync_buffer(source, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    self.dev._sync_buffer(dest, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    if to_int32:
      src = np.frombuffer(to_mv(int(source.va_addr), source.size), dtype=np.float16)
      lanes = np.asarray(src[op.lhs.addend//2:op.lhs.addend//2+op.count])
      out = (lanes != 0).astype(np.uint8) if op.bool_output else lanes.astype(np.float32).astype(np.int32)
    else:
      src = np.frombuffer(to_mv(int(source.va_addr), source.size), dtype=np.int32)
      out = np.asarray(src[op.lhs.addend//4:op.lhs.addend//4+op.count], dtype=np.float32).astype(np.float16)
    ctypes.memmove(int(dest.va_addr)+op.dst.addend, out.ctypes.data, op.count*dst_itemsize)
    self.dev._sync_buffer(dest, rk.RKNPU_MEM_SYNC_TO_DEVICE)

  def _widen_fp16_identity(self, ops:tuple[RKEWOp, ...], buffer) -> None:
    """Widen packed FP16 lanes to FP32 storage. Rocket DPU FP32_OUT drops a mid-buffer hole on multi-tile stores."""
    srcs, dsts = [], []
    for op in ops:
      src, dst = buffer(op.lhs.kind, op.lhs.index), buffer(op.dst.kind, op.dst.index)
      if op.lhs.addend+op.count*2 > src.size or op.dst.addend+op.count*4 > dst.size:
        raise RuntimeError("FP32 identity widen exceeds buffer")
      srcs.append(src); dsts.append(dst)
    self.dev._sync_buffers(tuple(dict.fromkeys(srcs+dsts)), rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    for op,src,dst in zip(ops, srcs, dsts):
      start = op.lhs.addend//2
      widened = np.frombuffer(to_mv(int(src.va_addr), src.size), dtype=np.float16)[start:start+op.count].astype(np.float32)
      ctypes.memmove(int(dst.va_addr)+op.dst.addend, widened.ctypes.data, op.count*4)
    self.dev._sync_buffers(tuple(dict.fromkeys(dsts)), rk.RKNPU_MEM_SYNC_TO_DEVICE)

  def _run_ew_ops(self, address, buffer, ops:tuple[RKEWOp, ...]|None=None, *, tile_groups:bool=True) -> None:
    ops = self.image.ew_ops if ops is None else ops
    if not ops: return
    scratch_int16 = bool(ops) and all(op.int16_input and op.int16_output and not op.submit_barrier and not op.compare and
      op.dst.kind is RKBufferKind.SCRATCH and op.lhs.kind is RKBufferKind.SCRATCH and op.rhs.kind is RKBufferKind.SCRATCH for op in ops)
    if scratch_int16:
      if (cached:=self._scratch_ew_bodies.get(ops)) is None:
        stages = []
        for op in ops:
          for start in range(0, op.count, _MAX_EW_ELEMS_FP16):
            count, offset = min(_MAX_EW_ELEMS_FP16, op.count-start), start*2
            stages.append(patch_stage(emit_ew_stage(
              RKArg(op.dst.kind, op.dst.index, op.dst.addend+offset), RKArg(op.lhs.kind, op.lhs.index, op.lhs.addend+offset),
              RKArg(op.rhs.kind, op.rhs.index, op.rhs.addend+offset), count, op.ew_cfg,
              stateful=True, int16_output=True, int16_input=True), address))
        self._scratch_ew_bodies[ops] = cached = tuple(stages)
      self._submit_pcchain(list(cached))
      return
    if tile_groups:
      groups:list[tuple[RKEWOp, ...]] = []
      start = 0
      for i,op in enumerate(ops):
        if i > start and op.submit_barrier:
          groups.append(ops[start:i])
          start = i
      groups.append(ops[start:])
      spatial = tuple(group[0].stateful and group[0].count > _MAX_EW_ELEMS_FP16 and
        all(op.count == group[0].count and not (op.compare or op.int16_input or op.int16_output or op.int32_input or
                                               op.int32_output or op.ew_cfg & _EW_STAGE_FP32_OUT) for op in group)
        for group in groups)
      sequential = tuple(group[0].stateful and len(group) > _MAX_EW_GROUP_OPS and max(op.count for op in group) <= _MAX_EW_ELEMS_FP16 and
                         not any(op.int32_input or op.int32_output or op.ew_cfg & _EW_STAGE_FP32_OUT for op in group)
                         for group in groups)
      if any(tiled or split for tiled,split in zip(spatial, sequential)):
        for group,tiled,split in zip(groups, spatial, sequential):
          if split:
            for chunk_start in range(0, len(group), _MAX_EW_GROUP_OPS):
              chunk = list(group[chunk_start:chunk_start+_MAX_EW_GROUP_OPS])
              chunk[0] = replace(chunk[0], submit_barrier=False, stateful=True)
              self._run_ew_ops(address, buffer, tuple(chunk), tile_groups=False)
          elif not tiled:
            self._run_ew_ops(address, buffer, group, tile_groups=False)
          else:
            for tile_start in range(0, group[0].count, _MAX_EW_ELEMS_FP16):
              count, offset = min(_MAX_EW_ELEMS_FP16, group[0].count-tile_start), tile_start*2
              tile_bodies = [patch_stage(emit_ew_stage(
                RKArg(op.dst.kind, op.dst.index, op.dst.addend+offset),
                RKArg(op.lhs.kind, op.lhs.index, op.lhs.addend+offset),
                RKArg(op.rhs.kind, op.rhs.index, op.rhs.addend+offset), count, op.ew_cfg,
                stateful=op.stateful or i == 0), address) for i,op in enumerate(group)]
              self._submit_pcchain(tile_bodies)
        return
    bodies:list[tuple[int, ...]] = []
    body_precision = 0
    for i, op in enumerate(ops):
      if op.submit_barrier and bodies:
        self._submit_pcchain(bodies)
        bodies.clear()
        body_precision = 0
      if op.ew_cfg & _EW_STAGE_FP32_OUT:
        if any(not later.ew_cfg & _EW_STAGE_FP32_OUT for later in ops[i+1:]):
          raise RuntimeError("FP32 EW output must be terminal")
        if bodies: self._submit_pcchain(bodies)
        later = ops[i:]
        max_cfg = _EW_CFG[Ops.MAX]
        if all((op.ew_cfg & ~_EW_STAGE_FP32_OUT) == max_cfg and op.lhs == op.rhs for op in later):
          self._widen_fp16_identity(later, buffer)
        else:
          stages = [patch_stage(emit_ew_stage(op.dst, op.lhs, op.rhs, op.count, op.ew_cfg), address) for op in later]
          for start in range(0, len(stages), _MAX_FP32_EW_GROUP_OPS):
            self._submit_pcchain(stages[start:start+_MAX_FP32_EW_GROUP_OPS])
            self.dev.reset_npu()
        bodies.clear()
        break
      if op.int16_input and op.int32_output:
        if op.int16_output or op.int32_input: raise RuntimeError("conflicting INT16→INT32 EW precision")
        if op.dst.kind is RKBufferKind.ARG and i != len(ops)-1:
          raise RuntimeError("INT32 argument output must be terminal")
        if bodies and body_precision not in (0, 16):
          self._submit_pcchain(bodies)
          bodies.clear()
        stages = []
        for start in range(0, op.count, 8):
          count = min(8, op.count-start)
          stages.append(patch_stage(emit_ew_stage(
            RKArg(op.dst.kind, op.dst.index, op.dst.addend+start*4),
            RKArg(op.lhs.kind, op.lhs.index, op.lhs.addend+start*2),
            RKArg(op.rhs.kind, op.rhs.index, op.rhs.addend+start*2), count, op.ew_cfg,
            stateful=True, int32_output=True, int16_input=True), address))
        bodies.extend(stages)
        body_precision = 0
        continue
      if op.int16_input and op.int16_output or op.int32_input and op.int32_output:
        precision = 16 if op.int16_input else 32
        if bodies and body_precision != precision:
          self._submit_pcchain(bodies)
          bodies.clear()
        body_precision, itemsize = precision, precision//8
        limit = _MAX_EW_ELEMS_FP16 if precision == 16 else _MAX_EW_ELEMS_FP16//2
        for start in range(0, op.count, limit):
          count, offset = min(limit, op.count-start), start*itemsize
          stage = emit_ew_stage(RKArg(op.dst.kind, op.dst.index, op.dst.addend+offset),
                                RKArg(op.lhs.kind, op.lhs.index, op.lhs.addend+offset),
                                RKArg(op.rhs.kind, op.rhs.index, op.rhs.addend+offset), count, op.ew_cfg,
                                stateful=True, int32_output=precision == 32, int32_input=precision == 32,
                                int16_output=precision == 16, int16_input=precision == 16)
          bodies.append(patch_stage(stage, address))
        continue
      if op.int32_input or op.int32_output:
        if op.int32_output and op.dst.kind is RKBufferKind.ARG and i != len(ops)-1:
          raise RuntimeError("INT32 argument output must be terminal")
        if bodies:
          self._submit_pcchain(bodies)
          bodies.clear()
        self._run_int32_conversion(op, address, buffer)
        body_precision = 0
        continue
      if op.int16_input:
        raise RuntimeError("mixed INT16 EW conversion is unsupported")
      if body_precision:
        self._submit_pcchain(bodies)
        self.dev.reset_npu()
        bodies.clear()
        body_precision = 0
      if op.compare:
        if bodies:
          self._submit_pcchain(bodies)
          bodies.clear()
        for start in range(0, op.count, _MAX_EW_ELEMS_FP16):
          count = min(_MAX_EW_ELEMS_FP16, op.count-start)
          offset = start*2
          stage = emit_ew_stage(RKArg(op.dst.kind, op.dst.index, op.dst.addend+offset),
                                RKArg(op.lhs.kind, op.lhs.index, op.lhs.addend+offset),
                                RKArg(op.rhs.kind, op.rhs.index, op.rhs.addend+offset), count, op.ew_cfg, compare=True)
          self.dev.reset_npu()
          self._submit_standalone(patch_stage(stage, address))
          self.dev.reset_npu()
        continue
      for start in range(0, op.count, _MAX_EW_ELEMS_FP16):
        count = min(_MAX_EW_ELEMS_FP16, op.count-start)
        offset = start*2
        stage = emit_ew_stage(RKArg(op.dst.kind, op.dst.index, op.dst.addend+offset),
                              RKArg(op.lhs.kind, op.lhs.index, op.lhs.addend+offset),
                              RKArg(op.rhs.kind, op.rhs.index, op.rhs.addend+offset), count, op.ew_cfg,
                              stateful=op.stateful or op.int16_output, int16_output=op.int16_output)
        bodies.append(patch_stage(stage, address))
    if bodies: self._submit_pcchain(bodies)

  def __call__(self, *bufs:HCQBuffer, global_size=(1,1,1), local_size=(1,1,1), vals=(), wait=False, **kwargs):
    del global_size, local_size, vals, kwargs
    self.dev._touch_program(self)
    self._ensure_scratch()
    self._call_bufs = bufs
    def buffer(kind:RKBufferKind, index:int) -> HCQBuffer:
      if kind is RKBufferKind.ARG:
        if index >= len(bufs): raise RuntimeError(f"RKImage argument slot {index} is not bound")
        return bufs[index]
      if index >= len(self.scratch): raise RuntimeError(f"RKImage scratch slot {index} is not declared")
      return self.scratch[index]
    self.dev._sync_buffers((*bufs, *((self._scratch_arena,) if self._scratch_arena is not None else ())), rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    for i in range(len(self.image.constants)//2):
      if i >= len(self.scratch): break
      lane = self.image.constants[i*2:i*2+2]
      bits = lane * (self.scratch[i].size//len(lane))
      ctypes.memmove(int(self.scratch[i].va_addr), bits, len(bits))
    linear:dict[int, np.ndarray] = {}
    cleared_scratch:set[int] = set()
    def apply_host_addresses(ops:tuple[RKHostAddress, ...], scatter:bool) -> None:
      for op in ops:
        source, indices, dest = buffer(op.src.kind, op.src.index), buffer(op.index.kind, op.index.index), buffer(op.dst.kind, op.dst.index)
        lane_dtype = {1:np.uint8, 2:np.uint16, 4:np.uint32}[op.itemsize]
        index_dtype = {2:np.int16, 4:np.int32}[op.index_itemsize]
        if op.src.addend % op.itemsize or op.dst.addend % op.itemsize or op.index.addend % op.index_itemsize:
          raise RuntimeError("unaligned RKHostAddress")
        src = np.frombuffer(to_mv(int(source.va_addr), source.size), dtype=lane_dtype)[op.src.addend//op.itemsize:]
        idx = np.frombuffer(to_mv(int(indices.va_addr), indices.size), dtype=index_dtype)[
          op.index.addend//op.index_itemsize:op.index.addend//op.index_itemsize+op.count].astype(np.intp)
        dst = np.frombuffer(to_mv(int(dest.va_addr), dest.size), dtype=lane_dtype)[op.dst.addend//op.itemsize:]
        if len(idx) != op.count or len(src) < (op.count if scatter else op.src_count) or len(dst) < (op.dst_count if scatter else op.count):
          raise RuntimeError("RKHostAddress exceeds buffer")
        limit = op.dst_count if scatter else op.index_limit or op.src_count
        if op.normalize_negative: idx = np.where(idx < 0, idx+limit, idx)
        valid = (idx >= 0) & (idx < limit)
        if not scatter:
          idx = op.base + np.arange(op.count, dtype=np.intp)*op.lane_stride + idx*op.index_scale
          valid &= (idx >= 0) & (idx < op.src_count)
        if scatter:
          for lane in range(op.count):
            if valid[lane]: dst[idx[lane]] = src[lane]
        else:
          dst[:op.count] = op.fill_bits
          dst[np.nonzero(valid)[0]] = src[idx[valid]]
    def apply_gathers(gathers:tuple[RKGather, ...], clear_scratch:bool) -> None:
      for gather in gathers:
        dest = buffer(gather.dst_kind, gather.dst_index)
        if clear_scratch and gather.dst_kind is RKBufferKind.SCRATCH and gather.dst_index not in cleared_scratch:
          ctypes.memset(int(dest.va_addr), 0, dest.size)
          cleared_scratch.add(gather.dst_index)
        lane_dtype = {1:np.uint8, 2:np.uint16, 4:np.uint32}[gather.itemsize]
        dst = np.frombuffer(to_mv(int(dest.va_addr), dest.size), dtype=lane_dtype)
        if gather.count not in linear: linear[gather.count] = np.arange(gather.count, dtype=np.intp)
        dst_index = gather.dst_addend + linear[gather.count] * gather.dst_stride
        if gather.values: dst[dst_index] = gather.values
        elif gather.offsets:
          source = buffer(gather.src_kind, gather.src_index)
          src = np.frombuffer(to_mv(int(source.va_addr), source.size), dtype=lane_dtype)
          index = np.asarray(gather.offsets, dtype=np.intp)
          valid = index >= 0
          if not gather.partial: dst[dst_index] = gather.fill_bits
          dst[dst_index[valid]] = src[index[valid]]
        else:
          source = buffer(gather.src_kind, gather.src_index)
          src = np.frombuffer(to_mv(int(source.va_addr), source.size), dtype=lane_dtype)
          index = np.full(gather.count, gather.base, dtype=np.intp)
          for divisor, limit, stride in gather.axes: index += (linear[gather.count]//divisor%limit)*stride
          dst[dst_index] = src[index]
    apply_gathers(self.image.gathers, True)
    apply_host_addresses(self.image.host_gathers, False)
    self.dev._sync_buffers((*bufs, *((self._scratch_arena,) if self._scratch_arena is not None else ())), rk.RKNPU_MEM_SYNC_TO_DEVICE)
    def address(kind:RKBufferKind, index:int) -> int:
      if kind is RKBufferKind.ARG:
        if index >= len(bufs): raise RuntimeError(f"RKImage argument slot {index} is not bound")
        return self._dma(bufs[index])
      if index >= len(self.scratch): raise RuntimeError(f"RKImage scratch slot {index} is not declared")
      return self._dma(self.scratch[index])
    start = time.perf_counter()
    native_int16 = any(op.int16_input or op.int16_output for op in self.image.ew_ops)
    if self.image.ew_ops and self.dev._native_int16 and not native_int16: self._kick_fp16()
    def synchronized_gathers(gathers:tuple[RKGather, ...], clear_scratch:bool) -> None:
      touched = {(g.src_kind, g.src_index) for g in gathers if not g.values}
      touched.update((g.dst_kind, g.dst_index) for g in gathers)
      self.dev._sync_buffers(tuple(buffer(kind, index) for kind,index in touched), rk.RKNPU_MEM_SYNC_FROM_DEVICE)
      apply_gathers(gathers, clear_scratch)
      self.dev._sync_buffers(tuple(buffer(kind, index) for kind,index in {(g.dst_kind, g.dst_index) for g in gathers}),
                             rk.RKNPU_MEM_SYNC_TO_DEVICE)
    if self.image.mid_gathers:
      cursor = 0
      by_point:dict[int, list[RKGather]] = {}
      for gather in self.image.mid_gathers:
        by_point.setdefault(gather.after if gather.after >= 0 else self.image.gather_after, []).append(gather)
      for point,gathers in sorted(by_point.items()):
        self._run_ew_ops(address, buffer, self.image.ew_ops[cursor:point])
        synchronized_gathers(tuple(gathers), True)
        cursor = point
      self._run_ew_ops(address, buffer, self.image.ew_ops[cursor:])
    else: self._run_ew_ops(address, buffer)
    if self.image.ew_ops: self.dev._native_int16 = native_int16
    if self.image.post_gathers: synchronized_gathers(self.image.post_gathers, False)
    if self.image.host_scatters:
      touched = {(op.src.kind, op.src.index) for op in self.image.host_scatters} | \
                {(op.index.kind, op.index.index) for op in self.image.host_scatters} | \
                {(op.dst.kind, op.dst.index) for op in self.image.host_scatters}
      self.dev._sync_buffers(tuple(buffer(kind, index) for kind,index in touched), rk.RKNPU_MEM_SYNC_FROM_DEVICE)
      apply_host_addresses(self.image.host_scatters, True)
      self.dev._sync_buffers(tuple(buffer(op.dst.kind, op.dst.index) for op in self.image.host_scatters), rk.RKNPU_MEM_SYNC_TO_DEVICE)
    if (fill:=self.image.fill) is not None:
      bits = self.image.constants[:fill.itemsize] * fill.count
      dest = bufs[fill.dst.index] if fill.dst.kind is RKBufferKind.ARG else self.scratch[fill.dst.index]
      self.dev._sync_buffer(dest, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
      ctypes.memmove(int(dest.va_addr), bits, len(bits))
      self.dev._sync_buffer(dest, rk.RKNPU_MEM_SYNC_TO_DEVICE)
    if self.image.ew_ops: self._kick_fp16()
    return time.perf_counter()-start if wait else None

class RockchipDevice(Compiled):
  def __init__(self, device:str):
    if (path:=os.getenv("ROCKCHIP_DRM") or os.getenv("ROCKET_DEVICE")): self.fd_ctl = FileIOInterface(path, os.O_RDWR)
    else:
      last_error:OSError|None = None
      for candidate in (*sorted(glob.glob("/dev/accel/accel*")), *sorted(glob.glob("/dev/dri/renderD*")),
                        *sorted(glob.glob("/dev/dri/card*"))):
        try:
          self.fd_ctl = FileIOInterface(candidate, os.O_RDWR)
          break
        except OSError as exc: last_error = exc
      else: raise last_error or FileNotFoundError("No Rocket device found")
    self.submit_count = self.task_count = self.timeout_retries = 0
    self._native_int16 = False
    self.reset_npu()
    self._program_resource_limit = max(1, int(os.getenv("ROCKCHIP_PROGRAM_CACHE", "32")))
    self._program_resources:collections.OrderedDict[int, weakref.ReferenceType[RockchipProgram]] = collections.OrderedDict()
    super().__init__(device, RockchipAllocator(self), [RockchipRenderer, RockchipBoolRenderer], RockchipProgram)
  def _touch_program(self, program:RockchipProgram) -> None:
    self._program_resources.pop(id(program), None)
    self._program_resources[id(program)] = weakref.ref(program)
    while len(self._program_resources) > self._program_resource_limit:
      _, reference = self._program_resources.popitem(last=False)
      if (old:=reference()) is not None: old._release_resources()
  def _forget_program(self, program:RockchipProgram) -> None: self._program_resources.pop(id(program), None)
  def _gpu_alloc(self, size:int, flags:int=0) -> HCQBuffer:
    del flags
    alloc = max(4096, (size+4095)&-4096)
    try: meta = rk.DRM_IOCTL_ROCKET_CREATE_BO(self.fd_ctl, size=alloc)
    except OSError as exc: raise MemoryError(f"Rocket GEM allocation failed for {alloc} bytes") from exc
    try: mapped = self.fd_ctl.mmap(0, alloc, mmap.PROT_READ|mmap.PROT_WRITE, mmap.MAP_SHARED, meta.offset)
    except Exception as exc:
      try: rk.DRM_IOCTL_RKNPU_MEM_DESTROY(self.fd_ctl, handle=meta.handle, reserved=0, obj_addr=meta.obj_addr)
      except (OSError, RuntimeError): pass
      raise MemoryError(f"Rocket GEM mapping failed for {alloc} bytes") from exc
    return HCQBuffer(mapped, size, meta=meta)
  def _sync_buffer(self, buf:HCQBuffer, flags:int):
    rk.DRM_IOCTL_RKNPU_MEM_SYNC(self.fd_ctl, flags=flags, reserved=0, obj_addr=buf.meta.obj_addr, offset=0, size=buf.meta.size)
  def _sync_buffers(self, bufs:tuple[HCQBuffer, ...], flags:int):
    seen:set[int] = set()
    for buf in bufs:
      if buf.meta.obj_addr in seen: continue
      seen.add(buf.meta.obj_addr)
      self._sync_buffer(buf, flags)
  def _gpu_free(self, buf:HCQBuffer):
    FileIOInterface.munmap(int(buf.base.va_addr), max(4096, (buf.base.size+4095)&-4096))
    rk.DRM_IOCTL_RKNPU_MEM_DESTROY(self.fd_ctl, handle=buf.meta.handle, reserved=0, obj_addr=buf.meta.obj_addr)
  def reset_npu(self):
    rk.DRM_IOCTL_RKNPU_ACTION(self.fd_ctl, flags=rk.RKNPU_ACT_RESET, value=0)
    self._native_int16 = False
  def synchronize(self): pass
