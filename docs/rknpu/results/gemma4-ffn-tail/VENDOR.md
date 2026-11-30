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

So gemma4's published prefill implies **~22% less device work than this recipe performs**, not a
faster body. The elastic FFN width is the one candidate that fits: the checkpoint carries
`feed_forward_length` per block (15 x 6144, 20 x 12288), and a recipe that runs the narrow width
where the model allows it would cut prefill FLOPs while leaving decode bandwidth (and therefore
decode tok/s) unchanged - which is exactly the observed shape, decode at parity and prefill behind.
That is a hypothesis about a different computation, not about our kernels, and it is not yet tested.
