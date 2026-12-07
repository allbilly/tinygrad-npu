import sys, codecs, heapq, itertools, typing, re, string, unicodedata, json, pathlib
from tinygrad.helpers import partition

class SimpleTokenizer:
  def __init__(self, normal_tokens:dict[str, int], special_tokens:dict[str, int], preset:str="llama3",
               bos_id:int|None=None, add_bos:bool=True, eos_id:int=0, eot_id:int|None=None, eom_id:int|None=None, chat_template:str|None=None):
    marks = preset in (qwen_next:=("qwen35", "qwen35moe", "qwen4"))
    preset = {**dict.fromkeys(qwen_next, "qwen2"),"minimax-m2":"gpt-4o","inkling2":"gpt-4o","deepseek-v3":"joyai-llm","lfm2":"qwen2"}.get(preset, preset)
    if preset not in ("llama3","llama-v3","llama-bpe","qwen2","olmo","kimi-k2","tekken","glm4","gpt-4o","joyai-llm","bailingmoe2","spark2_5"):
      raise ValueError(f"Invalid tokenizer preset '{preset}'")
    # https://github.com/openai/gpt-2/blob/9b63575ef42771a015060c964af2c3da4cf7c8ab/src/encoder.py#L9
    bs = [*range(33, 127), *range(161, 173), *range(174, 256)]  # bytes that map to themselves
    self._byte_decoder = {chr(b): b for b in bs} | {chr(256+i): b for i,b in enumerate(b for b in range(256) if b not in bs)}

    # https://github.com/ggml-org/llama.cpp/blob/94933c8c2eeaa9a7983e3f6c08af76bd86724094/src/llama-vocab.cpp#L286
    # each limit is one past the category's max codepoint (Z→U+3000, N→U+1FBF9, L→U+323AF, M→U+E01EF, P→U+1E95F, S→U+1FBCA)
    # compact adjacent codepoints into ranges: listing them all makes re spend seconds on large prompts
    def ucat_range(pre:str|tuple[str, ...]) -> str:
      limits = {"Z": 0x3001, "N": 0x1fbfa, "L": 0x323b0, "M": 0xe01f0, "P": 0x1e960, "S": 0x1fbcb}
      limit = max(limits[p if p in limits else p[0]] for p in (pre if isinstance(pre, tuple) else (pre,)))
      cps = enumerate(cp for cp in range(limit) if unicodedata.category(chr(cp)).startswith(pre))
      runs = [list(g) for _, g in itertools.groupby(cps, lambda e: e[1]-e[0])]
      return "".join(re.escape(chr(g[0][1])) + (f"-{re.escape(chr(g[-1][1]))}" if len(g) > 1 else "") for g in runs)
    r_ws, r_p_N, r_p_L = r"\t\n\x0b\x0c\r\x85" + ucat_range("Z"), ucat_range("N"), ucat_range(("L", "M") if marks else "L")
    contr, r_l, r_n = "(?i:'s|'t|'re|'ve|'m|'ll|'d)", f"[^\\r\\n{r_p_N}{r_p_L}]?", f"[{r_p_N}]" if preset == "tekken" else f"[{r_p_N}]{{1,3}}"
    r_p, r_w, r_t = f" ?[^{r_ws}{r_p_N}{r_p_L}]+[\\r\\n]*", f"{contr}|{r_l}[{r_p_L}]+", f"[{r_ws}]*[\\r\\n]+|[{r_ws}]+(?![^{r_ws}])|[{r_ws}]+"
    if preset == "olmo":
      r_w, r_n = f"'s|'t|'re|'ve|'m|'ll|'d| ?[{r_p_L}]+", f" ?[{r_p_N}]+"
      r_p, r_t = f" ?[^{r_ws}{r_p_N}{r_p_L}]+", f"[{r_ws}]+(?![^{r_ws}])|[{r_ws}]+"
    if preset in ("tekken", "gpt-4o", "kimi-k2"):
      r_up, r_lo = ucat_range(("Lu","Lt","Lm","Lo","M")), ucat_range(("Ll","Lm","Lo","M"))
      sfx = "" if preset == "tekken" else f"{contr}?"
      r_w = f"{r_l}[{r_up}]*[{r_lo}]+{sfx}|{r_l}[{r_up}]+[{r_lo}]*{sfx}"
      if preset != "kimi-k2": r_p = f" ?[^{r_ws}{r_p_N}{r_p_L}]+[\\r\\n/]*"
    self._pre_split = None
    self._pre_splits:tuple[re.Pattern,...] = ()
    if preset == "spark2_5":
      # Spark isolates digit runs, then individual digits (adjacent to CJK), then words; punctuation
      # and whitespace are not merged across those boundaries, which is what its tokenizer.json does.
      r_ps, r_pm = ucat_range(("P","S")), ucat_range("M")
      words = (f"[{re.escape(string.punctuation)}][A-Za-z]+|[^\\r\\n{r_p_L}{r_ps}]?[{r_p_L}{r_pm}]+|"
               f" ?[{r_ps}]+|[\\r\\n]|[{r_ws}]+(?![^{r_ws}])|[{r_ws}]+")
      self._pre_splits = tuple(re.compile(f"({pat})") for pat in
        (f"[{r_p_N}]{{1,3}}", "[\u4e00-\u9fa5\u3040-\u309f\u30a0-\u30ff]+", words, f"[{r_p_N}]"))
    if preset == "joyai-llm":
      r_ps = ucat_range(("P", "S"))
      r_p, r_w = f" ?[{r_ps}]+[\\r\\n]*", f"[{re.escape(string.punctuation)}][A-Za-z]+|[^\\r\\n{r_p_L}{r_ps}]?[{r_p_L}{ucat_range('M')}]+"
      # numbers and CJK runs are split off before the words
      self._pre_split = re.compile(f"({r_n}|[\u4e00-\u9fa5\u3040-\u309f\u30a0-\u30ff]+)")
    self._split_to_word = re.compile(f"({r_w}|{r_n}|{r_p}|{r_t})")
    self._split_to_sentence = re.compile("|".join(re.escape(tok) for tok in special_tokens.keys()) if special_tokens else r"(?!)")

    self._normal_tokens = {bytes(self._byte_decoder[c] for c in tok): tid for tok, tid in normal_tokens.items()}
    self._special_tokens = special_tokens
    self._tok2bytes = {tid: tok for tok, tid in self._normal_tokens.items()} | {tid: tok.encode() for tok, tid in self._special_tokens.items()}
    self.preset, self.chat_template = preset, chat_template
    self.bos_id, self.add_bos, self.eos_id, self.eot_id, self.eom_id = bos_id, add_bos, eos_id, eot_id, eom_id

  @staticmethod
  def from_gguf_kv(kv:dict):
    # https://github.com/ggml-org/llama.cpp/blob/94933c8c2eeaa9a7983e3f6c08af76bd86724094/src/llama-vocab.cpp#L1818-L1820
    vocab: typing.Iterable[tuple[str, int]] = ((tok, idx) for idx, tok in enumerate(kv["tokenizer.ggml.tokens"]))
    normal_tokens, special_tokens = partition(vocab, lambda e: kv["tokenizer.ggml.token_type"][e[1]] not in (2, 3, 4)) # UNKNOWN|CONTROL|USER_DEFINED
    special_tokens_dict = dict(special_tokens)
    if kv.get("tokenizer.ggml.model") == "rwkv":
      return RWKVTokenizer(kv)
    # ChatGLM3 stores pre=chatglm-spm with no merges and integral Unigram scores; the byte-level
    # BPE preset cannot express its dummy prefix, role segments, or <0xXX> byte fallback.
    # Some converters omit `pre`; a llama vocab with no merges and integral scores is the same
    # SentencePiece Unigram shape (TeleChat2).
    if kv.get("tokenizer.ggml.pre") == "chatglm-spm" or (
        "tokenizer.ggml.pre" not in kv and kv.get("tokenizer.ggml.model") == "llama"
        and not kv.get("tokenizer.ggml.merges")) or (
        kv.get("general.architecture") in ("gemma3n", "internlm2", "minicpm", "minicpm3")
        and not kv.get("tokenizer.ggml.merges")):
      return SentencePieceTokenizer(kv)
    return SimpleTokenizer(dict(normal_tokens), special_tokens_dict, kv["tokenizer.ggml.pre"],
      bos_id=kv.get('tokenizer.ggml.bos_token_id'), add_bos=kv.get('tokenizer.ggml.add_bos_token', True),
      eos_id=kv.get('tokenizer.ggml.eos_token_id', 0), eot_id=kv.get('tokenizer.ggml.eot_token_id', special_tokens_dict.get('<|im_end|>')),
      eom_id=kv.get('tokenizer.ggml.eom_token_id'), chat_template=kv.get('tokenizer.chat_template'))

  @staticmethod
  def from_hf(path:str|pathlib.Path, preset:str):
    path = pathlib.Path(path)
    cfg, tok = (json.loads((path / name).read_text()) for name in ("config.json", "tokenizer.json"))
    tok_cfg = json.loads((path / "tokenizer_config.json").read_text()) if (path / "tokenizer_config.json").exists() else {}
    added = {t["content"]: t["id"] for t in tok.get("added_tokens", [])}
    vocab = tok["model"]["vocab"]
    eos = cfg.get("eos_token_id", 0)
    eos = eos if isinstance(eos, list) else [eos]
    return SimpleTokenizer({t: i for t, i in vocab.items() if t not in added}, added, preset,
      bos_id=vocab.get(tok_cfg.get("bos_token")), eos_id=eos[0],
      eot_id=eos[1] if len(eos) > 1 else None, eom_id=eos[2] if len(eos) > 2 else None,
      chat_template=template.read_text() if (template:=path / "chat_template.jinja").exists() else tok_cfg.get("chat_template"))

  def _encode_word(self, word:bytes) -> list[int]:
    if (early_token:=self._normal_tokens.get(word)) is not None: return [early_token]
    parts = [bytes([b]) for b in word]
    # greedily merge any parts that we can
    while True:
      i = min([(sys.maxsize, -1)] + [(self._normal_tokens.get(parts[j]+parts[j+1], sys.maxsize), j) for j in range(len(parts)-1)])[1]
      if i == -1: break
      parts[i:i+2] = [parts[i] + parts[i+1]]
    try: return [self._normal_tokens[p] for p in parts]
    except KeyError: raise RuntimeError("token not found")
  def _encode_sentence(self, chunk:str) -> list[int]:
    if self._pre_splits:
      words = [chunk]
      for pattern in self._pre_splits: words = [piece for word in words for piece in pattern.split(word) if piece]
    elif self._pre_split is None: words = self._split_to_word.findall(chunk)
    else: words = [w for p in self._pre_split.split(chunk) for w in self._split_to_word.split(p) if w]
    return [tok for word in words for tok in self._encode_word(word.encode())]
  def encode(self, text:str) -> list[int]:
    tokens: list[int] = []
    pos = 0
    for match in self._split_to_sentence.finditer(text):
      tokens.extend(self._encode_sentence(text[pos:match.start(0)]) + [self._special_tokens[text[match.start(0):match.end(0)]]])
      pos = match.end(0)
    return tokens + self._encode_sentence(text[pos:])

  def decode(self, ids:list[int]) -> str: return b''.join(self._tok2bytes[tid] for tid in ids).decode(errors='replace')
  def stream_decoder(self) -> typing.Callable[..., str]:
    dec = codecs.getincrementaldecoder('utf-8')('replace')
    def _decode(tid:int|None=None) -> str: return dec.decode(self._tok2bytes[tid]) if tid is not None else dec.decode(b'', final=True)
    return _decode
  def is_end(self, token_id:int) -> bool: return token_id in (self.eos_id, self.eot_id, self.eom_id)

