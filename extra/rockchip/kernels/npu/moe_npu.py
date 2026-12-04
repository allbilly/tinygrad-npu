#!/usr/bin/env python3
"""DeepSeekOCR's expert GEMM as one NPU submit for the six selected experts.

The model's expert path is a CPU kernel (r_896_6_40_32 at decode) that reads a 64-int routing
permutation, resolves six expert indices from it and does six Q8_0 GEMVs scalar. Measured CPU cost is
21.6 ms/token, and the CPU bound (31.4 tok/s at the cold-set rate, 36.2 at the pure stream ceiling) is
below the reference's 37.24, so the experts have to move.

This module emits one C function per (n, k, expert-count) that does, in one call:

  1. the six indices: positions in the permutation of the values 58..63 (gated against the CPU kernel's
     own planes on a real call - best-matching expert among all 64 equalled the rule for all six slots);
  2. one int8 quantisation of the activation, into the payload's `[fp32 scale][codes]` layout;
  3. the per-expert weight address patched into word 34 of each of the 18 command-buffer bodies. That
     word is a register write: `opcode<<48 | ((addr>>16)&0xffff)<<32 | (addr&0xffff)<<16 | 0x1110`,
     so the address is rebuilt from both halves, incremented and written back;
  4. one submit of the whole 18-task chain;
  5. six planes dequantised with the activation scale and the expert's per-row weight scales.

The chain itself (geometry, planes, patch) is verified in docs/rknpu/results/dsocr-npu/: layout by all
six planes matching expert 0 at 8.1e-3, arithmetic by the patched chain at 1.56e-2, and the rule by the
CPU-plane control at <=4.3e-3.
"""
from __future__ import annotations

import ctypes, struct
from dataclasses import replace

import numpy as np

from tinygrad import Context, Tensor, UOp, dtypes
from tinygrad.helpers import getenv
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo
from tinygrad.runtime.autogen import rockchip as rk
from tinygrad.runtime.ops_rockchip import _encode_task_chain, _int8_matmul_body, Device, int8_task_plan_multi
from kernels.npu import npu_linear as NL   # _SUBMIT_REQUEST / _SYNC_REQUEST and _cpu_renderer live there

PAD64 = 64          # payload header: one fp32 scale, rounded up to 64 bytes


def _buf(t) -> object:
  """The allocation behind a realized tensor.

  tinygrad gives a `RockchipBuffer` for some tensors and a raw CPU address (an int) for views such as
  the packed weight scales, so every address this module needs goes through these two accessors.
  """
  return t.uop.buffer._buf


def _addr(t) -> int:
  """CPU-mapped address (what the C program dereferences for the scales)."""
  b = _buf(t)
  return b if isinstance(b, int) else b.addr


def _dma(t) -> int:
  """Device address (what the NPU reads, e.g. the packed weights)."""
  b = _buf(t)
  if isinstance(b, int): raise TypeError("expected a RockchipBuffer for a device address, got an int")
  return b.dma


