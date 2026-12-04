#!/usr/bin/env python3
"""Time both prefill attention kernels on one core, from their own emitters.

This is the per-kernel profile the C can support: compile what each emitter produces for Gemma4-E2B's
geometry (128 queries, context 512, 8 heads, 1 KV head, dim 256), feed both the same numbers, and
time them. It is a kernel comparison, not a model number: the in-model cost has the pool, the graph
and the surrounding glue, and is what `gemma4-prefill-sites/run-sdk.log` reports.

  .venv/bin/python docs/rknpu/results/ref-gemma4-attn/bench_both.py [reps]

Ours is `extra/rockchip/attn.c` (`attn_headgroup8`) with the pool dispatch replaced by the serial
fallback, which is how `results/attn-phases/attn_probe.py` measures it. The reference's is
`~/tinygrad`'s `rockchip_cpu._attention(...)` for the same geometry, with its pthread dispatch
replaced by the inline path so both run on one core.
"""
from __future__ import annotations

import pathlib
import re
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
ARCHIVE = pathlib.Path("/home/orangepi/tinygrad")
TOKENS, CONTEXT, HEADS, KV_HEADS, DIM = 128, 512, 8, 1, 256
POS = 0   # both engines must work the same causal range: row i sees keys 0..i

MAIN = r'''
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec + t.tv_nsec * 1e-9; }
static unsigned rng_state = 12345u;
static float frand(void) { rng_state = rng_state * 1103515245u + 12345u;
  return ((rng_state >> 8) & 0xffff) / 32768.0f - 1.0f; }

int main(int argc, char **argv) {
  const int reps = argc > 1 ? atoi(argv[1]) : 20;
  const size_t nq = (size_t)HEADS * TOKENS * DIM, nk = (size_t)2 * KV_HEADS * CONTEXT * DIM;
  float *q = malloc(nq * 4), *out = calloc(nq, 4);
  __fp16 *kv = malloc(nk * 2);
  for (size_t i = 0; i < nq; i++) q[i] = frand();
  for (size_t i = 0; i < nk; i++) kv[i] = (__fp16)frand();

  for (int r = 0; r < 3; r++) run(out, q, kv, TOTAL, TOKENS);   /* warm */
  double best = 1e9, total = 0.0;
  for (int r = 0; r < reps; r++) {
    double t0 = now(); run(out, q, kv, TOTAL, TOKENS); double dt = (now() - t0) * 1e3;
    total += dt; if (dt < best) best = dt;
  }
  double checksum = 0.0;
  for (size_t i = 0; i < nq; i++) checksum += out[i];
  printf("%.3f %.3f %.6f\n", total / reps, best, checksum);
  return 0;
}
'''


def reference_source() -> str:
  code = f'''
import sys
from tinygrad import UOp, dtypes
from tinygrad.llm.kernels import rockchip_cpu as RC
mk = lambda i, n: UOp.placeholder((n,), dtypes.float, i)
out, query = mk(0, {HEADS * TOKENS * DIM}), mk(1, {HEADS * TOKENS * DIM})
cache = UOp.placeholder(({2 * KV_HEADS * CONTEXT * DIM},), dtypes.half, 2)
prog = RC._attention(out, query, cache, None, {HEADS}, {KV_HEADS}, {DIM}, {CONTEXT},
                     rows=None, max_rows={TOKENS}, static_length={TOKENS}, pool=None,
                     score_scale={1 / DIM ** 0.5})
from tinygrad.uop.ops import Ops
src = next(s.arg for s in prog.src if s.op is Ops.SOURCE)
sys.stdout.write(src)
'''
  out = subprocess.run([str(ROOT / ".venv/bin/python"), "-c", code], cwd=str(ARCHIVE),
                       env={"PYTHONPATH": str(ARCHIVE), "HOME": "/home/orangepi", "PATH": "/usr/bin:/bin"},
                       capture_output=True, text=True)
  if out.returncode:
    raise SystemExit("reference emitter failed: " + out.stderr.strip().splitlines()[-1])
  return out.stdout


