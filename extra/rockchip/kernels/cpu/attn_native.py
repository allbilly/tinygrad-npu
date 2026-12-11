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
# The .c bodies live at extra/rockchip/ because the probes outside this package read them there;
# inside kernels/cpu the wrapper sits two levels below that directory.
_SRC = _HERE.parent.parent
H_, KVH_, D_ = 16, 4, 256

_PROGRAM: dict[tuple[int, int], UOp] = {}
# Four KV-group parts through the in-process pool, decode included. Measured on identical buffers at
# used=146: 110.2 us per call against 323.1 serial (2.93x, five ABBA rounds, serial spread 0.3%,
# split spread 12.9%); at used=512 it is 3.16x (356.7 vs 1127.3). The groups write disjoint output
# rows, so the split is bit-exact -- `docs/rknpu/results/attn-port/bench.py` arm D. The reference
# dispatches the same partition at every size (`pool_head_part`, total >= 16).
SPLIT_DECODE = True
# V hoist for the nh==8 arm (tinyllama, qwen2-05b). Bitwise; see attn.c.
# MEASURED +0.74% decode: `ab_tiny_decode.py --arm vhoist`, 4/4 valid pairs, ratios off/on
# 1.0061/1.0075/1.0084/1.0073, on 40.531 ms vs off 40.819 ms, logits bitwise equal over 4 rows.
# The earlier "FLAT, 8/8 pairs 1.0001" verdict came from `ab_vhoist.py`, which toggled the bare-name
# `attn_native` module while `model.py` holds `extra.rockchip.kernels.cpu.attn_native` - a different object, so
# that arm never fired and the comparison was a configuration against itself (M518).
V_HOIST = True
# Four-wide softmax exp2, lane-for-lane bitwise; guarded so an A/B can toggle it in one process.
# MEASURED +0.48% decode: `ab_tiny_decode.py --arm softmaxvec`, 2/2 valid pairs, ratios off/on
# 1.0064/1.0032, on 40.613 ms vs off 40.807 ms, logits bitwise equal over 4 rows. The earlier
# "FLAT, 8/8 pairs" verdict from `ab_softmax.py` had the same wrong-module defect (M518).
SOFTMAX_VEC = True
# Attribution only: "qk"/"pv"/"both" replace that walk with a stub so a probe can size it in
# model. The results are wrong by construction; nothing ships with this set.
ATTN_ABLATE = None
# Attribution only: 1 skips the whole prefill attention call (attn_headgroup8). Results are garbage.
NOATTN8 = False
# nh==2 V hoist (one V load per key for both heads). Bitwise; guarded for the ABBA.
# nh==2 V hoist, bitwise (certified ids identical) but FLAT: 8/8 valid pairs on qwen3-06b read decode
# 0.9989 (3/8) and TTFT 1.0015 (5/8) - the second V read was L2-hot, as the nh==8 arm also found.
V_HOIST2 = False
# Two keys per QK iteration in the prefill group kernel: bitwise, halves the q reloads.
QK2 = False
# Four queries x four keys per block in the prefill QK: bitwise, 1.5 ops/FMA instead of 2.1.
# Four queries x four keys per block, fully unrolled (16 register accumulators). Bitwise. The old
# note called it FLAT from a 564.94-576.87 ms bracket (11.07 ms of drift around a 576 ms prefill, so
# the effect was never resolvable there). Re-measured on the SDK-body tree, four trials per arm at
# 68.4-73.0 C with a 0.8% spread: 521.5 ms against 491.0, i.e. **+30.5 ms slower**. Off.
QK44 = False
# Attribution only: "qk"/"sm"/"pv" stubs one phase of attn_headgroup8 (prefill). Results are garbage.
ATTN8_PHASE = None
# Prefill PV hoisted across the 8 queries: bitwise, one V load per key per 4-lane block.
PVHOIST8 = True
#: Hoisted PV with eight d-lanes per pass instead of four: half the passes over the score array and
#: V, 16 accumulators. Bitwise (each lane still sums j ascending; model logits 262144/262144).
#: Measured with the per-arm ABBA: 519.37 -> 508.88 ms, 0.9798x, 3/3 rounds, host -10.43 ms.
PVH8_D8 = True
#: Four-lane exp2 in the prefill softmax (`RK_SM8VEC`). The decode kernel has had this since
#: `SOFTMAX_VEC`; the prefill path kept the scalar loop. `exp2_vec4` is the scalar sequence lane for
#: lane and the sum stays ascending, so it is bitwise; guarded so the ABBA can toggle it in one
#: process. **Shipped**: `abba-softmax8` off 561.07 / on 545.85 ms, 0.9729x, 3/3 rounds, host
#: -15.47 ms, device +0.25, logits bitwise 262144/262144 (`ab0fd5e8`), 297 submits / 1302 tasks in
#: both arms, arm spreads 0.3% / 2.2%.
SOFTMAX_VEC8 = True
#: Split the hoisted PV's key loop at the block's common causal bound, so the inner loop has no
#: per-query branch and only the last seven keys take the masked path. Each query still sums j
#: ascending with the same product, so it is bitwise; gated on the model's logits digest.
PVSPLIT = False
# Attribution only: 1 skips the whole decode attention call (attn_headgroup).
NOATTND = False
# Attribution only: 1 removes the hoisted prefill PV block, stores included, so it prices that phase
# in model. `RK_SKIPPV8` cannot: it guards the per-query block that `PVHOIST8` already bypasses, so
# its stub is inert (measured 0.06 ms of a 12.0 ms probe kernel).
NOPV8 = False
#: Online-softmax (flash) prefill attention. Numerics-changing by construction (the running rescale
#: changes the summation order), so its gate is relative-RMS logits <= 0.01, never a digest.
PVFLASH = False
# Decode PV hoisted across a 4-head group: bitwise, one V load per key per 4-lane block.
# Decode PV hoist across a 4-head group: bitwise (ids unchanged) but FLAT - 20.837/20.798/20.813/20.818 ms, a
# -0.02 ms effect. Decode V is 128 keys x 64 dim x 2 B = 16 KB and already hot, so the PV half is not where the
# 0.79 ms of exposed decode attention lives.
PVHOISTD = False
# fp16 PV for the fp32-head geometries (qwen2-05b 7:1 / dim 64). NUMERICS-CHANGING: gate with ppl_gate.
F16PV = True
# nh==4 D==64 PV hoisted across the four heads of one worker slice: one V load per key per 16 lanes
# and four fp16 accumulators, instead of four passes over V. Bitwise against RK_F16PV (each head
# still sums j ascending with the same p*v product). MEASURED in-model-geometry cost, dispatch wall
# from the pool's own accounting, 5 rounds x 200 calls, same buffers, pos=128: 12.7 -> 12.0 us/call.
# 16/2/64 is MiniCPM4-0.5B's only geometry, so the compile-time guard keeps every other model on the
# shipped branch. Small (5%), but it is the one bitwise lever left in this kernel: fp16 QK measured
# 18.2 us (slower), two keys per QK iteration 12.9 (flat), and the phase split is QK 4.9 / softmax
# 2.6 / PV 4.5 of 12.5.
F16PV4 = True
# fp16 H8 QK for the 8:1 / dim-64 decode geometry (tinyllama). NUMERICS-CHANGING: ppl gate.
F16D = False   # fp16 QK for 8:1/dim-64: SLOWER, 37.676/39.905 against 37.635/38.635 off (+1.27 ms at the same 69.3 C), ids identical
# Attribution only: "qk"/"sm" stub that phase of the decode kernel. Results are garbage.
ATTN_D_PHASE = None
# Prefill QK in fp16 lanes with q pre-rounded per call. NUMERICS-CHANGING. Re-measured on the
# SDK-body tree, four trials per arm at matched temperature: **497.2 vs 491.5 ms**, i.e. +5.7 ms -
# slower, not flat. With the earlier PPL shift (12.6832 -> 11.4572, unexplained) it is rejected on
# both counts. The stack scratch buffer stays: a static one segfaults.
QK16 = False
# Register-unrolled pre-scaled fp16 H8 prefill QK and 16-lane branchless fp16 H8 prefill PV
# (ARMv8.2-A asimdhp). Only active when KV cache is fp16 and dim%16==0.
QK16F = True
PV16 = True
# fp16 (H8) arithmetic for the nh==2 QK/PV loops, applied to the generated source for the geometry it
# was measured on. `-mcpu=native` already enables FP16 on this A76 (verified: fmul v0.8h in the object),
# so this is a body change only. Not bitwise - gate with ppl_gate, not parity_split.
FP16_ATTN = True


