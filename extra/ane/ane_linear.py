"""Minimal Apple ANE GEMM offload: one ANE matmul per Linear, no fused kernels.

This is the ANE analogue of ``extra/rockchip/npu_linear.py``: every eligible
``nn.Linear`` is replaced by the same generic FP16 GEMM, and everything else --
attention, norms, softmax, rope, embedding, sampling, KV cache -- stays on the
CPU host. The device, its host memory and the resident plans live in
``tinygrad.runtime.ops_ane``.

The matmul is an ordinary graph program on the ``ANE`` device, so the CPU
operations around it stay JIT-compiled and the plan submission is replayed with
the graph. Four CPU helpers remove the remaining host hot spots: ``fast_gdn``
for the recurrent block, ``fast_attention`` for the full-attention layers,
``fast_argmax`` for the vocabulary reduction, and ``fast_embedding`` for the
token gather.
"""
from __future__ import annotations

import ctypes
import os
import pathlib
import struct
from dataclasses import replace

import numpy as np

from tinygrad import Tensor, dtypes, nn
from tinygrad.helpers import Target, getenv
from tinygrad.runtime.ops_ane import ANE_BATCH, ANE_MAX_DIM
from tinygrad.uop.ops import KernelInfo, Ops, PatternMatcher, ProgramInfo, UOp, UPat

# The command template is built around a 768-element dimension; smaller
# projections (Qwen3.5's 16-output ssm_alpha/ssm_beta and 512-output
# attn_k/attn_v) stay on the CPU.
ANE_MIN_DIM = int(getenv("ANE_MIN_DIM", 768))
# Include the 248320 x 1024 vocabulary head (254M elements) so it can be
# chunked onto the ANE; the 2B model's 508M-element head stays on the CPU.
ANE_MAX_WEIGHT = int(getenv("ANE_MAX_WEIGHT", 600 << 20))  # the 2B 508M head fits; the 4B 1B head does not

_ARGMAX_PROGRAM = None
_ATTENTION_PROGRAM = None
_GDN_LIB = None
_GDN_FN = None
_GATHER_LIB = None
_GATHER_FN = None
_GDN_ENTRY = None
_GATHER_ENTRY = None
_PATCHED = False

