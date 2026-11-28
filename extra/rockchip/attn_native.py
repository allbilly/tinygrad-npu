"""fp32 causal GQA attention for the CPU host, replacing `scaled_dot_product_attention`.

The generated kernel costs 252 ms per block at (B=1,T=128,H=16,KVH=4,D=256) -- 1.06 GFLOP/s.
`attn.c` does the same work in 17.24 ms (7.85 GFLOP/s of causal work, half the matrix being
masked), a 14.6x improvement, and matches an fp64 reference to 2.1e-05.

Two interface facts make this work, both learned the hard way:

1. The KV side is the *whole concrete cache buffer* `(B,2,KVH,CAP,D)`, not the symbolic slice
   `cache[..., :start_pos+T, :]`. tinygrad cannot build a placeholder for a symbolic extent
   ("no placeholder-like on symbolic shape"), and the cache buffer is concrete.
2. `start_pos` arrives as a **float** scalar buffer, converted to `int` inside the kernel. An
   int32 placeholder is the failure mode `scan_native.py` records as a kernel that silently never
   executes; float32 is exact for any position below 2^24.

Verified geometry only: H=16, KVH=4, D=256. Anything else falls back to tinygrad's
`scaled_dot_product_attention`, because the kernel bakes the shape into the source.

CPU kernel ABI (same as the scan): one packed argument buffer, entry the only non-static function,
`#include <stddef.h>` hoisted above it.
"""
from __future__ import annotations

import platform
import re
from dataclasses import replace
from pathlib import Path

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

_HERE = Path(__file__).resolve().parent
H_, KVH_, D_ = 16, 4, 256

_PROGRAM: dict[tuple[int, int], UOp] = {}
# Four KV-group parts through librkpool, decode included. Measured on identical buffers at
# used=146: 110.2 us per call against 323.1 serial (2.93x, five ABBA rounds, serial spread 0.3%,
# split spread 12.9%); at used=512 it is 3.16x (356.7 vs 1127.3). The groups write disjoint output
# rows, so the split is bit-exact -- `docs/rknpu/results/attn-port/bench.py` arm D. The reference
# dispatches the same partition at every size (`pool_head_part`, total >= 16).
SPLIT_DECODE = True


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def supported(tokens: int, heads: int, kv_heads: int, dim: int, capacity: int) -> bool:
  # Any GQA head split with a SIMD-width head dimension. The kernel indexes by H_/KVH_/D_ and the
  # only algebraic assumption is `heads % kv_heads == 0` (bh_kv = h/(H_/KVH_)).
  return (isinstance(tokens, int) and isinstance(capacity, int) and 0 < tokens <= capacity <= 16384
          and dim % 4 == 0 and 4 <= heads and 1 <= kv_heads <= heads and heads % kv_heads == 0)


def _source(tokens: int, capacity: int, heads: int = H_, kv_heads: int = KVH_, dim: int = D_,
            fp32: bool = False) -> str:
  body = (_HERE / "attn.c").read_text()
  if "#ifdef PROBE" in body:
    body = body[:body.index("#ifdef PROBE")]
  from thread_split import pool_address
  body = body.replace("RK_POOL_ADDR_ULL", f"{pool_address()}ULL")
  if fp32:
    # The cache holds floats, so every K/V read is a plain 16-byte load - the widen disappears.
    body = re.sub(r"__builtin_convertvector\(\*\(const H4 \*\)(.*?),[ ]*F4\)", r"*(const F4 *)\1", body)
    # The declarations too: reading F4 out of a `const __fp16 *` scales the offsets by two bytes, so
    # the loads land on half-stride addresses and every lane is garbage (PPL 1.3e8). bench_attn_fp32kv
    # replaced these; _source did not.
    for a, b in (("const __fp16 *k", "const float *k"), ("const __fp16 *v", "const float *v"),
                 ("const __fp16 *kv", "const float *kv"),
                 ("(const __fp16 **)args + 2", "(const float **)args + 2")):
      body = body.replace(a, b)
  # Four threads only pay from a few rows up; decode is TOK=1 and was left serial. SPLIT_DECODE
  # exposes it as an ABBA arm: the four groups write disjoint output rows, so the flip is exact.
  body = body.replace("RK_SPLIT", "1" if (tokens >= 8 or SPLIT_DECODE) else "0")
  body = body.replace("#define TOK 128", f"#define TOK {tokens}")
  body = body.replace("#define CAP 512", f"#define CAP {capacity}")
  # The kernel body is generic in H_/KVH_/D_ (first/last from H_, bh_kv = h/(H_/KVH_), strides in
  # D_); only the defines and the 1/sqrt(D) literal were 4B-specific. Ours is (16,4,256), the 2B is
  # (8,2,256): baking those three made `supported()` reject the 2B and left it on the decomposed
  # path, which the census measures at 3.71 ms/token against the reference's 0.51.
  body = body.replace("#define H_ 16", f"#define H_ {heads}")
  body = body.replace("#define KVH_ 4", f"#define KVH_ {kv_heads}")
  body = body.replace("#define D_ 256", f"#define D_ {dim}")
  body = body.replace("const float inv = 1.0f / 16.0f;",
                      f"const float inv = {1.0 / (dim ** 0.5):.9f}f;")
  return body


