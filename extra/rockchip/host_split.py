"""Split the decode host column into its phases, on the certified qwen2-05b configuration.

The row's accounting is step = device + host, with host at 2.8 ms of a 21.04 ms step. This measures
what that 2.8 ms is made of, per token:

  item_prev    read the previous token out of the CPU buffer (forces the sync)
  embd         gather the embedding row for that token (only with --embd)
  call         Transformer.__call__ -> TinyJit capture dispatch
  realize      the executor run (kernel launches, device sync)
  item_new     read this step's token

Usage:
  .venv/bin/python extra/rockchip/host_split.py --ckpt <gguf> --npu --prompt 128 --gen 63 --context 512
"""
from __future__ import annotations

import argparse, pathlib, statistics, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import numpy as np

import decode_measure as dm  # pins affinity at import
import thread_split
thread_split.install()

from tinygrad.llm.kernels import replay_c as RC
from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough "
        "for ordinary readers, and the resulting spread of literacy reshaped religion, "
        "science, and politics across Europe. ") * 8


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", required=True)
  ap.add_argument("--prompt", type=int, default=128)
  ap.add_argument("--gen", type=int, default=63)
  ap.add_argument("--context", type=int, default=512)
  ap.add_argument("--warm", type=int, default=8)
  ap.add_argument("--embd", action="store_true")
  ap.add_argument("--npu", action="store_true")
  ap.add_argument("--json-out", default=None)
  args = ap.parse_args()
  RC.install()

  kv, _ = gguf_parse(args.ckpt)
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT)[:args.prompt]
  except KeyError:
    # Same fallback as bench_llm.py: TinyLlama's Q8_0 has no `tokenizer.ggml.pre`, and the certified
    # tinyllama row was measured with synthetic ids (`prompt_source: synthetic`), so this matches it.
    vocab = len(kv["tokenizer.ggml.tokens"]) if "tokenizer.ggml.tokens" in kv else kv[f"{kv['general.architecture']}.vocab_size"]
    ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(args.prompt - 1)]
  model, _ = Transformer.from_gguf(args.ckpt, max_context=args.context)
  if args.npu:
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  temperature = Tensor([0.0])
  v_start = UOp.variable("start_pos", 0, args.context - 1)

  embd_rows = None
  if args.embd:
    import ctypes
    w = model.token_embd.weight
    u = w.realize().uop
    embd_rows = np.ctypeslib.as_array((ctypes.c_uint16 * u.max_numel()).from_address(u.buffer._buf)) \
      .view(np.float16).reshape(w.shape)

  def embd_of(tok: list[int]) -> Tensor:
    return Tensor(embd_rows[tok].astype(np.float32)).reshape(1, len(tok), -1)

  out = model(Tensor(ids, dtype="int32").reshape(1, -1), (v_start.bind(0),), temperature,
              embd=embd_of(ids) if embd_rows is not None else None).realize()
  pos = len(ids)
  for _ in range(args.warm):
    out = model(out, (v_start.bind(pos),), temperature, embd=None).realize(); pos += 1

  import copy
  base = copy.deepcopy(RC.stats)
  phases = {k: [] for k in ("item_prev", "embd", "call", "realize", "item_new", "step")}
  for _ in range(args.gen):
    t0 = time.perf_counter()
    prev = int(out.item())
    t1 = time.perf_counter()
    embd = embd_of([prev]) if embd_rows is not None else None
    t2 = time.perf_counter()
    nxt = model(out, (v_start.bind(pos),), temperature, embd=embd)
    t3 = time.perf_counter()
    nxt = nxt.realize()
    t4 = time.perf_counter()
    tok = int(nxt.item())
    t5 = time.perf_counter()
    out = nxt; pos += 1
    phases["item_prev"].append((t1 - t0) * 1e3)
    phases["embd"].append((t2 - t1) * 1e3)
    phases["call"].append((t3 - t2) * 1e3)
    phases["realize"].append((t4 - t3) * 1e3)
    phases["item_new"].append((t5 - t4) * 1e3)
    phases["step"].append((t5 - t0) * 1e3)

  med = {k: statistics.median(v) for k, v in phases.items()}
  print(f"ckpt {pathlib.Path(args.ckpt).name}  prompt {args.prompt}  gen {args.gen}  npu {args.npu}")
  print(f"{'phase':<12}{'median ms':>11}{'p10':>9}{'p90':>9}")
  for k in ("item_prev", "embd", "call", "realize", "item_new", "step"):
    v = sorted(phases[k])
    print(f"{k:<12}{med[k]:>11.3f}{v[len(v)//10]:>9.3f}{v[9*len(v)//10]:>9.3f}")
  print(f"sum of phases (excluding step) = {sum(med[k] for k in ('item_prev','embd','call','realize','item_new')):.3f} ms")
  print(f"{'replay stat':<16}{'per token':>12}")
  for k in ("segs", "exec_ms", "c_ms", "py_ms", "arr_ms", "calls_c", "calls_py", "fell_back"):
    if k in RC.stats:
      try:
        v = (RC.stats[k] - base.get(k, 0)) / args.gen
      except TypeError:
        v = RC.stats[k]
      print(f"{k:<16}{v:>12.1f}")
  if args.json_out:
    import json
    pathlib.Path(args.json_out).write_text(json.dumps({k: v for k, v in phases.items()}, indent=1) + "\n")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
