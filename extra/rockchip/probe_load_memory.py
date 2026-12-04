#!/usr/bin/env python3
"""Staged load memory probe: where the gemma4 prefill harness actually spends its 15 GB.

Why this exists: the first `ab_fused_host.py --which none` control of this session was killed during
load with `MemAvailable` at 177 MiB. The previous harness fix (plan-to-parity, "the ABBA instrument")
removed a `gguf_parse` that retained the whole checkpoint dictionary; this is a different allocation
and needs its own number. The probe prints resident memory after every load stage, so a fix can be
judged by the stage it moves rather than by "the run stopped dying".

The two candidate allocations, both sized from the 2B checkpoint's own entries:

  * the checkpoint's Q8 side table (`per_layer_token_embd.weight`, 262144 x 8960 Q8) = 2.32 GiB,
    read by `PackedQ8Embedding`;
  * its 16-chunk fp16 mirror = 4.38 GiB, read only by the fallback path in `_side_inputs`.

Usage: DEV=CPU .venv/bin/python extra/rockchip/probe_load_memory.py [--ckpt PATH]
"""
from __future__ import annotations

import argparse, pathlib, sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))

import thread_split  # noqa: E402

thread_split.install()


def status() -> str:
  lines = pathlib.Path("/proc/self/status").read_text().splitlines()
  get = lambda key: int(next(l for l in lines if l.startswith(key)).split()[1])  # noqa: E731
  return f"rss {get('VmRSS') // 1024:6d} MiB  hwm {get('VmHWM') // 1024:6d} MiB"


def mem_available() -> int:
  for line in pathlib.Path("/proc/meminfo").read_text().splitlines():
    if line.startswith("MemAvailable:"):
      return int(line.split()[1]) // 1024
  return -1


def main() -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--ckpt", default="/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/"
                                    "google_gemma-4-E2B-it-Q8_0.gguf")
  args = ap.parse_args()

  import tinygrad.llm.gemma4 as G4
  import tinygrad.llm.model as LM
  from tinygrad.llm.model import Transformer

  def stage(name: str) -> None:
    print(f"{name:24s} {status()}  avail {mem_available():5d} MiB  mirror_chunks {G4.SEGMENT_CHUNKS}",
          flush=True)

  stage("before")
  model, _ = Transformer.from_gguf(args.ckpt, max_context=512)
  stage("after from_gguf")

  from kernels.npu import npu_linear as NL
  NL.fuse_linears(model)
  stage("after fuse_linears")
  n = NL.replace_linears(model)
  stage(f"after replace_linears({n})")
  NL.prepare_linears(model)
  stage("after prepare_linears")
  print(f"npu packed bytes {NL.packed_weight_bytes(model) / 2**30:.2f} GiB  "
        f"packed side {type(model.side_embedding_packed).__name__}  "
        f"mirror chunks {G4.SEGMENT_CHUNKS}", flush=True)
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