def _source(n: int, k: int, padded: int, expert_bytes: int, offsets: list[int], orig: list[int], tasks: int, rows: int,
            core_mask: int, subcores: tuple[tuple[int, int], ...], payload_size: int,
            planes_size: int, cmd_size: int) -> str:
  offs = ",".join(str(o) for o in offsets)
  origs = ",".join(str(a) for a in orig)
  subs = ",".join(str(v) for pair in subcores for v in pair)
  domain = 0        # filled below by the caller? domain is a submit field, keep 0 as the plans do
  return f"""
typedef unsigned char U8; typedef unsigned int U32; typedef unsigned long long U64;
extern int ioctl(int,unsigned long,...);
struct Sync {{U32 flags,reserved;U64 object,offset,size;}} __attribute__((packed));
struct Submit {{U32 flags,timeout,start,number,counter;int priority;U64 object,regcfg,base,user;
               U32 mask;int fence;U32 subcores[10];}} __attribute__((packed));
static __attribute__((always_inline)) inline int sync_mem(int fd,U32 flags,U64 object,U64 size) {{
  struct Sync sync={{flags,0,object,0,size}};
  return ioctl(fd,{NL._SYNC_REQUEST}UL,&sync);
}}
/* args: out(float*), x(float*), perm(int*), params(U64*) */
void moe_experts(void *args) {{
  float *out = *(float**)args;
  const float *x = *((const float**)args + 1);
  /* The 64-int routing permutation the CPU kernel also reads (pairwise_topk's scatter buffer). The
     experts are the positions of the values 58..63 in it - verified by matching the CPU kernel's own
     output planes against all 64 experts. */
  const float *perm = *((const float**)args + 2);
  const U64 *params = *((const U64**)args + 3);
  float *sc = (float*)params[0];
  signed char *codes = (signed char*)(params[0] + {PAD64});
  const int *planes = (const int*)params[2];
  const float *wsc = (const float*)params[4];
  U64 *cmdw = (U64*)params[6];
  const U64 fd = params[8];

  int eidx[6];
  for (int t = 0; t < 6; t++) {{
    int pos = 0;
    for (int i = 0; i < 64; i++) if ((int)perm[i] == 58 + t) {{ pos = i; break; }}
    eidx[t] = pos;
  }}

  /* rows == 1: one activation shared by the six experts (gate/up). rows == 6: six activation rows,
     one per expert (the down projection's input is each expert's own gated activation). */
  for (int r = 0; r < {rows}; r++) {{
    const float *xr = x + (long)r * {k};
    signed char *cr = codes + (long)r * {padded};
    float mx = 0.0f;
    for (int i = 0; i < {k}; i++) {{ float a = xr[i]; if (a < 0.0f) a = -a; if (a > mx) mx = a; }}
    float sr = mx > 0.0f ? mx / 127.0f : 1.0f;
    sc[r] = sr;
    for (int i = 0; i < {k}; i++) {{
      float v = xr[i] / sr;
      cr[i] = (signed char)(v < -127.0f ? -127 : (v > 127.0f ? 127 : (int)(v < 0.0f ? v - 0.5f : v + 0.5f)));
    }}
    for (int i = {k}; i < {padded}; i++) cr[i] = 0;
  }}

  /* The patch is absolute, not additive: the body's original (expert-0) address is baked, and each
     call writes base + idx*stride. An additive patch would drift by idx*stride on every call, walking
     the address out of range and blocking each later submit until its timeout. */
  static const int offs[{tasks}] = {{{offs}}};
  static const U32 orig[{tasks}] = {{{origs}}};
  for (int t = 0; t < {tasks}; t++) {{
    U64 *w = &cmdw[offs[t] + 34];
    U64 v = *w;
    U32 addr = orig[t] + (U32)(eidx[t % 6] * {expert_bytes});
    *w = (v & 0xffff00000000ffffULL) | ((U64)((addr >> 16) & 0xffff) << 32) | ((U64)(addr & 0xffff) << 16);
  }}

  int err = 0;
  err |= sync_mem((int)fd, 1, params[1], {payload_size}ULL);     /* payload to device */
  err |= sync_mem((int)fd, 1, params[5], {cmd_size}ULL);         /* command buffer to device */
  if (!err) {{
    struct Submit submit = {{5,6000,0,{tasks},0,0,params[7],0,0,0,{core_mask},-1,{{{subs}}}}};
    err = ioctl((int)fd, {NL._SUBMIT_REQUEST}UL, &submit);
  }}
  if (!err) err = sync_mem((int)fd, 2, params[3], {planes_size}ULL);   /* planes from device */
  if (err) {{ *(int*)(params[9]) = err; return; }}
  *(int*)(params[9]) = 0;

  for (int e = 0; e < 6; e++)
    for (int j = 0; j < {n}; j++)
      out[e * {n} + j] = (float)planes[e * {n} + j] * sc[{rows} == 1 ? 0 : e] * wsc[eidx[e] * {n} + j];
}}
"""


