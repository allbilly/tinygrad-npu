"""Blocking Apple Neural Engine matrix multiplication through the M1 reference runtime.

This device executes explicit FP16 GEMM plans. Other model operations stay on
the chosen CPU device. Plans and their host buffers survive JIT replay.

The register-level runtime is the direct M1 implementation in the reference
tree (``ANE_REF``, ``~/ane`` by default): ``qwen35/ane.py`` compiles
``qwen35/ane_matmul.c`` and opens ``/dev/accel/accel*``. No CoreML, no E5RT, no
``.mlmodel``. ``extra/ane/ane_linear.py`` selects the Linears and builds the
graph programs; this module owns the device, its host memory and the plans.
"""
from __future__ import annotations
import ctypes, functools, mmap, os, pathlib, platform, struct, sys, threading, time
from dataclasses import dataclass, replace
from typing import Any

from tinygrad.device import Allocator, BufferSpec, Compiled, Program, TinyELF
from tinygrad.helpers import from_mv, getenv, mv_address, round_up
from tinygrad.runtime.autogen import libc

ANE_REF = pathlib.Path(os.path.expanduser(getenv("ANE_REF", "~/ane")))
# ane_matmul.c's BATCH: the most rows one plan submission accepts.
ANE_BATCH = 32
# ane_matmul.c rejects inputs above 32736 elements in one dimension.
ANE_MAX_DIM = 32736
# 16384 is the largest output width that completed on this M1 (24576 timed out).
ANE_MAX_COLS = int(getenv("ANE_MAX_COLS", 16384))
# The M1 ANE times out on K above 4096 (the 2B model's ssm_out/down are K=6144).
ANE_MAX_DEPTH = int(getenv("ANE_MAX_DEPTH", 4096))


@dataclass(frozen=True)
class AneBuffer:
    addr: int
    size: int
    meta: Any


@dataclass(frozen=True)
class AnePlan:
    handle: Any
    ptr: int
    cols: int
    depth: int
    limit: float


def _open_ane():
    """Open the shared ANE device through the reference runtime."""
    source = ANE_REF / "qwen35" / "ane.py"
    if not source.exists():
        raise RuntimeError(f"ANE reference tree not found at {ANE_REF}; set ANE_REF")
    sys.path.insert(0, str(ANE_REF))
    from qwen35.ane import Ane

    return Ane()


# Input scaling as one host call: the reference runs a plan on FP16-limited
# inputs, so each row is shifted by a power of two into the plan's limit and the
# output is shifted back. The scratch space arrives from the device allocator,
# which keeps this image read-only and executable.
_SCALED_SRC = """
extern float fabsf(float);
extern float floorf(float);
extern float log2f(float);
extern float ldexpf(float, int);
typedef int (*run_fn)(void *, const float *, float *, int);
int ane_run_scaled(void *plan, void *run_batch, const float *input, float *output,
                   int rows, int in_cols, int out_cols, float limit, float *scaled, int *shifts) {
  run_fn run = (run_fn)run_batch;
  if (rows < 1 || rows > 32 || in_cols < 1 || in_cols > 32768 || out_cols < 1) return 0;
  for (int r = 0; r < rows; ++r) {
    const float *x = input + (unsigned long)r * in_cols;
    float *s = scaled + (unsigned long)r * in_cols;
    float peak = 0;
    for (int k = 0; k < in_cols; ++k) { float a = fabsf(x[k]); if (a > peak) peak = a; }
    int shift = 0;
    if (peak > 0) {
      shift = (int)floorf(log2f(limit) - log2f(peak));
      if (shift > 126) shift = 126;
      if (shift < -126) shift = -126;
    }
    shifts[r] = shift;
    float scale = ldexpf(1.f, shift);
    for (int k = 0; k < in_cols; ++k) s[k] = x[k] * scale;
  }
  if (!run(plan, scaled, output, rows)) return 0;
  for (int r = 0; r < rows; ++r) {
    float inv = ldexpf(1.f, -shifts[r]);
    float *o = output + (unsigned long)r * out_cols;
    for (int k = 0; k < out_cols; ++k) o[k] *= inv;
  }
  return 1;
}
"""


def _jit_entry(src: str) -> tuple[int, mmap.mmap]:
  """Compile one C source and map it executable, without writing a shared library."""
  from tinygrad.runtime.support.compiler_cpu import ClangCompiler
  from tinygrad.runtime.support.elf import jit_loader

  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine().lower())
  image = jit_loader(ClangCompiler([arch, "native"]).compile_to_obj(src), link_libs=["m"])
  mem = mmap.mmap(-1, round_up(len(image), mmap.PAGESIZE))
  mem.write(image)
  addr = mv_address(mem)
  if libc.mprotect(ctypes.c_void_p(addr), len(mem), libc.PROT_READ | libc.PROT_EXEC) != 0:
    raise OSError(ctypes.get_errno(), "mprotect of the ANE host program failed")
  return addr, mem