class RWKVTokenizer(SimpleTokenizer):
  """RWKV World longest-byte-prefix tokenizer; GGUF stores repr(bytes)[2:-1]."""
  def __init__(self, kv:dict):
    self.preset = 'rwkv'
    self.bos_id = kv.get('tokenizer.ggml.bos_token_id') if kv.get('tokenizer.ggml.add_bos_token',False) else None
    self.eos_id,self.eot_id,self.eom_id = kv.get('tokenizer.ggml.eos_token_id',0),kv.get('tokenizer.ggml.eot_token_id',261),None
    self._normal_tokens,self._tok2bytes = {},{}
    self._trie:dict = {}
    for index,(text,kind) in enumerate(zip(kv['tokenizer.ggml.tokens'],kv['tokenizer.ggml.token_type'])):
      value:bytes = typing.cast(bytes,codecs.escape_decode(text.encode('ascii'))[0]) if kind==1 else text.encode()
      self._tok2bytes[index] = value
      if kind!=1:continue
      if not value:raise ValueError('Empty RWKV vocabulary token')
      self._normal_tokens[value] = index
      node = self._trie
      for byte in value:node = node.setdefault(byte,{})
      node[-1] = index
    # The official HF tokenizer/template names token zero this way; GGUF uses <s>.
    marker = '<|rwkv_tokenizer_end_of_text|>'
    self._special_tokens = {marker:0}
    self._tok2bytes[0] = marker.encode()
    self._split_to_sentence = re.compile(re.escape(marker))

  def _encode_sentence(self, chunk:str) -> list[int]:
    data,offset,ids = chunk.encode(),0,[]
    while offset<len(data):
      node,index,best,end = self._trie,offset,None,offset
      while index<len(data) and data[index] in node:
        node = node[data[index]]
        index+=1
        if -1 in node:best,end = node[-1],index
      if best is None:raise ValueError('RWKV vocabulary cannot encode this byte')
      ids.append(best)
      offset = end
    return ids

