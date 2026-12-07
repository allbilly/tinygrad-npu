import unittest
from tinygrad.llm.tokenizer import SimpleTokenizer, SentencePieceTokenizer, RWKVTokenizer


def fixture(model:str, pre:str|None=None, merges:tuple[str, ...]=(), arch:str="llama",
            tokens:list[str]|None=None, types:list[int]|None=None) -> dict:
  tokens = tokens or ["<unk>", "<s>", "</s>", "a", "▁a"]
  types = types or [2, 3, 3, 1, 1]
  d = {"tokenizer.ggml.model": model, "general.architecture": arch,
       "tokenizer.ggml.tokens": tokens, "tokenizer.ggml.token_type": types,
       "tokenizer.ggml.scores": [0.0]*len(tokens)}
  if pre is not None: d["tokenizer.ggml.pre"] = pre
  if merges: d["tokenizer.ggml.merges"] = list(merges)
  return d


class TestTokenizerDispatch(unittest.TestCase):
  # The reference selects SentencePiece by model family. Four gate checkpoints (gemma2, gemma4,
  # phi3, tinyllama) carry pre='default' or no pre at all, used to raise here, and the benchmark
  # silently fed them a synthetic prompt.
  def test_llama_with_pre_default_is_sentencepiece(self):
    self.assertIsInstance(SimpleTokenizer.from_gguf_kv(fixture("llama", "default", ("▁ a",))), SentencePieceTokenizer)
    self.assertIsInstance(SimpleTokenizer.from_gguf_kv(fixture("llama", "default")), SentencePieceTokenizer)

  def test_llama_without_pre_is_sentencepiece(self):
    self.assertIsInstance(SimpleTokenizer.from_gguf_kv(fixture("llama", None, ("▁ a",))), SentencePieceTokenizer)

  def test_gemma4_without_pre_is_sentencepiece(self):
    self.assertIsInstance(SimpleTokenizer.from_gguf_kv(fixture("gemma4", None, ("▁ a",), arch="gemma4")), SentencePieceTokenizer)

  def test_gpt2_stays_byte_level(self):
    tok = SimpleTokenizer.from_gguf_kv(fixture("gpt2", "qwen2", ("a a",), arch="qwen2",
                                              tokens=["<unk>", "<s>", "</s>", "a"], types=[2, 3, 3, 1]))
    self.assertIs(type(tok), SimpleTokenizer)

  def test_rwkv_dispatch(self):
    tok = SimpleTokenizer.from_gguf_kv(fixture("rwkv", None, arch="rwkv", tokens=["<s>", "a", "ab"], types=[3, 1, 1]))
    self.assertIsInstance(tok, RWKVTokenizer)


if __name__ == '__main__':
  unittest.main()
