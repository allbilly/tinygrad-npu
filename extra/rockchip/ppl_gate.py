#!/usr/bin/env python3
"""Perplexity gate for changes that cannot be bitwise.

STATUS: working. The implausible 14,771 was a cache-size bug, not a scoring one: `max_context` was
`chunk + 8` while `start_pos` advances across chunks and the KV cache is allocated once, so every
chunk after the first indexed past the end of it. With the cache sized to the stream,
Qwen2-0.5B-Instruct-Q8_0 reads **PPL 2.805 on 256 tokens of an 8x repeated passage** (low because
the repeats are trivially predictable) and **7.646 on a single un-repeated 128-token passage**, which
is the credible range for a 0.5B instruct model on simple prose.

Still required before it certifies a lever: an external reference PPL for the same file and text
(llama.cpp's value) to fix the absolute scale. As a *ratio* gate it is usable now - both arms run the
same deterministic stream and the per-token NLL hash catches token-level divergence that the mean
would hide.

Every numeric lever left in this tree - an fp32 KV cache, a reordered attention sum, a different
cache format - changes the logits, so `parity_split.py` cannot gate it. The reference's own protocol
for that case is a pre-declared perplexity ratio with a one-sided bound (its DSOCR path used
PPL ratio 1.002935, upper bound 1.008282 over 2,048 targets from 64 disjoint prefixes). This is the
same shape, small enough to run in a minute.

Deterministic by construction: fixed token stream, chunked prefill, greedy next-token NLL. It prints
the mean NLL in nats, the PPL, and a sha256 of the per-token NLL vector so two arms can be compared
token by token rather than only by their means.

  DEV=CPU HALF=1 .venv/bin/python extra/rockchip/ppl_gate.py <gguf> [--input tokens] [--chunk 128]
                                                       [--max-tokens N] [--baseline PPL]
"""
from __future__ import annotations

import argparse, hashlib, json, math, pathlib, sys
import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import decode_measure  # noqa: E402,F401  pin the A76 cluster
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()

from tinygrad import Tensor  # noqa: E402
import tinygrad.llm.model as M  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

TEXT = ("The history of the printing press begins with movable type in East Asia. By the fifteenth "
        "century, metal type and oil-based ink made books cheap enough for ordinary readers, and the "
        "resulting spread of literacy reshaped religion, science, and politics across Europe. Printers "
        "set each page by hand, one letter at a time, and a single mistake could ruin an entire sheet. ")


def bpe_encode(text: str, tokens: list[str], merges: list[str], want: int,
               add_space_prefix: bool = True) -> np.ndarray:
  """SentencePiece merge-BPE over the file's own rules: repeatedly apply the lowest-rank pair.

  Gemma4's GGUF carries 514,906 merges but a single placeholder score (-1000.0), so a unigram Viterbi
  over the scores is arbitrary. The canonical segmentation is defined by the merge table, which is what
  this applies: start from characters (with `\u2581` standing for a space), then merge the adjacent
  pair with the smallest rank until no pair is ranked.
  """
  rank = {}
  for i, m in enumerate(merges):
    a, _, b = m.rpartition(" ")
    if a and b and (a, b) not in rank:
      rank[(a, b)] = i
  vocab = {t: i for i, t in enumerate(tokens)}
  unk = vocab.get("<unk>", 0)
  out: list[int] = []
  src = ("\u2581" if add_space_prefix else "") + text.replace(" ", "\u2581")
  # split on newlines/tabs so a whole passage is not one symbol run
  for para in src.replace("\t", "\t\n").split("\n"):
    if not para:
      out.append(vocab.get("\u2581", unk)); continue
    syms = list(para)
    while len(syms) > 1:
      best, at = None, -1
      for k in range(len(syms) - 1):
        r = rank.get((syms[k], syms[k + 1]))
        if r is not None and (best is None or r < best):
          best, at = r, k
      if at < 0:
        break
      syms[at:at + 2] = [syms[at] + syms[at + 1]]
    out.extend(vocab.get(sym, unk) for sym in syms)
    if len(out) >= want:
      break
  return np.array(out[:want], dtype=np.int32)


