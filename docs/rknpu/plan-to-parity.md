# Closing the four remaining RK3588 rows

**8/12 rows beat both published oNPU cells; 12/12 beat both RKLLM cells.** Use the reports selected by
`extra/rockchip/pinned_table.py` as controls. A faster live retime does not change the published target.
The required savings below are arithmetic targets from rounded table values, not predicted gains.

| Row        | TTFT ms: ours / oNPU | Decode tok/s: ours / oNPU | Required saving on losing cells       | Control band (rounded) |
| ---------- | -------------------: | ------------------------: | ------------------------------------- | ---------------------: |
| qwen2-05b  |        138.8 / 141.6 |             47.71 / 48.78 | 0.46 ms/token                         |                66–68°C |
| qwen3-06b  |        181.2 / 184.8 |             40.07 / 40.48 | 0.25 ms/token                         |                66–68°C |
| tinyllama  |        230.2 / 235.2 |             26.47 / 27.04 | 0.80 ms/token                         |                68–70°C |
| gemma4-e2b |        553.0 / 479.1 |             11.31 / 11.37 | 73.9 ms prefill **and** 0.47 ms/token |                71–75°C |

## Measured: the reference's own placement names its host-side advantage

The reproduced Qwen2-0.5B cell reports the engine's plan (`results/ref-qwen2/api-repro/report.json`):
`scalar_decode_loop.ready = true` (32 non-stream tokens per frame), `native_replay = true`,
`norm_quantization/ordinary = 48` at **width 896**, `fused_swiglu_decode_blocks = 24`, `cpu_attention_blocks = 24`,
`cpu_norms = 49`, `npu_submissions = 8152`. So the reference's per-token advantage is not a faster kernel: it is
fewer host passes — the norm folded into the quantise, SwiGLU folded into the FFN block, and the whole token inside
one C frame. That is the class our gap sits in (host 3.4 ms of a 21.0 ms step), and it is why the work order starts
with the host classes rather than with GEMM tiling.

Three attempts at the norm half, all recorded (`mistake.md` M389-M391): the gate could never fire (`hidden_dim` is the
FFN width), the fused branch dropped the bias, and passing the rms multiplier as a graph tensor races the attention it
depends on — 1.08 logits apart in model against 0 of 1152 at plan level. `NORM_IN_QUANT` therefore ships **off**; the
wired path is correct up to the in-model dependency, which is the open question.

## Work order and decisions

1. **Qwen2 — explain the decode difference against the reproduced route.** `results/ref-qwen2/api-repro/report.json`
   gives 48.863 tok/s and 8,152 submissions per request (published: 48.78 and 8,152; API, 3 warm-ups + 10
   requests). Its 103.30 ms TTFT does not reproduce the published 141.62 ms. The phase probe in
   `results/ref-qwen2/prefill-submits/` counts 127 submits per additional decode token on that reference.
   Start with the shipped head chain enabled. Compare blocking submit, cache sync, quantise/dequantise and
   CPU dispatch per token on the two routes; verify that instrumentation preserves the submit fingerprint.
   More reference submits alongside faster decode makes submit count alone a poor choice of optimization target.
   If host transitions account for the difference, test eliminating one identified transition and measure the
   wall delta. Do not budget `21 µs × number of submits` as recoverable time. If attention is larger instead,
   instrument its actual groups: `rockchip_attn_part` in `extra/rockchip/attn.c` divides 14 query heads and
   two KV heads into **3, 4, 3, 4** heads across workers. An `nh == 7` arm would miss the split workload.

2. **Qwen3 — settle the checkpoint per phase, then target the 0.25 ms decode gap.** Recover the published
   receipt, per-checksum options, counters and protocol; verify decode separately from the f16 prefill
   checkpoint (`Qwen3-0.6B-matched-f16.gguf`, SHA prefix `6782193c`). Our control uses Q8_0; label the
   prefill comparison accordingly until a matched run is available. Use the shipped split two-head attention
   and decode-only norm-into-quantise as control. Compare host residual and device time to the matched
   reference. Ablate the largest unexplained class in model before implementing a fusion. Argmax, rope and
   SwiGLU experiments did not justify booking their profiler durations as savings (`mistake.md`, M380, M386–387).
   If a class cannot cover the gap alone, report its measured contribution rather than extrapolating.

