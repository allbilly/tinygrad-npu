"""Minimal RK3588 GEMM offload: one NPU matmul per Linear, no fused kernels.

This is the baseline path: every nn.Linear is replaced by the same generic FP16
GEMM, everything else stays on the CPU device. Layouts match ops_rockchip:
lhs (m,k) -> (k/8,m,8), weight (n,k) -> (n/16,k/32,16,32), out (n/4,m,4).

Packed weights are spread across IOMMU domains when they do not fit in one, so a
model larger than the ~4 GB per-domain IOVA window can still be loaded.
"""
from __future__ import annotations

import collections
import ctypes
import functools
import os
import pathlib
import platform
import struct
import subprocess
import tempfile
from dataclasses import dataclass, replace
from typing import Any

from tinygrad import Device, Tensor, dtypes, nn
from tinygrad.helpers import Context, Target, round_up
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.runtime.autogen import rockchip as rk
from tinygrad.runtime.ops_rockchip import _int8_padded_depth, _matmul_parts, int8_task_plan, int8_task_plan_multi
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo, UOp

# Max packed columns per weight tile. The lm_head (248320 columns) is the only layer wider than
# this, so it decides the head's tiling: 24576 gives 10 x 24576 + 2560, and 24576 is exactly 3 x 8192,
# the per-core prefill width. The reference tiles at 24384 (10 x 24384 + 4480, 8128 per core) and its
# rows measure faster on the same bytes: 15.81 vs 16.245 ms for the ten wide tiles and 0.310 vs
# 0.191 ms for the tail, i.e. 16.12 vs 16.436 ms per step for the head (`probe_replay_sites.py`).
# 24384 % 32 == 0, so the kernel accepts it.
# Head argmax straight from the int32 planes (logits_native.py): one pass instead of
# dequantise + N-way select-cat + argmax, which measured 0.164 + 0.374 + 0.084 = 0.62 ms of traffic
# (6 MB) against 2 MB for one pass. Decode-only by construction: it needs one row and one K tile.
#
# DISABLED, with the blocker identified to the last step. The kernel itself is verified: bitwise
# identical values against the shipped dequantise and the correct first-maximum index at 4, 8 and 11
# tiles standalone. Two wiring defects were found and fixed on the way -- `raw_out` returned a fresh
# allocation that nothing wrote (the NPU's planes stay in the plan's own buffer), and the plan's plane
# buffers are pooled so ten wide tiles shared one. With `private=True` and a `from_blob` view of the
# plan buffer the planes are exposed correctly (24384 of 24384 nonzero). What remains is ordering:
# the argmax kernel still reads that buffer before the eleven submits have run, i.e. the
# `UOp.after(call)` edge does not survive `from_blob` + reshape into the custom CALL. Until that is
# understood the logits path stays the default.
HEAD_FUSED_ARGMAX = os.getenv("ONPU_HEAD_ARGMAX", "1") != "0"
#: Compute a fused gate/up's gated activation straight from its int32 planes, in one kernel
#: (`extra/rockchip/ffn_tail_native.py`), instead of the fused call's fp32 dequantise followed by a
#: separate activation kernel. Bit-identical by composition; gate on `logits_sha256`.
FFN_TAIL_NATIVE = False
#: Fuse that activation with the down projection's quantise: `ffn_pack_native` writes the down
#: payload straight from the gate/up planes, which removes the gate/up dequantise, graph
#: activation, and down quantise. The verified paths preserve the fixture's logits bitwise.
#: Enabled for the 15 narrow blocks and the verified 128-row wide block below. Measured per
#: interval, not by a whole-row total: a
#: `rockchip_attn` stamp per layer (`replay_c.SITE_STAMPS`) gives each block's wall in both arms of
#: one process, and packing block 0 moves *its* interval by **+1.66/+1.67/+1.65 ms (3/3 rounds,
#: `abba-block0-stamps`)** while the other 35 intervals stay flat (median +0.01); packing block 7
#: moves interval 8 by +1.17/+1.26/+1.38 and interval 1 by -0.04 (`abba-block7-stamps`). So the
#: effect is local at 1.27-1.66 ms per narrow block, ~19-25 ms for the 15 of them.
#: The whole-arm ABBA (`abba-pack4-guardfix`) reads -45.9 ms, but that arm's off configuration was
#: 13 ms slower than the same configuration in three other runs (550.0 against 537.3-546.4), so its
#: magnitude is session-inflated even though its ratio held 3/3 (M615).
#: Gates, all runs: logits **bitwise** `ab0fd5e8` on 262144 values, `max_abs_diff 0.0`, 297 submits
#: / 1302 tasks in both arms, device unchanged (239.54 vs 239.62 in the whole-arm run).
FFN_PACK_NATIVE = True

# Ablation only, same contract as SKIP_QZ/SKIP_SYNCS: runs the model with the gate/up dequantise,
# the GELU, the multiply and the down quantise all removed but with the pack's kernel *also*
# skipped, so the down submits read a stale payload and every number is garbage. It measures the
# ceiling the pack could ever win (the reroute), separately from what the pack itself costs.
PACK_ABLATE = False
# Wide blocks that run the pack, as zero-based block indices. A tuple, not a range: each block is
# added only after its own gate, and the ABBA adds one at a time so the paired delta is that block.
# The checkpoint's `feed_forward_length` is 6144 for blocks 0-14 and 12288 for 15-34, so these are
# exactly the two-plane blocks. Measured one at a time, then all together:
# block 16 (ordered L16): 15.88 -> 13.13 ms; block 15: 2.41; block 17: 2.52;
# blocks 18-34: +1.73..+2.24 each (`abba-allwide-additive`, 17 intervals, bitwise logits).
# An arm whose host path is slower shifts every interval, so a block's own effect is its interval
# delta minus the median of the intervals it does not touch (`extra/rockchip/interval_delta.py`);
# that offset varied +1.58, -0.01 and -0.66 across three runs at equal device time, i.e. arm noise.
FFN_PACK_SEPARATE = True
PACK_SEPARATE_LAYERS: tuple[int, ...] = tuple(range(15, 35))
# Gemma4 wide FFN experiment: keep the two FP32 projections and fuse their GELU into down quantise.
FFN_GELU_QUANT = False
# Re-measured on the SDK-body tree (its first verdict predated it): still a loss, and its SDK plane
# read is not exact. Prefill 532.7 vs 503.9 ms at 66.5-68.4 C, while the in-call dequantise fell
# 43.6 -> 15.6 ms - the pack it adds costs more than the fp32 write it removes. `logits_sha256_16`
# was b5edb7d72c08614b against the control's f3f19fe5f828f827, so `blocked` in ffn_tail_native's
# ft_plane (the DPU (n/4,m,4) index) is NOT yet exact either. Do not enable without fixing that.
#: Row-split the m=128 prefill tile into 64+64 even when k <= 2048. The task-height axis, not the
#: column width (PREFILL_TILE_W=6144 was measured 21% worse). Experiment for gemma4-e2b's
#: 12288x1536 shape, which runs at 1.9 TFLOP/s against a 6 TOPS recipe.
# REFUTED and left enabled by mistake (M384: gemma4 prefill 561 -> 601 ms, submit 270 -> 283). Off, which is
# what the certified prefill reports were measured under: 453 tasks for 121 submits instead of 741 (M433).
FORCE_MROWS64 = False
#: One submit for all head column tiles instead of one per tile. The plan chains every 24384-wide
#: group with `col_wdma` (each group is its own packed matrix), writes the raw planes into one
#: buffer at disjoint column ranges (`n_merged` = 151936), and the argmax reads seven slices of it.
#: Numerics unchanged: same per-row quantise, same per-tile GEMM, same `((float)raw * a) * w`.
HEAD_CHAIN = True
TILE = 24384
K_TILE = 4096  # max K per matmul call (CBUF limit)
# Ablation only: drop every K-wall tile after the first, so a decode step can be timed WITHOUT that
# submit. The numbers are wrong by construction; the wall and the submit count are not. This measures
# what a chained K merge could return before any emitter work is done.
K_TILE_SKIP_SECOND = False

# Phi3-3.8B prefill. Its GEMMs are k=3072, which the recipe refuses at m=128, so a 128-token pass
# ran as two m=64 passes (measured 148.85 + 128.32 + 113.16 ms of a 824.91 ms prefill against the
# reference's 748.45). 3072 splits symmetrically into two 1536-deep tiles, and `_fused_split_pair`
# already sums two int32 planes before one dequantise with a shared per-row scale, which its own
# docstring proves bit-identical. Both halves are <= 2048, so m=128 becomes legal and the payload
# stride stays 3072 - no padding, no extra buffer. Gated on depth==3072, which only Phi3 has here
# (2B 2048/4096, 4B 2560/4096/9216, 0.8B 1024/2048, Qwen3-VL 2048/4096, Gemma2 2304/9216).
# MEASURED AND REJECTED: prefill 824.9 -> 924.8 ms. The rows became m=128 at k=1536, which runs at
# 0.37 TOPS (6.45 ms per 2.4 GMAC call) against 0.52 TOPS for the m=64 full-k=3072 call (4.65 ms), and
# the call count doubles, so the split loses on both counts. The recipe's m<=64 above k=2048 is not
# the limiter here; k=3072 at m=64 is simply the faster shape.
PHI3_HALF_SPLIT = False

# Bytes of packed weights per IOMMU domain. The driver gives each domain an
# aperture of exactly 4 GiB (rknpu_iommu.c: dma_limit = 1ULL << 32), but this
# budget counts weights only: command buffers, activation buffers and
# allocator-retained frees are not in the sum. 3.906 GiB was tried and reverted —
# it bought nothing measurable (Qwen3.5 2B 2.09/3.05 vs 2.05/3.04 tok/s) and one
# Gemma2 2B run ended in a board reboot. Measured: 3.76 GB of packed weights fits
# in one domain and 5.23 GB does not. 3 GiB matches the reference's default.
DOMAIN_BUDGET = 3 << 30


class _Domains:
    """Assign each Linear's packed weights to an IOMMU domain, in walk order.

    Walk order is block order, so a block's weights share a domain unless that
    block straddles a budget boundary, and the NPU switches domain a few times
    per token instead of once per Linear.
    """

    def __init__(self) -> None:
        self.used: list[int] = [0]

    def place(self, nbytes: int) -> str:
        if nbytes > DOMAIN_BUDGET:
            raise MemoryError(f"Linear of {nbytes} bytes exceeds the {DOMAIN_BUDGET}-byte domain budget")
        if self.used[-1] + nbytes > DOMAIN_BUDGET:
            if len(self.used) >= 16:
                raise MemoryError("16 NPU IOMMU domains exhausted")
            self.used.append(0)
        self.used[-1] += nbytes
        return "ROCKCHIP" if len(self.used) == 1 else f"ROCKCHIP:{len(self.used) - 1}"


# One allocator per process: the IOVA window belongs to the driver domain, so a
# second model must not start booking domain 0 from zero again.
_DOMAINS = _Domains()


def quantize_rows(x: Tensor) -> tuple[Tensor, Tensor]:
    """Symmetric per-row int8 quantization: x ~ codes * scales[:, None], codes in [-127, 127]."""
    scale = (x.float().abs().max(axis=-1, keepdim=True) / 127.0).maximum(1e-8)
    return (x.float() / scale).round().maximum(-127).minimum(127).cast(dtypes.int8), scale.reshape(-1)


def pack_weight_int8(weight: Tensor, device: str) -> tuple[Tensor, Tensor]:
    """INT8 weights in the CNA layout (n/32, k/32, 32, 32) plus one fp32 scale per output row."""
    n, k = weight.shape
    n, k = round_up(n, 32), round_up(k, 32)
    padded = weight.pad(((0, n - weight.shape[0]), (0, k - weight.shape[1])))
    codes, scales = quantize_rows(padded)
    return codes.reshape(n // 32, 32, k // 32, 32).permute(0, 2, 1, 3).contiguous().to(device), scales


def pack_weight_int8_ktiles(weight: Tensor, device: str, ktile: int = 2048):
    """Full-depth quantisation, sliced into `ktile`-deep CNA tiles sharing ONE per-row scale.

    The scale comes from the whole row before slicing, so the codes are the ones the single tile
    would have had. Proven at kernel level: two 2048-deep raw planes at offsets 0/2048, summed in
    int32 and dequantised once, equal the single 4096-deep tile exactly (max int diff 0,
    max|diff| 0). The naive per-tile version differs by 0.233 because each half takes its own max.
    """
    n, k = weight.shape
    codes, scales = quantize_rows(weight)
    tiles = []
    for k0 in range(0, k, ktile):
        kk = min(ktile, k - k0)
        c = codes[:, k0:k0 + kk]
        tiles.append((k0, c.reshape(n // 32, 32, kk // 32, 32).permute(0, 2, 1, 3).contiguous().to(device), scales))
    return tiles


_QUANTIZE_SOURCE = '''
static void part(unsigned char *raw, const float *input, int begin, int end,
                 int depth, int padded, int header) {
  float *scales = (float*)raw;
  signed char *output = (signed char*)(raw + header);
  for (int row = begin; row < end; row++) {
    const float *x = input + (long)row*depth;
    float largest = 0.0f;
    for (int i = 0; i < depth; i++) { float a = x[i] < 0.0f ? -x[i] : x[i]; if (a > largest) largest = a; }
    float scale = largest / 127.0f;
    if (scale < 1e-8f) scale = 1e-8f;
    scales[row] = scale;
    float inv = 1.0f / scale;
    signed char *o = output + (long)row*padded;
    for (int i = 0; i < depth; i++) {
      float q = __builtin_nearbyintf(x[i]*inv);
      if (q > 127.0f) q = 127.0f;
      if (q < -127.0f) q = -127.0f;
      o[i] = (signed char)q;
    }
    for (int i = depth; i < padded; i++) o[i] = 0;
  }
}
'''


def _cpu_renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


# fp16 twin of `qz_row`. GDN's four projections per block are handed fp16 activations, and converting
# them to fp32 first costs a kernel per call -- 96 per decode token, measured 5.3 ms of CPU. Reading the
# half buffer directly removes both that kernel and half the bytes: `(float)h` is exact, so the max, the
# scale, the `1.0f/scale` multiply, the round-to-nearest-even and the clamp are identical to the fp32
# path on the same values. That is what keeps the codes bit-identical to `packed_matmul_int8`'s
# `x.float()` (verified by `parity_shapes.py`, which now runs every case in both dtypes).
_QZ_HALF_HELPER = r"""
#if defined(__aarch64__)
#include <arm_neon.h>
static void qz_row_h(const __fp16 *xr, int depth, int k, signed char *o, float *scale_out) {
  float32x4_t vmax = vdupq_n_f32(0.0f);
  const float32x4_t zero = vdupq_n_f32(0.0f);
  int i = 0;
  for (; i + 4 <= depth; i += 4) {
    float32x4_t a = vabsq_f32(vcvt_f32_f16(vld1_f16(xr + i)));
    /* NaN handling must match qz_row exactly: drop a NaN lane instead of propagating it. */
    a = vbslq_f32(vmvnq_u32(vceqq_f32(a, a)), zero, a);
    vmax = vmaxq_f32(vmax, a);
  }
  float largest = vmaxvq_f32(vmax);
  for (; i < depth; i++) { float a = (float)xr[i]; a = a < 0.0f ? -a : a; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  const float32x4_t vinv = vdupq_n_f32(1.0f / scale);
  const int32x4_t lo = vdupq_n_s32(-127), hi = vdupq_n_s32(127);
  i = 0;
  for (; i + 4 <= depth; i += 4) {
    int32x4_t q = vcvtnq_s32_f32(vmulq_f32(vcvt_f32_f16(vld1_f16(xr + i)), vinv));
    q = vminq_s32(vmaxq_s32(q, lo), hi);
    int16x4_t n = vmovn_s32(q);
    int8x8_t b = vmovn_s16(vcombine_s16(n, n));
    int32_t packed = vget_lane_s32(vreinterpret_s32_s8(b), 0);
    __builtin_memcpy(o + i, &packed, 4);
  }
  for (; i < depth; i++) {
    float q = __builtin_nearbyintf((float)xr[i] * (1.0f / scale));
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int j = depth; j < k; j++) o[j] = 0;
}
#else
static void qz_row_h(const __fp16 *xr, int depth, int k, signed char *o, float *scale_out) {
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) { float a = (float)xr[i]; a = a < 0.0f ? -a : a; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < depth; i++) {
    float q = __builtin_nearbyintf((float)xr[i] * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int i = depth; i < k; i++) o[i] = 0;
}
#endif
"""


def _quantize_source(rows: int, depth: int, padded: int, header: int) -> str:
  """`part` plus the entry point. The CPU kernel ABI is one packed argument buffer
  (ClangRenderer.packed_args), so the entry takes `void *args` and holds only the two buffer
  addresses; the geometry is baked in, the way the INT8 matmul bakes it into its descriptor."""
  return _QUANTIZE_SOURCE + f'''
void rockchip_quantize(unsigned char *args) {{
  part(*(unsigned char**)args, *((const float**)args + 1), 0, {rows}, {depth}, {padded}, {header});
}}
'''


def _build_quantize_program(rows: int, depth: int, padded: int, header: int) -> UOp:
  """One kernel for the whole activation payload: per-row max, scale into the header, int8 codes."""
  source = _quantize_source(rows, depth, padded, header)
  out = UOp.placeholder((header + rows * padded,), dtypes.uint8, 0)
  inp = UOp.placeholder((rows, depth), dtypes.float, 1)
  sink = UOp.sink(out, inp, arg=KernelInfo(f"rockchip_quantize_{rows}_{depth}_{padded}"))
  renderer = _cpu_renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1,))
  return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=(out, inp)),
             UOp(Ops.SOURCE, arg=source),
             UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(source))))


# One PROGRAM per geometry, reused for every call. Placeholders rather than buffers make it
# call-agnostic; this is what to_program_cache does for generated kernels. Rebuilding it cost
# 0.071 ms per call and this runs 323 times per decode token.
_QUANTIZE_PROGRAMS: dict[tuple[int, int, int, int], UOp] = {}


def _quantize_program(rows: int, depth: int, padded: int, header: int) -> UOp:
  if (prog := _QUANTIZE_PROGRAMS.get(key := (rows, depth, padded, header))) is None:
    _QUANTIZE_PROGRAMS[key] = prog = _build_quantize_program(rows, depth, padded, header)
  return prog


def int8_payload(x: Tensor, device: str) -> tuple[Tensor, Tensor]:
    """Activation payload in one kernel: fp32 per-row scales in a 64-aligned header, then int8 codes."""
    rows, depth = x.shape
    padded = _int8_padded_depth(depth)
    header = round_up(rows * 4, 64)
    buf = Tensor.empty(header + rows * padded, device="CPU", dtype=dtypes.uint8)
    buf = buf.custom_kernel(x.float().contiguous(),
                            fxn=lambda o, a: _quantize_program(rows, depth, padded, header))[0]
    scales = buf[:rows * 4].bitcast(dtypes.float)
    return buf.to(device), scales


def _matmul_int8(out: UOp, lhs: UOp, rhs: UOp, m: int, n: int, k: int, cores: int, column_offset: int) -> UOp:
    sink = UOp.sink(out, lhs, rhs, arg=KernelInfo(f"rockchip_int8_{m}_{n}_{k}"))
    info = replace(ProgramInfo.from_sink(sink, Target("ROCKCHIP")), outs=(0,), ins=(1, 2))
    return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=(out, lhs, rhs)),
               UOp(Ops.SOURCE, arg=f"Rockchip INT8 {m}x{k}x{n}"),
               UOp(Ops.BINARY, arg=struct.pack("<8I", m, n, k, cores, column_offset * k,
                                               round_up(m * 4, 64), 0, 1))))


def _dequant_source(m: int, n: int, parts: tuple[tuple[int, int], ...], scale_offset: int) -> str:
  """The whole tail as one kernel: plane scatter, int32 -> fp32, both multiplies.

  `parts` is baked in as straight-line code. The CPU kernel ABI is one packed argument
  buffer (ClangRenderer.packed_args), so the entry takes `void *args` and unpacks the four
  buffer addresses itself; the geometry cannot ride through the call because `_states`
  rejects Ops.CONST args. The entry is the only function in the object, so it sits at
  offset 0, which is where CPUProgram jumps.

  `scale_offset` is the output-column offset of this call inside the packed weight tile. It
  was missing: the tail read `w_scale[offset + j]`, i.e. the scales of the first `n` output
  rows, so any call with `column_offset != 0` dequantized with the wrong per-row scale. That
  is reachable at m>1, where the 24576-wide chunk is split into two 12288-wide slices.

  `#pragma clang fp contract(off)` is required: clang defaults to -ffp-contract=on, which
  fuses `t*w` into an fmla and rounds once where the unfused chain rounds twice. The
  unfused path this replaces rounds twice, so the fused kernel must too.
  """
  planes = "".join(f'''
  for (int row = 0; row < {m}; row++) {{
    const int *src = raw + {offset * m} + (long)row*{width};
    float *dst = out + (long)row*{n} + {offset};
    float a = a_scale[row];
    for (int j = 0; j < {width}; j++) dst[j] = (float)src[j] * a * w_scale[{scale_offset + offset} + j];
  }}''' for offset, width in parts)
  return f'''#pragma clang fp contract(off)
void rockchip_dequantize(void *args) {{
  float *out = *((float **)args);
  const int *raw = *((const int**)args + 1);
  const float *a_scale = *((const float**)args + 2);
  const float *w_scale = *((const float**)args + 3);{planes}
}}
'''


def _build_dequant_program(m: int, n: int, parts: tuple[tuple[int, int], ...], scale_offset: int) -> UOp:
  """One kernel for the whole tail, so the scatter never materializes a second buffer."""
  source = _dequant_source(m, n, parts, scale_offset)
  name = "_".join(f"{offset}-{width}" for offset, width in parts)
  out = UOp.placeholder((m * n,), dtypes.float, 0)
  raw = UOp.placeholder((m * n,), dtypes.int32, 1)
  a_scale = UOp.placeholder((m,), dtypes.float, 2)
  w_scale = UOp.placeholder((n,), dtypes.float, 3)
  sink = UOp.sink(out, raw, a_scale, w_scale, arg=KernelInfo(f"rockchip_dequant_{m}_{n}_{name}_{scale_offset}"))
  renderer = _cpu_renderer()
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3))
  return UOp(Ops.PROGRAM, arg=info, src=(sink, UOp(Ops.LINEAR, src=(out, raw, a_scale, w_scale)),
             UOp(Ops.SOURCE, arg=source),
             UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(source))))


# One PROGRAM per geometry, reused for every call. The UOp is immutable and its params are
# bound to the call's buffers at schedule time, so this is what to_program_cache does for
# generated kernels. Rebuilding it costs 0.26 ms per call (four UOp.placeholder calls
# dominate) and this tail runs 323 times per decode token.
_DEQUANT_PROGRAMS: dict[tuple[int, int, tuple[tuple[int, int], ...], int], UOp] = {}


def _dequant_program(m: int, n: int, parts: tuple[tuple[int, int], ...], scale_offset: int) -> UOp:
  if (prog := _DEQUANT_PROGRAMS.get(key := (m, n, parts, scale_offset))) is None:
    _DEQUANT_PROGRAMS[key] = prog = _build_dequant_program(m, n, parts, scale_offset)
  return prog


def _dequantize(host: Tensor, a_scale: Tensor, w_scale: Tensor, m: int, n: int,
                parts: tuple[tuple[int, int], ...], scale_offset: int = 0) -> Tensor:
  """Scatter the per-core int32 planes into (m, n) fp32 and apply both scales, in one kernel.

  Bit-exact with the unfused `Tensor.cat` + `.float()` + two multiplies: same values, same
  left-to-right order, no contraction. Measured in profile_int8.py over the 4B's four
  projection shapes at m=1 and m=64: the tail was 0.571-0.719 ms unfused (0.146-0.284 for
  the cat, 0.405-0.435 for the two multiplies) and is 0.318-0.328 ms fused, which takes
  the whole call from 1.638-1.886 ms to 1.278-1.301 ms. The tail is fixed per call, not
  per element, so the saving does not shrink with m.
  """
  if w_scale.shape[0] < scale_offset + n:
    raise ValueError(f"w_scale has {w_scale.shape[0]} entries but the output is {n} wide at offset {scale_offset}")
  out = Tensor.empty(m * n, device=host.device, dtype=dtypes.float)
  return out.custom_kernel(host, a_scale, w_scale, fxn=lambda o, r, a, w: _dequant_program(m, n, parts, scale_offset))[0] \
      .reshape(m, n)