def our_source() -> str:
  code = f'''
import sys
sys.path.insert(0, "extra/rockchip"); sys.path.insert(0, ".")
from kernels.cpu import attn_native as AN
print(AN._source({TOKENS}, {CONTEXT}, heads={HEADS}, kv_heads={KV_HEADS}, dim={DIM}))
'''
  out = subprocess.run([str(ROOT / ".venv/bin/python"), "-c", code], cwd=str(ROOT), capture_output=True, text=True)
  if out.returncode:
    raise SystemExit("our emitter failed: " + out.stderr.strip().splitlines()[-1])
  return out.stdout


def build(tag: str, src: str, entry: str) -> pathlib.Path:
  path = HERE / f"bench-{tag}.c"
  path.write_text(src)
  exe = path.with_suffix("")
  r = subprocess.run(["clang", "-O3", "-march=armv8.2-a", "-o", str(exe), str(path), "-lm"],
                     capture_output=True, text=True)
  if r.returncode:
    print(r.stderr[-2500:])
    raise SystemExit(f"{tag}: compile failed")
  return exe


def main() -> int:
  reps = sys.argv[1] if len(sys.argv) > 1 else "20"
  ref = reference_source()
  # One core for both: the reference's pthread dispatch becomes the inline path.
  ref = ref.replace("==0)", "==0)")
  ref = re.sub(r"created\[i\]=pthread_create\(&threads\[i\],\(void\*\)0,attention_worker,&work\[i\]\)==0;",
               "created[i]=0;", ref)
  ref = (f"#define HEADS {HEADS}\n#define KV_HEADS {KV_HEADS}\n#define DIM {DIM}\n"
         f"#define CONTEXT {CONTEXT}\n#define TOKENS {TOKENS}\n#define TOTAL {TOKENS}\n") + ref
  ref_main = ref + MAIN.replace("run(out, q, kv, TOTAL, TOKENS)",
                                "rockchip_cpu_attention(out, q, kv)")
  ref_main = ref_main.replace("for (int r = 0; r < 3; r++)",
                              "for (int r = 0; r < 3; r++)")
  ref_main = ref_main.replace("double t0 = now(); run(out, q, kv, TOTAL, TOKENS);",
                              "double t0 = now(); rockchip_cpu_attention(out, q, kv);")
  ref_exe = build("ref", ref_main, "rockchip_cpu_attention")

  own = our_source()
  own = re.sub(r"if \(\(\(int \(\*\)\(rk_fn_t \*, void \*\*, int\)\)\d+ULL\)"
               r"\(rockchip_attn_group, ctx, 4\) != 0\)", ";", own)
  own = (f"#define HEADS {HEADS}\n#define KV_HEADS {KV_HEADS}\n#define DIM {DIM}\n"
         f"#define CONTEXT {CONTEXT}\n#define TOKENS {TOKENS}\n#define TOTAL {TOKENS}\n") + own
  own_main = own + MAIN.replace("run(out, q, kv, TOTAL, TOKENS)", "rockchip_attn(ctx)")
  own_main = own_main.replace("for (int r = 0; r < 3; r++)",
                              "float posbuf = {POS};; void *ctx_[4] = {out, q, (void*)kv, &posbuf}; void **ctx = ctx_;\n"
                              "  for (int r = 0; r < 3; r++)".replace("{POS}", str(POS)))
  own_main = own_main.replace("double t0 = now(); run(out, q, kv, TOTAL, TOKENS);",
                              "double t0 = now(); rockchip_attn(ctx);")
  own_exe = build("ours", own_main, "rockchip_attn")

  print(f"prefill attention, {TOKENS} queries, context {CONTEXT}, {HEADS} heads / {KV_HEADS} KV head, dim {DIM}")
  print(f"{'kernel':34}{'mean ms':>10}{'best ms':>10}{'checksum':>14}")
  for tag, exe in (("ours rockchip_attn_128_512", own_exe), ("reference rockchip_cpu_attention", ref_exe)):
    r = subprocess.run([str(exe), reps], capture_output=True, text=True)
    if r.returncode:
      print(f"{tag:34}  run failed: {r.stderr.strip().splitlines()[-1:]}")
      continue
    mean, best, checksum = r.stdout.split()
    print(f"{tag:34}{float(mean):10.3f}{float(best):10.3f}{float(checksum):14.3f}")
  return 0


if __name__ == "__main__":
  sys.exit(main())