_GDN_SRC = """
#pragma clang fp contract(off)
extern float sqrtf(float);
extern float exp2f(float);
extern float log2f(float);
void gdn(float *out, float *state_out, const float *state_in,
         const float *qkv, const float *z, const float *beta, const float *alpha,
         const float *ssm_a, const float *dt_bias, const float *norm,
         const float *qkv_raw, __fp16 *conv_state) {
  for (int h = 0; h < 16; ++h) {
    float q[128], k[128], rs[128], o[128], qs = 0, ks = 0;
    for (int j = 0; j < 128; j += 4) {
      q[j] = qkv[h * 128 + j]; q[j + 1] = qkv[h * 128 + j + 1];
      q[j + 2] = qkv[h * 128 + j + 2]; q[j + 3] = qkv[h * 128 + j + 3];
      k[j] = qkv[2048 + h * 128 + j]; k[j + 1] = qkv[2048 + h * 128 + j + 1];
      k[j + 2] = qkv[2048 + h * 128 + j + 2]; k[j + 3] = qkv[2048 + h * 128 + j + 3];
      qs += q[j] * q[j] + q[j + 1] * q[j + 1] + q[j + 2] * q[j + 2] + q[j + 3] * q[j + 3];
      ks += k[j] * k[j] + k[j + 1] * k[j + 1] + k[j + 2] * k[j + 2] + k[j + 3] * k[j + 3];
    }
    float qd = sqrtf(qs); if (qd < 1e-12f) qd = 1e-12f;
    float kd = sqrtf(ks); if (kd < 1e-12f) kd = 1e-12f;
    for (int j = 0; j < 128; ++j) { q[j] = q[j] / qd; q[j] = q[j] * 0.08838834764831845f; k[j] = k[j] / kd; }
    float bh = 1.f / (1.f + exp2f(-beta[h] * 1.4426950408889634f));
    float a = alpha[h] + dt_bias[h];
    float m = a > 0.f ? a : 0.f;
    float sp = log2f(exp2f((a - m) * 1.4426950408889634f) + exp2f(-m * 1.4426950408889634f)) * 0.6931471805599453f + m;
    float decay = exp2f(ssm_a[h] * sp * 1.4426950408889634f);
    for (int i = 0; i < 128; ++i) {
      const float *si = state_in + ((unsigned long)h * 128 + i) * 128;
      float *so = state_out + ((unsigned long)h * 128 + i) * 128;
      float sk = 0;
      for (int j = 0; j < 128; j += 4) {
        rs[j] = si[j] * decay; rs[j + 1] = si[j + 1] * decay;
        rs[j + 2] = si[j + 2] * decay; rs[j + 3] = si[j + 3] * decay;
        sk += rs[j] * k[j] + rs[j + 1] * k[j + 1] + rs[j + 2] * k[j + 2] + rs[j + 3] * k[j + 3];
      }
      float delta = bh * (qkv[4096 + h * 128 + i] - sk);
      for (int j = 0; j < 128; ++j) { rs[j] = rs[j] + delta * k[j]; so[j] = rs[j]; }
      float sq = 0;
      for (int j = 0; j < 128; j += 4)
        sq += rs[j] * q[j] + rs[j + 1] * q[j + 1] + rs[j + 2] * q[j + 2] + rs[j + 3] * q[j + 3];
      o[i] = sq;
    }
    float sumsq = 0;
    for (int i = 0; i < 128; i += 4)
      sumsq += o[i] * o[i] + o[i + 1] * o[i + 1] + o[i + 2] * o[i + 2] + o[i + 3] * o[i + 3];
    float inv = 1.f / sqrtf(sumsq / 128.f + 1e-6f);
    for (int i = 0; i < 128; ++i) {
      float zz = z[h * 128 + i];
      float gate = zz * (1.f / (1.f + exp2f(-zz * 1.4426950408889634f)));
      out[h * 128 + i] = (o[i] * inv) * norm[i] * gate;
    }
  }
  for (int c = 0; c < 6144; ++c) {
    conv_state[c] = conv_state[6144 + c];
    conv_state[6144 + c] = conv_state[12288 + c];
    conv_state[12288 + c] = (__fp16)qkv_raw[c];
  }
}
float gdn_call(float *out, float *state_out, const float *state_in,
               const float *qkv, const float *z, const float *beta, const float *alpha,
               const float *ssm_a, const float *dt_bias, const float *norm,
               const float *qkv_raw, __fp16 *conv_state) {
  gdn(out, state_out, state_in, qkv, z, beta, alpha, ssm_a, dt_bias, norm, qkv_raw, conv_state);
  return out[0];
}
"""


def _gdn_fn():
    global _GDN_LIB, _GDN_FN
    if _GDN_FN is None:
        import subprocess
        cache = pathlib.Path(os.environ.get("ANE_CACHE_DIR", "~/.cache/ane-gdn")).expanduser()
        cache.mkdir(parents=True, exist_ok=True)
        lib = cache / "gdn.so"
        if not lib.exists():
            temporary = cache / f"gdn.{os.getpid()}.so"
            subprocess.run(["cc", "-O3", "-ffp-contract=off", "-march=armv8.2-a+fp16", "-fPIC", "-shared",
                        "-x", "c", "-", "-lm", "-o", str(temporary)], input=_GDN_SRC.encode(), check=True)
            temporary.replace(lib)
        _GDN_LIB = ctypes.CDLL(str(lib))
        _GDN_FN = ctypes.cast(_GDN_LIB.gdn_call, ctypes.c_void_p).value
    return _GDN_FN


def _exec_gdn(ctx, call, ast):
    from tinygrad.engine.realize import _resolve, track_stats

    def resolve(b):
        while b.op is Ops.AFTER: b = b.src[0]
        return _resolve(b, ctx.input_uops)
    bufs = [resolve(b).buffer.ensure_allocated() for b in call.src[1:13]]
    global _GDN_ENTRY
    if _GDN_ENTRY is None:
        _GDN_ENTRY = ctypes.CFUNCTYPE(None, *[ctypes.c_void_p] * 12)(_gdn_fn())
    with track_stats(ctx, call, bufs[0].device, bufs, ctx.var_vals):
        _GDN_ENTRY(*[ctypes.c_void_p(b._buf.va_addr) for b in bufs])
    return None


