#!/usr/bin/env python3
"""Host gate for the backend last-token FFN wrapper: attention keeps the prompt, the FFN sees one row.

Uses instance stubs for attention and the FFN body, so no model weights or device work are needed.

  .venv/bin/python extra/rockchip/test_last_token_ffn.py
"""
from __future__ import annotations
import pathlib, sys
from types import SimpleNamespace

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import last_token_ffn
from tinygrad import Tensor
from tinygrad.llm.model import TransformerBlock, TransformerConfig


def _config() -> TransformerConfig:
  return TransformerConfig(num_blocks=1, dim=8, hidden_dim=16, n_heads=2, n_kv_heads=2, norm_eps=1e-5, vocab_size=100,
                           head_dim=4, rope_theta=10000.0, rope_dim=4, v_head_dim=4, max_context=16)


def _block() -> tuple[TransformerBlock, list[int], list[tuple[int, int | None]]]:
  block = TransformerBlock(_config())
  attn_rows: list[int] = []
  ffn_rows: list[tuple[int, int | None]] = []

  def attention(x, start_pos, idx_mask=None, residual=None):
    attn_rows.append(x.shape[1])
    return x

  def feed_forward(x, tokens=None, residual=None, norm=None):
    ffn_rows.append((x.shape[1], None if residual is None else residual.shape[1]))
    return x

  block._init_state = lambda x: None
  block._attention = attention
  block._feed_forward = feed_forward
  return block, attn_rows, ffn_rows


def main() -> int:
  cfg = _config()
  # Non-fused residual: the block adds the single FFN row back over the prompt, which only the last
  # row's logits read. The FFN must still see one row.
  block, attn_rows, ffn_rows = _block()
  assert last_token_ffn.install(SimpleNamespace(config=cfg, blk=[block])) == 1
  out, _, _ = block(Tensor.randn(1, 6, cfg.dim), (0,))
  assert attn_rows == [6] and ffn_rows == [(1, None)], (attn_rows, ffn_rows)
  assert out.shape == (1, 6, cfg.dim)
  assert last_token_ffn.install(SimpleNamespace(config=cfg, blk=[block])) == 0, "install must be idempotent"

  # Fused residual: both the normed input and the residual must be sliced to the same one row.
  block, attn_rows, ffn_rows = _block()
  block.ffn_down.accepts_residual = True
  assert last_token_ffn.install(SimpleNamespace(config=cfg, blk=[block])) == 1
  out, _, _ = block(Tensor.randn(1, 6, cfg.dim), (0,))
  assert attn_rows == [6] and ffn_rows == [(1, 1)], (attn_rows, ffn_rows)
  assert out.shape == (1, 1, cfg.dim)

  # Decode is untouched and an ineligible last block is left alone.
  block, attn_rows, ffn_rows = _block()
  assert last_token_ffn.install(SimpleNamespace(config=cfg, blk=[block])) == 1
  out, _, _ = block(Tensor.randn(1, 1, cfg.dim), (0,))
  assert ffn_rows == [(1, None)] and out.shape == (1, 1, cfg.dim)
  moe_cfg = SimpleNamespace(loop=False, hc=None, attn_res_block_size=None)
  moe = SimpleNamespace(config=moe_cfg, blk=[SimpleNamespace(config=SimpleNamespace(num_experts=8))])
  assert last_token_ffn.install(moe) == 0

  print("PASS last-token FFN wrapper")
  return 0


if __name__ == '__main__':
  raise SystemExit(main())
