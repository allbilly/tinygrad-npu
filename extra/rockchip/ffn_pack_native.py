"""Gated activation straight from the gate/up INT8 planes into the down projection's payload.

One kernel reads a K group of the two int32 planes, dequantises, applies `gelu_tanh(gate)*up`,
takes the row max, and writes int8 codes plus a per-row fp32 scale header in the layout the fused
INT8 Linear already consumes (`header = round_up(rows*4,64)`, then `row*dep + c`). It replaces three
passes: the gate/up in-call dequantise, the graph's GELU/multiply, and the down projection's
in-call quantise.

The group offset `k0` is part of the kernel, not of the caller: the down projection's K tiles are
windows of the same activation row, so group `g` reads activation columns `[k0, k0+dep)` and writes
codes `[0, dep)` of its own payload. Reading only the first group and copying it forward produced
right-looking numbers in an earlier attempt, so `check_ffn_pack.py` exercises a non-zero `k0`.

Per-row activation scales are read from the gate/up plan's payload header (`(float*)payload[row]`),
not passed in as a scalar: every row of a prefill activation has its own max/127 scale, and the
single-scalar interface of the first attempt was only valid for a synthetic test.

Numerics: `gelu_tanh` here is algebraically the graph's `0.5x(1+tanh(...))` but rounds differently
(940,503 of 2,000,001 points differ by <=4.77e-7), so this is a numerics-changing change and its
in-model gate is relative-RMS logits <= 0.01, never a digest match.

Plane index, proven identical to the fused dequantise's:
`(col/pw)*pw*rows*4 + (col%pw)/4*rows*4 + row*4 + col%4` (SDK split-row body), or
`(col/pw)*pw*rows + row*pw + col%pw` for the part-blocked row-major body. `separate=False` means
gate and up share one plane buffer with the up half at `+half`.
"""
from __future__ import annotations

import pathlib
import sys

from dataclasses import replace

from tinygrad import Tensor, dtypes
from tinygrad.helpers import ALLOW_DEVICE_USAGE, Context
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from ffn_tail_native import _ACT, _TYPES, _DEQ, _renderer  # noqa: E402

_DQ = r"""
static inline F4 pk_dq4(const int *p, float a, const float *w) {
  F4 v = __builtin_convertvector(*(const I4 *)p, F4);
  return (v * (F4)a) * *(const F4 *)w;
}
"""


def _name(rows: int, dep: int, k0: int, half: int, pw: int, blocked: bool, separate: bool) -> str:
  return (f"ffn_pack_native_{rows}_{dep}_{k0}_{half}_{pw}"
          f"{'_sep' if separate else ''}{'_blk' if blocked else '_row'}")


def helpers() -> str:
  """Types and arithmetic shared verbatim by the standalone kernel and the in-C pack."""
  return f"{_TYPES}\n{_DEQ}\n{_ACT}\n{_DQ}"


def plane_helpers(rows: int, pw: int, blocked: bool, separate: bool, half: int) -> str:
  # The part base is `(col/pw)*pw*rows` int32 for BOTH layouts: the SDK body is handed a BYTE dst
  # (`out_dma + offset*m*4`) for a (n/4, m, 4) part of `width*m` int32, which is `offset*m` int32 -
  # `check_sdk_body.py` reads it exactly that way. A `*4` here (and in the dequantise, M522) makes
  # every column past the first part read past the plane buffer.
  inner = (f"(long)(col % {pw}) / 4 * {rows} * 4 + (long)row * 4 + (col % 4)"
           if blocked else f"(long)row * {pw} + (col % {pw})")
  ucol = 0 if separate else half
  return f"""
static inline const int *pk_plane(const int *base, int row, int col) {{
  return base + (long)(col / {pw}) * {pw} * {rows} + {inner};
}}
#define PK_G(col) pk_dq4(pk_plane(gate, row, (col)), ga, gw + (col))
#define PK_U(col) pk_dq4(pk_plane(up, row, (col) + {ucol}), ua, uw + (col) + {ucol})
"""


