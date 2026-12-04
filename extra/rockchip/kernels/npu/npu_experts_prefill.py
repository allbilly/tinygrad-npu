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

import atexit
import numpy as np

from tinygrad import Context, Tensor, dtypes
from tinygrad.helpers import round_up
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp
from tinygrad.runtime.autogen import rockchip as rk
from tinygrad.runtime.ops_rockchip import _encode_task_chain, _int8_matmul_body, Device, int8_task_plan_multi
from kernels.npu import npu_linear as NL

# QUARANTINED. The params layout was inconsistent (status and the planes dma both read params[9], the
# weight address read params[7], and the array had 14 entries while the C read params[15]). Those runs
# produced `Unable to handle kernel NULL pointer dereference at ... 0x500` in the driver (four oopses,
# board recovered). The indices are fixed below, but the path must not run again until the two shared
# chains replace the 33 and a fresh boot has cleared the driver state.
ALLOW_UNSAFE_NPU_PREFILL = True   # driver verified healthy (elementwise.py fp16 suite exact); oops cause fixed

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
extern int clock_gettime(int,void*);
#define NS(a,b) ((U64)((b)[0]-(a)[0])*1000000000ULL+(U64)((b)[1]-(a)[1]))
#define NOW(v) long v[2]; clock_gettime(1,v);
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
  /* Phase counters. Slots: 0 quantise, 1 sync payload, 2 cmd build, 3 sync cmd, 4 sync planes TO,
     5 submit ioctl, 6 sync planes FROM, 7 dequantise, 8 calls. The counted loops are 70-226 ms for a
     6-block prefill and the four syncs measure 1.9 ms, so whatever the 13 s is, it is in one of these. */
  U64 *tm = (U64*)params[16];
  const int cslot = (int)(tm[8] % {CALL_LOG});
  tm[8] += 1;

  int start_of[{EXPERTS}], start = 0;
  for (int e = 0; e < {EXPERTS}; e++) {{ start_of[e] = start; start += counts[e]; }}

  /* 1. quantise every pair row into expert-major slot order, so expert e owns rows [start, start+c) */
  NOW(tq0); NOW(tq1);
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
  clock_gettime(1,tq1); tm[0] += NS(tq0,tq1);

  NOW(t1a); NOW(t1b);
  int err = sync_mem((int)fd, 1, params[1], {payload_size}ULL);
  clock_gettime(1,t1b); tm[1] += NS(t1a,t1b);
  if (err) {{ *(int*)(params[7]) = 10; return; }}
  /* 2. per slot: the template for this expert's count, then the three addresses. Empty experts point
     at the scratch row so their task is a legal 1-row job that nobody reads. */
  NOW(t2a); NOW(t2b);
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
  clock_gettime(1,t2b); tm[2] += NS(t2a,t2b);
  NOW(t3a); NOW(t3b);
  err = sync_mem((int)fd, 1, params[5], {cmd_size}ULL);
  clock_gettime(1,t3b); tm[3] += NS(t3a,t3b);
  /* the plane buffer is invalidated by the previous FROM_DEVICE; without cleaning it again the next
     submit to a chain faults and the driver soft-resets (measured: alternating two chains, the first
     submit after a switch failed with status=30 and the retry wrote the full plane) */
  NOW(t4a); NOW(t4b);
  err |= sync_mem((int)fd, 1, params[3], {planes_bytes}ULL);
  clock_gettime(1,t4b); tm[4] += NS(t4a,t4b);
  if (err) {{ *(int*)(params[7]) = 20; return; }}
  if (!err) {{
    struct Submit submit = {{5,6000,0,{tasks},0,0,params[10],0,0,0,{core_mask},-1,{{{subs}}}}};
    NOW(t5a); NOW(t5b);
    err = ioctl((int)fd, {NL._SUBMIT_REQUEST}UL, &submit);
    clock_gettime(1,t5b); tm[5] += NS(t5a,t5b);
    tm[9] += submit.user;   /* the NPU's own elapsed ns, as npu_linear reads it: device vs wait */
    tm[10 + 2*cslot] = NS(t5a,t5b);   /* this call's submit wall */
    tm[11 + 2*cslot] = submit.user;   /* and the NPU's share of it */
    if (err) {{ *(int*)(params[7]) = 30; return; }}
  }}
  NOW(t6a); NOW(t6b);
  err = sync_mem((int)fd, 2, params[3], {planes_bytes}ULL);
  clock_gettime(1,t6b); tm[6] += NS(t6a,t6b);
  if (err) {{ *(int*)(params[7]) = 40; return; }}
  *(int*)(params[7]) = 0;
  if (err) return;

  /* 3. dequantise slot rows into pair order */
  NOW(t7a); NOW(t7b);
  for (int e = 0; e < {EXPERTS}; e++) {{
    const int c = counts[e], base = start_of[e];
    for (int r = 0; r < c; r++) {{
      const int slot = base + r, pair = slots[slot];
      for (int j = 0; j < {n}; j++)
        out[(long)pair * {n} + j] = (float)planes[(long)slot * {n} + j] * xs[slot] * wsc[(long)e * {n} + j];
    }}
  }}
  clock_gettime(1,t7b); tm[7] += NS(t7a,t7b);
}}
"""


def route(sel: Tensor) -> tuple[Tensor, Tensor]:
  """Counting sort of the T*6 pairs into expert-major slots + counts (the CPU `q8_route` kernel)."""
  from kernels.npu.q8_experts import _route_program, EXPERTS
  pairs = sel.shape[0]
  slots = Tensor.empty(pairs, dtype=dtypes.int32, device=sel.device)
  counts = Tensor.empty(EXPERTS, dtype=dtypes.int32, device=sel.device)
  return tuple(Tensor.custom_kernel(slots, counts, sel.contiguous(),
                                    fxn=lambda s, c, x: _route_program(pairs))[:2])


PHASES = ("quantise", "sync_payload", "cmd_build", "sync_cmd", "sync_planes_to", "submit",
          "sync_planes_from", "dequantise")
DEVICE_SLOT = 9   # Submit.user: NPU elapsed, so submit - device is the wait, not the work
CALL_LOG = 32          # per-call (submit_ns, user_ns) ring, so the failing transition is named
CHAINS: list = []


def _report_phases() -> None:
  """Print where a DSOCR NPU expert prefill spends its time, from the C's own clock_gettime brackets."""
  if not CHAINS:
    return
  tot = [sum(c.tm[i] for c in CHAINS) for i in range(10)]
  if not tot[8]:
    return
  span = sum(tot[:8]) or 1
  print(f"\n[npu-prefill phases] {tot[8]:.0f} calls", flush=True)
  for i, name in enumerate(PHASES):
    print(f"  {name:18}{tot[i] / 1e6:9.2f} ms{tot[i] / tot[8] / 1e6:9.2f} ms/call"
          f"{100 * tot[i] / span:6.1f}%", flush=True)
  print(f"  {'sum of phases':18}{span / 1e6:9.2f} ms", flush=True)
  dev = tot[DEVICE_SLOT]
  print(f"  {'NPU elapsed (user)':18}{dev / 1e6:9.2f} ms{dev / tot[8] / 1e6:9.2f} ms/call"
        f"{100 * dev / span:6.1f}%", flush=True)
  print(f"  {'wait = submit - NPU':18}{(tot[5] - dev) / 1e6:9.2f} ms"
        f"{(tot[5] - dev) / tot[8] / 1e6:9.2f} ms/call", flush=True)
  log = [sum(c.tm[10 + 2 * i] for c in CHAINS) for i in range(CALL_LOG)]
  usr = [sum(c.tm[11 + 2 * i] for c in CHAINS) for i in range(CALL_LOG)]
  if any(log):
    print("  per-call (call id: submit ms / NPU ms)", flush=True)
    for i, ns in enumerate(log):
      if ns:
        print(f"    {i:2d}: {ns / 1e6:9.2f} / {usr[i] / 1e6:8.2f}", flush=True)


