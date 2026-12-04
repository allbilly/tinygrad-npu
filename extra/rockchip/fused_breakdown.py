#!/usr/bin/env python3
"""Where a decode step's time actually goes, from the fused C body's own counters.

Every `rockchip_linear` call accumulates its phases into `Device['ROCKCHIP'].hw.fused_stats`
(slot map in `ops_rockchip.py:490-508`). Reading the deltas around ONE decode step gives the
in-model split with no extra instrumentation and no multiplication of per-call costs:

    submit_ns      host time blocked in the ioctl (the device, plus ioctl overhead)
    hw_ns          the NPU's own elapsed time (`submit.user`)
    quantise_ns    CPU, inside the call
    sync_ns        CPU, the two cache-maintenance ioctls, inside the call
    dequantise_ns  CPU, inside the call
    rest           wall - submit - quantise - sync - dequantise: Python, the elementwise
                   kernels, the embedding and the head, i.e. everything outside the calls

Usage:
  DEV=CPU .venv/bin/python extra/rockchip/fused_breakdown.py [--ckpt PATH] [--prompt 128] [--steps 3]
"""
from __future__ import annotations

import argparse
import pathlib
import statistics as st
import sys
import time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

# Same install order as `bench_replay_c.py`, which produced the row: the transforms first so the
# plans are built from transformed sources, then the compiled-C replay. Without these two installs
# the model runs the *eager* executor and the step reads 256 ms instead of ~101 ms (measured: 165.69
# ms of "rest" was the executor re-resolving 982 calls, not host work).
import thread_split  # noqa: E402
thread_split.install()
from tinygrad.llm.kernels import replay_c as RC  # noqa: E402
RC.install()
assert "rkpool" in __import__("tinygrad.runtime.support.c", fromlist=["DLL"]).DLL._loaded_, (
  "librkpool.so is not loaded: the four-way kernels would run serially")

from tinygrad import Tensor, Device  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from tinygrad.llm.tokenizer import SimpleTokenizer  # noqa: E402
from tinygrad.uop.ops import UOp  # noqa: E402
import decode_measure  # noqa: E402  (import pins to the A76 cluster)
from kernels.npu import npu_linear as NL  # noqa: E402

DEFAULT = ("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/"
           "Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf")
PROMPT = ("The history of the printing press begins with movable type in East Asia. "
          "By the fifteenth century, metal type and oil-based ink made books cheap enough "
          "for ordinary readers, and the resulting spread of literacy reshaped religion, "
          "science, and politics across Europe. ")

SLOTS = (("submit_ns", 0), ("quantise_ns", 4), ("sync_ns", 5), ("dequantise_ns", 6), ("hw_ns", 7))


def clk(path: str) -> int:
  try:
    return int(pathlib.Path(path).read_text())
  except OSError:
    return -1


def snap() -> tuple[int, ...]:
  return tuple(Device["ROCKCHIP"].hw.fused_stats)


