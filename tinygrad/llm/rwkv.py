"""RWKV-7 Goose equations: BlinkDL/RWKV-LM/RWKV-v7/rwkv_v7_demo_fast.py.

Weights use llama.cpp's RWKV7 GGUF names and linear projection orientation.
Ported from the reference tree's `tinygrad/llm/rwkv.py` (106 lines). Differences
from that file, all forced by this tree's API:

  * no `state_trace` / `GatedDeltaTrace` parameter: neither exists in this tree's
    `model.py`, and this block has nothing to trace (the matrix state is not a
    prefix-reusable KV cache).
  * `Linear` is imported from `tinygrad.llm.model`, which defines its own
    quantisation-aware subclass. The reference imports the AMD kernel copy.
  * `v_head_dim` is not consulted: RWKV7 has no attention, `head_dim` is the
    per-head matrix width and `config.dim == n_heads * head_dim`.
  * the scan fast path (`self.rwkv_scan`) is honoured if a backend installs it,
    but no backend in this tree does yet. Without it the block runs the
    token-by-token loop, which is exact and slow: see the report's kernel notes.
"""
from __future__ import annotations
import math
from tinygrad import Tensor, nn, UOp, function
from tinygrad.llm.model import FFNBlock, Linear, StartPos, TransformerConfig