class SentencePieceTokenizer(SimpleTokenizer):
  """SentencePiece BPE with GGUF merge ranks or piece scores and UTF-8 byte fallback.

  This handles Llama/MiniCPM BPE vocabularies, not SentencePiece Unigram models.
  BOS insertion belongs to the chat template, matching SimpleTokenizer's API.
  """
  def __init__(self, kv:dict):
    tokens,types = kv['tokenizer.ggml.tokens'],kv['tokenizer.ggml.token_type']
    self.preset = 'sentencepiece'
    self.bos_id = kv.get('tokenizer.ggml.bos_token_id') if kv.get('tokenizer.ggml.add_bos_token',True) else None
    self._sp_vocab = {s:i for i,s in enumerate(tokens) if types[i]==1}
    self._sp_segmented = kv.get('tokenizer.ggml.pre')=='chatglm-spm'
    registered = kv.get('tokenizer.tinygrad.special_token_ids')
    if registered is None and self._sp_segmented:registered = [i for i,kind in enumerate(types) if i>2 and kind in (3,4)]
    if registered is not None and any(type(i) is not int or not 0<=i<len(tokens) for i in registered):
      raise ValueError('Invalid registered SentencePiece special token IDs')
    allowed = set(registered) if registered is not None else None
    self._special_tokens = {s:i for i,s in enumerate(tokens) if types[i] in (2,3,4) and (allowed is None or i in allowed)}
    self._sp_special_ids = set(self._special_tokens.values())
    self._sp_prefix_ids = {i for i,s in enumerate(tokens) if types[i]==1 and s.startswith('▁')} if self._sp_segmented else set()
    self._sp_user = {s:i for i,s in enumerate(tokens) if types[i]==4 and s not in self._special_tokens}
    self._sp_user_pattern = re.compile('|'.join(re.escape(s) for s in sorted(self._sp_user,key=len,reverse=True))) if self._sp_user else None
    self.eos_id,self.eom_id = kv.get('tokenizer.ggml.eos_token_id',2),kv.get('tokenizer.ggml.eom_token_id')
    self.eot_id = kv.get('tokenizer.ggml.eot_token_id',self._special_tokens.get('<|im_end|>'))
    if kv.get('tokenizer.ggml.model')=='gemma4':
      self.eot_id = kv.get('tokenizer.ggml.eot_token_id',self._special_tokens.get('<turn|>'))
    if self._sp_segmented:
      self.eot_id = kv.get('tokenizer.ggml.eot_token_id',self._special_tokens.get('<|user|>'))
      self.eom_id = kv.get('tokenizer.ggml.eom_token_id',self._special_tokens.get('<|observation|>'))
    self._sp_bytes = {int(s[3:5],16):i for i,s in enumerate(tokens) if types[i]==6 and re.fullmatch(r'<0x[0-9A-Fa-f]{2}>',s)}
    self._sp_scores = kv.get('tokenizer.ggml.scores',[])
    self._sp_merges = {tuple(s.split(' ',1)):i for i,s in enumerate(kv.get('tokenizer.ggml.merges',[]))}
    if not self._sp_merges and (len(self._sp_scores)!=len(tokens) or
                               any(self._sp_scores[i]!=int(self._sp_scores[i]) for i in self._sp_vocab.values())):
      raise ValueError('SentencePiece Unigram tokenization is not supported')
    self._sp_prefix = kv.get('tokenizer.ggml.add_space_prefix',True)
    self._tok2bytes = {i:(b'' if types[i]==3 and allowed is not None and i not in allowed else
                         bytes([int(s[3:5],16)]) if types[i]==6 and re.fullmatch(r'<0x[0-9A-Fa-f]{2}>',s)
                         else s.replace('▁',' ').encode()) for i,s in enumerate(tokens)}
    if self._sp_segmented:
      for i,kind in enumerate(types):
        if kind==2:self._tok2bytes[i] = kv.get('tokenizer.tinygrad.unknown_surface',' ⁇ ').encode()
    self._split_to_sentence = re.compile('|'.join(re.escape(s) for s in self._special_tokens) or r'(?!)')

  def _encode_sentence(self, chunk:str) -> list[int]:
    if not chunk:return []
    pieces,protected = (['▁'],[False]) if self._sp_prefix else ([],[])
    def append_text(text:str):
      chars = list(text.replace(' ','▁'))
      pieces.extend(chars)
      protected.extend([False]*len(chars))
    if self._sp_user_pattern is not None:
      start = 0
      for match in self._sp_user_pattern.finditer(chunk):
        append_text(chunk[start:match.start()])
        pieces.append(match.group())
        protected.append(True)
        start = match.end()
      append_text(chunk[start:])
    else:append_text(chunk)
    previous,next_ = list(range(-1,len(pieces)-1)),list(range(1,len(pieces)+1))
    merges:list[tuple[float,int,int,str,str]] = []
    def offer(left:int):
      if left<0 or (right:=next_[left])>=len(pieces):return
      if protected[left] or protected[right]:return
      pair = pieces[left],pieces[right]
      if self._sp_merges:
        if pair not in self._sp_merges:return
        score = -self._sp_merges[pair]
      else:
        if (token:=self._sp_vocab.get(pair[0]+pair[1])) is None:return
        score = self._sp_scores[token]
      heapq.heappush(merges,(-score,left,right,*pair))
    for i in range(len(pieces)):offer(i)
    while merges:
      _,left,right,a,b = heapq.heappop(merges)
      if next_[left]!=right or pieces[left]!=a or pieces[right]!=b:continue
      pieces[left],pieces[right] = a+b,''
      next_[left] = next_[right]
      if next_[right]<len(pieces):previous[next_[right]]=left
      offer(previous[left])
      offer(left)
    result = []
    for piece in pieces:
      if not piece:continue
      if piece in self._sp_user:result.append(self._sp_user[piece])
      elif piece in self._sp_vocab:result.append(self._sp_vocab[piece])
      else:
        try:result.extend(self._sp_bytes[b] for b in piece.encode())
        except KeyError as exc:raise ValueError('SentencePiece byte fallback token is missing') from exc
    return result

  def decode(self, ids:list[int]) -> str:
    if self._sp_segmented:
      decoder = self.stream_decoder()
      return ''.join(decoder(i) for i in ids)+decoder()
    text = b''.join(self._tok2bytes[i] for i in ids).decode(errors='replace')
    return text.removeprefix(' ') if self._sp_prefix else text

  def stream_decoder(self) -> typing.Callable[..., str]:
    decoder,first = codecs.getincrementaldecoder('utf-8')('replace'),True
    def decode(tid:int|None=None) -> str:
      nonlocal first
      if self._sp_segmented and tid in self._sp_special_ids:
        text = decoder.decode(b'',final=True)
        decoder.reset()
        first = True
        return text+self._tok2bytes[tid].decode()
      data = self._tok2bytes[tid] if tid is not None else b''
      if tid is not None and first and data:
        if self._sp_prefix and (not self._sp_segmented or tid in self._sp_prefix_ids):data=data.removeprefix(b' ')
        first=False
      return decoder.decode(data,final=tid is None)
    return decode