def packed_matmul_int8(x: Tensor, weight: Tensor, w_scale: Tensor, columns: int, device: str,
                       cores: int = 3, column_offset: int = 0) -> Tensor:
    """One INT8 matmul. Each core writes a dense (m, part) plane; one CPU kernel scatters them."""
    m, original_k = x.shape
    k = weight.shape[1] * 32
    n = round_up(columns, 32)
    # The INT8 register recipe tops out at m=64 once K exceeds 2048 (CBUF banks). The fused path
    # used to hide this split; the raw path has to do it here so 128-row prefill runs.
    row_tile = 128 if k <= 2048 else 64
    if m > row_tile:
        pieces = [packed_matmul_int8(x[r0:r0 + row_tile], weight, w_scale, columns, device, cores, column_offset)
                  for r0 in range(0, m, row_tile)]
        return pieces[0].cat(*pieces[1:], dim=0)
    # The pad is a no-op at the Tensor level when K already matches, but the call itself
    # costs 0.056 ms and this runs 323 times per token. _int8_padded_depth zero-fills the
    # tail inside the quantize kernel, so the only real padding needed is a ragged K tile.
    payload, a_scale = int8_payload(x if original_k == k else x.pad(((0, 0), (0, k - original_k))), device)
    out = Tensor.empty(m * n, device=device, dtype=dtypes.int32)
    out = out.custom_kernel(payload, weight, fxn=lambda o, a, w: _matmul_int8(o, a, w, m, n, k, cores, column_offset))[0]
    # The NPU device has no renderer, so the tail runs on the host, not on ROCKCHIP.
    return _dequantize(out.to(x.device), a_scale, w_scale, m, n,
                       _matmul_parts(m, n, k, cores, int8=True), column_offset)


# ---- fused INT8 Linear: quantize, submit and dequantize in one C function ---------------
#
# A decode Linear costs 1.55 ms of host time spread over six tinygrad launches (pad,
# quantize, h2d, alloc, submit, d2h, dequant). The arithmetic is ~2.5 us of quantize and
# 13-22 us of dequantize; the rest is launch overhead. The function below replaces all six
# with one CALL whose body writes the int8 payload straight into an NPU mapping, issues both
# ioctls itself, and reads the int32 planes straight back out of the other mapping, so no
# host<->device copy survives either.

# The source is compiled freestanding (-nostdlib), so libc is declared extern and resolved by
# the JIT loader against the libraries the process already has. Baking the address instead, as
# the reference replay does, would make the source depend on the ASLR slide and cost a clang
# invocation per model load.


def _drm_request(nr: int, size: int) -> int:
    """_IOWR('d', nr, struct) with the payload size in the argument-size field."""
    return (3 << 30) | (size << 16) | (ord("d") << 8) | nr


_SUBMIT_REQUEST = _drm_request(0x41, ctypes.sizeof(rk.struct_rknpu_submit))

_ROCKET_SHIM = None

def _rocket_shim():
  """Host bridge that turns the fused wrapper's vendor submit/sync into rocket ioctls."""
  global _ROCKET_SHIM
  if _ROCKET_SHIM is None:
    src = pathlib.Path(__file__).resolve().parents[2] / "rocket_shim.c"
    so = pathlib.Path(tempfile.gettempdir()) / "opencode" / "librk_fused_shim.so"
    so.parent.mkdir(parents=True, exist_ok=True)
    if not so.exists() or so.stat().st_mtime < src.stat().st_mtime:
      subprocess.run(["cc", "-O2", "-shared", "-fPIC", str(src), "-o", str(so)], check=True)
    _ROCKET_SHIM = ctypes.CDLL(str(so), mode=getattr(ctypes, "RTLD_GLOBAL", 0))
  return _ROCKET_SHIM
_SYNC_REQUEST = _drm_request(0x45, ctypes.sizeof(rk.struct_rknpu_mem_sync))


@functools.cache
def _native_cache_addrs() -> tuple[int, int] | None:
  """Addresses of the probed EL0 cache helpers, or None when the probe refuses.

  The probe runs a child process (disabled EL0 maintenance raises SIGILL), so it happens once per
  process and only when `SYNC_NATIVE` asks for it.
  """
  try:
    from tinygrad.llm.kernels.rockchip_cache import cache_cleaner, cache_invalidator
    return (ctypes.cast(cache_cleaner(), ctypes.c_void_p).value,
            ctypes.cast(cache_invalidator(), ctypes.c_void_p).value)
  except Exception:
    return None

# u64 slots in the per-plan parameter block: payload, int32 planes, w_scale, status word,
# task array, payload obj_addr, planes obj_addr, drm fd, device counter block.
_PARAMS = 27   # 9 = skip_quantise, 10 = split task address, 11/12 = probe dumps,
               # 13..18 = in-C FFN pack: gate plane, up plane, gate scales, up scales,
               # gate weight scales, up weight scales


@dataclass(frozen=True)
class _FusedKey:
    """Everything the fused C function bakes in: geometry and submit fields, no addresses.

    `_states` rejects Ops.CONST arguments, so no scalar can ride through the call; domain, core
    mask, subcores, request words and the whole geometry are literals. Buffer addresses and the
    drm fd deliberately are *not*: they arrive in a parameter block, so the generated source is
    identical for every Linear of the same shape and the on-disk compile cache hits across
    processes. Baking them would make every plan a unique source, i.e. 500 clang invocations
    per model load instead of ~16.
    """
    m: int
    n: int
    k: int
    depth_in: int
    header: int
    row_stride: int
    row_offset: int
    k_offset: int
    column_offset: int
    parts: tuple[tuple[int, int], ...]
    payload_size: int
    out_size: int
    domain: int
    core_mask: int
    subcores: tuple[int, ...]
    tasks: int
    m_rows: int = 0
    # SDK split-row body: blocked lhs, 6-task chain, DPU (n/4, m, 4) output (SDK_PREFILL).
    sdk: bool = False
    # FFN tail: stop after the int32 planes so one pack kernel can consume gate and up
    # together. Default False keeps every existing published number on the same path.
    raw_out: bool = False
    # The activation's dtype, because `rockchip_linear` dereferences it with a concrete pointer type.
    # GDN hands four projections per block fp16 (model.py:785) while the FFN and output get fp32, so a
    # plan must never be shared across the two (mistake.md M99). Reading the half buffer directly is
    # not an optimisation detail: a fp32 cast kernel per call cost 5.3 ms of the decode token.
    in_half: bool = False
    # The dequantise's output dtype. `OUT_HALF` sets this for the wide gate/up family only: the
    # activation and the down quantise then read half the bytes. It is part of the key because the
    # generated store differs, so a plan is never shared between the two dtypes (M99's rule).
    out_half: bool = False
    # Payload row stride, 0 meaning `k`. It differs only for the shared-scale K split: one
    # full-depth quantisation (one row scale) feeds two `k`-deep submits reading windows of it.
    payload_stride: int = 0
    # Adjacent int32 plane slots the plan may write into (a split pair needs two).
    plane_slots: int = 0
    k2: int = 0
    # Second-submit depth, 0 = single submit. Both submits and the summed dequant are emitted by
    # the same C function, so this stays one PROGRAM.
    split_k: int = 0
    # Probe-only: copy the dequantised output to params[11] and the input floats read by the
    # quantise to params[12].
    dump: bool = False
    in_dump: bool = False
    # Merged column tiles: `(dst_col, weight_col, parts)` per tile, empty for a single tile. `n` is the
    # merged width, so every dequantise loop's row stride is already right; the per-tile parts are the
    # ones `int8_task_plan_multi` actually emitted, so the dequantise cannot disagree with the submits.
    cols: tuple = ()
    # Fuse `out + residual` into the dequantise (a 4th program input). The residual is the block's
    # stream; adding it here deletes a separate 5-stream pass (`E_65536_4` is 4.9 ms of TinyLlama's
    # prefill). Same two fp32 operations in the same order, so it is bitwise.
    residual: bool = False
    # Consume the activation BEFORE its rmsnorm: the quantise applies `(x*rms)*w` on the fly, so the
    # graph can skip attn_norm/ffn_norm and its `E_256_4` pass (the reference's ONPU_NORM_QUANT).
    # params[11] = fp16 weight, params[12] = one fp32 rms multiplier per row, written by the graph's
    # r_256_4 reduce. Both slots are probe-only today, so the params array stays 13 entries and no
    # allocation moves (M150). With norm=False the emitted source is unchanged byte for byte.
    norm: bool = False
    # In-C FFN pack: `(rows, half, pw, blocked, separate)` reads the gate/up planes from params
    # 13..18 and writes this plan's own payload, replacing the activation quantise. Geometry only, so
    # every block of a shape shares one source; the addresses ride in the plan's parameter block.
    pack: tuple | None = None
    gelu_up: bool = False


# Vectorised INT8 row quantisation for the fused Linear. The scalar loop it replaces measured
# 0.831 ms for m=128 x depth 2560 and 3.247 ms for depth 9728, and it is paid once per Linear per
# prefill -- roughly 8.2 ms/layer, ~0.3 s over the model, which is half of the 0.62 s that the
# generated `rockchip_linear` spends outside the NPU submit.
#
# The codes must be BIT-IDENTICAL to the scalar path or every published number changes, so the
# rounding has to be round-half-to-even: `vcvtnq_s32_f32` is FRINTN, the same rounding
# `__builtin_nearbyintf` uses. Verified over 42 cases (depth 2560/9728/2559/31/4/1/130, half of
# them constructed to land exactly on .5/127 ties): 0 codes differing, 0 scales differing.
# Measured 3.02x (depth 2560) and 3.06x (depth 9728).
_QZ_HELPER = r"""
/* Scalar twin of `qz_row` that normalises first: same max scan, same `x * (1/scale)`, same
   `__builtin_nearbyintf` and the same +-127 clamp.
   The rms multiplier is computed HERE, from the activation, not passed in as a tensor: a CPU
   program reads its tensor arguments through a pointer slot, and a tensor produced inside the
   capture is not ordered against that read - the FFN's denominator depends on the attention
   submits, so a passed-in value raced them and read stale memory (mistake.md M391). Computing it
   from `xr` makes the plan depend on nothing but `x`, which IS a scheduled kernel input, and it
   also deletes the graph's own reduce + rsqrt passes.
   params[11] is the fp16 rmsnorm weight, params[12] carries `eps` as its low 32 bits. */
/* SDK prefill layout: the int8 activation lands as (k/16, rows, 16) - sixteen consecutive
   k-values contiguous, interleaved across rows by 16-block - the device's native lhs order,
   instead of the row-major (rows, k) qz_row_n produces. Same arithmetic, same scales; only the
   byte order differs. Selected via qzfn when SDK_PREFILL_PACK is true (default off), so this is
   dead code on the shipped path. The tail zeroes its OWN slots - a row-major tail would land on
   other rows' activations under this layout. */
static void qz_row_n_pack(const float *xr, int depth, int k, signed char *o, float *scale_out,
                          const __fp16 *w, float eps, int r, int rows) {
  float ss = 0.0f;
  for (int i = 0; i < depth; i++) ss += xr[i] * xr[i];
  const float rms = 1.0f / __builtin_sqrtf(ss / (float)depth + eps);
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float a = v < 0.0f ? -v : v;
    if (a > largest) largest = a;
  }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < k; i++) o[((i/16)*rows + r)*16 + i%16] = 0;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float q = __builtin_nearbyintf(v * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[((i/16)*rows + r)*16 + i%16] = (signed char)q;
  }
}

static void qz_row_n(const float *xr, int depth, int k, signed char *o, float *scale_out,
                     const __fp16 *w, float eps) {
  float ss = 0.0f;
  for (int i = 0; i < depth; i++) ss += xr[i] * xr[i];
  const float rms = 1.0f / __builtin_sqrtf(ss / (float)depth + eps);
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float a = v < 0.0f ? -v : v;
    if (a > largest) largest = a;
  }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] * rms) * (float)w[i];
    float q = __builtin_nearbyintf(v * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int i = depth; i < k; i++) o[i] = 0;
}
/* Blocked twin of `qz_row` for the SDK body: element (r, c) lands at
   `((c/16)*rows + r)*16 + c%16` instead of `r*k + c`. Same max scan, same 1/scale, same
   round-to-nearest-even and +-127 clamp, so the codes and scales are bit-identical; only the
   byte order differs. `qz_row` is per-row and cannot express this, which is why the SDK packing
   needed `r`/`rows` parameters (M488). */
#if defined(__aarch64__)
#include <arm_neon.h>
#endif
static void qz_row_pack(const float *xr, int depth, int k, signed char *o, float *scale_out,
                        int r, int rows) {
  float largest = 0.0f;
#if defined(__aarch64__)
  /* Absolute IEEE float bits order by magnitude as unsigned integers. NaNs sort above
     infinity, so an exceptional row can fall back to the NaN-ignoring scalar scan. */
  uint32x4_t vmax = vdupq_n_u32(0), vmax1 = vmax, vmax2 = vmax, vmax3 = vmax;
  int i = 0;
  for (; i + 16 <= depth; i += 16) {
    vmax = vmaxq_u32(vmax, vreinterpretq_u32_f32(vabsq_f32(vld1q_f32(xr + i))));
    vmax1 = vmaxq_u32(vmax1, vreinterpretq_u32_f32(vabsq_f32(vld1q_f32(xr + i + 4))));
    vmax2 = vmaxq_u32(vmax2, vreinterpretq_u32_f32(vabsq_f32(vld1q_f32(xr + i + 8))));
    vmax3 = vmaxq_u32(vmax3, vreinterpretq_u32_f32(vabsq_f32(vld1q_f32(xr + i + 12))));
  }
  unsigned bits = vmaxvq_u32(vmaxq_u32(vmaxq_u32(vmax, vmax1), vmaxq_u32(vmax2, vmax3)));
  if (bits > 0x7f800000u) i = 0;
  else __builtin_memcpy(&largest, &bits, sizeof(largest));
  for (; i < depth; i++) { float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > largest) largest = a; }
#else
  for (int i = 0; i < depth; i++) { float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > largest) largest = a; }
#endif
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  const float inv = 1.0f / scale;
  for (int c = 0; c < k; c += 16) {
    signed char *b = o + ((long)(c / 16) * rows + r) * 16;
#if defined(__aarch64__)
    const float32x4_t vinv = vdupq_n_f32(inv);
    const int32x4_t lo = vdupq_n_s32(-127), hi = vdupq_n_s32(127);
    if (c + 16 <= depth) {
      int16x4_t halves[4];
      for (int g = 0; g < 4; g++) {
        int32x4_t q = vcvtnq_s32_f32(vmulq_f32(vld1q_f32(xr + c + 4*g), vinv));
        halves[g] = vmovn_s32(vminq_s32(vmaxq_s32(q, lo), hi));
      }
      int8x8_t low = vmovn_s16(vcombine_s16(halves[0], halves[1]));
      int8x8_t high = vmovn_s16(vcombine_s16(halves[2], halves[3]));
      vst1q_s8(b, vcombine_s8(low, high));
      continue;
    }
    int j = 0;
    for (; j + 4 <= 16 && c + j + 4 <= depth; j += 4) {
      int32x4_t q = vcvtnq_s32_f32(vmulq_f32(vld1q_f32(xr + c + j), vinv));
      q = vminq_s32(vmaxq_s32(q, lo), hi);
      int16x4_t n = vmovn_s32(q);
      int8x8_t bb = vmovn_s16(vcombine_s16(n, n));
      int32_t packed = vget_lane_s32(vreinterpret_s32_s8(bb), 0);
      __builtin_memcpy(b + j, &packed, 4);
    }
    for (; j < 16; j++) {
      int ii = c + j;
      float q = ii < depth ? __builtin_nearbyintf(xr[ii] * inv) : 0.0f;
      if (q > 127.0f) q = 127.0f;
      if (q < -127.0f) q = -127.0f;
      b[j] = (signed char)q;
    }
#else
    for (int j = 0; j < 16; j++) {
      int i = c + j;
      float q = i < depth ? __builtin_nearbyintf(xr[i] * inv) : 0.0f;
      if (q > 127.0f) q = 127.0f;
      if (q < -127.0f) q = -127.0f;
      b[j] = (signed char)q;
    }
#endif
  }
}

#if defined(__aarch64__)
#include <arm_neon.h>
static void qz_row(const float *xr, int depth, int k, signed char *o, float *scale_out) {
  float32x4_t vmax = vdupq_n_f32(0.0f);
  const float32x4_t zero = vdupq_n_f32(0.0f);
  int i = 0;
  for (; i + 4 <= depth; i += 4) {
    float32x4_t a = vabsq_f32(vld1q_f32(xr + i));
    /* The scalar loop is `if (a > largest)`, which IGNORES NaN; vmaxq_f32 propagates it, and one
       NaN lane then makes the row's scale NaN, which zeroes every code and collapses the model.
       NaN test is `a != a` (vceqq is false for NaN, so negate it) -- NOT `a < a`, which is also
       false for NaN. Substituting 0 is exact because `largest` starts at 0 and every term is
       |x| >= 0, so a dropped NaN leaves the result unchanged, exactly as the scalar compare does. */
    a = vbslq_f32(vmvnq_u32(vceqq_f32(a, a)), zero, a);
    vmax = vmaxq_f32(vmax, a);
  }
  float largest = vmaxvq_f32(vmax);
  for (; i < depth; i++) { float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  const float32x4_t vinv = vdupq_n_f32(1.0f / scale);
  const int32x4_t lo = vdupq_n_s32(-127), hi = vdupq_n_s32(127);
  i = 0;
  for (; i + 4 <= depth; i += 4) {
    int32x4_t q = vcvtnq_s32_f32(vmulq_f32(vld1q_f32(xr + i), vinv));
    q = vminq_s32(vmaxq_s32(q, lo), hi);
    int16x4_t n = vmovn_s32(q);
    int8x8_t b = vmovn_s16(vcombine_s16(n, n));
    int32_t packed = vget_lane_s32(vreinterpret_s32_s8(b), 0);
    __builtin_memcpy(o + i, &packed, 4);
  }
  for (; i < depth; i++) {
    float q = __builtin_nearbyintf(xr[i] * (1.0f / scale));
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int j = depth; j < k; j++) o[j] = 0;
}
#else
static void qz_row(const float *xr, int depth, int k, signed char *o, float *scale_out) {
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) { float a = xr[i] < 0.0f ? -xr[i] : xr[i]; if (a > largest) largest = a; }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < depth; i++) {
    float q = __builtin_nearbyintf(xr[i] * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int i = depth; i < k; i++) o[i] = 0;
}
#endif
"""


# Quantise was the largest host item in the fused call and the only one still running on one
# core. The reference dispatches it 4-way at `rows*depth >= 32768` (ref rockchip_int8.py:76-87);
# this is the same pool with the same serial fallback.
#
# Enabled, measured in-model over one warm prefill (C counters, not per-geometry x calls):
#   quantise 105.56 -> 41.37 ms, wall 1,282.71 -> 1,220.68 ms, 344/355 calls dispatched,
#   3200 pool dispatches, 0 refused. Parity: logits 895365e27ed4255b unchanged.
# The dispatch is only trustworthy because stats[3] counts successes; before that a refusal was
# indistinguishable from a success and this path was recorded as "inert" (mistake.md M68).
PARALLEL_QUANT = True
# Ablation only: skip the two cache-maintenance ioctls. Produces garbage results (the NPU and
# the CPU then disagree about cache state) and exists solely to bound their timing cost.
SKIP_SYNCS = False
#: Emit the wide gate/up dequantise into `__fp16` instead of fp32, so the FFN activation and the
#: down quantise read half the bytes. Numerics-changing by construction (the dequantised projection
#: output is rounded once), so its gate is relative-RMS logits <= 0.01, never a digest. Bounded to
#: the wide gate/up family: attention and the head need fp32, and a per-family switch keeps the
#: change reviewable. The graph's activation already runs in half (CPU check: relative RMS 2.24e-4
#: against its own fp32 form).
OUT_HALF = False
#: Do the two per-call cache-maintenance operations with the probed EL0 instructions
#: (`tinygrad/llm/kernels/rockchip_cache.py`: `dc cvac` for the payload the CPU just wrote, `dc
#: civac` for the plane the blocking submit just filled) instead of the `RKNPU_MEM_SYNC` ioctl.
#: `RKNPU_MEM_SYNC` is that same maintenance for these private mappings, so the result is bitwise:
#: it changes visibility, not values. Bounded by the hardware lines: `clean_from` refuses an
#: unaligned or >16 MiB range and `clean_to` runs in userspace for any length, so a larger view keeps
#: the ioctl. The whole sync class measures 20.56 ms per prefill (`prefill_split.py`), and the
#: reference engine already runs this way (`rockchip_replay.NativeReplay.cleaner/invalidator`).
SYNC_NATIVE = False
#: Replace **only** the FROM_DEVICE cache-maintenance ioctl with the probed EL0 invalidator, keeping
#: every TO_DEVICE ioctl. This is the reference's `NativeReplay.invalidator` shape: the invalidate is
#: legal only for the exact view the blocking submit just wrote, 64 B aligned, at most 16 MB, with no
#: CPU kernel in between, which is exactly the dequantise's first read of `out`. The general form
#: (`SYNC_NATIVE`, both directions) wedged the NPU (M561); this one leaves the upload path alone.
SYNC_FROM_NATIVE = False
# Ablation only: do not submit to the NPU. The planes hold stale data, so results are garbage;
# this isolates how much of the host half is device contention rather than the loop.
SKIP_SUBMIT = False
# Ablation only, same contract as SKIP_SYNCS: drop the quantise or the dequantise from the emitted C.
# The payload then holds stale codes (SKIP_QZ) or the output stale planes (SKIP_DQ), so results are
# garbage; they exist to say which of the three host classes is exposed rather than inferred.
SKIP_QZ = False
SKIP_DQ = False
QZ_THREADS = 4
QZ_MIN_ELEMS = 32768
# (k/16, rows, 16) prefill activation packing (reference SDK layout). Default OFF: the off path
# emits exactly the shipped qz_row_n call, so the generated source is unchanged.
SDK_PREFILL_PACK = False
# ENABLED. The four-way pool is bitwise against the serial form at every geometry that matters -
# (128,12288,1536), (128,4096,1536), (128,2048,1536) and decode (1,1536,4096), max abs diff 0 - and
# it is worth 211 ms of the gemma4 prefill: 718.13 ms serial vs 507.10 ms pooled (3+3, 72-77 C,
# `docs/rknpu/results/gemma4-sdkfixed{,-pool}/`).
#
# The previous verdict here ("neutral, bandwidth-bound, 572 dispatches, 45.4 vs 43.9 ms") is
# RETRACTED: it was measured while the serial arm was missing its `+ row*width` term, so that arm
# read one 4096-int block for all 128 rows and looked cheap for the wrong reason (M524). With the
# read restored the serial form is 276.0 ms of the prefill's host half and the pool is what makes
# the row's dequantise competitive at all.
PARALLEL_DEQUANT = True
DQ_MIN_ELEMS = 32768
#: Four-wide dequantise loads. Bitwise at five geometries (128x12288x1536, 128x1536x4096,
#: 128x4096x1536, 128x1536x2048, decode 1x4096x1536 - scalar vs float4, `max abs diff 0`), and
#: **neutral** in the in-process ABBA: 578.32 ms scalar vs 578.20 float4, **0.9998x, 1/3 paired
#: rounds, 0.3 % arm spread** (12 trials, 71.2-77.6 C). So the 105 ms dequantise is not
#: arithmetic-bound and wider loads are a dead end; it runs at ~8 GB/s against a 33.8 GB/s bus and
#: the remaining cost is per-plane latency, not the loop. OFF: bitwise and free, but it buys nothing
#: and adds two typedefs to every generated source.
DQ_VEC = False
#: Tiled dequantise for the SDK body. The blocked plane is `(col/4, m, 4)`, so the row-major walk
#: reads 16 B every `m*16` B (2 KB at m=128): 110.3 ms against the row-major body's 44.7 ms for the
#: same 346 MB. A 32-row x 32-column tile keeps the tile's 32 lines in L1 (one line is 8 rows x 4
#: columns) and fills each output line with one row's 32 floats. Element arithmetic is the shipped
#: `(float)src * a * w` with contract(off), so the gate is bitwise; both the serial and the pooled
#: emission are tiled, and the guarded pool split is 32-row aligned.
#: Measured (ABBA, SDK on in both arms, pooled): 552.43 -> 528.14 ms, 0.9560x, 3/3 rounds, host
#: -24.55 ms, device unchanged; `check_sdk_linear.py` BITWISE and model logits 262144/262144.
DQ_TILE = True
#: Emit the 32x32 tile body as `F4` convert-multiply-multiply-store instead of four scalar
#: statements. The scalar chain is `(float)s * a * w` left-associative with `fp contract(off)`, and
#: the vector form does exactly that per lane, so it is bitwise; it is a separate switch from
#: `DQ_VEC` (which only touches the non-tiled serial body) so the measurement is single-variable.
DQ_TILE_VEC = False
#: TIMING DIAGNOSTIC ONLY (numerics invalid): the dequantise writes fp32 in the DPU `(col/4, m, 4)`
#: order, so the read and write use the same tiled index and neither is a transpose. The GELU and the
#: down quantise still read that buffer row-major, so their access volume is unchanged; the wall delta
#: is the dequantise's transpose floor. Do not enable for a result.
DQ_BLOCKED_OUT = False
#: FFN pack: compute `gelu(gate)*up` once per element into a row-local buffer instead of twice (max
#: scan and quantise). Same fp32 values, bitwise; halves the exp2 work and the plane reads.
PACK_ONEPASS = True
#: Dispatch the pack loop over four pool threads. Rows are disjoint and each row's arithmetic is
#: unchanged, so it is bitwise; the serial single-pass pack is compute-bound, so the pool divides it.
PACK_POOL = True
#: Read the gate/up planes in (16 row x 64 col) tiles and keep the activated row band in a buffer,
#: instead of walking one output row across the columns. Bitwise against `loop_onepass` at the real
#: geometry and 0.42x its time standalone (`results/pack-read-order/pack.c`). The other half of the
#: change is the scalar exp2 the graph's own gelu kernel emits, which clang vectorises better than
#: this file's `ext_vector_type` form. The two are interchangeable; this one is measured.
PACK_BAND = False
#: Four rows per pass with four exp2 chains behind one range guard, then a transposed scratch for
#: the max scan and the quantise. Same values as `PACK_ONEPASS`, bitwise (`check_ffn_pack_batch4.py`
#: 0/524288 codes, worst scale delta 0), and 0.386x its time at (128, 4096, k0 4096), 0.272x at
#: (128, 2048, k0 4096). The reference's own pack walks four rows this way. ENABLED: with the pool
#: this is the in-C pack the row below was measured with.
PACK_BATCH4 = True
#: Reference-shaped single-scale pack: every K group scans the **full activation depth** for the row
#: max and writes only its own window, so one scale has one owner per row. Verified at the kernel
#: level for all three wide windows and the narrow group (`fixture_pack_invariants.py`).
FFN_PACK_WIDE = False
#: Probe-only: pack only the narrow blocks whose creation index falls in `[lo, hi)`. The blocks run
#: in layer order, so `(0, 7)` is L1-L7 and `(7, 14)` is L8-L14. `None` packs every eligible block.
#: It exists so a layer-group ablation can use the plain ABBA, which `SITE_TIMING` perturbs.
PACK_LAYERS: tuple[int, int] | None = None
_PACK_SEEN = 0
_TRACE_SEEN = 0


