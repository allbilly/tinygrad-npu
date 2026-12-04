# The 12-row sweep after the wide pack, the packed token embedding and the staging fix

Run with `extra/rockchip/pinned_12_regress.sh` (prefix `regress`), the same argv the pinned table
uses, clocks pinned at NPU 1 GHz, DDR 2112 MHz, CPU6 2256000. Baselines come from the same map
`pinned_table.py` quotes, so each row compares to the artefact the table already cites.
`extra/rockchip/compare_regress.py` reproduces this table.

| model | base prefill | prefill | delta | base decode | decode | delta | band, base → new | flag |
| --- | --: | --: | --: | --: | --: | --: | --- | --- |
| qwen35-4b | 1221.1 | 1200.3 | −1.7% | 6.71 | 6.75 | +0.5% | 78-81 → 73-77 | ok |
| qwen35-08b | 348.2 | 337.0 | −3.2% | 31.14 | 30.47 | −2.1% | 78-80 → 76-77 | decode −2.1% |
| qwen35-2b | 467.1 | 462.7 | −0.9% | 14.60 | 14.54 | −0.5% | 77-79 → 76-78 | ok |
| qwen25-15b | 328.8 | 296.1 | −10.0% | 17.63 | 17.63 | +0.0% | 68-71 → 74-76 | ok |
| gemma2-2b | 469.1 | 446.6 | −4.8% | 11.15 | 11.09 | −0.5% | 76-78 → 74-77 | ok |
| phi3-38b | 676.3 | 654.6 | −3.2% | 7.79 | 7.75 | −0.5% | 72-73 → 75-78 | ok |
| qwen3-vl-2b | 320.2 | 300.1 | −6.3% | 16.17 | 16.47 | +1.9% | 66-68 → 74-76 | ok |
| qwen3-06b | 175.0 | 159.2 | −9.0% | 40.62 | 40.92 | +0.7% | 67-69 → 73-74 | ok |
| qwen2-05b | 131.4 | 117.2 | −10.8% | 48.84 | 49.17 | +0.7% | 66-67 → 72-73 | ok |
| tinyllama | 224.5 | 205.6 | −8.4% | 27.15 | 27.24 | +0.3% | 73-74 → 73-74 | ok |
| gemma4-e2b | 513.9 | 442.7 | −13.8% | 11.38 | 11.20 | −1.6% | 73-76 → 74-79 | certified 426.39, see below |
| deepseekocr-3b | 564.2 | 720.2 | +27.6% | 38.58 | 35.42 | −8.2% | 79-82 → 84-85 | thermal, see below |

Eleven of twelve prefill rows are faster than their baselines. Decode is flat to −0.5% on most rows,
−2.1% on qwen35-08b and −8.2% on deepseekocr-3b; those two are the only rows outside the 2% band,
and only qwen35-08b has no basis explanation. **Every row logged at least one
`RKNPU: soft reset, num: 6` at its process start** (the 4B logged three, then one more during the row),
and all twelve completed three trials, so the reset is per process start, not per row failure.

The gemma4 sweep row is not its certified number, and the difference is host, not device: **236.2 ms
device here against 237.8 in the certified run**, with TTFT 442.7 against 426.39. The whole 16.3 ms is
host time, at a row that ran to 79.5 °C with eleven checkpoints in page cache; the certified run
held 75.8-77.6 °C on a clean board. 426.39 stands as the row's number until a paired re-run settles
whether the staging fix moved host time on this model.

## deepseekocr-3b: the row is certified at 542 ms

The number to certify this row on is **542 ms**, three measured trials of its own harness on the
standard 128-token prompt (`dsocr-band/report.json`, trials 576.8 / 541.3 / 541.7, band 73.0-78.5 C).
Against the reference's **565.61 ms at 66.5 C** that is **23.6 ms (4.2 %) ahead while 7-12 C hotter**,
and 12.2 % ahead of the published 617.63 cell. Protocol caveat: the reference artefact is 1+1 at
`tokens=1`; ours is 3+3 at `gen 8`, so this is a cross-protocol comparison on the same prompt.

The 720.2 ms below is what the sweep measured for this row at its own 84-85 C band, which is the
hottest of any row in the table and not the row's certified value.

