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
from dataclasses import dataclass, replace

import numpy as np

from tinygrad import Context, Tensor, dtypes
from tinygrad.helpers import round_up
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp
from tinygrad.runtime.autogen import rockchip as rk
from tinygrad.runtime.ops_rockchip import _encode_task_chain, _int8_matmul_body, Device, int8_task_plan_multi
import npu_linear as NL

# QUARANTINED. The params layout was inconsistent (status and the planes dma both read params[9], the
# weight address read params[7], and the array had 14 entries while the C read params[15]). Those runs
# produced `Unable to handle kernel NULL pointer dereference at ... 0x500` in the driver (four oopses,
# board recovered). The indices are fixed below, but the path must not run again until the two shared
# chains replace the 33 and a fresh boot has cleared the driver state.
ALLOW_UNSAFE_NPU_PREFILL = False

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
/* args: out, x, rowmap, slots, counts, templates, wsc, params
   params: 0 payload.addr, 1 payload.obj, 2 planes.addr, 3 planes.obj, 4 cmd.addr, 5 cmd.obj, 6 fd,
           7 status, 8 payload.dma, 9 planes.dma, 10 task.obj, 11 n, 12 k, 13 expert_bytes,
           14 pairs, 15 codes.dma */
void npu_experts_prefill(void *args) {{
  float *out = *(float**)args;
  const float *x = *((const float**)args + 1);
  const int *rowmap = *((const int**)args + 2);
  const int *slots = *((const int**)args + 3);
  const int *counts = *((const int**)args + 4);
  const U64 *tmpl = *((const U64**)args + 5);
  const float *wsc = *((const float**)args + 6);
  const U64 *params = *((const U64**)args + 7);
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
  if (err) {{ *(int*)(params[7]) = 10; return; }}
  /* 2. per slot: the template for this expert's count, then the three addresses. Empty experts point
     at the scratch row so their task is a legal 1-row job that nobody reads. */
  for (int slot = 0; slot < {tasks}; slot++) {{
    const int e = slot % {EXPERTS};
    const int c = counts[e];
    const int m = c > 0 ? c : 1;
    const long row = c > 0 ? start_of[e] : {pairs};
    U64 *w = cmdw + (long)slot * {STRIDE_WORDS};
    __builtin_memcpy(w, tmpl + (long)(m - 1) * {BODY}, {BODY} * 8);
    patch(w, {LHS_WORD}, params[8] + {header} + (U64)row * {k});
    patch(w, {RHS_WORD}, params[15] + (U64)e * {expert_bytes});
    patch(w, {DST_WORD}, params[9] + (U64)row * {n} * 4);
  }}
  err = sync_mem((int)fd, 1, params[5], {cmd_size}ULL);
  /* the plane buffer is invalidated by the previous FROM_DEVICE; without cleaning it again the next
     submit to a chain faults and the driver soft-resets (measured: alternating two chains, the first
     submit after a switch failed with status=30 and the retry wrote the full plane) */
  err |= sync_mem((int)fd, 1, params[3], {planes_bytes}ULL);
  if (err) {{ *(int*)(params[7]) = 20; return; }}
  if (!err) {{
    struct Submit submit = {{5,6000,0,{tasks},0,0,params[12],0,0,0,{core_mask},-1,{{{subs}}}}};
    err = ioctl((int)fd, {NL._SUBMIT_REQUEST}UL, &submit);
    if (err) {{ *(int*)(params[7]) = 30; return; }}
  }}
  err = sync_mem((int)fd, 2, params[3], {planes_bytes}ULL);
  if (err) {{ *(int*)(params[7]) = 40; return; }}
  *(int*)(params[7]) = 0;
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


def route(sel: Tensor) -> tuple[Tensor, Tensor]:
  """Counting sort of the T*6 pairs into expert-major slots + counts (the CPU `q8_route` kernel)."""
  from q8_experts import _route_program, EXPERTS
  pairs = sel.shape[0]
  slots = Tensor.empty(pairs, dtype=dtypes.int32, device=sel.device)
  counts = Tensor.empty(EXPERTS, dtype=dtypes.int32, device=sel.device)
  return tuple(Tensor.custom_kernel(slots, counts, sel.contiguous(),
                                    fxn=lambda s, c, x: _route_program(pairs))[:2])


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
    self.params = (ctypes.c_uint64 * 16)(
      self.payload.addr, self.payload.meta.obj_addr,
      self.planes.addr, self.planes.meta.obj_addr,
      self.cmd.addr, self.cmd.meta.obj_addr,
      dev.fd.fd, ctypes.addressof(self.status),
      self.payload.dma, self.planes.dma, self.task.meta.obj_addr,
      n, self.padded, self.expert_bytes, self.pairs, self.codes.uop.buffer._buf.dma)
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

  def program(self) -> UOp:
    """The same call as a PROGRAM UOp, so it executes at realize time inside a captured forward.

    `moe_npu.program()` is the reference construction: placeholders for every input, a sink, the source
    and the compiled binary. Touching a buffer inside `_feed_forward` during capture raises `usage of
    device CPU disallowed`, which is why the eager `call` cannot be used there.
    """
    if getattr(self, "_program", None) is None:
      n, k, pairs, tokens = self.n, self.padded, self.pairs, self.tokens
      out = UOp.placeholder((pairs * n,), dtypes.float, 0)
      inp = UOp.placeholder((tokens * k,), dtypes.float, 1)
      rm = UOp.placeholder((pairs,), dtypes.int32, 2)
      sl = UOp.placeholder((pairs,), dtypes.int32, 3)
      co = UOp.placeholder((EXPERTS,), dtypes.int32, 4)
      tm = UOp.placeholder((tokens * BODY,), dtypes.uint64, 5)
      ws = UOp.placeholder((EXPERTS * n,), dtypes.float, 6)
      pp = UOp.placeholder((16,), dtypes.uint64, 7)
      sink = UOp.sink(out, inp, rm, sl, co, tm, ws, pp,
                      arg=KernelInfo(f"npu_experts_prefill_{n}_{k}_{pairs}"))
      renderer = NL._cpu_renderer()
      info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3, 4, 5, 6, 7))
      with Context(ALLOW_DEVICE_USAGE=1):
        binary = renderer.compiler.compile_cached(self.src)
      self._program = UOp(Ops.PROGRAM, arg=info, src=(
        sink, UOp(Ops.LINEAR, src=(out, inp, rm, sl, co, tm, ws, pp)),
        UOp(Ops.SOURCE, arg=self.src), UOp(Ops.BINARY, arg=binary)))
      self._params_uop = Tensor(np.frombuffer(bytes(self.params), dtype=np.uint64).copy()).realize().uop
    return self._program

  def call_graph(self, x: Tensor, rowmap: Tensor, slots: Tensor, counts: Tensor) -> Tensor:
    """Run inside the graph: the result is a Tensor the capture re-executes."""
    prog = self.program()
    assert slots.shape[0] == self.pairs, f"plan built for {self.pairs} pairs, got {slots.shape[0]}"
    out = Tensor(UOp.alloc((self.pairs * self.n,), dtypes.float, device=x.device, bind_on_realize=True))
    call = prog.call(out.uop, x.uop, rowmap.uop, slots.uop, counts.uop, self.tmpl.uop,
                     self.wsc.uop, self._params_uop)
    return Tensor(out.uop.after(call)).reshape(self.pairs, self.n)

  def prime(self, x: Tensor, rowmap: Tensor, slots: Tensor, counts: Tensor, out: Tensor) -> None:
    """Settle a fresh chain: its first submit faults (status=30, one driver soft reset) and the second
    works. Measured with two chains alternating: after one priming pass every later submit is clean,
    including across chains. Costs one soft reset per chain per process."""
    for attempt in range(6):
      try:
        self.call(x, rowmap, slots, counts, out)
        self.prime_attempts = attempt + 1
        return
      except RuntimeError:
        continue
    raise RuntimeError("npu_experts_prefill chain did not settle after 6 priming submits")

  def call(self, x: Tensor, rowmap: Tensor, slots: Tensor, counts: Tensor, out: Tensor):
    """x (R,k) float, rowmap/slots (P,) int32, counts (64,) int32, out (P*n,) float. Device buffers."""
    if self._lib is None: self.compile()
    args = (ctypes.c_void_p * 8)(self._cpu_addr(out), self._cpu_addr(x),
                                 self._cpu_addr(rowmap), self._cpu_addr(slots), self._cpu_addr(counts),
                                 self._cpu_addr(self.tmpl), self.wsc_addr(), ctypes.addressof(self.params))
    self._lib.npu_experts_prefill(ctypes.c_void_p(ctypes.addressof(args)))
    if self.status.value:
      raise RuntimeError(f"npu_experts_prefill failed status={self.status.value}")
    return out


