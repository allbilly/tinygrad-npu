"""Gemma4 dense text decoder with per-layer inputs and shared K/V attention.

Equations follow the published Gemma4TextModel and Gemma4TextDecoderLayer.
The auxiliary embedding is split by vocabulary rows, avoiding a single multi-GB
allocation and keeping per-buffer indexing within ordinary integer ranges.
"""
from __future__ import annotations
import math, pathlib
from dataclasses import replace
from tinygrad import Device, Tensor, TinyJit, UOp, dtypes, function, getenv, nn
from tinygrad.llm.gguf import _GGML_NATIVE, _GGML_QUANT, gguf_parse, gguf_shard
from tinygrad.llm.model import Transformer, TransformerBlock, TransformerConfig, apply_rope, precompute_freqs_cis
from tinygrad.uop.ops import resolve


#: fp16 chunk parameters built by `SegmentedEmbedding`. 16 when the mirror is materialised, 0 when
#: the table is read from the checkpoint's Q8 rows. The mirror is 4.38 GiB for the 2B and the model
#: does not load without dropping it (M557), so a harness asserts this counter to prove which path ran.
SEGMENT_CHUNKS = 0


class SegmentedEmbedding:
  def __init__(self, vocab:int, width:int, rows:int=16384, packed:bool=False):
    if min(vocab,width,rows)<1:raise ValueError('Embedding dimensions must be positive')
    self.rows,self.vocab,self.width = rows,vocab,width
    # The table is attached after `load_state_dict`: a Tensor attribute here would be walked as a
    # parameter by `get_state_dict`, which then expects `per_layer_token_embd.table` in the
    # checkpoint and fails closed (that is how this key error surfaced).
    self.table = None
    if not packed:
      global SEGMENT_CHUNKS
      self.chunks = [nn.Embedding(min(rows,vocab-start),width) for start in range(0,vocab,rows)]
      SEGMENT_CHUNKS += len(self.chunks)
    else:
      # Q8-backed: the same rows the chunks would hold, read from the checkpoint bytes. The masked
      # sum below is then a single gather (one chunk covers an id and the other 15 add exact zeros),
      # and rounding to the chunks' fp16 happens in the same place.
      self.chunks = []

  def attach(self, table:Tensor) -> None:
    """Point the fallback at the checkpoint's Q8 rows instead of a materialised fp16 mirror."""
    self.table = table

  def __call__(self, ids:Tensor) -> Tensor:
    if self.table is not None:
      try:
        from extra.rockchip.kernels.cpu.embedding_native import PackedQ8Embedding
      except ImportError:
        from kernels.cpu.embedding_native import PackedQ8Embedding
      return PackedQ8Embedding(self.table, self.vocab, self.width)(ids).float()
    result = None
    for index,chunk in enumerate(self.chunks):
      start,count = index*self.rows,chunk.weight.shape[0]
      assert isinstance(count,int)
      local = (ids-start).clamp(0,count-1)
      values = chunk(local).float()
      values = ((ids>=start)&(ids<start+count)).unsqueeze(-1).where(values,0)
      result = values if result is None else result+values
    assert result is not None
    return result


def segment_embedding_entries(entries:dict, name:str, rows:int) -> dict:
  data,shape,typ = entries[name]
  if len(shape)!=2 or rows<1:raise ValueError('Expected a matrix and positive embedding row chunk')
  vocab,width = shape
  if typ in _GGML_QUANT:block,nbytes = _GGML_QUANT[typ]
  elif typ in _GGML_NATIVE:block,nbytes = 1,_GGML_NATIVE[typ].itemsize
  else:raise ValueError('Unsupported embedding storage type')
  if width%block:raise ValueError('Embedding rows must align to quantization blocks')
  row_bytes = width//block*nbytes
  result = {key:value for key,value in entries.items() if key!=name}
  for index,start in enumerate(range(0,vocab,rows)):
    count = min(rows,vocab-start)
    result[name.removesuffix('.weight')+f'.chunks.{index}.weight'] = (data[start*row_bytes:(start+count)*row_bytes],(count,width),typ)
  return result


