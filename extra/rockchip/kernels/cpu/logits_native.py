"""Argmax of the head's logits straight from the int32 planes: one pass, no dequantise, no concat.

The head is 11 tiles (TILE=24384 columns, vocab 248320). Today each tile dequantises its int32 planes
to float, `Tensor.cat` copies all 11 into one logits vector with an N-way select, and the argmax reads
that vector again. That is 6 MB of traffic for a result that depends on 2 MB.

The value this compares is exactly the one the dequantise produces -- `((float)raw * a) * w[column]`
under `#pragma clang fp contract(off)`, same expression and order -- so the argmax is over
bitwise-identical values. Ties take the lowest index, which is what `argmax_native` returns.

`a` is the payload's first float: every head tile quantises the same input row with the same
quantiser, so there is one value. Its address is baked into the source the way the pool's `rk_run`
address is, because the payload is a plan buffer that lives as long as the model.

Work is split over tiles so each helper scans whole contiguous tiles; the caller combines the four
(max, index) pairs with the first-maximum tie rule. When `dbg` is given the kernel also writes the
gathered logits, which is how the arithmetic is checked against the shipped path bit for bit.
"""
from __future__ import annotations

import platform
from dataclasses import replace

from tinygrad import Tensor, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

_PROGRAMS: dict[tuple, UOp] = {}
THREADS = 4


def _renderer() -> ClangRenderer:
    arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
    return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _pool_addr() -> int | None:
    try:
        import thread_split
        return thread_split.pool_address()
    except Exception:
        return None


def _scan(group: int, n: int, offsets: list[int], widths: list[int]) -> str:
    out = []
    for i in range(group, n, THREADS):
        out.append(f"""
    for (int j = 0; j < {widths[i]}; j++) {{
      float v = ((float)raw[{i}][j] * a) * wsc[{i}][j];
      if (v > best || (v == best && {offsets[i]} + j < bidx)) {{ best = v; bidx = {offsets[i]} + j; }}
      if (dbg) dbg[{offsets[i]} + j] = v;
    }}""")
    return "".join(out)


def _build(n: int, widths: tuple[int, ...], a_addr: int, addr: int) -> str:
    offsets, off = [], 0
    for w in widths:
        offsets.append(off)
        off += w
    cases = "".join(f"""
  case {g}: {{{_scan(g, n, offsets, widths)}
  }} break;""" for g in range(THREADS))
    return f"""#pragma clang fp contract(off)
typedef void lg_fn(void **, int, int);
typedef int lg_dispatch(lg_fn *, void **, int);
static void lg_part(void **ctx, int unused, int group);
/* slots: [0] idx (CALL output), [1..{n}] raw int32 planes, [{n+1}..{2*n}] weight scales,
   [{2*n+1}] dbg logits, [{2*n+2}] best[4], [{2*n+3}] gidx[4].
   No file-scope data: jit_loader gives it address 0 here, so the per-group results travel as
   buffers the same way the pool's own state does. */
void rockchip_logits_argmax(void *args) {{
  void **ctx = (void **)args;
  int *idx = (int *)ctx[0];
  float *best = (float *)ctx[{2*n+2}];
  int *gidx = (int *)ctx[{2*n+3}];
  lg_dispatch *fp = (lg_dispatch *){addr}ULL;
  if (fp(lg_part, ctx, {THREADS}) != 0) for (int g = 0; g < {THREADS}; g++) lg_part(ctx, 0, g);
  float b = best[0];
  int bi = gidx[0];
  for (int g = 1; g < {THREADS}; g++)
    if (best[g] > b || (best[g] == b && gidx[g] < bi)) {{ b = best[g]; bi = gidx[g]; }}
  *idx = bi;
}}
static void lg_part(void **ctx, int unused, int group) {{
  (void)unused;
  const int *const *raw = (const int *const *)(ctx + 1);
  const float *const *wsc = (const float *const *)(ctx + 1 + {n});
  float *dbg = (float *)ctx[{2*n+1}];
  float *best_out = (float *)ctx[{2*n+2}];
  int *gidx_out = (int *)ctx[{2*n+3}];
  const float a = *(const float *){a_addr}ULL;
  float best = -__builtin_inff();
  int bidx = 0;
  switch (group) {{{cases}
  }}
  best_out[group] = best;
  gidx_out[group] = bidx;
}}"""


