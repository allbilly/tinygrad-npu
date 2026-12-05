"""Probed ARM cache maintenance for bounded, explicitly owned Rockchip mappings."""
import ctypes, functools, platform, subprocess, sys
from pathlib import Path
from tinygrad.runtime.support.jit_program import JITProgram


@functools.cache
def _program() -> JITProgram:
  return JITProgram(Path(__file__).with_suffix('.c').read_text())


@functools.cache
def cache_cleaner():
  if platform.machine().lower() not in ('aarch64','arm64'): raise OSError('ARM cache maintenance is unavailable')
  # Probe in a child because disabled EL0 cache maintenance can raise SIGILL.
  result = subprocess.run([sys.executable,'-m','tinygrad.llm.kernels.rockchip_cache'],capture_output=True,text=True,timeout=15,check=False)
  if result.returncode or result.stdout.strip()!='64': raise OSError('EL0 cache cleaning probe failed')
  return _program().fn('clean_to',None,ctypes.c_void_p,ctypes.c_size_t)


@functools.cache
def cache_invalidator():
  if platform.machine().lower() not in ('aarch64','arm64'): raise OSError('ARM cache maintenance is unavailable')
  result = subprocess.run([sys.executable,'-m','tinygrad.llm.kernels.rockchip_cache','--from'],
                          capture_output=True,text=True,timeout=15,check=False)
  if result.returncode or result.stdout.strip()!='64': raise OSError('EL0 cache invalidation probe failed')
  return _program().fn('clean_from',ctypes.c_int,ctypes.c_void_p,ctypes.c_size_t)


if __name__=='__main__':
  clean_to = _program().fn('clean_to',None,ctypes.c_void_p,ctypes.c_size_t)
  memory = (ctypes.c_ubyte*4096)()
  clean_to(memory,ctypes.sizeof(memory))
  if sys.argv[1:]:
    if sys.argv[1:]!=['--from']: raise ValueError('Unknown cache probe')
    clean_from = _program().fn('clean_from',ctypes.c_int,ctypes.c_void_p,ctypes.c_size_t)
    memory = (ctypes.c_ubyte*(4096+63))()
    address = (ctypes.addressof(memory)+63)&~63
    clean_to(ctypes.c_void_p(address),4096)
    if clean_from(ctypes.c_void_p(address),4096): raise OSError('Cache invalidation range rejected')
  print(_program().fn('line_size',ctypes.c_uint)())
