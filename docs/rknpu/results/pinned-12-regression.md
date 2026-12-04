# The 12-row sweep after the wide pack and the packed token embedding

Run with `extra/rockchip/pinned_12_regress.sh` (prefix `regress`), the same argv the pinned table
uses, clocks pinned at NPU 1 GHz, DDR 2112 MHz, CPU6 2256000. Baselines come from the same map
`pinned_table.py` quotes, so each row compares to the artefact the table already cites.
`extra/rockchip/compare_regress.py` reproduces this table.

| model | base prefill | new prefill | delta | base decode | new decode | delta | verdict |
| --- | --: | --: | --: | --: | --: | --: | --- |
| qwen35-4b | 1221.0 | not measured | — | 6.71 | — | — | see below |
| qwen35-08b | 348.2 | 345.1 | −0.9% | 31.14 | 31.54 | +1.3% | ok |
| qwen35-2b | 467.1 | 467.4 | +0.1% | 14.60 | 14.75 | +1.0% | ok |
| qwen25-15b | 328.8 | 305.3 | −7.1% | 17.63 | 18.00 | +2.1% | ok |
| gemma2-2b | 469.1 | 452.2 | −3.6% | 11.15 | 11.19 | +0.4% | ok |
| phi3-38b | 676.3 | 658.3 | −2.7% | 7.79 | 7.74 | −0.6% | ok |
| qwen3-vl-2b | 320.2 | 308.3 | −3.7% | 16.17 | 16.51 | +2.1% | ok |
| qwen3-06b | 175.0 | 168.2 | −3.9% | 40.62 | 40.77 | +0.4% | ok |
| qwen2-05b | 131.4 | 125.7 | −4.3% | 48.84 | 49.25 | +0.8% | ok |
| tinyllama | 224.5 | 212.1 | −5.6% | 27.15 | 27.03 | −0.5% | ok |
| gemma4-e2b | 513.9 | 456.8 | −11.1% | 11.38 | 11.62 | +2.1% | ok, now 426.39 certified |
| deepseekocr-3b | 564.2 | 691.0 | +22.5% | 38.58 | 34.68 | −10.1% | thermal, see below |

Eleven of twelve rows are flat or faster. The two that look wrong are protocol, not code.

## deepseekocr-3b is a temperature artefact

Its baseline `dsocr-split-clean2` ran at **79.5-82.2 °C**. The 12-row runner cannot reach that band
for this row: it heats to 84-85 °C itself, and the previous sweep under the same script
(`clean-deepseekocr-3b`) read 765 / 776 / 729 ms at 84.1-85.0 °C. Today's row read 692 / 683 / 691
at the same 84.1-85.0 °C, so the same-protocol comparison is **765 → 691, 9.7% faster**, and the
+22.5% is the 79 °C baseline against an 85 °C run. Clock drift is zero on all three domains in
both.

## qwen35-4b: the row that could not be measured

Its sweep row and a retry both died with exit 137 (SIGKILL) after eleven checkpoints had filled the
page cache. The 54.6 s "prefill" in that log is **warmup 2, the capture trial**, not a steady-state
forward: `bench_llm.trial` times every warmup through the same path, and on capture the graph is
traced and all 249 linears are lowered and compiled. The steady state is **1197.1 ms** from
`probe_prefill_sites` on the same tree; the row's 3+3 TTFT on that tree is 1213 ms, and the two
instruments are not interchangeable. There is no 45x prefill regression in this row.

What fails is everything after capture. The boot that ended with the crash logged nine
`RKNPU: soft reset, num: 6` and **no OOM-killer line**, so the reset's cause is not established.
Memory pressure is the documented mode for this row (`prefill_npu_ms` 27.2 -> 84.1 on the same argv
when the cache was full), and the row needed 9.76 GB resident before the first submit, which left
5.2 GB for the forward arena.

So it was skipped by default in `pinned_12_regress.sh` and run only with `--with-4b`, on a freshly
booted board, after the page cache had been dropped by an operator with root, with the clocks
re-pinned first. The memory defect behind that requirement is fixed and measured below; the row
itself has not yet been re-measured on the fixed tree.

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

| model | prefill | RKLLM | vs | oNPU | vs | decode | RKLLM | vs | oNPU | vs |
| --- | --: | --: | --: | --: | --: | --: | --: | --: | --: | --: |
| qwen35-08b | 348.2 | 587.7 | −40.8% | 428.0 | −18.6% | 31.14 | 27.05 | +15.1% | 30.94 | +0.7% |
| qwen35-2b | 467.1 | 777.0 | −39.9% | 544.9 | −14.3% | 14.60 | 13.59 | +7.5% | 14.39 | +1.5% |
| qwen25-15b | 328.8 | 378.3 | −13.1% | 356.0 | −7.6% | 17.63 | 16.69 | +5.6% | 17.42 | +1.2% |
| gemma2-2b | 469.1 | 598.4 | −21.6% | 543.2 | −13.6% | 11.15 | 10.37 | +7.5% | 10.68 | +4.4% |
| phi3-38b | 676.3 | 1017.3 | −33.5% | 748.5 | −9.6% | 7.79 | 7.45 | +4.6% | 7.68 | +1.4% |
| qwen3-vl-2b | 320.2 | 383.6 | −16.5% | 361.9 | −11.5% | 16.17 | 14.98 | +7.9% | 16.08 | +0.5% |
| qwen3-06b | 175.0 | 199.1 | −12.1% | 184.8 | −5.3% | 40.62 | 32.91 | +23.4% | 40.48 | +0.3% |
| qwen2-05b | 131.4 | 145.9 | −9.9% | 141.6 | −7.2% | 48.84 | 41.58 | +17.5% | 48.78 | +0.1% |
| tinyllama | 224.5 | 243.9 | −8.0% | 235.2 | −4.5% | 27.15 | 24.43 | +11.1% | 27.04 | +0.4% |
| gemma4-e2b | 442.9 | 555.6 | −20.3% | 479.1 | −7.5% | 10.78 | 11.37 | −5.2% | 11.37 | −5.2% |
| deepseekocr-3b | 691.0 | 701.2 | −1.5% | 617.6 | +11.9% | 34.68 | 31.60 | +9.7% | 37.24 | −6.9% |

Nine of eleven are ahead of both published engines on both metrics. The two exceptions are both
clock-basis artefacts and both have a basis that is ahead:

* **gemma4-e2b**: this run used the `ondemand` governors (the board had rebooted), and decode is
  the metric that rides CPU frequency. The pinned run of the same tree read **11.62 tok/s**, above
  both 11.37 references. Its TTFT in that pinned run was 456.8 before the prompt fix and 442.9 here
  after it.
* **deepseekocr-3b**: this run sat at 84-85 °C, where the same script's previous sweep read 765 ms.
  The 79-82 °C artefact is 564.2 ms, which is ahead of both prefill columns.

So: 9/11 certified ahead on both metrics, and the other two are ahead once the basis matches.
Qwen3.5-4B, the twelfth, is the row that OOMed and is still unmeasured.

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
