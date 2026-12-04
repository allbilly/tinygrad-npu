# DeepSeekOCR NPU prefill: where the ~13 s for 6 blocks could be

Scope: read-only analysis of `extra/rockchip/kernels/npu/npu_experts_prefill.py` and the code it calls.
No measurement was taken for this document. Every number below is either **arithmetic**
from the source or **quoted** from a named artifact; nothing here is a new reading.

Question: 6 of 12 blocks cost 28.2 / 22.0 / 13.3 s across three consecutive runs, steady
state ~13 s, i.e. ~2.2 s per block against a budget of ~484 ms per 6 blocks. The bench
reports `npu_ms` ~0.1 s for the whole prefill. What in the code can account for 2.2 s?

Short answer: **nothing that the emitted C loops count.** Every phase together is at most
11.4 M simple operations per projection, ~33 M per block, ~200 M per prefill — 0.07 to 0.23 s
at 1e9 simple ops/s, against ~13 s observed. The counted C work is not the candidate. The two
candidates that remain are both *outside* the counted loops and both are O(whole call), not
O(model): the three non-blocking `sync_mem` ioctls per call, and the fact that `npu_ms`
cannot observe this path at all so its 0.1 s tells us nothing about it. §5 gives the single
measurement that separates them.

---

## 1. Geometry at DeepSeekOCR's values

Shapes are fixed by `tinygrad/llm/model.py:434-436`: `ffn_gate_exps`/`ffn_up_exps` are
`(num_experts, dim, hidden_dim)` and `ffn_down_exps` is `(num_experts, hidden_dim, dim)`.
The concrete pair of shapes is given by `docs/rknpu/results/dsocr-npu/check_npu_prefill.py:4`
("gate/up 896x1280 and down 1280x896") and independently by the reduction-kernel sizes in
`docs/rknpu/results/supported-models.md:625-626` (`r_896_6_...`, i.e. 896 FF outputs, 6
experts).

| quantity | gate/up | down | source |
| --- | --: | --: | --- |
| `n` (output width of one expert) | 896 | 1280 | `check_npu_prefill.py:4` |
| `k` (model depth into the expert) | 1280 | 896 | `check_npu_prefill.py:4` |
| `padded = _int8_padded_depth(k)` | 1280 | 896 | `ops_rockchip.py:133,136-138` — both are in `_INT8_NATURAL_DEPTHS`, so **no padding** |
| `pairs = tokens * 6` | 768 | 768 | `npu_experts_prefill.py:171`, with `tokens=128` from `bench_dsocr_npu.py:58` |
| `tasks` = `SLOTS` | 66 | 66 | `npu_experts_prefill.py:41,173-174` |
| `BODY` | 108 | 108 | `npu_experts_prefill.py:42` |
| `STRIDE_WORDS` = `round_up(BODY+4,2)` | 112 | 112 | `npu_experts_prefill.py:44` |
| `header` = `round_up(pairs*4,64)` | 3072 B | 3072 B | `npu_experts_prefill.py:175` |
| `payload_size` = `header + (pairs+1)*padded` | 987,392 B | 690,176 B | `npu_experts_prefill.py:176,185` |
| `planes_bytes` = `(pairs+1)*n*4` | 2,756,096 B | 3,936,256 B | `npu_experts_prefill.py:177,186` |
| `cmd_size` | 61,440 B | 61,440 B | `_encode_task_chain`: 66×112×8 = 59,136 B, rounded up to 4 KiB → 61,440 (`ops_rockchip.py:229`) |
| `expert_bytes` = `n * padded` | 1,146,880 B | 1,146,880 B | `npu_experts_prefill.py:170` |

Note `padded == k` for both shapes, so every `k` in the C body is the model's real depth.

---

## 2. Every phase in the emitted C function, with its operation count

All line numbers are in `extra/rockchip/kernels/npu/npu_experts_prefill.py`, inside the `_source`
f-string (`:47-144`).