def _renderer() -> ClangRenderer:
  arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
  return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def supported(tokens: int, heads: int, kv_heads: int, dim: int, capacity: int) -> bool:
  # Any GQA head split with a SIMD-width head dimension. The kernel indexes by H_/KVH_/D_ and the
  # only algebraic assumption is `heads % kv_heads == 0` (bh_kv = h/(H_/KVH_)).
  return (isinstance(tokens, int) and isinstance(capacity, int) and 0 < tokens <= capacity <= 16384
          and dim % 4 == 0 and 4 <= heads and 1 <= kv_heads <= heads and heads % kv_heads == 0)


QK_OLD = """    for (int j = 0; j <= last; j++) {
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      const float *q0 = q + ((size_t)(h0 + 0) * TOK + i) * D_;
      const float *q1 = q + ((size_t)(h0 + 1) * TOK + i) * D_;
      F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0};
      for (int d = 0; d < D_; d += 4) {
        const F4 kv = __builtin_convertvector(*(const H4 *)(kj + d), F4);
        a0 = a0 + *(const F4 *)(q0 + d) * kv;
        a1 = a1 + *(const F4 *)(q1 + d) * kv;
      }
      sc[0][j] = (a0[0] + a0[1] + a0[2] + a0[3]) * inv;
      sc[1][j] = (a1[0] + a1[1] + a1[2] + a1[3]) * inv;
    }"""