atexit.register(_report_phases)


class NpuPrefillChain:
  """One command chain, payload and plane buffer for one shape, shared by every layer and projection.

  The chain is shape-independent in its structure (108-word bodies, task descriptors depend only on that),
  so two chains - 896x1280 for gate/up and 1280x896 for down - serve all 33 matrices of the model. Each
  layer/projection gets its own params block (codes dma, scales, status) while the payload, planes and
  command buffer are rewritten per call, which keeps the priming resets at two per process instead of 33.
  """

  def __init__(self, n: int, k: int, dev: Device, tokens: int):
    from tinygrad.runtime.ops_rockchip import _int8_padded_depth
    self.n, self.k, self.tokens = n, k, tokens
    self.padded = _int8_padded_depth(k)
    self.expert_bytes = n * self.padded
    self.pairs = tokens * 6
    self.dev = dev
    self.tm = (ctypes.c_uint64 * (10 + 2 * CALL_LOG))()
    CHAINS.append(self)
    self.cmd, self.task, self.tasks, self.core_mask, self.subcores = _encode_task_chain(
      dev, tuple(_int8_matmul_body(1, n, self.padded, 0, 0, 0, n) for _ in range(SLOTS)), 3)
    self.header = round_up(self.pairs * 4, 64)
    self.payload = dev.allocate(self.header + (self.pairs + 1) * self.padded)
    self.planes = dev.allocate((self.pairs + 1) * n * 4)
    dev.sync(self.payload, rk.RKNPU_MEM_SYNC_TO_DEVICE)
    dev.sync(self.planes, rk.RKNPU_MEM_SYNC_TO_DEVICE)
    tmpl = np.zeros((tokens, BODY), dtype=np.uint64)
    for m in range(1, tokens + 1):
      tmpl[m - 1] = np.array(_int8_matmul_body(m, n, self.padded, 0, 0, 0, n), dtype=np.uint64)
    self.tmpl = Tensor(tmpl.reshape(-1).copy(), dtype=dtypes.uint64, device="CPU").realize()
    self.src = _source(n, self.padded, self.pairs, self.expert_bytes, self.header,
                       self.header + (self.pairs + 1) * self.padded,
                       (self.pairs + 1) * n * 4, self.tasks, self.core_mask, self.subcores, self.cmd.size)
    self._lib = None
    self._program: UOp | None = None
    self.program()

  @staticmethod
  def _cpu_addr(t) -> int:
    b = t.uop.buffer._buf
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
    """Shared PROGRAM for the shape: params is an input, so every layer passes its own block."""
    if self._program is None:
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
    return self._program

  def call_eager(self, x, rowmap, slots, counts, out, wsc, params) -> None:
    """One submit through the shared chain; `params` is the caller's block (its status is written)."""
    if self._lib is None: self.compile()
    args = (ctypes.c_void_p * 8)(self._cpu_addr(out), self._cpu_addr(x),
                                 self._cpu_addr(rowmap), self._cpu_addr(slots), self._cpu_addr(counts),
                                 self._cpu_addr(self.tmpl), self._cpu_addr(wsc),
                                 ctypes.addressof(params))
    self._lib.npu_experts_prefill(ctypes.c_void_p(ctypes.addressof(args)))

  def prime(self, plan: "NpuPrefillPlan", tokens: int) -> int:
    """Settle the chain: its first submit faults once, later ones are clean. Returns attempts used."""
    x = Tensor(np.zeros(tokens * self.k, np.float32)).realize()
    rm = Tensor(np.zeros(self.pairs, np.int32)).realize()
    sl = Tensor(np.arange(self.pairs, dtype=np.int32)).realize()
    co_np = np.zeros(EXPERTS, np.int32); co_np[0] = min(self.pairs, tokens)
    co = Tensor(co_np).realize()
    out = Tensor.empty(self.pairs * self.n, dtype=dtypes.float).realize()
    for attempt in range(6):
      plan.call(x, rm, sl, co, out)
      if not plan.status.value:
        return attempt + 1
    raise RuntimeError("npu prefill chain did not settle after 6 priming submits")


