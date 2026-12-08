# Model port provenance

Who produced each of the nine newly supported models, from which reference tree, and where
the result is verified. Paths are as of 2026-12-07; the reference and destination trees have
since been folded into `/home/orangepi/tinygrad`.

## Source of the drafts

One read-only tree serves all nine ports. Every `.audit/port-*` report cites it, and
`99cc2ffe2` appears 21 times across the drafts:

```text
/home/orangepi/tinygrad   branch oNPU   HEAD 99cc2ffe2   date 2026-11-12
working tree dirty: 114 porcelain entries
```

The dirty state matters: the named source is the commit, but the on-disk tree carries
uncommitted work, so a citation must say "commit `99cc2ffe2`, working tree dirty".

The `~/tg-*` worktrees are not model sources. They carry the same reference file set and
were used for NPU and kernel staging. The only one cited anywhere is
`tg-qwen35-pack-signature-fix`, and only for a CPU `argmax_native` kernel copied into the
MiniCPM3 draft extract.

`extra/rockchip/convert_telechat2.py` exists in the reference and in 37 reference-derived
trees. Its presence is not a model signal: TeleChat2 has no `model.py` branch
(`grep -c telechat` is 0) and loads through the generic path.

## Per-model table

| model | draft | reference | landing commit | verification artifact |
| --- | --- | --- | --- | --- |
| ChatGLM3 6B | `.audit/port-chatglm3/` | `tinygrad@99cc2ffe2` | `4d30aeeb1` | `.audit/chatglm3-npu/report.json`, real-tokenizer ID check |
| TeleChat2 3B | `.audit/port-telechat2/` | `tinygrad@99cc2ffe2` | `914f5d333` | `.audit/telechat2-npu/report.json` |
| Gemma3n 2B | `.audit/port-gemma3n/` | `tinygrad@99cc2ffe2` | `92de0c644` | `.audit/gemma3n-npu/report.json` |
| Spark-X2.5 1.7B | `.audit/port-spark25/` | `tinygrad@99cc2ffe2` | `b54fd6e2c` | `.audit/spark25-npu32/report.json` |
| LFM2.5 450M | `.audit/port-lfm25/` | `tinygrad@99cc2ffe2` | `a322d5dde` | `.audit/lfm25-npu/report.json` |
| InternLM2 1.8B | `.audit/port-minicpm4-internlm2/` | `tinygrad@99cc2ffe2` | `4016c7e4b` | `.audit/internlm2-npu/report.json` |
| MiniCPM4 0.5B | `.audit/port-minicpm4-internlm2/` | `tinygrad@99cc2ffe2` | `144fcaa6b` | `.audit/minicpm4-npu/report.json` |
| MiniCPM3 4B | `.audit/port-minicpm3/` | `tinygrad@99cc2ffe2` | `13045ebbd`, `3ca30587b` | CPU load + shape check (NPU pending clock pin) |
| RWKV7 1.5B | `.audit/port-rwkv7/` | `tinygrad@99cc2ffe2` | `823c139f8` | `.audit/rwkv7-cpu2/report.json` (CPU, real tokenizer; NPU pending clock pin) |

## History: opencode

Child subagent sessions under parent `ses_e173ec309ffekqNKkwWJflq7XK`; `opencode session list`
returns only top-level sessions and none name these models. Exports are unsanitized under
`.audit/history/opencode/`.

| model | session | date | what it established |
| --- | --- | --- | --- |
| ChatGLM3 6B | `ses_db479b3bcffeu73yYiiCPyTG2K` | 2026-12-06 | draft `chatglm.py` + model.py hunks; 7 passed, 2 skipped on CPU |
| ChatGLM3 6B | `ses_db0f48a7bffeJ7obC53Dsrzcej` | 2026-12-07 | tokenizer `chatglm-spm` was missing; report claim corrected |
| TeleChat2 3B | `ses_db47bf3edffePfHkx6qwBWKEUg` | 2026-12-06 | 24 `ffn_down.bias` tensors dropped; draft + CPU load |
| Gemma3n 2B | `ses_db479b3bcffeu73yYiiCPyTG2K` | 2026-12-06 | draft `gemma3n.py`, synthetic gate |
| Gemma3n 2B | `ses_db44030c4ffeYH6C1u6UhW3bNb` | 2026-12-06 | real E2B checkpoint CPU load and coherent decode |
| Spark-X2.5 | `ses_db479b3bbffeHKHl9AtR6enjla` | 2026-12-06 | Spark left empty in that batch |
| Spark-X2.5 | `ses_db44030c4ffdzIEKlke65qUw43` | 2026-12-06 | patch confirmed by HF config; no trustworthy baseline on host |
| LFM2.5 | `ses_db479b3bbffeHKHl9AtR6enjla` | 2026-12-06 | `ShortConvBlock` matched a numpy teacher to 5.6e-07 |
| InternLM2, MiniCPM4 | `ses_db47bf3efffeT0K75Mdse42E17` | 2026-12-06 | scalings 12.0 / 0.28577 / 4.0, 32 factors; CPU continuations |
| MiniCPM3 | `ses_db479b3bcffdJINcRZKPa2Nvrk` | 2026-12-06 | 7-hunk draft, self-contained |
| RWKV7 | `ses_db479b3bcffdJINcRZKPa2Nvrk` | 2026-12-06 | 8-hunk draft plus `rwkv.py`; not self-contained |
| MiniCPM4, MiniCPM3, RWKV7 | `ses_db0ba1384f...`, `ses_db0b9e924f...`, `ses_db0b9e928f...` | 2026-12-07 | this session's NPU results and analyses |
| cross-cut | `ses_db44030c4ffcF4KvjnmPvZd1yc` | 2026-12-06 | rwkv7/minicpm3/lfm25 pairwise exclusive |
| cross-cut | `ses_db0f48a77ffeMP5NBjBTs3gWX4` | 2026-12-07 | apply-check at HEAD: Spark failed, eight clean |
| cross-cut | `ses_db09dd325ffe7ojE7HM4DpR5Hc` | 2026-12-07 | canonical reference per model |