def _side_table_readable(entry:tuple) -> bool:
  """True when the packed side gather can read this checkpoint's rows directly.

  Same predicate as the `side_embedding_packed` build at the end of `from_gguf`: Q8_0 storage, the
  CPU device, and an importable kernel. When it is false the 16-chunk fp16 mirror is the only
  reader and must be materialised.
  """
  import tinygrad.llm.model as _M
  if not (_M.PLE_GATHER_PACKED and entry[2] == 8 and Device.DEFAULT == 'CPU'): return False
  try:
    from extra.rockchip.kernels.cpu.embedding_native import PackedQ8Embedding  # noqa: F401
  except ImportError:
    try:
      from kernels.cpu.embedding_native import PackedQ8Embedding  # noqa: F401
    except ImportError:
      return False
  return True


def _native_rms(norm, x:Tensor) -> Tensor:
  """Fused bitwise per-head rmsnorm, or the graph's two-kernel form when declined."""
  import tinygrad.llm.model as _M
  if not _M.RMS_NORM_NATIVE: return norm(x)
  try:
    from extra.rockchip.kernels.cpu.rmsnorm_native import norm as _n, norm_noweight as _nw, supported as _ok
  except ImportError:
    try:
      from kernels.cpu.rmsnorm_native import norm as _n, norm_noweight as _nw, supported as _ok
    except ImportError:
      return norm(x)
  w = getattr(norm, 'weight', None)
  if w is None: return _nw(x, norm.eps)
  return _n(x, w, norm.eps) if _ok(x, w) else norm(x)


#: Fused block-norm calls. A module-level counter, not `rmsnorm_native.CALLS`: the import inside
#: `_native_rms` can resolve to `extra.rockchip.kernels.cpu.rmsnorm_native` while a harness holds
#: `rmsnorm_native`, and a counter read through the other object reads 0 (M518).
BLOCK_RMS_CALLS = 0
#: Fused rope+store calls. Mechanism counter for the `KV_ROPE_FUSED` arm.
KV_ROPE_CALLS = [0]


def _block_rms(norm, x:Tensor) -> Tensor:
  """A per-layer block norm through the fused kernel, or the graph's two-kernel form.

  `_native_rms` is gated on `RMS_NORM_NATIVE`, which is on for the q/k/v norms; the block norms get
  their own switch so this change is priced on its own. The fused norm is bitwise at the real
  geometry (`rmsnorm_native`'s own gate, f32 and half weights and weightless), so the model's logits
  are the gate here.
  """
  global BLOCK_RMS_CALLS
  import tinygrad.llm.model as _M
  if not _M.BLOCK_NORM_NATIVE:
    return norm(x)
  BLOCK_RMS_CALLS += 1
  return _native_rms(norm, x)


def _native_attention(q:Tensor, kv:Tensor, end:int|UOp) -> Tensor|None:
  """Fused causal attention for Gemma4's geometry, or None to use the explicit masked path.

  `q` is (1,H,T,D) float, `kv` the whole fp16 cache (1,2,KVH,CAP,D), `end` the exclusive position of
  the last query. Gemma4 scores at **1.0** (Q and K are per-head normalised) while the kernel bakes
  1/sqrt(D), so q is pre-scaled by sqrt(D): one fp32 multiply, and (q*sqrt(D))·k * 1/sqrt(D) = q·k up
  to the rounding of that multiply. The ids gate checks the result.
  """
  try:
    from extra.rockchip.kernels.cpu.attn_native import attention as _attn, supported as _ok
  except ImportError:
    try:
      from kernels.cpu.attn_native import attention as _attn, supported as _ok   # extra/rockchip on sys.path
    except ImportError:
      return None
  tokens, capacity = q.shape[2], kv.shape[3]
  if not isinstance(tokens, int) or not _ok(tokens, q.shape[1], kv.shape[2], q.shape[3], capacity):
    return None
  start = end - tokens if isinstance(end, int) else end - tokens
  return _attn(q * math.sqrt(q.shape[3]), kv, start)