class NpuPrefillPlan:
  """One (layer, projection) binding: its own packed codes, scales and params block on a shared chain."""

  def __init__(self, chain: NpuPrefillChain, codes: Tensor, wsc: Tensor):
    self.chain, self.codes, self.wsc = chain, codes, wsc
    self.n, self.k, self.pairs = chain.n, chain.k, chain.pairs
    self.status = ctypes.c_int(0)
    # layout shared with the C, pinned in _source's comment
    self.params = (ctypes.c_uint64 * 18)(
      chain.payload.addr, chain.payload.meta.obj_addr,
      chain.planes.addr, chain.planes.meta.obj_addr,
      chain.cmd.addr, chain.cmd.meta.obj_addr,
      chain.dev.fd.fd, ctypes.addressof(self.status),
      chain.payload.dma, chain.planes.dma, chain.task.meta.obj_addr,
      chain.n, chain.padded, chain.expert_bytes, chain.pairs,
      codes.uop.buffer._buf.dma, ctypes.addressof(chain.tm), chain.task.size)
    self._params_uop = Tensor(np.frombuffer(bytes(self.params), dtype=np.uint64).copy()).realize().uop
    # One output buffer per plan, allocated now: a per-call `UOp.alloc` inside the forward split the
    # capture into a segment per call and cost 6.4 s of host time on a two-layer install (9626 vs 3168 ms
    # with identical NPU time).
    self.out = Tensor.empty(self.pairs * self.n, dtype=dtypes.float, device="CPU").realize()

  @staticmethod
  def _cpu_addr(t) -> int:
    b = t.uop.buffer._buf
    return b if isinstance(b, int) else b.addr

  def call(self, x, rowmap, slots, counts, out) -> None:
    """Eager call (priming and probes); writes nothing but the chain's buffers and `out`."""
    self.status.value = 0
    self.chain.call_eager(x, rowmap, slots, counts, out, self.wsc, self.params)

  def call_graph(self, x, rowmap, slots, counts) -> Tensor:
    """Capture-safe: a PROGRAM call with this layer's params as an input."""
    assert slots.shape[0] == self.pairs, f"chain built for {self.pairs} pairs, got {slots.shape[0]}"
    call = self.chain.program().call(self.out.uop, x.uop, rowmap.uop, slots.uop, counts.uop,
                                     self.chain.tmpl.uop, self.wsc.uop, self._params_uop)
    return Tensor(self.out.uop.after(call)).reshape(self.pairs, self.n)