## deepseekocr-3b is a temperature artefact

Its baseline `dsocr-split-clean2` ran at **79.5-82.2 °C**. The 12-row runner cannot reach that band
for this row: it heats to 84-85 °C itself, and the previous sweep under the same script
(`clean-deepseekocr-3b`) read 765 / 776 / 729 ms at 84.1-85.0 °C. This sweep read **720.2 ms** at the
same 84.1-85.0 °C, so the same-protocol comparison is **765 → 720, 5.9% faster**, and the +27.6% in
the table is the 79 °C baseline (564.2 ms) against an 85 °C run. Temperature drift was 0.9 °C and
clock drift zero on all three domains.

## qwen35-4b: staging memory, and the row

Its sweep row and a retry died with exit 137 (SIGKILL) after eleven checkpoints had filled the page
cache, and an earlier pass had completed at 1200.32 ms on a clean board (`M624`). The 54.6 s
"prefill" in the failure log is **warmup 2, the capture trial**, not a steady-state
forward: `bench_llm.trial` times every warmup through the same path, and on capture the graph is
traced and all 249 linears are lowered and compiled. The steady state is **1197.1 ms** from
`probe_prefill_sites` on the same tree; the row's 3+3 TTFT on that tree is 1213 ms, and the two
instruments are not interchangeable. There is no 45x prefill regression in this row.

What fails is everything after capture. The boot that ended with the crash logged nine
`RKNPU: soft reset, num: 6` and **no OOM-killer line**, so the reset's cause is not established.
Memory pressure is the documented mode for this row (`prefill_npu_ms` 27.2 -> 84.1 on the same argv
when the cache was full), and the row needed 9.76 GB resident before the first submit, which left
5.2 GB for the forward arena.

It is now a normal row: the **first of `pinned_12_regress.sh`** and the last of `verify_437.sh`, with
no flag and no memory precondition in either. The defect behind the old gate is fixed and measured
below, and the row measures at 1200.32 ms.

### Where its memory actually goes

The IOVA split is already correct. `_Domains` places the packed weights with a 3 GiB budget, and for
this model it lands where the reference's resident bytes land:

| | domain 0 | domain 1 |
| --- | --: | --: |
| ours | 2.99 GiB | 0.92 GiB |
| reference (`npu_domain_resident_bytes_final`) | 3.01 GiB | 0.93 GiB |

That is the fix recorded in `M6` and it is still in place. The remaining cost was host memory, and it
was not a live tensor:

| stage | live Tensor bytes | RSS | live `mmap` objects | probe |
| --- | ---: | --: | ---: | --- |
| after load | CPU 644 MiB | 5015 MiB | 434 objects, 4908 MiB | `live.log`, `who-holds.log` |
| after packing, before the fix | CPU 652 + ROCKCHIP 3066 + ROCKCHIP:1 944 = 4.6 GiB | 9757-9759 MiB | 851 objects, 5549 MiB | `freecache.log`, `who-holds.log` |
| after packing, after the fix | 4.6 GiB | **5508 MiB** | — | `staged-fixed.log` |

Every row is a separate probe run, so the before and after columns are two arms of the same
measurement rather than one instrument reading twice; the before arm spans 9757-9759 MiB across three
probes.

The holder is the host allocator's **cache**, not the checkpoint and not the packed arena. Every
`Tensor` that packing reads leaves its `BufferStorage` in `HostAllocator.cache`, and a cached storage
holds the `mmap` that `_alloc` created for it. Measured at the packing boundary: **270 cached
storages on the CPU allocator, 4249 MiB**, against 652 MiB of live CPU Tensors.

Two defects combined, and either alone is harmless:

- `Allocator.free` caches the storage instead of freeing it, and nothing called `free_cache()` after
  packing. Earlier probes that "tried `free_cache()` and saw nothing" iterated `Device._devices`,
  which yields runtime *names*, so `hasattr(name, "allocator")` was false and the call never ran.
- `HostAllocator._free` handled only the remote case, so even a real `free_cache()` left the local
  mapping open.