def loop(rows: int, dep: int, k0: int) -> str:
  """The pack loop over C locals `hdr`, `codes`, `gate`, `up`, `gs`, `us`, `gw`, `uw`.

  Emitted verbatim in both places: the standalone kernel (`_body`) and the down plan's C function
  (`npu_linear._fused_source`, which had no legal standalone form because a CPU kernel consuming a
  ROCKCHIP plane view fails `assert_all_same_devices`).
  """
  return f"""for (int row = 0; row < {rows}; row++) {{
    float ga = gs[row], ua = us[row];
    float mx = 0.0f;
    for (int c = 0; c < {dep}; c += 4) {{
      F4 v = ft_act4(PK_G({k0} + c), PK_U({k0} + c));
      for (int j = 0; j < 4; j++) {{ float a = v[j] < 0 ? -v[j] : v[j]; if (a > mx) mx = a; }}
    }}
    float sc = mx / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
    hdr[row] = sc;
    float inv = 1.0f / sc;
    for (int c = 0; c < {dep}; c += 4) {{
      F4 v = ft_act4(PK_G({k0} + c), PK_U({k0} + c)) * (F4)inv;
      for (int j = 0; j < 4; j++) {{
        float q = __builtin_nearbyintf(v[j]);
        if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
        codes[(long)row * {dep} + c + j] = (signed char)q;
      }}
    }}
  }}"""


def loop_onepass(rows: int, dep: int, k0: int, lo: str = "0", hi: str | None = None) -> str:
  """The pack loop with the activation computed ONCE into a row-local buffer.

  The shipped `loop` calls `ft_act4` twice per element (max scan, then quantise). Storing the four
  lanes in a `float act[dep]` stack array keeps the same fp32 values and the same multiply chain, so
  the codes are bitwise against `loop`; it halves the exp2 work and the plane reads.
  """
  hi = hi if hi is not None else str(rows)
  return f"""for (int row = {lo}; row < {hi}; row++) {{
    float ga = gs[row], ua = us[row];
    float act[{dep}];
    float mx = 0.0f;
    for (int c = 0; c < {dep}; c += 4) {{
      F4 v = ft_act4(PK_G({k0} + c), PK_U({k0} + c));
      act[c+0] = v[0]; act[c+1] = v[1]; act[c+2] = v[2]; act[c+3] = v[3];
      for (int j = 0; j < 4; j++) {{ float a = v[j] < 0 ? -v[j] : v[j]; if (a > mx) mx = a; }}
    }}
    float sc = mx / 127.0f; if (sc < 1e-8f) sc = 1e-8f;
    hdr[row] = sc;
    float inv = 1.0f / sc;
    for (int c = 0; c < {dep}; c += 4) {{
      for (int j = 0; j < 4; j++) {{
        float q = __builtin_nearbyintf(act[c+j] * inv);
        if (q > 127.0f) q = 127.0f; if (q < -127.0f) q = -127.0f;
        codes[(long)row * {dep} + c + j] = (signed char)q;
      }}
    }}
  }}"""


def _body(rows: int, dep: int, k0: int, half: int, pw: int, blocked: bool, separate: bool,
          a_gate: int, a_up: int) -> str:
  header = (rows * 4 + 63) // 64 * 64
  name = _name(rows, dep, k0, half, pw, blocked, separate)
  return f"""
{helpers()}
{plane_helpers(rows, pw, blocked, separate, half)}
void {name}(void **args) {{
  unsigned char *base = (unsigned char *)args[0];   /* ONE payload buffer: header then codes */
  float *hdr = (float *)base;
  signed char *codes = (signed char *)(base + {header});
  const int *gate = (const int *)args[1];
  const int *up = (const int *)args[2];
  const float *gw = (const float *)args[3];
  const float *uw = (const float *)args[4];
  /* Per-row activation scales: baked as addresses, not tensor arguments. A `from_addr` view of the
     plan's payload header arrives in this kernel as a zeroed pointer (measured: every code 0, the
     header lands on its 1e-8 floor), while the same view reads correctly from numpy. `_raw_view`
     warns about exactly that, and `ffn_tail_native` avoids it the same way. The payload buffer is
     pooled per (rows, k), so every block of a geometry shares one address and one compiled source. */
  const float *gs = (const float *){a_gate}ULL;
  const float *us = (const float *){a_up}ULL;
  {loop(rows, dep, k0)}
}}"""


def _build(o, g, u, gw, uw, rows: int, dep: int, k0: int, half: int, pw: int,
           blocked: bool, separate: bool, a_gate: int, a_up: int) -> UOp:
  src = _body(rows, dep, k0, half, pw, blocked, separate, a_gate, a_up)
  sink = UOp.sink(o, g, u, gw, uw, arg=KernelInfo(_name(rows, dep, k0, half, pw, blocked, separate)))
  info = replace(ProgramInfo.from_sink(sink, _renderer().target), outs=(0,), ins=(1, 2, 3, 4))
  return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=(o, g, u, gw, uw)),
                                        UOp(Ops.SOURCE, arg=src),
                                        UOp(Ops.BINARY, arg=_renderer().compiler.compile_cached(src))))


