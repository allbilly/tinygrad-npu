# The 210.58 ms prefill gap: what is left, and the one large item that has not been tried

Baseline **1,410.58 ms** (`threadsplit/fix-rows-3plus3/report.json`, trials 1410.58 / 1412.68 /
1410.53, `complete: true`). Target **1,200 ms**, gap **210.58 ms**. Reference
**1,199.94 ms** kernel sum inside a 1,205.70 ms wall (`ref-phase2/report.json`,
`native_execution.prefill.profile`). RKLLM is 2,068.88 ms for the same prompt, so both trees are
well ahead of it and the whole gap is ours against the reference.

Every number below is either **measured** (artifact named) or **modelled** from measured
parameters (derivation shown). Nothing here was run: another process owns the NPU.

## 1. The gap, by row

| item | ours ms | ref ms | delta | recoverable | mechanism |
| --- | --: | --: | --: | --- | --- |
| NPU submit (device, `rknpu_submit_ioctl`) | 423.5 | 428.0 | −4.5 | **no** | same blocking submit, `fence_fd=-1`; per-row device work is at parity |
| host quantise + payload header zeroing | 49.2 | 16.49 | +32.7 | **no** (see §2) | ref threads it (4 pthreads), ours does not; both are NEON |
| host dequantise | 106.7 | 28.90 | +77.8 | **45.5 ms**, by deleting elements | same element count both sides (166 M); the saving is the FFN tail (§3), *not* a faster loop |
| host cache syncs (`sync_mem` TO/FROM) | 23.8 | — (ref pays 35.4 in copies) | — | no | one TO + one FROM per submit |
| outside every kernel (`exec_kernel` re-resolution) | 150.45 | 5.76 | +144.7 | yes, already scoped | Python re-resolution, 1,006 programs; ceiling 1,260.13 |
| GDN scan | 180.1 | 177.4 | +2.7 | no | same kernel, at parity |
| elementwise `E_*` | 373.2 | 366.8 | +6.4 | no | ahead of the reference |
| reduce `r_*` | 79.2 | 68.7 | +10.5 | not attributed | names do not line up 1:1 (`r_128_640_4` 20.4 vs ref `E_128_640_4` 8.29, 2.5x; ref `r_128_32_32_4` 16.69 has no `r_` counterpart here) |
| attention | 31.4 | 19.2 | +12.2 | no mechanism shown | 8 calls, GQA over the 8 full-attention layers |

Sources: device 423.5 / dequant 106.7 / syncs 23.8 / quantise 49.2 from
`threadsplit/ioctlprobe/run.log` (355 calls, one prefill); residual 150.45 from
`prof-fixed/report.json` (median of 4 ABBA trials); kernel rows from `prof-fixed/report.json`
`top_by_name` and `progcost/trace.jsonl`; reference rows from `ref-phase2/report.json`.

The rows sum to 1,417.6, 7.0 ms above the uninstrumented 1,410.58, because they come from two
runs (the ioctl probe on the 1,402.60 tree, `prof-fixed` on this one) plus the probe's own
`clock_gettime` calls. Do not read the sum as a wall.

## 2. Why their quantise is 0.066 ms/call and their dequantise 0.119 (ours 0.14 / 0.30)

**First, the per-call framing is misleading and I am not going to use it.** Both sides dequantise
the same number of elements — ours 166.3 M over 355 calls (468 k/call), theirs 166.1 M over 243
calls (683 k/call) — so per call they do **1.46x more work** and still finish 2.5x sooner. The
honest metric is per element:

| | elements | ms | ns/element | bytes moved | effective BW |
| --- | --: | --: | --: | --: | --: |
| ours dequantise | 166.3 M | 106.7 | **0.642** | 1.33 GB | 12.5 GB/s |
| ref dequantise | 166.1 M | 28.90 | **0.174** | 1.33 GB | 46 GB/s |

So it is not element count, not dtype (both int32 → fp32), and not fusion (both are a standalone
loop over the output). It is **three mechanical differences in the generated C**:

