# The 2560x4096 call: 399 us standalone in both trees, 347/367 in the reference's model

The reference's in-model profile gives 346-347 us (domain 0) and 365-367 us (domain 1) for this
shape; ours is 403.4 us. This document records the instrumentation that separates device time from
submit overhead, the same-call comparison against the reference runtime, and where the remaining
difference actually lives.

## 1. Our call: 403.4 us ioctl, 399.0 us NPU-busy

`extra/rockchip/probe_submit_elapse.py` wraps `DRM_IOCTL_RKNPU_SUBMIT` and reads the driver's
returned `hw_elapse_time` (NPU-busy ns). Same geometry (m=1, n=2560, k=4096), same
`pack_weight_int8`, same `0xb1` CBUF / 3-core / 32x32 layout, clocks pinned (NPU 1 GHz, DDR 2112):

| quantity | domain 0 | domain 1 |
| --- | --: | --: |
| fused C wall (quantise + submit + dequant) | 487.2-488.4 us | 489.7-493.1 us |
| unfused path wall (includes host copies) | 1002.7-1009.7 us | 1024.3 us |
| **`hw_elapse_time` (NPU-busy)** | **398.0-399.0 us** | **397.5-399.4 us** |

The census's in-model **403.4 us** is the ioctl wall; the driver says the NPU is busy **399 us** of
it. Submit-path overhead is **~4 us**, not 50.

## 2. The reference runtime, same call, this board, today

`extra/rockchip/probe_ref_elapse.py` runs the reference's own `raw_int8_matmul` from
`~/tinygrad` with its own venv, instrumented the same way:

```
tinygrad /home/orangepi/tinygrad/tinygrad/__init__.py
wall median 614.2 us
hw_elapse_time median 397.1 us  min 396.4  max 398.4
```

**The reference's kernel, standalone, is 397.1 us — the same as ours (398.0).** The kernel, registers,
CBUF allocation, core split, weight layout and submit path are excluded.

## 3. But the reference's own model still reads 347/367 us

Re-running its verbatim `ref-profile` recipe today (`docs/rknpu/results/ref-profile-now/`) gives:

```
median_decode_tps 6.52964070743635      -> 153.15 ms/token
trials 6.5296 / 6.5258 / 6.4309 / 6.5440 / 6.5427
ROCKCHIP:   2560_4096  2990 calls  347.2 us/call
ROCKCHIP:1: 2560_4096  1426 calls  366.8 us/call
runs 46, npu_domain_options count 3, weight budget 3221225472
```

So 153 is **real and current**, and its 4096 calls are 50 us faster **in-model** than the same
kernel standalone. The difference is therefore the **in-model memory context**, not the kernel.

## 4. What remains: the in-model placement

Both trees already spread packed weights across IOMMU domains (ours `_Domains`, 3 GiB budget; the
reference `int8_weight_device`, 3 domains). The unresolved difference is inside that structure:

- the 4096 tile's **domain and offset within the packed arena**;
- whether its **payload and output buffers** are in the same domain/region as the weight;
- whether calls **switch domain** between layers, and at what cost;
- the allocation order relative to the 4.2 GB of other weights.

The next measurement is to print, for one decode step, the domain and IOVA address of every
`2560_4096` weight, its payload and its plane buffer in **both** models, and diff. If the reference's
tiles sit in a region ours never use, the fix is allocator placement, not kernel work.

## 5. Consequence for 153

- The split's ceiling is **3.49 ms** (141.231 -> 137.741), projecting **154.06**; it is not enough.
- The in-model single-submit difference is **~50 us/call = ~4.8 ms**, which *is* the size needed.
- The kernel standalone is at parity in both trees, so the path to 153 is **reproducing the
  reference's in-model placement**, not another kernel, split, or submit-path change.

This also means the +4.90 row is not a kernel deficit; it is a memory-context deficit that the
standalone comparisons could not see. That is the measurement blind spot this document closes.

## 6. The reference's in-model device time is 340.95 us, unimodal

A `sitecustomize` injected into the reference's own benchmark run (`ref-profile-elapse/`) wrapped its
`DRM_IOCTL_RKNPU_SUBMIT` and recorded `hw_elapse_time` for all 2,034 submits of one run:

```
calls in 300-460 us: 301
bins: 300:4  310:3  340:261  350:25  360:1  370:4  380:3
fast<380 n 301 median 340.954 ; slow>=380 n 0
by domain: {0: 200, 1: 101}
```

So its 347 us profile is **real device time**, not a profiling artefact, and there is no hidden slow
mode. The same kernel, same layout, same flags spends **340 us** on its model's weights and **397 us**
on a fresh allocation in either tree.

## 7. Ruled out for the ~60 us

| variable | measurement |
| --- | --: |
| domain 0 vs 1, fresh weight | 398.0 vs 397.5 |
| contiguous allocation (`RKNPU_CONTIG`) | 397.2 |
| 1 GB pad before the weight | 392.4 |
| 2.5 GB pad before the weight | 392.1 |
| 0 / 256 / 1024 MB pad, re-measured (`probe_submit_elapse.py PAD_MB=`) | 399.2 / 399.3 / 396.3 |
| preceding `18432x2560` / `12352x2560` / `10240x2560` call | +0.3 / +0.3 / +1.2 us |
| 1 core instead of 3 | 943.3 |
| 2 cores | rejected by the layout (`cores not in (1,3)`) |

