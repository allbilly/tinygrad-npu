"""Bitwise check of MiniCPM4's native SwiGLU on the real block, T=1 and T=128.

`rockchip_swiglu_1_4096` is `swiglu_native.gated` (single buffer, one row) and
`rockchip_swiglu2_128_4096` is `swiglu_native.gated2` (two buffers, 128 rows), so MiniCPM4's
8192 = 2x4096 fused gate/up already takes the native kernel. This harness installs the explicit
per-block hooks and proves, against the graph's own `gated_activation`:

  * standalone activation at rows 1, 2, 3, 8 and 128, both layouts,
  * the block's `_feed_forward` at T=1 (real fused Linear, single buffer),
  * the block's `_feed_forward` at T=128 (real fused weights, split at the 4096 tile),
  * the hook fires on all 24 blocks.

Every block case realizes the gate/up linear output before the activation so both arms read the
same input bits. No NPU. Run: DEV=CPU:CLANG .venv/bin/python extra/rockchip/check_minicpm4_swiglu.py
"""
import os
os.environ.setdefault("DEV", "CPU:CLANG")

import pathlib
import sys
import time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "extra/rockchip"))

import thread_split  # noqa: E402
thread_split.install()
import tinygrad.llm.model as M  # noqa: E402
from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer, gated_activation  # noqa: E402
from tinygrad.uop.ops import Ops  # noqa: E402
from kernels.cpu import swiglu_native as S  # noqa: E402
from kernels.npu.npu_linear import fuse_linears  # noqa: E402
import bench_llm  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/MiniCPM4-0.5B/MiniCPM4-0.5B.Q8_0.gguf"


def differing(a: Tensor, b: Tensor) -> tuple[int, float]:
  an, bn = a.numpy(), b.numpy()
  assert an.shape == bn.shape and an.dtype == bn.dtype == np.float32, (an.shape, an.dtype, bn.shape, bn.dtype)
  return int((an.view(np.uint32) != bn.view(np.uint32)).sum()), float(np.abs(an - bn).max())


def case(name: str, ref: Tensor, got: Tensor) -> None:
  n, max_abs = differing(ref, got)
  print(f"  {name}: {ref.numel()} values, differing {n} (max |diff| {max_abs:.3e})")
  assert n == 0, f"{name}: {n} values differ"


def program_names(t: Tensor) -> list[str]:
  return [p.src[0].arg.name for p in t.uop.toposort(enter_calls=True) if p.op is Ops.PROGRAM]


class Realized:
  """A real fused gate/up Linear whose output is materialized before either activation arm."""
  def __init__(self, linear): self.linear = linear
  def __call__(self, x): return self.linear(x).realize()


class SplitReal:
  """The T=128 shape: the real Linear output cut at the 4096 tile, as NPULinear.split_at returns."""
  accepts_split = True
  def __init__(self, linear): self.linear = linear
  def __call__(self, x, split_at=None):
    out = self.linear(x).realize()
    return out if split_at is None else (out[..., :split_at], out[..., split_at:])


def graph_arm(blk, x: Tensor) -> Tensor:
  saved_f, saved_2 = getattr(blk, "cpu_swiglu_fused", None), getattr(blk, "cpu_swiglu", None)
  del blk.cpu_swiglu_fused
  del blk.cpu_swiglu
  M.SWIGLU_NATIVE, saved_native = False, M.SWIGLU_NATIVE
  try: return blk._feed_forward(x).realize()
  finally:
    M.SWIGLU_NATIVE = saved_native
    blk.cpu_swiglu_fused, blk.cpu_swiglu = saved_f, saved_2


print(f"loading {CKPT}", flush=True)
started = time.time()
model, _ = Transformer.from_gguf(CKPT, max_context=512)
kv, _ = gguf_parse(CKPT)
cfg = model.blk[0].config
assert (cfg.dim, cfg.hidden_dim, len(model.blk)) == (1024, 4096, 24), (cfg.dim, cfg.hidden_dim, len(model.blk))
ids = [1] + [(i * 37 + 11) % 31998 + 2 for i in range(127)]
# Real activations: real token embeddings through the block's real FFN norm.
h = model.blk[0].ffn_norm(model.token_embd(Tensor([ids], dtype=dtypes.int32)).float()).realize()
print(f"loaded in {time.time()-started:.1f}s  h {h.shape} {h.dtype}", flush=True)
assert h.dtype is dtypes.float, h.dtype

# Build the fused gate/up the --npu path owns (real weights, CPU). The host install is uncommitted
# and unrelated; this harness never reverts it.
fused = fuse_linears(model)
# The global path must already select the native kernel: no install, same name.
blk = model.blk[0]
pre = blk._feed_forward(h[:, :1])
pre_names = [n for n in program_names(pre) if "swiglu" in n]
print(f"fused {fused} groups, before install: {pre_names}")
assert "rockchip_swiglu_1_4096" in pre_names
installed = bench_llm.install_minicpm4_swiglu(model, "minicpm")
fires = [i for i, b in enumerate(model.blk) if getattr(b, "cpu_swiglu_fused", None) is S.gated_any
         and getattr(b, "cpu_swiglu", None) is S.gated2]
print(f"swiglu installed {installed}/{len(model.blk)}, hooks on {len(fires)}")
assert fused > 0 and installed == len(model.blk) == len(fires)

gateup = Realized(blk.ffn_gateup)(h).realize()
g, u = gateup[..., :4096], gateup[..., 4096:]

# 1. The activation alone, on the real gate/up outputs.
print("standalone activation (real gate/up):", flush=True)
for rows in (1, 2, 3, 8, 128):
  gg, uu = g[:, :rows], u[:, :rows]
  got2 = S.gated2(gg, uu).realize()
  got1 = S.gated_any(Tensor.cat(gg, uu, dim=-1), 4096).realize()
  ref = gated_activation(gg, uu, cfg).realize()
  case(f"rows={rows} two-buffer", ref, got2)
  case(f"rows={rows} single-buffer", ref, got1)

# 2. T=1, the measured --npu layout: one 8192 buffer, non-split branch.
print("real block T=1 (single buffer):", flush=True)
x1 = h[:, :1]
native = blk._feed_forward(x1)
names = program_names(native)
native = native.realize()
assert "rockchip_swiglu_1_4096" in names, names
case("T=1 native vs graph", graph_arm(blk, x1), native)

# 3. T=128, the split branch: the real weights cut at 4096, two buffers.
print("real block T=128 (split at 4096):", flush=True)
plain_gateup = blk.ffn_gateup
blk.ffn_gateup = SplitReal(blk.ffn_gateup)
x128 = h
native = blk._feed_forward(x128)
names = program_names(native)
native = native.realize()
assert "rockchip_swiglu2_128_4096" in names, names
case("T=128 native vs graph", graph_arm(blk, x128), native)
blk.ffn_gateup = plain_gateup

# 4. The hook fires on every block. Wrap it with a per-block counter, run each FFN at T=1, restore.
print("hook fire count:", flush=True)
fired = []
saved = []
for i, b in enumerate(model.blk):
  saved.append(b.cpu_swiglu_fused)
  def counted(gateup, half, _i=i, _next=saved[-1]):
    fired.append(_i)
    return _next(gateup, half)
  b.cpu_swiglu_fused = counted
for b in model.blk:
  b._feed_forward(x1).realize()
for b, fn in zip(model.blk, saved): b.cpu_swiglu_fused = fn
print(f"  fired on {len(set(fired))}/{len(model.blk)} blocks, {len(fired)} calls")
assert sorted(set(fired)) == list(range(len(model.blk)))

print("MiniCPM4 native swiglu: 0 differing values")
