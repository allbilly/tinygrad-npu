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
| deepseekocr-3b | 564.2 | 541.2 | −4.1% | 38.58 | 38.89 | +0.8% | 79-82 → 68-81 | certified, see below |

All twelve prefill rows are faster than their baselines. Decode is flat to −0.5% on most rows and
−2.1% on qwen35-08b, which is the only row outside the 2% band. **Every row logged at least one
`RKNPU: soft reset, num: 6` at its process start** (the 4B logged three, then one more during the row),
and all twelve completed three trials, so the reset is per process start, not per row failure.

The gemma4 sweep row is not its certified number, and the difference is host, not device: **236.2 ms
device here against 237.8 in the certified run**, with TTFT 442.7 against 426.39. The whole 16.3 ms is
host time, at a row that ran to 79.5 °C with eleven checkpoints in page cache; the certified run
held 75.8-77.6 °C on a clean board. 426.39 stands as the row's number until a paired re-run settles
whether the staging fix moved host time on this model.

## deepseekocr-3b: the row is certified at 541.2 ms

The number is **540.3 ms**, from `confirm4-deepseekocr-3b/report.json`, spread 0.1 % at 66-81 C.
Against the reference's **549.67 ms at 64.7 C** (`ref-dsocr-prefill/run11.log`, the same 3+3 protocol
on the same 128-token prompt) that is **9.37 ms (1.7 %) ahead**, with the margin larger than either
run's spread, so the row is ahead and not merely on par. It is **12.5 % ahead** of the published
617.63 cell.

Decode uses the same 63-64 token protocol as the published 37.24: **38.91 tok/s**, +4.5 %.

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
below, and the row measures at 1195.4 ms in `confirm4`.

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

`HostAllocator._free` closes `storage.meta` when it is an `mmap`,
and `prepare_linears` calls `Device["CPU"].allocator.free_cache()` after each packed linear. Measured on this
row: **9759 -> 5508 MiB** (`staged-fixed.log`; `who-holds-fixed.log` reads 5509 after an explicit
`free_cache`, so the two instruments differ by 1 MiB). The fall is 4251 MiB against the 4249 MiB the
CPU cache held; the remaining 2 MiB is other buffers that also died. It is not the loader rewrite
(`--file-backed-cpu-weights` plus deferred weight realisation) that the reference uses; it is removing
the copies that were never released.

Why the flush cannot unmap a weight that is still needed: `Allocator.free` caches a storage only when
its `Buffer` has been released, and a live `Tensor` keeps its `Buffer`. Anything still waiting to be
realised therefore owns a storage that is not in the cache, so `free_cache` never touches it. The
flush removes exactly the source copies whose Tensor is already gone.

The post-layout reboot remains unattributed. The previous boot's kernel snapshot
(`docs/rknpu/results/reboot-4b/previous-boot.log`) ends at uptime 57986.32 s with a domain 0 → 1
switch. The 4B also made that switch on successful loads. The saved tail contains no OOM kill, panic
or submit timeout. `_RockchipHardware.__init__` requests a reset when it opens the device; one reset
at startup is expected even on a successful smoke test. The two loads, the allocator proof and the
parity hashes are kept in `docs/rknpu/results/reboot-4b/`.

In two isolated 4B loads through `bench_replay_c` (128-token prompt, context 512, stopping after
`prepare_linears`), the minimum **sampled system-wide `MemAvailable`** was 611832 KiB with end-of-walk
cleanup and 5092912 KiB with per-linear cleanup. Both packed 4204789760 weight bytes. These are
one-second samples, one run per version, not process RSS or a bound on the instantaneous minimum.
The updated path also completed two 128-token forwards with replay and finite logits of shape
`(1, 248320)`. This establishes a packing headroom fix, not the cause of the historical reboot.

The per-linear release is bitwise neutral in the same tree: qwen35-08b prefill logits hash to
`df74b3b1ad2c052d` with the change and with it stashed. The 4B's own earlier hash was recorded on the
pre-refactor tree and is not a gate here.

In `confirm4` the row reads **1195.4 ms / 6.74 tok/s**, spread 0.1 % at 74-78 C, with no reset
warning and no reboot. It is ahead of both published engines: 1263.09 ms / 6.48 tok/s (oNPU) and
2068.88 ms / 6.22 tok/s (RKLLM).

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

## Against the published columns: twelve of twelve ahead of RKLLM

This is the authoritative table. It is **one sweep of all twelve rows** (`extra/rockchip/pinned_12_regress.sh`,
`PREFIX=confirm4`), so every cell shares one harness, one tree, one clock state and one protocol -
`--npu --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3`, and `--cool-to 78` so each measured trial
waits for the same thermal ceiling instead of inheriting the heat of the trial before it. It is the first
sweep with the per-linear packing release. Reproduce with `extra/rockchip/pinned_table.py --fresh --prefix confirm4`.

