#!/usr/bin/env python3
"""Per-kernel attribution at the decode steady state, for any qwen35 checkpoint.

Same instrument as `docs/rknpu/results/split-bench/steady_census.py` (replay `CALL_TRACE`, one call
per segment, class rollup, reconciliation against the step wall), but the checkpoint, prompt length
and context are arguments instead of the pinned 4B oracle fixture, so the same table can be produced
for Qwen3.5-2B.

  python extra/rockchip/census_model.py --ckpt <gguf> --prompt 128 --context 512 --warm 14
"""
from __future__ import annotations

import argparse, collections, pathlib, re, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import numpy as np

import decode_measure as dm  # pins affinity at import
import thread_split
thread_split.install()

from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None

from tinygrad import Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.llm.tokenizer import SimpleTokenizer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough "
        "for ordinary readers, and the resulting spread of literacy reshaped religion, "
        "science, and politics across Europe. Printers set each page by hand, one letter "
        "at a time, and a single mistake could ruin an entire sheet. ") * 8


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--ckpt", required=True)
    ap.add_argument("--prompt", type=int, default=128)
    ap.add_argument("--context", type=int, default=512)
    ap.add_argument("--warm", type=int, default=14)
    ap.add_argument("--segs", type=int, default=1)
    ap.add_argument("--json-out", default=None)
    ap.add_argument("--phase", choices=("decode", "prefill"), default="decode")
    args = ap.parse_args()

    RC.MAX_CALLS_PER_SEG = args.segs
    RC.install()

    kv, _ = gguf_parse(args.ckpt)
    try:
      ids = SimpleTokenizer.from_gguf_kv(kv).encode(TEXT)[:args.prompt]
    except Exception as e:                     # TinyLlama/Gemma GGUFs may lack tokenizer.ggml.pre
      print(f"[tokenizer] {type(e).__name__}: {e}; using synthetic ids", flush=True)
      vocab = int(kv.get(f"{kv['general.architecture']}.vocab_size") or 32000)
      ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(args.prompt - 1)]
    print(f"prompt {len(ids)} tokens, context {args.context}, warm {args.warm}", flush=True)

    model, _ = Transformer.from_gguf(args.ckpt, max_context=args.context)
    NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, args.context - 1)
    pt = Tensor(ids, dtype="int32").reshape(1, -1)
    out = model(pt, (var.bind(0),), tp).realize()
    if args.phase == "prefill":
      # Warm the prefill path itself: the first one builds its plans inside the capture.
      for _ in range(2): model(pt, (var.bind(0),), tp).realize()
    pos = len(ids)
    for _ in range(args.warm):
        out = model(out, (var.bind(pos),), tp).realize(); pos += 1

    trace: list = []
    npu_dev = NL._device("ROCKCHIP")

    def counters():
        return npu_dev.submit_seconds * 1e3, npu_dev.submit_count, npu_dev.task_count

    RC.CALL_TRACE = (trace, counters)
    t0 = time.perf_counter()
    (model(pt, (var.bind(0),), tp) if args.phase == "prefill" else model(out, (var.bind(pos),), tp)).realize()
    wall = (time.perf_counter() - t0) * 1e3
    RC.CALL_TRACE = None

    # Kernel names carry ANSI escapes from the renderer; a raw key fragments one kernel into
    # several rows (M122). Strip before aggregating.
    ANSI = re.compile(r"\x1b\[[0-9;]*m")
    agg = collections.defaultdict(lambda: [0, 0.0, 0.0, 0])
    for c in trace:
        a = agg[ANSI.sub("", c.name)]; a[0] += 1; a[1] += c.ms; a[2] += c.submit_ms; a[3] += c.submits
    tot = sum(v[1] for v in agg.values())
    subtot = sum(v[2] for v in agg.values())
    print(f"wall {wall:.2f} ms, attributed {tot:.2f} ms ({100*tot/wall:.0f}%), calls {len(trace)}")
    probe, arr = RC.stats.get("probe_ms", 0.0), RC.stats.get("arr_ms", 0.0)
    py = RC.stats.get("py_ms", 0.0)
    print(f"  reconcile: calls {tot:.2f} + probe {probe:.2f} + arr {arr:.2f} + py {py:.2f} = "
          f"{tot+probe+arr+py:.2f}; residual {wall-(tot+probe+arr+py):.2f}")

    if args.json_out:
        import json as _json
        pathlib.Path(args.json_out).write_text(_json.dumps(
            {k: {"calls": v[0], "ms": v[1], "submit_ms": v[2], "submits": v[3]} for k, v in agg.items()},
            indent=1) + "\n")
        print(f"wrote {args.json_out}", flush=True)

    CLS = (("linear-wall", "rockchip_linear"), ("attn", "rockchip_attn"), ("scan", "rockchip_scan"),
           ("argmax", "rockchip_argmax"), ("elementwise", "E_"), ("reduce", "r_"))
    roll = collections.defaultdict(lambda: [0, 0.0])
    for name, (n, ms, sms, subs) in agg.items():
        key = next((c for c, pre in CLS if name.startswith(pre)), "other")
        roll[key][0] += n; roll[key][1] += ms
    print(f"{'class':<14}{'calls':>6}{'ms':>9}{'% wall':>8}")
    for k, (n, ms) in sorted(roll.items(), key=lambda kv: -kv[1][1]):
        print(f"{k:<14}{n:>6}{ms:>9.2f}{100*ms/wall:>7.1f}%")
    print(f"submit-only total: {subtot:.3f} ms/token (wall {wall:.2f})")
    print(f"{'kernel':<30}{'calls':>6}{'wall us':>9}{'submit us':>10}{'sub/call':>9}")
    for name, (n, ms, sms, subs) in sorted(agg.items(), key=lambda kv: -kv[1][2])[:24]:
        print(f"{name[:44]:<44}{n:>6}{1000*ms/n:>9.1f}{1000*sms/n:>10.1f}{subs/n:>9.2f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