def install_npu_prefill(model, dev: Device, tokens: int, layers: int | None = None) -> int:
  if not ALLOW_UNSAFE_NPU_PREFILL:
    raise RuntimeError("npu prefill is quarantined after driver oopses; see ALLOW_UNSAFE_NPU_PREFILL")
  """One plan per (block, projection) for the prefill shape; gate/up share nothing but the shape."""
  from tinygrad.llm.kernels.amd import ExpertWeights
  count = 0
  for blk in model.blk:
    if not hasattr(blk, "ffn_gate_exps"): continue
    if layers is not None and count >= layers: break
    row = []
    for name in ("ffn_gate_exps", "ffn_up_exps", "ffn_down_exps"):
      w = getattr(blk, name).weight.numpy().astype(np.float32)
      ne, n, k = w.shape
      flat = w.reshape(ne * n, k)
      codes, scales = NL.pack_weight_int8(Tensor(flat), "ROCKCHIP")
      codes, scales = codes.realize(), scales.realize()
      dev.sync(codes.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)
      plan = NpuPrefillPlan(n, k, (codes, scales), dev, tokens)
      # settle the fresh chain: its first submit faults once (status=30, one driver soft reset) and the
      # second works; every later submit is clean, including alternating chains. See prime().
      kk = plan.padded
      if kk == k:
        x = Tensor(np.zeros(tokens * k, np.float32)).realize()
        rm = Tensor(np.zeros(plan.pairs, np.int32)).realize()
        sl = Tensor(np.arange(plan.pairs, dtype=np.int32)).realize()
        co_np = np.zeros(64, np.int32); co_np[0] = min(plan.pairs, tokens); co = Tensor(co_np).realize()
        out = Tensor.empty(plan.pairs * n, dtype=dtypes.float).realize()
        plan.prime(x, rm, sl, co, out)
      plan.program()      # build now: realizing the params tensor is forbidden inside a capture
      row.append(plan)
    blk._npu_prefill = tuple(row)
    count += 1
  return count
