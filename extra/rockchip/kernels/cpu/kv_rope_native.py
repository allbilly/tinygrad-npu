#!/usr/bin/env python3
"""rope(k) + the KV-cache store as one kernel: the two per-layer passes become one.

Per decode step the model does, per layer: `apply_rope(k)` (a graph elementwise kernel), a
`Tensor.stack(k, v)` cast, and the masked cache store -- 4-5 of the 225 tiny CPU kernels per token,
measured at ~0.28 ms/step of TinyLlama's 38.15 ms step plus ~2.4 us of per-call overhead each.

This kernel takes the raw k and v, the freqs row and the cache, applies exactly `apply_rope`'s
arithmetic -- `x1*cos - x2*sin` and `x2*cos + x1*sin` over the two halves of the rope dim, cos in the
first half of `freqs` and sin in the second -- writes the fp16 cache rows, and nothing else. The store's
rows are disjoint per (kv head, token), so a four-way split over those blocks is exact.

  DEV=CPU python extra/rockchip/kv_rope_native.py    # bitwise self-test against apply_rope
"""
from __future__ import annotations

import platform

from tinygrad import Tensor, UOp, dtypes
from tinygrad.helpers import Target, replace
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo

THREADS = 4
_POOL = """
typedef void kr_fn(void **, int, int);
typedef int kr_dispatch(kr_fn *, void **, int);
"""

_SRC = r"""
/* One (kv head, token) row: the two rope halves rotate with the same cos/sin pair, then the whole row
 * lands in the cache as fp16. `rope` <= D; dims beyond it are copied unchanged. */
static void kr_row(const float *k, const float *v, const float *fq, __fp16 *kout, __fp16 *vout) {
  const int half = ROPE_ / 2;
  for (int i = 0; i < half; i++) {
    const float c = fq[i], s = fq[half + i];
    const float a = k[i], b = k[i + half];
    kout[i]        = (__fp16)(a * c - b * s);
    kout[i + half] = (__fp16)(b * c + a * s);
  }
  for (int i = ROPE_; i < D_; i++) kout[i] = (__fp16)k[i];
  for (int i = 0; i < D_; i++) vout[i] = (__fp16)v[i];
}
static void kr_part(void **ctx, int unused, int group) {
  (void)unused;
  /* args are in kernel-param order: 0 = the cache (written in place), 1 = k, 2 = v, 3 = f, 4 = pos */
  __fp16 *kv = (__fp16 *)ctx[0];
  const float *k = (const float *)ctx[1], *v = (const float *)ctx[2], *f = (const float *)ctx[3];
  const int pos = (int)(*(const float *)ctx[4]);
  /* blocks = KVH * TOK: each owns one (kv head, token) row of the cache */
  const int total = KVH_ * TOK_;
  for (int t = total * group / THREADS; t < total * (group + 1) / THREADS; t++) {
    const int h = t / TOK_, i = t - h * TOK_;
    const long row = (long)h * CAP_ + (pos + i);
    kr_row(k + (long)t * D_, v + (long)t * D_, f + (long)i * ROPE_,
           kv + row * D_, kv + (long)KVH_ * CAP_ * D_ + row * D_);
  }
}
void kv_rope(void *args) {
  void *ctx[5];
  for (int i = 0; i < 5; i++) ctx[i] = *((void **)args + i);
  volatile unsigned long t[2];
  t[0] = POOL_ULL >> 32; t[1] = POOL_ULL & 0xFFFFFFFFUL;
  kr_dispatch *fp = (kr_dispatch *)((t[0] << 32) | t[1]);
  if (fp(kr_part, ctx, THREADS) != 0)
    for (int g = 0; g < THREADS; g++) kr_part(ctx, 0, g);
}
"""


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _pool_addr() -> int:
  import thread_split
  return thread_split.pool_address()


def _source(kvh: int, tok: int, dim: int, cap: int, rope: int) -> str:
  body = (_SRC.replace("KVH_", str(kvh)).replace("TOK_", str(tok)).replace("D_", str(dim))
          .replace("CAP_", str(cap)).replace("ROPE_", str(rope)).replace("THREADS", str(THREADS)))
  return (_POOL + body.replace("POOL_ULL", f"{_pool_addr()}ULL"))


_PROGRAM: dict[tuple, UOp] = {}


def _build(kvh: int, tok: int, dim: int, cap: int, rope: int) -> UOp:
  src = _source(kvh, tok, dim, cap, rope)
  kv = UOp.placeholder(((2 * kvh * cap * dim),), dtypes.half, 0)     # the cache, written
  k = UOp.placeholder(((kvh * tok * dim),), dtypes.float, 1)
  v = UOp.placeholder(((kvh * tok * dim),), dtypes.float, 2)
  f = UOp.placeholder(((tok * rope),), dtypes.float, 3)
  pos = UOp.placeholder((1,), dtypes.float, 4)
  renderer = _renderer()
  sink = UOp.sink(kv, k, v, f, pos, arg=KernelInfo(f"kv_rope_{kvh}_{tok}_{dim}_{cap}_{rope}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3, 4))
  return UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(kv, k, v, f, pos)),
                  UOp(Ops.SOURCE, arg=src),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(src))))