QK_NEW = """    /* fp16 arm (H8, 8 lanes): q cast once per call, K loaded once per key for both heads. Measured
       1.69x against the fp32 hoist on (16,8,128) TOK=1 (bench_attn_f16, 258.6 -> 153.3 us/layer).
       Not bitwise: q is rounded to half and both dots accumulate in half, max rel diff 3.2e-3. */
    __fp16 qh[2 * D_];
    for (int t = 0; t < 2; t++) {
      const float *qt = q + ((size_t)(h0 + t) * TOK + i) * D_;
      for (int d = 0; d < D_; d++) qh[t * D_ + d] = (__fp16)qt[d];
    }
    for (int j = 0; j <= last; j++) {
      const __fp16 *kj = k + ((size_t)bh_kv * CAP + j) * D_;
      H8 a0 = (H8){0, 0, 0, 0, 0, 0, 0, 0}, a1 = (H8){0, 0, 0, 0, 0, 0, 0, 0};
      for (int d = 0; d < D_; d += 8) {
        const H8 kv8 = *(const H8 *)(kj + d);
        a0 = a0 + *(const H8 *)(qh + d) * kv8;
        a1 = a1 + *(const H8 *)(qh + D_ + d) * kv8;
      }
      sc[0][j] = ((float)a0[0] + (float)a0[1] + (float)a0[2] + (float)a0[3]
                + (float)a0[4] + (float)a0[5] + (float)a0[6] + (float)a0[7]) * inv;
      sc[1][j] = ((float)a1[0] + (float)a1[1] + (float)a1[2] + (float)a1[3]
                + (float)a1[4] + (float)a1[5] + (float)a1[6] + (float)a1[7]) * inv;
    }"""

PV_OLD = """        F4 a0 = (F4){0, 0, 0, 0}, a1 = (F4){0, 0, 0, 0}, a2 = (F4){0, 0, 0, 0}, a3 = (F4){0, 0, 0, 0};
        for (int j = 0; j <= last; j++) {
          const float p = s[j];
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const F4 pv = (F4){p, p, p, p};
          a0 = a0 + pv * __builtin_convertvector(*(const H4 *)(vj),      F4);
          a1 = a1 + pv * __builtin_convertvector(*(const H4 *)(vj + 4),  F4);
          a2 = a2 + pv * __builtin_convertvector(*(const H4 *)(vj + 8),  F4);
          a3 = a3 + pv * __builtin_convertvector(*(const H4 *)(vj + 12), F4);
        }"""

