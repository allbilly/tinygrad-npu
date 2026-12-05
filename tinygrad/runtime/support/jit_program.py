"""Load a C source compiled at run time as an ordinary tinygrad CPU program.

`CPUProgram` already does this for graph kernels: `ClangCompiler` produces a relocatable object,
`jit_loader` lays it out at the address of a CPU Buffer, and the pages are mapped R-X. This module
exposes the same path to programs that are called from Python rather than from a realized graph
(the Rockchip pool, the NPU expert submits, the cache-maintenance probe). Before this, each of
those built a shared library with `clang -shared` and loaded it with `dlopen`: a second toolchain,
a writable-and-executable image to relocate, and an artifact on disk that had to outlive the
process.
"""
from __future__ import annotations
import ctypes
from tinygrad.helpers import unwrap
from tinygrad.device import Device, BufferSpec
from tinygrad.renderer import Compiler
from tinygrad.runtime.support.compiler_cpu import ClangCompiler
from tinygrad.runtime.support.c import DLL
from tinygrad.runtime.support.elf import elf_loader, jit_loader
from tinygrad.runtime.autogen import libc

# Slack for the call trampolines jit_loader appends when a libc target is out of CALL26 range.
IMAGE_SLACK = 4096

def symbol_offsets(obj: bytes) -> dict[str, int]:
  """Image offsets of the defined symbols in a relocatable object, using the loader's own layout.

  `elf_loader` assigns every PROGBITS section an image address, and calling it again from
  `jit_loader` reproduces the same layout (it is a pure function of the object bytes), so an
  offset found here is where that symbol lands in the loaded image.
  """
  _, sections, _ = elf_loader(obj, link_libs=list(DLL._loaded_.values()), link_syms={})
  symtab = next(s for s in sections if s.header.sh_type == libc.SHT_SYMTAB)
  strtab = sections[symtab.header.sh_link].content
  out: dict[str, int] = {}
  for i in range(symtab.header.sh_size // symtab.header.sh_entsize):
    sym = libc.Elf64_Sym.from_buffer_copy(symtab.content, i * symtab.header.sh_entsize)
    if sym.st_shndx <= 0 or sym.st_shndx >= len(sections): continue
    name = strtab[sym.st_name:strtab.find(b"\0", sym.st_name)].decode()
    if name: out[name] = sections[sym.st_shndx].header.sh_addr + sym.st_value
  return out


class JITProgram:
  """A compiled C program with its symbols resolved, kept alive by one CPU Buffer.

  The object is compiled through `Compiler.compile_cached` rather than an instance method so the
  `ClangCompiler.compile_cached` wrapper that `thread_split.install()` puts in place cannot
  rewrite these sources; they are compiled exactly as written, and the disk-cache key reflects it.

  `link_syms` resolves symbols the object leaves undefined beyond the loaded libraries. Graph kernels
  use `TinyELF.data_links` instead, which `CPUProgram` resolves against its device's `sym` table.
  """

  def __init__(self, src: str, link_syms: dict[str, int] | None = None):
    self.dev = Device["CPU"]
    self.obj = Compiler.compile_cached(ClangCompiler(self.dev.arch.split(",")), src)
    self.syms = symbol_offsets(self.obj)
    size = len(self.obj) + IMAGE_SLACK
    self.img = self.dev.allocator.alloc(size, BufferSpec(nolru=True))
    loaded = jit_loader(self.obj, base=self.img.buf, link_libs=list(DLL._loaded_.values()),
                        link_syms={} if link_syms is None else link_syms)
    assert len(loaded) <= size, f"image grew by {len(loaded) - size} bytes past the slack"
    unwrap(self.img.host)[:len(loaded)] = loaded

    from tinygrad.runtime.ops_cpu import CPUProgram
    # The same instruction-cache maintenance CPUProgram does for every kernel.
    try: CPUProgram.rt_lib["__clear_cache"](ctypes.c_void_p(self.img.buf), ctypes.c_void_p(self.img.buf + len(loaded)))
    except (KeyError, OSError): libc.msync(ctypes.c_void_p(self.img.buf), len(loaded), libc.MS_SYNC | libc.MS_INVALIDATE)
    if libc.mprotect(ctypes.c_void_p(self.img.buf), len(loaded), libc.PROT_READ | libc.PROT_EXEC) != 0:
      raise RuntimeError(f"mprotect failed: errno {ctypes.get_errno()}")
    self.size = len(loaded)

  @property
  def base(self) -> int: return self.img.buf

  def addr(self, name: str) -> int:
    return self.base + self.syms[name]

  def fn(self, name: str, restype, *argtypes):
    """A ctypes callable for a defined symbol. Holds this program, so the image outlives the call."""
    fn = ctypes.CFUNCTYPE(restype, *argtypes)(self.addr(name))
    setattr(fn, '_program', self)   # a ctypes pointer does not reference the Buffer that backs it
    return fn
