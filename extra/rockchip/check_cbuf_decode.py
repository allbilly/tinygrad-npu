"""Assert the CBUF_CON0 allocation for qualified single-row decode tasks.

`_int8_matmul_body` sets CBUF_CON0 (0x1040) from the geometry. The shipped rule
retains eleven weight banks (0xb1) for m=1, k=4096 at any part width the decode
row actually uses, and keeps the prefill formula everywhere else. That rule used
to stop at n>=512, so MiniCPM4's 352/352/320 down projection ran at 0x48; a
same-process ABBA measured 4.152 -> 3.732 ms/token of submits for that change
(`docs/rknpu/results/parity-2026-12-07.md`). This check pins the rule to the
geometries, so a later edit cannot silently drop the narrow widths again.

CPU only, no NPU. Run: DEV=CPU .venv/bin/python extra/rockchip/check_cbuf_decode.py
"""
import sys

from tinygrad.runtime.ops_rockchip import _int8_matmul_body, _matmul_parts

CBUF_CON0 = 0x1040
CNA = 0x201


def banks(m: int, n: int, k: int) -> int:
  """CBUF_CON0 from the emitted command words, decoded as (weight banks)<<4 | data banks."""
  for word in _int8_matmul_body(m, n, k, 0x1000, 0x2000, 0x3000, n):
    if word >> 48 == CNA and word & 0xFFFF == CBUF_CON0:
      return (word >> 16) & 0xFFFFFFFF
  raise AssertionError(f"geometry {(m, n, k)} emits no CBUF_CON0 word")


def main() -> int:
  failures = []

  def expect(label: str, got, want) -> None:
    if got != want:
      failures.append(f"{label}: got {got!r}, want {want!r}")

  # The decode row uses 0xb1 at every part width it runs, including the narrow
  # slices that fall below the old n>=512 test.
  for n in (320, 352, 512, 1024, 2560, 4096, 8192):
    expect(f"m=1 k=4096 n={n}", banks(1, n, 4096), 0xB1)
  # A narrow width outside the decode set keeps the prefill formula: 8 groups at
  # m=1 collapse to 177-15*7 = 72 = 0x48, and 384 is not a qualified decode width.
  expect("m=1 k=4096 n=384", banks(1, 384, 4096), 0x48)
  # The override is m==1 only: a batched row at the same width keeps the formula.
  expect("m=64 k=4096 n=352", banks(64, 352, 4096), 0x48)
  # Other depths keep the formula: weights banks are a 4096-depth concern.
  expect("m=1 k=2048 n=352", banks(1, 352, 2048), (177 - 15 * 3) & 0xFF)
  # The geometry this exists for: MiniCPM4's 1024-column down projection.
  parts = tuple(width for _, width in _matmul_parts(1, 1024, 4096, 3, True))
  expect("1024-column split", parts, (352, 352, 320))
  for width in parts:
    expect(f"down-projection part n={width}", banks(1, width, 4096), 0xB1)

  for line in failures:
    print(f"FAIL {line}")
  print(f"{len(failures)} failures" if failures else "PASS: decode widths use 0xb1, batched rows keep the formula")
  return 1 if failures else 0


if __name__ == "__main__":
  sys.exit(main())
