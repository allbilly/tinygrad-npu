#!/usr/bin/env python3
"""Dump the REFERENCE tree's emitted C for a real Qwen3.5-4B forward, so it can be diffed against
`docs/rknpu/results/row-sources/` (ours).

Runs against `~/tinygrad` (the reference tree), CPU device only -- `/dev/dri/card1` is never opened.
The model is loaded from the Q8_0 GGUF with `max_context=64`; a prefill of 8 tokens runs, then ONE
decode step (T=1) -- the decode geometry this project benchmarks. Every emitted source goes to
`c-model/`.

THREE things are needed to see the sources, and missing any one of them silently yields zero files:

1. **Import the reference tree, not ours.** `PYTHONPATH=~/tinygrad` is NOT enough: `''` (this repo)
   is sys.path[0], and the venv `.pth` appends a setuptools `__editable__` MetaPathFinder that maps
   the whole `tinygrad` package to ~/pr/tinygrad and runs before every sys.path entry. Both are
   removed below and the resolution is asserted.
2. **`PARALLEL=0`.** `compile_linear` -> `lower_and_compile` -> `_compile_kernel` runs in a worker
   *process pool* by default, so an in-process patch sees nothing. This is why
   `ClangCompiler.compile_cached` -- the entry our own capture uses -- never fires here.
3. **Hook `_compile_kernel`**, the real in-process entry. By the time a PROGRAM reaches the renderer
   its SOURCE is already attached; `compile_cached` is only reached via `to_program`'s `do_compile`.

Route B (`--exprs`, no model load) builds the individual expressions at decode geometry instead.

  DEV=CPU:CLANG PARALLEL=0 PYTHONPATH=/home/orangepi/tinygrad PYTHONDONTWRITEBYTECODE=1 \
    /home/orangepi/pr/tinygrad/.venv/bin/python docs/rknpu/results/ref-sources-generated/dump_model.py

  ... same ... --exprs
"""
import hashlib, json, os, pathlib, sys, time

HERE = pathlib.Path(__file__).resolve().parent
MODEL = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
REF = "/home/orangepi/tinygrad"
EXPRS = "--exprs" in sys.argv

OUT = HERE / ("c-model-exprs" if EXPRS else "c-model")
OUT.mkdir(parents=True, exist_ok=True)
# keep every cache out of the read-only reference tree
os.environ.setdefault("XDG_CACHE_HOME", os.path.expanduser("~/.cache"))
os.environ.setdefault("PYTHONDONTWRITEBYTECODE", "1")
os.environ["PARALLEL"] = "0"   # compile in-process, or the worker pool hides every source (point 2)

import tinygrad  # the first import runs the venv's `.pth`, which appends the editable finder for OUR tree
sys.meta_path[:] = [f for f in sys.meta_path if "_EditableFinder" not in type(f).__name__]
sys.path[:] = [REF] + [p for p in sys.path if p not in ("", REF)]
for _name in [n for n in sys.modules if n == "tinygrad" or n.startswith("tinygrad.")]:
  del sys.modules[_name]
import tinygrad
print("tinygrad:", tinygrad.__file__, file=sys.stderr)
assert tinygrad.__file__ == f"{REF}/tinygrad/__init__.py", tinygrad.__file__

from tinygrad import Tensor, Device
import tinygrad.engine.realize as RZ

rows, seen = [], set()
PHASE = ["setup"]

def _write(kind, text):
  name = "unknown"
  for line in text.splitlines():
    if line.startswith("void "):
      name = line.split("void ")[1].split("(")[0]
      break
  if kind == "prebuilt-elf":
    name = "PREBUILT_ELF"
  digest = hashlib.sha256(text.encode()).hexdigest()[:12]
  key = f"{name}__{digest}"
  if key in seen: return
  seen.add(key)
  (OUT / f"{key}.c").write_text(text)
  rows.append({"name": name, "sha12": digest, "lines": len(text.splitlines()),
               "bytes": len(text.encode()), "kind": kind, "file": f"{key}.c", "phase": PHASE[0]})

# point 3: the real in-process entry
_ok = RZ._compile_kernel
def hooked(x):
  i, prg = _ok(x)
  if PHASE[0] in ("load", "setup"): pass
  for u in prg.src:
    if u.op.name == "SOURCE": _write("render", u.arg)
    elif u.op.name == "BINARY" and isinstance(u.arg, (bytes, bytearray)) and u.arg[:2] == b"\x7f\x45":
      # The first version recorded only len + the first 8 bytes, so `prebuilt-elf.txt` cannot be
      # disassembled at all. Write the object next to its function name instead, so a blob can be
      # matched to the program that produced it and read with objdump.
      nm = getattr(getattr(prg.src[0], "arg", None), "function_name", None) or "prebuilt"
      dg = hashlib.sha256(bytes(u.arg)).hexdigest()[:12]
      (OUT / "elf").mkdir(exist_ok=True)
      path = OUT / "elf" / f"{nm}__{dg}.o"
      if not path.exists(): path.write_bytes(bytes(u.arg))
      with open(OUT / "elf_index.txt", "a") as f: f.write(f"{nm}\t{len(u.arg)}\t{path.name}\n")
  return i, prg