def _program(n: int, widths: tuple[int, ...], a_addr: int) -> UOp:
    key = (n, widths, a_addr)
    if (prog := _PROGRAMS.get(key)) is None:
        addr = _pool_addr()
        if addr is None:
            raise RuntimeError("logits_native needs the pool registered (thread_split.install)")
        src = _build(n, widths, a_addr, addr)
        renderer = _renderer()
        idx = UOp.placeholder((1,), dtypes.int, 0)
        ins = [UOp.placeholder((w,), dtypes.float, 1 + i) for i, w in enumerate(widths)]
        ins += [UOp.placeholder((w,), dtypes.float, 1 + n + i) for i, w in enumerate(widths)]
        dbg = UOp.placeholder((sum(widths),), dtypes.float, 1 + 2 * n)
        best = UOp.placeholder((THREADS,), dtypes.float, 2 + 2 * n)
        gidx = UOp.placeholder((THREADS,), dtypes.int, 3 + 2 * n)
        sink = UOp.sink(idx, *ins, dbg, best, gidx, arg=KernelInfo(f"rockchip_logits_argmax_{n}_{sum(widths)}"))
        info = replace(ProgramInfo.from_sink(sink, renderer.target),
                       outs=(0,), ins=tuple(range(1, 3 + 2 * n)))
        _PROGRAMS[key] = prog = UOp(Ops.PROGRAM, arg=info,
                                    src=(sink, UOp(Ops.LINEAR, src=(idx, *ins, dbg, best, gidx)),
                                         UOp(Ops.SOURCE, arg=src),
                                         UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(src))))
    return prog


def supported(pieces: list[Tensor], widths: list[int]) -> bool:
    return (2 <= len(pieces) <= 16
            and all(p.ndim == 2 and p.shape[0] == 1 and p.dtype is dtypes.float and p.device == "CPU"
                    for p in pieces)
            and all(p.shape[1] == w for p, w in zip(pieces, widths)))


def argmax_tiles(pieces: list[Tensor], w_scales: list[Tensor], widths: list[int],
                 a_addr: int, dbg: Tensor | None = None) -> tuple[Tensor, Tensor, Tensor, Tensor]:
    """(index, dbg logits). Pass `dbg` to have the kernel write the values it compared."""
    if not supported(pieces, widths):
        raise ValueError(f"logits_native needs one-row float tiles, got {[p.shape for p in pieces]}")
    # `bind_on_realize=True` like the fused Linear's own output: without it the alloc is re-bound on
    # realize and the buffer the kernel wrote is not the one read back (measured: dbg all zeros while
    # the index proved the kernel had real data).
    if dbg is None:
        dbg = Tensor(UOp.alloc((sum(widths),), dtypes.float, device="CPU", bind_on_realize=True))
    best = Tensor(UOp.alloc((THREADS,), dtypes.float, device="CPU", bind_on_realize=True))
    gidx = Tensor(UOp.alloc((THREADS,), dtypes.int, device="CPU", bind_on_realize=True))
    # Build the CALL directly instead of going through `custom_kernel`: that helper maps each input
    # placeholder to the bare buffer, which drops the pieces' `after(call)` wrappers and ran the
    # argmax before the submits (measured: dbg all zeros on a cold call). Handing the CALL the input
    # uops keeps them as real dependencies, which is exactly how `_FusedInt8Plan.__call__` works.
    prog = _program(len(widths), tuple(widths), a_addr)
    out = UOp.alloc((1,), dtypes.int, device="CPU", bind_on_realize=True)
    call = prog.call(out, *(p.uop for p in pieces),
                     *(w.contiguous().uop for w in w_scales), dbg.uop, best.uop, gidx.uop)
    return Tensor(out.after(call)), dbg, best, gidx
