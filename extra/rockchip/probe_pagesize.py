#!/usr/bin/env python3
"""Report the page size backing the model's NPU weight mappings.

The weight stream is 10.49 MB per 4096 call; if our mappings are 4 KB pages and the reference's are
2 MB pages, the DMA burst efficiency differs. `/proc/self/smaps` reports KernelPageSize/MMUPageSize
per mapping without root.
"""
import pathlib
import re
import sys
from collections import Counter

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2]))

from kernels.npu import npu_linear as NL  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"


def smaps() -> list[dict]:
    out, cur = [], None
    for line in open("/proc/self/smaps"):
        if "-" in line and line.split()[0].count("-") == 1:
            lo, hi = (int(x, 16) for x in line.split()[0].split("-"))
            cur = {"lo": lo, "hi": hi, "kps": 0, "mps": 0}
            out.append(cur)
        elif cur is not None:
            m = re.match(r"KernelPageSize:\s+(\d+) kB", line)
            if m:
                cur["kps"] = int(m.group(1))
            m = re.match(r"MMUPageSize:\s+(\d+) kB", line)
            if m:
                cur["mps"] = int(m.group(1))
    return out


def main() -> int:
    model, _ = Transformer.from_gguf(CKPT, max_context=139)
    NL.fuse_linears(model)
    NL.replace_linears(model)
    NL.prepare_linears(model)
    rows = []
    NL._walk(model, lambda l: (rows.append(l) if isinstance(l, NL.NPULinear) else None, l)[1])
    weights = []
    for l in rows:
        for _, _, codes, _ in l.packed:
            buf = codes.uop.buffer._buf
            if getattr(buf, "addr", None):
                weights.append((buf.addr, buf.size))
    maps = smaps()
    big = Counter((m["kps"], m["mps"]) for m in maps if m["hi"] - m["lo"] >= 1 << 20)
    print("mappings >=1MB by (KernelPageSize,MMUPageSize) kB:", dict(big))
    kinds = Counter()
    for addr, size in weights:
        for m in maps:
            if m["lo"] <= addr < m["hi"]:
                kinds[(m["kps"], m["mps"])] += 1
                break
    print(f"weight buffers {len(weights)}, page-size kinds:", dict(kinds))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