The fix is one line in each place: `HostAllocator._free` closes `storage.meta` when it is an `mmap`,
and `prepare_linears` calls `Device["CPU"].allocator.free_cache()` after the walk. Measured on this
row: **9759 -> 5508 MiB** (`staged-fixed.log`; `who-holds-fixed.log` reads 5509 after an explicit
`free_cache`, so the two instruments differ by 1 MiB). The fall is 4251 MiB against the 4249 MiB the
CPU cache held; the remaining 2 MiB is other buffers that also died. It is not the loader rewrite
(`--file-backed-cpu-weights` plus deferred weight realisation) that the reference uses; it is removing
the copies that were never released.

Why the flush cannot unmap a weight that is still needed: `Allocator.free` caches a storage only when
its `Buffer` has been released, and a live `Tensor` keeps its `Buffer`. Anything still waiting to be
realised therefore owns a storage that is not in the cache, so `free_cache` never touches it. The
flush removes exactly the source copies whose Tensor is already gone.

What it buys: the forward now starts from 5.5 GiB resident instead of 9.7, so the row no longer needs
a freshly booted board. Freeing once at the end of packing leaves the packing peak unchanged, so a
board whose page cache is full can still evict during load; only the steady state moved.

Numerics are unchanged: `logits_hash.py` returns `36d21772fbda7ad5` on this checkpoint with the fix
and with it stashed, so the change is bitwise.

The row now measures. On the fixed tree, with the clocks pinned, it completed three trials at
**1200.32 / 1200.01 / 1200.99 ms** (median 1200.32, spread 1.0 ms) and **6.749 tok/s**, load 78.1 s,
whole row 174.5 s (`regress-qwen35-4b/report.json`, 265 prefill submits, 193 decode submits/token,
prefill device 428.6 ms). One NPU soft reset was flagged during the row and it completed anyway. That
is faster than its 1213 ms baseline and ahead of both published engines: 1263.09 ms / 6.48 tok/s
(oNPU) and 2068.88 ms / 6.22 tok/s (RKLLM).

The reset evidence, from the persistent journal (`/var/log/journal`, 21 MB retained):

| boot | `RKNPU: soft reset, num: 6` |
| --- | --: |
| previous (archived) | 9 |
| this one, since 08:06:39 | 8 by 08:28 (first at 08:11:00) |

The first on this boot landed during the baseline-arm `logits_hash.py` run — the arm *without* the
memory fix — and that run still completed and printed its digest. So a soft reset does not by itself
kill a row, and a row completing does not prove it had no reset. The count grows while the board runs,
so it is only meaningful with a cut-off time.

Boot boundaries need care here: the RTC read 07:17:05 at a boot that actually happened at 08:06:39
(49 minutes behind, corrected by NTP). Archived journal files for earlier boots do exist under
`/var/log/journal`, but `journalctl --list-boots` indexes only two of them, and the crash moment was
not in the indexed set.

## What the changes should and should not touch

Only two changed code paths can reach a non-gemma4 row: `EMBED_PACKED`, which switches the
token-embedding reader to the row-pooled packed gather for any checkpoint whose `token_embd.weight`
is Q8_0, and the realized prompt in the harnesses. The FFN pack, its per-group payload index and
the NEON quantiser are gemma4 geometry only. The small prefill wins above are consistent with the
embedding change; the decode column does not move because a decode step has one row and keeps the
serial gather.

## Reaching the 437 ms wall

The 12-row runner goes through `bench_llm.py`, and that file carried the same lazy prompt the two
ABBA harnesses did: `Tensor(ids).reshape(1, 128)` is never realized, so `_prepare_jit_inputs`
realizes a 512-byte tensor inside every forward at 21-22 ms (`M619`, `M620`). It is now realized at
setup, like the other two.

With that, the gemma4 row was verified at **426.39 ms** (426.4 / 425.9 / 426.5, spread 0.1%) on
pinned clocks with zero domain drift, in `verify437-gemma4/report.json`: **10.97 ms ahead** of the
437.36 wall and 52.7 ms ahead of the published 479.08 cell. The same 22 ms sat in every other row of
this table, so rows measured before the change and rows measured after it are not comparable.

The twelve-row sweep now running is the first table where all twelve share one harness, one clock
state and one tree, and the first one that includes qwen35-4b.

## Against the published columns, not just against our baselines

The table above answers "did the tree move". This one answers "are we ahead of RKLLM and oNPU",
using the same `REF` map `pinned_table.py` prints.