PV_NEW = """        H8 b0 = (H8){0, 0, 0, 0, 0, 0, 0, 0}, b1 = (H8){0, 0, 0, 0, 0, 0, 0, 0};
        for (int j = 0; j <= last; j++) {
          const __fp16 p16 = (__fp16)s[j];
          const __fp16 *vj = v + ((size_t)bh_kv * CAP + j) * D_ + d0;
          const H8 pv = (H8){p16, p16, p16, p16, p16, p16, p16, p16};
          b0 = b0 + pv * *(const H8 *)(vj);
          b1 = b1 + pv * *(const H8 *)(vj + 8);
        }
        F4 a0 = (F4){b0[0], b0[1], b0[2], b0[3]}, a1 = (F4){b0[4], b0[5], b0[6], b0[7]};
        F4 a2 = (F4){b1[0], b1[1], b1[2], b1[3]}, a3 = (F4){b1[4], b1[5], b1[6], b1[7]};"""


def _source(tokens: int, capacity: int, heads: int = H_, kv_heads: int = KVH_, dim: int = D_,
            fp32: bool = False, f16: bool = False) -> str:
  body = (_SRC / "attn.c").read_text()
  if "#ifdef PROBE" in body:
    body = body[:body.index("#ifdef PROBE")]
  import thread_split
  body = thread_split.POOL_PRELUDE + body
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
  # The nh==8 V hoist is measured (+0.59% decode, 3/3, ids identical); this guard exists so it
  # can be toggled in one process for an ABBA instead of comparing two separate runs.
  # RK_VHOIST2 first: "RK_VHOIST" is a prefix of it, and replacing the shorter name first turned
  # `RK_VHOIST2` into `02`, which is zero - the arm silently never fired (verified by source hash).
  body = body.replace("RK_NOATTN8", "1" if NOATTN8 else "0")
  body = body.replace("RK_NOATTND", "1" if NOATTND else "0")
  body = body.replace("RK_PVHOISTD", "1" if PVHOISTD else "0")
  body = body.replace("RK_F16PV", "1" if F16PV else "0")
  body = body.replace("RK_PVFLASH", "1" if PVFLASH else "0")
  body = body.replace("RK_F16D_HOIST", "1" if (QK16F and PV16 and not fp32 and dim % 8 == 0 and dim <= 256 and tokens < 8) else "0")
  body = body.replace("RK_F16D", "1" if F16D else "0")
  body = body.replace("RK_F16PV4", "1" if F16PV4 else "0")
  body = body.replace("RK_SKIPQKD", "1" if ATTN_D_PHASE == "qk" else "0")
  body = body.replace("RK_SKIPSMD", "1" if ATTN_D_PHASE == "sm" else "0")
  body = body.replace("RK_QK44", "1" if QK44 else "0")
  # Phase stubs for the prefill kernel's attribution (M417/M419); no-op unless a probe sets ATTN8_PHASE.
  body = body.replace("RK_SKIPQK8", "1" if ATTN8_PHASE == "qk" else "0")
  body = body.replace("RK_SKIPSM8", "1" if ATTN8_PHASE == "sm" else "0")
  body = body.replace("RK_SKIPPV8", "1" if ATTN8_PHASE == "pv" else "0")
  body = body.replace("RK_PVHOIST8", "1" if PVHOIST8 else "0")
  body = body.replace("RK_NOPV8", "1" if NOPV8 else "0")
  body = body.replace("RK_PVH8D8", "1" if PVH8_D8 else "0")
  body = body.replace("RK_PVSPLIT", "1" if PVSPLIT else "0")
  body = body.replace("RK_PV16", "1" if (PV16 and not fp32 and dim % 16 == 0 and tokens >= 8) else "0")
  body = body.replace("RK_QK16F", "1" if (QK16F and not fp32 and dim % 8 == 0 and dim <= 256 and tokens >= 8) else "0")
  body = body.replace("RK_QK16", "1" if QK16 else "0")
  body = body.replace("RK_QK2", "1" if QK2 else "0")
  body = body.replace("RK_VHOIST2", "1" if V_HOIST2 else "0")
  body = body.replace("RK_VHOIST", "1" if V_HOIST else "0")
  body = body.replace("RK_SM8VEC", "1" if SOFTMAX_VEC8 else "0")
  body = body.replace("RK_SOFTMAXV", "1" if SOFTMAX_VEC else "0")
  if f16:
    assert body.count(QK_OLD) == 1, "nh==2 QK arm moved"
    assert body.count(PV_OLD) == 1, f"PV block occurs {body.count(PV_OLD)}x"
    body = body.replace(QK_OLD, QK_NEW).replace(PV_OLD, PV_NEW)
    body = body.replace("typedef __fp16 H4 __attribute__((vector_size(8), aligned(1)));",
                        "typedef __fp16 H4 __attribute__((vector_size(8), aligned(1)));\n"
                        "typedef __fp16 H8 __attribute__((vector_size(16), aligned(1)));\n"
                        "#define RK_F16 1")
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
  if ATTN_ABLATE in ("qk", "both"):
    body = body.replace(QK_NEW, """    for (int j = 0; j <= last; j++) { sc[0][j] = 0.0f; sc[1][j] = 0.0f; }""")
  if ATTN_ABLATE in ("pv", "both"):
    body = body.replace(PV_NEW, """      H8 b0 = (H8){0, 0, 0, 0, 0, 0, 0, 0}, b1 = (H8){0, 0, 0, 0, 0, 0, 0, 0};
      F4 a0 = (F4){b0[0], b0[1], b0[2], b0[3]}, a1 = (F4){b0[4], b0[5], b0[6], b0[7]};
      F4 a2 = (F4){b1[0], b1[1], b1[2], b1[3]}, a3 = (F4){b1[4], b1[5], b1[6], b1[7]};""")
  return body