| mechanism | reference | ours |
| --- | --- | --- |
| vector width, dequantise | `float4`/`int4`, `*(float4*)(dest+c)=(value*(float4)a)*(*(const float4*)(scales+c))` — `~/tinygrad/tinygrad/llm/kernels/rockchip_int8.py:195-197`, `:206-210` | scalar `for (int j...) dst[j] = (float)src[j] * a * w_scale[...]` — `extra/rockchip/kernels/npu/npu_linear.py:432-438`, `:487-490` |
| threads, dequantise | `parallel = rows*columns>=131072`, 3 `pthread_create` + main = 4-way, `rockchip_int8.py:212-223` | none; an optional pool split exists but is off (`PARALLEL_DEQUANT = False`, `npu_linear.py:420`, emitter `:495-526`) |
| threads, quantise | `parallel = rows*depth>=32768`, 4-way, `rockchip_int8.py:76`, `:82-87` | none; the NEON row loop is already vectorised and bit-exact (`npu_linear.py:340-410`, `vcvtnq_s32_f32` at `:375-382`) but runs on one core inside the fused C function (`:478-481`) |

The quantise gap is consistent with threading, which is the only mechanism visible in the
reference's source that we lack (`rockchip_int8.py:76-87`); the per-element ratio cannot be
computed because the profile publishes no per-call sizes, so 2.1x per call is the most that can be
claimed. Our own 0.393 ns/element on one core is what a 4-wide NEON loop should give, which says
we are not leaving vector width on the table there.

Two things follow, and they conflict:

1. The reference's 3.7x on the dequantise is exactly what `float4 + 4 pthreads` should buy, and
   both are visible in its source at the lines above.
2. Both of those levers are on the dead list for this tree: parallel dequantise at 0.9998x
   (`ab_fused_host.py`, 3 ABBA rounds) and NEON dequantise at 3.103 → 3.093 ms.

I am **not** proposing either — the brief excludes them — but their status should be recorded as
*unproven* rather than *refuted*, because neither experiment could have detected the mechanism it
was testing:

- `ab_fused_host.py:80-85` sets `NL.PARALLEL_DEQUANT` and drops the program/plan caches, but the
  emitted arm falls back to the serial loops whenever `rk_run` returns non-zero
  (`npu_linear.py:497-526`). A silent fallback and a thread-neutral tail produce the **same**
  measurement, and 0.9998x with a 0.8% spread is the signature of a no-op arm. The compare doc
  already says timing was the discriminator; timing cannot discriminate here.
- The NEON test measured 3.103 ms for one call, while the in-model dequantise of the same shape
  is ~1.5 ms (0.642 ns x 1.18 M elements). The harness was ~2x slower than the thing it claimed
  to model — cache-cold buffers, not the in-model tail, which is the exact error AGENTS.md warns
  about.

That is a caveat, not a plan. If someone re-opens it, the measurement must be the ioctlprobe's
per-phase `clock_gettime` (which already separates `dequant` from `submit`), not a wall-clock A/B,
and it would be worth up to 60 ms. **It would also change the ranking below.** Until then the only
route that does not depend on those two levers is to delete elements, which is §3.

## 3. The largest recoverable item: the FFN tail is materialised three times

This is the one place where our tree has no counterpart to a single reference kernel, and the only
place where a matmul output is fully materialised in fp32, re-read, and re-quantised.

### What we do, per layer, per 128 prompt rows

| step | program | elements | measured cost |
| --- | --- | --: | --: |
| gate Linear dequantise (inside the fused call) | `rockchip_linear_64_9216_2560` | 1.180 M | 0.757 ms |
| up Linear dequantise (inside the fused call) | `rockchip_linear_64_9216_2560` | 1.180 M | 0.757 ms |
| `silu(gate)*up` as a separate fp32 pass | `E_393216_3` | 1.180 M | 1.122 ms |
| down payload quantise (inside the fused call) | `rockchip_linear_64_2560_4096` x2 + `128_2560_1024` | 1.180 M | 0.463 ms |
| **total** | | | **3.099 ms** |

