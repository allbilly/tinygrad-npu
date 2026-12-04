#!/usr/bin/env python3
"""REFERENCE ONLY -- the prefill expert batch that is not yet working. Never imported by the model.

The patch and the gather are proven (`check_batch_patch.py`: 0/3264 words differ from the Python
patch, and the C-patched chain runs correctly when the *Python* call submits it). The C submit of the
same chain -- same fd, same request, same 104-byte struct, verified byte-identical to the ctypes one --
returns ETIMEDOUT where the Python submit completes in 5 ms, so the chain runs but the job never
starts when the ioctl comes from this shared object. That is the open defect; do not wire this in.

Kept here, not in `extra/rockchip/moe_npu.py`, so no model path can import it by accident.

  DEV=CPU python docs/rknpu/results/dsocr-npu/check_layer_batch.py
"""
from __future__ import annotations

import ctypes
from dataclasses import replace

import numpy as np

from tinygrad import Context, Tensor, UOp, dtypes
from tinygrad.runtime.autogen import rockchip as rk
from tinygrad.runtime.ops_rockchip import _encode_task_chain, _matmul_body, _matmul_parts
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo
from kernels.npu import npu_linear as NL

# --- the prefill batch: one submit for all 64 experts, with per-expert m patched at runtime ---------
#
# `ExpertPlan` above is six experts at m=1, one body per expert, weight address patched. Prefill needs
# the other shape: every token goes to six of 64 experts, so each expert gets its own row count, and a
# chain emitted per expert cannot exist at capture time. `check_batch_patch.py` proves the resolution:
# emit all 192 bodies once at m=1 and patch, per body, the 14 registers `m` lives in plus the three
# addresses (lhs 25, weight 34, dst 61). The chain's shape is then fixed and only 17 words per body
# depend on the routing.
#
# The activation layout is the body's own: m rows as (k/8, m, 8) halves, each expert's block tight at a
# prefix sum, which is why the gather happens here rather than in the graph (only the program knows the
# counts).

_BATCH_M_WORDS = (0, 8, 10, 11, 15, 16, 28, 29, 30, 54, 62, 63, 74, 94)

_BATCH_HEAD = """
typedef unsigned char U8; typedef unsigned int U32; typedef unsigned long long U64;
typedef __fp16 F16;
extern long syscall(long,...);
extern int *__errno_location(void);
struct Sync {U32 flags,reserved;U64 object,offset,size;} __attribute__((packed));
struct Submit {U32 flags,timeout,start,number,counter;int priority;U64 object,regcfg,base,user;
               U32 mask;int fence;U32 subcores[10];} __attribute__((packed));
/* ioctl(2) by number: a direct syscall so the call cannot bind to anything but the kernel entry --
   the same call `fcntl.ioctl` makes, without libc's symbol resolution in a jit-loaded .so. */
static __attribute__((always_inline)) inline int raw_ioctl(int fd, unsigned long req, void *arg) {
  return (int)syscall(29, fd, req, arg);
}
static __attribute__((always_inline)) inline int sync_mem(int fd,U32 flags,U64 object,U64 size) {
  struct Sync s={flags,0,object,0,size};
  return raw_ioctl(fd,""" + str(NL._SYNC_REQUEST) + """UL,&s);
}
"""