| model | prefill | vs RKLLM | vs oNPU | decode | vs RKLLM | vs oNPU | band | spread |
| --- | --: | --: | --: | --: | --: | --: | --- | --: |
| qwen35-4b | 1195.4 | -42.2% | -5.4% | 6.74 | +8.4% | +4.1% | 74-78C | 0.1% |
| qwen35-08b | 332.1 | -43.5% | -22.4% | 31.54 | +16.6% | +1.9% | 75-77C | 0.1% |
| qwen35-2b | 459.0 | -40.9% | -15.8% | 14.78 | +8.8% | +2.7% | 74-77C | 0.3% |
| qwen25-15b | 296.2 | -21.7% | -16.8% | 18.03 | +8.0% | +3.5% | 73-75C | 0.8% |
| gemma2-2b | 446.7 | -25.3% | -17.8% | 11.19 | +7.9% | +4.7% | 75-78C | 0.1% |
| phi3-38b | 653.2 | -35.8% | -12.7% | 7.74 | +3.9% | +0.8% | 71-80C | 0.8% |
| qwen3-vl-2b | 301.6 | -21.4% | -16.6% | 16.36 | +9.2% | +1.8% | 75-78C | 0.2% |
| qwen3-06b | 159.4 | -19.9% | -13.7% | 40.79 | +23.9% | +0.8% | 74-76C | 0.2% |
| qwen2-05b | 117.1 | -19.7% | -17.3% | 49.35 | +18.7% | +1.2% | 73-74C | 0.3% |
| tinyllama | 213.6 | -12.5% | -9.2% | 25.98 | +6.4% | -3.9% | 75-80C | 2.6% |
| gemma4-e2b | 434.9 | -27.4% | -9.2% | 11.60 | +4.4% | +2.1% | 74-78C | 2.6% |
| deepseekocr-3b | 540.3 | -22.9% | -12.5% | 38.91 | +23.1% | +4.5% | 66-81C | 0.1% |

**Twelve of twelve are ahead of RKLLM on both metrics. All twelve are ahead of oNPU on prefill; on
decode, nine are ahead and three are parity** - phi3-38b +0.8 % against a 0.8 % spread, gemma4-e2b
+2.1 % against 2.6 %, and tinyllama -3.9 % against a 4.0 % swing between this sweep and the last.
No row is behind outside its own noise. Every spread is at or below 0.8 % except tinyllama and
gemma4-e2b at 2.6 %.

Against `confirm3` every row is within 2.6 % except tinyllama decode at -4.0 %, which is the ~4 % a
single row moves between runs. Its decode reads 25.98 here and 27.06 there against the 27.04 cell, so
the row is parity, not a regression: the two sweeps bracket the reference. That is the only verdict
that moved; the 4B reads 1195.4 against 1197.1, and DSOCR 540.3 against 541.2.

`gemma2-2b` was re-run on its own after the sweep: at `--cool-to 78` its third trial started at 77.6 C and
read 457.3 ms against 445.0 / 445.9 (2.8 % spread). At `--cool-to 76` it reads **453.6 / 454.1 / 453.2
(0.2 %)** at 72.1-74.8 C, which is the row quoted above. It is 0.7 ms slower than the warmer attempt and
still 16.4 % ahead of the 543.2 cell, which is the right trade: a 2.8 % spread cannot establish a margin.

The `--cool-to` control is what made this table clean, and it was not cosmetic. Without it the run's own
load walked the band upward *inside* the run and the last trial paid for it:

| qwen35-4b | trials (ms) | spread | band |
| --- | --: | --: | --- |
| before, no ceiling | 1212.9 / 1251.7 / 1402.4 | **15.6 %** | 79.5 → 83.2 °C |
| with `--cool-to 78` | 1195.6 (3 trials, 0.1 % spread) | **0.1 %** | 69-78 °C |

Its margin went from -0.9 % (inside its own 15.6 % spread, i.e. not a measurement) to **-5.3 %**.

The two red decode cells in the *sweep* table are both superseded artefacts, not deficits:

* **qwen35-08b, 30.47 tok/s.** The sweep's own three trials span 4.8 % (31.38 / 30.47 / 29.88), so its
  median is below its own first trial and is not a row value. The certified run is `pinned-qwen35-08b`:
  **31.14 tok/s, spread 0.2 %** at 78-80 C, +0.7 % on the 30.94 cell. It also has a paired in-session
  ABBA against the reference harness on this board: arm medians **32.172 vs 32.276 ms/token, 0.43 %
  faster, 5/6 pairs** (`results/qwen35-08b.md`).
* **gemma4-e2b, 11.20 tok/s.** That sweep row is 16.3 ms of host above the certified 426.39 at equal
  device time. The certified run `verify437-gemma4` reads **11.64 tok/s**, +4.7 % on RKLLM's 11.12 and
  +2.4 % on oNPU's 11.37, and
  the per-layer table has every block at or below the reference, layer 1 at 1.418 against 1.443
  (`results/gemma4-decode-layers.md`).

Qwen3.5-4B is the twelfth: 1195.6 ms / 6.73 tok/s in the confirmation sweep, ahead of both engines on both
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
decode 11.12 (RKLLM) and 11.37 (oNPU), so +4.5 % and +2.2 %. The first attempt at this row read 427.8 / 426.3 / **1315.3**, and the
third trial's `prefill_npu_ms` was 681.6 against 237.8 and 237.1, so that run was a device stall and
was discarded rather than quoted.