class Gemma4Block(TransformerBlock):
  prepared_attention_compatible = False  # Generic prepared attention uses a different score scale.
  attention_score_scale = 1.0
  # The fused causal kernel handles the normalised Q/K/V at score scale 1.0 (see _native_attention);
  # it returns None for any geometry it does not support, which falls back to the explicit masked
  # softmax below. Sliding layers are safe here because their window (512) is not narrower than the
  # cache capacity, so the causal mask is the whole mask.
  # Prefill uses the fused causal kernel: 1093.12 -> 709.37 ms (1.54x) on the official 3+3, and its
  # arithmetic checks against the explicit softmax at 9.0e-7 relative error in float64
  # (docs/rknpu/results/gemma4-src/check_attn.py). `attn.c` bounds its loop at `pos+i`, so the earlier
  # "2.8x slower" reading was two mistakes: the hook's `from extra.rockchip.kernels.cpu.attn_native import ...`
  # raised ImportError, which the hook swallowed as `return None`, and the number came from a single
  # trial with one warm-up that included compilation.
  prefill_attention = staticmethod(_native_attention)
  # Decode uses the same fused kernel as prefill. The old "neutral" note (9.019 vs 9.012) predates
  # `attn_native.SPLIT_DECODE`, and it compared two of OUR variants: the reference's own fast recipe
  # measures this class at 3.36 ms/token in 35 calls (docs/rknpu/results/ref-calls-fast.jsonl), against
  # ~9 ms for the explicit path here. Re-enabled to measure against that number, not against the sibling.
  decode_attention = staticmethod(_native_attention)

  def __init__(self, config:TransformerConfig, side_dim:int, shared:bool):
    super().__init__(config)
    self.shared,self.side_dim = shared,side_dim
    self.v_norm = nn.RMSNorm(config.head_dim,config.norm_eps,elementwise_affine=False)
    self.layer_output_scale = {'weight':Tensor.ones(1)}
    if side_dim:
      self.inp_gate = nn.Linear(config.dim,side_dim,bias=False)
      self.proj = nn.Linear(side_dim,config.dim,bias=False)
      self.post_norm = nn.RMSNorm(config.dim,config.norm_eps)
    if shared:
      del self.attn_k,self.attn_v,self.attn_k_norm

  def _init_state(self, x:Tensor):
    if not hasattr(self,'freqs_cis'):
      self.freqs_cis = precompute_freqs_cis(self.config.rope_dim,self.config.max_context,self.config.rope_theta,
                                            device=x.device,factors=self.config.rope_factors)
    if not self.shared and not hasattr(self,'cache_kv'):
      self.cache_kv = Tensor.zeros(2,x.shape[0],self.config.n_kv_heads,self.config.max_context,self.config.head_dim,
                                   device=x.device,
                                   dtype=dtypes.float if __import__('tinygrad.llm.model', fromlist=['KV_FP32']).KV_FP32
                                   else dtypes.half).realize()

  def _attend(self, x:Tensor, start_pos:int|UOp, shared:Tensor|None) -> Tensor:
    batch,length,_ = x.shape
    head,heads,kv_heads = self.config.head_dim,self.config.n_heads,self.config.n_kv_heads
    if self.shared:
      query_projection,k_projection,v_projection = self.attn_q(x),None,None
    elif (joint:=getattr(self,'attn_qkv',None)) is not None:
      # `fuse_linears` fuses q/k/v into one GEMM on layers that keep their own K/V; slice it the way
      # the generic block does. Shared layers have no attn_k/attn_v, so they are never fused.
      qkv = joint(x)
      qw,kw,vw = self._qkv_widths
      query_projection,k_projection,v_projection = qkv[...,:qw],qkv[...,qw:qw+kw],qkv[...,qw+kw:qw+kw+vw]
    else:query_projection,k_projection,v_projection = self.attn_q(x),self.attn_k(x),self.attn_v(x)
    q = query_projection.reshape(batch,length,heads,head).transpose(1,2)
    q = apply_rope(_native_rms(self.attn_q_norm,q),self.freqs_cis[start_pos:start_pos+length])
    if self.shared:
      if shared is None:raise ValueError('Shared Gemma4 layer needs its source K/V tensor')
      assigned = shared
    else:
      assert k_projection is not None and v_projection is not None
      k = k_projection.reshape(batch,length,kv_heads,head).transpose(1,2)
      v = v_projection.reshape(batch,length,kv_heads,head).transpose(1,2)
      import tinygrad.llm.model as _M
      k_norm = _native_rms(self.attn_k_norm,k)
      v = _native_rms(self.v_norm,v)
      fused = None
      if _M.KV_ROPE_FUSED:
        try:
          from extra.rockchip.kernels.cpu.kv_rope_native import store as _kv_store
        except ImportError:
          try:
            from kernels.cpu.kv_rope_native import store as _kv_store
          except ImportError:
            _kv_store = None
        if _kv_store is not None:
          # One kernel: rope over the leading `rope_dim` of k, then write both cache halves.
          fused = _kv_store(self.cache_kv, k_norm, v, self.freqs_cis[start_pos:start_pos+length], start_pos)
      if fused is not None:
        KV_ROPE_CALLS[0] += 1
        k, assigned = None, fused
      else:
        k = apply_rope(k_norm,self.freqs_cis[start_pos:start_pos+length])
        # store in the cache's own dtype: forcing half here made KV_FP32 inert for this model
        store = self.cache_kv[:,:,:,start_pos:start_pos+length,:].uop.store(
          Tensor.stack(k,v).cast(self.cache_kv.dtype).uop)
        assigned = Tensor(self.cache_kv.uop.after(store))
    end = start_pos+length
    if batch==1 and (attention:=(self.decode_attention if resolve(length==1) else self.prefill_attention)) is not None:
      # A fused kernel may decline this geometry (heads < 4, a symbolic extent, a wider window than
      # the cache); then fall through to the explicit masked path below instead of returning None.
      fused = attention(q.float(),assigned,end)
      if fused is not None: return self.attn_output(fused)   # (batch,length,heads*head), token-major
    k,v = assigned[0,:,:,:end,:],assigned[1,:,:,:end,:]
    if heads!=kv_heads:k,v = k.repeat_interleave(heads//kv_heads,dim=1),v.repeat_interleave(heads//kv_heads,dim=1)
    query = Tensor.arange(x.max_shape[1],dtype=dtypes.int).to(x.device)[:length]+Tensor(start_pos,device=x.device,dtype=dtypes.int)
    key = Tensor.arange(self.config.max_context,dtype=dtypes.int).to(x.device)[:end]
    allowed = key.unsqueeze(0)<=query.unsqueeze(1)
    if self.config.sliding_window:allowed = allowed&(key.unsqueeze(0)>query.unsqueeze(1)-self.config.sliding_window)
    # Gemma4 normalizes Q, K and V and uses attention scale 1, not 1/sqrt(head).
    scores = q.matmul(k.transpose(-1,-2),dtype=dtypes.float32)+allowed.where(0,float('-inf'))
    result = scores.softmax(-1).matmul(v,dtype=dtypes.float32).transpose(1,2).reshape(batch,length,-1)
    return self.attn_output(result)

  def forward_with_inputs(self, x:Tensor, start_pos:int|UOp, side:Tensor|None, shared:Tensor|None) -> Tensor:
    self._init_state(x)
    @function(precompile=True, allow_implicit=True)
    def run(self:Gemma4Block, x:Tensor, start_pos:int|UOp, side:Tensor|None, shared:Tensor|None) -> Tensor:
      h = x+_block_rms(self.attn_post_norm, self._attend(_block_rms(self.attn_norm, x),start_pos,shared))
      h = h+_block_rms(self.ffn_post_norm, self._feed_forward(_block_rms(self.ffn_norm, h)))
      if self.side_dim:
        assert side is not None
        gate = self.inp_gate(h)
        activation = getattr(self,'cpu_gelu_activation',None)
        activated = activation(gate,side) if activation is not None else gate.gelu(approximate='tanh')*side
        h = h+_block_rms(self.post_norm, self.proj(activated))
      return (h*self.layer_output_scale['weight']).contiguous()
    return run(self,x,start_pos,side,shared)


class Gemma4Transformer(Transformer):
  def __init__(self, config:TransformerConfig, hiddens:tuple[int,...], sliding:tuple[bool,...], swa_head:int,
               shared_layers:int, side_dim:int, side_vocab:int, full_factors:tuple[float,...], embedding_rows:int=16384,
               side_packed:bool=False):
    if len(hiddens)!=config.num_blocks or len(sliding)!=config.num_blocks or not 0<=shared_layers<config.num_blocks:
      raise ValueError('Invalid Gemma4 layer configuration')
    if config.num_experts:raise ValueError('This Gemma4 decoder currently supports dense models')
    super().__init__(replace(config,num_blocks=0,sliding_layers=()))
    self.config,self.side_dim = config,side_dim
    self.first_shared = config.num_blocks-shared_layers
    seen:set[bool] = set()
    for index in range(config.num_blocks):
      window = config.sliding_window if sliding[index] else 0
      head = swa_head if sliding[index] else config.head_dim
      shared = index>=self.first_shared
      if shared and sliding[index] not in seen:raise ValueError('Shared layer has no earlier matching K/V source')
      seen.add(sliding[index])
      layer = replace(config,hidden_dim=hiddens[index],head_dim=head,v_head_dim=head,rope_dim=head,qk_norm=head,
                      rope_theta=config.swa_rope_theta if sliding[index] else config.rope_theta,
                      rope_factors=None if sliding[index] else full_factors,sliding_window=window,sliding_window_pattern=0,
                      sliding_layers=(),ffn_activation='gelu_tanh',post_norm=True)
      self.blk.append(Gemma4Block(layer,side_dim,shared))
    if side_dim:
      self.per_layer_token_embd = SegmentedEmbedding(side_vocab,config.num_blocks*side_dim,embedding_rows,packed=side_packed)
      self.per_layer_model_proj = nn.Linear(config.dim,config.num_blocks*side_dim,bias=False)
      self.per_layer_proj_norm = nn.RMSNorm(side_dim,config.norm_eps)
    # Same split the generic Transformer uses: one jit specialised for prefill, one for rollout.
    # Without it every step re-executes ~35 block functions eagerly (measured 2.97 s/step).
    self.prefill_jit = TinyJit(self._step)
    self.rollout_jit = TinyJit(self._step)

  def _side_inputs(self, x:Tensor, ids:Tensor|None) -> Tensor|None:
    if not self.side_dim:return None
    shape = (*x.shape[:-1],self.config.num_blocks,self.side_dim)
    projected = self.per_layer_proj_norm((self.per_layer_model_proj(x)/math.sqrt(self.config.dim)).reshape(shape))
    if ids is None:return projected
    import tinygrad.llm.model as _M
    packed = getattr(self, 'side_embedding_packed', None)
    if packed is not None and _M.PLE_GATHER_PACKED:
      # fp32 and row-pooled: the block multiplies this by sqrt(side_dim) and adds it to an fp32
      # projection, so the gather must not round to half, and the rows must use the same four
      # threads the rest of the prefill does.
      identity = packed(ids, fp32=True, pooled=True).reshape(shape)*math.sqrt(self.side_dim)
    else:
      identity = self.per_layer_token_embd(ids).reshape(shape)*math.sqrt(self.side_dim)
    return (projected+identity)/math.sqrt(2)

  def _decode(self, x:Tensor, start_pos:int|UOp, side:Tensor|None) -> Tensor:
    caches:dict[bool,Tensor] = {}
    _model = __import__('tinygrad.llm.model', fromlist=['FFN_LAYER'])
    for index,block in enumerate(self.blk):
      # The FFN hook is called inside the block, so the layer index has to be published here: this
      # loop, not `model.py`'s, is the one gemma4 executes.
      _model.FFN_LAYER[0] = index
      assert isinstance(block,Gemma4Block)
      is_swa = bool(block.config.sliding_window)
      source = caches.get(is_swa) if block.shared else None
      row = side[:,:,index,:].contiguous() if side is not None else None
      x = block.forward_with_inputs(x,start_pos,row,source)
      if not block.shared:
        # The source block call must complete before a sharing layer reads its cache.
        caches[is_swa] = Tensor(block.cache_kv.uop.after(x.uop))
    if __import__('tinygrad.llm.model', fromlist=['LOGITS_ALL']).LOGITS_ALL:
      # Perplexity gate: one distribution per position instead of the last token's row.
      # the softcap is part of the model's distribution (line below applies it to the last row), so a
      # gate that skipped it would measure a different function
      return self._softcap_logits(self.output(self.output_norm(x)))
    logits = self.output(self.output_norm(x[:,-1:]))[:,-1,:]
    return self._softcap_logits(logits)

  def __call__(self, tokens:Tensor, start_pos, temperature:Tensor, embd:Tensor|None=None) -> Tensor:
    """Benchmark contract: one prefill or one decode step -> the next token id.

    The generic `Transformer.__call__` runs every block through `_attention`, which Gemma4's
    shared-K/V layers do not have; its decoder is `_decode` (per-layer side inputs, scalar position,
    softcapped logits). Sampling is the generic `_sample_logits`, so greedy decode takes the same
    argmax path as every other model.
    """
    if len(start_pos) not in (1, tokens.shape[0]): raise ValueError('expected one shared position or one per row')
    if self._position_count is None: self._position_count = len(start_pos)
    if len(start_pos) != self._position_count: raise ValueError('position count is fixed for this model')
    if len(start_pos) != 1: raise ValueError("Gemma4's shared-K/V decoder is single-batch")
    pos = start_pos[0]
    if isinstance(pos, int): pos = UOp.variable('start_pos_0', 0, self.max_context - 1).bind(pos)
    jit = self.prefill_jit if tokens.shape[1] != 1 else self.rollout_jit
    return jit(tokens.contiguous(), temperature, pos, embd)

  def _step(self, tokens:Tensor, temperature:Tensor, pos:UOp, embd:Tensor|None=None) -> Tensor:
    t = tokens.to(self.token_embd.weight.device)
    x = (self._embed(t) if embd is None else embd.to(t.device)).float() * self.config.embedding_scale
    logits = self._decode(x, pos, self._side_inputs(x, t)).to(tokens.device)
    return self._sample_logits(logits, temperature, tokens)

  def logits(self, tokens:Tensor, start_pos:int|UOp) -> Tensor:
    ids = tokens.to(self.token_embd.weight.device)
    x = self.token_embd(ids).float()*self.config.embedding_scale
    return self._decode(x,start_pos,self._side_inputs(x,ids)).to(tokens.device)

  def logits_from_embeddings(self, x:Tensor, start_pos:int|UOp) -> Tensor:
    if x.ndim!=3 or x.shape[-1]!=self.config.dim:raise ValueError('Expected (batch, tokens, model dimension) embeddings')
    return self._decode(x,start_pos,self._side_inputs(x,None))

  @staticmethod
  def from_gguf(gguf:Tensor|str|pathlib.Path, max_context:int|None=None, realize:bool=bool(getenv('REALIZE',0)),
                shard:int=1,mapped_cpu:bool=False) -> tuple[Gemma4Transformer,dict]:
    if shard!=1:raise ValueError('Gemma4 currently requires a single device')
    kv,entries = gguf_parse(gguf)
    arch = kv['general.architecture']
    if arch!='gemma4':raise ValueError('Expected a Gemma4 GGUF')
    blocks,dim = kv[arch+'.block_count'],kv[arch+'.embedding_length']
    hidden = kv[arch+'.feed_forward_length']
    hiddens = tuple(hidden) if isinstance(hidden,list) else (hidden,)*blocks
    sliding = tuple(kv[arch+'.attention.sliding_window_pattern'])
    shared_layers = int(kv.get(arch+'.attention.shared_kv_layers',0))
    for index in range(blocks-shared_layers,blocks):
      for name in ('attn_k.weight','attn_v.weight','attn_k_norm.weight'):entries.pop(f'blk.{index}.'+name,None)
    side_dim = kv.get(arch+'.embedding_length_per_layer_input',0)
    rows,side_vocab = 16384,0
    side_entry, side_packed = None, False
    # Kept before `gguf_shard`/`load_state_dict(consume=True)`: `TokenEmbedding.attach` reads the
    # same Q8_0 bytes the 16 chunks would hold, and `_embed` prefers it when `EMBED_PACKED` is on.
    token_entry = entries.get('token_embd.weight')
    if side_dim:
      # Kept before segmentation: the packed path reads one row per token from the whole Q8_0 table,
      # and the segmented entries are 16 masked lookups that the graph then fuses and sums.
      side_entry = entries['per_layer_token_embd.weight']
      side_vocab = side_entry[1][0]
      side_packed = _side_table_readable(side_entry)
      if side_packed:
        # The 16 fp16 chunks are a 4.38 GiB mirror of a 2.32 GiB Q8 table, and nothing reads them
        # once the packed gather exists. Keeping both is what pushed this load to 13.2 GiB and the
        # first `ab_fused_host` arm into an OOM kill with 177 MiB left (M557).
        entries = {name:value for name,value in entries.items() if not name.startswith('per_layer_token_embd.')}
      else:
        entries = segment_embedding_entries(entries,'per_layer_token_embd.weight',rows)
    # Type 30 is bf16 and this target's freestanding arm64 backend refuses `__bf16`. Widen that one
    # tensor to fp32 before it is built: bf16 -> fp32 is lossless, so no value changes. Keeping the
    # other entries in their stored types is what this tree's Linear/NPULinear paths expect (Q8_0
    # packed weights stay packed), unlike the reference which materialises everything as f16.
    for _name, (_data, _shape, _typ) in list(entries.items()):
      if _typ == 30:
        import numpy as _np
        _raw = _np.frombuffer(bytes(_data.numpy().tobytes()), dtype=_np.uint16)
        _wide = (_np.asarray(_raw, dtype=_np.uint32) << 16).view(_np.float32)
        entries[_name] = (Tensor(_wide.tobytes(), dtype=dtypes.uint8), _shape, 0)
    device = Device.DEFAULT
    state = gguf_shard(entries,(device,))
    factor_values = state.pop('rope_freqs.weight').tolist()
    if not isinstance(factor_values,list):raise ValueError('Expected a Gemma4 rotary factor vector')
    factors = tuple(float(value) for value in factor_values)
    state = {name.replace('post_attention_norm','attn_post_norm').replace('post_ffw_norm','ffn_post_norm'):value
             for name,value in state.items()}
    if 'output.weight' not in state:state['output.weight'] = state['token_embd.weight']
    head = kv[arch+'.attention.key_length']
    config = TransformerConfig(blocks,dim,hiddens[0],kv[arch+'.attention.head_count'],kv[arch+'.attention.head_count_kv'],
                               kv[arch+'.attention.layer_norm_rms_epsilon'],len(kv['tokenizer.ggml.tokens']),head,
                               kv.get(arch+'.rope.freq_base',1000000.),head,head,
                               max_context=min(max_context or kv[arch+'.context_length'],kv[arch+'.context_length']),
                               num_experts=kv.get(arch+'.expert_count',0),embedding_scale=math.sqrt(dim),
                               final_logit_softcap=kv.get(arch+'.final_logit_softcapping',0.),
                               sliding_window=kv[arch+'.attention.sliding_window'],swa_rope_theta=kv.get(arch+'.rope.freq_base_swa',10000.))
    model = Gemma4Transformer(config,hiddens,sliding,kv[arch+'.attention.key_length_swa'],shared_layers,side_dim,side_vocab,factors,rows,
                              side_packed=side_packed)
    model.gguf_loading = {'streamed':False,'resident_fp16':False,'devices':(device,),
                          'segmented_per_layer_embeddings':bool(side_dim) and not side_packed,'mapped_cpu':False}
    nn.state.load_state_dict(model,state,verbose=False,consume=True,realize=realize)
    if side_packed:
      model.per_layer_token_embd.attach(side_entry[0])
    # The generic `Transformer.from_gguf` sets this; this decoder has its own loader and never did,
    # so the token embedding always took the graph path (`E_128_48_32_4_4` and the 65536-row reduce).
    model.embedding_packed = None
    model.side_embedding_packed = None
    import tinygrad.llm.model as _M
    if token_entry is not None and token_entry[2] == 8 and Device.DEFAULT == 'CPU':
      try:
        from extra.rockchip.kernels.cpu.embedding_native import PackedQ8Embedding as _PE
      except ImportError:
        try:
          from kernels.cpu.embedding_native import PackedQ8Embedding as _PE
        except ImportError:
          _PE = None
      if _PE is not None:
        model.embedding_packed = _PE(token_entry[0].to('CPU').realize(), *token_entry[1])
    if (side_entry is not None and _M.PLE_GATHER_PACKED and side_entry[2] == 8 and Device.DEFAULT == 'CPU'):
      try:
        from extra.rockchip.kernels.cpu.embedding_native import PackedQ8Embedding
      except ImportError:
        try:
          from kernels.cpu.embedding_native import PackedQ8Embedding
        except ImportError:
          PackedQ8Embedding = None
      if PackedQ8Embedding is not None:
        model.side_embedding_packed = PackedQ8Embedding(side_entry[0].to('CPU').realize(), *side_entry[1])
    return model,kv
