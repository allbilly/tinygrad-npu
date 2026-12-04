#!/usr/bin/env python3
"""Dump the emitted C source of every kernel a model compiles, one file per kernel name.

`THREAD_SPLIT` is keyed by kernel name, and every new model emits its own names, so adding a model
means seeing its sources first: which loop to split, and whether the stores are disjoint. This runs
one prefill (and a few decode steps) with `ClangCompiler.compile_cached` wrapped, writing each
source and a small index of kernel -> instructions.

  python extra/rockchip/dump_sources.py <gguf> <out-dir> [phase]
"""
from __future__ import annotations

import os, pathlib, re, sys

# The kernel disk cache would mean no compile call for an already-built geometry, so the hook sees
# nothing (measured: 0 sources). Disable it before tinygrad is imported.
os.environ.setdefault("CACHELEVEL", "0")
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import decode_measure  # noqa: F401
import thread_split
thread_split.install()

import tinygrad.runtime.support.compiler_cpu as CC

_DUMPS: dict[str, str] = {}


def _hook():
    orig = CC.ClangCompiler.compile_cached
    if getattr(orig, "_dumps_sources", False):
        return

    def patched(self, src: str):
        m = re.search(r"\bvoid\s+(rockchip_[A-Za-z0-9_]+|E_[A-Za-z0-9_]+|[a-z]_[A-Za-z0-9_]+)\s*\(", src)
        name = m.group(1) if m else f"anon_{len(_DUMPS)}"
        _DUMPS.setdefault(name, src)
        return orig(self, src)

    patched._dumps_sources = True
    CC.ClangCompiler.compile_cached = patched


def main() -> int:
    ckpt, out = sys.argv[1], pathlib.Path(sys.argv[2])
    phase = sys.argv[3] if len(sys.argv) > 3 else "prefill"
    out.mkdir(parents=True, exist_ok=True)
    _hook()
    from tinygrad import Tensor
    from tinygrad.llm.gguf import gguf_parse
    from tinygrad.llm.model import Transformer
    from tinygrad.llm.tokenizer import SimpleTokenizer
    from tinygrad.uop.ops import UOp
    from kernels.npu import npu_linear as NL

    kv, _ = gguf_parse(ckpt)
    try:
        ids = SimpleTokenizer.from_gguf_kv(kv).encode(
            "The history of the printing press begins with movable type in East Asia. " * 8)[:128]
    except Exception:
        vocab = len(kv["tokenizer.ggml.tokens"]) if "tokenizer.ggml.tokens" in kv else kv[f"{kv['general.architecture']}.vocab_size"]
        ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(127)]
    m, _ = Transformer.from_gguf(ckpt, max_context=512)
    NL.fuse_linears(m); NL.replace_linears(m); NL.prepare_linears(m)
    tp, var = Tensor([0.0]), UOp.variable("start_pos", 0, 511)
    out_t = m(Tensor(ids, dtype="int32").reshape(1, -1), (var.bind(0),), tp).realize()
    if phase == "both":
        pos = len(ids)
        for _ in range(2):
            out_t = m(out_t, (var.bind(pos),), tp).realize(); pos += 1
    for name, src in sorted(_DUMPS.items()):
        (out / f"{name}.c").write_text(src)
    (out / "INDEX.md").write_text("\n".join(sorted(_DUMPS)) + "\n")
    print(f"dumped {len(_DUMPS)} sources to {out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