| # | phase | lines | operation count per call | gate/up | down | per block (g+u+d) |
| --: | --- | --- | --- | --: | --: | --: |
| 0 | `start_of[]` prefix sum | 83-84 | `2*EXPERTS` ints | 128 | 128 | 384 |
| 1a | quantise: per-row abs-max | 87-93 | `pairs*k` fp ops (load, abs, compare, conditional store to `mx`) | 983,040 | 688,128 | 3,354,624 |
| 1b | quantise: per-row scale | 94-95 | `pairs` of (div + compare + store) | 768 | 768 | 2,304 |
| 1c | quantise: per-element code | 96-99 | `pairs*k` × (~7 ops: load, div **or** mul, 6 compares, round, store) | 983,040 × ~7 | 688,128 × ~7 | 23.5 M (worst case) |
| 1d | quantise: input **gather** | 91 | `pairs` random reads of row `rowmap[slots[slot]]` | 768 | 768 | 2,304 |
| 2 | per-slot cmd build: `__builtin_memcpy` | 107-113 | `tasks * BODY` **word copies** (864 B per slot) | 7,128 | 7,128 | 21,384 |
| 3 | per-slot cmd build: `patch` ×3 | 114-116 | `tasks * 3` read-modify-writes | 198 | 198 | 594 |
| 4 | `sync_mem(TO_DEVICE, payload)` | 103 | 1 ioctl over `payload_size` | 987 KB | 690 KB | 3 calls |
| 5 | `sync_mem(TO_DEVICE, cmd)` | 118 | 1 ioctl over `cmd_size` | 61 KB | 61 KB | 3 calls |
| 6 | `sync_mem(TO_DEVICE, planes)` | 122 | 1 ioctl over `planes_bytes` | 2.8 MB | 3.9 MB | 3 calls |
| 7 | submit ioctl (blocking) | 124-128 | 1 ioctl, `timeout=6000` ms | 1 | 1 | 3 calls |
| 8 | `sync_mem(FROM_DEVICE, planes)` | 129 | 1 ioctl over `planes_bytes` | 2.8 MB | 3.9 MB | 3 calls |
| 9a | dequantise: inner multiply | 139-140 | `pairs*n` × (load ×3, mul ×2, store) | 688,128 | 983,040 | 5.0 M |
| 9b | dequantise: output **scatter** | 138,140 | `pairs*n` writes at `pair*n`, random `pair` | 688,128 | 983,040 | 5.0 M |
| — | whole-function locals (`start_of[64]`) | 83 | `EXPERTS*4` B = 256 B stack | — | — | — |

### Arithmetic

Counted per projection, with the fused inner loops multiplied out by their op count:

```
phase 1a  abs-max     gate/up = pairs*k     = 768*1280 =   983,040   down = 768*896 = 688,128
phase 1b  scale       both     = pairs*3    = 768*3    =     2,304
phase 1c  code        gate/up = pairs*k*7   = 768*1280*7 = 6,881,280   down = 768*896*7 = 4,816,896
phase 2   memcpy      both     = tasks*BODY = 66*108   =     7,128   (words)
phase 3   patch       both     = tasks*3    = 66*3      =       198
phase 9a  dequantise  gate/up = pairs*n*6   = 768*896*6  = 4,128,768   down = 768*1280*6 = 5,898,240
```

Totals, at 1e9 simple ops/s. "Per 6 blocks" = 6 × (gate + up + down) = 6 × (2·gate/up + down):

| basis | gate/up | down | one block | 6 blocks |
| --- | --: | --: | --: | --: |
| **1c counted as 1 op** (a lower bound that ignores the 6 compares + round + convert the line actually performs) | 5,120,544 | 5,512,704 | 15,753,792 | **70 ms** |
| **1c counted as 7 ops** (load, div, 6 compares, round, store — the line as written) | 11,020,800 | 11,410,176 | 33,451,776 | **140 ms** |
| `npu_ms`-free upper bound: charge every phase-9a access 2 extra ops for TLB/DRAM (3 loads + 1 store) | 12,198,144 | 13,210,368 | 37,606,656 | **226 ms** |