def fast_gdn(state: Tensor, qkv: Tensor, z: Tensor, beta: Tensor, alpha: Tensor,
             a_log: Tensor, dt_bias: Tensor, norm: Tensor, qkv_raw: Tensor, conv_state: Tensor):
    """Qwen3.5 GatedDeltaNet recurrence in one C loop; updates state in place and returns the output."""
    _patch_scheduler()
    out = Tensor.empty(2048, device=state.device, dtype=dtypes.float32)
    qkv, z, beta, alpha, a_log, dt_bias, norm = (t.float().contiguous() for t in (qkv, z, beta, alpha, a_log, dt_bias, norm))
    call = UOp(Ops.CUSTOM_FUNCTION, src=(), arg="gdn").call(
        out.uop, state.uop, state.uop, qkv.uop, z.uop, beta.uop, alpha.uop, a_log.uop, dt_bias.uop, norm.uop,
        qkv_raw.uop, conv_state.uop)
    return Tensor(out.uop.after(call)).reshape(1, 1, 2048)

_ATTENTION_SRC = """
extern float expf(float);
extern float fmaxf(float, float);
static float bfloat(float x) {
  union { float f; unsigned int u; } v; v.f = x;
  v.u = (v.u + 0x7fff + ((v.u >> 16) & 1)) & 0xffff0000;
  return v.f;
}
void attention(float *out, const float *q, const float *keys, const float *values,
               const float *gate, const int *length_ptr) {
  int length = *length_ptr;
  for (int h = 0; h < 8; ++h) {
    float query[256], acc[256] = {0}, maximum = -__builtin_inff(), total = 0;
    for (int j = 0; j < 256; ++j) query[j] = q[h * 256 + j] / 16.f;
    for (int t = 0; t < length; ++t) {
      const float *k = keys + (unsigned long)t * 512 + (h / 4) * 256;
      const float *v = values + (unsigned long)t * 512 + (h / 4) * 256;
      float score = 0;
      for (int j = 0; j < 256; ++j) score += query[j] * k[j];
      float next = fmaxf(maximum, score), factor = expf(maximum - next), weight = expf(score - next);
      total = total * factor + weight;
      for (int j = 0; j < 256; ++j) acc[j] = acc[j] * factor + weight * v[j];
      maximum = next;
    }
    for (int j = 0; j < 256; ++j) {
      float value = acc[j] / total;
      float sigmoid = 1.f / (1.f + expf(-gate[h * 256 + j]));
      out[h * 256 + j] = value * sigmoid;
    }
  }
}
"""


def _attention_program():
    global _ATTENTION_PROGRAM
    if _ATTENTION_PROGRAM is None:
        import platform
        from tinygrad import Device
        from tinygrad.device import TinyELF
        from tinygrad.runtime.ops_cpu import CPUProgram
        from tinygrad.runtime.support.compiler_cpu import ClangCompiler
        from tinygrad.runtime.support.elf import jit_loader

        arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine().lower())
        lib = jit_loader(ClangCompiler([arch, "native"]).compile_to_obj(_ATTENTION_SRC), link_libs=["m"])
        signature = ((None, 0, dtypes.uint64, ()), (None, 1, dtypes.uint64, ()), (None, 2, dtypes.uint64, ()),
                     (None, 3, dtypes.uint64, ()), (None, 4, dtypes.uint64, ()), (None, 5, dtypes.uint64, ()))
        _ATTENTION_PROGRAM = CPUProgram(Device["CPU"], TinyELF(lib, "attention", Target("CPU"), signature))
    return _ATTENTION_PROGRAM


def _exec_attention(ctx, call, ast):
    from tinygrad.engine.realize import _resolve, track_stats

    bufs = [_resolve(b, ctx.input_uops).buffer.ensure_allocated() for b in call.src[1:7]]
    with track_stats(ctx, call, bufs[0].device, bufs, ctx.var_vals):
        _attention_program()(bufs[0]._buf, bufs[1]._buf, bufs[2]._buf, bufs[3]._buf, bufs[4]._buf, bufs[5]._buf)
    return None