@functools.cache
def _scaled_entry():
  addr, mem = _jit_entry(_SCALED_SRC)
  fn = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p,
                        ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_float,
                        ctypes.c_void_p, ctypes.c_void_p)(addr)
  setattr(fn, "_image", mem)  # the callable must keep the mapping alive
  return fn


class AneAllocator(Allocator['AneDevice']):
  def _alloc(self, size: int, options: BufferSpec) -> AneBuffer: return self.dev.allocate(size)
  def _free(self, buf: AneBuffer, options: BufferSpec): self.dev.free(buf)
  def _copyin(self, dest: AneBuffer, src: memoryview):
    self.dev.check_healthy()
    if src.nbytes > dest.size: raise ValueError(f'ANE copy exceeds its destination: {src.nbytes} > {dest.size}')
    ctypes.memmove(dest.addr, from_mv(src), src.nbytes)
  def _copyout(self, dest: memoryview, src: AneBuffer):
    self.dev.check_healthy()
    if dest.nbytes > src.size: raise ValueError(f'ANE copy exceeds its source: {dest.nbytes} > {src.size}')
    ctypes.memmove(from_mv(dest), src.addr, dest.nbytes)
  def _offset(self, buf: AneBuffer, size: int, offset: int): return replace(buf, addr=buf.addr+offset, size=size)


class AneProgram(Program['AneDevice']):
  """One plan submission: the binary payload is (plan id, rows)."""

  def __init__(self, dev: 'AneDevice', obj: TinyELF):
    self.dev = dev
    self.plan_id, self.rows = struct.unpack("<II", obj.lib)

  def __call__(self, *bufs: AneBuffer, global_size=(1, 1, 1), local_size=(1, 1, 1),
               vals: tuple[int, ...] = (), wait: bool = False, timeout: int | None = None) -> float | None:
    out, lhs = bufs
    return self.dev.run(self.plan_id, self.rows, out, lhs, wait=wait)


class _AneHardware:
  def __init__(self):
    self.ane = _open_ane()
    self.lock = threading.Lock()
    self.users = 0
    lib = getattr(self.ane, "lib", None)
    native = getattr(lib, "ane_plan_run_batch", None) if lib is not None else None
    self.native_fn: int | None = ctypes.cast(native, ctypes.c_void_p).value if native is not None else None
    limits = getattr(self.ane, "input_limits", None)
    self.input_limits: dict[Any, float] = limits if isinstance(limits, dict) else {}
    self.native_run = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_int)(
      self.native_fn) if self.native_fn is not None else None
    self.scaled = _scaled_entry() if self.native_fn is not None else None


_hardware_lifetime_lock = threading.Lock()

@functools.cache
def _hardware() -> _AneHardware: return _AneHardware()


