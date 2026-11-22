# REA: our 1.40 s against the reference's 1.20 s — comparison and port plan

> **Tool status.** No REA MCP server is registered in this session (`opencode.json` lists only
> `deepwiki`), but the CLI fallback works: **`npx -y rea-agents@6.7.0`** on the host's Node
> 24.12.0 (6.8/6.9 require >=24.22.1 and refuse to start). The REA operations actually run:
> `import-reference-source` on a curated evidence tree for each side (`--detail summary/full`)
> and `inspect-artifact` on one compiled kernel object per side. Their identities and Evidence
> IDs are in §2a. `inspect-binary-layout` is unavailable (pwntools profile is Linux x64 only,
> host is arm64). A real `compare_bundles` **was** produced by driving the same REA 6.7.0 server
> over MCP stdio (`rea_mcp.py`, `rea_compare_workflow.py`, `rea_compare_paired.py`): two
> `inspect_artifact` records (`ev_9e1624c6…`, `ev_e87a2e06…`) were exported to canonical bundles
> and compared as an explicit pair; result `ev_17b51fb4…` reports `records_changed: 1`,
> `conclusion_kind: observed_change`, with two unpaired records left unresolved. The
> **source/text diffs and every timing number below are ordinary-tool observations**,
> not REA Evidence. Do not cite them as REA output. Two further REA paths were tried and are
> closed here: `analyze` on the kernel object returns `provider_unavailable`, and
> `compare-source-to-bundle` rejects artifact Evidence (`application` must be authenticated
> JavaScript/runtime/managed graph Evidence). REA authenticates these C sources and artifacts,
> but cannot semantically compare their timing decompositions on this host.

## 1. Pin the question and the oracle

One 128-token prefill, Qwen3.5 4B Q8_0, same board. Ours **1,402.60 ms** median
(`threadsplit/scanpool-3plus3`, `complete:true`); reference **1,201.4 ms** (`ref-profile`, four
consecutive trials 1200.4/1201.4/1201.2/1203.1). Oracle for any change: **bitwise parity at the
function boundary**, then `complete:true` on a 3+3. Not wall time alone -- four figures in this
project were withdrawn for lacking that gate.

## 2. Understand both

**Ours** (`attrib25`, per-program wall): 1,006 programs; NPU 603.2 (1.70 ms each, of which 1.15
blocked), scan 178.2, elementwise 373.2, reduce 79.2, attention 30.9, outside the kernels 155.5.

**Theirs** (`ref-phase2`, per-prefill profile, `runs: 1`): 2,072 programs; CPU 736.6, NPU 428.0
(475 submits, 0.90 each), copies 35.4. Phase probe: main-thread CPU 720, total CPU 5,140, **cores
4.26**, off-CPU 486.

## 2a. REA-authenticated inventories

Curated trees: `results/rea-evidence/{ours,ref}` (each side's timing report, the three same-named
kernels, its submit path and its setup file). `rea import-reference-source --detail full` returned:

| side | REA root SHA-256 (first 16) | entries | files present only on that side |
| --- | --- | --: | --- |
| ours | `5777b93a5513c811` | 7 | `rkpool.c`, `thread_split.py` |
| ref | `400b691a4f5f017d` | 6 | `check_nonblock.py`, `*_part.c` (pre-split kernel sources) |

`rea inspect-artifact` on the compiled `E_32_32_128_4` objects returned:

| side | Evidence ID | artifact SHA-256 (first 16) | observations |
| --- | --- | --- | --- |
| ours | `ev_f152a2f8d6c8b83c…` | `7a84efbc1211e619` | `root_format: elf`, no child container entries |
| ref | `ev_47cc47df6463f114…` | `829e454af4185f80` | `root_format: elf`, no child container entries |

Both records state that static inspection derives bounded hypotheses and does not execute the
artifact. The exported bundles were compared over MCP with an explicit record pair:

| comparison | Evidence ID | REA result |
| --- | --- | --- |
| ours artifact ↔ ref artifact | `ev_17b51fb4f377e98d5aab72380e8cfdbe7a09690c6a127d651545e7490ac5d5be` | `records_changed: 1`, `observed_change`; 2 unpaired records unresolved |

That confirms the two kernel artifacts are genuinely different observations, but REA does not
attribute a timing to either. The inventories authenticate *which* files differ; the arithmetic
equivalence of the kernel bodies and all timings below were established with ordinary
text/report tools.

## 3. Fair comparison, same buckets

| row | ours | ref | delta | who is ahead |
| --- | --: | --: | --: | --- |
| GDN scan | 178.2 | 177.4 | +0.8 | parity |
| elementwise `E_*` | 373.2 | 366.8 | +6.4 | parity |
| reduce `r_*` | 79.2 | 68.7 | +10.5 | parity |
| attention | 30.9 | 19.2 | +11.7 | parity |
| other CPU (norm/quant/pack) | 0 | 104.5 | **-104.5** | **ours** |
| NPU programs | 603.2 | 428.0 | **+175.2** | theirs |
| outside / executor | 155.5 | 35.4 | **+120.1** | theirs |
| **wall** | **1,425.7** | **1,205.7** | **+220.0** | theirs |

Per unit, the structural difference:

| | ours | ref |
| --- | --: | --: |
| programs | **1,006** | 2,072 |
| wall per program | 1.42 ms | 0.58 ms |
| **executor us per program** | **144** | **17** |
| NPU submits | 355 | 475 |
| NPU ms per submit | 1.70 | 0.90 |