def fast_attention(q: Tensor, keys: Tensor, values: Tensor, gate: Tensor) -> Tensor:
    """Qwen3.5 0.8B attention (8 heads, 2 KV heads, head_dim 256) in one C loop."""
    _patch_scheduler()
    q, gate = q.float().contiguous(), gate.float().contiguous()
    length = keys.shape[2]  # token count, before the K/V transpose
    # The C kernel reads K/V as [token, kv_head, head_dim].
    keys, values = keys.float().transpose(1, 2).contiguous(), values.float().transpose(1, 2).contiguous()
    length = Tensor.empty(1, device=q.device, dtype=dtypes.int32).assign(
        Tensor(length).cast(dtypes.int32).reshape(1))
    out = Tensor.empty(q.shape[0], q.shape[2], q.shape[1] * q.shape[3], device=q.device, dtype=dtypes.float32)
    call = UOp(Ops.CUSTOM_FUNCTION, src=(), arg="attention").call(
        out.uop, q.uop, keys.uop, values.uop, gate.uop, length.uop)
    return Tensor(out.uop.after(call))

_ARGMAX_SRC = """
void argmax(const float *logits, int *out, int n) {
  int best = 0;
  float bv = logits[0];
  for (int i = 1; i < n; i++) if (logits[i] > bv) { bv = logits[i]; best = i; }
  *out = best;
}
"""


def _argmax_program():
    global _ARGMAX_PROGRAM
    if _ARGMAX_PROGRAM is None:
        import platform
        from tinygrad import Device
        from tinygrad.device import TinyELF
        from tinygrad.runtime.ops_cpu import CPUProgram
        from tinygrad.runtime.support.compiler_cpu import ClangCompiler

        arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine().lower())
        lib = ClangCompiler([arch, "native"]).compile(_ARGMAX_SRC)
        signature = ((None, 0, dtypes.uint64, ()), (None, 1, dtypes.uint64, ()), (None, 2, dtypes.int32, ()))
        _ARGMAX_PROGRAM = CPUProgram(Device["CPU"], TinyELF(lib, "argmax", Target("CPU"), signature))
    return _ARGMAX_PROGRAM