Phase 2 (the `__builtin_memcpy` of all 66 slots) is 128,304 word copies over the whole
prefill: **0.2% of the counted total**. Phase 3 is 3,564 read-modify-writes. Neither can
matter.

Against 2.2 s per block, the counted work is short by a factor of **5.5x** (226 ms × 12 / 22.0 s
is the worst row's share: 0.23 s per block against 2.2 s) to **19x** (70 ms × 12 = 0.07 s per
block against 2.2 s). Across the whole 6-block prefill the counted loops predict 0.07-0.23 s
against an observed ~13 s, so they are **two orders of magnitude below the observation**, not
an order of magnitude. Note row 3 is
a charge per *operation*, not a model of DRAM: the real traffic is the dequantise output,
`pairs*n*4` = 2.76 MB (gate/up) / 3.94 MB (down) written once at a random `pair` index
(`:138,140`) and read back by the fused `(d*probs).sum` at `model.py:501` — 2.8 MB per block
per write, 0.17 ms at the 33.79 GB/s ceiling from `AGENTS.md`.

### Is any term super-linear in experts or pairs?

No. Checked explicitly:

- **O(experts²)**: absent. Every expert loop is `for e in [0,64)` with a constant body
  (lines 87, 107, 135); the only index arithmetic on `start_of` is a linear prefix sum
  (84) and a linear `start_of[e]` read (88, 111, 136). `EXPERTS*EXPERTS` = 4,096, which
  appears nowhere. Compare `q8_experts.py:143` (`for (int q = 0; q < e; q++) start +=
  counts[q]`), which *is* expert-quadratic — but inside `_GROUPED_SOURCE`, the CPU Q8 body,
  not this file.
- **O(pairs²)**: absent. `pairs` only appears as loop bounds and buffer sizes (lines 175-186).
  `pairs*pairs` = 589,824 appears nowhere.
- **Sized by the whole model / the whole expert pack**: absent from the C. The only
  pack-sized quantity is `params[15] + e*expert_bytes` (line 115) — an *address computation*
  per slot, zero bytes touched. Nothing in the C reads a weight. The weights are read by the
  NPU, which is exactly why `npu_ms`-style device time cannot see them and why the *host*
  cost here is blind to pack size.
- **Sized by the shared chain rather than one layer**: yes, for phases 2-3 and 4-8. `cmd`,
  `task`, `payload` and `planes` belong to `NpuPrefillChain` (`:173-177`, shared by all
  layers of a shape), and are fully rebuilt per call: the memcpy loop rewrites all 66 slots
  even though §1 says a template overwrite cannot move the link words.

The largest *counted* term at these values is phase 1c: 6,881,280 operations per gate/up
projection against phase 9a's 4,128,768 and phase 1a's 983,040. The cmd build is negligible
by count: 7,128 word copies per call, 0.2% of the counted total for the whole prefill. Even
if libc's `memcpy` ran 100x slower per word than one scalar loop iteration, the cmd build
would still be a few tens of ms per prefill. It cannot be the 13 s.

The largest term by *bytes touched* is phase 9b, the dequantise scatter: it writes
`pairs*n*4` = 2.76 MB (gate/up) / 3.94 MB (down) at a random `pair` index (`:138,140`),
and the fused `(d*probs).sum` at `model.py:501` reads the same bytes back.

---

## 3. The Python call path: what is paid per call that is not a counted C loop

Ordered as the model executes one block: `tinygrad/llm/model.py:487-500`.