def _report(rows: list[dict], args, what: str, unit: str) -> None:
  def med(k: str) -> float:
    return st.median(r[k] for r in rows)

  print(f"\nper {what}, median of {args.steps} (host phases are CPU time, inside the C call)"
        f"\n{'phase':16}{'ms':>9}{'share':>9}")
  wall = med("wall")
  for k in ("wall", "submit_ns", "hw_ns", "quantise_ns", "sync_ns", "dequantise_ns", "rest"):
    print(f"{k:16}{med(k):9.2f}{100*med(k)/wall:8.1f}%")
  print(f"\n{'submits/'+unit:16}{med('submits'):9.0f}{'':9}")
  print(f"{'tasks/'+unit:16}{med('tasks'):9.0f}{'':9}")
  fused_host = med("quantise_ns") + med("sync_ns") + med("dequantise_ns")
  print(f"\nhost inside fused calls {fused_host:6.2f} ms | outside them {med('rest'):6.2f} ms")
  print(f"device (submit.user)   {med('hw_ns'):6.2f} ms | ioctl overhead "
        f"{med('submit_ns') - med('hw_ns'):6.2f} ms")
  if unit == "step":
    print(f"rate {1e3/med('wall'):.3f} tok/s")
    ddr, npu = med("ddr"), med("npu")
    print(f"DDR clock during the step {ddr/1e9:.2f} GHz, NPU {npu/1e9:.2f} GHz")
    print(f"device bytes/s {2.229e9/(med('hw_ns')*1e-3)/1e9:.2f} GB/s = "
          f"{100*2.229e9/(med('hw_ns')*1e-3)/(ddr*16):.0f}% of DDR at {ddr/1e9:.2f} GHz")
  else:
    ddr, npu = med("ddr"), med("npu")
    print(f"DDR clock during the {what} {ddr/1e9:.2f} GHz, NPU {npu/1e9:.2f} GHz")


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", default=DEFAULT)
  ap.add_argument("--prompt", type=int, default=128)
  ap.add_argument("--steps", type=int, default=3)
  ap.add_argument("--position", type=int, default=200)
  ap.add_argument("--logits", action="store_true", help="print the decode step's logits hash")
  ap.add_argument("--prefill", action="store_true",
                  help="measure the 128-token prefill instead of one decode step")
  args = ap.parse_args()

  kv, _ = gguf_parse(args.ckpt)
  try:
    ids = SimpleTokenizer.from_gguf_kv(kv).encode(PROMPT)[:args.prompt]
  except KeyError:      # Gemma4 has no `tokenizer.ggml.pre`; only the shapes matter here
    ids = [1] + [(i * 37 + 11) % 1000 + 1 for i in range(args.prompt - 1)]
  # The fixture is a short English sentence; some vocabularies give far fewer than 128 tokens.
  # Decode timing does not depend on the prompt's text, only on the prompt length being stable.
  while len(ids) < args.prompt: ids = ids + ids[:args.prompt - len(ids)]

  model, _ = Transformer.from_gguf(args.ckpt, max_context=512)
  NL.fuse_linears(model)
  NL.replace_linears(model); NL.prepare_linears(model)
  print(f"model {pathlib.Path(args.ckpt).stem}")
  print(f"packed weights {NL.packed_weight_bytes(model)/1e9:.3f} GB", flush=True)

  tp = Tensor([0.0])
  vs0 = UOp.variable("start_pos", 0, 511).bind(0)
  prompt = Tensor(ids, dtype="int32").reshape(1, args.prompt)
  for _ in range(2): model(prompt, (vs0,), tp).realize()

  if args.prefill:
    # One 128-token prefill, from the same counters: the phases scale with the output plane
    # (m*n int32), so this is where the dequantise is expensive and the decode reading is not.
    rows = []
    for _ in range(args.steps):
      a = snap()
      t0 = time.perf_counter()
      model(prompt, (vs0,), tp).realize()
      wall = (time.perf_counter() - t0) * 1e3
      b = snap()
      d = {name: (b[i] - a[i]) / 1e6 for name, i in SLOTS}
      d["submits"] = b[1] - a[1]
      d["tasks"] = b[2] - a[2]
      d["wall"] = wall
      d["ddr"] = clk("/sys/class/devfreq/dmc/cur_freq")
      d["npu"] = clk("/sys/class/devfreq/fdab0000.npu/cur_freq")
      d["rest"] = wall - (d["submit_ns"] + d["quantise_ns"] + d["sync_ns"] + d["dequantise_ns"])
      rows.append(d)
    _report(rows, args, "prefill", "prefill")
    return 0

  vs = UOp.variable("start_pos", 0, 511).bind(args.position)
  tok = Tensor([200], dtype="int32").reshape(1, 1)
  for _ in range(2): model(tok, (vs,), tp).realize()      # capture + settle

  rows = []
  for _ in range(args.steps):
    a = snap()
    t0 = time.perf_counter()
    out = model(tok, (vs,), tp).realize()
    wall = (time.perf_counter() - t0) * 1e3
    b = snap()
    d = {name: (b[i] - a[i]) / 1e6 for name, i in SLOTS}
    d["submits"] = b[1] - a[1]
    d["tasks"] = b[2] - a[2]
    d["wall"] = wall
    d["ddr"] = clk("/sys/class/devfreq/dmc/cur_freq")
    d["npu"] = clk("/sys/class/devfreq/fdab0000.npu/cur_freq")
    d["rest"] = wall - (d["submit_ns"] + d["quantise_ns"] + d["sync_ns"] + d["dequantise_ns"])
    rows.append(d)

  def med(k: str) -> float:
    return st.median(r[k] for r in rows)

  _report(rows, args, "decode", "step")
  if args.logits:
    import hashlib
    print(f"logits_sha256_16 {hashlib.sha256(out.numpy().tobytes()).hexdigest()[:16]}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