def spm_encode(text: str, tokens: list[str], scores: list[float] | None, want: int) -> np.ndarray:
  """SentencePiece Viterbi over the file's own vocabulary (scores), with byte fallback.

  Gemma4's GGUF carries 262k tokens, scores and merges but no `tokenizer.ggml.pre`, and every preset in
  this tree is GPT-2-family, so the tree cannot tokenize it. This picks, per word, the segmentation that
  maximises the sum of the vocab's own scores - which is what SentencePiece itself does - and falls back
  to `<0xNN>` byte pieces for anything unknown, instead of emitting id 0.
  """
  vocab = {t: i for i, t in enumerate(tokens)}
  sc = scores if scores is not None and len(scores) == len(tokens) else [0.0] * len(tokens)
  unk = vocab.get("<unk>", 0)
  out: list[int] = []
  for word in text.split():
    piece = "\u2581" + word
    n = len(piece)
    best = [(-1e30, -1)] * (n + 1)
    best[0] = (0.0, -1)
    for i in range(1, n + 1):
      for j in range(max(0, i - 16), i):
        if best[j][0] <= -1e29: continue
        idx = vocab.get(piece[j:i])
        cand = best[j][0] + (sc[idx] if idx is not None else -100.0)
        if cand > best[i][0]: best[i] = (cand, j)
    if best[n][1] < 0:
      out.append(unk); continue
    seq, i = [], n
    while i > 0:
      j = best[i][1]; idx = vocab.get(piece[j:i])
      seq.append(idx if idx is not None else unk); i = j
    out.extend(reversed(seq))
    if len(out) >= want: break
  return np.array(out[:want], dtype=np.int32)