class ExpertPlan:
  """One compiled 6-expert NPU call for one (n, k) matrix of one layer."""

  def __init__(self, n: int, k: int, codes: "Tensor", scales: "Tensor", dev: Device, rows: int = 1):
    from tinygrad.runtime.ops_rockchip import _int8_padded_depth
    self.n, self.k, self.rows = n, k, rows
    self.padded = _int8_padded_depth(k)
    self.expert_bytes = n * self.padded
    self.dev = dev
    self.wsc = scales
    self.payload = NL._payload_buffer(dev, rows, self.padded)
    self.planes = NL._plane_buffer(dev, 1, n, 6, 0)
    base = _dma(codes)
    srcs = tuple((1, n, self.padded, self.payload.dma + PAD64 + (i if rows > 1 else 0) * self.padded,
                  base, self.planes.dma + i * n * 4) for i in range(6))
    self.cmd, self.task, self.tasks, self.core_mask, self.subcores, self.parts = \
        int8_task_plan_multi(dev, srcs)
    bodies = []
    for core in range(3):
      for i in range(6):
        off, wpart = self.parts[i][core]
        bodies.append(_int8_matmul_body(1, wpart, self.padded, self.payload.dma + PAD64,
                                        base + off * self.padded,
                                        self.planes.dma + i * n * 4 + off * 4, wpart))
    offs, orig, o = [], [], 0
    for t, b in enumerate(bodies):
      offs.append(o); o += ((len(b) + 4 + 1) // 2) * 2
      _off, _w = self.parts[t % 6][t // 6]
      orig.append(base + _off * self.padded)
    if o * 8 > self.cmd.size: raise ValueError("offset table exceeds the command buffer")
    src = _source(n, k, self.padded, self.expert_bytes, offs, orig, self.tasks, rows, self.core_mask,
                  self.subcores, self.payload.size, self.planes.size, self.cmd.size)
    self._lib = None
    self._src = src
    self.status = ctypes.c_int(0)
    params = (ctypes.c_uint64 * 10)(
      self.payload.addr, self.payload.meta.obj_addr,
      self.planes.addr, self.planes.meta.obj_addr,
      _addr(self.wsc), self.cmd.meta.obj_addr,
      self.cmd.addr, self.task.meta.obj_addr, dev.fd.fd, ctypes.addressof(self.status))
    self.params = params
    self._program = None
    # The params block must exist before the forward (a capture forbids touching the CPU device) and it
    # must be a bound `new_buffer`, not an allocated Tensor: the executor maps a CPU *Tensor* argument
    # to the Rockchip device and this backend has no map. This is the form the fused plans pass.
    with Context(ALLOW_DEVICE_USAGE=1):
      self._params_uop = UOp.new_buffer("CPU", 10, dtypes.uint64)
      ctypes.memmove(self._params_uop.buffer._buf, bytes(self.params), 10 * 8)

  def program(self, name: str | None = None):
    """The call as a PROGRAM UOp, so it executes at realize time inside a captured forward.

    A Python `call` would run once during capture and freeze; this is the same construction
    `_fused_program` uses: placeholders for out/activation/permutation/params, a sink, the source and
    the compiled binary.
    """
    if self._program is None:
      src = self._src
      name = name or f"moe_experts_{self.n}_{self.k}_{self.rows}"
      out = UOp.placeholder((6 * self.n,), dtypes.float, 0)
      inp = UOp.placeholder((self.rows * self.k,), dtypes.float, 1)
      perm = UOp.placeholder((64,), dtypes.float, 2)
      params = UOp.placeholder((10,), dtypes.uint64, 3)
      sink = UOp.sink(out, inp, perm, params, arg=KernelInfo(name))
      renderer = NL._cpu_renderer()
      info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3))
      # compiling allocates, which a capture forbids; same context the fused plan build uses
      with Context(ALLOW_DEVICE_USAGE=1):
        binary = renderer.compiler.compile_cached(src)
      self._program = UOp(Ops.PROGRAM, arg=info, src=(
        sink, UOp(Ops.LINEAR, src=(out, inp, perm, params)),
        UOp(Ops.SOURCE, arg=src), UOp(Ops.BINARY, arg=binary)))
      # A real host allocation, not UOp.new_buffer: the latter leaves the buffer with size None and the
      # executor then asks the Rockchip allocator to map it ("need map"). The fused plans get away with
      # it because their params ride an existing CPU buffer; a fresh one has to be allocated.
      self._params_uop = Tensor(np.frombuffer(bytes(self.params), dtype=np.uint64).copy()).realize().uop
    return self._program

  def call_graph(self, x: Tensor, perm: Tensor) -> Tensor:
    """Run the plan as part of the graph: the result is a Tensor the capture will re-execute."""
    prog = self.program()
    out = Tensor(UOp.alloc((6 * self.n,), dtypes.float, device=x.device, bind_on_realize=True))
    call = prog.call(out.uop, x.uop, perm.uop, self._params_uop)
    return Tensor(out.uop.after(call))

  def compile(self, name: str = "moe_experts"):
    import pathlib, subprocess, tempfile
    from tinygrad.helpers import DEBUG
    d = pathlib.Path(tempfile.mkdtemp(prefix="moe_npu_"))
    c, so = d / f"{name}.c", d / f"{name}.so"
    c.write_text(self._src)
    r = subprocess.run(["clang", "-O2", "-fPIC", "-shared", "-Werror=incompatible-pointer-types",
                        "-o", str(so), str(c)], capture_output=True, text=True)
    if r.returncode: raise RuntimeError(f"compile failed:\n{r.stderr[:1500]}")
    lib = ctypes.CDLL(str(so))
    lib.moe_experts.argtypes = [ctypes.c_void_p]; lib.moe_experts.restype = ctypes.c_int
    self._lib = lib
    return lib

  def call(self, x: "Tensor", perm: "Tensor", out: "Tensor"):
    """Run one six-expert GEMM. All three are device tensors; the chain is already built."""
    if self._lib is None: self.compile()
    args = (ctypes.c_void_p * 4)(out.uop.buffer._buf.addr, x.uop.buffer._buf.addr,
                                 perm.uop.buffer._buf.addr, ctypes.addressof(self.params))
    err = self._lib.moe_experts(ctypes.c_void_p(ctypes.addressof(args)))
    if err: raise RuntimeError(f"moe_experts failed with {err}")


