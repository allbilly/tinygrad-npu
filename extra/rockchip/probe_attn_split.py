#!/usr/bin/env python3
"""Split qwen3-06b's attention call into its QK and PV halves by removing each in turn.

qwen3-06b needs 0.27 ms of its 3.97 ms host and its attention is 1.49 ms/token (62 us/call). Which half
that is cannot be read off the source: QK and PV both scale with keys x D, so timing against `last` or `D`
separates nothing. This renders the REAL kernel (`_source(f16=True)` for 16 heads / 8 kv / dim 128, i.e.
the fp16 H8 arm that model actually runs), then builds three binaries from it:

  full    the kernel as shipped
  no-PV   PV_NEW replaced by the same declarations with no key walk (V read removed)
  no-QK   QK_NEW replaced by a zero-fill of the score row (K read and dot removed)

so PV = full - no-PV and QK = full - no-QK. The variants produce wrong numbers by construction; this is
attribution only, never a candidate. Part timings are the four `rockchip_attn_part` calls that make one
layer's attention for every head.

  .venv/bin/python extra/rockchip/probe_attn_split.py [pos] [reps]
"""
import pathlib, subprocess, sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split  # noqa: E402

thread_split.install()
from kernels.cpu import attn_native as AN  # noqa: E402

POS = int(sys.argv[1]) if len(sys.argv) > 1 else 191
REPS = int(sys.argv[2]) if len(sys.argv) > 2 else 200
OUT = HERE.parent.parent / "docs/rknpu/results/attn-split"
OUT.mkdir(parents=True, exist_ok=True)

HARNESS = r"""
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(int argc, char **argv) {
  int pos = argc > 1 ? atoi(argv[1]) : %(pos)d;
  int reps = argc > 2 ? atoi(argv[2]) : %(reps)d;
  size_t nq = (size_t)H_ * TOK * D_, nk = (size_t)2 * KVH_ * CAP * D_;
  float *q = calloc(nq, 4), *out = calloc(nq, 4);
  __fp16 *kv = calloc(nk, 2);
  for (size_t i = 0; i < nq; i++) q[i] = (float)(i %% 17) / 17.0f - 0.5f;
  for (size_t i = 0; i < nk; i++) kv[i] = (__fp16)((float)(i %% 13) / 13.0f - 0.5f);
  float posbuf = (float)pos;
  void *args[4] = {out, q, (void *)kv, &posbuf};
  for (int g = 0; g < 4; g++) rockchip_attn_part(args, g);
  struct timespec a, b; double best = 1e9;
  for (int r = 0; r < reps; r++) {
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (int g = 0; g < 4; g++) rockchip_attn_part(args, g);
    clock_gettime(CLOCK_MONOTONIC, &b);
    double us = ((b.tv_sec - a.tv_sec) * 1e9 + (b.tv_nsec - a.tv_nsec)) / 1e3;
    if (us < best) best = us;
  }
  double flop = 4.0 * (double)D_ * (pos + 1) * H_;
  printf("%%.2f %%.2f\n", best, flop / (best * 1e3));
  return 0;
}
"""

QK_SKIP = """    for (int j = 0; j <= last; j++) { sc[0][j] = 0.0f; sc[1][j] = 0.0f; }"""
PV_SKIP = """      H8 b0 = (H8){0, 0, 0, 0, 0, 0, 0, 0}, b1 = (H8){0, 0, 0, 0, 0, 0, 0, 0};
      F4 a0 = (F4){b0[0], b0[1], b0[2], b0[3]}, a1 = (F4){b0[4], b0[5], b0[6], b0[7]};
      F4 a2 = (F4){b1[0], b1[1], b1[2], b1[3]}, a3 = (F4){b1[4], b1[5], b1[6], b1[7]};
"""

base = AN._source(1, 512, 16, 8, 128, False, True)
assert base.count(AN.QK_NEW) == 1 and base.count(AN.PV_NEW) == 1, "the f16 arm is not where it was"
arms = {
  "full": base,
  "no-QK": base.replace(AN.QK_NEW, QK_SKIP),
  "no-PV": base.replace(AN.PV_NEW, PV_SKIP),
}
res = {}
for name, src in arms.items():
  path = OUT / f"{name}.c"
  path.write_text(src + HARNESS % {"pos": POS, "reps": REPS})
  exe = OUT / name
  cc = subprocess.run(["clang", "-O2", "-fno-math-errno", "-o", str(exe), str(path)],
                      capture_output=True, text=True)
  if cc.returncode:
    print(f"{name}: clang failed\n{cc.stderr[:800]}"); sys.exit(1)
  r = subprocess.run([str(exe), str(POS), str(REPS)], capture_output=True, text=True)
  us, gflops = (float(x) for x in r.stdout.split())
  res[name] = us
  print(f"{name:6s} {us:8.2f} us/call  {gflops:7.2f} GFLOP/s", flush=True)

full = res["full"]
print(f"\nPV = full - noPV = {full - res['no-PV']:6.2f} us ({(full - res['no-PV'])/full*100:4.1f}%)", flush=True)
print(f"QK = full - noQK = {full - res['no-QK']:6.2f} us ({(full - res['no-QK'])/full*100:4.1f}%)", flush=True)
print(f"rest (softmax + writes) = {res['no-QK'] + res['no-PV'] - full:6.2f} us", flush=True)
print(f"one layer x 24 = {full*24/1000:6.3f} ms/token", flush=True)
