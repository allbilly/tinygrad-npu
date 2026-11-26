#!/usr/bin/env python3
"""DeepSeekOCR prefill: one NPU submit for all 64 experts, `m` per expert chosen at runtime.

The CPU Q8 expert GEMM is 826 ms of a 968 ms prefill (measured: `--ablate-q8` reads 142 ms), so the MACs
have to move. A body bakes its `m`, and `m` is the router's per-expert count, so the body cannot be built
at capture. The reference solves this the same way `docs/rknpu/results/dsocr-npu/check_batch_patch.py`
proved here for the f16 chain: emit a template per `m`, copy the one that matches `counts[e]` into the
expert's command slot at runtime, patch its three addresses, submit once.

Geometry, derived rather than assumed:
  * `_int8_matmul_body` is **108 words for every m** (verified for m in {1,2,8,64,128}), so a template
    overwrite cannot move the chain's link words;
  * the address words are **lhs 25, rhs 34, dst 61**, the same indices the f16 body uses (found by
    diffing bodies that differ only in one address);
  * one body per expert at full width (`stride == n`, which the validator requires) keeps the output
    row-major, so no column-part reassembly is needed;
  * 66 tasks (64 experts + two repeats, which rewrite an identical plane) balance over 3 cores.
"""
from __future__ import annotations

import ctypes
from dataclasses import dataclass

import numpy as np

from tinygrad import Tensor, dtypes
from tinygrad.helpers import round_up
from tinygrad.runtime.autogen import rockchip as rk
from tinygrad.runtime.ops_rockchip import _encode_task_chain, _int8_matmul_body, Device, int8_task_plan_multi
import npu_linear as NL

EXPERTS = 64
SLOTS = 66            # 64 experts + 2 repeats: tasks % 3 == 0
BODY = 108
LHS_WORD, RHS_WORD, DST_WORD = 25, 34, 61
STRIDE_WORDS = round_up(BODY + 4, 2)