def _pool_ready():
  """True when the in-process pool is loaded, or None when it is not."""
  try:
    import thread_split
    return True if thread_split.pool_ready() else None
  except Exception:
    return None



def _tile_body_serial(key, dst_col, wcol, offset):
  """One 4-element group of the 32x32 tiled dequantise, as C text.

  The scalar chain is `(float)s[k] * a * w[...]` per lane with `fp contract(off)` at file scope; the
  `F4` form converts four int32, multiplies once by the row scale and once by the column scale, and
  stores 16 B. Same operations in the same order per lane, so it is bitwise.
  """
  if DQ_TILE_VEC:
    body = (f"*(F4 *)(dst + jj) = (__builtin_convertvector(*(const I4 *)s, F4) * (F4){{a,a,a,a}})"
            f" * *(const F4 *)(w_scale + {wcol + offset} + j0 + jj)")
    if key.residual:
      body += f" + *(const F4 *)(r + (long)(g*{key.m}+row)*{key.n} + {dst_col + offset} + j0 + jj)"
    return body + ";"
  res = (f" + r[(long)(g*{key.m}+row)*{key.n} + {dst_col + offset} + j0 + jj + k]" if key.residual else "")
  return (f"for (int k = 0; k < 4; k++)\n"
          f"        dst[jj+k] = (float)s[k] * a * w_scale[{wcol + offset} + j0 + jj + k]{res};")


def _tile_body_pool(key, dst_col, wcol, offset):
  """The same group inside a pool thread's row slice (scale vector `dw`, optional blocked write)."""
  if DQ_TILE_VEC and not DQ_BLOCKED_OUT:
    value = (f"(__builtin_convertvector(*(const I4 *)s, F4) * (F4){{a,a,a,a}})"
             f" * *(const F4 *)(dw + {wcol + offset} + j0 + jj)")
    if key.residual:
      value += f" + *(const F4 *)(rs + (long)(g*{key.m}+row0+rr)*{key.n} + {dst_col + offset} + j0 + jj)"
    if key.out_half:
      return f"*(OH4 *)(dst + jj) = __builtin_convertvector({value}, OH4);"
    return f"*(F4 *)(dst + jj) = {value};"
  res = (f" + rs[(long)(g*{key.m}+row0+rr)*{key.n} + {dst_col + offset} + j0 + jj + k]" if key.residual else "")
  # `d` is `dst` for the row-major output, so the lane index is `jj+k`; only the DPU-ordered
  # diagnostic writes through an offset base, where the same lane is `k`.
  lane = "k" if DQ_BLOCKED_OUT else "jj+k"
  return (f"for (int k = 0; k < 4; k++)\n"
          f"          d[{lane}] = (float)s[k] * a * dw[{wcol + offset} + j0 + jj + k]{res};")


_OUT_HALF_TYPE = r"""
typedef __fp16 OH4 __attribute__((vector_size(8), aligned(1)));
"""

_GELU_ROW = r"""
static inline void gelu_row(float *restrict out, const float *restrict gate,
                            const float *restrict up, int depth) {
  // Match the captured E_524288_3 expression and its Clang contraction. Do not change qz/dq.
#pragma clang fp contract(on)
  for (int i = 0; i < depth; i++) {
    float g = gate[i];
    float z = (g + 0.044714998453855515f*g*g*g) * -2.302208185195923f;
    int nan = z != z;
    float safe = (z >= -150.0f && z < 128.0f) ? z : 0.0f;
    int q = (int)(safe + (safe < 0.0f ? -0.5f : 0.5f)), q1 = q >> 1;
    float s = safe - (float)q;
    float e = ((((((((((((0.00015359208919107914f*s)+0.0013392627006396651f)*s)
        +0.009618384763598442f)*s)+0.055503472685813904f)*s)+0.24022644758224487f)*s)
        +0.6931471824645996f)*s)+1.0f)
        * __builtin_bit_cast(float, (q1+127)<<23) * __builtin_bit_cast(float, (q-q1+127)<<23);
    e = z < 128.0f ? e : __builtin_inff();
    e = z < -150.0f ? 0.0f : e;
    out[i] = up[i] * (g / (1.0f + (nan ? __builtin_nanf("") : e)));
  }
}
"""


def _fused_source(key: _FusedKey) -> str:
    import thread_split
    # Declared before any emitted block: the phase strings below are f-strings and reference these.
    shape_slot = _SHAPE_IDS.get((key.n, key.k), -1)

    def shape_add(base: int, expr: str) -> str:
      # Per-(n,k) attribution for this phase. Instrumentation only; a geometry without a slot emits
      # nothing. Needed because the dequantise and the cache syncs scale with the output width.
      return f"; if ({shape_slot} >= 0) stats[{base} + {shape_slot}] += {expr};" if shape_slot >= 0 else ""

    """The whole Linear as one C function: quantize, two ioctls, dequantize.

    `#pragma clang fp contract(off)` is required: clang defaults to -ffp-contract=on, which
    fuses `t*w` into an fmla and rounds once where the unfused chain rounds twice. The path
    this replaces rounds twice, so the fused kernel must too.

    The quantize is the same arithmetic as `_QUANTIZE_SOURCE`, including `1.0f/scale` and
    `__builtin_nearbyintf`, so the int8 codes and the fp32 scales are bit-identical. A ragged
    K tile is handled by `depth_in < k`: columns [depth_in, k) are zero, which is what the
    explicit pad used to produce, and zeros change neither the row max nor the codes.

    `args` is the packed argument buffer the CPU kernel ABI passes, so the entry takes
    `void *args` and unpacks it itself. Slot 2 is the parameter block, filled once per plan:
    payload, int32 planes, w_scale, status word, task array, and the two obj_addrs the cache
    syncs need.
    """
    half_helper = _QZ_HALF_HELPER if key.in_half else ""
    xtype = "__fp16" if key.in_half else "float"
    qzfn = "qz_row_h" if key.in_half else "qz_row"
    if key.norm:
      qzfn = "qz_row_n"
    qz_args = ", (const __fp16*)params[11], *(const float*)&params[12]" if key.norm else ""
    row_index = f"(long)({key.row_offset}+row)*{key.row_stride} + {key.k_offset}"
    act_scratch = f"\n  float act[{key.depth_in}];" if key.gelu_up else ""
    up_decl = f"const float *up = *((const float **)args + {3 + int(key.residual)});" if key.gelu_up else ""

    def qz_input(src: str, up: str) -> str:
      if key.gelu_up:
        return f"gelu_row(act, {src} + {row_index}, {up} + {row_index}, {key.depth_in});\n    const float *xr = act;"
      return f"const {xtype} *xr = {src} + {row_index};"

    dump_x = "" if key.norm else f"""
    if (params[12]) {{ float *d = (float*)params[12];
      for (int i = 0; i < {key.depth_in}; i++) d[(long)row*{key.payload_stride or key.k} + i] = (float)xr[i]; }}"""
    if key.sdk:
      # The SDK body reads the blocked lhs; `qz_row_pack` writes exactly that order with the same
      # codes and scales as `qz_row`, so only the byte order changes.
      quantize = f"""{act_scratch}
  for (int row = 0; row < {key.m}; row++) {{
    {qz_input("x", "up")}
    qz_row_pack(xr, {key.depth_in}, {key.payload_stride or key.k}, codes, scales + row, row, {key.m});
  }}"""
    else:
      quantize = f"""{act_scratch}
  for (int row = 0; row < {key.m_rows or key.m}; row++) {{
    {qz_input("x", "up")}
    signed char *o = codes + (long)row*{key.payload_stride or key.k};
    {qzfn}(xr, {key.depth_in}, {key.payload_stride or key.k}, o, scales + row{qz_args});{dump_x}
  }}"""
    if key.k2:
      # window 1 is k2 wide: qz_row's k is the WRITE length (it zero-fills [depth,k)), so passing the
      # row stride here overran the payload by 832 bytes - 'str q0, [x9, #9024]' in gdb.
      quantize = f"""
  for (int row = 0; row < {key.m_rows or key.m}; row++) {{
    const {xtype} *xr = x + (long)({key.row_offset}+row)*{key.row_stride} + {key.k_offset};
    signed char *o = codes + (long)row*{key.payload_stride};
    {qzfn}(xr, {key.depth_in}, {key.payload_stride}, o, scales + row);
    {qzfn}(xr + {key.depth_in}, {key.k2}, {key.k2}, o + {key.depth_in},
           scales + {key.m_rows or key.m} + row);
  }}"""
    qrows = key.m_rows or key.m
    # A norm plan runs serial: the pooled group would need params[11]/[12] through ctx[4] and its
    # own copy of the qz_row_n call, and the fused row is one row at m=1 anyway.
    qpool = (_pool_ready() if (not SKIP_DQ and PARALLEL_QUANT and not key.norm
                              and qrows * key.depth_in >= QZ_MIN_ELEMS) else None)
    if qpool is None:
      qz_prelude = qz_group = ""
      qz_body = quantize if not SKIP_QZ else ""
    else:
      nq = QZ_THREADS
      qz_prelude = """
static void rockchip_linear_qz(void **ctx,int unused,int group);"""
      qz_body = f"""
  {{
    void *qctx[{5 if key.gelu_up else 4}];
    qctx[0] = (void *)x; qctx[1] = (void *)codes; qctx[2] = (void *)scales;
    qctx[3] = (void *)params;{" qctx[4] = (void *)up;" if key.gelu_up else ""}
    if (RK_DISPATCH(rockchip_linear_qz,qctx,{nq}) != 0) {{{quantize}}} else stats[3] += 1;
  }}"""
      qz_group = f"""
static void rockchip_linear_qz(void **ctx,int unused,int group) {{
  (void)unused;
  const {xtype} *qx = (const {xtype} *)ctx[0];
  signed char *qc = (signed char *)ctx[1];
  float *qs = (float *)ctx[2];
  const U64 *qp = (const U64 *)ctx[3];{(" const float *qu = (const float *)ctx[4];" + act_scratch) if key.gelu_up else ""}
  int lo = {qrows}*group/{nq}, hi = {qrows}*(group+1)/{nq};
  for (int row = lo; row < hi; row++) {{
    {qz_input("qx", "qu")}
    {f"qz_row_pack(xr, {key.depth_in}, {key.payload_stride or key.k}, qc, qs + row, row, {key.m});" if key.sdk else f"{qzfn}(xr, {key.depth_in}, {key.payload_stride or key.k}, qc + (long)row*{key.payload_stride or key.k}, qs + row);"}
    if (qp[12]) {{ float *d = (float*)qp[12];
      for (int i = 0; i < {key.depth_in}; i++) d[(long)row*{key.payload_stride or key.k} + i] = (float)xr[i]; }}
  }}
}}"""
    regions = 2 if key.m_rows else 1
    _tiles = key.cols or ((0, key.column_offset, key.parts),)
    res_decl = "const float *r = *((const float **)args + 3);" if key.residual else ""
    # the pooled group cannot see `r` (its own function), so the pointer rides in ctx[4]
    dctx4 = "(void *)r" if key.residual else "0"
    _mrg5 = bool(key.k2) and key.m_rows == 2 * key.m
    if _mrg5:
      planes_serial = "".join(f"""
  for (int t = 0; t < {2 * key.m}; t++) {{
    int g = t / {key.m}, row = t - g*{key.m};
    const int *s0 = raw + g*{key.m * key.n} + {(dst_col + offset) * key.m} + (long)row*{width};
    const int *s1 = raw + {2 * key.m * key.n} + {(dst_col + offset) * (2 * key.m)} + (long)t*{width};
    float a0 = scales[t], a1 = scales[{2 * key.m} + t];
    {'__fp16' if key.out_half else 'float'} *dst = out + (long)t*{key.n} + {dst_col + offset};
    for (int j = 0; j < {width}; j++)
      dst[j] = (float)s0[j]*a0*w_scale[{wcol + offset} + j]
             + (float)s1[j]*a1*w_scale[{key.n + wcol + offset} + j];
  }}""" for dst_col, wcol, parts in _tiles for offset, width in parts)
    elif key.k2:
      planes_serial = "".join(f"""
  for (int row = 0; row < {key.m}; row++) {{
    const int *s0 = raw + {offset * key.m} + (long)row*{width};
    const int *s1 = s0 + {key.m * key.n};
    {'__fp16' if key.out_half else 'float'} *dst = out + (long)row*{key.n} + {offset};
    float a0 = scales[row], a1 = scales[{key.m} + row];
    for (int j = 0; j < {width}; j++)
      dst[j] = (float)s0[j]*a0*w_scale[{key.column_offset + offset} + j]
             + (float)s1[j]*a1*w_scale[{key.n + key.column_offset + offset} + j];
  }}""" for offset, width in key.parts)
    elif key.split_k:
      # Two int32 planes summed before the single dequantise. Adding dequantised fp32 partials
      # instead differs in 51.65% of elements; the int32 sum is bit-identical to one 2*k submit.
      planes_serial = "".join(f"""
  for (int row = 0; row < {key.m}; row++) {{
    const int *src = raw + {offset * key.m} + (long)row*{width};
    const int *src2 = src + {key.m * key.n};
    {'__fp16' if key.out_half else 'float'} *dst = out + (long)row*{key.n} + {offset};
    float a = scales[row];
    for (int j = 0; j < {width}; j++) dst[j] = (float)(src[j] + src2[j]) * a * w_scale[{key.column_offset + offset} + j]{(f" + r[(long)(row)*{key.n} + {offset} + j]" if key.residual else "")};
  }}""" for offset, width in key.parts)
    else:
      # One tile means `((0, column_offset, parts),)`, i.e. the original formula exactly. With
      # merged tiles every loop keeps `key.n` (the merged width) as its row stride, and the tile's
      # own parts select the plane block and the weight-scale column.
      #
      # The part base is `offset*key.m` int32 for the SDK plane, not `offset*m*4`: the body's dst
      # argument is a BYTE address and it is given `out_dma + offset*m*4`, i.e. `offset*m` int32
      # into a (n/4, m, 4) part whose size is `width*m` int32. `check_sdk_body.py` verifies exactly
      # that (`new_raw[start*M : start*M + M*width]`), and with the `*4` the third part read past
      # the 6.29 MB plane buffer entirely.
      if DQ_VEC:
        # Four columns per iteration. The lane is four contiguous int32 in BOTH layouts (`j..j+3`
        # row-major, `(j/4)*m*4 + row*4` for the SDK plane), so the load is one int4 and the
        # arithmetic is the scalar chain element-wise: convert, `*a`, `*w`. `fp contract(off)` at
        # the top of the file keeps it from fusing the two multiplies, which is what makes this
        # bitwise rather than "within rounding". `width` is always a multiple of 32.
        _idx = f"((j>>2)*{key.m} + row)*4" if key.sdk else "j"
        _res = (f" + *(const F4 *)(r + (long)(g*{key.m}+row)*{key.n} + {dst_col + offset} + j)"
                if key.residual else "")
        planes_serial = "".join(f"""
  for (int g = 0; g < {regions}; g++) {{
  for (int row = 0; row < {key.m}; row++) {{
    const int *src = raw + g*{key.m * key.n} + {(dst_col + offset) * key.m}{"" if key.sdk else f" + (long)row*{width}"};
    {'__fp16' if key.out_half else 'float'} *dst = out + (long)(g*{key.m}+row)*{key.n} + {dst_col + offset};
    const float *w = w_scale + {wcol + offset};
    float a = scales[g*{key.m}+row];
    for (int j = 0; j < {width}; j += 4) {{
      F4 v = __builtin_convertvector(*(const I4 *)(src + {_idx}), F4);
      *(F4 *)(dst + j) = (v * (F4)a) * *(const F4 *)(w + j){_res};
    }}
  }}}}""" for dst_col, wcol, parts in _tiles for offset, width in parts)
      elif key.sdk and DQ_TILE:
        # 32x32 tile: one 128 B line is 8 rows x 4 columns, so the tile's 32 lines are read once
        # (row 0 misses, rows 1-31 hit L1) and each row's 32 floats fill one output line.
        _res = (f" + r[(long)(g*{key.m}+row)*{key.n} + {dst_col + offset} + j0 + jj + k]"
                if key.residual else "")
        planes_serial = "".join(f"""
  for (int g = 0; g < {regions}; g++) {{
  for (int r0 = 0; r0 < {key.m}; r0 += 32) {{
  for (int j0 = 0; j0 < {width}; j0 += 32) {{
  for (int row = r0; row < r0 + 32; row++) {{
    const int *src = raw + g*{key.m * key.n} + {(dst_col + offset) * key.m} + (long)(j0 >> 2)*{key.m}*4 + (long)row*4;
    {'__fp16' if key.out_half else 'float'} *dst = out + (long)(g*{key.m}+row)*{key.n} + {dst_col + offset} + j0;
    float a = scales[g*{key.m}+row];
    for (int jj = 0; jj < 32; jj += 4) {{
      const int *s = src + (long)(jj >> 2)*{key.m}*4;
      {_tile_body_serial(key, dst_col, wcol, offset)}
    }}
  }}}}}}}}""" for dst_col, wcol, parts in _tiles for offset, width in parts)
      else:
        planes_serial = "".join(f"""
  for (int g = 0; g < {regions}; g++) {{
  for (int row = 0; row < {key.m}; row++) {{
    const int *src = raw + g*{key.m * key.n} + {(dst_col + offset) * key.m}{"" if key.sdk else f" + (long)row*{width}"};
    {'__fp16' if key.out_half else 'float'} *dst = out + (long)(g*{key.m}+row)*{key.n} + {dst_col + offset};
    float a = scales[g*{key.m}+row];
    for (int j = 0; j < {width}; j++) dst[j] = (float)src[{"(((j>>2)*%d + row)*4 + (j&3))" % key.m if key.sdk else "j"}] * a * w_scale[{wcol + offset} + j]{(f" + r[(long)(g*{key.m}+row)*{key.n} + {dst_col + offset} + j]" if key.residual else "")};
  }}}}""" for dst_col, wcol, parts in _tiles for offset, width in parts)
    # `SYNC_NATIVE` does the same maintenance the ioctl does, for exactly these views: `dc cvac`
    # over the payload this thread's quantise just wrote (no CPU kernel reads it before the submit),
    # and `dc civac` over the plane the blocking submit just filled. `clean_from` refuses unaligned
    # or >16 MiB ranges, and `clean_to` is bounded to 1 MiB like the reference's cleaner, so a larger
    # view keeps the ioctl. Cache maintenance changes visibility, not values, so the gate is bitwise.
    cache_addrs = _native_cache_addrs() if (SYNC_NATIVE or SYNC_FROM_NATIVE) else None
    native_to = (SYNC_NATIVE and cache_addrs is not None and 0 < key.payload_size <= 1 << 20
                 and not (key.payload_size & 63))
    # The invalidate is only legal for the reader's own slice: a master-thread invalidate over the
    # whole view does not clear the pool workers' lines, and both attempts at it wedged the device
    # (M561, M565). With a pool, each worker invalidates `[lo, hi)` of the out view just before it
    # reads it; the master then emits no FROM sync at all for this plan.
    pooled_rows_ok = not (key.n & 15)          # n*4 bytes is a multiple of 64
    native_from = (SYNC_FROM_NATIVE and cache_addrs is not None and 0 < key.out_size <= 16 << 20
                   and not (key.out_size & 63) and not (key.out_size % 4096))
    worker_from = False   # set below, once `dpool` decides whether a worker will run at all
    sync_to_call = (f"((void(*)(void*,unsigned long)){cache_addrs[0]}ULL)((void*)params[5],"
                    f"{key.payload_size}ULL);") if native_to else f"err = sync_mem(fd,1,params[5],{key.payload_size}ULL,rk_sync);"
    sync_from_call = (f"if (((int(*)(void*,unsigned long)){cache_addrs[1]}ULL)((void*)params[6],"
                      f"{key.out_size}ULL) != 0) err = 2100;") if native_from else f"err = sync_mem(fd,2,params[6],{key.out_size}ULL,rk_sync);"
    dpool = _pool_ready() if (PARALLEL_DEQUANT and not key.raw_out and not key.split_k
                             and regions * key.m * key.n >= DQ_MIN_ELEMS) else None
    # Only a plan that dispatches the dequantise through the pool can invalidate per worker; if the
    # serial fallback runs, the master keeps its FROM sync. Guessing this wrong would skip cache
    # maintenance entirely, which is why it is tied to `dpool` and not to availability.
    worker_from = native_from and pooled_rows_ok and dpool is not None
    if dpool is None:
      dq_prelude = dq_group = ""
      planes = "" if (key.raw_out or SKIP_DQ) else planes_serial
    else:
      # The pool reads the same two layouts as the serial loop: the SDK body's (n/4, m, 4) part,
      # or a part-blocked row-major one. It carried only the row-major form, so with the pool on an
      # SDK plan read a blocked plane row-major - the same defect as `sdk = False` (M522), one
      # branch over. `check_sdk_linear.py` is the gate and it fails without this.
      if _mrg5:
        dq_rows = "".join(f"""
    {{
      const int *m0 = draw + g*{key.m * key.n} + {(dst_col + offset) * key.m} + (long)row*{width};
      const int *m1 = draw + {2 * key.m * key.n} + {(dst_col + offset) * (2 * key.m)} + (long)t*{width};
      float ma0 = dscales[t], ma1 = dscales[{2 * key.m} + t];
      {'__fp16' if key.out_half else 'float'} *md = dout + (long)t*{key.n} + {dst_col + offset};
      for (int j = 0; j < {width}; j++)
        md[j] = (float)m0[j]*ma0*dw[{wcol + offset} + j] + (float)m1[j]*ma1*dw[{key.n + wcol + offset} + j];
    }}""" for dst_col, wcol, parts in _tiles for offset, width in parts)
        dq_loop = f"""  int total = {2 * key.m};
  int lo = total*group/{QZ_THREADS}, hi = total*(group+1)/{QZ_THREADS};
  for (int t = lo; t < hi; t++) {{
    int g = t / {key.m}, row = t - g*{key.m};{{dq_rows}}
  }}"""
      _tile_pool = (not _mrg5 and key.sdk and DQ_TILE and key.m % 32 == 0
                    and (regions * key.m) % (QZ_THREADS * 32) == 0)
      if _mrg5:
        pass
      elif _tile_pool:
        # Same 32x32 tile as the serial path, inside each pool thread's 32- or 64-row slice. The
        # slice is 32-aligned by the guard, and a region boundary is a multiple of 32 rows, so a
        # tile never crosses regions.
        dq_rows = "".join(f"""
    for (int j0 = 0; j0 < {width}; j0 += 32) {{
    for (int rr = 0; rr < 32; rr++) {{
      const int *src = draw + g*{key.m * key.n} + {(dst_col + offset) * key.m} + (long)(j0 >> 2)*{key.m}*4 + (long)(row0 + rr)*4;
      {'__fp16' if key.out_half else 'float'} *dst = {'(dout + (long)g*%d*%d + (long)((%d) >> 2)*%d*4 + (long)(j0 >> 2)*%d*4 + (long)(row0 + rr)*4)' % (key.m, key.n, dst_col + offset, key.m, key.m) if DQ_BLOCKED_OUT else 'dout + (long)(g*%d+row0+rr)*%d + %d + j0' % (key.m, key.n, dst_col + offset)};
      float a = dscales[g*{key.m} + row0 + rr];
      for (int jj = 0; jj < 32; jj += 4) {{
        const int *s = src + (long)(jj >> 2)*{key.m}*4;
        {'__fp16' if key.out_half else 'float'} *d = {'dst + (long)(jj >> 2)*%d*4' % key.m if DQ_BLOCKED_OUT else 'dst'};
        {_tile_body_pool(key, dst_col, wcol, offset)}
      }}
    }}
    }}""" for dst_col, wcol, parts in _tiles for offset, width in parts)
      else:
        dq_rows = "".join(f"""
    {{{{
    const int *src = draw + g*{key.m * key.n} + {(dst_col + offset) * key.m}{"" if key.sdk else f" + (long)row*{width}"};
    float *dst = dout + (long)t*{key.n} + {dst_col + offset};
    for (int j = 0; j < {width}; j++) dst[j] = (float)src[{"(((j>>2)*%d + row)*4 + (j&3))" % key.m if key.sdk else "j"}] * a * dw[{wcol + offset} + j]{(f" + rs[(long)(t)*{key.n} + {dst_col + offset} + j]" if key.residual else "")};
    }}}}""" for dst_col, wcol, parts in _tiles for offset, width in parts)
      # Work split: `total = regions*m` rows, one helper each. A column split for decode (where
      # total==1, so three helpers would idle) was written and REJECTED by measurement: the loop is
      # 5.0 us per call and a pool dispatch costs ~10.5 us, so dequantise went 0.66 -> 0.77 ms and
      # the pool total 3.09 -> 3.70 ms/step. The single-core loop is the floor (0.72 ns/element).
      if _tile_pool:
        dq_loop = f"""  int total = {regions * key.m};
  int lo = total*group/{QZ_THREADS}, hi = total*(group+1)/{QZ_THREADS};
  for (int t0 = lo; t0 < hi; t0 += 32) {{
    int g = t0 / {key.m}, row0 = t0 - g*{key.m};{dq_rows}
  }}"""
      else:
        dq_loop = f"""  int total = {regions * key.m};
  int lo = total*group/{QZ_THREADS}, hi = total*(group+1)/{QZ_THREADS};
  for (int t = lo; t < hi; t++) {{
    int g = t / {key.m}, row = t - g*{key.m};
    float a = dscales[t];{dq_rows}
  }}"""
      dq_prelude = """
static void rockchip_linear_dq(void **ctx,int unused,int group);"""
      # `group` is the worker index; the slice it will read is `[lo, hi)` of the out view, computed by
      # `dq_loop`. Invalidate exactly that range, from this thread, before the first read.
      worker_invalidate = (f"""
  {{
    int _t = {regions * key.m}, _lo = _t*group/{QZ_THREADS}, _hi = _t*(group+1)/{QZ_THREADS};
    ((void(*)(void*,unsigned long)){cache_addrs[1]}ULL)((void*)(dout + (long)_lo*{key.n}),
                                                  (unsigned long)(_hi-_lo)*{key.n}*sizeof(*dout));
  }}""" if worker_from else "")
      dq_group = f"""
static void rockchip_linear_dq(void **ctx,int unused,int group) {{
  (void)unused;
  const int *draw = (const int *)ctx[0];
  {'__fp16' if key.out_half else 'float'} *dout = ({'__fp16' if key.out_half else 'float'} *)ctx[1];
  const float *dscales = (const float *)ctx[2];
  const float *dw = (const float *)ctx[3];
  const float *rs = (const float *)ctx[4];{worker_invalidate}
{dq_loop}
}}"""
      planes = f"""
  {{
    void *dctx[5];
    dctx[0] = (void *)raw; dctx[1] = (void *)out;
    dctx[2] = (void *)scales; dctx[3] = (void *)w_scale;
    dctx[4] = {dctx4};
    if (RK_DISPATCH(rockchip_linear_dq,dctx,{QZ_THREADS}) != 0) {{{planes_serial}}} else stats[13] += 1;
  }}"""
    fp_src = ""
    if key.pack is not None:
      # The FFN pack runs HERE, inside the down plan's C function, instead of as its own CPU kernel.
      # A CPU kernel that consumes the gate/up plane view cannot exist in this tree: `_raw_view` is an
      # AFTER over the gate/up plan's ROCKCHIP call, so that call's ROCKCHIP PARAMs sit in the pack
      # kernel's toposort and `assert_all_same_devices` rejects it. Here the planes arrive as raw
      # addresses in params, invisible to the scheduler, and the payload write is ordered by the same
      # function that submits the down GEMM - no token, no extra pass, no device question.
      from kernels.cpu import ffn_pack_native as _FP
      rows_p, half_p, pw_p, blocked_p, separate_p, silu_p = key.pack
      # `params[11]` is `dump_buf` and `params[12]` is `in_dump_buf` (the packing order at the
      # `struct.pack` call). Reading 12 pointed at a slot nobody fills, which is why every row of
      # the dump was inconsistent - the off-by-one was the instrument, not the kernel.
      _dump_ptr = ("#define PACK_VALS_DUMP ((float *)params[11])\n" if key.dump
                   else "#define PACK_VALS_DUMP ((float *)0)\n")
      fp_src = (_dump_ptr + _FP.helpers(silu_p) + _FP.plane_helpers(rows_p, pw_p, blocked_p, separate_p, half_p)
                + "\n#pragma clang fp contract(on)")
      qz_prelude = qz_group = ""
      # The tiled walk hoists the plane pointer across rows, which needs the whole K group inside
      # one part; `k_offset + k <= parts[0][1]` is gemma4's trigger (pw 24576 > every group). A shape
      # that crosses a part boundary keeps the shipped loop rather than reading the wrong plane.
      _band = (PACK_BAND and key.k_offset + key.k <= pw_p)
      # The single-writer (one shared row scale over the whole activation) form is only valid where
      # every down group is the same width: the two-plane blocks. A narrow block's second group is a
      # 2048-wide reader against a 6144-stride payload, and that is exactly the 0.982 relative RMS
      # `abba-packwide` recorded, not a rounding difference.
      _wide = FFN_PACK_WIDE and separate_p
      # `loop_batch4` reads every column through `pk_plane`, which resolves the part from the column
      # itself, so its group may cross a part boundary - the guard below belongs to `loop_band`,
      # which hoists one plane pointer across all rows. That guard kept gemma4's second down group
      # (k_offset 4096, k 2048, part width 4096) on the serial `loop_onepass`: 3.7x slower per
      # element, and it was two thirds of the pack's cost. Proven at a crossing k0:
      # `check_ffn_pack_batch4.py 128 2048 3072` -> 0/262144 codes differ, scale delta 0.
      _batch4 = PACK_BATCH4
      # The pooled variant has no `params` in scope (it reads `ctx[]`), so the dump - which is a
      # diagnostic only - forces the inline path. `dump` is False in every shipped run.
      _pkpool = _pool_ready() if (PACK_POOL and not key.dump) else None
      # The activation depth is `half` in BOTH shapes, measured from `check_ffn_pack_model.py`'s
      # geometry: narrow is one 12288-wide plane with gate at [0,6144) and up at [6144,12288)
      # (activation 6144, down groups 4096+2048); wide is two 12288-wide planes (activation 12288,
      # three 4096 groups). `(2 if separate else 1) * half` scanned 24576 in the wide arm, i.e. past
      # the end of both planes, which is why that arm never had a valid in-model measurement.
      _full_depth = half_p
      _inline = (_FP.loop_batch4(rows_p, _full_depth, 0, half_p, pw_p, blocked_p, separate_p,
                                 scan_depth=_full_depth, codes_stride=_full_depth, dump=key.dump)
                 if _wide else
                 _FP.loop_batch4(rows_p, key.k, key.k_offset, half_p, pw_p, blocked_p, separate_p,
                                 dump=key.dump)
                 if _batch4 else
                 _FP.loop_band(rows_p, key.k, key.k_offset, half_p, pw_p, blocked_p, separate_p) if _band
                 else _FP.loop_onepass(rows_p, key.k, key.k_offset) if PACK_ONEPASS
                 else _FP.loop(rows_p, key.k, key.k_offset))
      # `helpers()` already carries both exp2 forms. Appending one here as well produced a
      # redefinition, i.e. `PACK_BAND = True` could not compile at all before this fix.
      if _band or _batch4:
        pass
      # One-pack-per-block: only the first K group writes the shared payload; later groups read it and
      # must emit no pack at all (they keep `skip_qz`, which the caller sets by passing `pack`).
      _wide_skip = _wide and key.k_offset != 0
      if _wide_skip:
        qz_body = ""
      elif _pkpool is None:
        qz_body = f"""
  {{
    float *hdr = scales;
    const int *gate = (const int *)params[13];
    const int *up = (const int *)params[14];
    const float *gs = (const float *)params[15];
    const float *us = (const float *)params[16];
    const float *gw = (const float *)params[17];
    const float *uw = (const float *)params[18];
    {_inline}
  }}
  {{
#pragma clang fp contract(off)
  }}"""
      else:
        qz_prelude = """
static void rockchip_linear_pk(void **ctx,int unused,int group);"""
        qz_group = f"""
static void rockchip_linear_pk(void **ctx,int unused,int group) {{
  (void)unused;
  float *hdr = (float *)ctx[0];
  signed char *codes = (signed char *)ctx[1];
  const int *gate = (const int *)ctx[2];
  const int *up = (const int *)ctx[3];
  const float *gs = (const float *)ctx[4];
  const float *us = (const float *)ctx[5];
  const float *gw = (const float *)ctx[6];
  const float *uw = (const float *)ctx[7];
  int lo = {rows_p}*group/4, hi = {rows_p}*(group+1)/4;
  {(_FP.loop_batch4(rows_p, key.k, key.k_offset, half_p, pw_p, blocked_p, separate_p, lo="lo", hi="hi",
                    dump=key.dump)
    if _batch4 else
    _FP.loop_band(rows_p, key.k, key.k_offset, half_p, pw_p, blocked_p, separate_p, lo="lo", hi="hi")
    if _band else _FP.loop_onepass(rows_p, key.k, key.k_offset, lo="lo", hi="hi"))}
}}"""
        qz_body = f"""
  {{
    void *pkctx[8];
    pkctx[0] = (void *)scales; pkctx[1] = (void *)codes;
    pkctx[2] = (void *)params[13]; pkctx[3] = (void *)params[14];
    pkctx[4] = (void *)params[15]; pkctx[5] = (void *)params[16];
    pkctx[6] = (void *)params[17]; pkctx[7] = (void *)params[18];
    if (RK_DISPATCH(rockchip_linear_pk,pkctx,4) != 0) {{
    float *hdr = scales;
    const int *gate = (const int *)params[13];
    const int *up = (const int *)params[14];
    const float *gs = (const float *)params[15];
    const float *us = (const float *)params[16];
    const float *gw = (const float *)params[17];
    const float *uw = (const float *)params[18];
    {_inline}
    }}
  }}
  {{
#pragma clang fp contract(off)
  }}"""
    dump_block = "" if not key.dump else f"""
  if (params[11]) {{ float *d = (float*)params[11]; for (int i = 0; i < {key.m * key.n}; i++) d[i] = out[i]; }}"""
    # The two cache-maintenance syncs, accumulated into `fused_stats[5]` (`sync_ns`). The dequantise
    # pool-hit counter used to `stats[5] += 1` as well, which made the documented sync slot a mix of
    # nanoseconds and a count and therefore unreadable; it now uses spare slot [13]. Without this,
    # the syncs were the one part of the fused call that no measurement ever covered.
    sync_to = "" if SKIP_SYNCS else f"""  if (!err) {{
    long y0[2], y1[2];
    clock_gettime(1,y0);
    {sync_to_call}
    clock_gettime(1,y1);
    stats[5] += (U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1]);{shape_add(40,'(U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1])')}
  }}"""
    sync_from = "" if (SKIP_SYNCS or worker_from) else f"""  if (!err) {{
    long y0[2], y1[2];
    clock_gettime(1,y0);
    {sync_from_call}
    clock_gettime(1,y1);
    stats[5] += (U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1]);{shape_add(40,'(U64)(y1[0]-y0[0])*1000000000ULL + (U64)(y1[1]-y0[1])')}
  }}"""
    subcores = ",".join(str(value) for value in key.subcores)
    submit_block = "" if SKIP_SUBMIT else f"""
  if (!err) {{
    long t0[2], t1[2];
    clock_gettime(1,t0);
    unsigned in_h[4]; int n_in = 0;
    in_h[n_in++] = (unsigned)params[20];
    in_h[n_in++] = (unsigned)params[5];
    in_h[n_in++] = (unsigned)params[21];
    if (params[22]) in_h[n_in++] = (unsigned)params[22];
    unsigned out_h[1] = {{(unsigned)params[6]}};
    err = rk_submit(fd, (unsigned long)params[19], {key.tasks}, in_h, n_in, out_h, 1);
    clock_gettime(1,t1);
    stats[0] += (U64)(t1[0]-t0[0])*1000000000ULL + (U64)(t1[1]-t0[1]);{shape_add(24,'(U64)(t1[0]-t0[0])*1000000000ULL + (U64)(t1[1]-t0[1])')}
    stats[1] += 1;
    stats[2] += {key.tasks};
  }}"""
    submit_b = "" if (SKIP_SUBMIT or not key.split_k) else f"""
  if (!err) {{
    long t0[2], t1[2];
    clock_gettime(1,t0);
    unsigned in_hb[4]; int n_inb = 0;
    in_hb[n_inb++] = (unsigned)params[24];
    in_hb[n_inb++] = (unsigned)params[5];
    in_hb[n_inb++] = (unsigned)params[21];
    if (params[22]) in_hb[n_inb++] = (unsigned)params[22];
    unsigned out_hb[1] = {{(unsigned)params[6]}};
    err = rk_submit(fd, (unsigned long)params[23], {key.tasks}, in_hb, n_inb, out_hb, 1);
    clock_gettime(1,t1);
    stats[0] += (U64)(t1[0]-t0[0])*1000000000ULL + (U64)(t1[1]-t0[1]);{shape_add(24,'(U64)(t1[0]-t0[0])*1000000000ULL + (U64)(t1[1]-t0[1])')}
    stats[1] += 1;
    stats[2] += {key.tasks};
  }}"""
    return f"""#pragma clang fp contract(off)
{'typedef float F4 __attribute__((aligned(1), ext_vector_type(4)));' if (DQ_VEC or DQ_TILE_VEC) else ''}
{'typedef int I4 __attribute__((aligned(1), ext_vector_type(4)));' if (DQ_VEC or DQ_TILE_VEC) else ''}
{_QZ_HELPER}{half_helper}{fp_src}{_GELU_ROW if key.gelu_up else ""}{_OUT_HALF_TYPE if key.out_half else ""}
typedef unsigned int U32;
typedef unsigned long long U64;
extern int ioctl(int,unsigned long,...);
extern int clock_gettime(int,void*);{thread_split.POOL_PRELUDE}{qz_prelude}{dq_prelude}
typedef int (*RkSubmitFn)(int,unsigned long,int,const unsigned*,int,const unsigned*,int);
typedef int (*RkSyncFn)(int,unsigned,int,unsigned long);
static __attribute__((always_inline)) inline int sync_mem(int fd,U32 flags,U64 object,U64 size,RkSyncFn fn) {{
  return fn(fd,(unsigned)object,(int)flags,(unsigned long)size);
}}
void rockchip_linear(void *args) {{
  float *out = *((float **)args);
  const {xtype} *x = *((const {xtype}**)args + 1);{" " + up_decl if up_decl else ""}
  const U64 *params = *((const U64**)args + 2);
  RkSubmitFn rk_submit = (RkSubmitFn)params[25];
  RkSyncFn rk_sync = (RkSyncFn)params[26];
  int fd = (int)params[7];
  U64 *stats = (U64*)params[8];
  unsigned char *payload = (unsigned char*)params[0];
  const int *raw = (const int*)params[1];
  {res_decl}
  const float *w_scale = (const float*)params[2];
  volatile int *status = (volatile int*)params[3];
  float *scales = (float*)payload;
  signed char *codes = (signed char*)(payload + {key.header});
  int err = 0;
  if ((int)params[9] == 0) {{ long q0[2], q1[2];
  clock_gettime(1,q0);{qz_body}
  clock_gettime(1,q1);
  stats[4] += (U64)(q1[0]-q0[0])*1000000000ULL + (U64)(q1[1]-q0[1]);{shape_add(32,'(U64)(q1[0]-q0[0])*1000000000ULL + (U64)(q1[1]-q0[1])')} }}
{sync_to}
{submit_block}
{submit_b}
{sync_from}
  if (err) {{ *status = err; return; }}
  {{ long d0[2], d1[2];
  clock_gettime(1,d0);{planes}{dump_block}
  clock_gettime(1,d1);
  stats[6] += (U64)(d1[0]-d0[0])*1000000000ULL + (U64)(d1[1]-d0[1]);{shape_add(48,'(U64)(d1[0]-d0[0])*1000000000ULL + (U64)(d1[1]-d0[1])')} }}
}}{qz_group}{dq_group}
"""


