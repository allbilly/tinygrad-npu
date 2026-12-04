#!/usr/bin/env python3
"""Is the fp32 prefill QK correct? Check the rendered kernel against a double reference.

QK16 (fp16 scores) shifts gemma4-e2b's PPL by 7.4% at 4096 tokens, deterministically. Either the fp32 path
is wrong, or fp16 score noise is acting as a smoothing term. The kernel is a pure function, so the decisive
test is numerical: compute the same attention in double and report the worst relative error for each arm.

  .venv/bin/python extra/rockchip/probe_attn_err.py
"""
import pathlib, subprocess, sys
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402
thread_split.install()
from kernels.cpu import attn_native as AN  # noqa: E402

OUT = HERE.parent.parent / "docs/rknpu/results/attn-err"
OUT.mkdir(parents=True, exist_ok=True)
POS, TOK, H, KVH, D = 191, 128, 16, 4, 256
if len(sys.argv) > 1:
  TOK, H, KVH, D = (int(x) for x in sys.argv[1].split(","))

HARNESS = r"""
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
int main(int argc, char **argv) {
  const int pos = %(pos)d;
  size_t nq = (size_t)H_ * TOK * D_, nk = (size_t)2 * KVH_ * CAP * D_;
  float *q = malloc(nq * 4), *out = calloc(nq, 4);
  __fp16 *kv = malloc(nk * 2);
  srand(11);
  for (size_t i = 0; i < nq; i++) q[i] = (float)rand() / RAND_MAX - 0.5f;
  for (size_t i = 0; i < nk; i++) kv[i] = (float)rand() / RAND_MAX - 0.5f;
  float posbuf = (float)pos;
  void *args[4] = {out, q, (void *)kv, &posbuf};
  for (int g = 0; g < 4; g++) rockchip_attn_part(args, g);
  /* double reference on a sample of (head, query, output) lanes */
  double worst = 0.0; int checked = 0;
  for (int h = 0; h < H_; h += 5) {
    int bh_kv = h / (H_ / KVH_);
    for (int i = 0; i < TOK; i += 31) {
      int last = pos + i;
      if (last >= CAP) last = CAP - 1;
      double *sc = malloc(sizeof(double) * (last + 1));
      double mx = -1e30;
      for (int j = 0; j <= last; j++) {
        const float *qi = q + (size_t)(h * TOK + i) * D_;
        const __fp16 *kj = kv + (size_t)(bh_kv * CAP + j) * D_;
        double a = 0.0;
        for (int d = 0; d < D_; d++) a += (double)qi[d] * (double)kj[d];
        sc[j] = a * (1.0 / sqrt((double)D_)); if (sc[j] > mx) mx = sc[j];   /* the kernel's inv, any D */
      }
      double sum = 0.0;
      for (int j = 0; j <= last; j++) { sc[j] = exp(sc[j] - mx); sum += sc[j]; }
      for (int d = 0; d < D_; d += 37) {
        const __fp16 *v = kv + (size_t)KVH_ * CAP * D_;
        double a = 0.0;
        for (int j = 0; j <= last; j++) a += sc[j] / sum * (double)v[(size_t)(bh_kv * CAP + j) * D_ + d];
        /* the kernel writes TOKEN-major: token i's whole H_*D_ row is contiguous */
        double got = out[(size_t)(i * H_ + h) * D_ + d];
        double r = fabs(a - got) / (fabs(a) + 1e-3);
        if (r > worst) worst = r;
        checked++;
      }
      free(sc);
    }
  }
  printf("%%d lanes  max rel err vs fp64 = %%.3e\n", checked, worst);
  return 0;
}
"""

if len(sys.argv) > 2 and sys.argv[2] == 'nopv8':
  AN.PVHOIST8 = False
base = AN._source(TOK, 512, H, KVH, D, False, False)
for arm in ("QK16=0", "QK16=1"):
  AN.QK16 = arm.endswith("1")
  src = AN._source(TOK, 512, H, KVH, D, False, False)
  path = OUT / ("qk16_on.c" if AN.QK16 else "qk16_off.c")
  path.write_text(src + HARNESS % {"pos": POS})
  exe = OUT / ("qk16_on" if AN.QK16 else "qk16_off")
  cc = subprocess.run(["clang", "-g", "-O2", "-fno-math-errno", "-o", str(exe), str(path), "-lm"], capture_output=True, text=True)
  if cc.returncode:
    print(arm, "clang failed", cc.stderr[:400]); continue
  r = subprocess.run([str(exe)], capture_output=True, text=True)
  print(arm, r.stdout.strip() or r.stderr.strip()[:200], flush=True)