| site | file:line | per-call cost | scales with |
| --- | --- | --- | --- |
| `route(sel_flat)` — counting sort of 768 pairs | `model.py:493`, `npu_experts_prefill.py:147-154`, `q8_experts.py:113-124` | 3×`pairs` = 2,304 ops + 64. One CPU kernel launch per block | pairs only |
| `rm_gu` / `rm_d` built with numpy inside the graph | `model.py:495,499` | `pairs` int32; graph op, so re-executed each block | pairs only |
| `chain.program().call(...)` — builds 8 UOps + a `CallInfo` | `npu_experts_prefill.py:291-292`, `uop/ops.py:1232-1242` | 3 per block. Python, **not** a counted loop; measured analogues elsewhere in this tree are ~0.1-1 ms, so ≤ 3 ms per block | constant per call |
| `self.out` — **one** 3.9 MB CPU buffer shared by all 33 plans | `npu_experts_prefill.py:276` (deliberate: the comment at `:273-275` records that a per-call `UOp.alloc` cost 6.4 s of host time on a two-layer install) | zero copy per call; the reshape at `:293` is a view | constant, allocation happens once |
| `wsc` — the expert's per-row fp32 scales, `EXPERTS*n` floats, read by the C at `:140` | `npu_experts_prefill.py:259-260` | streamed once per call as the dequantise walks `wsc[e*n + j]` contiguously; `n` values per (slot, `j`), so `pairs/n` = 6 passes over `EXPERTS*n*4` = 229 KB / 327 KB | 6 × 229 KB = 1.4 MB per block, ~5 ms at 33.79 GB/s |
| `params` (`_params_uop`, 16 × u64) | `:264-272` | ~128 B per call, read once at `:77` | constant |
| `tmpl` — `tokens × BODY` u64 = 128×108×8 = 110,592 B | `:180-183` | the C reads only 66×108 words from it (`:113`) | constant |
| `install_npu_prefill` — `NL.pack_weight_int8` + `dev.sync` per (block, projection) + `prime()` | `:303-320`, `:310-316`, `:241-253` | **install-time only**, 33 packs of 64×n×k int8 ≈ 73.4 MB each, plus up to 6 priming submits per shape | one-off; not in any per-block figure |

Nothing on this path is copied or re-quantised per call: `install_npu_prefill` packs once
(`:310`), `NpuPrefillChain.__init__` allocates `payload`/`planes` once (`:176-177`), and
`call_graph` only re-emits the CALL UOp. The one thing that *is* O(whole chain) per call is
the phase-2 memcpy of all 66 slots and the phase-4/6/8 syncs of the shared buffers — both
already counted in §2 and both small.

**One defect worth recording, unrelated to the timing:** `self.out` is shared by all 33
plans and reused for the output of three calls per block. Correctness therefore rests
entirely on the `out.uop.after(call)` edge at `:293` (`uop/ops.py:1242`) serialising each
call against its consumer. That is the same pattern whose failure is documented at
`npu_linear.py:43-45` ("the `UOp.after(call)` edge does not survive `from_blob` + reshape").
If the edge is ever dropped here, the result is silently wrong rather than slow, so it is
not a candidate for the 2.2 s — but it is a candidate for a *correctness* bug and should be
gated separately.

---

## 4. Does the counted C work explain 2.2 s per block?

**No.** Two facts settle it.

**(a) The counted C work is ≤ 11.4 M ops per projection.** At 1e9 simple ops/s — which is
*slow* for straight-line scalar fp32 on an A76 cluster; `moe-gemv/README.md:5` records
0.35-0.40 ms for a 6-expert Q8 GEMV body far larger than this — the counted work over the
whole 6-block prefill is 70 ms (counting phase 1c as one op) to 226 ms (charging every
access), i.e. 0.07-0.23 s against ~13 s. To reach 2.2 s per block on these loops alone the
scalar throughput would have to be ~50-150x below what a comparable body in this tree
achieves, and the loops are byte-for-byte identical whether the run reports 13 s or 22 s, so
they cannot explain why the *same code* costs 22.0 s in one run and 13.3 s in the next.