x 32 layers = **99.2 ms**. The per-element rates are the ones measured in §2 (0.642 ns dequantise,
0.393 ns quantise) and `E_393216_3` is measured directly at 35.9 ms / 32 calls in
`prof-fixed/report.json`.

Why 128 rows and not 64: the two `64_9216_2560` calls per layer are the `m_rows == 2*m` merged
plan (`npu_linear.py:708-709`, `:841-842`), and `E_393216_3` consumes 1,179,648 = 128 x 9216
elements from **each** of its two inputs (`docs/rknpu/results/current-kernels/E_393216_3.c:52-54`,
three interleaved stores per iteration over 393,216 iterations). The comment at
`npu_linear.py:417-418` says 589,824 per call; that is the half-plan and it understates the tail
by 2x.

Traffic, per layer: dequantise reads 9.44 MB of int32 and writes 9.44 MB of fp32; `E_393216_3`
reads those 9.44 MB and writes 4.72 MB; the down quantise reads 4.72 MB and writes 1.18 MB.
**39.0 MB per layer, 1.25 GB per prefill, 11.6 GB/s effective.**

### What the reference does

One kernel, `CPU:rockchip_int8_swiglu_pack`, 32 calls, **53.70 ms, 1.678 ms/call**
(`ref-phase2/report.json`). It reads the *raw int32 planes* of both gate and up, applies the
activation and weight scales, computes `silu(gate)*up` in `float4`, takes the row max and writes
the quantised down payload directly:

- `~/tinygrad/tinygrad/llm/kernels/rockchip_gelu_ffn.py:300-304` — `project()` dequantises an
  `int4` straight into `float4`, there is no fp32 plane on disk;
- `:312-316` — `g=project(...)`, `u=project(...,c+hidden)`, activation, running max;
- `:331-345` — row loop, `scale=largest/127`, `rockchip_quantize_vector` into the payload;
- `:288-290` — the name is selected as `rockchip_int8_swiglu_pack` for `silu`;
- `:556-560` — `pack_swiglu_projection(raw, sa, sw, tiles, capacity, self.down.depth, depths, ...)`
  with `depths=tuple(part.depth for part in parts)` = `(4096, 4096, 1024)` for a 9216-wide FFN;
- `:402` — `_pack_projection`'s own bound is `512<=hidden<=12288`, so 9216 is inside it;
- `:352-366` — `parallel=rows>=16` and 3 `pthread_create` + main.

**Two traps.** (a) `ffn_pack`'s `512<=depth<=4096` bound (`rockchip_int8.py:656`) does **not**
mean the packed path cannot serve the 4B — that is the single-depth variant; the measured run used
the tiled `_pack_projection`, whose `hidden` bound is 12288 (`rockchip_gelu_ffn.py:402`). The note
at `ref-tinygrad-extract.md:561` ("9216 rejected — confirms packed path cannot serve 4B") is wrong
and would block this work. (b) The extracted reference copy in
`docs/rknpu/results/ref-kernels-all/py/` is **not** the llm kernel: that file is
`tinygrad/runtime/support/rockchip_int8.py` (sha256 `a1c6510c168f5d08`, 9,308 B), while
`tinygrad/llm/kernels/rockchip_int8.py` (44,403 B) is missing from the import
(`rea-import.json` `inventory_state: "partial"`, 77 files, two same-named files flattened). Rows
6 / 12 / 21 of `ALL-49-KERNELS.md` are only traceable in the archive tree.

### The saving

| | ms | note |
| --- | --: | --- |
| our tail, 32 layers | 99.2 | 3.099 ms/layer, measured parts |
| reference pack, 32 layers | 53.7 | measured, 53.70 / 32 calls |
| **net at the reference's own rate** | **45.5** | what this item is worth |
| our pack at the traffic floor (11.1 MB/layer at 12.7 GB/s) | 28.0 | floor only; ignores the exp, divide and quantise |