class RWKV7Block(FFNBlock):
  # FFNBlock.__init__ builds RMSNorm/RMSNorm/ffn_gate/ffn_up/ffn_down, none of which
  # RWKV7 uses: RWKV7 carries its own LayerNorms and an `ffn_key left, ffn_value right`
  # pair in place of a SwiGLU. This block therefore bypasses `FFNBlock.__init__`
  # entirely (matching the reference) and implements `__call__` itself, so it also
  # does not inherit `FFNBlock.__call__`'s residual wrapper.
  linear_names = ('time_mix_receptance','time_mix_key','time_mix_value','time_mix_output',
                  'time_mix_w1','time_mix_w2','time_mix_a1','time_mix_a2','time_mix_v1','time_mix_v2','time_mix_g1','time_mix_g2',
                  'channel_mix_key','channel_mix_value')

  def __init__(self, config:TransformerConfig, layer_id:int):
    self.config,self.layer_id = config,layer_id
    dim = config.dim
    decay_rank,iclr_rank,value_rank,gate_rank = config.rwkv7
    self.attn_norm,self.attn_norm_2 = nn.LayerNorm(dim,config.norm_eps),nn.LayerNorm(dim,config.norm_eps)
    self.time_mix_ln = nn.GroupNorm(config.n_heads,dim,eps=config.head_dim*config.norm_eps)
    self.time_mix_lerp_fused = {'weight':Tensor.zeros(6,1,1,dim)}
    self.channel_mix_lerp_k = {'weight':Tensor.zeros(dim)}
    self.time_mix_w0,self.time_mix_a0 = {'weight':Tensor.zeros(dim)},{'weight':Tensor.zeros(dim)}
    self.time_mix_k_k,self.time_mix_k_a,self.time_mix_r_k = ({'weight':Tensor.zeros(dim)} for _ in range(3))
    self.time_mix_receptance,self.time_mix_key = Linear(dim,dim,bias=False),Linear(dim,dim,bias=False)
    self.time_mix_value,self.time_mix_output = Linear(dim,dim,bias=False),Linear(dim,dim,bias=False)
    self.time_mix_w1,self.time_mix_w2 = Linear(dim,decay_rank,bias=False),Linear(decay_rank,dim,bias=False)
    self.time_mix_a1,self.time_mix_a2 = Linear(dim,iclr_rank,bias=False),Linear(iclr_rank,dim,bias=False)
    self.time_mix_g1,self.time_mix_g2 = Linear(dim,gate_rank,bias=False),Linear(gate_rank,dim,bias=False)
    if layer_id:
      self.time_mix_v0 = {'weight':Tensor.zeros(dim)}
      self.time_mix_v1,self.time_mix_v2 = Linear(dim,value_rank,bias=False),Linear(value_rank,dim,bias=False)
    self.channel_mix_key,self.channel_mix_value = Linear(dim,config.hidden_dim,bias=False),Linear(config.hidden_dim,dim,bias=False)

  def _init_state(self, x:Tensor):
    if not hasattr(self,'recurrent_state'):
      self.recurrent_state = Tensor.zeros(x.shape[0],self.config.n_heads,self.config.head_dim,self.config.head_dim,device=x.device)
      self.cache_attn_x,self.cache_ffn_x = (Tensor.zeros(x.shape[0],1,self.config.dim,device=x.device) for _ in range(2))
      if getattr(self,'rwkv_scan',None) is not None:Tensor.realize(self.recurrent_state,self.cache_attn_x,self.cache_ffn_x)

  def __call__(self, x:Tensor, start_pos:StartPos|None=None, idx_mask:Tensor|None=None,
               tokens:Tensor|None=None, pre:Tensor|None=None) -> tuple[Tensor, Tensor|None, Tensor|None]:
    # The transformer loop calls every block as (x, start_pos, idx_mask, tokens, pre) and expects
    # (x, idx_mask, pre). RWKV7 has no mask and threads `v_first` through the `pre` slot.
    assert start_pos is not None, "a recurrent block needs start_pos"
    out, v_first = self._block(x, start_pos, pre)
    return out, idx_mask, v_first

  def _block(self, x:Tensor, start_pos:StartPos, v_first:Tensor|None=None) -> tuple[Tensor,Tensor]:
    self._init_state(x)
    if v_first is None:v_first = Tensor.zeros_like(x)
    # This tree hands every block `start_pos` as a tuple (one entry per batch row). RWKV7 is one
    # device and one position, so unwrap it; a batch of independent positions is rejected, as in
    # GatedDeltaNetBlock, because the shift caches and matrix state are shared across the batch.
    assert len(start_pos) == 1, "independent positions are not supported for recurrent blocks"
    pos0 = start_pos[0]
    # `precompile=True` lowers this block through `lower_sink_to_linear`, where `create_schedule`
    # sees two CALLs of one 2048-wide linear program writing a single ALLOC and raises "sibling
    # AFTERs". The same graph through the ordinary realise path keeps the two outputs distinct
    # (each `bind_on_realize` alloc gets its own buffer). Disabled until that lowering is fixed;
    # this is what makes the NPU path run, measured 88.8 ms/token at 128/64/512.
    @function(precompile=False,allow_implicit=True)
    def _run(x:Tensor, start_pos:int|UOp, v_first:Tensor) -> tuple[Tensor,Tensor]:
      B,T,C = x.shape
      heads,width,capacity = self.config.n_heads,self.config.head_dim,x.max_shape[1]
      position = start_pos if isinstance(start_pos,UOp) else UOp.variable('start_pos',0,self.config.max_context-1).bind(start_pos)
      initial = Tensor(position,device=x.device).eq(0)
      h = self.attn_norm(x)
      window = initial.where(0,self.cache_attn_x).cat(h,dim=1).contiguous()
      shift_store = self.cache_attn_x.uop.store(window[:,T:T+1].uop)
      mixed = h.unsqueeze(0)+(window[:,:T]-h).unsqueeze(0)*self.time_mix_lerp_fused['weight']
      xr,xw,xk,xv,xa,xg = (mixed[i] for i in range(6))
      r,k,v = self.time_mix_receptance(xr),self.time_mix_key(xk),self.time_mix_value(xv)
      decay = (-math.exp(-.5)*(self.time_mix_w2(self.time_mix_w1(xw).tanh())+self.time_mix_w0['weight']).sigmoid()).exp()
      a = (self.time_mix_a2(self.time_mix_a1(xa))+self.time_mix_a0['weight']).sigmoid()
      gate = self.time_mix_g2(self.time_mix_g1(xg).sigmoid())
      prediction_key=k.reshape(B,T,heads,width)
      kk = (k*self.time_mix_k_k['weight']).reshape(B,T,heads,width)
      key_norm=kk.square().sum(-1,keepdim=True).sqrt().maximum(1e-12)
      kk = kk/key_norm
      k = k*(1+(a-1)*self.time_mix_k_a['weight'])
      if self.layer_id:v = v+(v_first-v)*(self.time_mix_v2(self.time_mix_v1(xv))+self.time_mix_v0['weight']).sigmoid()
      else:v_first = v
      correction = ((r*k*self.time_mix_r_k['weight']).reshape(B,T,heads,width).sum(-1,keepdim=True)*v.reshape(B,T,heads,width))
      r,k,v,decay,a = (item.reshape(B,T,heads,width) for item in (r,k,v,decay,a))
      if isinstance(T,UOp):r,k,v,decay,a,kk = (item.pad_to((B,capacity,heads,width)) for item in (r,k,v,decay,a,kk))
      if (scan:=getattr(self,'rwkv_scan',None)) is not None:
        # Carry the shift write through the state argument, as in the CPU GDN scan.
        state=Tensor(self.recurrent_state.uop.after(shift_store))
        # Preserve the generic fused projection's FP32 order: sum(state*k*weight)/norm.
        core=scan(r,k,v,decay,a,kk,state,position,T,
                  prediction_key=prediction_key.pad_to((B,capacity,heads,width)),
                  prediction_weight=self.time_mix_k_k['weight'].float().reshape(heads,width),
                  prediction_norm=key_norm.pad_to((B,capacity,heads,1)),
                  correction_key=(kk*a).pad_to((B,capacity,heads,width)))[:,:T].reshape(B*T,C)
      else:
        state = initial.where(0,self.recurrent_state)
        outputs = []
        for index in range(capacity):
          key,value = k[:,index],v[:,index]
          unit_key,rate = kk[:,index],a[:,index]
          # The rank-one correction uses the old state, before applying decay.
          update = state*decay[:,index].unsqueeze(-2)-(state*unit_key.unsqueeze(-2)).sum(-1,keepdim=True)*(unit_key*rate).unsqueeze(-2)
          update = update+value.unsqueeze(-1)*key.unsqueeze(-2)
          state = (Tensor(T,device=x.device)>index).where(update,state) if isinstance(T,UOp) else update
          outputs.append((state*r[:,index].unsqueeze(-2)).sum(-1))
        store = self.recurrent_state.uop.store(state.uop)
        core = outputs[0].stack(*outputs[1:],dim=1).contiguous()
        # Native projections must finish reading the old shift cache before its write.
        core = Tensor(core.uop.after(self.recurrent_state.uop.after(store),
                                     self.cache_attn_x.uop.after(shift_store)))[:,:T].reshape(B*T,C)
      attention = (self.time_mix_ln(core).reshape(B,T,heads,width)+correction).reshape(B,T,C)*gate
      x = x+self.time_mix_output(attention)
      h = self.attn_norm_2(x)
      window = initial.where(0,self.cache_ffn_x).cat(h,dim=1).contiguous()
      ffn_store = self.cache_ffn_x.uop.store(window[:,T:T+1].uop)
      h = h+(window[:,:T]-h)*self.channel_mix_lerp_k['weight']
      result = (x+self.channel_mix_value(self.channel_mix_key(h).relu().square())).contiguous()
      return Tensor(result.uop.after(self.cache_ffn_x.uop.after(ffn_store))),v_first
    return _run(x,pos0,v_first)