def _batch_source(n: int, k: int, offsets: list[int], parts: list[tuple[int, int]], tasks: int,
                  core_mask: int, subcores: tuple[tuple[int, int], ...], lhs_bytes: int,
                  out_bytes: int, cmd_bytes: int) -> str:
  offs = ",".join(str(o) for o in offsets)
  part_off = ",".join(str(o) for o, _ in parts)
  part_w = ",".join(str(w) for _, w in parts)
  subs = ",".join(str(v) for pair in subcores for v in pair)
  return _BATCH_HEAD + f"""
static const int OFFS[{tasks}] = {{{offs}}};
static const int POFF[3] = {{{part_off}}};
static const int PW[3] = {{{part_w}}};
/* args: out(float*, rows*n, token-major), x(float*, rows*k), pairs(float*, rows), params(U64*, 13) */
int experts_batch(void *args) {{
  float *out = *(float**)args;
  const float *xp = *((const float**)args + 1);
  const float *pairs = *((const float**)args + 2);
  /* CPU and device addresses are different mappings: the CPU gathers through .addr, the NPU reads
     .dma. Using one for the other segfaults on the first write. */
  const U64 *P = *((const U64**)args + 3);
  const U64 lhs_cpu = P[0], lhs_dev = P[1], lhs_obj = P[2];
  const U64 outd_cpu = P[3], outd_dev = P[4], outd_obj = P[5];
  const U64 wb = P[6], cmdb = P[7], cmd_obj = P[8], task_obj = P[9];
  const int fd = (int)P[10];
  volatile int *status = (int*)P[11];
  const int rows = (int)P[12];
  const int K = {k}, N = {n};
  F16 *lh = (F16*)lhs_cpu;

  int cnt[64];
  for (int e = 0; e < 64; e++) cnt[e] = 0;
  for (int p = 0; p < rows; p++) cnt[(int)pairs[p]]++;
  int mrow[64], loff[64], ooff[64];
  int acc = 0, oacc = 0;
  for (int e = 0; e < 64; e++) {{
    int m = cnt[e] ? cnt[e] : 1;          /* an idle expert still needs a legal body */
    mrow[e] = m; loff[e] = acc; ooff[e] = oacc;
    acc += m * K; oacc += m * N;
  }}

  /* gather the pairs into each expert's tight block, in the body's (K/8, m, 8) layout */
  for (int e = 0; e < 64; e++) {{
    F16 *dst = lh + loff[e];
    int r = 0;
    for (int p = 0; p < rows; p++) if ((int)pairs[p] == e) {{
      const float *src = xp + (long)p * K;
      for (int i = 0; i < K / 8; i++) {{
        F16 *d = dst + (long)i * mrow[e] * 8 + (long)r * 8;
        for (int j = 0; j < 8; j++) d[j] = (F16)src[i * 8 + j];
      }}
      r++;
    }}
    for (; r < mrow[e]; r++) {{
      F16 *d = dst + (long)r * 8;
      for (int i = 0; i < K / 8; i++) for (int j = 0; j < 8; j++) d[(long)i * mrow[e] * 8 + j] = (F16)0;
    }}
  }}

  /* patch each body: the 14 m words, then lhs / weight / dst */
  for (int t = 0; t < {tasks}; t++) {{
    const int e = t / 3, part = t - e * 3, m = mrow[e];
    const int off = POFF[part];
    U64 *W = (U64*)(cmdb + (long)OFFS[t] * 8);
    const int banks = (m * K * 2 + 32767) / 32768;
    const U32 b = (U32)(((12 - banks) << 4) | banks);
    #define SETW(i,v) W[i] = (W[i] & 0xffff00000000ffffULL) | (((U64)((U32)(v))) << 16)
    SETW(0, b); SETW(15, b);
    SETW(8, (m << 16) | 1); SETW(10, m); SETW(11, m);
    SETW(16, m * K / 32); SETW(28, m * 4); SETW(29, (-3 * m) & 0x0fffffff);
    SETW(30, (m << 16) | 1); SETW(54, m - 1); SETW(62, m << 4); SETW(63, m - 1);
    SETW(74, m - 1); SETW(94, m * 4 * 16);
    SETW(25, lhs_dev + (U64)loff[e] * 2);
    SETW(34, wb + (U64)e * N * K * 2 + (U64)off * K * 2);
    SETW(61, outd_dev + (U64)ooff[e] * 4 + (U64)off * (U64)m * 4);
    #undef SETW
  }}

  {{
    struct Submit dbg = {{5, 6000, 0, {tasks}, 0, 0, task_obj, 0, 0, 0, {core_mask}, -1, {{{subs}}}}};
    if (P[13] == 2) {{ __builtin_memcpy((void*)outd_cpu, &dbg, sizeof(dbg)); *status = 0; return 0; }}
  }}
  int rc = 0;
  rc = sync_mem(fd, 1, lhs_obj, {lhs_bytes}ULL);   if (rc) {{ *status = 1; return rc; }}
  rc = sync_mem(fd, 1, cmd_obj, {cmd_bytes}ULL);   if (rc) {{ *status = 2; return rc; }}
  if (P[13]) {{ *status = 0; return 0; }}   /* gate mode: patched and synced, the caller submits */
  {{
    struct Submit s = {{5, 6000, 0, {tasks}, 0, 0, task_obj, 0, 0, 0, {core_mask}, -1, {{{subs}}}}};
    rc = raw_ioctl((int)fd, {NL._SUBMIT_REQUEST}UL, &s);
    if (rc) {{ *status = 300 + *__errno_location(); return rc; }}
  }}
  rc = sync_mem(fd, 2, outd_obj, {out_bytes}ULL);  if (rc) {{ *status = 4; return rc; }}
  *status = 0;

  /* scatter token-major: pair p is that expert's r-th row */
  for (int e = 0; e < 64; e++) {{
    int r = 0;
    for (int p = 0; p < rows; p++) if ((int)pairs[p] == e) {{
      const float *src = (const float*)outd_cpu + (long)(ooff[e] + r) * N;
      float *dst = out + (long)p * N;
      for (int j = 0; j < N; j++) dst[j] = src[j];
      r++;
    }}
  }}
  return 0;
}}
"""


