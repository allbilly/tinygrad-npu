#!/usr/bin/env python3
"""Per-call-site attribution of ONE decode step, from counters inside the replay C.

`probe_prefill_sites.py` does this for a 128-token prefill. Decode is a different kernel set and the
budget is different: TinyLlama's step is 39.2 ms of which the NPU reports 34.4, leaving ~4.8 ms of host
work that no measurement has attributed. The replay site timer counts per call site, so this warms the
decode shapes first (a fresh `Compiled` is appended for them), re-reads the loaded segment libraries,
then times N steps.

  DEV=CPU python extra/rockchip/probe_decode_sites.py <gguf> [steps]
"""
from __future__ import annotations

import ctypes, pathlib, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401  # import pins affinity to the A76 cluster
import thread_split; thread_split.install()
from tinygrad.llm.kernels import replay_c as RC
RC.REPLAY_SOURCE_OUT = None
RC.SITE_TIMING = True
RC.install()

from tinygrad import Device, Tensor
from tinygrad.llm.gguf import gguf_parse
from tinygrad.llm.model import Transformer
from tinygrad.uop.ops import UOp
from kernels.npu import npu_linear as NL

TEXT = ("The history of the printing press begins with movable type in East Asia. "
        "By the fifteenth century, metal type and oil-based ink made books cheap enough. ")


def main() -> int:
  ckpt = sys.argv[1]
  steps = int(sys.argv[2]) if len(sys.argv) > 2 else 32
  kv, _ = gguf_parse(ckpt)
  vocab = len(kv["tokenizer.ggml.tokens"])
  ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
  model, _ = Transformer.from_gguf(ckpt, max_context=512)
  NL.fuse_linears(model); NL.replace_linears(model); NL.prepare_linears(model)
  tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
  prompt = Tensor(ids, dtype="int32").reshape(1, -1)
  hw = Device["ROCKCHIP:0"].hw
  for _ in range(2): model(prompt, (var.bind(0),), tp).realize()

  # Warm the decode shape: the first token builds its own Compiled segment, so the libraries and the
  # site table must be read *after* this, not before.
  cur = 100
  for s in range(4):
    out = model(Tensor([[cur]], dtype="int32"), (var.bind(128 + s),), tp).realize()
    cur = int(out.numpy().reshape(-1)[0])

  nslots = len(RC.SITE_SLOTS)
  names = [None] * nslots
  for name, slot in RC.SITE_SLOTS.items(): names[slot] = name
  libs = [ctypes.CDLL(c.lib_path) for c in RC.COMPILED]

  def read():
    ns = (ctypes.c_uint64 * nslots)(); n = (ctypes.c_uint64 * nslots)()
    for lib in libs: lib.replay_times(ns, n, nslots)
    return [ns[i] for i in range(nslots)], [n[i] for i in range(nslots)]

  b_ns, b_n = read()
  b = {k: hw.fused_stats[i] for k, i in (("sub", 0), ("calls", 1), ("quant", 4), ("sync", 5), ("deq", 6), ("busy", 7))}
  t0 = time.perf_counter()
  for s in range(steps):
    out = model(Tensor([[cur]], dtype="int32"), (var.bind(128 + 4 + s),), tp).realize()
    cur = int(out.numpy().reshape(-1)[0])
  wall = (time.perf_counter() - t0) * 1e3 / steps
  a_ns, a_n = read()
  a = {k: hw.fused_stats[i] for k, i in (("sub", 0), ("calls", 1), ("quant", 4), ("sync", 5), ("deq", 6), ("busy", 7))}

  rows = []
  for i in range(nslots):
    dn = a_n[i] - b_n[i]
    if names[i] is None or dn == 0: continue
    rows.append(((a_ns[i] - b_ns[i]) / 1e6 / steps, dn / steps, names[i]))
  rows.sort(reverse=True)
  total = sum(r[0] for r in rows)
  print(f"one decode step: wall {wall:.2f} ms ({1000/wall:.2f} tok/s)")
  print(f"  device submit {(a['sub']-b['sub'])/1e6/steps:.2f} ms  busy {(a['busy']-b['busy'])/1e6/steps:.2f} ms  "
        f"fused calls {(a['calls']-b['calls'])/steps:.1f}/step")
  print(f"  fused-call host: quant {(a['quant']-b['quant'])/1e6/steps:.2f}  deq {(a['deq']-b['deq'])/1e6/steps:.2f}  "
        f"syncs {(a['sync']-b['sync'])/1e6/steps:.2f}")
  print(f"\n{'kernel':44s} {'ms/step':>9} {'calls':>7}")
  for ms, calls, name in rows: print(f"{name:44s} {ms:9.3f} {calls:7.2f}")
  print(f"{'TOTAL sites':44s} {total:9.3f}   outside {wall-total:6.3f}")
  # emission order: a name that appears several times per layer is only attributable by its position
  # The plan interleaves prefill and decode shapes; the decode segment starts at the first
  # 1-row linear, and its per-layer pattern is what the name-aggregated table cannot show.
  all_names = RC.CALL_ORDER
  first = next((i for i, n in enumerate(all_names) if n.startswith("rockchip_linear_1_") or "attn_1_" in n), 0)
  order = all_names[first:first+40]
  print(f"\ncall order from the decode segment (index {first} of {len(all_names)}):")
  for i in range(0, len(order), 8): print("  " + " ".join(f"{i+j}:{n}" for j, n in enumerate(order[i:i+8])))
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