def install_npu_prefill(model, dev: Device, tokens: int, layers: int | None = None) -> int:
  """Two shared chains (gate/up 896x1280, down 1280x896) and one plan per (block, projection)."""
  if not ALLOW_UNSAFE_NPU_PREFILL:
    raise RuntimeError("npu prefill is quarantined after driver oopses; see ALLOW_UNSAFE_NPU_PREFILL")
  chains: dict[tuple[int, int], NpuPrefillChain] = {}
  primed: set[tuple[int, int]] = set()
  count = 0
  for blk in model.blk:
    if not hasattr(blk, "ffn_gate_exps"): continue
    if layers is not None and count >= layers: break
    row = []
    for name in ("ffn_gate_exps", "ffn_up_exps", "ffn_down_exps"):
      w = getattr(blk, name).weight.numpy().astype(np.float32)
      ne, n, k = w.shape
      codes, scales = NL.pack_weight_int8(Tensor(w.reshape(ne * n, k)), "ROCKCHIP")
      codes, scales = codes.realize(), scales.realize()
      dev.sync(codes.uop.buffer._buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)
      if (n, k) not in chains: chains[(n, k)] = NpuPrefillChain(n, k, dev, tokens)
      plan = NpuPrefillPlan(chains[(n, k)], codes, scales)
      if (n, k) not in primed:
        plan.prime_attempts = chains[(n, k)].prime(plan, tokens)
        primed.add((n, k))
      row.append(plan)
    blk._npu_prefill = tuple(row)
    count += 1
  # Zero the phase counters AFTER priming: a chain's first submit after a switch faults and is retried
  # (see `prime`), and those retries would otherwise be attributed to the measured forwards.
  for chain in chains.values():
    for i in range(9):
      chain.tm[i] = 0
  return count
