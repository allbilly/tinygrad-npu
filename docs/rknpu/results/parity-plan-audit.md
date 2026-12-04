# Published-cell plan review

Scope: the plan at `3d375baf4`, the `SRC` selections in `extra/rockchip/pinned_table.py`, and
the oNPU W8A8 table in `~/oNPU/benchmark.md` (rows 938, 949, 953). No hardware run.

| Priority | Finding in the old plan or handoff | Evidence used for the revised plan |
| -------- | ---------------------------------- | ---------------------------------- |
| High | The plan opened with 9/12. The table selects reports per model, not a single sweep of the current tree. | Running `pinned_table.py` gives 10/12 against both published columns with those selections. This is not a current-tree certificate. |
| High | The handoff switched Gemma4's prefill goal to the live API result. Its local decode control also used a shorter workload. | `cert-mrowsoff-gemma4b/report.json`: 128/4, 4+3. `onpu-gemma4-live/summary.txt`: 128/64. Use the published cells for acceptance and run a matched full-length control. |
| High | TinyLlama's work order used a pre-hoist result. | The selected `tinyllama-hoist8-r5/report.json` has five measured trials. Their median is 26.7479 tok/s; prefill already clears the target. |
| High | The historical DeepSeekOCR score and the current crash describe different launch paths. | `dsocr-split-clean2/report.json` names the specialized launcher and records 79.5–83.2 °C. `dsocr-gdb/gdb.log` has a worker SIGSEGV without a symbolized fault site. Neither establishes current full-request correctness. |
| Medium | The local projection-family wall was treated as device cost and as evidence for duplicated uploads. | `gemma4-prefill-sites/run.log` reports fused wall; the archive's `rockchip_gelu_ffn.py` shares the allocation among down-projection consumers. There is no measured saving yet. |