3. **TinyLlama — resolve both columns in one comparison.** Recover the published 27.04 tok/s route; a slower
   archive run is not that reproduction. The two `results/tinyllama-vhoist-cert*/report.json` medians are
   26.6256 and 26.6330 tok/s, but TTFT is 249.99 and 245.13 ms. Neither report beats the 235.2 ms prefill
   target. The second run's trial starts were 65.6, 66.5 and 67.5°C. Do not select the faster decode and
   attach `tinyllama-ktiles` prefill. Adapt `extra/rockchip/ab_attn_decode.py` to toggle **only the V hoist**,
   keeping split decode on in both arms; verify distinct decode binaries and compare prefill binaries.
   Measure TTFT and decode in the same ABBA trials at 67.5–70.2°C. A 128-token prefill dispatches
   `attn_headgroup8`; unchanged source alone does not explain TTFT drift. If both arms lose prefill, split
   warmed prefill into submit and host time against the control before optimizing decode further. If the hoist
   improves decode without hurting prefill, use its remaining measured gap to choose the next class.

4. **Gemma4 — locate the prefill delta, then test decode separately.** Recover the published 479.1 ms
   prefill recipe and 11.37 tok/s decode recipe. Compare the warmed prefill schedule by shape, call count,
   submit time and host time. Our `census_model.py --phase prefill` trace identifies 55 gate/up calls at
   `m=128,n=12288,k=1536`; `prefill_split.py --prefill-warm 2` also shows substantial host work.
   Neither a large local kernel nor its distance from peak proves where the reference saves 73.9 ms.
   If the matched reference gains time on these submits, compare the working INT8 register recipe and
   packing for that shape; if it gains on host work, ablate the largest measured host difference instead.
   Keep tested geometry within this recipe's limits. Narrower output tiles and 64-row subdivisions already
   regressed. A four-head change in the single-token attention function cannot test 128-token prefill.
   Profile decode independently and check it on the same candidate: fixing prefill alone cannot flip this row.

## Evidence and promotion

- **Reference first.** Trace each published cell through `~/oNPU/benchmark.md` to its report, recorded argv,
  checkpoint hash, backend tree/dirty diff, options and warm-up protocol. Search Codex/OpenCode history if
  receipts are missing. Compare the submission fingerprint where available. If provenance is incomplete,
  label the reproduction unresolved; keep the published target and leave unknown class deltas blank.
- **Attribute in model.** Use `extra/rockchip/{census_model,host_split,prefill_split}.py` with `DEV=CPU`.
  For each losing phase record `class | ours | reference | delta | provenance` in ms/request or ms/token,
  including device submit, quantisation, sync, CPU kernels, dispatch and outer glue without double-counting.
  Keep traced totals separate from clean replay totals. Use kernel traces to choose an ablation, not to
  predict its wall saving. Retired experiments and reasons are in `mistake.md`; detailed historical traces
  and analysis are accessible with `git show f3d8c17d4:docs/rknpu/plan-to-parity.md`.
- **Compare before certifying.** Prepare clocks with the canonical root script. Record actual NPU/DDR/CPU
  clocks, affinity, tree, flags, checkpoints and temperature per trial; record the reference's own clock
  basis. Run A,B,B,A in one process, invalidating generated program/plan caches between variants, with the
  same prompt and decode workload. Report paired ratios, win count and spread. Verify the intended kernel
  executed. For exact changes compare deterministic output and greedy IDs plus expected submits; for
  numerics-changing changes use a deterministic logits check or `ppl_gate` ratio ≤1.005.
- **Publish one complete row.** After a paired benefit, certify 3 warm-ups + 3 measured, 128 prompt tokens,
  63 generated, context 512, in the control's actual band. Record every trial, TTFT, decode tok/s and
  decode NPU ms/token. Promote only if the same report clears both published cells with margins larger
  than trial spread, retaining the RKLLM comparison. Otherwise report the column gain or unresolved
  result, leave the table source alone, and choose the next experiment from the remaining class delta.