def _program(kvh: int, tok: int, dim: int, cap: int, rope: int) -> UOp:
  key = (kvh, tok, dim, cap, rope)
  if (prog := _PROGRAM.get(key)) is None:
    _PROGRAM[key] = prog = _build(kvh, tok, dim, cap, rope)
  return prog


def supported(cache: Tensor, k: Tensor, v: Tensor, rope: int) -> bool:
  if cache.ndim != 5 or k.ndim != 4 or v.ndim != 4: return False
  # the model's cache is (2, B, KVH, CAP, D) and this kernel must be handed THAT buffer, not its
  # transpose: binding a permuted view to a flat kernel materialises a copy of the whole cache (the
  # same trap the attention kernel documents), so the store would land in the copy. At B == 1 the
  # two layouts are the same memory in the same order, which is why transposing the *result* is free.
  c, kk = cache.shape, k.shape
  if not (c[0] == 2 and c[1] == 1 and c[2] == kk[1] and c[4] == kk[3] and kk == v.shape): return False
  if not all(isinstance(x, int) for x in (c[1], c[2], c[3], c[4], kk[2], rope)): return False
  if cache.dtype is not dtypes.half or k.dtype is not dtypes.float: return False
  return 0 < rope <= c[4] and rope % 8 == 0 and c[4] % 4 == 0 and 2 * c[2] * kk[2] * c[4] >= THREADS


def store(cache: Tensor, k: Tensor, v: Tensor, freqs: Tensor, pos) -> Tensor | None:
  """cache[:, :, :, pos:pos+T, :] = rope(k), v -- one kernel. None when unsupported."""
  rope = freqs.shape[-1]
  if not supported(cache, k, v, rope): return None
  kvh, tok, dim, cap = cache.shape[2], k.shape[2], cache.shape[4], cache.shape[3]
  assert cache.shape[1] == 1
  prog = _program(kvh, tok, dim, cap, rope)
  posb = (Tensor([float(pos)], dtype=dtypes.float) if isinstance(pos, int)
          else Tensor.stack(Tensor(pos)).cast(dtypes.float))
  call = prog.call(cache.reshape(-1).uop, k.reshape(-1).uop, v.reshape(-1).uop,
                   freqs.reshape(-1).uop, posb.uop)
  return Tensor(cache.uop.after(call))


if __name__ == "__main__":
  import numpy as np
  import sys
  sys.path.insert(0, str(__import__("pathlib").Path(__file__).resolve().parent))
  import thread_split; thread_split.install()   # the kernel dispatches through librkpool
  from tinygrad.llm.model import apply_rope, _update_cache
  rng = np.random.default_rng(5)
  for kvh, tok, dim, cap, rope, pos in ((4, 1, 64, 512, 64, 191), (4, 128, 64, 512, 64, 0),
                                        (2, 1, 128, 512, 64, 300), (4, 1, 64, 512, 64, 511)):
    # k/v as the model holds them: a slice of the fused qkv buffer, reshaped and transposed
    qkv = (rng.standard_normal((1, tok, (2 * kvh + 8) * dim)) * 0.5).astype(np.float32)
    k = Tensor(qkv[..., 8 * dim:(8 + kvh) * dim]).reshape(1, tok, kvh, dim).transpose(1, 2)
    v = Tensor(qkv[..., (8 + kvh) * dim:(8 + 2 * kvh) * dim]).reshape(1, tok, kvh, dim).transpose(1, 2)
    f = (rng.standard_normal((1, tok, rope)) * 0.9).astype(np.float32)
    seed = (rng.standard_normal((2, 1, kvh, cap, dim)) * 0.3).astype(np.float16)
    # reference: the graph's own rope then its own masked store, on the (B,2,...) view of the cache
    base_ref = Tensor(seed.copy(), dtype=dtypes.half, device="CPU").transpose(0, 1).realize()
    k2 = apply_rope(k[..., :rope], Tensor(f)).cat(k[..., rope:], dim=-1)
    ref = _update_cache(base_ref, Tensor.stack(k2, v).transpose(0, 1), (pos,), 3).numpy()
    # ours: rope(k) + store in one kernel, same bytes seeded, handed the RAW (2,B,...) buffer
    base = Tensor(seed.copy(), dtype=dtypes.half, device="CPU").realize()
    got = store(base, k, v, Tensor(f), pos)
    if got is None: raise SystemExit("unsupported geometry")
    b = got.transpose(0, 1).numpy()
    same = np.array_equal(ref.view(np.uint16), b.view(np.uint16))
    # the write must land in the CALLER's buffer, not a copy made for the call
    inplace = (base.uop.buffer is got.uop.buffer) if base.uop.buffer is not None and got.uop.buffer is not None else None
    back = base.numpy().transpose(1, 0, 2, 3, 4)
    inplace_vals = np.array_equal(back.view(np.uint16), ref.view(np.uint16))
    row = np.abs(ref.astype("float64")).max()
    print(f"kvh {kvh} tok {tok} dim {dim} cap {cap} pos {pos}: bitwise {same} in-place {inplace_vals} "
          f"same-buffer {inplace}  max {row:.4f}")
    if not (same and inplace_vals): raise SystemExit(1)
  print("PASS")