def from_addr(addr: int, shape: tuple[int, ...], dtype) -> Tensor:
  """A Tensor over an address the plan already owns, created here and not by the caller.

  `Tensor.from_blob` realises eagerly, which the model's @function capture forbids, so every
  address view goes through this one escape hatch (the same construction `_FusedInt8Plan._raw_view`
  uses).
  """
  with Context(ALLOW_DEVICE_USAGE=1):
    return Tensor.from_blob(addr, shape, dtype=dtype, device="CPU")


class Pack:
  """One FFN block's gate/up planes, ready to fill a down projection's payload.

  Built by `npu_linear.ffn_gateup_activation` from the plans that just ran, and consumed by the
  down projection's `packed_matmul_int8_fused(..., pack=...)`: the down call asks for its own K
  group, which keeps one pooled payload buffer sufficient (`pack` is a per-group fill, not a
  whole-activation buffer).

  `token()` is a `(rows, half)` float view over the block's plane buffer: shape and dependency
  only, never read. The down plan binds it as its activation input, which is what orders the pack
  before the submit in the captured graph; the quantise that would read it is skipped.
  """

  def __init__(self, gate_raw: Tensor, up_raw: Tensor, a_gate: int, a_up: int,
               gate_w: Tensor, up_w: Tensor, rows: int, half: int, pw: int, blocked: bool,
               separate: bool, token_addr: int, device: str = "ROCKCHIP",
               gate_plane_addr: int = 0, up_plane_addr: int = 0):
    self.gate_raw, self.up_raw = gate_raw, up_raw
    #: CPU addresses of the two int32 plane buffers, for the in-C pack (`params[13]`/`[14]`).
    self.gate_plane_addr, self.up_plane_addr = gate_plane_addr, up_plane_addr
    self.a_gate, self.a_up = a_gate, a_up
    self.gate_w, self.up_w = gate_w, up_w
    self.rows, self.half, self.pw = rows, half, pw
    self.blocked, self.separate = blocked, separate
    self._token_addr = token_addr
    #: the device the down projection's output must land on. The token is a CPU view (it is only a
    #: shape and an ordering edge), so `dense.device` would put the down's fp32 output on the host
    #: and drag the residual stream across the bus.
    self.device = device
    self._token: Tensor | None = None
    #: the gate/up plan's ROCKCHIP output, bound as the down plan's ordering dependency
    self.dep: Tensor | None = None
    self.fills: list[tuple[int, int]] = []

  def token(self) -> Tensor:
    if self._token is None:
      self._token = from_addr(self._token_addr, (self.rows, self.half), dtypes.float)
    return self._token

  #: timing ablation, set by npu_linear from its own switch: skip the kernel, return the token
  ablate = False
  #: kernels emitted (not executed: `fill` builds the graph), so an A/B can prove the mechanism
  #: ran in one arm and not the other. Emitted, not per-trial, because capture traces once.
  emitted = 0

  def fill(self, dst: int, dep: int, k0: int) -> Tensor:
    """Write one `dep`-deep group at activation column `k0` into the payload at `dst`.

    Returns the payload view the kernel wrote, ordered after it: the down projection binds it as
    its activation input, so the captured graph carries a real producer->consumer edge.
    """
    if dep % 4:
      raise ValueError(f"ffn_pack_native needs dep % 4 == 0, got {dep}")
    if Pack.ablate:
      self.fills.append((k0, dep))
      return self.token()
    Pack.emitted += 1
    header = (self.rows * 4 + 63) // 64 * 64
    out = from_addr(dst, (header + self.rows * dep,), dtypes.uint8)
    packed = out.custom_kernel(
        self.gate_raw, self.up_raw, self.gate_w, self.up_w,
        fxn=lambda o, g, u, gw, uw: _build(o, g, u, gw, uw, self.rows, dep, k0, self.half, self.pw,
                                           self.blocked, self.separate, self.a_gate, self.a_up))[0]
    self.fills.append((k0, dep))
    # `custom_kernel` already returns `out.after(the kernel)`, i.e. this payload buffer with the
    # pack as its producer. Binding that directly as the down projection's activation input is the
    # whole dependency: no extra AFTER (a second one over the same buffer is dropped, and with it
    # the kernel), and no token buffer the kernel never touches.
    return packed
