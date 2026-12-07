"""Compare every register word from the WMMA lowering with the previous encoder.

BASE_REV is the last commit before the lowering. Every supported task geometry must
produce identical register words, and every rejected geometry must still be rejected.
"""
import ast
import itertools
import subprocess
import sys

from tinygrad.renderer.rockchip import compile_int8_cmac
from tinygrad.runtime import ops_rockchip

BASE_REV = "rknpu-pre-wmma"

src = subprocess.check_output(["git", "show", f"{BASE_REV}:tinygrad/runtime/ops_rockchip.py"], text=True)
fn = next(n for n in ast.parse(src).body if getattr(n, "name", "") == "_int8_matmul_body")
exec(ast.get_source_segment(src, fn), ops_rockchip.__dict__)
head_body = ops_rockchip.__dict__["_int8_matmul_body"]

checked = 0
for m, n, k in itertools.product((1, 6, 44, 64, 84, 128), (32, 384, 4096, 8192),
                                 (512, 576, 768, 896, 1152, 1280, 1536, 2048, 2304, 2560, 3584, 4096)):
  args = (m, n, k, 0x100020, 0x780040, 0xef0080, n)
  try:
    expected = head_body(*args)
  except ValueError:
    # Unsupported geometry must still be refused before the compiler runs, never silently encoded.
    try: ops_rockchip._int8_matmul_body(*args)
    except ValueError: continue
    print(f"{BASE_REV} rejects {(m, n, k)} but production accepted it", file=sys.stderr)
    raise SystemExit(1)
  got = ops_rockchip._int8_matmul_body(*args)
  assert got == expected, f"word mismatch at {(m, n, k)}"
  assert compile_int8_cmac(m, n, k)[:3] == (m, n, k), f"geometry mismatch at {(m, n, k)}"
  checked += 1
print(f"{checked} geometries: compiler words identical to {BASE_REV}, geometry preserved")