No NPU token rate or TTFT exists for any of the nine from this port. The only NPU attempts
are MiniCPM4 (degenerate, fixed later) and RWKV7 (codegen failure); both are negative runs
with no speed figure. The MiniCPM4 "130.067 ms / 57.558 tok/s" figure belongs to a historical
Nov-1 API cohort whose manifest is missing, not to this port.

## History: codex

Codex activity stops at 2026-11-15, so it covers the **original oNPU-tree ports (21-23 Oct
2026)**, not the December rework in this checkout. Sources: 1,407 `rollout-*.jsonl` files in
`~/.codex/sessions` (12 GB), 27 `.zstd` files in `~/.dsh/sessions`, and the curated export
`/home/orangepi/tinygrad/codex-session-01a14a74-51aa-7872-94b0-1728db28547c_fastonpu.md`
(the same file, md5-identical, in 22 worktrees).

| model | what the log established | date |
| --- | --- | --- |
| ChatGLM3 | `tinygrad/llm/chatglm.py` added; packed QKV and biased partial rotary; tokenizer vs 72 official cases; real checkpoint passes | 2026-10-22 |
| TeleChat2 | conversion test added; later six-run row `ttft 6211.9 ms, decode 3.00 tok/s` | 2026-10-22 |
| Gemma3n | `gemma3n.py` added (AltUp, per-layer inputs); 65 tests; `decode 8.57 tok/s` | 2026-10-22/23 |
| Spark-X2.5 | head-wise gate matches float64; `ttft 2407.4 ms, decode 9.10 tok/s` | 2026-10-23 |
| LFM2.5 | ShortConv block added and verified; `ttft 274.5 ms, decode 54.25 tok/s` | 2026-10-21/23 |
| InternLM2 | RoPE inverse-permutation loader fix; `ttft 804.0 ms, decode 14.09 tok/s` | 2026-10-21/23 |
| MiniCPM4 | scales + LongRoPE + Q/K layout; tokenizer vs 80 cases; `decode 42.73 tok/s` | 2026-10-21/23 |
| MiniCPM3 | shared scaling/LongRoPE; MLA loader "unqualified" at first, 4 stable runs later | 2026-10-21/25 |
| RWKV7 | `rwkv.py` added; CPU/OpenCL passes; `ttft 15275.5 ms, decode 9.11 tok/s`, quality unqualified | 2026-10-21/23 |

Those numbers are intermediate historical rows from the reference tree, not the final
`~/oNPU/table.md` values, and they disagree with it by cohorts (TeleChat2 3.00 versus 10.18
tok/s, Spark 9.10 versus 15.61). Cite `table.md` for the reference and treat the codex rows
as history.

## Parity status

The six local rows on the mainline rocket driver are in `../models.md`; the 12-model host baseline
is `../npu-gemm-baseline.md`. The 2026-12-07 reboot note is history: the NPU has run continuously
since, and the clock is now the `rocket_npu_clk_hz` module parameter. The reference rows in
`~/oNPU/table.md` remain the vendor-side comparison.

## Coverage gaps

- No Codex log covers any landing commit in this checkout; those post-date all Codex activity.
- The curated Codex export exists in 22 worktrees as two md5-identical files; the `fastonpu`
  copy is a superset of the older one.
- `/tmp` paths quoted by the logs (`/tmp/telechat2-api.json`, `/tmp/prepare_internlm_runtime.py`)
  are gone.
- MiniCPM3's MLA loader was called "unqualified" on 2026-10-21 and "4 stable" on 2026-10-25;
  the December port is the first one in this tree.

## Worktree inventory (compact)

| tree | role |
| --- | --- |
| `/home/orangepi/tinygrad` (`oNPU`, `99cc2ffe2`) | canonical reference for all nine |
| `/home/orangepi/pr/tinygrad` (`rkllm-clean2`) | destination |
| `~/tg-t2a` | TeleChat2 converter copy, no model branch |
| `~/tg-minicpm3-*`, `~/tg-minicpm4-*` | MiniCPM staging, same reference file set |
| `~/tg-qwen35-pack-signature-fix` | cited once for a CPU argmax kernel |
| `~/tg-exp*`, `~/tg-debug-*`, `~/tg-decode-all`, `~/tg-npu-minicpm` | experiments, not repositories |
| `~/tinygrad-release-rk3588-20261115` | release worktree, not cited |
| `~/pr/tinygrad-ane`, `~/oNPU` | unrelated (ANE backend, RKLLM SDK) |
