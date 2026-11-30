# Handoff: state and next steps

Everything below is measured; see `mistake.md` (M388–M452) for the ledger and `plan-to-parity.md` for the plan.

## Where the table stands

```
rows measured 12/12   ahead of RKLLM on both 12/12   ahead of oNPU on both 9/12
```

| row | prefill | oNPU | decode | oNPU |
| --- | --: | --: | --: | --: |
| qwen2-05b | 131.4 | 141.6 (−7.2%) | 48.84 | 48.78 (**+0.1%**, on par) |
| qwen3-06b | 173.0 | 184.8 (−6.4%) | 39.90 | 40.48 (−1.4%) |
| tinyllama | 222.2 | 235.2 (−5.5%) | 26.40 | 27.04 (−2.4%) |
| gemma4-e2b | 539.5 | 479.1 (**+12.6%**) | 11.35 | 11.37 (−0.2%) |

**qwen2-05b is on par**, not ahead: 48.84 certified against the published 48.78 (+0.13%) with a 0.4%
spread, and 48.94 on a repeat of the same tree. Three rows remain behind a published cell.

## qwen2-05b: the two wins, both banked

| fix | defect | measured |
| --- | --- | --- |
| swiglu pool | `_build` gated the pool on `rows >= THREADS`, false at decode, so its own lane-split arm was unreachable and all 2*4864 lanes ran serial on one core. Forcing it on segfaulted: the arm passed `j*4` where `sw_row_range` indexes float4 | 47.9466 → **48.6321** tok/s (−0.294 ms/step) |
| attention `nh == 3` | qwen2 is 14 heads / 2 KV heads, so the 4-way pool split gives 3 or 4 heads per call. `nh == 2` and `nh == 4` hoist the shared K widen; `nh == 3` fell to the generic branch and re-widened per head | 48.6321 → **48.8419** tok/s (−0.088 ms/step) |

Both are unconditional in the tree (`49e3d35bf`): `swiglu_native.py` has no env or flag reads and falls
back to serial only if the dispatch call fails; the `nh == 3` arm is plain C. Gates: pooled vs serial
swiglu bitwise (0 of 4864 lanes), and the **shipped** `attn.c` bitwise against the previous commit at the
real geometry `(h=14, kvh=2, D=64, tok=1)` — 0 differing lanes. Device time is 18.1 ms/token in every
arm, so both gains are host, as predicted.

## Demonstrated, not inferred

- **Reproduction exact on one cell**: `ref-qwen2/api-repro` — 48.863 tok/s against the published 48.78,
  `npu_submissions` 8152 identical. The count decomposes exactly: `max_tokens=1` → 151 and
  `max_tokens=2` → 278, so **24 submits for the whole 128-token prefill and 127 per decode token**;
  `24 + 64*127 = 8152`. That is the fingerprint.
- **Decomposition closes to 2%**: `bytes/31.3 GB/s + 20.5 us/submit` predicts each decode row's measured
  `decode_npu_ms_per_token` (qwen2 17.77 vs 18.05, qwen3 21.36 vs 21.00, tinyllama 34.90 vs 34.10).
- **The bus and the submit constant are silicon**: 20.5 µs/submit at 31.3 GB/s, fitted from the driver
  counter on three shapes (`probe_submit_cost.py`).
- **The INT8 register body is byte-identical to the reference's** (0 of 108 words, `M403`).

Full qwen2-05b class table with provenance: `results/qwen2-05b-swiglupool/DECOMPOSITION.md`.

## Open, in order

1. **tinyllama: resolved — it was the board, not the code.** A repeat at 66.5–69.3 °C reads **26.44 tok/s,
   `npu 34.4 ms/token`** (trials 26.4387 / 26.5632 / 25.8387), matching the 26.40 cell. The 24.83 reading was taken
   at **71.2 °C**, outside its 68–70 band, and device time degrades with temperature: 34.2 at 68.4 °C, 35.0 at 69.3,
   36.6 at 71.2 — about 0.5 ms/token per °C above 68. Not banked either way; the cell stands.
2. **The reference column is still not measured per kernel.** The only reference per-kernel numbers are
   its own counter (`ref-qwen2/kernel-profile.md`), whose totals do not reconcile (22.63 tok/s against a
   64-token run implies 341 ms/token), so quoting them per kernel would be worse than saying nothing.
   Measure the reference with a sampler instead: `py-spy record -f speedscope` (no root needed on this
   kernel — `ptrace_scope` is absent), then aggregate by function.
3. **qwen3-06b**: 0.36 ms/token short, decomposition done
   (`results/qwen3-06b-decomp/DECOMPOSITION.md`). Host is 4.06 ms: attention **1.431** (45%, 51.1 us/call on the
   already-hoisted `nh == 2` arm — so the second qwen2 defect class does not exist here), elementwise 0.737,
   in-call 0.710, swiglu 0.136 (already pooled at 4.9 us), argmax 0.130 — and **0.87 ms outside the measured
   segments**, which is larger than the gap and has to be attributed before attention is called the lever.
