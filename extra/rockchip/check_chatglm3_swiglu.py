"""Bitwise check of ChatGLM3's native SwiGLU against the graph, on the real block.

`E_3424_4` is the graph's fused `gate * sigmoid(gate) * up` over the fused gate/up buffer at decode:
28 calls, 4.89 ms of a 201 ms token. `swiglu_native.gated2` transcribes the same exp2 polynomial and
the same `(g/d)*u` order into a float4 kernel, and its decode arm splits the lane loop across the
pool. This harness loads the real ChatGLM3-6B block, takes real gate/up outputs from real token
embeddings, and requires 0 differing fp32 values for:

  * the standalone activation at rows 1, 2, 3 and 8 (decode and prefill row counts),
  * the block's own `_feed_forward`, separate gate/up layout (the CPU path),
  * the block's own `_feed_forward`, fused split layout, and the measured single-buffer layout,

and requires the per-block hook to be the path that ran. The block cases realize the gate/up linear
outputs before the activation so both arms consume identical input bits: without that barrier, the
CPU-only separate-gate/up graph fuses the activation into the linear and schedules that linear
differently (1 ULP, explained in `.audit/chatglm3-ffn-impl.md`; it is not the activation and not the
materialized NPU layout).

Run: .venv/bin/python extra/rockchip/check_chatglm3_swiglu.py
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
from tinygrad import Tensor, dtypes  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer, gated_activation  # noqa: E402
from tinygrad.llm.tokenizer import SimpleTokenizer  # noqa: E402
from kernels.cpu import swiglu_native as S  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/ChatGLM3-6B/chatglm3-6b.Q8_0.gguf"
PROMPT = ("The history of the printing press begins with movable type in East Asia. "
          "By the fifteenth century, metal type and oil-based ink made books cheap enough ") * 4


def differing(a: Tensor, b: Tensor) -> tuple[int, float]:
  an, bn = a.numpy(), b.numpy()
  assert an.shape == bn.shape and an.dtype == bn.dtype == np.float32, (an.shape, an.dtype, bn.shape, bn.dtype)
  return int((an.view(np.uint32) != bn.view(np.uint32)).sum()), float(np.abs(an - bn).max())


def case(name: str, ref: Tensor, got: Tensor) -> None:
  n, max_abs = differing(ref, got)
  print(f"  {name}: {ref.numel()} values, differing {n} (max |diff| {max_abs:.3e})")
  assert n == 0, f"{name}: {n} values differ"


class Realize:
  """Force a linear's output to a buffer, so both activation arms read identical bits."""
  def __init__(self, fn): self.fn = fn
  def __call__(self, x): return self.fn(x).realize()


class SplitFused:
  """The fused gate/up contract when `split_at` lands on a tile boundary: two tiles."""
  accepts_split = True
  def __init__(self, gate, up): self.gate, self.up = gate, up
  def __call__(self, x, split_at=None):
    gate, up = self.gate(x), self.up(x)
    return (gate, up) if split_at is not None else Tensor.cat(gate, up, dim=-1)


class SingleFused:
  """The measured ChatGLM3 layout: `split_at=13696` misses the 24384 tile, so one gate|up buffer."""
  accepts_split = True
  def __init__(self, gate, up): self.gate, self.up = gate, up
  def __call__(self, x, split_at=None):
    return None if split_at is not None else Tensor.cat(self.gate(x), self.up(x), dim=-1)


print(f"loading {CKPT}", flush=True)
started = time.time()
model, _ = Transformer.from_gguf(CKPT, max_context=512)
blk = model.blk[0]
kv, _ = gguf_parse(CKPT)
ids = SimpleTokenizer.from_gguf_kv(kv).encode(PROMPT)[:8]
# Real activations: real token embeddings through the block's real FFN norm.
h = blk.ffn_norm(model.token_embd.weight[ids].float().reshape(1, len(ids), -1)).realize()
print(f"loaded in {time.time()-started:.1f}s  ids {ids[:4]}...  h {h.shape} {h.dtype}", flush=True)
assert h.dtype is dtypes.float, h.dtype