**(b) The ~13 s cannot be device time either, and the bench's 0.1 s does not measure it.**
`bench_llm` reads `npu_dev.submit_seconds`, `submit_count` and `task_count`
(`bench_llm.py:267-274`), which `ops_rockchip.py:538,542,550` compose from
`hw.submit_count` + `hw.fused_stats[1]`. `hw.submit_count` is only incremented inside
`RockchipMatmul.__call__` (`ops_rockchip.py:448`), and `fused_stats` is only written by
fused C Linear kernels that are handed `dev.fused_stats_addr` (`npu_linear.py:952`).
`npu_experts_prefill.py` contains neither symbol (grep: absent), and its C calls the raw
`ioctl(fd, _SUBMIT_REQUEST, &submit)` itself (`:126`). So **the NPU submits this path makes
are invisible to `npu_ms`**, including the 66-task submit that carries three experts' worth
of NPU work per call. `npu_ms` ≈ 0.1 s therefore says the *other* submits (the 71 packed
`nn.Linear`s) take 0.1 s; it says nothing about this path in either direction.

### Ranked candidates

Ranked by "can this produce 2.2 s per block with the code as written". The first two are
the only ones the code admits; 3-5 are listed so they can be excluded, with the reason.

**1. The four `sync_mem` ioctls are a per-call kernel-side cost the profile has never
seen, and the run-to-run spread (28.2 / 22.0 / 13.3 s for identical work) points at a cost
that is not proportional to the bytes this code moves.**
Evidence: phases 4/6/8 (`:103,122,129`) each issue `DRM_IOCTL_RKNPU_MEM_SYNC` over
`payload_size` (0.99 MB / 0.69 MB) and `planes_bytes` (2.76 MB / 3.94 MB). The driver's
handler (`~/rknpu-driver-fix-20260818/drivers/rknpu/rknpu_mem.c:263-302,304-351`) walks
`for_each_sgtable_sg` and calls `dma_sync_single_range_*` **per scatterlist entry** — a
per-region clean/invalidate with no batching. `dev.allocate` maps with
`RKNPU_MEM_NON_CONTIGUOUS | RKNPU_MEM_CACHEABLE` (`ops_rockchip.py:569-570`), so the
region count is the page count: 2.76 MB is 673 pages, 3.94 MB is 961, each synced twice per
call, plus the payload. That is ~2,500 per-page cache-maintenance operations per call. On
Cortex-A76 a 4 KiB clean/invalidate is the order of 1-100 us depending on whether the walk
degenerates into per-line maintenance with TLB misses, i.e. **3 ms to 250 ms per call**;
per block (3 calls) 9 ms to 750 ms, per prefill 0.2 s to 4.5 s. The 4.5 s upper end is the
only single term in this file whose ceiling reaches the observed 13 s.
What the code does **not** settle: whether these syncs are what the 13 s is, and the range is
too wide to claim it. The driver source on disk is `~/rknpu-driver-fix-20260818`, not
necessarily the running kernel; a `CONFIG_DMABUF_PARTIAL` build takes the
`dmabuf->ops->*_partial` branch instead (`:338-348`), which is a different cost entirely.
It is ranked first only because it is the only term paid once per call that touches
megabytes, so §5 should test it first.

**2. The submit at `:126` blocks for up to 6000 ms and its latency is uncounted.** Evidence:
`struct Submit submit = {5,6000,...,-1,...}` (`:125`), `ioctl(...)` (`:126`). Because
`hw.submit_seconds` is never updated for this path (see (b) above), a submit that takes
hundreds of ms is invisible to every counter this repo has. The 66-task chain at 3 cores
gives 22 tasks per core, and `dma_alloc`-backed page tables plus a domain switch add
fixed cost per submit; the archive records a "measured **0.920 ms fixed cost per submit**"
(`ops_rockchip.py:286-287`), which would predict ~3 ms per block — 700x too small. So this
candidate is only alive if the submit latency is *not* the 0.92 ms figure, which the code
cannot tell us. Ranked second because it is the only other per-call term with an unbounded
upper end, and because if it *is* the cause then the fix is a different one (fewer, larger
submits) than if it is candidate 1 (fewer/smaller syncs).

**3. Excluded: the counted C loops.** ≤ 11.4 M ops per projection (§2), 0.07-0.23 s over the
whole 6-block prefill; reaching 2.2 s per block would need a scalar throughput 50-150x below
what a comparable body in this tree achieves. The sign is also wrong: this work is *identical*
for 6 blocks whether the run reports 13 s or 22 s.