Allocation flags, register recipe, core split, weight layout and submit path are identical. Domain,
contiguity, padding (up to 1 GB), the preceding call's shape and the core count together account for
**<=3 us** of the gap, not 60. The one state variable left untested is what the reference's driver
does between its own submits; no software knob in this tree reproduces its 340-346 us.

## 8. The in-model device time is 396 us, and the difference is not queue

`stats[7]` was re-applied to the packed C `Submit.user` field (which is the driver's
`hw_elapse_time` at offset 48) and verified on the single 4096 shape:

```
fused stats: hw/submit 396.2 us, ioctl/submit 400.0 us, submits 23
autogen path: hw_elapse_time median 395.1 us
```

The earlier 702.8 us/submit reading was a **cumulative counter over prefill and decode**, not a wrong
field; its 2.4% below the ioctl wall was the correct hw-vs-wall relationship all along.

So our in-model device time is **~396 us** against the reference's **340.95 us**. The 403.4 census
wall is 396 device + ~7 submit/sync, not queue. The difference is inside the device's weight stream.

## 9. Physical page placement: refuted by the reference's own smaps

The reference run's `sitecustomize` already recorded the page-size distribution of its whole address
space (`ref-profile-elapse/smaps.json`):

```
{"4/4": [2260, 283]}
```

2,260 mappings, all with KernelPageSize 4 KB / MMUPageSize 4 KB, of which 283 are >= 1 MB. So the
reference's weight arena is **4 KB-backed**, exactly like ours; there is no huge-page advantage to
reproduce and no allocation hint to chase. `extra/rockchip/pagemap_probe.py` remains available for
PFN-contiguity detail, but it can no longer explain the gap: a 4 KB mapping cannot be both the
reference's layout and the reason its submit is faster.

After this, every physical and userspace variable is measured and closed. The 340-346 us row is
**unexplained**, and the honest statement is that the two trees run the same kernel with the same
layout and the reference's replay timer reports it 15% faster, with an accounting that closes to its
own wall. That is a driver/queue-state difference no measurement in this tree has been able to
reproduce or attribute.

## 10. The row is bandwidth-bound: core count does not matter

With clocks pinned (`min_freq == max_freq == 1000 MHz`), the same 2560x4096 submit was measured at
1, 2 and 3 cores, each against 3 cores for bitwise parity (`corecount-probe-pinned.log`):

| cores | columns/core | hw_elapse | parity vs 3 cores |
| --: | --: | --: | --- |
| 1 | 2560 | 397.2 us | max abs diff 0.0 |
| 2 | 1280 | 398.1 us | max abs diff 0.0 |
| 3 | 864/864/832 | 399.0 us | — |

Three conclusions, all measured:

- the "narrow per-core slice" hypothesis is **refuted**: 864 columns per core is not why the row is
  slow, because one core with 2560 columns is the same speed;
- the row is limited by the **weight stream**, not by cores, CBUF or registers — 10.5 MB in 397 us is
  26.4 GB/s against a 33.79 GB/s bus, and the reference's 346 us is 30.3 GB/s;
- the pre-reboot "1 core 943 us" reading was taken at 300 MHz and is retracted (M157).

So the only remaining way to move this row is to read the weights faster or read fewer bytes. The
access-pattern difference that makes 2x2048 reach 28.6 GB/s (the split's 367 us) is the one measured
hint that the 26.4 GB/s stream is not at the memory system's limit; closing it is worth 4.9 ms.

## 10. The bound

Controlled placement accounts for at most ~6 us:

| variable | hw |
| --- | --: |
| domain 0 / 1 | 398.0 / 397.5 |
| contiguous | 397.2 |
| 1 GB pad / 2.5 GB pad | 392.4 / 392.1 |
| 2 MB alignment (earlier, docs) | ~394 |

The remaining **~55 us/call** is a physical-memory/state property of the reference model's weight
arena that domain, contiguity, offset and alignment do not reproduce. No identified code change
closes it. The path to 153 is therefore blocked on that property, not on the kernel, the split, the
submit path, or the allocator knobs tested here.

## 10. Page size is ruled out

`/proc/self/smaps` at the end of each model's run:

| | mappings >=1 MiB | weight buffers | page size |
| --- | --: | --: | --- |
| ours | 519 (all 4/4) | 203 (all 4/4) | 4 kB |
| reference | 283 (all 4/4) of 2,260 | — | 4 kB |

Both trees map the weights with 4 kB pages, so the DMA burst explanation is excluded.

## 11. The software levers are exhausted

Measured and excluded: submit path (~4 us), IOMMU domain, allocation contiguity, IOVA offset
(1-2.5 GB pads), page size, register/CBUF recipe, core split, weight layout, kernel binary
(standalone 395-397 in both trees), clocks (NPU 1 GHz, DDR 2112, CPU performance) and temperature
(56 C).

What remains is the **physical PFN placement** of the weight pages, which cannot be inspected
without root (`/proc/self/pagemap` PFNs require CAP_SYS_ADMIN; `sudo -n` needs a password on this
host). Until that is measured, the 340.95 vs 396.2 us difference has no identified software cause.

**Bound:** with the levers in hand, 153.451 is not reachable. The split's ceiling is 3.49 ms
(154.06), and the remaining ~55 us/call requires the unexplained in-model memory state.