# 1. The activation alone, on the real block's gate/up outputs, at decode and prefill row counts.
print("standalone activation (real gate/up):", flush=True)
g8 = blk.ffn_gate(h).reshape(-1, 13696).realize()
u8 = blk.ffn_up(h).reshape(-1, 13696).realize()
for rows in (1, 2, 3, 8):
  g, u = g8[:rows], u8[:rows]
  # Native first: an untouched output row would otherwise be masked by allocator reuse of the
  # reference's buffer (this is how the old row-0-only lane arm passed a 2-row test).
  got2 = S.gated2(g, u).realize()
  got1 = S.gated_any(Tensor.cat(g, u, dim=-1), 13696).realize()
  ref = gated_activation(g, u, blk.config).realize()
  case(f"rows={rows} two-buffer", ref, got2)
  case(f"rows={rows} single-buffer", ref, got1)

# 2. The block's own `_feed_forward`, separate gate/up (the no-`--npu` CPU layout).
print("real block, separate gate/up (linear outputs realized):", flush=True)
orig_gate, orig_up = blk.ffn_gate, blk.ffn_up
blk.ffn_gate, blk.ffn_up = Realize(orig_gate), Realize(orig_up)
for rows in (1, 8):
  x = h[:, :1] if rows == 1 else h
  graph_out = blk._feed_forward(x).realize()
  seen = []
  def counted(gate, up, _seen=seen):
    _seen.append(tuple(gate.shape))
    return S.gated2(gate, up)
  blk.cpu_swiglu = counted
  native_out = blk._feed_forward(x).realize()
  del blk.cpu_swiglu
  assert seen, "the per-block hook did not run"
  case(f"rows={rows} (hook calls {len(seen)})", graph_out, native_out)

# 3. The fused split layout `--npu` produces: ffn_gateup with `accepts_split`, gate/up as two tiles.
print("real block, fused split layout (linear outputs realized):", flush=True)
blk.ffn_gateup, blk._gateup_width = SplitFused(blk.ffn_gate, blk.ffn_up), 13696
del blk.ffn_gate, blk.ffn_up
for rows in (1, 8):
  x = h[:, :1] if rows == 1 else h
  graph_out = blk._feed_forward(x).realize()
  seen = []
  def counted_split(gate, up, _seen=seen):
    _seen.append(tuple(gate.shape))
    return S.gated2(gate, up)
  blk.cpu_swiglu = counted_split
  native_out = blk._feed_forward(x).realize()
  del blk.cpu_swiglu
  assert seen, "the per-block hook did not run on the split layout"
  case(f"rows={rows} (hook calls {len(seen)})", graph_out, native_out)

# 4. The measured ChatGLM3 layout: `split_at=13696` misses the 24384 tile, so gate|up stays one
# buffer and `_feed_forward` falls through to the single-buffer hook.
print("real block, measured single-buffer layout (linear outputs realized):", flush=True)
blk.ffn_gateup, blk._gateup_width = SingleFused(blk.ffn_gateup.gate, blk.ffn_gateup.up), 13696
for rows in (1, 8):
  x = h[:, :1] if rows == 1 else h
  graph_out = blk._feed_forward(x).realize()
  seen = []
  def counted_fused(gateup, half, _seen=seen):
    _seen.append(tuple(gateup.shape))
    return S.gated_any(gateup, half)
  blk.cpu_swiglu_fused = counted_fused
  native_out = blk._feed_forward(x).realize()
  del blk.cpu_swiglu_fused
  assert seen, "the single-buffer hook did not run"
  case(f"rows={rows} (hook calls {len(seen)})", graph_out, native_out)

print(f"graph kernels compiled: {sorted(thread_split.CALLS)}")
print("ChatGLM3 native swiglu: 0 differing values")
