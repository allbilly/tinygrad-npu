# Gemma4-E2B gate/up: the reference's SDK split-row body, ported

**Certified prefill: 497.91 ms** (trials 497.58 / 497.91 / 497.93 at 72.1-75.8 C, 297 submits,
1,302 tasks, `prefill_npu_ms` 237.7). Previous control 539.46 ms; published oNPU 479.08. Decode
11.385 tok/s (control 11.352). **-41.55 ms, still +18.83 ms behind 479.08.**

## What was ported, and why it was the port

`results/ref-gemma4-body/RESULT.md` measured the reference's prefill body at 239.35 ms against our
278.0. Its native-replay labels (`labels.json`) show the two graphs are the same except for one
family: our 55 gate/up projections are `rockchip_int8_128_12288_1536`, theirs are
`rockchip_int8_128_12288_1536_sdk` - the vendor split-row body, two bodies of 84 and 44 rows per
column part, native 16-channel lhs layout, CBUF allocated from `rows*k`.

| family | ours before | ours after | reference |
| --- | --: | --: | --: |
| 12288 x 1536 (55 calls) | 136.53 ms (2.482/call) | **93.97 ms (1.708/call)** | `_sdk`, 6 tasks |
| total prefill device | 278.0 | **236.5** | 239.35 |

## Gates, in the order they ran

1. **Register stream, offline**: our generator vs the reference's `int8_sdk_bodies` at
   `(128, 4096, 1536)` - **216 of 216 command words equal** (addresses identical in both dumps).
   This gate exists because the first attempt skipped it: it seeded the body from our own
   `_int8_matmul_body` and decoded the words with register and value swapped, producing 31 wrong
   registers of 108. The submit timed out after 6.2 s and the driver logged `RKNPU: soft reset,
   num: 6` (M521). `smoke_matmul.py` printed `max_abs_err=0.0000` afterwards.
2. **Body, bitwise** (`extra/rockchip/check_sdk_body.py`): full chain, 3 shipped bodies against
   6 SDK bodies at `128x12288x1536`, int32 `max|diff| 0`, `n_differ 0`. Same process, same
   buffers. Timing stage: **2.403 ms (ours) vs 1.702 ms (sdk), 0.7085x**, 5 alternating trials
   each, spread <1%.
3. **Wired op, bitwise** (`extra/rockchip/check_sdk_linear.py`): one real `NPULinear(12288, 1536)`
   at 128 rows, SDK arm against shipped arm - `max|diff| 0`.
4. **In model** (`extra/rockchip/prefill_gemma.py`, the row's own 128-token ids): gate/up
   136.53 -> 93.97 ms, total device 278.0 -> 236.5, warmed prefill 546.9 -> 494.7.
5. **Certification**: `bench_replay_c.py --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3`,
   `results/gemma4-sdk-body`.

## The wiring, and the one place it could have been wrong

Three pieces, all gated above:

- `qz_row_pack` in `npu_linear.py`: the same max scan, `1/scale`, round-to-nearest-even and +-127
  clamp as `qz_row`, writing element `(r,c)` at `((c/16)*rows + r)*16 + c%16`. `qz_row` is per-row,
  which is why the blocked layout needed `r`/`rows` (M488).
- `int8_sdk_task_plan` in `ops_rockchip.py`: 3 column parts x (84+44 rows) = 6 tasks on 3 cores.
- the dequantise index: the DPU writes `(n/4, m, 4)` int32 per part, so element `(row, c)` of a
  part sits at `(c/4)*m*4 + row*4 + c%4`, with the part at `offset*m*4`.

`SDK_PREFILL` gates all three and is **True** in this tree; `SDK_PREFILL_PACK` (the older, unused
constant with the same intent) is still False and unused.

## What remains

18.83 ms, all host: 497.91 - 237.7 = 260.2 ms against the reference's 198.0. The candidate classes
are the ones in `plan-to-parity.md` (dequantise 48.3, attention 57.1 already four-threaded through
librkpool, `E_524288_3` 30.5, quantise 22.7, GELU 17.4). The dequantise pool is measured neutral in
the eager harness (1.0006x on Gemma4, 4 rounds); the replay path has not been A/B'd, and that is the
next measurement, not a conclusion.

Thermal note: this certification ran at 72.1-75.8 C against the control's 68.4-70.2 C. The NPU and
DDR are pinned at 1 GHz / 2112 MHz, so the hotter band costs CPU time, i.e. it works against this
tree, not for it. The three trials span 0.07%.
