#!/usr/bin/env python3
"""Per-block wall of ONE DSOCR prefill, segmented at its one attention call per block.

Same rule as the gemma4 tables: an interval starts at one `rockchip_attn` call's start and ends at
the next one's, so interval k holds block k-1's second half plus block k's head. DSOCR has 12 blocks
and therefore 12 markers, giving 13 intervals; interval 0 is the embedding and block 0's QKV, the
last interval is block 11's second half plus the head.

Two prompt modes. The default is a synthetic id pattern, which is what the earlier tables used. With
`--ref-prompt` the ids are the reference's: the same 128 ids that `bench_llm` builds from the shared
prompt text and that `run_ref.py` sends, so a table against the reference is on the same input. The
ids are printed with their sha256 in both modes, because a table whose input cannot be named is not
comparable (mistake.md M573).

  DEV=CPU python extra/rockchip/dsocr_prefill_layers.py [trials] [--ref-prompt] [--json out.json]
"""
from __future__ import annotations

import ctypes, hashlib, json, pathlib, statistics as st, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_measure  # noqa: E402,F401  # pins the A76 cluster before thread_split.install()
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.REPLAY_SOURCE_OUT = None
RC.SITE_STAMPS = True
RC.install()

from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
from kernels.npu import q8_experts  # noqa: E402

CKPT = ("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/"
        "DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf")
TEMP = pathlib.Path("/sys/class/thermal/thermal_zone0/temp")


def temperature() -> float:
  return float(TEMP.read_text()) / 1000


def ref_ids() -> list[int]:
  """The reference's 128 ids, built exactly as `bench_llm` builds them: tokenizer over the shared
  prompt text, no BOS. `run_ref.py` uses the same text through the same tokenizer, so this is the
  input both sides actually run."""
  from tinygrad.llm.gguf import gguf_parse
  from tinygrad.llm.tokenizer import SimpleTokenizer
  from bench_llm import PROMPT
  kv, _ = gguf_parse(CKPT)
  return SimpleTokenizer.from_gguf_kv(kv).encode(PROMPT)[:128]


def synthetic_ids() -> list[int]:
  return [1] + [((i * 37 + 11) % 1000) + 2 for i in range(127)]


def main() -> int:
  args = [a for a in sys.argv[1:] if not a.startswith("--")]
  ref = "--ref-prompt" in sys.argv
  json_out = None
  if "--json" in sys.argv:
    json_out = pathlib.Path(sys.argv[sys.argv.index("--json") + 1])
    args = [a for a in args if a != str(json_out)]
  trials = int(args[0]) if args else 5

  model, _ = Transformer.from_gguf(CKPT, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  print(f"q8 experts on {q8_experts.install_q8_experts(model)} blocks", flush=True)

  ids_list = ref_ids() if ref else synthetic_ids()
  # The input must be a realized contiguous buffer, as `bench_llm` builds it. A lazy view is staged on
  # every forward and the JIT realizes that stage through `Tensor.export`, which substitutes into every
  # in-scope Tensor: measured 12.1 ms per prefill here, and it lands entirely in interval 0 (M619 fixed
  # this in the harness; this probe and its siblings still had the lazy input).
  ids = Tensor(ids_list, dtype="int32").reshape(1, 128).contiguous().realize()
  digest = hashlib.sha256(",".join(str(i) for i in ids_list).encode()).hexdigest()[:16]
  print(f"prompt {'reference' if ref else 'synthetic'} ids sha256_16 {digest} "
        f"first8 {ids_list[:8]}", flush=True)

  tp, vs = Tensor([0.0]), UOp.variable("start_pos", 0, 511).bind(0)
  model(ids, (vs,), tp).realize()   # capture: segments are emitted on the replay
  model(ids, (vs,), tp).realize()   # warm replay, and populate the name table
  libs = [ctypes.CDLL(c.lib_path) for c in RC.COMPILED]

  def drain():
    ns = (ctypes.c_uint64 * 4096)(); ids_ = (ctypes.c_int * 4096)(); n = ctypes.c_int(0)
    for lib in libs:
      if hasattr(lib, "replay_stamps"): lib.replay_stamps(ns, ids_, ctypes.byref(n))

  def read() -> list[int]:
    out: list[int] = []
    ns = (ctypes.c_uint64 * 4096)(); ids_ = (ctypes.c_int * 4096)(); n = ctypes.c_int(0)
    for lib in libs:
      if not hasattr(lib, "replay_stamps"): continue
      lib.replay_stamps(ns, ids_, ctypes.byref(n))
      out.extend(int(ns[i]) for i in range(n.value))
    return out

  rows, walls, temps = [], [], []
  for _ in range(trials):
    drain()
    temps.append(temperature())
    t0 = time.monotonic_ns()
    model(ids, (vs,), tp).realize()
    t1 = time.monotonic_ns()
    stamps = read()
    if len(stamps) < 10: continue
    edges = [t0] + stamps + [t1]
    rows.append([(b - a) / 1e6 for a, b in zip(edges, edges[1:])])
    walls.append((t1 - t0) / 1e6)
  if not rows: raise SystemExit("no stamps collected")
  width = {len(r) for r in rows}
  if width != {13}: raise SystemExit(f"inconsistent interval counts {width}")
  ours = [st.median(r[i] for r in rows) for i in range(13)]
  spread = [max(r[i] for r in rows) - min(r[i] for r in rows) for i in range(13)]
  print(f"one 128-token prefill, median of {len(rows)}: wall {st.median(walls):.1f} ms, "
        f"{temps[0]:.1f} -> {temps[-1]:.1f} C")
  print("| Interval | Covers | ours (ms) | spread (ms) |")
  print("| -------: | ------ | --------: | ----------: |")
  for i, o in enumerate(ours):
    covers = ("prologue (embedding + blk 0 head)" if i == 0 else "blk 11 rest + head" if i == 12
              else f"blk {i - 1} rest + blk {i} head")
    print(f"| {i:8d} | {covers:32s} | {o:9.2f} | {spread[i]:11.2f} |")
  print(f"| total | | {sum(ours):9.2f} | {sum(spread):11.2f} |")
  if json_out is not None:
    json_out.parent.mkdir(parents=True, exist_ok=True)
    json_out.write_text(json.dumps({
      "prompt": "reference" if ref else "synthetic", "ids_sha256_16": digest,
      "first_ids": ids_list[:8], "trials": len(rows), "wall_ms": walls,
      "wall_median_ms": st.median(walls), "intervals_ms": ours, "spread_ms": spread,
      "temperature_c": temps, "affinity": sorted(__import__("os").sched_getaffinity(0)),
    }, indent=1) + "\n")
    print(f"wrote {json_out}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