A realistic landing is a pack at 40-54 ms, i.e. a saving of **45-59 ms**; the reference's own
53.7 sits in the middle of that. Byte ratio: 39.0 MB → 11.1 MB per layer, 3.5x less traffic.

### Implementation, at file and line

Design choice that keeps risk low: **keep the three GEMMs exactly as they are** (two gate/up
submits, three down K tiles) and replace only the CPU tail. This is deliberately *not*
`fuse_linears`' gate/up GEMM concat, which is measured +14.7% prefill and stays behind
`if False` at `extra/rockchip/kernels/npu/npu_linear.py:977`.

1. **Raw-output mode for the fused Linear.** `_FusedKey` gains a `raw_out: bool`
   (`npu_linear.py:311-337`), included in the plan key (`:710-711`). In `_fused_source`, the
   quantise prelude (`:478-481`) stays, and the dequantise block (`:483-490`, `:497-526`) is
   emitted only when `raw_out` is false. `_fused_program`'s out placeholder is `dtypes.int32` in
   raw mode (`:580`). `_FusedInt8Plan.__init__` returns the plane buffer plus the payload's scale
   header instead of a fp32 Tensor (`:602-640`), and `__call__` (`:642-654`) skips the float alloc.
2. **Two plane slots, not one.** `_plane_buffer` is pooled by `(id(dev), m, n)` (`:691-699`), so
   gate and up — same geometry — would alias and the second submit would overwrite the first. Add
   a slot index to the key for raw FFN outputs (`:685`, `:693`). Same for the payload if the pack
   writes it.
3. **The pack kernel.** New emitter beside `extra/rockchip/kernels/cpu/swiglu_native.py`, which already
   reproduces `E_393216_3` bit-exactly (`swiglu.c:16-37`, the same `exp2` polynomial and the
   divide, `maxdiff 0` per its docstring) and already gates on `dims[-1]==9216`
   (`swiglu_native.py:62`). Extend that body with: `int4` load + `a_scale[row] * w_scale[col]`
   per part (`rockchip_int8.py:195-197`), per-row max, `scale/127`, and
   `qz_row`'s NEON quantise (reuse `_QZ_HELPER`, `npu_linear.py:340-410`) writing into each of the
   three existing payload buffers at `payload.dma + header`. **Do not** reuse the flat
   single-threaded loop in `swiglu.c` as-is: unthreaded it costs 4.19 ms/layer for the activation
   alone (`progcost/trace.jsonl`, `E_393216_3` 134.1 ms / 32), so the pack must spawn 3 workers
   like `rockchip_gelu_ffn.py:352-366`, or be added to `thread_split`'s kernel list.
4. **Down Linear accepts a payload.** `NPULinear.__call__` calls
   `packed_matmul_int8_fused(dense, weight, scales, w2, ...)` at `npu_linear.py:861`; add a variant
   that takes `(payload, a_scale)` and passes `payload_offset` through, mirroring
   `raw_int8_matmul(..., payload_offset=...)` at `rockchip_int8.py:258-272`. The three K-tile plans
   already address `payload.dma + header`, so nothing in `int8_task_plan` changes.
5. **Wiring.** A `fuse_ffn_tail(model)` in the style of `fuse_linears` (`:924-987`), matching a
   node with `ffn_gate`, `ffn_up`, `ffn_down`, asserting both have `bias is None` (the pack has no
   bias term; `NPULinear.__call__` adds it after the matmul today, `npu_linear.py:874`).

Gates, in order: (a) bitwise payload equality against the current three-kernel chain on one fixed
layer — this is achievable because `swiglu.c` is already bit-exact vs `E_393216_3` and `qz_row` is
bit-exact vs the scalar quantiser (`npu_linear.py:345-352`), so identical fp32 values give
identical codes; (b) `logits_sha256_16` against `results/parity/nosplit`; (c) 3+3 at
`--prompt 128 --gen 64 --warmups 3 --runs 3`, and if the pack threads itself, an ABBA with the
cache drops that `ab_fused_host.py` does for the arms.

