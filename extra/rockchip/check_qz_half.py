#!/usr/bin/env python3
"""Is `qz_row_h` bit-identical to `qz_row` on the same values? Pure host test, no NPU.

The fused INT8 Linear now reads an fp16 activation directly instead of casting it to fp32 first, because
the cast cost 96 kernels and 5.3 ms per decode token. That is only safe if

    qz_row_h(half x)  ==  qz_row((float) x)

for every row: same scale, same int8 codes. `(float)h` is exact, so the only way this can differ is a
mistake in the new kernel's own arithmetic (max, NaN handling, `1.0f/scale`, rounding, clamp, tail
padding) — which is what this checks, over the real depths the model uses and half of them landing
exactly on rounding ties.

Writes the generated C to docs/rknpu/results/qz-half/ so the artefact under test is inspectable.

  python extra/rockchip/check_qz_half.py
"""
from __future__ import annotations

import pathlib
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from kernels.npu import npu_linear as NL

OUT = pathlib.Path(__file__).resolve().parent.parent.parent / "docs/rknpu/results/qz-half"
HARNESS = r"""
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long long seed = 88172645463325252ULL;
static double rnd(void) { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return (seed >> 11) * (1.0 / 9007199254740992.0); }

/* depths the model actually reaches: GDN projections (2560), ffn_down K tile (4096), the GDN
   group (9216 pre-fill), and a ragged tail, plus odd sizes to hit the scalar remainder. */
static const int depths[] = {2560, 4096, 9216, 1024, 64, 130, 7, 4, 1};
static const int nD = (int)(sizeof(depths) / sizeof(depths[0]));

int main(void) {
  int bad = 0, rows = 0;
  for (int d = 0; d < nD; d++) {
    for (int k = 0; k < nD; k++) {
      int depth = depths[d], kk = depths[k] < depth ? depth : depths[k];   /* k >= depth, as in the kernel */
      float *xf = (float *)malloc(sizeof(float) * depth);
      __fp16 *xh = (__fp16 *)malloc(sizeof(__fp16) * depth);
      signed char *of = (signed char *)calloc(kk, 1), *oh = (signed char *)calloc(kk, 1);
      for (int trial = 0; trial < 5; trial++) {
        for (int i = 0; i < depth; i++) {
          double r = rnd() * 2.0 - 1.0;
          xf[i] = (float)r * (trial == 0 ? 1.0f : (trial == 1 ? 1e-3f : (trial == 2 ? 37.0f : 1.0f)));
          xh[i] = (__fp16)xf[i];
          xf[i] = (float)xh[i];                       /* the exact value the fp32 path will see */
        }
        if (trial == 4) {                              /* a NaN lane must be ignored, not propagated */
          xh[depth / 2] = (__fp16)(0.0f / 0.0f);
          xf[depth / 2] = (float)xh[depth / 2];
        }
        if (trial == 3) {                              /* rounding ties: exact halves of the scale */
          float mx = 0.0f;
          for (int i = 0; i < depth; i++) { float a = xf[i] < 0 ? -xf[i] : xf[i]; if (a > mx) mx = a; }
          float step = (mx / 127.0f) / 2.0f;
          for (int i = 0; i < depth; i++) { xh[i] = (__fp16)((i & 1) ? step : -step) * (i % 3 ? 1 : -1); xf[i] = (float)xh[i]; }
        }
        memset(of, 0x7f, kk); memset(oh, 0x7f, kk);
        float sf = -1.0f, sh = -1.0f;
        qz_row(xf, depth, kk, of, &sf);
        qz_row_h(xh, depth, kk, oh, &sh);
        rows++;
        int diff = (sf != sh) || memcmp(of, oh, kk) != 0;
        if (diff) {
          int n = 0; for (int i = 0; i < kk; i++) n += of[i] != oh[i];
          printf("MISMATCH depth=%d k=%d trial=%d scale %.9g vs %.9g, %d/%d codes differ\n",
                 depth, kk, trial, sf, sh, n, kk);
          bad++;
        }
      }
      free(xf); free(xh); free(of); free(oh);
    }
  }
  printf("%d row cases, %s\n", rows, bad ? "MISMATCH" : "all identical (codes, scales, tail padding)");
  return bad ? 1 : 0;
}
"""


def main() -> int:
    OUT.mkdir(parents=True, exist_ok=True)
    src = NL._QZ_HELPER + NL._QZ_HALF_HELPER + HARNESS
    path = OUT / "check_qz_half.c"
    path.write_text(src)
    exe = OUT / "check_qz_half"
    cc = subprocess.run(["clang", "-O2", "-o", str(exe), str(path)], capture_output=True, text=True)
    if cc.returncode != 0:
        print(f"clang failed:\n{cc.stderr}")
        return 2
    run = subprocess.run([str(exe)], capture_output=True, text=True)
    print(run.stdout.strip())
    if run.returncode != 0:
        print(run.stderr.strip())
    print(f"harness: {path}")
    return run.returncode


if __name__ == "__main__":
    raise SystemExit(main())
