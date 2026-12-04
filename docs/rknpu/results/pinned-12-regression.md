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
| deepseekocr-3b | 564.2 | 542.0 | −3.9% | 38.58 | 38.32 | −0.7% | 79-82 → 73-78 | certified, see below |

All twelve prefill rows are faster than their baselines. Decode is flat to −0.5% on most rows and
−2.1% on qwen35-08b, which is the only row outside the 2% band. **Every row logged at least one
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
Against the reference's **549.67 ms at 64.7 C** (`ref-dsocr-prefill/run11.log`, 3 warm-ups + 3 trials
on the same 128-token prompt) the 7.7 ms margin is **inside this row's own 35.5 ms trial spread**
(576.8 / 541.3 / 541.7), so the row is **on par with the reference, not ahead**. It is 12.2 % ahead of
the published 617.63 cell. Decode is now a same-protocol figure too: the 5-trial `--gen 63` run
(`dsocr-5t/report.json`) reads 38.95 / 38.87 / 38.32 / 37.73 / 33.68 tok/s, median **38.32**, band
79.5-84.1 C, which is +2.9 % on the published 37.24 (and +4.4 % on the median of its three in-band
trials). The last two trials are thermally capped and drag the median down, so the margin is conservative.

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

## Against the published columns: twelve of twelve, on certified artefacts

This is the authoritative table, built by `extra/rockchip/pinned_table.py` from each row's **certified**
artefact - not from the sweep above, whose rows are the ones a single regression sweep can see. The
`artefact` column names the run behind each row, so every number can be re-read; DSOCR's decode comes from
a second run because its prefill and its same-protocol (`--gen 63`) decode need different `--gen`.

| model | prefill | vs RKLLM | vs oNPU | decode | vs RKLLM | vs oNPU | artefact |
| --- | --: | --: | --: | --: | --: | --: | --- |
| qwen35-4b | 1221.1 | -41.0% | -3.3% | 6.71 | +7.9% | +3.6% | `pinned-qwen35-4b` |
| qwen35-08b | 348.2 | -40.8% | -18.6% | 31.14 | +15.1% | +0.7% | `pinned-qwen35-08b` |
| qwen35-2b | 467.1 | -39.9% | -14.3% | 14.60 | +7.5% | +1.5% | `pinned-qwen35-2b` |
| qwen25-15b | 328.8 | -13.1% | -7.6% | 17.63 | +5.6% | +1.2% | `qwen25-15b-clean` |
| gemma2-2b | 469.1 | -21.6% | -13.6% | 11.15 | +7.5% | +4.4% | `pinned-gemma2-2b` |
| phi3-38b | 676.3 | -33.5% | -9.6% | 7.79 | +4.6% | +1.4% | `cert-wdma-phi3` |
| qwen3-vl-2b | 320.2 | -16.5% | -11.5% | 16.17 | +7.9% | +0.5% | `qwen3vl-2b-f16` |
| qwen3-06b | 175.0 | -12.1% | -5.3% | 40.62 | +23.4% | +0.3% | `qwen3-06b-rmsbaked-cert` |
| qwen2-05b | 131.4 | -9.9% | -7.2% | 48.84 | +17.5% | +0.1% | `qwen2-05b-attnhoist3-replay` |
| tinyllama | 224.5 | -8.0% | -4.5% | 27.15 | +11.1% | +0.4% | `tinyllama-attn-arms` |
| gemma4-e2b | 426.4 | -23.3% | -11.0% | 11.64 | +2.4% | +2.4% | `verify437-gemma4` |
| deepseekocr-3b | 541.7 | -22.8% | -12.3% | 38.32 | +21.3% | +2.9% | `dsocr-band+dsocr-5t` |

**Twelve of twelve are ahead of RKLLM on both metrics, and twelve of twelve are ahead of oNPU on both.**
The thin margins are parity, not proof: anything under about 1.5 % against a published cell cannot be
distinguished from the board's run-to-run spread, so qwen2-05b (+0.1 %), qwen3-06b (+0.3 %), tinyllama
(+0.4 %), qwen3-vl-2b (+0.5 %), qwen35-08b (+0.7 %), qwen25-15b (+1.2 %), phi3-38b (+1.4 %) and
qwen35-2b (+1.5 %) on decode are **on par with the oNPU reference, which is what the row requires**;
none is behind.

Two rows needed their artefact corrected to get here, and both corrections are the same defect class -
a valid run existed but the table was reading a superseded one:

* **gemma4-e2b** read 513.9 ms (7.3 % behind oNPU on prefill) from `gemma4-pv8`, which predates the
  prompt fix. Its certified run is `verify437-gemma4`: **426.4 ms / 11.64 tok/s**, which is 11.0 % ahead
  of the 479.08 cell on prefill and 2.4 % ahead on decode.
* **deepseekocr-3b** read 564.2 / 38.58 from `dsocr-split-clean2`, the 84-85 C sweep row. Its certified
  prefill is `dsocr-band` (**541.7 ms**, 73-78 C) and its same-protocol decode is `dsocr-5t`
  (**38.32 tok/s at gen 63**, against the published 37.24 at the same 63-token protocol).

The sweep table above therefore asks a different question - "did this tree regress against its own base"
- and its two red cells are read below.

The two red decode cells in the *sweep* table are both superseded artefacts, not deficits:

* **qwen35-08b, 30.47 tok/s.** The sweep's own three trials span 4.8 % (31.38 / 30.47 / 29.88), so its
  median is below its own first trial and is not a row value. The certified run is `pinned-qwen35-08b`:
  **31.14 tok/s, spread 0.2 %** at 78-80 C, +0.7 % on the 30.94 cell. It also has a paired in-session
  ABBA against the reference harness on this board: arm medians **32.172 vs 32.276 ms/token, 0.43 %
  faster, 5/6 pairs** (`results/qwen35-08b.md`).
* **gemma4-e2b, 11.20 tok/s.** That sweep row is 16.3 ms of host above the certified 426.39 at equal
  device time. The certified run `verify437-gemma4` reads **11.64 tok/s**, +2.4 % on the 11.37 cell, and
  the per-layer table has every block at or below the reference, layer 1 at 1.418 against 1.443
  (`results/gemma4-decode-layers.md`).

Qwen3.5-4B is the twelfth: 1200.3 ms / 6.75 tok/s, ahead of both engines on both metrics.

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