def _exec_argmax(ctx, call, ast):
    from tinygrad.engine.realize import resolve_params, track_stats

    bufs = [b.buffer.ensure_allocated() for b in resolve_params(call, ctx.input_uops)]
    with track_stats(ctx, call, bufs[0].device, bufs, ctx.var_vals):
        _argmax_program()(bufs[1]._buf, bufs[0]._buf, vals=(bufs[1].nbytes // 4,))
    return None


def fast_argmax(x: Tensor) -> Tensor:
    """Greedy argmax over the vocabulary without tinygrad's reduction tree."""
    _patch_scheduler()
    x = x.float().contiguous()
    out = Tensor.empty(1, 1, device=x.device, dtype=dtypes.int32)
    call = UOp(Ops.CUSTOM_FUNCTION, src=(), arg="argmax").call(out.uop, x.uop)
    return Tensor(out.uop.after(call))


_GATHER_SRC = """
void gather(unsigned long out, unsigned long weight, unsigned long idx, int n, int dim) {
  const __fp16 *w = (const __fp16 *)weight;
  __fp16 *o = (__fp16 *)out;
  const int *ix = (const int *)idx;
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < dim; ++j)
      o[(unsigned long)i * dim + j] = w[(unsigned long)ix[i] * dim + j];
}
"""


def _gather_fn():
    global _GATHER_LIB, _GATHER_FN
    if _GATHER_FN is None:
        import subprocess
        cache = pathlib.Path(os.environ.get("ANE_CACHE_DIR", "~/.cache/ane-gdn")).expanduser()
        cache.mkdir(parents=True, exist_ok=True)
        lib = cache / "gather.so"
        if not lib.exists():
            temporary = cache / f"gather.{os.getpid()}.so"
            subprocess.run(["cc", "-O3", "-fPIC", "-shared", "-x", "c", "-", "-o", str(temporary)],
                           input=_GATHER_SRC.encode(), check=True)
            temporary.replace(lib)
        _GATHER_LIB = ctypes.CDLL(str(lib))
        _GATHER_FN = ctypes.cast(_GATHER_LIB.gather, ctypes.c_void_p).value
    return _GATHER_FN


def _exec_gather(ctx, call, ast):
    from tinygrad.engine.realize import _resolve, track_stats

    bufs = [_resolve(b, ctx.input_uops).buffer.ensure_allocated() for b in call.src[1:4]]
    n = bufs[2].nbytes // 4
    dim = (bufs[0].nbytes // call.src[1].dtype.itemsize) // n
    global _GATHER_ENTRY
    if _GATHER_ENTRY is None:
        _GATHER_ENTRY = ctypes.CFUNCTYPE(None, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p,
                                         ctypes.c_int, ctypes.c_int)(_gather_fn())
    with track_stats(ctx, call, bufs[0].device, bufs, ctx.var_vals):
        _GATHER_ENTRY(ctypes.c_void_p(bufs[0]._buf.va_addr), ctypes.c_void_p(bufs[1]._buf.va_addr),
                      ctypes.c_void_p(bufs[2]._buf.va_addr), n, dim)
    return None


def fast_embedding(weight: Tensor, tokens: Tensor) -> Tensor:
    """Row gather from a materialized embedding table; avoids the one-hot vocab sum."""
    _patch_scheduler()
    out = Tensor.empty(int(np.prod(tokens.shape)), weight.shape[1], device=weight.device, dtype=weight.dtype)
    call = UOp(Ops.CUSTOM_FUNCTION, src=(), arg="gather").call(out.uop, weight.uop, tokens.uop)
    return Tensor(out.uop.after(call)).reshape(*tokens.shape, weight.shape[1])


def ane_device():
    """Open the shared ANE device, reopening it after ``close()``."""
    from tinygrad import Device

    dev = Device["ANE"]
    if getattr(dev, "released", False):
        dev.reopen()
    return dev


def _patch_scheduler() -> None:
    global _PATCHED
    if _PATCHED:
        return
    import tinygrad.engine.realize as realize

    pattern = PatternMatcher([
        (UPat(Ops.CALL, src=(UPat(Ops.CUSTOM_FUNCTION, arg="argmax", name="ast"),),
              name="call", allow_any_len=True), _exec_argmax),
        (UPat(Ops.CALL, src=(UPat(Ops.CUSTOM_FUNCTION, arg="attention", name="ast"),),
              name="call", allow_any_len=True), _exec_attention),
        (UPat(Ops.CALL, src=(UPat(Ops.CUSTOM_FUNCTION, arg="gdn", name="ast"),),
              name="call", allow_any_len=True), _exec_gdn),
        (UPat(Ops.CALL, src=(UPat(Ops.CUSTOM_FUNCTION, arg="gather", name="ast"),),
              name="call", allow_any_len=True), _exec_gather),
        ])
    realize.pm_exec = pattern + realize.pm_exec

    original_name = realize.get_call_name
    def get_call_name(call, bufs, var_vals=None):
        if call.src[0].op is Ops.CUSTOM_FUNCTION and call.src[0].arg == "argmax":
            return "argmax"
        if call.src[0].op is Ops.CUSTOM_FUNCTION and call.src[0].arg == "attention":
            return "attention"
        if call.src[0].op is Ops.CUSTOM_FUNCTION and call.src[0].arg == "gdn":
            return "gdn"
        if call.src[0].op is Ops.CUSTOM_FUNCTION and call.src[0].arg == "gather":
            return "gather"
        return original_name(call, bufs, var_vals)
    realize.get_call_name = get_call_name
    _PATCHED = True


def close() -> None:
    """Free every ANE plan and close the device."""
    from tinygrad import Device

    if "ANE" in Device._opened_devices:
        Device["ANE"].finalize()


class ANELinear:
    """Drop-in ``nn.Linear`` replacement backed by resident ANE plans."""

    def __init__(self, linear: nn.Linear, ane=None):
        self.weight, self.bias = linear.weight, linear.bias
        self.columns, self.depth = self.weight.shape
        self.ane = ane
        self.chunks: list[tuple[int, int, list[tuple[int, int, int]]]] = []
        self.prepared = False

    def prepare(self) -> "ANELinear":
        if not self.prepared:
            if self.weight is None:
                raise RuntimeError("ANELinear has no weight to prepare")
            if self.ane is None:
                self.ane = ane_device()
            else:
                from tinygrad import Device
                if not hasattr(self.ane, "device") or self.ane is not Device[self.ane.device]:
                    raise ValueError("ANELinear needs the shared ANE device; use ane_device()")
            weight = self.weight.numpy().astype(np.float16, copy=False)
            native = self.ane.native
            chunk_cols = self.ane.max_cols if native else self.columns
            chunk_depth = self.ane.max_depth if native else self.depth
            self.chunks.clear()
            created = []
            try:
                for c0 in range(0, self.columns, chunk_cols):
                    cols = min(chunk_cols, self.columns - c0)
                    depth_chunks = []
                    for k0 in range(0, self.depth, chunk_depth):
                        kd = min(chunk_depth, self.depth - k0)
                        plan_id = self.ane.create_plan(weight[c0:c0 + cols, k0:k0 + kd])
                        created.append(plan_id)
                        depth_chunks.append((k0, kd, plan_id))
                    self.chunks.append((c0, cols, depth_chunks))
            except BaseException:
                for plan_id in created:
                    self.ane.free_plan(plan_id)
                self.chunks.clear()
                raise
            self.prepared = True
            self.weight = None  # the plans carry the packed copy
        return self

    def _kernel(self, out: UOp, lhs: UOp, plan_id: int, rows: int) -> UOp:
        sink = UOp.sink(out, lhs, arg=KernelInfo(f"ane_matmul_{rows}_{plan_id}"))
        info = replace(ProgramInfo.from_sink(sink, Target("ANE")), outs=(0,), ins=(1,))
        program = UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=(out, lhs)),
                      UOp(Ops.SOURCE, arg="ANE FP16 matmul"), UOp(Ops.BINARY, arg=struct.pack("<II", plan_id, rows))))
        return program

    def __call__(self, x: Tensor) -> Tensor:
        if not self.prepared:
            raise RuntimeError("ANELinear.prepare() was not called")
        shape = x.shape
        rows = int(np.prod(shape[:-1])) if len(shape) > 1 else 1
        flat = x.reshape(rows, shape[-1]).float().contiguous()
        pieces = []
        for r0 in range(0, rows, ANE_BATCH):
            nrows = min(ANE_BATCH, rows - r0)
            columns = []
            for c0, cols, depth_chunks in self.chunks:
                acc = None
                for k0, kd, plan_id in depth_chunks:
                    # Slice on the host: a narrow of a multi-row block is not contiguous,
                    # and the ANE device has no copy kernel of its own.
                    part = flat[r0:r0 + nrows, k0:k0 + kd].contiguous().to(self.ane.device)
                    out = Tensor.empty(nrows, cols, device=self.ane.device, dtype=dtypes.float32)
                    piece = out.custom_kernel(
                        part, fxn=lambda o, a, pid=plan_id, n=nrows: self._kernel(o, a, pid, n))[0].to(flat.device)
                    acc = piece if acc is None else acc + piece
                columns.append(acc)
            pieces.append(Tensor.cat(*columns, dim=1) if len(columns) > 1 else columns[0])
        out = Tensor.cat(*pieces, dim=0) if len(pieces) > 1 else pieces[0]
        y = out.reshape(*shape[:-1], self.columns)
        return y if self.bias is None else y + self.bias