RZ._compile_kernel = hooked


def report():
  disk = {}
  for path in sorted(OUT.glob("*.c")):
    if not path.name.endswith(".c"): continue
    src = path.read_text()
    disk[path.name] = {"name": path.name.split("__")[0], "sha12": path.name.split("__")[1][:-2],
                       "lines": len(src.splitlines()), "bytes": len(src.encode()), "file": path.name,
                       "phase": "earlier"}
  for r in rows: disk[r["file"]] = r
  allrows = sorted(disk.values(), key=lambda r: (r.get("phase") != "earlier", r["name"]))
  print(f"\n{'kernel':<44}{'sha12':<14}{'lines':>6}{'bytes':>9}{'phase':>12}")
  for r in allrows:
    print(f"{r['name']:<44}{r['sha12']:<14}{r['lines']:>6}{r['bytes']:>9}{r.get('phase','earlier'):>12}")
  (OUT / "index.json").write_text(json.dumps(allrows, indent=1))
  print(f"\n{len(allrows)} sources in {OUT} ({len(rows)} new this run), "
        f"renderer {Device['CPU'].renderer.target}")


if EXPRS:
  # (A) the GDN elementwise chain at decode geometry: B=1, T=1, 32 v-heads x 128 head_v_dim
  PHASE[0] = "gdn-elem"
  d, hv = 128, 128
  x, g = Tensor.rand(1, 1, 32, hv).realize(), Tensor.rand(1, 1, 32, hv).realize()
  w = Tensor.rand(hv).realize()
  (x.rmsnorm(eps=1e-6 / d) / d ** 0.5).realize()                 # model.py:596, weightless
  ((x.rmsnorm(eps=1e-6 / d) / d ** 0.5) * w).realize()           # the *weight form the norms use
  (x.rmsnorm(eps=1e-6 / d) * g.sigmoid()).realize()              # model.py:633, sigmoid branch
  (g.silu()).realize()                                           # model.py:633, silu branch
  (x * x).mean(-1).realize()                                     # the reduce feeding rmsnorm
  (g.softplus()).realize()                                       # model.py:577
  (g.sigmoid()).realize()                                        # model.py:574 ssm_beta
  (g.exp()).realize()                                            # model.py:601 alpha exp
  # (B) the three decode Linear shapes, unfused CPU matmul (no NPU)
  PHASE[0] = "linear"
  (Tensor.rand(1, 4096).realize() @ Tensor.rand(4096, 2560).realize()).realize()   # ssm_out / attn_output
  (Tensor.rand(1, 2560).realize() @ Tensor.rand(2560, 9216).realize()).realize()   # ffn gate / up
  (Tensor.rand(1, 9216).realize() @ Tensor.rand(9216, 2560).realize()).realize()   # ffn down
  PHASE[0] = "other"
  Tensor.rand(1, 1, 512, 256).realize().argmax(-1).realize()
  report()
  sys.exit(0)


# ---------------- Route A: the real model ----------------
PHASE[0] = "load"
t0 = time.time()
from tinygrad.llm.model import Transformer
model, kv = Transformer.from_gguf(MODEL, max_context=64)
c = model.config
print(f"loaded in {time.time()-t0:.1f}s; arch={kv['general.architecture']} blocks={c.num_blocks} dim={c.dim} "
      f"n_heads={c.n_heads} n_kv={c.n_kv_heads} head_dim={c.head_dim} hidden={c.hidden_dim} ssm={c.ssm}", file=sys.stderr)

PHASE[0] = "prefill"
tok = Tensor([[1] * 8], dtype="int32")
t0 = time.time()
x = model.token_embd(tok).float() * c.embedding_scale
lg = model.logits_from_embeddings(x, 0).realize()
Device["CPU"].synchronize()
print(f"prefill 8 tokens: {time.time()-t0:.1f}s logits {lg.shape}", file=sys.stderr)

PHASE[0] = "decode"
nxt = lg.argmax(-1).reshape(1, 1).contiguous().realize()
t0 = time.time()
lg2 = model.logits_from_embeddings(model.token_embd(nxt).float() * c.embedding_scale, 8).realize()
Device["CPU"].synchronize()
print(f"decode 1 token: {time.time()-t0:.1f}s logits {lg2.shape}", file=sys.stderr)

report()
