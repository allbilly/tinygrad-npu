# Vendor INT8 matmul vs our body, at prefill m

`extra/rockchip/probe_vendor_matmul.py`, librknnrt from
`/home/orangepi/tg-exp-jit/ref/npu/include/librknnrt.so`, `RKNN_INT8_MM_INT8_TO_INT32`, normal
layouts, `RKNN_NPU_CORE_ALL`, median of 25 runs after 5 warm-ups. Ours is the device time from the
driver counter (`probe_task_cost.py`).

| shape (m, n, k) | vendor µs | vendor TFLOP/s | ours µs | ours TFLOP/s | ratio |
| --- | --: | --: | --: | --: | --: |
| 1, 896, 9728 (decode, M413) | 795.7 | 0.02 | 290 | 0.06 | 2.74x |
| 128, 4096, 1536 | 1566.8 | 1.03 | 759 | 2.12 | **2.06x** |
| 128, 8192, 1536 | 3852.3 | 0.84 | 1432 | 2.25 | 2.69x |
| 128, 12288, 1536 | 7204.1 | 0.67 | 2529 | 1.91 | 2.85x |

## What this settles

The device hypothesis was: to reach the published 479.08 ms with our host (261.56 ms) the NPU body
would have to be 14-21% faster than our 1.91-2.25 TFLOP/s. **No body on this board is.** The vendor
API is 2.06-2.85x slower at every shape, and its rate *falls* with width (1.03 -> 0.67 TFLOP/s),
the opposite of what a 14% win would need.

Ours also matches the recipe's own ceiling: m=64 with 3 cores reads 2.11 TFLOP/s (381.6 us at
(64,4096,1536)), so the ~2.1 TFLOP/s is the array, not a tiling choice.

## What is left

`539.46 = 277.90 device + 261.56 host`, and every host class has been read to its floor
(elementwise 74.19 at 8.5 cycles/element for `E_524288_3`, norm 14.33 at 3.7 cycles/element with
~2.0 of it a vectorised divide, attention 56.74 at 46% of fp32 peak): the plausible host headroom is
~20 ms. The best case this tree can reach is therefore ~518 ms, 39 ms above the published cell.

So gemma4's published prefill implies **~22% less device work**, not a faster body. The obvious
candidate for "less work" is the elastic FFN width, and it is **refuted by the weight bytes**:

| | bytes |
| --- | --: |
| ours (`cert-mrowsoff-gemma4b/report.json`, `npu_weight_bytes`) | 2 293 235 712 |
| the reference's placement dump (`packed_weight_bytes`) | 2 293 235 712 |

Identical, so the reference runs the same per-block FFN widths and the same prefill FLOPs as we do.
Both of gemma4's explanations are now closed: not a faster vendor body (measured, 2.06-2.85x slower)
and not a smaller computation (same weights).

## The one body never timed

The reference does not use the vendor API - it uses its own port, the ancestor of this tree's. So the
remaining possibility is that **their int8 emitter is faster than ours** at m=128: theirs is
`~/tinygrad/tinygrad/llm/kernels/rockchip_int8.py` (`RockchipInt8Linear`,
`RockchipInt8FeedForward`), and the same 2.29 GB of weights means the FLOP count matches, so a 22%
difference can only be the register recipe's MAC rate. Our body is 1.91-2.25 TFLOP/s; theirs would
need ~2.3-2.5. That is the next measurement, and it needs their tree's own entry point, not ours.

## The reference tree's own Linear, and why this instrument cannot bound it

`extra/rockchip/probe_ref_int8.py`, `PYTHONPATH=/home/orangepi/tinygrad PYTHONDONTWRITEBYTECODE=1`,
`RockchipInt8Linear(src, "on", "on", 4096).prepare()` then `lin(x)` at (128, 4096, 1536):

```
reference RockchipInt8Linear 128x4096x1536: wall 10825.9 us  (>= its device time)  0.15 TFLOP/s
ours: device 759 us, 2.12 TFLOP/s
```

10.83 ms of wall for a 759 us device op is 14x our whole call. A standalone `__call__` is not how
their Linear is driven - inside their model it runs in a captured forward with prepared plans and a
chained submit - so this bounds their device only from above and tells us nothing about the body.
**Do not read it as "the reference body is slow".** The measurement needs their captured path: run a
staged probe from `~/oNPU` on gemma4 and take the `submit_count` delta per prefill, or instrument
their `ops_rockchip` task submission, rather than wrapping the Linear by hand.