def _source(n: int, k: int, pairs: int, expert_bytes: int, header: int, payload_size: int,
            planes_bytes: int, tasks: int, core_mask: int, subcores: tuple[tuple[int, int], ...],
            cmd_size: int) -> str:
  subs = ",".join(str(v) for pair in subcores for v in pair)
  return f"""
typedef unsigned char U8; typedef signed char I8; typedef unsigned int U32; typedef unsigned long long U64;
extern int ioctl(int,unsigned long,...);
struct Sync {{U32 flags,reserved;U64 object,offset,size;}} __attribute__((packed));
struct Submit {{U32 flags,timeout,start,number,counter;int priority;U64 object,regcfg,base,user;
               U32 mask;int fence;U32 subcores[10];}} __attribute__((packed));
static __attribute__((always_inline)) inline int sync_mem(int fd,U32 flags,U64 object,U64 size) {{
  struct Sync sync={{flags,0,object,0,size}};
  return ioctl(fd,{NL._SYNC_REQUEST}UL,&sync);
}}
static inline void patch(U64 *w, int word, U64 value) {{
  w[word] = (w[word] & 0xffff00000000ffffULL) | ((value >> 16) & 0xffff) << 32 | (value & 0xffff) << 16;
}}
/* args: out, x, rowmap, slots, counts, templates, codes, wsc, params */
void npu_experts_prefill(void *args) {{
  float *out = *(float**)args;
  const float *x = *((const float**)args + 1);
  const int *rowmap = *((const int**)args + 2);
  const int *slots = *((const int**)args + 3);
  const int *counts = *((const int**)args + 4);
  const U64 *tmpl = *((const U64**)args + 5);
  const U8 *codes = *((const U8**)args + 6);
  const float *wsc = *((const float**)args + 7);
  const U64 *params = *((const U64**)args + 8);
  const U64 fd = params[6];
  float *xs = (float*)params[0];
  I8 *pc = (I8*)(params[0] + {header});
  const int *planes = (const int*)params[2];
  U64 *cmdw = (U64*)params[4];

  int start_of[{EXPERTS}], start = 0;
  for (int e = 0; e < {EXPERTS}; e++) {{ start_of[e] = start; start += counts[e]; }}

  /* 1. quantise every pair row into expert-major slot order, so expert e owns rows [start, start+c) */
  for (int e = 0; e < {EXPERTS}; e++) {{
    const int c = counts[e], base = start_of[e];
    for (int r = 0; r < c; r++) {{
      const int slot = base + r;
      const float *xr = x + (long)rowmap[slots[slot]] * {k};
      float mx = 0.0f;
      for (int i = 0; i < {k}; i++) {{ float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > mx) mx = a; }}
      float sc = mx > 0.0f ? mx / 127.0f : 1.0f;
      xs[slot] = sc;
      for (int i = 0; i < {k}; i++) {{
        float v = xr[i] / sc;
        pc[(long)slot * {k} + i] = (I8)(v < -127.0f ? -127 : (v > 127.0f ? 127 : (int)(v < 0.0f ? v - 0.5f : v + 0.5f)));
      }}
    }}
  }}

  int err = sync_mem((int)fd, 1, params[1], {payload_size}ULL);
  if (err) {{ *(int*)(params[9]) = 10; return; }}
  /* 2. per slot: the template for this expert's count, then the three addresses. Empty experts point
     at the scratch row so their task is a legal 1-row job that nobody reads. */
  for (int slot = 0; slot < {tasks}; slot++) {{
    const int e = slot % {EXPERTS};
    const int c = counts[e];
    const int m = c > 0 ? c : 1;
    const long row = c > 0 ? start_of[e] : {pairs};
    U64 *w = cmdw + (long)slot * {STRIDE_WORDS};
    __builtin_memcpy(w, tmpl + (long)(m - 1) * {BODY}, {BODY} * 8);
    patch(w, {LHS_WORD}, params[10] + {header} + (U64)row * {k});
    patch(w, {RHS_WORD}, params[7] + (U64)e * {expert_bytes});
    patch(w, {DST_WORD}, params[11] + (U64)row * {n} * 4);
  }}
  err = sync_mem((int)fd, 1, params[5], {cmd_size}ULL);
  if (err) {{ *(int*)(params[9]) = 20; return; }}
  if (!err) {{
    struct Submit submit = {{5,6000,0,{tasks},0,0,params[12],0,0,0,{core_mask},-1,{{{subs}}}}};
    err = ioctl((int)fd, {NL._SUBMIT_REQUEST}UL, &submit);
    if (err) {{ *(int*)(params[9]) = 30; return; }}
  }}
  err = sync_mem((int)fd, 2, params[3], {planes_bytes}ULL);
  if (err) {{ *(int*)(params[9]) = 40; return; }}
  *(int*)(params[9]) = 0;
  if (err) return;

  /* 3. dequantise slot rows into pair order */
  for (int e = 0; e < {EXPERTS}; e++) {{
    const int c = counts[e], base = start_of[e];
    for (int r = 0; r < c; r++) {{
      const int slot = base + r, pair = slots[slot];
      for (int j = 0; j < {n}; j++)
        out[(long)pair * {n} + j] = (float)planes[(long)slot * {n} + j] * xs[slot] * wsc[(long)e * {n} + j];
    }}
  }}
}}
"""


