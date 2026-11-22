#!/usr/bin/env python3
"""Diff the two exported decode kernel sets: reference vs ours, by name, by arithmetic.

Both sets were exported at the same geometry (decode), so this comparison does not have the M122
defect. For every kernel name present in both:

  split   `_part(...)` + pool dispatch in the source -> the kernel runs on 4 threads
  sites   `rk_pack_load4` occurrences -> the four-byte word-load rewrite is applied
  insns   instruction count of the exported object, compiled with the tree's own flags

  make -C docs/rknpu diff-exports
"""
from __future__ import annotations
import pathlib, re, subprocess

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
REF = ROOT / "docs/rknpu/results/ref-export/export/plan0"
OURS = ROOT / "docs/rknpu/results/our-export/export/plan0"
FLAGS = ["-c", "-O2", "-ffreestanding", "-fno-math-errno", "-nostdlib", "-fno-ident",
         "-Werror=incompatible-pointer-types", "--target=arm64-none-unknown-elf",
         "-mcpu=native", "-ffixed-x18"]


def kernels(d: pathlib.Path) -> dict[str, pathlib.Path]:
  out = {}
  for c in sorted(d.glob("*.c")):
    out.setdefault(c.name.split("__")[0], c)
  return out


def insns(c: pathlib.Path) -> tuple[int, int]:
  o = pathlib.Path("/tmp/opencode/dx.o")
  r = subprocess.run(["clang", *FLAGS, "-x", "c", str(c), "-o", str(o)], capture_output=True, text=True)
  if r.returncode: return (-1, c.stat().st_size)
  d = subprocess.run(["objdump", "-b", "elf64-littleaarch64", "-m", "aarch64", "-d", str(o)],
                     capture_output=True, text=True).stdout
  n = len([l for l in d.splitlines() if l.strip()[:1].isdigit() and ':' in l and '\t' in l])
  return (n, c.stat().st_size)


def main() -> int:
  ref, ours = kernels(REF), kernels(OURS)
  common = sorted(set(ref) & set(ours))
  print(f"reference {len(ref)} kernels, ours {len(ours)}, common by name {len(common)}")
  print(f"\n{'kernel':30s}{'ref split':>10}{'our split':>10}{'ref sites':>10}{'our sites':>10}"
        f"{'ref insns':>10}{'our insns':>10}{'ratio':>7}")
  tot_r = tot_o = 0
  split_ref = split_ours = 0
  for name in common:
    rs, os_ = ref[name].read_text(), ours[name].read_text()
    ri, _ = insns(ref[name]); oi, _ = insns(ours[name])
    rsp, osp = "_part(" in rs, "_part(" in os_
    split_ref += rsp; split_ours += osp
    if ri > 0 and oi > 0: tot_r += ri; tot_o += oi
    ratio = (oi / ri) if ri > 0 else 0
    print(f"{name[:30]:30s}{str(rsp):>10}{str(osp):>10}{rs.count('rk_pack_load4'):>10}"
          f"{os_.count('rk_pack_load4'):>10}{ri:>10}{oi:>10}{ratio:>7.2f}")
  print(f"\nsplit in reference: {split_ref}/{len(common)}   split in ours: {split_ours}/{len(common)}")
  print(f"instructions: reference {tot_r}, ours {tot_o} ({tot_o/max(tot_r,1):.2f}x)")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
