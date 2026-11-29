# Handoff: state and next steps

Everything below is measured; see `mistake.md` (M388–M448) for the ledger and `plan-to-parity.md` for the plan.

## Where the table stands

```
rows measured 12/12   ahead of RKLLM on both 12/12   ahead of oNPU on both 8/12
```

| row | prefill | oNPU | decode | oNPU |
| --- | --: | --: | --: | --: |
| qwen2-05b | 133.8 | 141.6 (−5.6%) | 48.15 | 48.78 (−1.3%) |
| qwen3-06b | 173.0 | 184.8 (−6.4%) | 39.90 | 40.48 (−1.4%) |
| tinyllama | 222.2 | 235.2 (−5.5%) | 26.40 | 27.04 (−2.4%) |
| gemma4-e2b | 539.5 | 479.1 (**+12.6%**) | 11.35 | 11.37 (−0.2%) |

No row is on par. The decode cells are 1.3–2.4% short at a measured floor; gemma4's prefill is 12.6% short.

## Demonstrated, not inferred

- **Reproduction exact on one cell**: `ref-qwen2/api-repro` — 48.863 tok/s against the published 48.78,
  `npu_submissions` 8152 identical to the published 8152. That submit count is the fingerprint.
- **Decomposition closes to 2%**: `bytes/31.3 GB/s + 20.5 us/submit` predicts each decode row's measured
  `decode_npu_ms_per_token` (qwen2 17.77 vs 18.05, qwen3 21.36 vs 21.00, tinyllama 34.90 vs 34.10).
- **The bus and the submit constant are silicon**: 20.5 µs per submit at 31.3 GB/s, fitted from the driver counter on
  three shapes (`probe_submit_cost.py`); the reference runs 127 submits/token against our 97.
- **The INT8 register body is byte-identical to the reference's** (0 of 108 words, `M403`).

## Banked this session (five certified prefill improvements)

gemma4 553.0 → 539.5 · qwen2 138.8 → 133.8 (decode 47.71 → 48.15) · tinyllama 230.2 → 222.2 ·
qwen3-06b 181.2 → 173.0 · phi3 714.6 → 676.3.

Four of the five came from repairing a defect, not from making anything faster:

| defect | cost | ledger |
| --- | --- | --- |
| `FORCE_MROWS64` refuted in M384 but left `True` | 288 extra prefill tasks, 6–12 ms, four rows | M433/M434/M435 |
| `materialize_norms` on a weightless RMSNorm | gemma4 could not run at all | M400 |
| `attn.c` PV pattern re-indented | qwen3-06b and qwen3-vl-2b could not run at all | M395 |
| `_wdma` was a generator, consumed by the first row half | phi3 crashed on prefill | M436–M438 |

## Open, in order

1. **deepseekocr-3b decode segfault.** Localised: prefill completes, decode faults on the **first execution of the
   captured graph**, inside the 18-kernel set whose JIT key is `CACHE MISS 09da276e` (`M448`). Ruled out by run or
   by read: frame size, pool stacks, `F16PV`, `PVHOIST8`, my probe reference, the NPU expert path, prefill, and the
   attention body at both token counts. Next: dump the 18 kernels for that key and bisect them in halves.
   ```
   Neither shipped instrument can name it: `dump_decode_kernels.py` refuses the checkpoint (`checkpoint hash
   mismatch`, it is pinned to a recorded workload) and `census_model.py --phase decode --segs 1` dies before
   printing its table (only the `sc[MAXG][CAP]` compile warnings survive in the log). What is needed is a hook
   that prints each kernel name **as it executes and flushes**, so the last line before SIGSEGV is the faulting
   kernel - e.g. wrap the per-call site in `replay_c.Compiled.run` (or the executor's `run_linear`) with an
   unbuffered `print(name, flush=True)`, then bisect the 18-kernel set in halves.

   ```
   DEBUG=2 DEV=CPU HALF=1 JIT=1 CAPTURING=1 PARALLEL=0 .venv/bin/python extra/rockchip/bench_replay_c.py \
     --ckpt "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf" \
     --npu --prompt 1 --gen 1 --context 512 --warmups 0 --runs 1 --name ds-dbg --out docs/rknpu/results/dsocr-dbg
   ```
2. **12-row verification.** One row is known broken; the other eleven have not been re-verified as a set since the
   `FORCE_MROWS64` and `_wdma` fixes. Run prefill+decode for each and record which produce numbers.
3. **The three decode cells.** Their remaining 0.29–0.35 ms is per-call loop time across 90–113 fused calls; the call
   count is fixed by the layer dependency chain (`M411`). The only lever left is fewer calls, which needs a decision:
   batching, or chained submission, both of which change what `decode tok/s` measures.

## Measurement discipline this session paid for

- A refuted experiment must be **reverted**, not annotated. `True` with a verdict comment reads as shipped.
- Verify an ablation changed the output before believing its timing (`M397`); three arms were inert when first run.
- A numerical alarm must be checked by varying a parameter the reference *derives from the kernel* before indicting
  the kernel — two "kernel bugs" were my own references (`M397`, `M445`).
- Bisect by observation (which phase, which caller, which kernel set) before bisecting by mechanism: eight theories
  about the dsocr crash died to two commands once the phase was established.
