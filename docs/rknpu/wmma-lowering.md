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

`python extra/rockchip/check_cmac_words.py` compares every register word against the encoder at
`949859a94` for all supported task geometries in the ranges used by the 12 models:

```text
204 geometries: compiler words identical to 949859a94, geometry preserved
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
66 °C between trials. The baseline is the documented `final3` sweep. Every row records the
commit it ran from with an empty tracked diff; the gate re-checks that no imported path
changed between that commit and the one being verified.

Measured on the rebased tree, one process per row, after syncing with master:

| model           | baseline TTFT | WMMA TTFT | Δ     | baseline decode | WMMA decode | Δ     | IDs | submits/token | tasks/token |
| --------------- | ------------: | --------: | ----: | --------------: | ----------: | ----: | --- | ------------: | ----------: |
| DeepSeekOCR 3B  |        538.73 |    541.17 | +0.45 |         39.2397 |     38.9490 | -0.74 | yes |            71 |         220 |
| Gemma2 2B       |        437.56 |    432.74 | -1.10 |         11.1719 |     11.2007 | +0.26 | yes |           157 |         501 |
| Gemma4 E2B      |        431.90 |    434.57 | +0.62 |         11.6421 |     11.5684 | -0.63 | yes |           282 |         891 |
| Phi3 3.8B       |        645.79 |    642.09 | -0.57 |          7.7533 |      7.7650 | +0.15 | yes |           129 |         486 |
| Qwen2 0.5B      |        113.37 |    113.63 | +0.23 |         49.2111 |     49.3740 | +0.33 | yes |            97 |         381 |
| Qwen2.5 1.5B    |        283.86 |    282.33 | -0.54 |         18.0346 |     18.0624 | +0.15 | yes |           169 |         525 |
| Qwen3 0.6B      |        153.83 |    156.69 | +1.86 |         40.9958 |     41.0208 | +0.06 | yes |           113 |         357 |
| Qwen3-VL 2B     |        292.87 |    295.01 | +0.73 |         16.5503 |     16.5198 | -0.18 | yes |           113 |         441 |
| Qwen3.5 0.8B    |        331.19 |    329.77 | -0.43 |         31.5233 |     31.3753 | -0.47 | yes |            97 |         321 |
| Qwen3.5 2B      |        449.04 |    453.29 | +0.95 |         14.7561 |     14.7617 | +0.04 | yes |            97 |         393 |
| Qwen3.5 4B      |       1184.30 |   1187.39 | +0.26 |          6.6896 |      6.6998 | +0.15 | yes |           193 |         609 |
| TinyLLAMA 1.1B  |        199.38 |    202.18 | +1.40 |         27.3184 |     27.2013 | -0.43 | yes |            89 |         336 |

Twelve rows are inside 2 % on both metrics. The worst TTFT is Qwen3 0.6B at +1.86 %, the
worst decode is DeepSeekOCR 3B at -0.74 %.

TinyLLAMA is the noisy row: on the previous base it needed 24 pooled trials to pass
(203.32 ms against the 203.37 ms bound), and per-process medians ranged 200.63 to
205.63 ms. This base passes in one process at 202.18 ms. An eight-arm in-process control
measured the WMMA path at 203.51 ms against the pre-WMMA encoder's 202.74 ms, with the
unchanged encoder 1.69 % above its own documented median, so the row is dominated by
machine noise rather than by the lowering. The tree that produced `final3` has identical
code in the paths that matter: `git diff 320624ec6 949859a94 -- tinygrad extra/rockchip`
is empty.

Reports are in `results/cmac13-*`. Token sequences are compared against `results/final3-*`,
and the gate also checks the checkpoint hash, the protocol fields, completeness and
per-row source provenance. Gate command:

```text
python extra/rockchip/check_parity_gate.py cmac13
```

## Limits

- The unit is one CNA task, not one 16×32 hardware tile. A per-tile submit was already
  measured at 482,384 submits per token and rejected.
- The plan still chooses the core split, because that decides the task geometry. The
  scheduler selects the atom for the geometry the plan asks for.
- Unsupported geometry raises. There is no silent fallback to a different encoder.
