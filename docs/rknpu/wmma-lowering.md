# INT8 WMMA lowering on RK3588

The fused INT8 path builds every CNA task as a signed INT8 tensor-core contraction.
`tinygrad/renderer/rockchip.py` describes the core, the normal postrange scheduler selects
the atom, and the lowering converts the scheduled atom back into the CNA register program.

## What is scheduled

One CNA task is a matrix product with the activation `(m, k)`, the packed weight in its
CNA layout, and an INT32 output. The core is `(N, M, K) = (16, 1, 32)` with one thread:

| fragment | bits        | logical extent |
| -------- | ----------- | -------------- |
| A        | `k0..k4`    | `m × 32`       |
| B        | `k0..k4 + n0..n3` | `32 × 16` |
| C        | `n0..n3`    | `m × 16`       |

The decode row needs no M range at all, because a single output row contracts M away.
`codegen/opt/postrange.py` gives a core with an M extent of one an M role in that case, so
the same atom is selected for prefill and decode.

An integer MMA widens in hardware, so the matcher accepts both graph shapes: a narrow int8
product widened at the reduce, and operands cast to INT32 around the product.

## What the lowering checks

`RockchipCmacRenderer.lower` accepts only the scheduled form it can encode:

- one `STORE` of one `ADD` reduction of one `WMMA` atom with a zero accumulator;
- both operands and the destination are `INDEX` into parameters;
- each index expression equals the expected one, term for term, using the atom's actual
  fragment slots.

The last check is what makes a different operand order or a shifted slice fail loudly
instead of compiling to the same command. A plain `(n, k)` weight without the CNA layout is
rejected with `unsupported CMAC index`.

The command itself is unchanged. `_int8_matmul_body` still computes the register values,
the core-bank split and the task chain exactly as before; the scheduled atom supplies the
geometry and the three buffer bindings.

## Equivalence

`python .audit/check_cmac_words.py` compares every register word against the encoder at
`9eea11c99` for all supported task geometries in the ranges used by the 12 models:

```text
204 geometries: compiler words identical to HEAD, geometry preserved
```

Geometry validation still happens before lowering, so an unsupported shape raises the same
`ValueError` it did before the change.

## The plan really uses it

`extra/rockchip/kernels/npu/npu_linear.py` is the production entry point. A qkv-shaped call
through `packed_matmul_int8_fused` reports one compile and five cached lookups:

```text
production plan: 1 compile, 5 cache hits, output (1, 1152) on ROCKCHIP
```

Every INT8 task path funnels through `_int8_matmul_body`, including the merged-submit chain
and the SDK split-row bodies, so there is no second encoder to drift.

## 12-model gate

Protocol is the one in `README.md`: 128-token prompt, 63 greedy decode tokens (64 for
DeepSeekOCR), three warm-ups and three measured trials, `bench_replay_c.py --npu`, cool to
66 °C between trials. The baseline is the documented `final3` sweep. All twelve rows ran
from committed `6324e2ccd` with an empty tracked diff.

| model           | baseline TTFT | WMMA TTFT | Δ     | baseline decode | WMMA decode | Δ     | IDs | submits/token | tasks/token |
| --------------- | ------------: | --------: | ----: | --------------: | ----------: | ----: | --- | ------------: | ----------: |
| DeepSeekOCR 3B  |        538.73 |    537.93 | -0.15 |         39.2397 |     39.4402 | +0.51 | yes |            71 |         220 |
| Gemma2 2B       |        437.56 |    439.62 | +0.47 |         11.1719 |     11.1769 | +0.04 | yes |           157 |         501 |
| Gemma4 E2B      |        431.90 |    439.66 | +1.80 |         11.6421 |     11.6400 | -0.02 | yes |           282 |         891 |
| Phi3 3.8B       |        645.79 |    646.48 | +0.11 |          7.7533 |      7.7602 | +0.09 | yes |           129 |         486 |
| Qwen2 0.5B      |        113.37 |    112.65 | -0.64 |         49.2111 |     49.3434 | +0.27 | yes |            97 |         381 |
| Qwen2.5 1.5B    |        283.86 |    283.76 | -0.04 |         18.0346 |     18.0977 | +0.35 | yes |           169 |         525 |
| Qwen3 0.6B      |        153.83 |    155.46 | +1.06 |         40.9958 |     40.8541 | -0.35 | yes |           113 |         357 |
| Qwen3-VL 2B     |        292.87 |    294.60 | +0.59 |         16.5503 |     16.5088 | -0.25 | yes |           113 |         441 |
| Qwen3.5 0.8B    |        331.19 |    329.20 | -0.60 |         31.5233 |     31.5827 | +0.19 | yes |            97 |         321 |
| Qwen3.5 2B      |        449.04 |    448.00 | -0.23 |         14.7561 |     14.7924 | +0.25 | yes |            97 |         393 |
| Qwen3.5 4B      |       1184.30 |   1183.52 | -0.07 |          6.6896 |      6.7453 | +0.83 | yes |           193 |         609 |
| TinyLLAMA 1.1B  |        199.38 |    208.76 | +4.70 |         27.3184 |     27.0828 | -0.86 | yes |            89 |         336 |

Eleven rows are inside 2 % on both metrics. TinyLLAMA is the exception on TTFT, and it is
board state rather than the change:

- Eight alternating processes (W, R, R, W, W, R, R, W) on the same checkpoint gave WMMA
  204.48 ms against the pre-WMMA encoder's 204.81 ms, and 27.1795 against 27.1522 tok/s.
  That is +0.16 % on TTFT and +0.10 % on decode in WMMA's favour.
- Both arms read about 204 ms this session, against 199.38 ms in `final3`, so the
  documented row is not reproducible at the current board state for either encoder.
- The earlier attempt at this control recorded 10.54 tok/s in the baseline arm because a
  parallel CPU test was running; it was discarded and rerun with no other load.

Reports are in `results/cmac3-*`; the paired control is
`results/cmac-abba-tinyllama.log` and the eight reports `results/cmac-abba-*-tinyllama`.
The control installs the pre-WMMA encoder into the process before the model is built, so
both arms record the same tree provenance and the substitution is in-process only.
Token sequences are compared against `results/final3-*`, and the gate also checks the
checkpoint hash, the protocol fields, completeness and per-row source provenance.

## Limits

- The unit is one CNA task, not one 16×32 hardware tile. A per-tile submit was already
  measured at 482,384 submits per token and rejected.
- The plan still chooses the core split, because that decides the task geometry. The
  scheduler selects the atom for the geometry the plan asks for.
- Unsupported geometry raises. There is no silent fallback to a different encoder.
