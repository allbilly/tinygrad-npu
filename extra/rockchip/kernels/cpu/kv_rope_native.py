#!/usr/bin/env python3
"""rope(k) + the KV-cache store as one kernel: the two per-layer passes become one.

Per decode step the model does, per layer: `apply_rope(k)` (a graph elementwise kernel), a
`Tensor.stack(k, v)` cast, and the masked cache store -- 4-5 of the 225 tiny CPU kernels per token,
measured at ~0.28 ms/step of TinyLlama's 38.15 ms step plus ~2.4 us of per-call overhead each.

This kernel takes the raw k and v, the freqs row and the cache, applies exactly `apply_rope`'s
arithmetic -- `x1*cos - x2*sin` and `x2*cos + x1*sin` over the two halves of the rope dim, cos in the
first half of `freqs` and sin in the second -- writes the fp16 cache rows, and nothing else. The store's
rows are disjoint per (kv head, token), so a four-way split over those blocks is exact.

  DEV=CPU python extra/rockchip/kernels/cpu/kv_rope_native.py    # bitwise self-test against apply_rope
"""
from __future__ import annotations

import platform

from tinygrad import Tensor, UOp, dtypes
from tinygrad.helpers import Target, replace
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo

THREADS = 4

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
  if (RK_DISPATCH(kr_part, ctx, THREADS) != 0)
    for (int g = 0; g < THREADS; g++) kr_part(ctx, 0, g);
}
"""


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _source(kvh: int, tok: int, dim: int, cap: int, rope: int) -> str:
  import thread_split
  body = (_SRC.replace("KVH_", str(kvh)).replace("TOK_", str(tok)).replace("D_", str(dim))
          .replace("CAP_", str(cap)).replace("ROPE_", str(rope)).replace("THREADS", str(THREADS)))
  return thread_split.POOL_PRELUDE + body


_PROGRAM: dict[tuple, UOp] = {}


def _build(kvh: int, tok: int, dim: int, cap: int, rope: int) -> UOp:
  src = _source(kvh, tok, dim, cap, rope)
  import thread_split
  kv = UOp.placeholder(((2 * kvh * cap * dim),), dtypes.half, 0)     # the cache, written
  k = UOp.placeholder(((kvh * tok * dim),), dtypes.float, 1)
  v = UOp.placeholder(((kvh * tok * dim),), dtypes.float, 2)
  f = UOp.placeholder(((tok * rope),), dtypes.float, 3)
  pos = UOp.placeholder((1,), dtypes.float, 4)
  renderer = _renderer()
  sink = UOp.sink(kv, k, v, f, pos, arg=KernelInfo(f"kv_rope_{kvh}_{tok}_{dim}_{cap}_{rope}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3, 4), data_links=thread_split.DATA_LINKS)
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
  posb = (Tensor([float(pos)], dtype=dtypes.float, device=cache.device) if isinstance(pos, int)
          else Tensor.stack(Tensor(pos, device=cache.device)).cast(dtypes.float))
  call = prog.call(cache.reshape(-1).uop, k.contiguous().reshape(-1).uop, v.contiguous().reshape(-1).uop,
                   freqs.contiguous().reshape(-1).uop, posb.uop)
  return Tensor(cache.uop.after(call))


_QKV_SRC = r"""
typedef float F4 __attribute__((vector_size(16), aligned(1)));
typedef __fp16 H4 __attribute__((vector_size(8), aligned(1)));
static void qkv_rope_part(void **ctx, int unused, int group) {
  (void)unused;
  float *q_out = (float *)ctx[0];
  KV_T_ *kv = (KV_T_ *)ctx[1];
  const float *qkv = (const float *)ctx[2];
  const float *freqs = (const float *)ctx[3];
  const int pos = (int)(*(const float *)ctx[4]);
  const int lo = TOK_ * group / NTHR_, hi = TOK_ * (group + 1) / NTHR_;
  const int half = ROPE_ / 2;
  const long stride = (long)(H_ + 2 * KVH_) * D_;
  for (int t = lo; t < hi; t++) {
    const float *row = qkv + (long)t * stride;
    const float *fq = freqs + (long)(pos + t) * ROPE_;
    for (int h = 0; h < H_; h++) {
      const float *src = row + (long)h * D_;
      float *dst = q_out + ((long)h * TOK_ + t) * D_;
      for (int i = 0; i < half; i += 4) {
        const F4 c = *(const F4 *)(fq + i), s = *(const F4 *)(fq + half + i);
        const F4 a = *(const F4 *)(src + i), b = *(const F4 *)(src + half + i);
        *(F4 *)(dst + i)        = a * c - b * s;
        *(F4 *)(dst + half + i) = b * c + a * s;
      }
      for (int i = ROPE_; i < D_; i += 4) *(F4 *)(dst + i) = *(const F4 *)(src + i);
    }
    for (int kh = 0; kh < KVH_; kh++) {
      const float *ks = row + (long)(H_ + kh) * D_;
      const float *vs = row + (long)(H_ + KVH_ + kh) * D_;
      const long crow = (long)kh * CAP_ + (pos + t);
      KV_T_ *kd = kv + crow * D_;
      KV_T_ *vd = kv + (long)KVH_ * CAP_ * D_ + crow * D_;
      for (int i = 0; i < half; i += 4) {
        const F4 c = *(const F4 *)(fq + i), s = *(const F4 *)(fq + half + i);
        const F4 a = *(const F4 *)(ks + i), b = *(const F4 *)(ks + half + i);
        const F4 r0 = a * c - b * s, r1 = b * c + a * s;
        KV_STORE_(kd + i, r0);
        KV_STORE_(kd + half + i, r1);
      }
      for (int i = ROPE_; i < D_; i += 4) KV_STORE_(kd + i, *(const F4 *)(ks + i));
      for (int i = 0; i < D_; i += 4) KV_STORE_(vd + i, *(const F4 *)(vs + i));
    }
  }
}
void qkv_rope_cache(void *args) {
  void *ctx[5];
  for (int i = 0; i < 5; i++) ctx[i] = *((void **)args + i);
  if (NTHR_ > 1) {
    if (RK_DISPATCH(qkv_rope_part, ctx, NTHR_) != 0)
      for (int g = 0; g < NTHR_; g++) qkv_rope_part(ctx, 0, g);
  } else {
    qkv_rope_part(ctx, 0, 0);
  }
}
"""

_QKV_PROGRAM: dict[tuple, UOp] = {}


def _qkv_program(h: int, kvh: int, tok: int, dim: int, cap: int, rope: int, f_cap: int, fp32_kv: bool) -> UOp:
  key = (h, kvh, tok, dim, cap, rope, f_cap, fp32_kv)
  if (prog := _QKV_PROGRAM.get(key)) is not None:
    return prog
  import thread_split
  nthr = THREADS if tok >= 8 else 1
  kv_t = "float" if fp32_kv else "__fp16"
  kv_store = "*(F4 *)({p}) = ({v})" if fp32_kv else "*(H4 *)({p}) = __builtin_convertvector(({v}), H4)"
  body = (_QKV_SRC.replace("KV_STORE_(kd + i, r0)", kv_store.format(p="kd + i", v="r0"))
          .replace("KV_STORE_(kd + half + i, r1)", kv_store.format(p="kd + half + i", v="r1"))
          .replace("KV_STORE_(kd + i, *(const F4 *)(ks + i))", kv_store.format(p="kd + i", v="*(const F4 *)(ks + i)"))
          .replace("KV_STORE_(vd + i, *(const F4 *)(vs + i))", kv_store.format(p="vd + i", v="*(const F4 *)(vs + i)"))
          .replace("KV_T_", kv_t).replace("KVH_", str(kvh)).replace("H_", str(h))
          .replace("TOK_", str(tok)).replace("D_", str(dim)).replace("CAP_", str(cap))
          .replace("ROPE_", str(rope)).replace("NTHR_", str(nthr)))
  src = thread_split.POOL_PRELUDE + body
  kv_dtype = dtypes.float if fp32_kv else dtypes.half
  q_out = UOp.placeholder(((h * tok * dim),), dtypes.float, 0)
  kv = UOp.placeholder(((2 * kvh * cap * dim),), kv_dtype, 1)
  qkv = UOp.placeholder(((tok * (h + 2 * kvh) * dim),), dtypes.float, 2)
  freqs = UOp.placeholder(((f_cap * rope),), dtypes.float, 3)
  pos = UOp.placeholder((1,), dtypes.float, 4)
  renderer = _renderer()
  sink = UOp.sink(q_out, kv, qkv, freqs, pos,
                  arg=KernelInfo(f"qkv_rope_{h}_{kvh}_{tok}_{dim}_{cap}_{rope}{'_f32' if fp32_kv else ''}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0, 1), ins=(2, 3, 4),
                 data_links=thread_split.DATA_LINKS)
  prog = UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(q_out, kv, qkv, freqs, pos)),
                  UOp(Ops.SOURCE, arg=src),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(src))))
  _QKV_PROGRAM[key] = prog
  return prog


def qkv_rope_cache(cache: Tensor, qkv: Tensor, freqs_cis: Tensor, pos,
                   n_heads: int, n_kv_heads: int, head_dim: int) -> tuple[Tensor, Tensor] | None:
  """Split fused qkv, apply RoPE to Q and K, and store K/V into cache in one kernel."""
  if cache.device != "CPU" or qkv.device != "CPU": return None
  if cache.ndim != 5 or qkv.ndim != 3 or freqs_cis.ndim != 2: return None
  c, qk, fc = cache.shape, qkv.shape, freqs_cis.shape
  if not all(isinstance(x, int) for x in (*c, *qk, *fc)): return None
  if not (c[0] == 2 and c[1] == 1 and c[2] == n_kv_heads and c[4] == head_dim): return None
  if qk[0] != 1 or qk[2] != (n_heads + 2 * n_kv_heads) * head_dim: return None
  if cache.dtype not in (dtypes.half, dtypes.float) or qkv.dtype is not dtypes.float or freqs_cis.dtype is not dtypes.float:
    return None
  rope = fc[1]
  if not (0 < rope <= head_dim and rope % 8 == 0 and head_dim % 4 == 0): return None
  tok, cap, f_cap = qk[1], c[3], fc[0]
  prog = _qkv_program(n_heads, n_kv_heads, tok, head_dim, cap, rope, f_cap, cache.dtype is dtypes.float)
  q_buf = UOp.alloc((1, n_heads, tok, head_dim), dtypes.float, device=qkv.device)
  posb = (Tensor([float(pos)], dtype=dtypes.float, device=qkv.device) if isinstance(pos, int)
          else Tensor.stack(Tensor(pos, device=qkv.device)).cast(dtypes.float))
  call = prog.call(q_buf.reshape((n_heads * tok * head_dim,)), cache.reshape(-1).uop,
                   qkv.contiguous().reshape(-1).uop, freqs_cis.contiguous().reshape(-1).uop, posb.uop)
  return Tensor(q_buf.after(call)), Tensor(cache.uop.after(call)).transpose(0, 1)


if __name__ == "__main__":
  import numpy as np
  import sys
  from pathlib import Path
  # `extra/rockchip` holds `thread_split`; the kernel source imports it at compile time.
  sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
  sys.path.insert(0, str(Path(__file__).resolve().parent))
  import thread_split; thread_split.install()   # the kernel dispatches through the pool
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