# One PROGRAM per geometry. Rebuilding it costs 0.26 ms and this runs 323 times per decode
# token; the key holds no addresses, so every Linear of the same shape shares one PROGRAM and
# one on-disk compile.
_FUSED_PROGRAMS: dict[_FusedKey, UOp] = {}


def _fused_program(key: _FusedKey) -> UOp:
    if (prog := _FUSED_PROGRAMS.get(key)) is None:
        source = _fused_source(key)
        out = UOp.placeholder((key.m * key.n,), dtypes.float, 0)
        # Both GELU inputs cover the merged row halves, not just one hardware task.
        rows = (key.m_rows or key.m) if key.gelu_up else key.m
        shape = (key.row_stride * (key.row_offset + rows),)
        inp = UOp.placeholder(shape, dtypes.half if key.in_half else dtypes.float, 1)
        params = UOp.placeholder((_PARAMS,), dtypes.uint64, 2)
        args: tuple[UOp, ...] = (out, inp, params)
        if key.residual:
            # Slot 3 carries the residual: an m*n activation, added inside the dequantise. A norm plan
            # has no slot 3 - its rms multiplier is computed from `x` inside the kernel (M391).
            args += (UOp.placeholder((key.m * key.n,), dtypes.float, 3),)
        if key.pack is not None:
            # The C pack reads planes by address. Bind each producing submit's device output so
            # the scheduler retains both producers when gate and up are in separate buffers.
            first = len(args)
            args += tuple(UOp.placeholder((1,), dtypes.float, first + i)
                          for i in range(2 if key.pack[4] else 1))
        if key.gelu_up:
            args += (UOp.placeholder(shape, dtypes.float, len(args)),)
        renderer = _cpu_renderer()
        sink = UOp.sink(*args, arg=KernelInfo(f"rockchip_linear_{key.m}_{key.n}_{key.k}"))
        info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=tuple(range(1, len(args))),
                       data_links=(('rk_ent', 'rk_ent'),))   # POOL_PRELUDE is in this source unconditionally
        _FUSED_PROGRAMS[key] = prog = UOp(Ops.PROGRAM, arg=info, src=(
            sink, UOp(Ops.LINEAR, src=args),
            UOp(Ops.SOURCE, arg=source), UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(source))))
    return prog