## 4. Ranked plan

| rank | item | ms | status | cost |
| --: | --- | --: | --- | --- |
| 1 | **FFN tail fusion** (§3) | **45** (45-59) | new; no counterpart kernel in our tree | medium: ~150 lines of emitter + raw-output plumbing in `npu_linear.py` |
| 2 | executor re-resolution (the 150.45 residual) | 135-150 | already scoped, ceiling 1,260.13, **not re-proposed here** | large: parameterised segmented replay; `replay_min.py` blocked on PYTHON-device calls |
| 3 | `r_128_640_4` (20.4) vs ref `E_128_640_4` (8.29) | ≤12 | **unexplained 2.5x on one name-matched pair**; not a threading signature, both run serial at 81,920 elements | low, but no mechanism yet — do not count it |

Ranking by size alone, item 2 wins. It is ranked second because it is already specified and
because a perfect replay still lands at 1,260.13, so the *decision* the tree faces is whether item
1 also lands.

## 5. Verdict

1. **The largest recoverable item that is not on the dead list is the FFN tail, worth 45 ms
   (45-59).** The reference has one kernel for it (`rockchip_int8_swiglu_pack`, 53.70 ms / 32
   calls); we have three passes and 3.5x the traffic (99.2 ms). It is the only place in the model
   where a matmul output is written to fp32, re-read and re-quantised, and it accounts for
   **45.4% of every dequantise element in the prefill**.
2. **The dequantise gap is not a kernel-speed problem in this tree.** Same element count on both
   sides (166.3 M vs 166.1 M), 3.7x per-element difference, and the two mechanisms that would
   close it are excluded. Only deleting elements is left, and §3 is where they are.
3. **1,200 ms does not fall on measured evidence.**
   `1,410.58 − 150.45 (full residual) − 45.5 = 1,214.7`, **14.7 ms short**;
   with the residual's addressable 135.5, `1,229.6`, **29.6 ms short**. To close it the pack would
   have to run at **39.0 ms** against the reference's measured 53.70 — a 27% win over the kernel we
   would be porting — and, in the realistic case, at 24.2 ms, which is below the 28 ms traffic
   bound and therefore impossible.
4. So the honest target is **~1,215 ms**, or ~1,230 ms if the residual's unattributable 14.45 ms
   stays. Both are a real 13-14% over the current 1,410.58 and neither needs the NPU, the driver
   or the submit geometry. The remaining 15-30 ms would have to come from the small unattributed
   rows (rmsnorm/reduce, attention), none of which has a demonstrated mechanism today.

## Appendix: element counts behind §2 and §3

Dequantise elements, from the named shapes and call counts in `progcost/trace.jsonl`, each call
128 rows (`m_rows == 2*m`) except the n=32 quads:

| shape | calls | elements/call | total M |
| --- | --: | --: | --: |
| `64_9216_2560` (gate+up) | 64 | 1,179,648 | 75.5 |
| `64_2560_4096` (o_proj + 2 down tiles) | 96 | 327,680 | 31.5 |
| `64_8192_2560` | 24 | 1,048,576 | 25.2 |
| `64_4096_2560` | 24 | 524,288 | 12.6 |
| `64_10240_2560` | 8 | 1,310,720 | 10.5 |
| `128_2560_1024` (down K tail) | 32 | 327,680 | 10.5 |
| `64_32_2560` | 96 | 2,048 | 0.2 |
| `1_24576_2560`, `1_2560_2560` | 11 | — | 0.25 |
| **total** | **355** | | **166.3** |

Quantise elements (rows x k per call): 125.3 M, dominated by `64_2560_4096` (50.3 M) and the
n=32 quads (31.5 M — a full 128x2560 quantise for a 32-column output, 25% of all quantise work).
That second one is a separate, smaller item and it is submit-geometry work, which is excluded.