4. **gemma4-e2b prefill**: 60.4 ms short (539.5 vs 479.1); attention at m=128 runs at 46% of the fp32
   peak and the vendor refuses int8×int4 (`rknn_matmul_create ret=-5`).
5. **deepseekocr-3b decode segfault: NAMED.** Hook `tinygrad/engine/realize.py:exec_kernel` (the per-call level) and print the
   kernel name: 690 calls, and the last before SIGSEGV is **`rockchip_logits_argmax_6_129280`**, immediately after
   `rockchip_linear_1_129280_1280` (lm_head). `CapturedJit.__call__` enters and never exits, which localises the fault inside
   `run_linear`'s loop; wrapping `run_linear` itself from either namespace prints nothing, which is why M472/M473 came back empty.
   The row has no post-fix number until this kernel is fixed or excluded. Original note follows.
5b. **deepseekocr-3b decode segfault.** Localised: prefill completes, decode faults on the first execution
   of the captured graph, inside the 18-kernel set keyed `CACHE MISS 09da276e` (`M448`). Later narrowed to
   the bench's `--embd` input path: a token-id harness runs 4 decode steps clean while
   `bench_replay_c --prompt 1 --gen 2` faults (`M449`). Neither shipped dumper survives
   (`dump_decode_kernels.py` refuses the checkpoint; `census_model --phase decode` dies before printing),
   so the next instrument is a flushing per-kernel print hook.
6. **12-row verification as a set** has not been done since the `FORCE_MROWS64`/`_wdma` fixes.

## Measurement discipline this session paid for

- **A/B with the harness that produced the cell** (`M450`): `bench_llm.py` is the non-replay path, host
  ~33 ms/token against 2.7 on `bench_replay_c.py`, so it swamped a 0.4 ms effect and produced a false
  refutation of a change worth 1.4%.
- **For any kernel under ~100 µs, only the in-model site counters are a measurement** (`M451`); a
  standalone `custom_kernel` harness read 1336 µs/call for a 23 µs kernel.
- **An isolated harness at 0.03 ms resolution cannot see a sub-10% effect** (`M452`): it read the attention
  hoist as `1.00x` while the certified bench measured +0.43%.
- A refuted experiment must be **reverted**, not annotated. `True` with a verdict comment reads as shipped.
- Bisect by observation (which phase, which caller, which kernel set) before bisecting by mechanism.


## Latest state (after the flag-registry dig)

```
rows measured 12/12   ahead of RKLLM 12/12   ahead of oNPU 10/12
on par      qwen2-05b 48.84/48.78 · qwen3-06b 40.62/40.48 (PPL ratio 0.9599)
behind      tinyllama 26.75/27.04 (-1.1%) · gemma4 539.5 vs 461.72 LIVE (+16.9%)
unverified  deepseekocr-3b - two crash sites, pre-fix cell only
```

Reproduction is exact for 2 of 12 cells (8152 and 7700 submits). gemma4's published cell does **not** reproduce (the live
engine is 3.6% faster on prefill), so its target is the live **461.72 ms**, not 479.08.

What the registry dig established (`onpu_profiles.py`, `M491`-`M493`):

| finding | consequence |
| --- | --- |
| gemma4 runs on 43 env vars: `sdk_gelu_prefill`, `wide_tile_pack`, `share_projection_weights`, `tile_columns 24576`, `ONPU_ASYNC_IRQ_WAKE=1`, `ONPU_DECODE_HOST_WFE=1` | our tree implements **none** of these (`M492`) - the 77.8 ms is a port, not a setting |
| dsocr runs `npu_experts` over `ONPU_NPU_DOMAINS=3`, 3 GB domain bytes, SDK prefill **off** | its expert path is an NPU-domain architecture, not the grouped-INT8 CPU candidate |
| the gemma4 implementation history is in **opencode** (`share_projection_weights` 2182 rows), not codex (0) | query both stores by mechanism name before saying a diff is absent (`M493`) |
| those opencode rows hold configuration/placement (`fused_gelu_sdk_prefill_blocks: 35`, `shared_projection_layers: 115`, `packed_weight_bytes: 2293235712`) | they size and target a port; they do not contain the patch |

Landed this session: qwen2-05b 47.9466 -> 48.8419, qwen3-06b 40.3814 -> 40.6171, tinyllama 26.40 -> 26.75. Dead code left in
place and harmless: `qz_row_n_pack` + `SDK_PREFILL_PACK = False` in `npu_linear.py` (off path unchanged, smoke green).

Next: implement gemma4's `wide_tile_pack` + `share_projection_weights` (both act on the 55-call, 175.76 ms projection family),
gate bitwise, measure against 461.72 ms; then dsocr under `gdb` so its expert path can be compared at all.