class NpuPrefillPlan:
  """All 64 experts of one projection, one submit, `m` chosen per expert at runtime."""

  def __init__(self, n: int, k: int, packs: tuple[Tensor, Tensor], dev: Device, tokens: int):
    from tinygrad.runtime.ops_rockchip import _int8_padded_depth
    self.n, self.k, self.tokens = n, k, tokens
    self.padded = _int8_padded_depth(k)
    self.expert_bytes = n * self.padded
    self.pairs = tokens * 6
    self.dev = dev
    self.codes, self.wsc = packs
    self.cmd, self.task, self.tasks, self.core_mask, self.subcores = _encode_task_chain(
      dev, tuple(_int8_matmul_body(1, n, self.padded, 0, 0, 0, n) for _ in range(SLOTS)), 3)
    self.header = round_up(self.pairs * 4, 64)
    self.payload = dev.allocate(self.header + (self.pairs + 1) * self.padded)
    self.payload_rows = self.pairs + 1                      # one scratch row for empty experts
    self.planes = dev.allocate((self.pairs + 1) * n * 4)    # same scratch row
    dev.sync(self.payload, rk.RKNPU_MEM_SYNC_TO_DEVICE)
    dev.sync(self.planes, rk.RKNPU_MEM_SYNC_TO_DEVICE)
    tmpl = np.zeros((tokens, BODY), dtype=np.uint64)
    for m in range(1, tokens + 1):
      tmpl[m - 1] = np.array(_int8_matmul_body(m, n, self.padded, 0, 0, 0, n), dtype=np.uint64)
    self.tmpl = Tensor(tmpl.reshape(-1).copy(), dtype=dtypes.uint64, device="CPU").realize()
    self.status = ctypes.c_int(0)
    self.params = (ctypes.c_uint64 * 14)(
      self.payload.addr, self.payload.meta.obj_addr,
      self.planes.addr, self.planes.meta.obj_addr,
      self.cmd.addr, self.cmd.meta.obj_addr,
      dev.fd.fd, self.codes.uop.buffer._buf.dma, self.wsc_addr(), ctypes.addressof(self.status),
      self.payload.dma, self.planes.dma, self.task.meta.obj_addr, 0)
    self.src = _source(n, self.padded, self.pairs, self.expert_bytes, self.header,
                       self.header + (self.pairs + 1) * self.padded,
                       (self.pairs + 1) * n * 4, self.tasks, self.core_mask, self.subcores, self.cmd.size)
    self._lib = None

  @staticmethod
  def _cpu_addr(t) -> int:
    """CPU address of a realized tensor: tinygrad gives a raw int for some views and a buffer otherwise."""
    b = t.uop.buffer._buf
    return b if isinstance(b, int) else b.addr

  def wsc_addr(self) -> int:
    """CPU address of the per-row weight scales (a view, so it can be a raw int)."""
    b = self.wsc.uop.buffer._buf
    return b if isinstance(b, int) else b.addr

  def compile(self):
    import pathlib, subprocess, tempfile
    d = pathlib.Path(tempfile.mkdtemp(prefix="npu_prefill_"))
    c, so = d / "p.c", d / "p.so"
    c.write_text(self.src)
    r = subprocess.run(["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
                        "-o", str(so), str(c)], capture_output=True, text=True)
    if r.returncode: raise RuntimeError(f"compile failed:\n{r.stderr[:1500]}")
    self._lib = ctypes.CDLL(str(so))
    self._lib.npu_experts_prefill.argtypes = [ctypes.c_void_p]
    self._lib.npu_experts_prefill.restype = None
    return self._lib

  def call(self, x: Tensor, rowmap: Tensor, slots: Tensor, counts: Tensor, out: Tensor):
    """x (R,k) float, rowmap/slots (P,) int32, counts (64,) int32, out (P*n,) float. Device buffers."""
    if self._lib is None: self.compile()
    args = (ctypes.c_void_p * 9)(out.uop.buffer._buf.addr, x.uop.buffer._buf.addr,
                                 self._cpu_addr(rowmap), self._cpu_addr(slots), self._cpu_addr(counts),
                                 self._cpu_addr(self.tmpl), self.codes.uop.buffer._buf.dma,
                                 self.wsc_addr(), ctypes.addressof(self.params))
    self._lib.npu_experts_prefill(ctypes.c_void_p(ctypes.addressof(args)))
    if self.status.value:
      raise RuntimeError(f"npu_experts_prefill failed status={self.status.value}")