def _build(tokens: int, capacity: int, heads: int = H_, kv_heads: int = KVH_, dim: int = D_,
           fp32: bool = False) -> UOp:
  body = _source(tokens, capacity, heads, kv_heads, dim, fp32)
  out = UOp.placeholder(((heads * tokens * dim),), dtypes.float, 0)
  q = UOp.placeholder(((heads * tokens * dim),), dtypes.float, 1)
  kv = UOp.placeholder(((2 * kv_heads * capacity * dim),), dtypes.float if fp32 else dtypes.half, 2)
  pos = UOp.placeholder((1,), dtypes.float, 3)
  renderer = _renderer()
  sink = UOp.sink(out, q, kv, pos, arg=KernelInfo(f"rockchip_attn_{tokens}_{capacity}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3))
  return UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(out, q, kv, pos)),
                  UOp(Ops.SOURCE, arg=body),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


def _program(tokens: int, capacity: int, heads: int = H_, kv_heads: int = KVH_, dim: int = D_,
             fp32: bool = False) -> UOp:
  key = (tokens, capacity, heads, kv_heads, dim, fp32)
  if (prog := _PROGRAM.get(key)) is None:
    _PROGRAM[key] = prog = _build(tokens, capacity, heads, kv_heads, dim, fp32)
  return prog


def attention(q: Tensor, kv: Tensor, pos: int | UOp) -> Tensor:
  """q (1,H,T,D); kv (1,2,KVH,capacity,D) the full cache buffer; pos the absolute position of q[...,0,:].

  Returns (1,T,H*D) token-major: the kernel writes each token's heads contiguously, so the caller's
  `attn_output` can consume the buffer directly instead of paying a (1,H,T,D)->(1,T,H*D) permute
  (one 262144-element kernel per layer, 0.56 ms/layer measured in the TinyLlama prefill ledger)."""
  tokens, capacity = q.shape[2], kv.shape[3]
  heads, kv_heads, dim = q.shape[1], kv.shape[2], q.shape[3]
  # B=1 only, and the cache may arrive as (1,2,KVH,CAP,D) or (2,1,KVH,CAP,D): at B=1 both are the
  # same memory in the same order, and the (2,1,...) form is the one whose reshape is a pure view
  # (the (1,2,...) form is a transpose of it and costs a 1M-element fp16 copy to flatten).
  if q.shape[0] != 1 or (kv.shape[0], kv.shape[1]) not in ((1, 2), (2, 1)):
    raise ValueError(f"attention kernel is built for B=1, got q={q.shape} kv={kv.shape}")
  if not supported(tokens, q.shape[1], kv.shape[2], q.shape[3], capacity):
    raise ValueError(f"unsupported attention geometry q={q.shape} kv={kv.shape}")
  # float, not int32: see the module docstring. An int constant goes straight to a buffer; a
  # symbolic start_pos stays in the graph as a 1-element cast.
  # The kernel declares K/V `const __fp16 *` and converts inline; the cache is fp16, so no
  # conversion kernel is scheduled. `kv.float()` used to convert the whole (2,4,CAP,256) buffer
  # once per layer -- 243.5 us per call against 13.8 us of kernel saving (attn-port/bench.py).
  pos_buf = (Tensor([float(pos)], dtype=dtypes.float) if isinstance(pos, int)
             else Tensor.stack(Tensor(pos)).cast(dtypes.float))
  out = Tensor.empty(heads * tokens * dim, device="CPU", dtype=dtypes.float)
  # `kv` is (1,2,KVH,CAP,D) with stride (524288,524288,131072,256,1): dim 0 has size 1, so the
  # memory order is already (2,KVH,CAP,D) contiguous and a reshape is a view. `.contiguous()` here
  # cost a full fp16->fp16 copy of the 1M-element cache, 8 per token (E_262144_4, census.py).
  res = out.custom_kernel(q.contiguous().reshape(-1), kv.reshape(-1), pos_buf,
                          fxn=lambda o, a, b, c: _program(tokens, capacity, heads, kv_heads, dim,
                                                          kv.dtype is dtypes.float))[0]
  return res.reshape(1, tokens, heads * dim)
