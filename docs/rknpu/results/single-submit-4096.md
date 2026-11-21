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

Allocation flags, register recipe, core split, weight layout and submit path are identical. Domain,
contiguity and within-domain offset together account for **~6 us**, not 60.

## 8. The blind spot that remains

Our **in-model** device time for the fused calls is still unmeasured. Wiring `stats[7]` to the packed
C `Submit.user` field produced 702.8 us/submit against a 719.8 us ioctl wall — that field is not the
driver's `hw_elapse_time`, so the edit was reverted. The C struct must be aligned to the driver's
`struct rknpu_submit` (the autogen layout) and the correct field read before the number means
anything.

Until that is fixed, the two possibilities are:

1. our in-model device time is ~399: the 60 us is a physical placement/state effect not reachable by
   domain, contiguity or offset, and 153 is not yet reachable;
2. our in-model device time is ~340 and the 403.4 is queue/submit wall: the gap is scheduling, and
   the fix is in the host loop, not the weight stream.

The next step is (2) vs (1): fix the struct offset, read `stats[7]` in-model, then decide.
