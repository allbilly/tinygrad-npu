#!/usr/bin/env python3
"""Classify the reference's prebuilt ELFs by arithmetic, and compare with our captured kernels.

`prebuilt-elf.txt` recorded only sizes, so nothing could be disassembled. `dump_model.py` now writes
the objects as `c-model/elf/<function_name>__<sha12>.o`; this reads them.

Matching is by arithmetic, not by name. Each blob is scanned for the exact little-endian encodings of
the constants this project's kernels use -- the exp2 multiplier (log2 e), the 1/128 quantise, ln2, and
the exp polynomial's leading coefficient -- in fp32 and fp16, and for the instructions that say how
wide the maths is (`fcvt`, fp16/fp32 data loads, vector suffixes).

  .venv/bin/python docs/rknpu/results/split-bench/elf_diff.py [--all]
"""
from __future__ import annotations
import pathlib, re, struct, subprocess, sys

CONSTS = {
  "exp2": 1.4426950216293335,   # -log2(e), the exp2 multiplier
  "ln2": 0.6931471824645996,
  "poly": 0.00015354156494140625,
  "q128": 0.0078125,            # 1/128, the int8 quantise scale
}


def _repo_root() -> pathlib.Path:
  for d in pathlib.Path(__file__).resolve().parents:
    if (d / "extra/rockchip").is_dir(): return d
  raise SystemExit("cannot locate the repo root (no extra/rockchip above this file)")


ROOT = _repo_root()
ELF_DIR = ROOT / "docs/rknpu/results/ref-sources-generated/c-model/elf"
OURS = ROOT / "docs/rknpu/results/row-sources/2-elementwise"


def patterns() -> dict[str, tuple[bytes, bytes]]:
  out = {}
  for k, v in CONSTS.items():
    out[k] = (struct.pack("<f", v), struct.pack("<e", v))
  return out


def classify(path: pathlib.Path, pats: dict) -> dict:
  raw = path.read_bytes()
  r = subprocess.run(["objdump", "-d", "--no-show-raw-insn", str(path)], capture_output=True, text=True)
  text = r.stdout
  c = {f"{k}32": raw.count(pats[k][0]) for k in pats}
  c.update({f"{k}16": raw.count(pats[k][1]) for k in pats})
  c["sreg"] = len(re.findall(r"\bs[0-9]+\b", text))
  c["hreg"] = len(re.findall(r"\bh[0-9]+\b", text))
  c["v4s"] = len(re.findall(r"\.4s\b", text))
  c["v8h"] = len(re.findall(r"\.8h\b", text))
  c["fcvt"] = len(re.findall(r"\bfcvt", text))
  c["fmla"] = len(re.findall(r"\bfmla|\bfmul|\bfadd", text))
  return c


def main() -> int:
  show_all = "--all" in sys.argv
  blobs = sorted(ELF_DIR.glob("*.o"))
  if not blobs:
    print(f"no blobs under {ELF_DIR}: run dump_model.py first")
    return 1
  pats = patterns()
  rows = []
  for b in blobs:
    rows.append((b.stem, classify(b, pats), b.stat().st_size))
  rows.sort(key=lambda r: (-(r[1]["exp232"] + r[1]["exp216"] + r[1]["q12832"] + r[1]["q12816"]), -r[2]))
  hdr = f"{'blob':40s}{'B':>7}{'exp2f':>6}{'exp2h':>6}{'q128f':>6}{'q128h':>6}{'poly':>5}{'fcvt':>5}{'fmul':>5}{'s':>6}{'h':>5}"
  print(hdr)
  shown = 0
  for name, c, size in rows:
    hit = c["exp232"] + c["exp216"] + c["q12832"] + c["q12816"]
    if not show_all and not hit: continue
    shown += 1
    print(f"{name[:40]:40s}{size:>7}{c['exp232']:>6}{c['exp216']:>6}{c['q12832']:>6}{c['q12816']:>6}"
          f"{c['poly32']:>5}{c['fcvt']:>5}{c['fmla']:>5}{c['sreg']:>6}{c['hreg']:>5}")
  print(f"\n{shown}/{len(rows)} blobs carry an exp/quantise constant (use --all to list every blob)")

  print("\n-- ours, from the captured C sources --")
  for name in ("E_2_16_32_4", "E_1024_4", "E_3072_3", "E_8_32_4_4", "E_80_32_64_4"):
    paths = sorted(OURS.glob(f"{name}__*.c"))
    if not paths:
      print(f"{name:14s} no capture"); continue
    src = paths[0].read_text()
    print(f"{name:14s} float {len(re.findall(r'\\bfloat\\b', src)):5d}  __fp16 {src.count('__fp16'):5d}"
          f"  exp2 {src.count('1.442695'):3d}  1/128 {src.count('0.0078125'):3d}"
          f"  poly {src.count('0.0001535'):3d}")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