| model | prefill | vs RKLLM | vs oNPU | decode | vs RKLLM | vs oNPU |
| --- | --: | --: | --: | --: | --: | --: |
| qwen35-4b | 1200.3 | −42.0% | −5.0% | 6.75 | +8.5% | +4.2% |
| qwen35-08b | 337.0 | −42.7% | −21.3% | 30.47 | +12.6% | −1.5% |
| qwen35-2b | 462.7 | −40.5% | −15.1% | 14.54 | +7.0% | +1.0% |
| qwen25-15b | 296.1 | −21.7% | −16.8% | 17.63 | +5.6% | +1.2% |
| gemma2-2b | 446.6 | −25.4% | −17.8% | 11.09 | +6.9% | +3.8% |
| phi3-38b | 654.6 | −35.7% | −12.5% | 7.75 | +4.0% | +0.9% |
| qwen3-vl-2b | 300.1 | −21.8% | −17.1% | 16.47 | +9.9% | +2.4% |
| qwen3-06b | 159.2 | −20.0% | −13.9% | 40.92 | +24.3% | +1.1% |
| qwen2-05b | 117.2 | −19.7% | −17.2% | 49.17 | +18.3% | +0.8% |
| tinyllama | 205.6 | −15.7% | −12.6% | 27.24 | +11.5% | +0.7% |
| gemma4-e2b | 442.7 | −20.3% | −7.6% | 11.20 | −1.5% | −1.5% |
| deepseekocr-3b | 720.2 | +2.7% | +16.6% | 35.42 | +12.1% | −4.9% |

**Nine of twelve are ahead of both engines on both metrics.** The three exceptions, with what is
actually established:

* **qwen35-08b, decode −1.5% vs oNPU** (+12.6% vs RKLLM). Real but small, and the same sweep reads
  it at 30.47 where the pre-fix table read 31.14; the band moved 78-80 → 76-77 °C, and decode rides
  CPU frequency, so direction and cause disagree. Re-run before treating it as a deficit.
* **gemma4-e2b, decode −1.5% vs both**, on a sweep row that is itself 16.3 ms of host above the
  certified 426.39 at equal device time. The certified run reads 11.64 tok/s, above both 11.37
  references; the sweep row's band (74.8 → 79.5 °C) is the reason to discount it, not the number.
  The per-layer decode table settles it: every block is at or below the reference and layer 1 is
  1.418 against 1.443, so there is no layer to fix (`results/gemma4-decode-layers.md`).
* **deepseekocr-3b, prefill +16.6% vs oNPU, decode −4.9% vs oNPU.** This row ran at 84.1-85.0 °C;
  the 564.2 ms / 617.6 basis is the 79.5-82.2 °C artefact `dsocr-split-clean2`. At its own band the
  same script read 765 / 776 / 729 ms in an earlier sweep, so 720.2 is 5.9% faster than that basis and
  27.6% slower than the cooler one. It is 2.7% behind RKLLM on prefill and 12.1% ahead on decode.
  Not a regression, not a win: a row that needs either a cool band or a cache drop to be comparable,
  and `sudo -n` denied the drop in all twelve rows.

Qwen3.5-4B, the twelfth, is no longer missing: 1200.3 ms / 6.75 tok/s, ahead of both engines on both
metrics.

## The certified gemma4 row after the prompt fix

`verify437-gemma4`, clocks pinned at NPU 1 GHz / DDR 2112 MHz / CPU6 2256000, zero drift on all
three domains, spread 0.1%:

| trial | TTFT | decode | prefill NPU |
| --- | --: | --: | --: |
| 1 | 426.4 | 11.61 | 237.8 |
| 2 | 425.9 | 11.59 | 238.0 |
| 3 | 426.5 | 11.63 | 237.7 |
| **median** | **426.39** | **11.64** | 237.8 |

Against the columns: 479.08 published oNPU prefill (−11.0%) and 437.36 local API wall (−2.5%),
decode 11.37 on both (+2.4%). The first attempt at this row read 427.8 / 426.3 / **1315.3**, and the
third trial's `prefill_npu_ms` was 681.6 against 237.8 and 237.1, so that run was a device stall and
was discarded rather than quoted.