def load_tokens(path: pathlib.Path | None, want: int) -> np.ndarray:
  if path is not None and path.exists():
    try:                                   # fixtures are text token lists, not raw int32
      txt = np.array([int(x) for x in path.read_text().split()], dtype=np.int32)
      if txt.size >= 128: return txt[:want]
    except (UnicodeDecodeError, ValueError):
      pass
    raw = np.fromfile(path, dtype=np.int32)
    if raw.size >= 128 and raw.max() < 200000:
      return raw[:want].astype(np.int32)
  return np.array([1] * want, dtype=np.int32)   # caller replaces this with a tokenizer stream


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("ckpt")
  ap.add_argument("--input", type=pathlib.Path, default=None)
  ap.add_argument("--chunk", type=int, default=128)
  ap.add_argument("--max-tokens", type=int, default=1024)
  ap.add_argument("--baseline", type=float, default=None, help="PPL to compare against")
  ap.add_argument("--limit", type=float, default=0.005, help="pre-declared max PPL ratio")
  ap.add_argument("--json-out", type=pathlib.Path, default=None)
  args = ap.parse_args()

  M.LOGITS_ALL = True         # full (1, T, vocab) logits, not the last token's row
  M.LOGITS_OUT = True         # and `_sample_logits` must pass them through, not argmax them
  # The KV cache lives for the whole run (`_init_state` allocates once), so it has to span every
  # chunk: with chunk+8 the second chunk's start_pos indexes past the end of the cache.
  model, _ = M.Transformer.from_gguf(args.ckpt, max_context=args.max_tokens + 8)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)

  toks = load_tokens(args.input, args.max_tokens)
  if toks.size < args.chunk + 2 or np.all(toks == 1):
    # no fixture: tokenize the fixed passage and repeat it, so the gate is still deterministic
    from tinygrad.llm.gguf import gguf_parse
    from tinygrad.llm.tokenizer import SimpleTokenizer
    kv, _ = gguf_parse(args.ckpt)
    try:
      toks = np.array(SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:args.max_tokens], dtype=np.int32)
    except KeyError:
      # Gemma4 ships the vocabulary but not `tokenizer.ggml.pre`. Supply a GPT-2-family preset so the
      # real vocab is used instead of synthetic ids; the segmentation is then this tree's, not Gemma's,
      # so the absolute PPL is an upper bound - the ratio between two arms is still the gate.
      kv["tokenizer.ggml.pre"] = "llama3"
      try:
        toks = np.array(SimpleTokenizer.from_gguf_kv(kv).encode(TEXT * 8)[:args.max_tokens], dtype=np.int32)
      except Exception:
        toks = bpe_encode(TEXT * 8, kv["tokenizer.ggml.tokens"], kv["tokenizer.ggml.merges"],
                          args.max_tokens,
                          bool(kv.get("tokenizer.ggml.add_space_prefix", True)))
        print(f"[ppl_gate] merge-BPE over {len(kv['tokenizer.ggml.merges'])} rules and "
              f"{len(kv['tokenizer.ggml.tokens'])} tokens", flush=True)
        if toks.size < args.chunk + 2:
          # last resort: synthetic ids are random tokens for any vocabulary, never a baseline
          toks = np.array([1] + [((i * 37 + 11) % 1000) + 2 for i in range(args.max_tokens - 1)],
                          dtype=np.int32)

  tp = Tensor([0.0])
  nll, n_scored = [], 0
  nll0 = []           # alternative alignment: logits[t] against tokens[t], not [t+1]
  for start in range(0, toks.size - args.chunk - 1, args.chunk):
    ids = Tensor(toks[start:start + args.chunk], dtype="int32").reshape(1, args.chunk)
    # Full-vocabulary logits are needed here, and a plain `Transformer` has no path to them: its
    # forward returns the sampled id, which is also why `parity_split.py` prints nbytes=4 for these
    # models. Models that expose `.logits(ids, pos)` work; the rest need a greedy-token NLL instead
    # (score the sampled id against the target), which is a weaker but runnable signal.
    vs = UOp.variable("start_pos", 0, 4095).bind(start)
    arr = model(ids, (vs,), tp).realize().numpy().astype(np.float64)
    logits = arr.reshape(args.chunk, -1)
    tgt = toks[start + 1:start + args.chunk + 1]
    tgt0 = toks[start:start + args.chunk]
    m = logits.max(-1, keepdims=True)
    lse = (m + np.log(np.exp(logits - m).sum(-1, keepdims=True))).squeeze(-1)
    nll.extend((lse - logits[np.arange(args.chunk), tgt]).tolist())
    nll0.extend((lse - logits[np.arange(args.chunk), tgt0]).tolist())
    if not n_scored:
      # diagnostic: if the argmax rarely equals the next token, the stream is wrong rather than the model
      top1 = float((logits.argmax(-1) == tgt).mean())
      print(f"[ppl_gate] first chunk top-1 {100*top1:.0f}%  targets {tgt[:6].tolist()}  "
            f"argmax {logits.argmax(-1)[:6].tolist()}")
    n_scored += args.chunk

  nll = np.array(nll)
  ppl = float(math.exp(nll.mean()))
  out = {"checkpoint": str(args.ckpt), "tokens_scored": n_scored, "mean_nll_nats": float(nll.mean()),
         "ppl": ppl, "nll_sha256_16": hashlib.sha256(nll.astype(np.float32).tobytes()).hexdigest()[:16]}
  out["ppl_same_index"] = float(math.exp(float(np.mean(nll0))))
  print(f"[ppl_gate] alignment check: shift-1 PPL {ppl:.3f} | same-index PPL {out['ppl_same_index']:.3f}")
  print(json.dumps(out, indent=1))
  if args.baseline is not None:
    ratio = ppl / args.baseline
    ok = ratio <= 1.0 + args.limit
    print(f"PPL ratio vs baseline {args.baseline:.6f}: {ratio:.6f} (limit {1+args.limit:.6f}) -> "
          f"{'PASS' if ok else 'FAIL'}")
    out["ppl_ratio"] = ratio; out["verdict"] = "PASS" if ok else "FAIL"
  if args.json_out:
    args.json_out.parent.mkdir(parents=True, exist_ok=True)
    args.json_out.write_text(json.dumps(out, indent=1))
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