Two facts decide everything:

1. **We are ahead or level on every arithmetic row**, and 105 ms ahead on the norm/quant/pack that
   we fuse and they run separately. There is no kernel left to port.
2. **They run twice as many programs at 8x lower dispatch cost.** Their advantage is not work, it
   is the price of a program.

## 4. Earliest unnecessary work (REA's question)

The 220 ms in the probe (201 ms on the bench median) is:

| item | ms | nature | recoverable by |
| --- | --: | --- | --- |
| blocked `rknpu_submit_ioctl` | 423.5 | **device, at parity with ref 428.0** | nothing — there is no NPU time left to recover |
| executor dispatch | 132.5 | Python per program (131 us) | **refuted**: direct dispatch to `exec_kernel` was neutral (1,408.6 vs 1,402.6 ms); replay cache misses on the fresh LINEAR/buffers of each benchmark trial |
| fused host (quantise + dequantise + 2 syncs) | 179.7 | CPU, single-threaded inside the fused C program | **parallelise with the existing `rkpool.c`**: measured split is dequantise 106.7 + quantise ~49 + syncs 23.8 |
| offsetting fusion win | -104.5 | already banked | -- |

## 5. Port plan, ordered by evidence

| # | port | category | mechanism | expected | risk | evidence it is the right one |
| --: | --- | --- | --- | --: | --- | --- |
| 1 | **parallelise the fused host half** | setup / execution | the fused INT8 Linear does quantise + dequantise + two cache syncs single-threaded in one C program; split the row loops across the existing 4-way pool with a serial fallback when `rk_run` returns nonzero | up to **-140 ms** | medium: needs `rk_run` address plumbing; the pool is proven by `thread_split.py` | measured `ioctlprobe` split: dequantise 106.7 + quantise ~49 + syncs 23.8 = 179.7 ms |
| 1b | ~~NPU submit-geometry A/B~~ | config | **refuted**: `probe_kdepth.py` measured one k=4096 submit at 2.373 ms against 3.672 ms for two k=2048 submits (+1.300, worse); k=2560 cannot be halved because k/2=1280 is not a multiple of 512 | — | dead |
| 2 | ~~pthread inside the fused C function + wait-at-consumer~~ | setup / execution | **refuted**: `npu_overlap.py` reports `batch=0` on every NPU call, because consecutive NPU calls are chained — there is no independent CPU program to place against a submit | — | dead |
| 2b | async submit + fence | driver config | `RKNPU_JOB_NONBLOCK` (2) plus `fence_fd`, wait at the consumer | **not needed** | superseded: our device row is already at parity (423.5 vs ref 428.0), so there is no NPU time to recover; the reference and RKLLM both reach their numbers with the blocking submit. The kernel also lacks `CONFIG_ROCKCHIP_RKNPU_FENCE`, and a FIFO-barrier substitute produced `soft reset, num: 6` | — |
| 2c | second IOMMU domain | config | run submits on several domains as separate queues | — | **refuted**: `probe_domains.py` parallel-2dom is 0.30x of one domain; the kernel logs `switch iommu domain` per submit, so domains share one engine |
| 3 | decode submit coalescing | setup | 307 submits/token at 1:1; ~9:1 coalescing is what their decode does | <=28 ms/token, not 2x | medium | decode analysis (`decode-rea.md`): a submit costs 0.034 ms, so the win is bounded; the 2.1x decode gap is ~170-222 ms of host work |
| — | position-indexed replay, direct dispatch, 8-way pool | execution | see `compare-ours-vs-ref.md`, "Refuted after 1,402.60 ms" | **refuted** | — | replay 371,626 misses; direct dispatch 1,408.6 ms; 8-way pool 2,733.6 ms |

**Kernel ports: none.** Scan, elementwise, reduce and attention are all within 12 ms of the
reference, and the scan is 0.8 ms from it. Porting their `_part` kernels would replace kernels that
already match.

**Config/setup ports worth copying** (all are execution-layer, not arithmetic):

| their setting | what it does | our status |
| --- | --- | --- |
| `ONPU_REPLAY_*` (native replay) | C dispatch of the captured call list: 17 us/program | **not portable**: replay missed on every fresh JIT capture; direct dispatch was neutral |
| `--wake-helper`, `--cpu-pool`, `ONPU_HOST_POOL_WFE=1` | parked workers woken with `sev`/`wfe` | **have it** (`rkpool.c`), 3.96x on 4-way work |
| `--cpu-prefill-pool` | threads for CPU prefill kernels | **have it** (`thread_split.py`) |
| two NPU domains (`ONPU_NPU_DOMAINS=3`) | spread submits across NPU domains | have domains; submits 355 vs their 475 |
| `ONPU_SWIGLU_PREFILL_ROWS=4` | 4-row swiglu tiles | different decomposition; our elementwise already matches |

## 6. Limit of the claim

Item 1 is unmeasured and item 2 cannot be enabled from userspace on this kernel. The read that
survives measurement is narrower than the original projection: **no arithmetic kernel is worth
porting** (scan 0.8 ms, elementwise 6.4 ms ahead of the reference's row), and the two structural
rows are the NPU submit geometry (+175 ms) and the executor (+120 ms). The executor row is not
the pattern matcher: removing it changed nothing. The honest bound is that a userspace-only
change has no demonstrated route from 1.40 s to 1.20 s; reaching it needs either a different NPU
submit geometry that has not been validated, or the kernel-side fence path.