class ExpertBatch:
  """One 64-expert fp16 matmul as one submit, m per expert patched from the routing at runtime."""

  def __init__(self, n: int, k: int, packed: "np.ndarray", dev, max_rows: int):
    from tinygrad.runtime.ops_rockchip import _matmul_body, _matmul_parts
    if packed.shape != (64, n // 16, k // 32, 16, 32):
      raise ValueError(f"packed shape {packed.shape} != {(64, n // 16, k // 32, 16, 32)}")
    self.n, self.k, self.dev, self.max_rows = n, k, dev, max_rows
    self.parts = _matmul_parts(1, n, k, 3, int8=False)
    # one body per (expert, column part), expert-major -- the ordering check_batch_patch.py proved
    bodies = tuple(_matmul_body(1, w, k, 0, 0, 0) for _e in range(64) for _, w in self.parts)
    self.cmd, self.task, self.tasks, self.core_mask, self.subcores = \
        _encode_task_chain(dev, bodies, 3)
    self.offsets, o = [], 0
    for b in bodies:
      self.offsets.append(o); o += ((len(b) + 4 + 1) // 2) * 2
    raw = np.ascontiguousarray(packed).reshape(-1).view(np.uint8)
    self.weights = dev.allocate(len(raw))
    dev.allocator._copyin(self.weights, memoryview(bytearray(raw.tobytes())))
    dev.sync(self.weights, rk.RKNPU_MEM_SYNC_TO_DEVICE)
    self.lhs = dev.allocate(max_rows * k * 2)
    self.outd = dev.allocate(max_rows * n * 4)
    self.status = ctypes.c_int(0)
    self.params = (ctypes.c_uint64 * 14)(
      self.lhs.addr, self.lhs.dma, self.lhs.meta.obj_addr,
      self.outd.addr, self.outd.dma, self.outd.meta.obj_addr,
      self.weights.dma, self.cmd.addr, self.cmd.meta.obj_addr, self.task.meta.obj_addr,
      dev.fd.fd, ctypes.addressof(self.status), max_rows, 0)
    self._src = _batch_source(n, k, self.offsets, list(self.parts), self.tasks, self.core_mask,
                              self.subcores, self.lhs.size, self.outd.size, self.cmd.size)
    self._program = None
    self._lib = None

  def program(self, name: str | None = None):
    """The batch as a PROGRAM, so it executes inside a captured forward (same form as ExpertPlan)."""
    if self._program is None:
      name = name or f"experts_batch_{self.n}_{self.k}"
      out = UOp.placeholder((self.max_rows * self.n,), dtypes.float, 0)
      xp = UOp.placeholder((self.max_rows * self.k,), dtypes.float, 1)
      pp = UOp.placeholder((self.max_rows,), dtypes.float, 2)
      params = UOp.placeholder((14,), dtypes.uint64, 3)
      sink = UOp.sink(out, xp, pp, params, arg=KernelInfo(name))
      renderer = NL._cpu_renderer()
      info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3))
      with Context(ALLOW_DEVICE_USAGE=1):
        binary = renderer.compiler.compile_cached(self._src)
      self._program = UOp(Ops.PROGRAM, arg=info, src=(
        sink, UOp(Ops.LINEAR, src=(out, xp, pp, params)),
        UOp(Ops.SOURCE, arg=self._src), UOp(Ops.BINARY, arg=binary)))
      self._params_uop = Tensor(np.frombuffer(bytes(self.params), dtype=np.uint64).copy()).realize().uop
    return self._program

  def call_graph(self, xp: Tensor, pairs: Tensor, rows: int) -> Tensor:
    prog = self.program()
    if rows > self.max_rows: raise ValueError(f"rows {rows} > max_rows {self.max_rows}")
    self.params[12] = rows
    ctypes.memmove(self._params_uop.buffer._buf, bytes(self.params), 14 * 8)
    out = Tensor(UOp.alloc((rows * self.n,), dtypes.float, device=xp.device, bind_on_realize=True))
    call = prog.call(out.uop, xp.uop, pairs.uop, self._params_uop)
    return Tensor(out.uop.after(call))

  def compile(self, name: str = "experts_batch"):
    import pathlib, subprocess, tempfile
    d = pathlib.Path(tempfile.mkdtemp(prefix="expert_batch_"))
    c, so = d / f"{name}.c", d / f"{name}.so"
    c.write_text(self._src)
    r = subprocess.run(["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
                        "-o", str(so), str(c)], capture_output=True, text=True)
    if r.returncode: raise RuntimeError(f"compile failed:\n{r.stderr[:2000]}")
    lib = ctypes.CDLL(str(so))
    lib.experts_batch.argtypes = [ctypes.c_void_p]; lib.experts_batch.restype = ctypes.c_int
    self._lib = lib
    return lib

  def call(self, xp: "Tensor", pairs: "Tensor", out: "Tensor", rows: int):
    """Eager call for a gate/check: all three are CPU tensors at their final addresses."""
    if self._lib is None: self.compile()
    self.params[12] = rows
    args = (ctypes.c_void_p * 4)(out.uop.buffer._buf.addr, xp.uop.buffer._buf.addr,
                                 pairs.uop.buffer._buf.addr, ctypes.addressof(self.params))
    err = self._lib.experts_batch(ctypes.c_void_p(ctypes.addressof(args)))
    if err: raise RuntimeError(f"experts_batch submit failed with {err} at stage {self.status.value}")
    if self.status.value: raise RuntimeError(f"experts_batch status {self.status.value}")
