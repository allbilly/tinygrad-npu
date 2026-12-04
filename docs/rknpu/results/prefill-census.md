# Gemma4 prefill body: census, and what it says about the native-replay route

Derived from the shipped tree's own per-site log
(`docs/rknpu/results/gemma4-prefill-sites/run-sdk.log`: 982 calls, 37 sites, 493.5 ms) plus the
replay's own counters (`segments: 51`, `calls_py: 0`, `calls_c: 3160`).

## Per block (35 blocks)

| op | calls | calls/block | ms | ms/block |
| --- | ---: | ---: | ---: | ---: |
| 5 norms (`E_32_512_3_4` + `r_128_384_4`) | 350 | 10.0 | 23.26 | 0.66 |
| attention (`rockchip_attn_128_512`) | 35 | 1.0 | 56.98 | 1.63 |
| rope + KV store | 35 | 1.0 | 10.93 | 0.31 |
| gate/up INT8 GEMM | 55 | 1.57 | 134.42 | 3.84 |
| activation (graph + native form) | 35 | 1.0 | 47.73 | 1.36 |
| down INT8 GEMM | 82 | 2.34 | 103.14 | 2.95 |
| PLE `inp_gate` | 35 | 1.0 | 6.96 | 0.20 |
| PLE `proj` | 35 | 1.0 | 13.58 | 0.39 |
| PLE side gather | 1 | 0.03 | 8.28 | 0.24 |
| output head | 10 | 0.29 | 12.29 | 0.35 |
| **body per block** | | | | **~11.9** |

Two structural facts that bound what a native replay can buy:

1. **The body is already one generated C program calling kernel pointers.** The replay's own emitted
   source (`results/replay-c/last_source.c`) is exactly the artefact a scaffold would produce:

   ```c
   int seg0(void **in, U64 *vals) {
     U64 a[64];
     a[0]=534916554752ULL; a[1]=((U64)in[0] + 0); a[2]=542204588032ULL;
     ((void(*)(void *))534969606144ULL)(a);      /* one compiled kernel, by address */
     ...                                          /* 1062 direct calls in this segment */
   ```
   `replay_c` stitches the
   prefill into 51 segments, each a compiled C function that calls the previous stage's kernels by
   address, and its own counters report `calls_py: 0` — there is no Python per op inside a segment.
   So "the reference has one native program and we have a graph" is not the difference: we also have
   a generated C body. Regrouping it (64 -> 256 calls per segment) measured **-0.09 ms, 2/3 with a
   20.5 % control spread** (`results/abba-seg256`), i.e. the boundary is not a cost.

2. **What is left is per-kernel efficiency.** Attention is 1.63 ms/block at 46 % of the per-core fp32
   peak with all three phases flat under every shape change; the activation is 1.36 ms/block at
   ~1 ns/element; the norms are 175 calls of a stride-3 elementwise form that the graph fuses with
   the residual add. Every hand-written replacement of those (band pack, block norm, KV+rope, PV
   shapes, F4 dequantise) lost its paired A/B, because the graph's kernels are four-threaded by
   `thread_split` and a single fused kernel is not.

## Consequence for the structural route

A reference-style native replay is therefore **already in place**: one C body per segment, no Python
between ops, pool threads inside the kernels. The remaining 71 ms cannot come from re-cutting that
body. It can only come from:

* a cheaper **attention** implementation (the only class above 1 ms/block that is compute-bound), or
* a cheaper **elementwise glue** (activation 1.36, norms 0.66, rope 0.31 per block), which requires
  winning against four-threaded graph kernels rather than against a serial baseline.

Both are kernel projects, not orchestration, and both have already failed once each in this tree with
a measured regression. That is the honest ceiling of this plan.