class _FusedInt8Plan:
    """One compiled C function plus its command chain for one fused INT8 Linear.

    The C function writes the quantized activation into an NPU payload mapping and reads the
    int32 planes back out of another, so the plan owns the addresses that make those work.
    They travel in a parameter block rather than in the source, so the source stays a function
    of the geometry alone. The two scratch buffers come from the geometry pools below, so 249
    ffn plans share one plane buffer.
    """

    def __init__(self, dev, m: int, n: int, k: int, depth_in: int, cores: int, column_offset: int,
                 row_stride: int, row_offset: int, k_offset: int, weight_dma: int, w_scale_addr: int,
                 m_rows: int = 0, raw_out: bool = False, in_half: bool = False,
                 payload_stride: int = 0, payload_offset: int = 0, plane_slots: int = 1,
                 plane_offset: int = 0, split_k: int = 0, weight_b_dma: int = 0,
                 weight_handle: int = 0, weight_b_handle: int = 0,
                 private: bool = False, dump_buf=None, in_dump_buf=None, buffer_slot: int = 0,
                 col_tiles: tuple = (), residual: bool = False, norm: bool = False,
                 k2: int = 0, col_wdma: tuple[int, ...] | None = None,
                 pack: tuple | None = None, gelu_up: bool = False, out_half: bool = False):
        self.status = ctypes.c_int(0)
        # Probe for the private three-lane submit; the stock module has no such path and
        # keeps the single-range geometry. One ioctl per plan, not per call.
        shim = _rocket_shim()
        parallel = shim.rk_rocket_lanes(dev.fd.fd) == 3
        self.norm = norm
        self._raw_tensor = None
        # current value of params[9] (1 = the payload arrived pre-quantised)
        self._skip_set = 0
        self.weight_dma, self.weight_b_dma = weight_dma, weight_b_dma
        self.weight_handle, self.weight_b_handle = weight_handle, weight_b_handle
        rows_total = m_rows or m
        n_merged = max((dst + w for dst, _wc, w in col_tiles), default=n) if col_tiles else n
        self.shape = (rows_total, n_merged)
        # The dequantise's output dtype; `OUT_HALF` asks for it on the wide gate/up family only.
        self.out_dtype = dtypes.half if out_half else dtypes.float
        merged_k2 = bool(k2) and m_rows == 2 * m
        header = round_up(rows_total * 4 * (2 if merged_k2 else 1), 64)
        stride = payload_stride or k
        # A shared stride (`stride > k`) is the FFN pack's one-payload-for-three-groups form. The
        # row-half chains below must then address the second half at `m*stride`, not `m*k`; both
        # sites do, so the only remaining requirement is that the pack wrote `rows*stride` codes.
        if private:
            # Probe-only: private buffers survive the forward, unlike the shared pools which the
            # next layer overwrites. That is what made the earlier 28.7 probe unreadable (M135).
            # Carved from the build-time arena, not dev.allocate: an allocation here moves every
            # later mapping and changes the model's logits (M150).
            self.payload = _split_carve(dev, round_up(rows_total * 4, 64) + rows_total * stride)
            self.out = _split_carve(dev, rows_total * n_merged * 4 * plane_slots)
            dev.sync(self.payload, rk.RKNPU_MEM_SYNC_TO_DEVICE)
            dev.sync(self.out, rk.RKNPU_MEM_SYNC_TO_DEVICE)
        else:
            self.payload = _payload_buffer(dev, rows_total, stride, 2 if merged_k2 else 1)
            self.out = _plane_buffer(dev, rows_total, n_merged, plane_slots, buffer_slot)
        # Set by the SDK branch below and never reset afterwards: `key.sdk` is what selects the
        # blocked dequantise index for the SDK body's (n/4, m, 4) plane.
        sdk = False
        if col_tiles:
          # One submit for every (row half, column tile): `int8_task_plan_multi` bakes each source's
          # own lhs/rhs/dst into the register program, and its docstring states the contract this
          # uses - "callers that want one buffer must give disjoint column ranges. Parity is
          # column-for-column". Disjoint here means planes at `(g*n_merged + dst_col)*m`, which is
          # exactly where the dequantise reads them. Verified for this geometry: 4 sources at
          # m=64,k=3072,n=12288/4096 give 12 tasks, tasks%3==0.
          regions = 2 if m_rows else 1
          # `col_wdma` (optional) carries a per-tile weight base, for chained tiles that are NOT
          # slices of one packed matrix - the head's 6 x 24384 groups, each its own pack_weight_int8
          # result (`:1513-1514`). Nothing passes it yet; when it is None the arithmetic below is
          # unchanged, so this is inert until the caller opts in. No allocation moves (M150).
          # Materialised, not a generator: the `regions` loop below reads it once per row half, and a
          # generator is exhausted by the first pass - which built 2 of 4 sources and crashed phi3-38b
          # in the part_tables guard (M436/M437). Same arithmetic, read twice.
          _wdma = col_wdma or tuple(weight_dma + wc * k for _d, wc, _w in col_tiles)
          srcs = tuple((m, w, k, self.payload.dma + header + g * m * k,
                        _wd, self.out.dma + (g * n_merged + dst) * m * 4)
                       for g in range(regions)
                       for (dst, wc, w), _wd in zip(col_tiles, _wdma)) if stride == k else tuple(
                       (m, w, k, self.payload.dma + header + g * m * stride,
                        _wd, self.out.dma + (g * n_merged + dst) * m * 4)
                       for g in range(regions)
                       for (dst, wc, w), _wd in zip(col_tiles, _wdma))
          cmd, task, tasks, core_mask, subcores, part_tables = int8_task_plan_multi(dev, srcs, parallel=parallel)
          # the dequantise uses exactly the parts the chain emitted, in the same order as `srcs`
          # `regions == 2` first: with one region the index below is out of range, and evaluating
          # the `any` before the guard made a 2-tile decode chain raise IndexError (measured).
          if regions == 2:
            # Name the mismatch instead of indexing off the end (phi3-38b crashed here, M436).
            if len(part_tables) != 2 * len(col_tiles):
              raise ValueError(f"expected {2 * len(col_tiles)} part tables for {len(col_tiles)} column tiles "
                               f"across 2 row halves, got {len(part_tables)}")
            if any(tuple(part_tables[i]) != tuple(part_tables[i + len(col_tiles)])
                   for i in range(len(col_tiles))):
              raise ValueError("merged column tiles disagree across row halves")
          col_parts = tuple((dst, wc, tuple(part_tables[i])) for i, (dst, wc, _w) in enumerate(col_tiles))
          parts = col_parts[0][2]
        elif m_rows and m_rows == 2 * m:
          # The payload stores quantised rows k-wide (`codes + row*k`), NOT at the source
          # stride. `m * row_stride` walked past the allocation whenever row_stride != k, which
          # is exactly the ffn_down prefill case (row_stride 9216, k tile 4096): measured 61,952
          # bytes out of bounds, and every one of the 163,840 values in rows 64-127 differed
          # from a plain m=64 plan (median relative error 1.42). `m * k` is row m's start.
          # `payload_offset` is the group's window inside a shared-stride payload (the FFN pack's
          # one-buffer form); it was omitted here, so groups 1/2 submitted group 0's codes.
          cmd, task, tasks, core_mask, subcores, parts = int8_task_plan_multi(dev, (
              (m, n, k, self.payload.dma + header + payload_offset,
               weight_dma + column_offset * k, self.out.dma),
              (m, n, k, self.payload.dma + header + payload_offset + m * stride,
                          weight_dma + column_offset * k, self.out.dma + m * n * 4)), parallel=parallel)
          parts = parts[0]
          col_parts = ()
        elif SDK_PREFILL and (m, n, k) == (128, 12288, 1536) and not split_k and not k2 and m_rows == 0:
          from tinygrad.runtime.ops_rockchip import int8_sdk_task_plan
          cmd, task, tasks, core_mask, subcores, parts = int8_sdk_task_plan(
              dev, m, n, k, self.out.dma + plane_offset,
              self.payload.dma + header + payload_offset, weight_dma + column_offset * k)
          sdk = True
          col_parts = ()
        else:
          # Three parts is one task per core and one round; only wider tiles pay for six. Tiles
          # below 4096 keep the plain 3-core split (narrow qkv/o are faster that way).
          _pp = None
          if m > 1 and n >= 4096:
            _np = 3 if n <= PREFILL_WIDE_3_MAX else PREFILL_WIDE_PARTS
            _wp = (-(-n // _np) + 31) // 32 * 32
            _pp = tuple((i * _wp, min(_wp, n - i * _wp)) for i in range(_np) if i * _wp < n)
          cmd, task, tasks, core_mask, subcores, parts = int8_task_plan(
              dev, m, n, k, cores, self.out.dma + plane_offset,
              self.payload.dma + header + payload_offset, weight_dma + column_offset * k,
              parts=_pp, parallel=parallel)
          col_parts = ()
        # Second chain for the shared-scale split: same geometry, its own weight half, the payload
        # window at +split_k, and the next plane slot. Its address rides in params[10].
        #
        # `sdk` must NOT be reset here. It was, and the reset made every 6-task SDK chain emit the
        # row-major dequantise over a blocked plane: the model's last-token logits moved by a
        # relative RMS of 4.28 against the same path with SDK_PREFILL off (a rounding change is
        # 1e-7). Nothing caught it because `check_sdk_linear.py` reused the cached plan between its
        # two arms - the plan key carried no SDK flag - so its "bitwise" compared SDK with itself.
        cmd_b = task_b = None
        if split_k:
          cmd_b, task_b, tasks_b, mask_b, subcores_b, parts_b = int8_task_plan(
              dev, m, n, split_k, cores, self.out.dma + plane_offset + m * n * 4,
              self.payload.dma + header + payload_offset + split_k,
              weight_b_dma + column_offset * split_k, parallel=parallel)
          if (tasks_b, parts_b, mask_b, subcores_b) != (tasks, parts, core_mask, subcores):
            raise ValueError("split chain geometry disagrees with the first chain")
        if merged_k2:
          _lhs = self.payload.dma + header + payload_offset
          _out = self.out.dma + plane_offset
          cmd, task, tasks, core_mask, subcores, mparts = int8_task_plan_multi(dev, (
              (m, n, k, _lhs, weight_dma + column_offset * k, _out),
              (m, n, k, _lhs + m * stride, weight_dma + column_offset * k, _out + m * n * 4),
              (2 * m, n, k2, _lhs + k, weight_b_dma + column_offset * k2,
               _out + 2 * m * n * 4)), parallel=parallel, in_stride=stride)
          cmd_b = task_b = None
        elif k2:
          cmd, task, tasks, core_mask, subcores, mparts = int8_task_plan_multi(dev, (
              (m, n, k, self.payload.dma + header + payload_offset,
               weight_dma + column_offset * k, self.out.dma + plane_offset),
              (m, n, k2, self.payload.dma + header + payload_offset + k,
                weight_b_dma + column_offset * k2, self.out.dma + plane_offset + m * n * 4)), parallel=parallel)
          cmd_b = task_b = None
        self.owned = (cmd, task, cmd_b, task_b)
        self.key = _FusedKey(
            m=m, n=n_merged, k=k, depth_in=depth_in, header=header, row_stride=row_stride, row_offset=row_offset,
            k_offset=k_offset, column_offset=column_offset, parts=parts,
            payload_stride=stride, plane_slots=plane_slots, split_k=split_k, k2=k2,
            dump=dump_buf is not None,
            in_dump=in_dump_buf is not None,
            payload_size=self.payload.size, out_size=self.out.size, domain=dev.domain,
            core_mask=core_mask, subcores=tuple(value for pair in subcores for value in pair), tasks=tasks,
            m_rows=m_rows, raw_out=raw_out, in_half=in_half, cols=col_parts, residual=residual,
             norm=norm, sdk=sdk, pack=pack, gelu_up=gelu_up, out_half=out_half)
        if _SPLIT_PLAN_LOG is not None and split_k:
            _SPLIT_PLAN_LOG.add((m, n, k, depth_in, split_k, stride, plane_slots, payload_offset))
        if FUSED_TASK_LOG is not None:
            FUSED_TASK_LOG.append((m, n_merged, k, tasks, split_k, k2, m_rows, len(col_parts)))
        self.program = _fused_program(self.key)
        # payload, planes, w_scale, status, task array, payload obj_addr, planes obj_addr, fd,
        # device counter block. A raw BUFFER, not Tensor.empty().realize(): the model's forward
        # runs inside a @function capture, where forcing a realize would execute eagerly.
        self.params = UOp.new_buffer("CPU", _PARAMS, dtypes.uint64)
        lanes = core_mask.bit_count() if parallel else 1
        submit = (shim.rk_rocket_submit, shim.rk_rocket_submit2, shim.rk_rocket_submit3)[lanes - 1]
        submit_fn = ctypes.cast(submit, ctypes.c_void_p).value
        sync_fn = ctypes.cast(shim.rk_rocket_sync, ctypes.c_void_p).value
        ctypes.memmove(self.params.buffer._buf, struct.pack(
            f"<{_PARAMS}Q", self.payload.addr, self.out.addr,
            w_scale_addr, ctypes.addressof(self.status), task.meta.obj_addr,
            self.payload.meta.obj_addr, self.out.meta.obj_addr, dev.fd.fd,
            dev.fused_stats_addr, 0, task_b.meta.obj_addr if task_b is not None else 0,
            ctypes.addressof(dump_buf) if dump_buf is not None else 0,
            ctypes.addressof(in_dump_buf) if in_dump_buf is not None else 0,
            *([0] * 6),   # 13..18 are the in-C pack's six addresses
            task.addr, cmd.meta.obj_addr, self.weight_handle, self.weight_b_handle,
            task_b.addr if task_b is not None else 0,
            cmd_b.meta.obj_addr if cmd_b is not None else 0,
            submit_fn, sync_fn), _PARAMS * 8)

    def _row_key(self, x: Tensor):
      """DISABLED by measurement: sharing saved no wall time.

      Skipping a duplicate qz_row leaves the sync_mem and the submit on that payload, so the
      14.4 ms of duplicated quantise did not reach the clock: measured 1,265.70 ms with sharing
      vs 1,259.09 without (+6.61 ms, i.e. noise on the wrong side). Kept, disabled, so the
      experiment and its verdict are not lost.
      """
      return None

    def _row_key_impl(self, x: Tensor):
      """(payload, input buffer + version, row_offset, k_offset, depth) or None if unknowable.

      Same-(m,k) plans share one payload buffer, so four same-row consumers per layer each
      re-quantise an identical row (96 calls x 0.150 ms). The version is part of the key so a
      rewritten activation can never produce a false hit.
      """
      try:
        b = x.uop.buffer
        return (self.payload.addr, id(b), int(b.meta.version), self.key.row_offset,
                self.key.k_offset, self.key.depth_in)
      except Exception:
        return None

    def __call__(self, x: Tensor, residual: Tensor | None = None, skip_qz: bool = False,
                 out_device: str | None = None, deps: tuple[Tensor, ...] = (), gelu_up: Tensor | None = None) -> Tensor:
        # The ioctl runs at realize time, so a failure is only visible here, on the next call.
        # Failing loud on the next Linear is better than silently returning zeroes.
        if (err := self.status.value) != 0:
            self.status.value = 0
            raise RuntimeError(f"fused Rockchip Linear ioctl failed with {err}")
        # UOp.alloc + Tensor rather than Tensor.empty: the wrapper's dtype/device canonicalisation
        # is 0.03 ms and this runs 323 times per decode token. 2-D so no reshape is needed.
        skip = 0
        k = self._row_key(x) if PAYLOAD_REUSE and not self.key.gelu_up else None
        if k is not None:
          skip = 1 if _QUANTISED.get(k) is not None else 0
          _QUANTISED[k] = True
        # `skip_qz` is the externally-filled payload (ffn_pack_native): the codes and their scales
        # are already in this plan's buffer, so the quantise must not overwrite them. params[9] is
        # the same slot PAYLOAD_REUSE uses and the emitted branch is `if (params[9] == 0)`.
        want = 1 if (skip or skip_qz) else 0
        if want != self._skip_set:
          # `_buf` is the parameter block's address (`prepare` memmoves the whole block into it),
          # so slot 9 is at +72. The previous expression called `from_buffer` on that address,
          # which no arm reached because PAYLOAD_REUSE is off.
          ctypes.memmove(self.params.buffer._buf + 9*8, ctypes.byref(ctypes.c_uint64(want)), 8)
          self._skip_set = want
        out = Tensor(UOp.alloc(self.shape, self.out_dtype, device=out_device or x.device, bind_on_realize=True))
        if skip_qz: _SKIP_QZ_OUT_DEVICES.add(str(out.device))
        # custom_kernel would rebuild the placeholders (0.16 ms for two buffers) and throw them
        # away, because the fxn ignores them and returns the memoised PROGRAM. Bind the CALL
        # directly: 0.02 ms instead of 0.28 ms, 323 times per decode token.
        if self.key.pack is not None:
            if len(deps) != (2 if self.key.pack[4] else 1):
                raise ValueError("packed plan needs one dependency per gate/up submit")
            if self.key.residual and residual is None: raise ValueError("this plan fuses a residual but none was given")
            extras = (residual.uop,) if residual is not None and self.key.residual else ()
            call = self.program.call(out.uop, x.uop, self.params, *extras, *(dep.uop for dep in deps))
        elif self.key.gelu_up:
            if gelu_up is None: raise ValueError("fused GELU needs both gate and up")
            if self.key.residual and residual is None: raise ValueError("this plan fuses a residual but none was given")
            extras = (residual.uop,) if residual is not None and self.key.residual else ()
            call = self.program.call(out.uop, x.uop, self.params, *extras, gelu_up.uop)
        elif self.key.residual:
            if residual is None: raise ValueError("this plan fuses a residual but none was given")
            call = self.program.call(out.uop, x.uop, self.params, residual.uop)
        elif self.key.norm:
            call = self.program.call(out.uop, x.uop, self.params)
        else:
            call = self.program.call(out.uop, x.uop, self.params)
        if self.key.raw_out:
            # `raw_out` skips the dequantise, so nothing writes `out`'s fresh allocation -- the NPU's
            # int32 planes stay in the plan's own buffer. Return a view of that buffer (the caller is
            # logits_native, which reads it as int32), ordered after the submit. The device handle of
            # the same output is kept for a packed consumer's dependency edge.
            self._device_out = Tensor(out.uop.after(call))
            return self._raw_view(call)
        return Tensor(out.uop.after(call))

    def _raw_view(self, call: UOp) -> Tensor:
        # One view per plan, created once: `from_blob` allocates and binds the external pointer, so a
        # fresh view per call leaves the buffer the kernel wrote unbound (measured: only the first
        # tile's planes were ever visible).
        if self._raw_tensor is None:
            # The model's forward runs inside `@function` capture, where `ALLOW_DEVICE_USAGE=0`
            # forbids opening a device. This is one CPU buffer bound to a pointer the plan already
            # owns, created once per plan, so the escape is scoped to the allocation itself.
            with Context(ALLOW_DEVICE_USAGE=1):
                self._raw_tensor = Tensor.from_blob(self.out.addr, self.shape, dtype=dtypes.float, device="CPU")
        return Tensor(self._raw_tensor.uop.after(call))


# Plans outlive the model: the command chain is a few KB and the NPU device frees every
# allocation it owns at finalize. Keyed by id(dev) so a stale plan can never be hit by a new
# device that reused an address.
_FUSED_PLANS: dict[tuple, _FusedInt8Plan] = {}
# which activation rows already have their codes in a given payload (see _row_key)
_QUANTISED: dict[tuple, bool] = {}
#: Devices of the outputs of externally-filled payload calls (`skip_qz`, i.e. the FFN pack). The
#: down projection must stay on the model's device; a CPU view used as the ordering token once put
#: it on the host and cost +290 ms. Instrumentation only.
_SKIP_QZ_OUT_DEVICES: set[str] = set()

# Scratch is shared per geometry rather than per Linear: a per-plan plane buffer would cost
# 2.4 MB for every 64-row ffn plan, i.e. ~600 MB for the 4B. Pooled, the whole model needs one
# payload and one plane buffer per (m, k) and (m, n). Calls are serial and blocking, so no two
# plans are ever in flight together.
_PAYLOAD_POOL: dict[tuple[int, int, int], Any] = {}
_PLANE_POOL: dict[tuple[int, int, int], Any] = {}

# Device access is forbidden inside a @function context (tinygrad/function.py sets
# ALLOW_DEVICE_USAGE=0) and the model's forward runs in one. The device is already open -- the
# packed weight lives on it -- so this is a dict lookup cached per name; tinygrad/llm/kernels/
# amd.py uses the same escape hatch.
_DEVICES: dict[str, Any] = {}


def _device(name: str):
    if (dev := _DEVICES.get(name)) is None:
        with Context(ALLOW_DEVICE_USAGE=1):
            _DEVICES[name] = dev = Device[name]
    return dev


def _payload_buffer(dev, m: int, stride: int, scales: int = 1):
    """fp32 per-row scales in a 64-aligned header, then the int8 codes, in one NPU mapping.

    `stride` is the payload row stride: `k` normally, the full depth for a shared-scale K split.
    """
    key = (id(dev), m, stride, scales)
    if (buf := _PAYLOAD_POOL.get(key)) is None:
        _PAYLOAD_POOL[key] = buf = dev.allocate(round_up(m * 4 * scales, 64) + m * stride)
    return buf


def _plane_buffer(dev, m: int, n: int, planes: int = 1, slot: int = 0):
    """Per-core int32 planes, read straight back by the fused dequantize.

    `planes` > 1 reserves adjacent slots so a split pair can hold both halves before the sum.
    `slot` gives a plan its own buffer from this same allocator instead of sharing the pool: the
    head's raw path reads planes after all eleven submits, so a shared buffer would hold only the
    last tile. The private arena is not an alternative - plans carved from it wrote zeros.
    """
    key = (id(dev), m, n, planes, slot)
    if (buf := _PLANE_POOL.get(key)) is None:
        _PLANE_POOL[key] = buf = dev.allocate(m * n * 4 * planes)
        # New cacheable GEM pages can carry dirty zeroes: clean before the NPU writes, or the
        # following invalidation overwrites the result with zeroes. Later calls only invalidate.
        dev.sync(buf, rk.RKNPU_MEM_SYNC_TO_DEVICE)
    return buf


# A split plan needs a second plane slot and (for the probe) private payload/planes. Allocating
# either during the capture moves every later device mapping, and a 24 KB move alone changes the
# model's logits (mistake.md M150). Both are therefore reserved at model build, in both arms, and
# the split carves from what is already there.
# Probe only: one entry per fused plan, including plans built by `int8_task_plan_multi` that
# `TASK_LOG` does not see. Set by `extra/rockchip/probe_task_counts.py`; None is a no-op.
FUSED_TASK_LOG: list | None = None
_SPLIT_PLAN_LOG: set | None = None
if os.environ.get("SPLIT_PLAN_LOG"):
    import atexit
    _SPLIT_PLAN_LOG = set()
    atexit.register(lambda: print("SPLIT_PLAN_LOG "
                                  "(m,n,k,depth_in,split_k,payload_stride,plane_slots,payload_offset) "
                                  f"distinct {len(_SPLIT_PLAN_LOG)}: {sorted(_SPLIT_PLAN_LOG)}", flush=True))

_BUILD_ARENAS: dict[tuple[int, str], list] = {}
_BUILD_ARENA_BYTES = {"split": 8 << 20, "cmd": 16 << 20, "task": 8 << 20}


def _build_arena(dev, kind: str) -> list:
    key = (id(dev), kind)
    if (state := _BUILD_ARENAS.get(key)) is None:
        flags = rk.RKNPU_MEM_KERNEL_MAPPING if kind == "task" else 0
        buf = dev.allocate(_BUILD_ARENA_BYTES[kind], flags)
        _BUILD_ARENAS[key] = state = [buf, 0]
    return state


def _build_carve(dev, kind: str, nbytes: int):
    from tinygrad.runtime.ops_rockchip import RockchipBuffer
    state = _build_arena(dev, kind)
    arena, offset = state
    start = (offset + 255) & ~255
    if start + nbytes > arena.size:
        raise RuntimeError(f"{kind} arena exhausted: need {nbytes} at {start} of {arena.size}")
    state[1] = start + nbytes
    return RockchipBuffer(arena.addr + start, arena.dma + start, nbytes, arena.meta)


# Task arrays must be real driver objects with RKNPU_MEM_KERNEL_MAPPING; carving them out of a
# KERNEL_MAPPING arena produced an invalid submit (job timeout, soft reset num 6). A pool of
# individually allocated buffers gives the same benefit safely: every allocation happens at
# model build, so no arm allocates at capture.
_TASK_POOL: dict[int, list] = {}
_TASK_POOL_N = 4096


def _task_pool_reserve(dev) -> list:
    if (state := _TASK_POOL.get(id(dev))) is None:
        bufs = [dev.allocate(4096, rk.RKNPU_MEM_KERNEL_MAPPING) for _ in range(_TASK_POOL_N)]
        _TASK_POOL[id(dev)] = state = [bufs, 0]
    return state


def _plan_task_carve(dev, nbytes: int):
    if nbytes > 4096:
        return dev.allocate(nbytes, rk.RKNPU_MEM_KERNEL_MAPPING)
    state = _task_pool_reserve(dev)
    bufs, i = state
    if i >= len(bufs):
        # Long prefill runs build more distinct plans than the pool covers. Growing with a real
        # allocation is correct; the pool only exists so the short bitwise gate never allocates
        # during its capture.
        return dev.allocate(nbytes, rk.RKNPU_MEM_KERNEL_MAPPING)
    state[1] = i + 1
    return bufs[i]


def _build_reserve(dev) -> None:
    """Allocate both arenas. Called at model build, unconditionally, so no arm allocates during
    the capture and the control and split arms see identical device mappings."""
    _build_arena(dev, "split")
    _build_arena(dev, "cmd")
    _task_pool_reserve(dev)


def _split_carve(dev, nbytes: int):
    return _build_carve(dev, "split", nbytes)


def _plan_cmd_carve(dev, nbytes: int):
    return _build_carve(dev, "cmd", nbytes)


from tinygrad.runtime import ops_rockchip as _ops_rockchip

_ops_rockchip.PLAN_ALLOC = _plan_cmd_carve
_ops_rockchip.TASK_ALLOC = _plan_task_carve


def _fused_plan(dev, m: int, n: int, k: int, depth_in: int, cores: int, column_offset: int,
                row_stride: int, row_offset: int, k_offset: int, weight: Tensor, w_scale: Tensor,
                in_half: bool = False, payload_stride: int = 0, payload_offset: int = 0,
                plane_slots: int = 1, plane_offset: int = 0, split_k: int = 0,
                weight_b: Tensor | None = None, private: bool = False,
                dump_buf=None, in_dump_buf=None, raw_out: bool = False,
                buffer_slot: int = 0, col_tiles: tuple = (), residual: bool = False,
                norm: bool = False, k2: int = 0,
                col_wdma: tuple[int, ...] | None = None,
                pack=None, gelu_up: bool = False) -> _FusedInt8Plan:
    weight_dma = weight.uop.buffer._buf.dma
    weight_b_dma = weight_b.uop.buffer._buf.dma if weight_b is not None else 0
    weight_handle = weight.uop.buffer._buf.meta.obj_addr
    weight_b_handle = weight_b.uop.buffer._buf.meta.obj_addr if weight_b is not None else 0
    w_scale_addr = w_scale.uop.buffer._buf
    # Merge only when the tile really splits 3 ways: _matmul_parts collapses to a single part for
    # narrow n (e.g. ssm_beta, n=num_v_heads=32), and the two-source chain needs 3 parts per source.
    # The row-half merge is legal only if every submitted tile splits 3 ways: for a merged-column
    # plan `n` is the combined width (16384 for Phi3's gate/up), which no single call may take, so
    # the decision uses the widest individual tile (12288) instead.
    n_check = max((w for _dst, _wc, w in col_tiles), default=n) if col_tiles else n
    m_task, m_rows = ((64, m) if (m == 128 and (k > 2048 or FORCE_MROWS64)
                                 and len(_matmul_parts(64, n_check, k, 3, True)) == 3) else (m, 0))
    pack_geom = None if pack is None else (pack.rows, pack.half, pack.pw, pack.blocked, pack.separate, pack.silu)
    key = (id(dev), m, n, k, depth_in, cores, column_offset, row_stride, row_offset, k_offset, k2,
           weight_dma, w_scale_addr, in_half, payload_stride, payload_offset, plane_slots,
           plane_offset, split_k, weight_b_dma, private, dump_buf is not None, in_dump_buf is not None,
           raw_out, buffer_slot, col_tiles, residual, norm, pack_geom, gelu_up,
           OUT_HALF and (m, n, depth_in) == (128, 12288, 1536))
    if (plan := _FUSED_PLANS.get(key)) is None:
        # Building a plan allocates, so it needs the device; the first call happens inside the
        # model's @function capture, which forbids that. Once per shape, then cached.
        with Context(ALLOW_DEVICE_USAGE=1):
            _FUSED_PLANS[key] = plan = _FusedInt8Plan(dev, m_task, n, k, depth_in, cores, column_offset,
                                                      row_stride, row_offset, k_offset, weight_dma, w_scale_addr,
                                                      m_rows=m_rows, in_half=in_half, raw_out=raw_out,
                                                      payload_stride=payload_stride,
                                                      payload_offset=payload_offset,
                                                      plane_slots=plane_slots,
                                                      plane_offset=plane_offset,
                                                      split_k=split_k,
                                                      weight_b_dma=weight_b_dma,
                                                      weight_handle=weight_handle,
                                                      weight_b_handle=weight_b_handle,
                                                      private=private, dump_buf=dump_buf, buffer_slot=buffer_slot,
                                                      in_dump_buf=in_dump_buf, col_tiles=col_tiles,
                                                      residual=residual, norm=norm, k2=k2,
                                                       col_wdma=col_wdma, pack=pack_geom, gelu_up=gelu_up,
                                                  out_half=OUT_HALF and (m, n, depth_in) == (128, 12288, 1536))
        if pack is not None:
            # Addresses the C function reads directly. The weight scales are CPU tensors (only the
            # codes are moved to the device), and the plane/payload addresses are the same pooled
            # buffers the gate/up plans already own.
            buf = plan.params.buffer._buf
            base = buf if isinstance(buf, int) else ctypes.addressof(buf)
            ctypes.memmove(base + 13 * 8, struct.pack(
                "<6Q", pack.gate_plane_addr, pack.up_plane_addr, pack.a_gate, pack.a_up,
                _cpu_addr(pack.gate_w), _cpu_addr(pack.up_w)), 48)
    return plan


def _cpu_addr(t: Tensor) -> int:
    """CPU virtual address of a realized tensor's buffer (scales live on the host)."""
    buf = t.uop.buffer._buf
    return buf if isinstance(buf, int) else ctypes.addressof(buf)


# Per-output-width core split, for in-model A/B only (cores=3 is the shipped value everywhere).
# The fused forward hard-codes the default, so this is the single knob a harness can flip without
# touching the CBUF register recipe (which wedged the board at k=9216).
# Prefill column-tile width. 12288 is the shipped value (3 x 4096 over the three cores). The
# alternative is 6144 (2 x 2048 per core), which the bare shape bench measures at 2.25 against 1.94
# TFLOP/s for the gemma4 gate/up geometry; it was neutral in model before the GELU and Q-tiling
# changes, so it is re-testable rather than settled.
PREFILL_TILE_W = 12288
# SDK split-row body for Gemma4's 55 gate/up projections (128x12288x1536). The body is bitwise at
# the exact geometry and 1.702 ms against 2.403 ms per projection, alternating on identical buffers
# in one process (extra/rockchip/check_sdk_body.py): 0.7085x = 38.6 ms over 55 calls. It needs the
# blocked lhs quantiser and the DPU's (n/4, m, 4) output index, both emitted only when this is True.
# Re-enabled after the tiled dequantise took 24.3 ms out of its host penalty. The SDK body buys
# 39.4 ms of device and (row-major dequantise) paid 49.0 ms of host, for a 9.7 ms loss at the wall
# (537.77 standard vs 547.43 SDK, ABBA). With `DQ_TILE` the same A/B reads 528.14 vs 552.43,
# 0.9560x, 3/3 rounds, host -24.55 ms, device unchanged, logits bitwise. The remaining ~25 ms of
# host penalty is not the load width and not the loop order; it is the blocked read itself.
SDK_PREFILL = True
#: A prefill tile at least 4096 columns wide is split into column parts. Three parts (one task per
#: core, one round) is faster up to `PREFILL_WIDE_3_MAX`; six narrower parts win above it. Measured
#: at 600 MHz over a 128-token prefill, 2 warm-ups + 3 runs: 3 parts is Qwen3-0.6B -4.74 ms
#: (4096/6144), Qwen3.5-0.8B -1.77 (7168, 4096) and Qwen2.5-1.5B -8.42 (8960), while 3 parts is
#: TinyLlama +11.36 (11264) and Qwen3.5-2B +9.95 (12288) slower. 8960 is the last measured win.
PREFILL_WIDE_3_MAX = 8960
PREFILL_WIDE_PARTS = 6
CORES_OVERRIDE: dict[int, int] = {}
# Harness knob for in-model core-count A/B, e.g. "4864:2,896:2". Empty keeps the shipped 3.
for _pair in os.getenv("ONPU_CORES_OVERRIDE", "").split(","):
  if ":" in _pair:
    _w, _c = _pair.split(":")
    CORES_OVERRIDE[int(_w)] = int(_c)
# A/B: the ssm_alpha+ssm_beta fusion is suspected of breaking numerics (logits are zero in the
# fused stack while stock Linears give real logits). Set False to grade the unfused path.
FUSE_ALPHA_BETA = True
# A/B: reuse the pooled activation payload when the same row was already quantised. Suspected of
# feeding stale codes to a second consumer of the same activation (block 0 explodes when several
# Linears are fused). Set False to always quantise.
PAYLOAD_REUSE = False
# A/B switch: False routes NPULinear through the raw `packed_matmul_int8` (separate quantise,
# submit, dequantise) instead of the fused C wrapper, so the k-proportional excess on
# 2560x4096 can be attributed to the wrapper or to the device submit.
FUSED_CALL = os.getenv("ONPU_FUSED_CALL", "1") != "0"
HEAD_FUSED_ARGMAX = HEAD_FUSED_ARGMAX and FUSED_CALL
# attn_qkv+attn_gate fusion: 4096 + 8192 = 12288, exactly the prefill three-core width, so it fits
# one prefill submit and one decode submit. Recorded measurement before this switch existed:
# decode -0.71 ms and 283 -> 259 submits per token. It was held back only by a one-sample prefill
# spot-check moving the wrong way, not by a failed A/B. Enabled for decode work; the prefill A/B
# (`prefill_ab.py`) remains the gate that can turn it back off.
FUSE_QKV_GATE = True
# gate/up as one 18432-column submit (2 x 9216; the reference's shape is 18432). Exact by
# construction: one fp32 scale per output row survives the concatenation, and the activation is
# quantised once instead of twice with the same per-row max. 18432 still exceeds the 12288 prefill
# width, so prefill splits it into two submits either way -- the saving is decode-only.
FUSE_GATE_UP = True
# Fold the 64-wide alpha/beta pair into the qkv+gate tile: 12288 + 64 = 12352, which is the
# reference's own shape (`rockchip_int8_1_12352_2560`, 24 calls/token). Exact by the same row-scale
# argument as both parts individually.
FUSE_QKV_GATE_AB = True
# Every dtype that reaches the fused C call, counted. The emitted kernel reads `const float *`, and
# GDN hands these projections fp16 (model.py:785), so an fp16 buffer here is not a precision
# difference -- it is a different array read at the wrong length (mistake.md M99). This counter is how
# the cast below proves it fired; without it the fix would be indistinguishable from a no-op.
FUSED_INPUT_DTYPES: collections.Counter = collections.Counter()


K_SPLIT_4096 = False   # shipped: split disabled
# Restrict the split to linears of these depths (None = all). Diagnostic only: the in-model gate
# fails while every isolated test passes, so this narrows the failing shape family.
K_SPLIT_DEPTHS: set[int] | None = None
# Diagnostic: on the first paired 4096-deep Linear, also run the single-tile path on the same real
# activation and keep the difference. The off arm is built at prepare() from the two halves
# concatenated back into the full CNA tile, so it is the exact pre-split kernel.
K_SPLIT_LAYERS: set[int] | None = None
K_SPLIT_PRIVATE = False
_LAYER_SEQ = [0]
SPLIT_PROBE = False
_SPLIT_PROBE_ON: list = []
LAYER1_DUMP: list = []   # control arm: (layer, m, n, ctypes buffer) for the unsplit layer 1
ALL_LAYER_DUMP = False    # diagnostic: dump every depth-4096 layer in both arms
SPLIT_ALLOC_ONLY = False   # diagnostic, default off
# Allocated-but-unsplit control: the shipped full-K weight for a tile whose split plan is also
# built. Without this the control ran the first 2048-half through a 4096-wide call, which is a
# different computation (the previous arm was INVALID for that reason).
_ALLOC_ONLY_FULL: dict[tuple[int, int, int], tuple] = {}
LAYER_DUMPS: list = []    # (layer, m, n, ctypes buffer) for ALL_LAYER_DUMP
_SPLIT_PROBE_OFF: list = []
# Per-geometry device attribution slots (see `fused_stats`): instrumentation only, two stores per
# submit. A geometry not listed reports -1 and is skipped.
_SHAPE_IDS: dict[tuple[int, int], int] = {
    (12288, 2048): 0, (24384, 2048): 1, (8224, 2048): 2, (2048, 2048): 3,
    (2048, 4096): 4, (5120, 2048): 5, (2560, 2048): 6, (4480, 2048): 7,
    # Qwen3.5-0.8B: hidden 1024, ffn 3584
    (24384, 1024): 8, (7168, 1024): 9, (8224, 1024): 10, (1024, 3584): 11,
    (1024, 2048): 12, (5120, 1024): 13, (4480, 1024): 14,
    # Gemma4-E2B prefill families, measurement only: no other model uses these ids in one run.
    # hw lands at [16+id] and calls at [56+id]; ids are capped at 22 because a submit-wall
    # write for id i lands at [24+i], which collides with [16+j] for j = i+8.
    (12288, 1536): 15, (1536, 4096): 16, (1536, 2048): 17, (1536, 512): 18,
    (24384, 1536): 19, (2048, 1536): 20, (2560, 1536): 21, (5120, 1536): 22,
}

_SPLIT_PROBE_TILES: dict[tuple[int, int], tuple[Tensor, Tensor]] = {}
_SPLIT_PROBE_RESULTS: list[tuple[int, int, Tensor, Tensor]] = {}


def _fused_split_pair(dense: Tensor, wA: Tensor, wB: Tensor, scales: Tensor, columns: int, device: str,
                      m: int, row_offset: int = 0, k_offset: int = 0, column_offset: int = 0,
                      cores: int = 3, private: bool = False, dump_buf=None, in_dump_buf=None,
                      build_only: bool = False):
    """A 4096-deep INT8 Linear as two 2048-deep submits inside ONE C function.

    One quantisation over the full depth (one row scale), two `int8_task_plan` chains reading
    windows of that payload, planes summed in int32, dequantised once. Bit-identical to the single
    4096-deep call (proved: max int diff 0), and no second captured program: the params block
    carries the second chain's address.
    """
    dev = _device(device)
    n = round_up(columns, 32)
    half = wA.shape[1] * 32
    k_total = 2 * half
    in_half = dense.dtype is dtypes.half
    plan = _fused_plan(dev, m, n, half, k_total, cores, column_offset, dense.shape[1], row_offset,
                       k_offset, wA, scales, in_half, payload_stride=k_total,
                       plane_slots=2, split_k=half, weight_b=wB, private=private, dump_buf=dump_buf,
                       in_dump_buf=in_dump_buf)
    if SPLIT_PROBE:
        _SPLIT_PROBE_ON.append((plan, dump_buf, in_dump_buf))
    # build_only separates "the plan's buffers exist" from "a split call entered the capture
    # graph". The previous control built the plan AND called it, so it could not tell them apart.
    return plan if build_only else plan(dense)


def packed_matmul_int8_fused(dense: Tensor, weight: Tensor, w_scale: Tensor, columns: int, device: str,
                             m: int, row_offset: int = 0, k_offset: int = 0, column_offset: int = 0,
                             cores: int = 3, dump_buf=None, raw_out: bool = False,
                             plan_out: list | None = None, private: bool = False,
                             buffer_slot: int = 0, residual: Tensor | None = None,
                             col_tiles: tuple = (), col_wdma: tuple[int, ...] | None = None,
                             pack=None, gelu_up: Tensor | None = None) -> Tensor:
    """One INT8 matmul as a single C call: quantize, NPU submit, dequantize.

    `dense` is the whole (rows, depth) activation and `row_offset`/`k_offset`/`m` select the
    tile, so a ragged K tile never has to be materialised as a strided host copy. Bit-exact
    with `packed_matmul_int8`: same per-row max and 1e-8 floor, same `__builtin_nearbyintf`
    codes, same unfused `(float)src * a * w_scale` chain.

    `pack`, when given, is an `ffn_pack_native.Pack` for exactly this call's K group: it writes the
    int8 codes and their per-row scales into this plan's own payload (a CPU mapping of the NPU
    buffer, so the sync in the C function uploads it), and the quantise is skipped. `dense` then
    only supplies the geometry - the pack's token views the gate/up plane buffer and is never read.

    The activation's own dtype is part of the plan: fp32 and fp16 each get a kernel that dereferences
    that type, so an fp16 buffer is never read as `float *` (mistake.md M99). An fp16 activation is
    read directly rather than cast to fp32 first -- the cast cost 96 kernels and 5.3 ms per decode
    token, and `(float)h` is exact, so the int8 codes are unchanged.
    """
    FUSED_INPUT_DTYPES[str(dense.dtype)] += 1
    if dense.dtype not in (dtypes.float, dtypes.half):
        dense = dense.float()
    in_half = dense.dtype is dtypes.half
    k = weight.shape[1] * 32
    n = round_up(columns, 32)
    if w_scale.shape[0] < column_offset + n:
        raise ValueError(f"w_scale has {w_scale.shape[0]} entries but the call needs {column_offset + n}")
    if pack is not None:
        # In-C pack: the down plan's own C function reads the gate/up planes from params 13..18,
        # writes this plan's payload, then submits. `dense` is the block's real activation (the FFN
        # input), so the plan's output stays on the model's device and the pack adds no pass and no
        # token. `row_stride` is `dense.shape[1]` only to size the input placeholder, which the pack
        # variant never reads; the geometry that matters (k, k_offset) comes from the weight tile.
        # `depth_in` is the quantise/dequantise depth, not just a placeholder size: passing
        # `dense.shape[1]` (the whole activation) instead of the group slice `min(k, depth-k_offset)`
        # gave the pack plan a different geometry from the shipped one, and the two then accumulated
        # the down projection differently - measured as 6466 of 196608 down outputs differing by one
        # ulp with bitwise-identical codes and scales (`check_ffn_pack_model.py`, EXTREME=1).
        # The dump buffer is part of the plan's contract when the diagnostic is on: it is created with
        # the Pack (so it exists at capture) and passed here, not injected by a wrapper later.
        if getattr(pack, "vals_buf", None) is not None:
          dump_buf = pack.vals_buf
        if FFN_PACK_WIDE and getattr(pack, "separate", False):
          # All groups key the payload pool on (rows, stride), so one stride = one buffer. The
          # stride is the activation depth `half` (see `_full_depth` above), not 2*half: the wide
          # down groups read windows [0,4096) of a 12288-deep payload, and a 24576 stride would
          # place groups 1/2 outside the pack's write.
          pack_stride = pack.half
          pack_offset = k_offset
        else:
          pack_stride, pack_offset = 0, 0
        pack_depth = max(0, min(k, dense.shape[1] - k_offset))
        plan = _fused_plan(_device(device), m, n, k, pack_depth, cores, column_offset,
                           dense.shape[1], row_offset, k_offset, weight, w_scale,
                           False, dump_buf=dump_buf, raw_out=raw_out, private=private,
                           payload_stride=pack_stride, payload_offset=pack_offset,
                           buffer_slot=buffer_slot, col_tiles=col_tiles, col_wdma=col_wdma,
                           residual=residual is not None and not raw_out, pack=pack)
        if plan_out is not None:
            plan_out.append(plan)
        pack.fills.append((k_offset, k))
        # The group that fills last owns the buffer's contents; record its width so a reader takes the
        # scale tail at `rows * k` of THAT group, not of the first packed plan (M595).
        pack.dump_dep = k
        type(pack).emitted += 1
        return plan(dense, residual, deps=pack.deps)
    depth_in = max(0, min(k, dense.shape[1] - k_offset))
    plan = _fused_plan(_device(device), m, n, k, depth_in, cores, column_offset, dense.shape[1],
                       row_offset, k_offset, weight, w_scale, in_half, dump_buf=dump_buf, raw_out=raw_out,
                       private=private, buffer_slot=buffer_slot, col_tiles=col_tiles, col_wdma=col_wdma,
                        residual=residual is not None and not raw_out, gelu_up=gelu_up is not None)
    if plan_out is not None:
        plan_out.append(plan)
    return plan(dense, residual, gelu_up=gelu_up)


def packed_matmul_int8_fused_cols(dense: Tensor, weight: Tensor, w_scale: Tensor,
                                  tiles: tuple[tuple[int, int, int], ...], device: str, m: int,
                                  row_offset: int = 0, k_offset: int = 0, cores: int = 3) -> Tensor:
    """One INT8 Linear whose column tiles write disjoint ranges of ONE output buffer.

    `tiles` is `(dst_col, weight_col, width)` per tile. The quantisation is still the single pass over
    the full depth, so the codes and the per-row scale are exactly the ones two separate calls
    produce; every tile's GEMM and dequantise is unchanged. What is removed is the `Tensor.cat` that
    assembled the tiles plus the extra submit: `int8_task_plan_multi` puts every (row half, tile) in
    one chain - 12 tasks for the Phi3 geometry (m=128 at k=3072, 12288 + 4096).

    Why this is exact rather than approximate: the quantise is per row over the full K and feeds all
    tiles from one payload, and a tile's output column depends only on its own weight rows and its own
    K reduction order, which this does not touch. The gate is therefore bitwise equality against the
    two-call-plus-cat path (`docs/rknpu/results/phi3-cols/check_cols.py`).
    """
    FUSED_INPUT_DTYPES[str(dense.dtype)] += 1
    if dense.dtype not in (dtypes.float, dtypes.half):
        dense = dense.float()
    n = max(dst + w for dst, _wc, w in tiles)
    k = weight.shape[1] * 32
    depth_in = max(0, min(k, dense.shape[1] - k_offset))
    if w_scale.shape[0] < max(wc + w for _dst, wc, w in tiles):
        raise ValueError(f"w_scale has {w_scale.shape[0]} entries but the call needs "
                         f"{max(wc + w for _dst, wc, w in tiles)}")
    plan = _fused_plan(_device(device), m, n, k, depth_in, cores, 0, dense.shape[1],
                       row_offset, k_offset, weight, w_scale, dense.dtype is dtypes.half,
                       col_tiles=tiles)
    return plan(dense)


def packed_matmul_int8_ktiles(dense: Tensor, weight_a: Tensor, weight_b: Tensor, scales_pair: Tensor,
                              columns: int, device: str, m: int, row_offset: int = 0,
                              k_offset: int = 0, cores: int = 3) -> Tensor:
    """K beyond the 4096 wall as ONE submit carrying both tiles. Bitwise vs `p0 + p1` (0 of 896 differ at
    n=896, k=4096+768) and one submit instead of two. `scales_pair` is [a0 x n, a1 x n], concatenated in
    `prepare` because this runs inside a `@function` capture where device use is disallowed."""
    dev = _device(device)
    n = round_up(columns, 32)
    k_a = weight_a.shape[1] * 32
    k_b = weight_b.shape[1] * 32
    plan = _fused_plan(dev, m, n, k_a, k_a, cores, 0, dense.shape[1], row_offset, k_offset,
                       weight_a, scales_pair, dense.dtype is dtypes.half,
                       payload_stride=k_a + k_b, plane_slots=2, weight_b=weight_b, k2=k_b)
    return plan(dense)


def packed_matmul_int8_ktiles_prefill(dense: Tensor, weight_a: Tensor, weight_b: Tensor, scales_pair: Tensor,
                                      columns: int, device: str, m: int, row_offset: int = 0,
                                      cores: int = 3) -> Tensor:
    """K beyond the 4096 wall for prefill rows as ONE submit: 9 mixed-m tasks instead of two submits.

    The recipe refuses m>64 above k=2048, so the first tile rides as its two 64-row halves and the
    second as one m-row task. Both tiles live in one payload row, so the CNA input stride is the
    payload stride, not `k` (`in_stride`).
    """
    dev = _device(device)
    n = round_up(columns, 32)
    k_a = weight_a.shape[1] * 32
    k_b = weight_b.shape[1] * 32
    plan = _fused_plan(dev, m, n, k_a, k_a, cores, 0, dense.shape[1], row_offset, 0,
                       weight_a, scales_pair, dense.dtype is dtypes.half,
                       payload_stride=k_a + k_b, plane_slots=2, weight_b=weight_b, k2=k_b)
    return plan(dense)


class NPULinear:
    #: `__call__` takes an optional residual and adds it inside the dequantise (model.py's `project`).
    accepts_residual = True
    #: `__call__(x, split_at=w)` returns the two halves when `w` falls on a column-tile boundary.
    accepts_split = True
    #: `__call__(x, pack=p)` takes a pre-quantised payload (`ffn_pack_native.Pack`) per K tile.
    accepts_pack = True
    """Drop-in nn.Linear replacement; weights packed once, rows, columns and K tiled."""

    def __init__(self, linear: nn.Linear):
        self.layer_index = _LAYER_SEQ[0]; _LAYER_SEQ[0] += 1
        self.weight, self.bias = linear.weight, linear.bias
        self.columns, self.depth = self.weight.shape
        # Column tile width, TILE by default. A fused gate/up sets it to the gate width so the tile
        # boundary coincides with the split its consumer makes: otherwise the two pieces have to be
        # cat'ed and then sliced across that boundary, which tinygrad lowers into a select that reads
        # BOTH pieces for every element (Qwen2.5's E_128_4480_4: 21.83 ms, 611 MB at 28 GB/s).
        self.tile = getattr(linear, "tile_width", TILE)
        self.plain_silu = getattr(linear, "plain_silu", False)
        self.grids = [self.tile]
        # (grid, c0, k0, codes, scales): an aligned tile packs BOTH the aligned grid (prefill) and
        # the TILE grid (decode, which was measured 1.5% faster), so the lookup must know which.
        self.packed: list[tuple[int, int, int, Tensor, Tensor]] = []
        self.device = "ROCKCHIP"

    def prepare(self, domains: _Domains) -> None:
        if self.weight is None:
            return
        self.packed.clear()
        self.device = domains.place(round_up(self.columns, 32) * round_up(self.depth, 32))
        # Reserve what a k=4096 split would allocate, unconditionally: enabling the split must not
        # move the device allocator (M150).
        _build_reserve(_device(self.device))
        # Both grids only when the linear fits ONE base tile: then the decode grid is a second, small
        # entry. A wider linear (Gemma4's 24576-wide gate/up) keeps the aligned grid alone -- packing
        # both doubled its footprint past the NPU's IOVA space (DRM_IOCTL_RKNPU_MEM_CREATE, EFAULT).
        grids = (sorted({self.tile, TILE}) if (self.tile != TILE and not SPLIT_PROBE and self.columns <= TILE)
                 else [self.tile])
        self.grids = grids
        for grid in grids:
         for c0 in range(0, self.columns, grid):
            n = min(grid, self.columns - c0)
            for k0 in range(0, self.depth, K_TILE):
                k = min(K_TILE, self.depth - k0)
                tile = self.weight[c0:c0 + n, k0:k0 + k].contiguous()
                # INT8 only accepts K on a 512 multiple, so a ragged K tile is padded.
                padded = _int8_padded_depth(k)
                # Same pool entry a k=4096 split plan would ask for, created at build in BOTH arms
                # (outside the K_SPLIT_4096 test): enabling the split must not allocate at capture.
                if padded == 4096:
                    # Both pool entries the two arms ask for (unsplit: 1 slot, split: 2), so the
                    # control and the split arm allocate exactly the same set.
                    for _slots in (1, 2):
                        _plane_buffer(_device(self.device), 1, round_up(n, 32), _slots)
                if (K_SPLIT_4096 and padded == 4096
                        and (K_SPLIT_DEPTHS is None or self.depth in K_SPLIT_DEPTHS)
                        # A layer outside K_SPLIT_LAYERS must keep its single full-K tile. Packing
                        # it as halves made it execute 2x2048 with a dequantise per half, which
                        # sums in fp32 and is NOT bitwise the full-K call -- so a `{1}` gate was
                        # really testing "layer 1 split + 31 layers re-rounded".
                        and (K_SPLIT_LAYERS is None or self.layer_index in K_SPLIT_LAYERS)):
                    padded_tile = tile.pad(((0, 0), (0, padded - k)))
                    halves = pack_weight_int8_ktiles(padded_tile, self.device, 2048)
                    shared = halves[0][2].realize()
                    if SPLIT_ALLOC_ONLY and (K_SPLIT_LAYERS is None or self.layer_index in K_SPLIT_LAYERS):
                        _ALLOC_ONLY_FULL[(self.layer_index, c0, k0)] = tuple(
                            t.realize() for t in pack_weight_int8(padded_tile, self.device))
                    if SPLIT_PROBE and (K_SPLIT_LAYERS is None or self.layer_index in K_SPLIT_LAYERS):
                        # The off arm must be the exact pre-split kernel: pack the same padded tile
                        # once with pack_weight_int8. (Tensor.cat on ROCKCHIP would need a renderer,
                        # and ROCKCHIP has none -- the copy path only.)
                        full, full_scales = pack_weight_int8(
                            tile.pad(((0, 0), (0, padded - k))), self.device)
                        a_codes = halves[0][1].realize()   # lazy COPY until realized
                        _SPLIT_PROBE_TILES[(self.layer_index, c0, k0)] = (
                            full.realize(), full_scales.realize(), a_codes.uop.buffer._buf.dma)
                    for hk0, hcodes, _ in halves:
                        self.packed.append((grid, c0, k0 + hk0, hcodes.realize(), shared))
                    continue
                if PHI3_HALF_SPLIT and self.depth == 3072 and k == 3072:
                    # Two 1536-deep halves sharing one per-row scale (the scale is taken over the
                    # whole row before slicing, so the codes are the ones a single tile would have).
                    halves = pack_weight_int8_ktiles(tile, self.device, 1536)
                    shared = halves[0][2].realize()
                    for hk0, hcodes, _ in halves:
                        self.packed.append((grid, c0, k0 + hk0, hcodes.realize(), shared))
                    continue
                codes, scales = pack_weight_int8(tile.pad(((0, 0), (0, padded - k))), self.device)
                self.packed.append((grid, c0, k0, codes.realize(), scales.realize()))
        # The 4096-wall merge needs [a0 x n, a1 x n] for each (grid, c0) group that has two K tiles.
        # Built here, not in the forward: the forward runs inside a @function capture where
        # ALLOW_DEVICE_USAGE=0 forbids allocating (device.py:32, codegen/__init__.py:499).
        _grp: dict = {}
        for _g, _c, _k0, _codes, _sc in self.packed:
            _grp.setdefault((_g, _c), []).append((_k0, _sc))
        self.wscale_all = {key: (Tensor.cat(*[sc.reshape(-1) for _k0, sc in sorted(v)]).contiguous().realize()
                                 if len(v) == 2 else None)
                           for key, v in _grp.items()}
        # Head-chain site 2: concatenate the per-group scale vectors in COLUMN order and record each
        # group's weight base, so one chained plan can index w_scale[dst + off + j] across all groups.
        # Sort by the integer column key only - sorting the tuples themselves compares Tensors and
        # raises '__bool__ on Tensor is not defined' (measured). Built at prepare time, before capture,
        # so every arm sees the same mapping (M150). Inert until a caller passes it.
        _by_grid: dict = {}
        for _g, _c, _k0, _codes, _sc in self.packed:
            _by_grid.setdefault(_g, []).append((_c, _codes, _sc))
        self.head_scale = {g: (Tensor.cat(*[sc.reshape(-1)
                                            for _c, _co, sc in sorted(v, key=lambda e: e[0])]
                                       ).contiguous().realize() if len(v) > 1 else None)
                           for g, v in _by_grid.items()}
        self.head_dma = {g: tuple(int(co.uop.buffer._buf.dma)
                                  for _c, co, _sc in sorted(v, key=lambda e: e[0]))
                         for g, v in _by_grid.items()}
        self.weight = None  # packed tiles carry everything; the source is the largest live copy

    def _row_key(self, x: Tensor):
      """DISABLED by measurement: sharing saved no wall time.

      Skipping a duplicate qz_row leaves the sync_mem and the submit on that payload, so the
      14.4 ms of duplicated quantise did not reach the clock: measured 1,265.70 ms with sharing
      vs 1,259.09 without (+6.61 ms, i.e. noise on the wrong side). Kept, disabled, so the
      experiment and its verdict are not lost.
      """
      return None

    def _row_key_impl(self, x: Tensor):
      """(payload, input buffer + version, row_offset, k_offset, depth) or None if unknowable.

      Same-(m,k) plans share one payload buffer, so four same-row consumers per layer each
      re-quantise an identical row (96 calls x 0.150 ms). The version is part of the key so a
      rewritten activation can never produce a false hit.
      """
      try:
        b = x.uop.buffer
        return (self.payload.addr, id(b), int(b.meta.version), self.key.row_offset,
                self.key.k_offset, self.key.depth_in)
      except Exception:
        return None

    def head_argmax(self, x: Tensor, dbg: Tensor | None = None):
        """Greedy argmax of this Linear's output straight from the int32 planes, or None.

        Only the head's decode geometry: one row, one K tile per column tile, no bias and no K
        split. Anything else returns None so the caller keeps the logits path. The arithmetic is
        `((float)raw * a) * w` with contraction off, which is what the fused dequantise computes, so
        the index is the same one the logits path would return.
        """
        if not HEAD_FUSED_ARGMAX or self.bias is not None or self.depth > K_TILE: return None
        try:
            from kernels.cpu.logits_native import argmax_tiles, supported as _ok
        except ImportError:
            try:
                from extra.rockchip.kernels.cpu.logits_native import argmax_tiles, _ok
            except ImportError:
                return None
        dense = x.reshape(-1, x.shape[-1]).contiguous()
        if dense.shape[0] != 1: return None
        if HEAD_CHAIN and len(self.head_dma.get(TILE, ())) > 1:
            # All head groups in ONE submit. `col_wdma` carries each group's own packed weight base
            # (they are separate pack_weight results, not slices of one matrix), and the chained
            # dequantise writes group `g` at `(g*n_merged + dst)*m`, so the pieces are slices of one
            # buffer at their column offsets. `_plane_buffer(slot=0)` is this plan's own buffer, so
            # nothing overwrites the earlier groups (the reason the per-tile path needed slot=c0).
            tiles = [(c0, 0, min(TILE, self.columns - c0)) for c0 in range(0, self.columns, TILE)]
            picked = []
            for c0, _wc, _n in tiles:
                e = [q for q in self.packed if q[0] == TILE and q[1] == c0]
                if len(e) != 1: return None
                picked.append(e[0])
            widths = [n for _c, _w, n in tiles]
            wsc = [p[4][0:n] for p, (_c, _w, n) in zip(picked, tiles)]
            wdma = tuple(int(p[3].uop.buffer._buf.dma) for p in picked)
            plans: list = []
            out = packed_matmul_int8_fused(dense, picked[0][3], picked[0][4], TILE, self.device, 1,
                                           column_offset=0, cores=3, raw_out=True, plan_out=plans,
                                           buffer_slot=0, col_tiles=tuple(tiles), col_wdma=wdma)
            plan = plans[0]
            pieces = [Tensor(Tensor.from_blob(plan.out.addr + c0 * 4, (1, n), dtype=dtypes.float,
                                              device="CPU").uop.after(out.uop))
                      for c0, _wc, n in tiles]
            a_addr = plan.payload.addr
            if not a_addr or not _ok(pieces, widths): return None
            idx, logits, best, gidx = argmax_tiles(pieces, wsc, widths, a_addr, dbg)
            return idx if dbg is None else (idx, logits, best, gidx)
        pieces, wsc, widths, a_addr = [], [], [], 0
        for c0 in range(0, self.columns, TILE):
            n = min(TILE, self.columns - c0)
            entries = [e for e in self.packed if e[0] == TILE and e[1] == c0]
            if len(entries) != 1: return None
            _, _, _, weight, scales = entries[0]
            plans: list = []
            pieces.append(packed_matmul_int8_fused(dense, weight, scales, n, self.device, 1,
                                                   column_offset=0, cores=3, raw_out=True,
                                                   plan_out=plans, buffer_slot=c0))
            wsc.append(scales[0:n])
            widths.append(n)
            a_addr = plans[0].payload.addr
        if not a_addr or not _ok(pieces, widths): return None
        idx, logits, best, gidx = argmax_tiles(pieces, wsc, widths, a_addr, dbg)
        return idx if dbg is None else (idx, logits, best, gidx)


    def ffn_gelu_down(self, gate: Tensor, up: Tensor, residual: Tensor | None = None) -> Tensor | None:
        if (not FFN_GELU_QUANT or not FUSED_CALL or K_TILE_SKIP_SECOND
            or (self.depth, self.columns, K_TILE) != (12288, 1536, 4096)
            or self.columns > min(self.tile, PREFILL_TILE_W)
            or gate.shape != up.shape or not gate.ndim or gate.shape[-1] != self.depth or gate.numel() != 128 * self.depth
            or gate.dtype != dtypes.float or up.dtype != dtypes.float or gate.device != "CPU" or up.device != "CPU"):
            return None
        return self(gate, residual=residual, gelu_up=up)

    def __call__(self, x: Tensor, residual: Tensor | None = None, split_at: int | None = None,
                 norm: tuple | None = None, pack=None, gelu_up: Tensor | None = None) -> Tensor:
        shape = x.shape
        # One contiguous (rows, depth) view for the whole call: the fused INT8 path bakes the
        # row and K offsets into the kernel instead of materialising a strided tile.
        dense = x.reshape(-1, shape[-1]).contiguous()
        if gelu_up is not None:
            gelu_up = gelu_up.reshape(-1, shape[-1]).contiguous()
        rows = dense.shape[0]
        if pack is not None and (rows < 2 or split_at is not None):
            raise ValueError("a packed payload needs the plain per-entry path at m > 1")
        # Prefill uses the consumer-aligned grid; decode keeps the TILE grid, measured 1.5% faster
        # (17.593 against 17.321 tok/s on Qwen2.5). Both grids are packed.
        # The grid is the packed-entry key, so it must be one of the two the packer used -- not a
        # width clamped to the columns.
        tile = self.tile if rows > 1 else (TILE if TILE in self.grids else self.tile)
        if norm is not None:
            # Norm-fused call: the quantise applies `(x*rms)*w` before its max scan, so the graph's
            # norm kernel and its pass disappear (see docs/rknpu/results/norm-quant-patch.md). Single
            # column tile and single K tile only - the arithmetic is elementwise, but the plan has one
            # slot (3) for the rms multiplier and the row tiling would have to carry it per block.
            w, eps = norm
            if self.columns > tile or self.depth > K_TILE:
                raise ValueError(f"norm fusion needs one column and K tile: {self.columns} wide, "
                                 f"{self.depth} deep")
            entry = [e for e in self.packed if e[0] == tile and e[1] == 0]
            if len(entry) != 1:
                raise ValueError(f"norm fusion needs exactly one packed entry for grid {tile}, got {len(entry)}")
            _g, _c0, _k0, weight, scales = entry[0]
            if w.dtype is not dtypes.half or w.shape[-1] != self.depth:
                raise ValueError(f"norm weight must be fp16 of depth {self.depth}, got {w.dtype} {w.shape}")
            # The GGUF keeps the rmsnorm weight f32 and the f16 copy is a lazy CAST, so the buffer
            # address below does not exist until it is realized (`w.uop.buffer` asserts otherwise).
            w = w.contiguous().realize()
            plan = _fused_plan(_device(self.device), rows, self.columns, self.depth, self.depth, 3, 0,
                               self.depth, 0, 0, weight, scales, norm=True)
            # params[11] = the static fp16 weight, params[12] = eps (low 32 bits). The multiplier
            # itself is computed from `x` inside the kernel, so no tensor argument is passed.
            buf = plan.params.buffer._buf
            base = buf if isinstance(buf, int) else ctypes.addressof(buf)
            wb = w.uop.buffer._buf
            ctypes.memmove(base + 11 * 8, ctypes.byref(ctypes.c_uint64(
                wb if isinstance(wb, int) else ctypes.addressof(wb))), 8)
            ctypes.memmove(base + 12 * 8, ctypes.byref(ctypes.c_uint32(
                struct.unpack("<I", struct.pack("<f", float(eps)))[0])), 4)
            # The plan returns a flat (rows, columns) buffer, so this branch has to repeat the tail
            # the general path runs: restore the caller's shape and add the bias. Returning the plan
            # directly dropped the bias (Qwen2's qkv has one) - `probe_norm_quant` fed a bias-free
            # plan on both arms, so it could not see it; the in-model logits did (mistake.md M390).
            out = plan(dense)
            out = out.reshape(*shape[:-1], self.columns)
            if self.bias is not None: out = out + self.bias
            return out
        # `residual` is the block's stream, fused into the dequantise of the plan that produces the
        # whole output. That needs one row block, one column tile and one K tile: with two K tiles the
        # graph adds the dequantised partials and folding the residual into the last one changes the
        # fp32 summation order (not bitwise). Anything else falls back to `out + residual`.
        res_dense = None
        _res_used = False
        if residual is not None and self.bias is None and self.columns <= TILE:
            res_dense = residual.reshape(-1, self.columns).contiguous()
            if res_dense.shape[0] != rows: res_dense = None
        k_max = round_up(min(K_TILE, self.depth), 32)
        # 65536 is the FP16 CBUF bound (banks = ceil(m*k*2/32768) <= 4). The INT8
        # recipe has no such limit: _int8_matmul_body accepts m<=128 at k<=2048 and
        # m<=64 above that, exact at (64, 2560, 4096) in smoke_int8.py. Applying the
        # FP16 bound to INT8 made a 128-token prefill take 8 weight passes instead
        # of 2, which is why our prefill NPU time exceeds the reference's whole run.
        if PHI3_HALF_SPLIT and self.depth == 3072:
            k_max = 1536   # the tile depth, not the Linear's: halves are 1536 deep
        row_tile = 128 if k_max <= 2048 else 64
        out_rows = []
        # Only merge when the tile splits 3 ways: narrow n (e.g. ssm_beta, n=32) yields a single
        # part, and a 128-row task is illegal at k>2048 anyway.
        # The probe must ask about every PIECE this loop will submit, not the whole tile: prefill
        # splits tiles into 12288-wide pieces, and a fused tile can end in a narrow tail (12352 ->
        # 12288 + 64) that cannot take a 128-row task. Requiring all pieces keeps the merge only
        # where every call supports it; decode (m=1) never reaches this.
        _piece_w = [min(12288, min(tile, self.columns - c0) - col)
                    for c0 in range(0, self.columns, tile)
                    for col in range(0, min(tile, self.columns - c0), 12288)]
        merge = (2 * row_tile if (rows == 2 * row_tile and _piece_w
                                  and all(len(_matmul_parts(row_tile, w, k_max, 3, True)) == 3
                                          for w in _piece_w)) else 0)
        step = merge or row_tile
        # Bound here, not only in the tile branch: a fused-cols row takes `continue` before
        # `pieces = []` runs, and the `split_at` block after this loop reads it. Qwen3.5-4B's wide
        # gate/up takes exactly that path (`UnboundLocalError: pieces`).
        pieces: list = []
        for r0 in range(0, rows, step):
            part = dense[r0:r0 + step]
            width = 24576 if part.shape[0] == 1 else PREFILL_TILE_W
            # One fused call covering every column tile: they write disjoint ranges of one output
            # buffer, so the assembly copy and one submit per row tile disappear. Only for the shape
            # this was measured on - one packed K tile, one column group, prefill - where the tile's
            # output column equals its weight column. Bitwise against the two-call-plus-cat path
            # (docs/rknpu/results/phi3-cols/check_cols.py).
            _cols = [(c0 + col, min(width, min(tile, self.columns - c0) - col))
                     for c0 in range(0, self.columns, tile)
                     for col in range(0, min(tile, self.columns - c0), width)]
            _one_k = [e for e in self.packed if e[0] == tile and e[1] == 0]
            # `int8_task_plan_multi` builds one chain over 3 cores, so EVERY tile must split 3 ways.
            # A narrow tail cannot: the 4B's fused qkv+gate is 12352 = 12288 + 64, and a 64-wide
            # tile is one part, which the chain reads as a missing core (IndexError). Those keep the
            # two-call path; their copy is 32 KB, not 8 MB.
            _task_m = 64 if (part.shape[0] > 64 and self.depth > 2048) else part.shape[0]
            # the plan's k is the padded tile depth (a 256-deep side projection runs as 512), so the
            # guard must ask about that depth, not the source depth
            _k_plan = _int8_padded_depth(min(self.depth, K_TILE))
            try:
              _ok_parts = all(len(_matmul_parts(_task_m, w, _k_plan, 3, True)) == 3
                              for _c, w in _cols)
            except ValueError:
              _ok_parts = False
            # Only where it was measured to win: the row-halves merge (`merge`) is the geometry that
            # gained 25 ms on Phi3 and held the 4B. At k<=2048 no row merge applies and the 2B read
            # 472.1 against 467.6 on the old path, so those keep two calls.
            if (FUSED_CALL and merge and part.shape[0] > 1 and len(_cols) > 1 and self.columns <= TILE
                    and self.depth <= K_TILE and len(_one_k) == 1 and _ok_parts
                    and not SPLIT_PROBE and not ALL_LAYER_DUMP):
                _, _, _pk, _pw, _ps = _one_k[0]
                out_rows.append(packed_matmul_int8_fused_cols(
                    dense, _pw, _ps, tuple((col, col, w2) for col, w2 in _cols), self.device,
                    part.shape[0], row_offset=r0, k_offset=_pk,
                    cores=CORES_OVERRIDE.get(max(w for _c, w in _cols), 3)))
                continue
            pieces = []
            for c0 in range(0, self.columns, tile):
                n = min(tile, self.columns - c0)
                for col in range(0, n, width):
                    w2 = min(width, n - col)
                    acc = None
                    entries = [e for e in self.packed if e[0] == tile and e[1] == c0]
                    i = 0
                    # Mandatory 4096-depth wall: both K tiles in ONE chain (bitwise, 0 of 896 differ).
                    _wp = getattr(self, "wscale_all", {}).get((tile, c0))
                    if (FUSED_CALL and part.shape[0] == 128 and len(entries) == 2
                            and entries[0][2] == 0 and entries[0][3].shape[1] * 32 > 2048
                            and _wp is not None and not SPLIT_PROBE and not ALL_LAYER_DUMP):
                      acc = packed_matmul_int8_ktiles_prefill(part, entries[0][3], entries[1][3], _wp, w2,
                                                              self.device, part.shape[0], row_offset=r0,
                                                              cores=CORES_OVERRIDE.get(w2, 3))
                      i = len(entries)
                    elif (FUSED_CALL and part.shape[0] == 1 and len(entries) == 2 and entries[0][2] == 0
                            and _wp is not None and not SPLIT_PROBE and not ALL_LAYER_DUMP):
                      acc = packed_matmul_int8_ktiles(part, entries[0][3], entries[1][3], _wp, w2,
                                                      self.device, part.shape[0], row_offset=r0,
                                                      k_offset=0, cores=CORES_OVERRIDE.get(w2, 3))
                      i = len(entries)
                    while i < len(entries):
                        _, pc, pk, weight, scales = entries[i]
                        # A shared-scale pair: same `scales` object, second k offset +2048.
                        # Decode only -- at m>1 the 4096-deep submit is the prefill shape.
                        paired = ((K_SPLIT_4096 and part.shape[0] == 1 and i + 1 < len(entries)
                                   and (K_SPLIT_LAYERS is None or self.layer_index in K_SPLIT_LAYERS)
                                   and entries[i + 1][4] is scales and entries[i + 1][2] == pk + 2048)
                                  # Phi3 prefill: the 1536+1536 pair at m=128 (see PHI3_HALF_SPLIT).
                                  or (PHI3_HALF_SPLIT and self.depth == 3072 and part.shape[0] == 128
                                      and i + 1 < len(entries) and entries[i + 1][4] is scales
                                      and entries[i + 1][2] == pk + 1536))
                        # One C call: quantize + direct ioctl + dequantize. Measured
                        # 1.45-1.60 -> 0.150-0.208 ms of lazy construction per call (8.3-9.7x)
                        # and Qwen2 0.5B paired decode 3.64 -> 7.95 tok/s. Bit-exact at every
                        # 4B geometry (parity_shapes.py, 9/9).
                        if paired:
                          _sdump = ((ctypes.c_float * (part.shape[0] * w2))()
                                    if (SPLIT_PROBE or ALL_LAYER_DUMP) else None)
                          if SPLIT_ALLOC_ONLY:
                            # Build the split plan (buffers, second task array) and discard its lazy
                            # result, then execute the unsplit kernel. Isolates allocation/schedule
                            # from split execution.
                            _fused_split_pair(dense, weight, entries[i + 1][3], scales, w2,
                                              self.device, part.shape[0], row_offset=r0,
                                              k_offset=pk, column_offset=col,
                                              cores=CORES_OVERRIDE.get(w2, 3),
                                              private=True, build_only=True)
                            full = _ALLOC_ONLY_FULL.get((self.layer_index, c0, pk))
                            if full is None:
                              raise RuntimeError(f"SPLIT_ALLOC_ONLY: no full-K tile for layer {self.layer_index} "
                                                 f"c0={c0} k0={pk}; the control would be a different computation")
                            piece = packed_matmul_int8_fused(dense, full[0], full[1], w2, self.device,
                                                             part.shape[0], row_offset=r0,
                                                             k_offset=pk, column_offset=col,
                                                             cores=CORES_OVERRIDE.get(w2, 3))
                          else:
                            piece = _fused_split_pair(dense, weight, entries[i + 1][3], scales, w2,
                                                      self.device, part.shape[0], row_offset=r0,
                                                      k_offset=pk, column_offset=col,
                                                      cores=CORES_OVERRIDE.get(w2, 3),
                                                      private=(SPLIT_PROBE or K_SPLIT_PRIVATE),
                                                      dump_buf=_sdump,
                                                      in_dump_buf=((ctypes.c_float * (part.shape[0] * 4096))() if SPLIT_PROBE else None))
                          if ALL_LAYER_DUMP and _sdump is not None:
                            LAYER_DUMPS.append((self.layer_index, part.shape[0], w2, _sdump))
                          if SPLIT_PROBE and (self.layer_index, c0, pk) in _SPLIT_PROBE_TILES:
                            _pp, _bb, _ib = _SPLIT_PROBE_ON[-1]
                            _pp._probe_full, _pp._probe_scales = \
                              _SPLIT_PROBE_TILES[(self.layer_index, c0, pk)][:2]
                            _pp._probe_layer = self.layer_index
                            _pp._probe_in = _ib
                            # Deferred off arm: run the unsplit kernel on the SAME realized
                            # activation after the forward. Inside the capture it trips
                            # "sibling AFTERs", outside it the buffer is still held.
                            _pp._probe_off = (dense, w2, part.shape[0], r0, pk, col,
                                              CORES_OVERRIDE.get(w2, 3))
                          i += 2
                        elif FUSED_CALL:
                          if K_TILE_SKIP_SECOND and pk > 0:
                            i += 1
                            continue
                          _dump = ((ctypes.c_float * (part.shape[0] * w2))()
                                   if (ALL_LAYER_DUMP or (SPLIT_PROBE and self.layer_index == 1)) else None)
                          # A single K tile is the only case where the residual can ride in the
                          # dequantise without reordering the fp32 sum.
                          _res = res_dense if (res_dense is not None and len(entries) == 1
                                               and r0 == 0 and acc is None and not _res_used) else None
                          if _res is not None: _res_used = True
                          piece = packed_matmul_int8_fused(dense, weight, scales, w2, self.device,
                                                           part.shape[0], row_offset=r0, k_offset=pk,
                                                           column_offset=col,
                                                           cores=CORES_OVERRIDE.get(w2, 3),
                                                            dump_buf=_dump, residual=_res, pack=pack, gelu_up=gelu_up)
                          if _dump is not None:
                            LAYER1_DUMP.append((self.layer_index, part.shape[0], w2, _dump))
                            if ALL_LAYER_DUMP:
                              LAYER_DUMPS.append((self.layer_index, part.shape[0], w2, _dump))
                          i += 1
                        else:
                          piece = packed_matmul_int8(part, weight, scales, w2, self.device,
                                                     cores=CORES_OVERRIDE.get(w2, 3), column_offset=col)
                          i += 1
                        acc = piece if acc is None else acc + piece
                    if acc is None:
                        raise RuntimeError("NPULinear.prepare() was not called")
                    pieces.append(acc)
            # Measured: replacing this cat with per-tile slice copies (`out[:, a:b].assign(p)
            # .realize()` in a loop) made a decode step 262.42 ms against 32.4 -- each realize()
            # splits the capture into its own segment (5931 calls/step, 83.7 ms of python between
            # segments) and adds ten E_8128_3 copies. The N-way select is the cheaper shape.
            out_rows.append(Tensor.cat(*pieces, dim=1) if len(pieces) > 1 else pieces[0])
        if split_at is not None:
            # A fused gate/up is consumed as two halves; when the tile boundary IS that split, hand the
            # halves over directly so the cat (and its 24576-wide pass) never exists. Otherwise `None`,
            # and the caller makes a normal call.
            acc, cut = 0, None
            if len(out_rows) == 1 and len(pieces) > 1:
                for i, pc in enumerate(pieces):
                    acc += pc.shape[1]
                    if acc == split_at: cut = i + 1; break
            if cut is None: return None
            left = Tensor.cat(*pieces[:cut], dim=1) if cut > 1 else pieces[0]
            right = Tensor.cat(*pieces[cut:], dim=1) if len(pieces) - cut > 1 else pieces[cut]
            lead = shape[:-1]
            return (left.reshape(*lead, split_at), right.reshape(*lead, self.columns - split_at))
        out = Tensor.cat(*out_rows, dim=0) if len(out_rows) > 1 else out_rows[0]
        out = out.reshape(*shape[:-1], self.columns)
        if self.bias is not None: out = out + self.bias
        if residual is not None and not _res_used: out = out + residual
        return out


def _walk(obj, visit) -> int:
    """Call visit on every Linear reachable from `obj`; returns the count."""
    count = 0

    def walk(node) -> None:
        nonlocal count
        for name, value in list(vars(node).items()):
            if isinstance(value, (nn.Linear, NPULinear)):
                new = visit(value)
                if new is not value:
                    setattr(node, name, new)
                count += 1
            elif isinstance(value, list):
                for index, item in enumerate(value):
                    if isinstance(item, (nn.Linear, NPULinear)):
                        new = visit(item)
                        if new is not item:
                            value[index] = new
                        count += 1
                    elif hasattr(item, "__dict__"):
                        walk(item)
            elif hasattr(value, "__dict__") and not isinstance(value, (Tensor, dict, str, int, float)):
                walk(value)

    walk(obj)
    return count


def _cat_linears(parts: list) -> nn.Linear:
    """One Linear whose rows are the parts' rows, so `cat(parts_out) == fused(x)`.

    Built with `object.__new__` on purpose: `nn.Linear.__init__` would allocate and fill a random
    (sum(rows) x in) matrix first, which for the qkv group is 10240x2560 of pointless work and
    memory per layer.
    """
    weight = Tensor.cat(*[p.weight for p in parts], dim=0).realize()
    if all(p.bias is not None for p in parts):
        bias = Tensor.cat(*[p.bias for p in parts], dim=0).realize()
    elif any(p.bias is not None for p in parts):
        raise ValueError("fused Linears must agree on whether they have a bias")
    else:
        bias = None
    fused = object.__new__(nn.Linear)
    fused.weight, fused.bias = weight, bias
    return fused


def ffn_gateup_activation(linear, x: Tensor, half: int = 0, layer: int = -1):
  """The FFN's gated activation, computed straight from the gate/up int32 planes, or None.

  Two modes, and they return different things:

  * `FFN_PACK_NATIVE` returns `(token, pack)` - `ffn_pack_native.Pack`, which the down projection
    fills its own int8 payload from, group by group, replacing the gate/up dequantise, the graph's
    GELU/multiply and the down quantise with one pass. `token` is a `(rows, half)` view of the
    block's plane buffer: geometry for the down call, never read.
  * `FFN_TAIL_NATIVE` returns the fp32 `up * gelu(gate)` tensor, which the graph then quantises
    again in the down projection. Measured +36 ms in model against the shipped path (it also
    drops the SDK body, because it submits each half as its own (128, 6144, 1536) plan), so it
    ships off and is kept as the arithmetically-exact reference for the pack.

  Claimed only for the geometry where the planes are one row block with no K split and the two
  halves are either two calls tiled at the gate width (gemma4's 20 wide blocks) or one call of
  `2*half` (its 15 narrow ones). Everything else returns None and keeps the existing path.
  """
  if not (FFN_TAIL_NATIVE or FFN_PACK_NATIVE) or linear.bias is not None:
    return None
  try:
    from kernels.cpu import ffn_tail_native as FT
  except ImportError:
    from extra.rockchip import ffn_tail_native as FT
  half = half or getattr(linear, "tile", 0) // 2
  if half <= 0 or half * 2 != linear.columns or half % 32 or linear.depth > K_TILE:
    return None
  # Also claim qwen2.5-1.5B's fused gate/up (depth 1536, columns 17920), which otherwise runs
  # a separate fp32 gated2 pass over 2 x 8960 planes.
  if FFN_PACK_NATIVE and not (linear.depth == 1536 and linear.columns in (12288, 24576, 17920)):
    # The pack is gated on gemma4-E2B's gate/up shapes (narrow: one 12288-wide plane; wide: two,
    # i.e. 24576 columns), the only geometry it has been through the logits digest on
    # (`abba-pack4-guardfix`, `abba-packl1-guardfix-r2`: `ab0fd5e8`, 297 submits / 1302 tasks). It
    # writes the down projection's int8 payload itself, so it is a numerics-changing arm, and any
    # other model keeps the graph path until its own geometry has its own gate. Declining before the
    # plans are built leaves no dead `raw_out` plan behind.
    return None
  dense = x.reshape(-1, x.shape[-1])
  rows = dense.shape[0]
  if not isinstance(rows, int) or rows < 1:
    return None
  entries = sorted((e for e in linear.packed if e[2] == 0), key=lambda e: e[1])
  # qwen2.5-1.5B's fused gate/up is packed as two 8960-wide prefill halves plus one 17920-wide
  # decode tile; the pack reads the two halves. Other geometries keep the shipped selection.
  split_prefill = (FFN_PACK_NATIVE and rows == 128 and linear.plain_silu
                   and linear.depth == 1536 and linear.columns == 17920
                   and linear.tile == 8960 and len(entries) == 3)
  if linear.columns == 17920 and not split_prefill: return None
  if split_prefill:
    entries = [e for e in entries if e[0] == linear.tile]
  if len(entries) == 1 and entries[0][1] == 0:
    separate, width = False, linear.columns
  elif len(entries) == 2 and [e[1] for e in entries] == [0, half]:
    separate, width = True, half
  else:
    return None
  # Layer-group ablation: decide BEFORE any plan runs, because returning None later would leave the
  # gate/up plans executed and make the model run them a second time on the fallback path.
  global _PACK_SEEN, _TRACE_SEEN
  if PACK_LAYERS is not None:
    print(f"[packtrace] call={_TRACE_SEEN} layer={layer} columns={linear.columns} "
          f"depth={linear.depth} half={half} rows={rows} separate={separate} lin={id(linear)}",
          flush=True)
    _TRACE_SEEN += 1
  if FFN_PACK_NATIVE and PACK_LAYERS is not None and not separate:
    if not (PACK_LAYERS[0] <= layer < PACK_LAYERS[1]):
      return None
  if FFN_PACK_NATIVE and separate and (rows != 128 or not FFN_PACK_SEPARATE
                                       or (layer not in PACK_SEPARATE_LAYERS and not split_prefill)):
    return None
  # `buffer_slot` keeps the two halves in different plane buffers: same-geometry plans share one
  # pooled buffer otherwise, and the second submit would overwrite the first before it is read.
  outs, plans = [], []
  for i, e in enumerate(entries):
    out = packed_matmul_int8_fused(dense, e[3], e[4], width, linear.device, rows, k_offset=0,
                                   column_offset=0, cores=CORES_OVERRIDE.get(width, 3),
                                   raw_out=True, plan_out=plans, buffer_slot=(0 if not separate else e[1]))
    outs.append(out)
  # Views, not allocations: the forward runs inside a @function capture where ALLOW_DEVICE_USAGE=0
  # forbids allocating (the same constraint that makes `prepare` build its buffers up front).
  raw = [o.bitcast(dtypes.int32) for o in outs]
  if separate:
    gate_raw, up_raw = raw
    gate_a, up_a = plans[0].payload.addr, plans[1].payload.addr
    gate_w, up_w = entries[0][4], entries[1][4]
  else:
    # One buffer holding both halves: the up scales start at column `half` of the same tile.
    gate_raw = up_raw = raw[0]
    gate_a = up_a = plans[0].payload.addr
    gate_w = up_w = entries[0][4]
  pw = plans[0].key.parts[0][1] if getattr(plans[0].key, "parts", None) else 4096
  # The SDK split-row body writes the DPU's (n/4, rows, 4) surface; the reader must use that order.
  blocked = getattr(plans[0].key, "sdk", False)
  if FFN_PACK_NATIVE:
    # The packed payload write must land in the payload the DOWN plan reads, so this mode needs the
    # planes and the activation to agree on the row count, with no K split in between. Decode
    # (m=1) keeps the shipped path: it is not what this lever is for, and leaving it alone keeps
    # the prefill A/B a single-variable change.
    if rows < 2 or rows != plans[0].key.m or plans[0].key.m_rows not in (0, rows):
      return None
    try:
      from kernels.cpu import ffn_pack_native as FP
    except ImportError:
      from extra.rockchip import ffn_pack_native as FP
    FP.Pack.ablate = PACK_ABLATE
    if not isinstance(gate_a, int) or not isinstance(up_a, int):
      raise TypeError(f"pack scales must be payload addresses, got {type(gate_a)}/{type(up_a)}")
    # The pack kernel's CALL must be all-CPU (its planes and payload are CPU views), so the two
    # weight-scale tensors are copied to the host here. They are 4 bytes x width - 24 KB per block -
    # and the copy is part of the measured arm; the in-C pack removes it with the token.
    pack = FP.Pack(gate_raw, up_raw, gate_a, up_a, gate_w, up_w,
                   rows, half, pw, blocked, separate, silu=split_prefill,
                   token_addr=plans[0].out.addr, device=linear.device,
                   gate_plane_addr=plans[0].out.addr,
                   up_plane_addr=(plans[1] if separate else plans[0]).out.addr)
    pack.deps = tuple(plan._device_out for plan in plans)
    return x, pack
  act = FT.activation(gate_raw, up_raw, gate_a, up_a, gate_w, up_w, rows, half, separate, pw, blocked)
  return act.reshape(*x.shape[:-1], half)


def fuse_linears(model) -> int:
    """Fuse `attn_q`/`attn_k`/`attn_v` and `ffn_gate`/`ffn_up` into single Linears.

    **MEASURED AND REJECTED -- do not call this.** With 40 groups fused, prefill went
    2,771 -> 3,179 ms (+14.7%) while submits only fell 635 -> 603 and decode improved 3.10 -> 3.14
    tok/s. The fused gate/up weight is 19456 columns, so `prepare` packs a single 24576-column tile
    and the NPU does the same arithmetic over a 24.5%-wider tile; above the 12288 prefill limit the
    call still splits into two submits, so the submit saving never materialises. The float-path
    fusion itself is exact (weights and outputs bit-identical, verified), so this is a tiling
    result, not a correctness one. Kept because the qkv half alone may pay at m==1; re-measure with
    qkv fusion only before using it.

    Why this is exact rather than approximate: `pack_weight_int8` gives **one fp32 scale per output
    row** (`quantize_rows` on the weight), and TILE is 24576 columns, larger than the fused qkv
    width of 10240. So every output row keeps its own scale through the concatenation and the fused
    GEMM produces, column for column, the same codes, scales and K-reduction order as the three
    separate ones. The activation is also quantised **once instead of three times** (same x for all
    three projections), which is exact because the per-row scale depends only on that row of x.

    `ffn_gate`/`ffn_up` are fused too. Their combined width is 19456: above the 12288 three-core
    limit, so prefill splits it back into two submits (same count, but one activation quantisation
    instead of two), and at m==1 the limit is 24576 so decode gets **one** submit instead of two --
    32 fewer submits per token across the 32 blocks.

    Call after the GGUF weights are loaded and before `replace_linears`, so the fused Linear is
    wrapped (and packed) like any other.
    """
    count = 0

    def fuse(node) -> None:
        nonlocal count
        for value in list(vars(node).values()):
            if isinstance(value, (nn.Linear, NPULinear, Tensor, dict, str, int, float)):
                continue
            if isinstance(value, list):
                for item in value:
                    if hasattr(item, "__dict__") and not isinstance(item, (nn.Linear, NPULinear, Tensor)):
                        fuse(item)
            elif hasattr(value, "__dict__"):
                fuse(value)
        # `not hasattr(node, "attn_qkv")` protects blocks that already own a native fused qkv
        # (GatedDeltaNetBlock builds one unless it is KDA, and overwriting it would be a bug).
        if (all(hasattr(node, name) for name in ("attn_q", "attn_k", "attn_v"))
                and not hasattr(node, "attn_qkv")):
            parts = [node.attn_q, node.attn_k, node.attn_v]
            node._qkv_widths = tuple(p.weight.shape[0] for p in parts)
            node.attn_qkv = _cat_linears(parts)
            for name in ("attn_q", "attn_k", "attn_v"):
                delattr(node, name)
            count += 1
        # attn_qkv + attn_gate: 4096 + 8192 = 12288, exactly the prefill width limit, so unlike
        # gate/up (19456) it fits one prefill submit. Decode measured -0.71 ms and 283->259 submits.
        # Gated by FUSE_QKV_GATE because a one-sample prefill spot-check moved the wrong way; the
        # A/B that decides it is extra/rockchip/prefill_ab.py.
        if (FUSE_QKV_GATE and all(hasattr(node, name) for name in ("attn_qkv", "attn_gate"))
                and not hasattr(node, "attn_qkv_gate")):
            qkv, gate = node.attn_qkv, node.attn_gate
            if isinstance(qkv, nn.Linear) and isinstance(gate, nn.Linear) and qkv.weight.shape[1] == gate.weight.shape[1]:
                node._qkv_gate_width = qkv.weight.shape[0]
                node.attn_qkv_gate = _cat_linears([qkv, gate])
                delattr(node, "attn_qkv"); delattr(node, "attn_gate")
                count += 1

        # ssm_alpha + ssm_beta: both are Linear(dim, num_v_heads=32) on the same input, 2 submits
        # per GDN layer = 48 per token at 30 us each. The fused width is 64, far below the 12288
        # prefill width, so unlike gate/up this cannot push prefill over a tiling boundary. Exact
        # for the same reason as qkv: one fp32 scale per output row survives the concatenation.
        if (FUSE_ALPHA_BETA and all(hasattr(node, name) for name in ("ssm_alpha", "ssm_beta"))
                and not hasattr(node, "ssm_alpha_beta")):
            alpha, beta = node.ssm_alpha, node.ssm_beta
            # isinstance, not `type(...) is nn.Linear`: this model's projections are
            # `tinygrad.llm.kernels.amd.Linear`, a subclass, so an exact-type check silently
            # matched nothing (measured: 0 of 24 blocks fused).
            if isinstance(alpha, nn.Linear) and isinstance(beta, nn.Linear) and alpha.weight.shape == beta.weight.shape:
                node._alpha_beta_width = alpha.weight.shape[0]
                node.ssm_alpha_beta = _cat_linears([alpha, beta])
                delattr(node, "ssm_alpha"); delattr(node, "ssm_beta")
                count += 1

        # qkv+gate (12288) + alpha/beta (64) -> one 12352 submit, the reference's GDN shape.
        if (FUSE_QKV_GATE_AB and hasattr(node, "attn_qkv_gate") and hasattr(node, "ssm_alpha_beta")
                and not hasattr(node, "attn_qkv_gate_ab")):
            qg, ab = node.attn_qkv_gate, node.ssm_alpha_beta
            if isinstance(qg, nn.Linear) and isinstance(ab, nn.Linear) and qg.weight.shape[1] == ab.weight.shape[1]:
                node._qkv_gate_ab_split = qg.weight.shape[0]
                node.attn_qkv_gate_ab = _cat_linears([qg, ab])
                delattr(node, "attn_qkv_gate"); delattr(node, "ssm_alpha_beta")
                count += 1

        # gate/up: 18432 = 2 x 9216 for this checkpoint. The recorded "+14.7% prefill" was measured
        # at fused width 19456 (a different model); at 18432 prefill runs and still splits into
        # 12288 + 6144, so the submit saving is decode-only (mistake.md M128).
        if (FUSE_GATE_UP and all(hasattr(node, name) for name in ("ffn_gate", "ffn_up"))
                and not hasattr(node, "ffn_gateup")):
            parts = [node.ffn_gate, node.ffn_up]
            node._gateup_width = parts[0].weight.shape[0]
            node.ffn_gateup = _cat_linears(parts)
            cfg = getattr(node, "config", None)
            node.ffn_gateup.plain_silu = (cfg is not None and cfg.ffn_activation in ("silu", "")
                                          and cfg.swiglu_alpha == 1.0 and cfg.swiglu_limit is None
                                          and cfg.swiglu_up_bias == 0.0 and cfg.situ is None)
            # Tile the fused GEMM at the gate width so `[..., :w]` and `[..., w:]` are each one piece.
            # Only where the merged-column path cannot apply anyway: that path needs ONE weight and
            # scales buffer covering every tile (`len(_one_k) == 1`), and it requires `merge`, i.e.
            # rows == 2*row_tile, which for depth <= 2048 means 256 rows and never happens at a
            # 128-token prefill. Deeper linears (Gemma2 2304, Phi3 3072) keep the old grid.
            # ... and only when the fused width already exceeds one 12288-wide piece, which is where
            # the uneven cut (Qwen2.5: 12288 + 5632) costs: a gate/up that fits in one piece
            # (Qwen2-0.5B: 9728) is faster as one call, measured 141.62 -> 153.13 when split.
            if (parts[0].weight.shape[1] <= 2048 and node.ffn_gateup.weight.shape[0] > 12288
                    and node._gateup_width <= TILE):
                node.ffn_gateup.tile_width = node._gateup_width
            for name in ("ffn_gate", "ffn_up"):
                delattr(node, name)
            count += 1

    fuse(model)
    return count


def replace_linears(model) -> int:
    """Swap every nn.Linear reachable from `model` for NPULinear; returns the count.

    Also installs the FFN hook. The guard here read `if FFN_TAIL_NATIVE:` only, so turning on
    `FFN_PACK_NATIVE` left `model.FFN_TAIL_ACTIVATION` at None and the pack was never called - two
    "pack on/off" runs were the same configuration, and their 40 ms difference was process-level,
    not the pack (M530).
    """
    # Installed unconditionally: `ffn_gateup_activation` returns None unless FFN_TAIL_NATIVE or
    # FFN_PACK_NATIVE is set *at emission time*, so the hook is inert by default, and a switch
    # flipped between two captures changes the graph. Installing it behind a flag made every
    # "pack on" arm captured after preparation a no-op (M530).
    import tinygrad.llm.model as _model
    _model.FFN_TAIL_ACTIVATION = ffn_gateup_activation
    return _walk(model, lambda linear: linear if isinstance(linear, NPULinear) else NPULinear(linear))


def materialize_norms(model) -> int:
    """Realize every rmsnorm weight as a contiguous f16 BUFFER, before any capture.

    The norm-fused quantise reads the weight's address from `params[11]`, and the GGUF hands the
    weight over as a lazy f32->f16 CAST: realizing it later is illegal inside the captured decode
    graph ("usage of device CPU disallowed", measured). Materialising it here is numerics-neutral -
    the f16 value is the same one the graph already used - and costs 2 bytes per element.
    """
    seen, count = set(), 0

    def walk(node):
        nonlocal count
        if id(node) in seen:
            return
        seen.add(id(node))
        attrs = getattr(node, "__dict__", None)
        if not isinstance(attrs, dict):
            return
        for name, value in list(attrs.items()):
            if type(value).__name__ == "RMSNorm" and getattr(value, "weight", None) is not None:
                value.weight = value.weight.cast(dtypes.half).contiguous().realize()
                count += 1
            elif isinstance(value, (list, tuple)):
                for item in value:
                    walk(item)
            elif isinstance(value, Tensor):
                continue
            else:
                walk(value)

    walk(model)
    return count


def prepare_linears(model) -> int:
    """Pack weights for every NPULinear reachable from `model`; returns the count."""
    # `materialize_norms` is NOT called here. It exists for the norm-fused quantise, which was
    # rejected (mistake.md M389/M393), and it crashed gemma4-e2b outright: that model has an RMSNorm
    # with `weight=None`, so the walk died here and the row could not run at all. Re-enabling the
    # fusion requires calling it before the capture - a lazy f32->f16 weight cannot be realized
    # inside one ("usage of device CPU disallowed", M389).

    def prepare(linear):
        if isinstance(linear, NPULinear):
            linear.prepare(_DOMAINS)
            # Packing drops the source weight. Release its cached CPU storage before
            # packing the next linear, while there is still headroom on the board.
            Device["CPU"].allocator.free_cache()
        return linear
    return _walk(model, prepare)


def packed_weight_bytes(model) -> int:
    """Total packed weight bytes reachable from `model`, for the bandwidth budget."""
    total = 0

    def measure(linear):
        nonlocal total
        if isinstance(linear, NPULinear):
            total += sum(w.numel() * w.dtype.itemsize for _, _, _, w, _ in linear.packed)
        return linear

    _walk(model, measure)
    return total


def dump_split_probe() -> int:
    """In-model split check: planes vs the exact integer product, and the C's dequantised output
    vs plane_sum * a_scale * w_scale computed offline.

    The plan is built with private buffers and a private dump buffer (params[11]), so both the
    planes and the output survive the forward (M135).
    """
    import numpy as np
    if not _SPLIT_PROBE_ON:
        print("SPLIT_PROBE: no paired call was reached")
        return 0
    dev = _device("ROCKCHIP")
    Ws: dict[int, "np.ndarray"] = {}
    shown = 0
    for plan, buf, _in in _SPLIT_PROBE_ON:
        if not hasattr(plan, "_probe_full"):
            continue                      # a layer whose tile was not stored
        full, full_sc = plan._probe_full, plan._probe_scales
        if id(full) not in Ws:
            Ws[id(full)] = full.numpy().transpose(0, 2, 1, 3).reshape(
                full.shape[0] * 32, 4096).astype(np.int32)
        W = Ws[id(full)]
        m, n = plan.shape
        praw = np.empty(m * n * 2, np.int32)
        dev.allocator._copyout(memoryview(praw).cast("B"), plan.out)
        pay = np.empty(plan.payload.size, np.uint8)
        dev.allocator._copyout(memoryview(pay).cast("B"), plan.payload)
        scale = float(np.frombuffer(pay[:4].tobytes(), np.float32)[0])
        codes = pay[64:64 + m * 4096].view(np.int8).astype(np.int32)
        planes = praw[:m * n].astype(np.int64) + praw[m * n:]
        expected = W @ codes
        wsc = full_sc.numpy().astype(np.float32)
        deq = (planes.astype(np.float32) * np.float32(scale) * wsc).reshape(m, n)
        line = (f"SPLIT_PROBE layer={getattr(plan, '_probe_layer', -1)} n={n} scale={scale:.9g} planes==expected "
                f"{np.array_equal(planes, expected.astype(np.int64))} "
                f"max|diff|={int(np.abs(planes - expected).max())}")
        if buf is not None:
            got = np.ctypeslib.as_array(buf).reshape(m, n)
            line += (f" | output==expected {np.array_equal(got.view(np.uint8), deq.view(np.uint8))}"
                     f" max|diff|={np.abs(got - deq).max():g}")
            ctx = getattr(plan, "_probe_off", None)
            in_buf = getattr(plan, "_probe_in", None)
            if ctx is not None:
                act, w2, mm, r0, pk, col, cores = ctx
                nn = round_up(w2, 32)
                depth_in = min(4096, act.shape[1] - pk)
                if in_buf is not None:
                    dumped = np.ctypeslib.as_array(in_buf).reshape(mm, 4096).astype(np.float32).copy()
                    ahost = act.numpy().reshape(mm, -1)[:, pk:pk + 4096].astype(np.float32)
                    same_in = np.array_equal(dumped.view(np.uint8), ahost.view(np.uint8))
                    line += (f" | input==construction {same_in}"
                             f" max|diff|={np.abs(dumped - ahost).max():g}")
                    whole = np.zeros((mm, act.shape[1]), np.float32)
                    whole[:, pk:pk + 4096] = dumped
                    feed = Tensor(whole.astype(np.float16) if act.dtype is dtypes.half else whole,
                                  device="CPU").contiguous().realize()
                else:
                    feed = act
                off_plan = _fused_plan(dev, mm, nn, 4096, depth_in, cores, col, act.shape[1],
                                       r0, pk, full, full_sc, act.dtype is dtypes.half)
                off = off_plan(feed).realize().numpy()
                poff = np.empty(off_plan.payload.size, np.uint8)
                dev.allocator._copyout(memoryview(poff).cast("B"), off_plan.payload)
                sc_off = float(np.frombuffer(poff[:4].tobytes(), np.float32)[0])
                codes_off = poff[64:64 + m * 4096].view(np.int8)
                neq = int((codes != codes_off).sum())
                first = int(np.argmax(codes != codes_off)) if neq else -1
                line += (f" | unsplit==split {np.array_equal(off.view(np.uint8), got.view(np.uint8))}"
                         f" max|diff|={np.abs(off - got).max():g}"
                         f" unsplit==host {np.array_equal(off.view(np.uint8), deq.view(np.uint8))}"
                         f" | act scale split={scale:.9g} off={sc_off:.9g} equal={scale == sc_off}"
                         f" codes unequal={neq}/{m * 4096} first={first}")
        print(line)
        shown += 1
    return shown
