#!/usr/bin/env python3
"""The expert path a MoE block runs when an accelerator backend is attached.

`tinygrad/llm/model.py` keeps one hook: a block carrying `_experts_backend` calls it, and a `None`
result falls through to the stock CPU path. This module holds the three Rockchip variants that used
to be inline branches, plus the shared-expert tail each of them copied:

  * NPU prefill    `npu_experts_prefill`: one submit per projection, `m` per expert from a template
  * packed-Q8 CPU  `q8_experts`: the six experts' three projections as packed int8 bodies
  * NPU decode     `moe_npu`: the six experts' three projections as NPU submits

The order is the order the branches had: NPU prefill at T > 1, Q8 for any T, NPU decode at T == 1.
Each installer registers its own plan tuple; a block with none stays on the CPU path.
"""
from __future__ import annotations
import numpy as np
from tinygrad import Tensor


def _gated(gate: Tensor, up: Tensor, config) -> Tensor:
  from tinygrad.llm.model import gated_activation
  return gated_activation(gate, up, config)


class ExpertsBackend:
  def __init__(self):
    self.prefill = None   # (gate, up, down): npu_experts_prefill.NpuPrefillPlan
    self.q8 = None        # (gate, up, down): q8_experts.Q8Plan
    self.decode = None    # (gate, up, down): moe_npu.ExpertPlan

  def __call__(self, block, x: Tensor, h: Tensor, sel: Tensor, route_scores: Tensor,
               probs: Tensor) -> Tensor | None:
    if self.prefill is not None and x.shape[1] > 1:
      x_down = self._prefill(block, x, sel)
    elif self.q8 is not None:
      x_down = self._q8(block, x, sel)
    elif self.decode is not None and x.shape[0] == 1 and x.shape[1] == 1:
      x_down = self._decode(block, x, h, sel, route_scores)
    else:
      return None
    return self._finish(block, x, x_down, probs)

  @staticmethod
  def _finish(block, x: Tensor, x_down: Tensor, probs: Tensor) -> Tensor:
    out = (x_down * probs.unsqueeze(-1)).sum(axis=-2)
    if block.config.expert_latent_dim: out = block.ffn_routed_up(block.ffn_routed_norm(out))
    if hasattr(block, 'ffn_gate_shexp'):
      shexp = block.ffn_down_shexp(_gated(block.ffn_gate_shexp(x), block.ffn_up_shexp(x), block.config).contiguous())
      if hasattr(block, 'ffn_gate_inp_shexp'):
        shexp = shexp * (x * block.ffn_gate_inp_shexp["weight"]).sum(axis=-1, keepdim=True).sigmoid()
      out = out + shexp
    return out

  def _prefill(self, block, x: Tensor, sel: Tensor) -> Tensor:
    from kernels.npu.npu_experts_prefill import route
    g_plan, u_plan, d_plan = self.prefill
    T, topk = x.shape[1], block.config.num_experts_per_tok
    dim, w_ff, pairs = block.config.dim, block.config.hidden_dim, T * topk
    sel_flat = sel.reshape(pairs).cast("int32").contiguous()
    slots, counts = route(sel_flat)
    xf = x.reshape(T, dim)
    rm_gu = Tensor(np.arange(pairs, dtype=np.int32) // topk).contiguous()
    g = g_plan.call_graph(xf, rm_gu, slots, counts).reshape(1, T, topk, -1)
    u = u_plan.call_graph(xf, rm_gu, slots, counts).reshape(1, T, topk, -1)
    act = _gated(g, u, block.config)
    rm_d = Tensor(np.arange(pairs, dtype=np.int32)).contiguous()
    return d_plan.call_graph(act.reshape(pairs, w_ff), rm_d, slots, counts).reshape(1, T, topk, dim)

  def _q8(self, block, x: Tensor, sel: Tensor) -> Tensor:
    g_plan, u_plan, d_plan = self.q8
    T, dim, w_ff = x.shape[1], block.config.dim, block.config.hidden_dim
    topk = block.config.num_experts_per_tok
    pairs = T * topk
    sel_flat = sel.reshape(pairs).cast("int32").contiguous()
    xf = x.reshape(T, dim)
    if T == 1:
      g, u = g_plan(sel_flat.reshape(1, topk), xf), u_plan(sel_flat.reshape(1, topk), xf)
      g, u = g.reshape(1, 1, topk, -1), u.reshape(1, 1, topk, -1)
    else:
      # prefill: route the T*topk pairs into expert buckets so each expert's weights are read once
      ar = Tensor.arange(pairs).to(x.device)
      rm_pairs = (ar // topk).cast("int32").contiguous()   # gate/up: six slots share one activation
      # gate and up share `xf` and `sel_flat`, so the route, the activation quantise and the output
      # allocation are derived once for both instead of twice (q8_experts.prepare_grouped).
      pre_gu = g_plan.prepare_grouped(sel_flat, xf)
      g = g_plan.grouped(sel_flat, xf, rm_pairs, pre=pre_gu).reshape(1, T, topk, -1)
      u = u_plan.grouped(sel_flat, xf, rm_pairs, pre=pre_gu).reshape(1, T, topk, -1)
    act = _gated(g, u, block.config)
    act_rows = act.reshape(pairs, w_ff)
    if T == 1: return d_plan(sel_flat.reshape(1, topk), act_rows).reshape(1, 1, topk, -1)
    return d_plan.grouped(sel_flat, act_rows, ar.cast("int32").contiguous()).reshape(1, T, topk, -1)

  def _decode(self, block, x: Tensor, h: Tensor, sel: Tensor, route_scores: Tensor) -> Tensor:
    g_plan, u_plan, d_plan = self.decode
    # The experts the CPU kernel uses are the positions of the values 58..63 in pairwise_topk's
    # scatter buffer (`buf[rank] = id`), not `sel` (control-verified against the CPU planes), so
    # rebuild exactly that buffer and pass it.
    ne = block.config.num_experts
    ar = Tensor.arange(ne)
    cmp_ = (route_scores.unsqueeze(-1) > route_scores.unsqueeze(-2)) | (
           (route_scores.unsqueeze(-1) == route_scores.unsqueeze(-2))
           & (ar.reshape(1, 1, ne, 1) < ar.reshape(1, 1, 1, ne)))
    # The buffer the kernel reads is pairwise_topk's RANK array (rank[j] = how many entries beat j),
    # not its scatter of ids: with the top-6 at ranks 58..63, positions-of-58..63 are those experts.
    # Host check (check_router_host.py): rank[0,14,50,35,19,23] = 63,62,61,60,59,58.
    perm_f = cmp_.sum(axis=-1).cast("int32").reshape(-1).float()
    xf = x.reshape(-1).float()   # the plan's placeholder is fp32
    # All three projections on the NPU. A bisection with only the gate on the NPU still degraded the
    # text, so the culprit is the index path, not up or down.
    NPU_PARTS = "gud"
    g = g_plan.call_graph(xf, perm_f) if "g" in NPU_PARTS else block.ffn_gate_exps(sel, h)
    u = u_plan.call_graph(xf, perm_f) if "u" in NPU_PARTS else block.ffn_up_exps(sel, h)
    # the plan returns (6*hidden,) flat and the CPU path (1,1,6,hidden); normalise both by the
    # known width so a mixed bisection run is shape-consistent
    w_ff = block.config.hidden_dim
    act = _gated(g.reshape(1, 1, -1, w_ff), u.reshape(1, 1, -1, w_ff), block.config)
    x_down = d_plan.call_graph(act.reshape(-1), perm_f) if "d" in NPU_PARTS else block.ffn_down_exps(sel, act)
    return x_down.reshape(1, 1, -1, block.config.dim)


def backend(block) -> ExpertsBackend:
  """The block's expert backend, created on first registration."""
  b = getattr(block, "_experts_backend", None)
  if b is None:
    b = ExpertsBackend()
    block._experts_backend = b
  return b