class AneDevice(Compiled):
  def __init__(self, device: str):
    with _hardware_lifetime_lock:
      try: self.hw = _hardware()
      except Exception as exc: raise RuntimeError(f"M1 ANE device is unavailable: {exc}") from exc
      self.hw.users += 1
    self.lock, self.released = self.hw.lock, False
    self.plans: dict[int, AnePlan] = {}
    self.next_plan = 0
    self.allocations: dict[int, AneBuffer] = {}
    self.mapped_bytes = self.allocation_count = 0
    self.submit_count, self.task_count, self.submit_seconds = 0, 0, 0.0
    self.scratch: AneBuffer | None = None
    try: super().__init__(device, AneAllocator(self), [], AneProgram)
    except BaseException:
      self.finalize()
      raise

  @property
  def batch(self) -> int: return ANE_BATCH
  @property
  def max_cols(self) -> int: return ANE_MAX_COLS
  @property
  def max_depth(self) -> int: return ANE_MAX_DEPTH
  @property
  def native(self) -> bool: return self.hw.native_fn is not None
  @property
  def submissions(self) -> int: return self.submit_count

  def check_healthy(self):
    if self.released: raise RuntimeError('This worker released its ANE ownership')

  def create_plan(self, weight) -> int:
    """Pack one FP16 weight tile into a resident plan; returns its device-local id."""
    self.check_healthy()
    with self.lock:
      handle = self.hw.ane.create(weight)
      if handle is None: raise RuntimeError(f"ANE could not prepare a {weight.shape[1]} x {weight.shape[0]} matrix")
      plan_id = self.next_plan
      self.next_plan += 1
      limit = float(self.hw.input_limits.get(handle, 64.0)) if self.native else 0.0
      self.plans[plan_id] = AnePlan(handle, int(handle), int(weight.shape[0]), int(weight.shape[1]), limit)
      return plan_id

  def free_plan(self, plan_id: int):
    with self.lock:
      if (plan := self.plans.pop(plan_id, None)) is not None: self.hw.ane.free(plan.handle)

  def _scaled_scratch(self, rows: int, in_cols: int) -> tuple[int, int]:
    need = rows * in_cols * 4 + rows * 4
    if self.scratch is None or self.scratch.size < need:
      if self.scratch is not None: self.free(self.scratch)
      self.scratch = self.allocate(need)
    return self.scratch.addr, self.scratch.addr + rows * in_cols * 4

  def run(self, plan_id: int, rows: int, out: AneBuffer, lhs: AneBuffer, wait: bool = False) -> float | None:
    with self.lock:
      self.check_healthy()
      if (plan := self.plans.get(plan_id)) is None: raise RuntimeError(f"unknown ANE plan {plan_id}")
      if not 1 <= rows <= ANE_BATCH:
        raise ValueError(f"ANE plan {plan_id} takes 1..{ANE_BATCH} rows, got {rows}")
      if lhs.size < rows * plan.depth * 4:
        raise RuntimeError(f"ANE input for plan {plan_id} is {lhs.size} bytes, needs {rows * plan.depth * 4}")
      if out.size < rows * plan.cols * 4:
        raise RuntimeError(f"ANE output for plan {plan_id} is {out.size} bytes, needs {rows * plan.cols * 4}")
      start = time.perf_counter()
      if self.hw.native_run is None:
        import numpy as np
        values = np.frombuffer((ctypes.c_char * (rows * plan.depth * 4)).from_address(lhs.addr), dtype=np.float32)
        result = np.asarray(self.hw.ane.run(plan.handle, values.reshape(rows, plan.depth), plan.cols), dtype=np.float32)
        if result.shape != (rows, plan.cols):
          raise RuntimeError(f"ANE returned {result.shape} for plan {plan_id}, expected {(rows, plan.cols)}")
        ctypes.memmove(out.addr, result.ctypes.data, result.nbytes)
      else:
        if self.hw.scaled is None:
          raise RuntimeError("ANE input-scaling wrapper was not built; refusing an unscaled submission")
        scaled, shifts = self._scaled_scratch(rows, plan.depth)
        ok = self.hw.scaled(ctypes.c_void_p(plan.ptr), ctypes.c_void_p(self.hw.native_fn), ctypes.c_void_p(lhs.addr),
                            ctypes.c_void_p(out.addr), rows, plan.depth, plan.cols, plan.limit,
                            ctypes.c_void_p(scaled), ctypes.c_void_p(shifts))
        if not ok:
          raise RuntimeError(f"ANE submission failed: plan={plan_id} rows={rows} cols={plan.cols} depth={plan.depth}")
      elapsed = time.perf_counter() - start
      self.submit_count += 1
      self.task_count += rows
      self.submit_seconds += elapsed
      return elapsed if wait else None

  def allocate(self, size: int) -> AneBuffer:
    self.check_healthy()
    size = max(4096, round_up(size, 4096))
    mem = mmap.mmap(-1, size)
    addr = mv_address(mem)
    self.allocation_count += 1
    self.mapped_bytes += size
    buf = AneBuffer(addr, size, mem)
    self.allocations[addr] = buf
    return buf

  def free(self, buf: AneBuffer):
    if (owned := self.allocations.pop(buf.addr, None)) is None: return
    owned.meta.close()
    self.mapped_bytes -= owned.size

  def synchronize(self, timeout: int | None = None): self.check_healthy()  # Every plan submission is blocking.

  def reopen(self) -> 'AneDevice':
    """Re-acquire the reference runtime after ``finalize``; the cached instance is reused."""
    if not self.released: return self
    with _hardware_lifetime_lock:
      self.hw = _hardware()
      self.hw.users += 1
    self.lock, self.released = self.hw.lock, False
    self.plans, self.next_plan = {}, 0
    self.allocations = {}
    self.mapped_bytes = self.allocation_count = 0
    self.submit_count, self.task_count, self.submit_seconds = 0, 0, 0.0
    self.scratch = None
    return self

  def finalize(self):
    if self.released: return
    with self.lock:
      for plan in self.plans.values(): self.hw.ane.free(plan.handle)
      self.plans.clear()
      for buf in list(self.allocations.values()): self.free(buf)
      with _hardware_lifetime_lock:
        self.hw.users -= 1
        self.released = True
        if self.hw.users == 0:
          self.hw.ane.close()
          _hardware.cache_clear()
    # A reopened device would otherwise replay AnePrograms bound to this one.
    import tinygrad.engine.realize as realize
    for key in [k for k in realize.runtime_cache if k[1].split(":")[0] == "ANE"]:
      realize.runtime_cache.pop(key, None)