def _build(tokens: int, capacity: int, heads: int = H_, kv_heads: int = KVH_, dim: int = D_,
           fp32: bool = False, f16: bool = False) -> UOp:
  body = _source(tokens, capacity, heads, kv_heads, dim, fp32, f16)
  import thread_split
  out = UOp.placeholder(((heads * tokens * dim),), dtypes.float, 0)
  q = UOp.placeholder(((heads * tokens * dim),), dtypes.float, 1)
  kv = UOp.placeholder(((2 * kv_heads * capacity * dim),), dtypes.float if fp32 else dtypes.half, 2)
  pos = UOp.placeholder((1,), dtypes.float, 3)
  renderer = _renderer()
  sink = UOp.sink(out, q, kv, pos, arg=KernelInfo(f"rockchip_attn_{tokens}_{capacity}"))
  info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2, 3), data_links=thread_split.DATA_LINKS)
  return UOp(Ops.PROGRAM, arg=info,
             src=(sink, UOp(Ops.LINEAR, src=(out, q, kv, pos)),
                  UOp(Ops.SOURCE, arg=body),
                  UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(body))))


def _program(tokens: int, capacity: int, heads: int = H_, kv_heads: int = KVH_, dim: int = D_,
             fp32: bool = False, f16: bool = False) -> UOp:
  key = (tokens, capacity, heads, kv_heads, dim, fp32, f16)
  if (prog := _PROGRAM.get(key)) is None:
    _PROGRAM[key] = prog = _build(tokens, capacity, heads, kv_heads, dim, fp32, f16)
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
  # The fp16 arm is measured only where the kernel is a two-head group over 128-wide heads, and only
  # for an fp16 cache (the transform rewrites the H4 reads; an fp32 cache takes the fp32 body).
  f16 = bool(FP16_ATTN and kv.dtype is not dtypes.float and kv_heads and heads // kv_heads == 2
             and dim == 128)
  res = out.custom_kernel(q.contiguous().reshape(-1), kv.reshape(-1), pos_buf,
                          fxn=lambda o, a, b, c: _program(tokens, capacity, heads, kv_heads, dim,
                                                          kv.dtype is dtypes.float, f16))[0]
  return res.reshape(1, tokens, heads * dim)