def _walk(obj, visit) -> int:
    """Call visit on every Linear/ANELinear reachable from ``obj``; returns visited."""
    count = 0

    def walk(node) -> None:
        nonlocal count
        for name, value in list(vars(node).items()):
            if isinstance(value, (nn.Linear, ANELinear)):
                count += 1
                new = visit(value)
                if new is not value:
                    setattr(node, name, new)
            elif isinstance(value, list):
                for index, item in enumerate(value):
                    if isinstance(item, (nn.Linear, ANELinear)):
                        count += 1
                        new = visit(item)
                        if new is not item:
                            value[index] = new
                    elif hasattr(item, "__dict__"):
                        walk(item)
            elif hasattr(value, "__dict__") and not isinstance(value, (Tensor, dict, str, int, float)):
                walk(value)

    walk(obj)
    return count


def replace_linears(model, ane=None, max_weight: int | None = None) -> int:
    """Swap every eligible ``nn.Linear`` for ``ANELinear``; returns replaced."""
    limit = ANE_MAX_WEIGHT if max_weight is None else max_weight
    replaced = 0

    def visit(linear):
        nonlocal replaced
        if isinstance(linear, ANELinear) or linear.weight is None:
            return linear
        if (linear.weight.numel() > limit or min(linear.weight.shape) < ANE_MIN_DIM
                or linear.weight.shape[1] > ANE_MAX_DIM):
            return linear
        replaced += 1
        return ANELinear(linear, ane)

    _walk(model, visit)
    return replaced


def prepare_linears(model) -> int:
    """Pack weights for every ``ANELinear`` reachable from ``model``."""
    prepared = 0

    def visit(linear):
        nonlocal prepared
        if isinstance(linear, ANELinear):
            linear.prepare()
            prepared += 1
        return linear

    _walk(model, visit)
    return prepared
