#!/usr/bin/env python3
"""REJECTED LEVER — record for the fp16 KV cache, kept runnable.

The change was: let `attn.c` read `const __fp16 *` K/V and drop `kv.float()` in
`attn_native.attention` (that cast is the `E_262144_4` kernel: 8 calls/token, 2.06 ms measured in
the fast capture, and 48 MB/token of DDR traffic).

It was **bitwise exact and measured neutral**, so it was not shipped:

  parity  fp16 vs frozen cast path: BITWISE EQUAL, prefill + 3 steps
  timing  7 valid pairs, ratios cast/fp16 [0.867, 0.984, 0.946, 1.029, 0.977, 0.897, 1.001],
          median 0.9771, fp16 wins 2/7      -> `docs/rknpu/results/ab-attn-kv.log`

The reason is in the arm medians (fp16 ~196 ms, cast ~184 ms): `ld4h` does four scalar converts per
4 elements inside the dot-product loop, costing about what the 2.06 ms cast saved. Removed from the
tree; `attn_native.attention` keeps a `float` dtype gate so a half cache can never be bound to the
`float *` kernel.

This script still builds the variant and shows it is bitwise identical, so the decision is
reproducible rather than remembered.

  python docs/rknpu/results/fp16kv/check_fp16_kv.py
"""
import ctypes, pathlib, subprocess, tempfile

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
SRC = HERE.parents[3] / "extra/rockchip/attn.c"      # shipped: fp32 K/V
H, KVH, D, CAP, TOK = 16, 4, 256, 512, 1


def fp16_variant(src: str) -> str:
  out = src
  out = out.replace("static void attn_row(float *out, const float *q, const float *k, const float *v,",
                    "static void attn_row(float *out, const float *q, const __fp16 *k, const __fp16 *v,")
  out = out.replace("typedef float F4 __attribute__((vector_size(16), aligned(1)));",
                    "typedef float F4 __attribute__((vector_size(16), aligned(1)));\n"
                    "static inline F4 ld4h(const __fp16 *p) {\n"
                    "  return (F4){(float)p[0], (float)p[1], (float)p[2], (float)p[3]};\n}")
  out = out.replace("*(const F4 *)(kj + d)", "ld4h(kj + d)")
  out = out.replace("*(const F4 *)(vj + d)", "ld4h(vj + d)")
  # The row pointers must change type too: `const float *kj` over a half array advances 4 bytes per
  # `+1` (a C warning, not an error) and is correct only at d=0. First attempt failed exactly there.
  out = out.replace("const float *kj = k +", "const __fp16 *kj = k +")
  out = out.replace("const float *vj = v +", "const __fp16 *vj = v +")
  out = out.replace("const float *kv = *((const float **)args + 2);",
                    "const __fp16 *kv = *((const __fp16 **)args + 2);")
  out = out.replace("const float *k = kv;\n  const float *v = kv + (size_t)KVH_ * CAP * D_;",
                    "const __fp16 *k = kv;\n  const __fp16 *v = kv + (size_t)KVH_ * CAP * D_;")
  return out


def build(src: str, tag: str) -> ctypes.CDLL:
  d = pathlib.Path(tempfile.mkdtemp(prefix=f"attn-{tag}-"))
  c, so = d / "k.c", d / "k.so"
  c.write_text(src)
  r = subprocess.run(["clang", "-O2", "-shared", "-fPIC", "-Werror=incompatible-pointer-types",
                      f"-DTOK={TOK}", f"-DCAP={CAP}", "-o", str(so), str(c)],
                     capture_output=True, text=True)
  assert r.returncode == 0, f"{tag} does not compile:\n{r.stderr[:1500]}"
  lib = ctypes.CDLL(str(so))
  lib.rockchip_attn.argtypes, lib.rockchip_attn.restype = [ctypes.c_void_p], None
  return lib


def run(lib, q: np.ndarray, kv_arg: np.ndarray, pos: int) -> np.ndarray:
  out = np.zeros(H * TOK * D, np.float32)
  posbuf = np.array([float(pos)], np.float32)
  args = (ctypes.c_void_p * 4)(out.ctypes.data, q.ctypes.data, kv_arg.ctypes.data, posbuf.ctypes.data)
  lib.rockchip_attn(ctypes.cast(args, ctypes.c_void_p))
  return out


def main() -> int:
  src = SRC.read_text()
  variant = fp16_variant(src)
  kernel = variant.split("#ifdef PROBE")[0]
  assert "const float *kj" not in kernel and "const float *vj" not in kernel, "row pointer type"
  assert kernel.count("ld4h(") == 3, "expected one helper + two loads"
  fp32, fp16 = build(src, "fp32"), build(variant, "fp16")

  rng = np.random.default_rng(7)
  q = (rng.standard_normal(H * TOK * D).astype(np.float32) * 0.5)
  kv_h = (rng.standard_normal(2 * KVH * CAP * D).astype(np.float32) * 0.5).astype(np.float16)
  kv_f = kv_h.astype(np.float32)

  for pos in (0, 1, 137, 200, 511):
    a, b = run(fp32, q, kv_f, pos), run(fp16, q, kv_h, pos)
    same = np.array_equal(a.view(np.uint32), b.view(np.uint32))
    print(f"pos {pos:3}: bitwise {same}  max|diff| {float(np.max(np.abs(a - b))):.3g}")
    assert same, f"fp16 KV path is not bitwise identical at pos {pos}"
  print("RESULT: bitwise exact — and measured neutral (median 0.977, fp16 wins 2/7), so NOT shipped")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