def install_npu_experts(model, dev: Device | None = None, layers: int | None = None) -> int:
  """Pre-pack every expert matrix and attach a three-plan group to each MoE block.

  The model holds the experts as f16 `(64, n, k)` tensors (the Q8_0 decode is fused into the CPU
  kernel's expression, so the values - not the bytes - are what a packer wants). One stacked pack per
  matrix reproduces 64 separate packs byte for byte, so a layer costs ~2.5 s and 3 x 84 MB; 11 layers
  is ~80 s and 2.86 GB, which the board's 14 GB spare covers.

  Attaches `blk._npu_experts = (gate_plan, up_plan, down_plan)`; `_feed_forward` uses it for T == 1.
  """
  from tinygrad.runtime.ops_rockchip import _int8_padded_depth
  dev = dev or Device["ROCKCHIP"]
  count = 0
  for blk in model.blk:
    if not hasattr(blk, "ffn_gate_exps"): continue
    if layers is not None and count >= layers: break
    plans = []
    for name, rows in (("ffn_gate_exps", 1), ("ffn_up_exps", 1), ("ffn_down_exps", 6)):
      ew = getattr(blk, name)
      w = ew.weight.numpy()                     # (64, n, k) f16
      ne, n, k = w.shape
      padded = _int8_padded_depth(k)
      stacked = np.concatenate([w.reshape(ne * n, k).astype(np.float32),
                                np.zeros((ne * n, padded - k), dtype=np.float32)], axis=1)
      codes, scales = NL.pack_weight_int8(Tensor(stacked), "ROCKCHIP")
      codes, scales = codes.realize(), scales.realize()
      dev.sync(codes.uop.buffer._buf, __import__("tinygrad.runtime.autogen.rockchip", fromlist=["rk"]).RKNPU_MEM_SYNC_TO_DEVICE)
      plan = ExpertPlan(n, k, codes, scales, dev, rows=rows)
      plan.program()          # compile now: a capture forbids it later (ALLOW_DEVICE_USAGE)
      plans.append(plan)
    blk._npu_experts = tuple(plans)
    print(f"[npu-install] attached to blk id={id(blk)%10000}", flush=True)
    count += 1
  return count
