#!/usr/bin/env python3
"""Prefill only reads the last token's logits, so the final dense block's FFN can skip the other rows.

This is backend-local: `tinygrad/llm/model.py` stays on upstream. The block's `__call__` owns the
attention -> FFN seam, so wrap that one instance's `_feed_forward`. The wrapper slices the normed
input (and a fused residual, when the block passes one) to the last row. The block's own residual
add broadcasts the single row back over the prompt, and the output head only reads the last row.
Attention still processes the full prompt and fills the KV cache.

Install after `Transformer.from_gguf` and before the first prefill: the block body is captured by
`@function`, so a later wrap would not enter the graph.
"""
from __future__ import annotations

from tinygrad import Tensor
from tinygrad.llm import model as M


def _eligible(model) -> M.TransformerBlock | None:
  config = model.config
  if M.LOGITS_ALL or config.loop or config.hc is not None or config.attn_res_block_size: return None
  if not getattr(model, "blk", None): return None
  block = model.blk[-1]
  # RelAttentionBlock/MLATransformerBlock/GatedDeltaNetBlock carry their own FFN structure.
  if type(block) is not M.TransformerBlock or block.config.num_experts: return None
  return block


def install(model) -> int:
  """Wrap the final dense block. Returns 1 when installed, 0 when the model is not eligible."""
  block = _eligible(model)
  if block is None or getattr(block, "_last_token_ffn", False): return 0
  inner = block._feed_forward

  def feed_forward(x: Tensor, tokens: Tensor | None = None, residual: Tensor | None = None,
                   res_scale: float = 1.0, **kwargs):
    # Decode (T=1) and symbolic shapes keep the original path. `res_scale` is MiniCPM4's
    # residual weight; it must be forwarded or the block silently runs with 1.0.
    if x.ndim != 3 or not isinstance(x.shape[1], int) or x.shape[1] == 1:
      return inner(x, tokens, residual, res_scale, **kwargs)
    if residual is not None: residual = residual[:, -1:]
    return inner(x[:, -1:], tokens, residual, res_scale, **kwargs)

  block._feed_forward = feed_forward
  block._last_token_ffn = True
  print(f"[last-token-ffn] wrapped {type(block).__name__} at block {len(model.blk)-1}", flush=True)
  return 1