**4. Excluded: anything O(experts²), O(pairs²) or sized by the whole pack.** Absent from
the C (checked symbol-by-symbol in §2). The only expert-quadratic loop in the DSOCR MoE path
is in the *CPU* Q8 body (`q8_experts.py:143`), which this path replaces.

**5. Excluded: per-call Python/allocator cost.** `call_graph` builds 8 UOps and a CALL
(`:291-292`); `self.out` is allocated once per plan (`:276`) precisely because a per-call
`UOp.alloc` was measured at 6.4 s of host time (`:273-275`). Even at 1 ms per `call_graph`
the whole prefill pays 99 ms. Cannot be seconds.

---

## 5. The one measurement that settles it

Instrument **inside the emitted C function, at the four ioctl sites**, and accumulate the
durations into a small host array the plan already owns — this is the only place where the
cost can be attributed without the harness changing submission order, and it runs inside the
existing 6-block `--npu-prefill` invocation.

Exact sites in `_source` (`extra/rockchip/kernels/npu/npu_experts_prefill.py`), one slot per phase:

| slot | line | what to time |
| --: | --- | --- |
| `t[0]` | `:103` | `sync_mem` #1 — payload TO_DEVICE |
| `t[1]` | `:118` + `:122` | `sync_mem` #2 + #3 — cmd + planes TO_DEVICE (summed: both are paid together) |
| `t[2]` | `:124-128` | the submit ioctl |
| `t[3]` | `:129` | `sync_mem` #4 — planes FROM_DEVICE |
| `t[4]` | entry vs. `:143` | the whole call, so the residual is `t[4] - (t[0]+t[1]+t[2]+t[3])`: quantise, cmd build, dequantise |

Layout: do **not** put the accumulators in `params` itself. `params` is a
`ctypes.c_uint64 * 16` allocated in Python (`:264`) and copied once into `_params_uop` at
`:272`, so it is only a carrier and its 16-entry layout is pinned by the comment at `:65-67`.
Instead allocate one small host array per plan next to `self.status` (`:262`) —
`self.t = (ctypes.c_uint64 * 5)()` — and pass `ctypes.addressof(self.t)` as one more entry of
`params` (grow it 16 → 17 and widen the placeholder at `:220` to `(17,)`), exactly as
`ctypes.addressof(self.status)` is passed as `params[7]` today (`:268`) and dereferenced by
the C at `:104`. The C then does `t[0..3] += ns` per site and `t[4] += total`, and Python
reads the five values after the run with no device sync, because a ctypes host array is
plain malloc'd memory, not an NPU buffer.

Why this and not a sampling profiler: the work is inside `ioctl` (kernel time) and inside
`subprocess`-compiled native code, so py-spy would attribute it to `[unknown]` inside the
`ioctl` symbol and cannot split phases 4-8 from each other. Why this and not a strace
duration sum: `-T` on `DRM_IOCTL_RKNPU_MEM_SYNC` gives wall time per ioctl and would *also*
work, and is worth running alongside because it needs no source change — but it perturbs
every call and does not give the in-call residual that discriminates candidate 3 from
candidates 1 and 2.

Settle condition, stated in advance:

- if `t[0]+t[1]+t[3]` exceeds ~1 s per 6-block prefill, **candidate 1 is confirmed**;
- if `t[2]` exceeds ~1 s, **candidate 2 is confirmed**;
- if all four sum to <100 ms while the run still reads ~13 s, the cost is in the residual
  (quantise + cmd build + dequantise) and candidate 3 must be re-opened against a *measured*
  scalar throughput rather than the 1e9 assumed here — which would itself be a finding,
  since it would put this loop 50-150x below `moe-gemv/README.md:5`'s comparable body.

One protocol note for whoever runs it: the two-arm comparison here is *inside one process*
(§"An A/B needs an in-process ABBA" in `AGENTS.md`), because the three reported runs were
separate invocations at 28.2 / 22.0 / 13.3 s and a thermal ramp attributes itself to
whichever arm ran later.
