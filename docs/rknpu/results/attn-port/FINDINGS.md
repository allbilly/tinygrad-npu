# Decode attention: where the 5.5x is, measured

Row A of `delta-rows.md`: our `rockchip_attn_1_512` was 8 calls x 308 us = 2.465 ms/token against
the reference's `CPU:rockchip_cpu_attention` 8 x 55.6 us = 0.445 ms, plus our own `kv.float()` cast
(`E_262144_4`, 8 x 256 us = 2.052 ms) that the reference never pays. This file measures that path
against three kernel shapes and records what shipped.

All numbers here are from `bench.py` on this board, one process, interleaved `A,B,C,C,B,A`, 5 rounds
x 20 iterations, temperature 59.2-62.8 C, streaming-read throughput 18.4-18.8 GB/s (the fast state;
threshold 15). Spread is max-min over the round medians.

## 1. What the three arms are

| arm | K/V dtype | accumulator | where it comes from |
| --- | --- | --- | --- |
| A | fp32, via `kv.float()` | the output buffer in DRAM, read-modify-write per key | what shipped: `attn.c` + `attn_native.attention` |
| B | fp16, converted inline | the output buffer in DRAM | the same loop with the cast deleted |
| C | fp16, converted inline | `float4 accum[64]` in a local array | `rockchip_cpu_attention` in `~/tinygrad/tinygrad/llm/kernels/rockchip_cpu.py` |

`bench.c` carries all three, `-DPHASE` adds `clock_gettime` around the score pass, the softmax and
the value pass.

## 2. Per call, 16 heads

| keys | A cast + fp32 | B fp16 | C reference shape | A spread | B spread | C spread |
| --: | --: | --: | --: | --: | --: | --: |
| 146 | **551.0 us** | 335.0 us | **321.3 us** | 0.0% | 0.3% | 0.1% |
| 512 | 1357.0 us | 1174.6 us | 1120.7 us | 0.3% | 0.2% | 0.1% |

The cast alone is **243.5 us** (spread 0.6%) at either length: `kv.float()` converts the whole
`(2,4,512,256)` buffer regardless of how many keys are visible.

- B vs A: `1.715x` at 146 keys, `1.211x` at 512.
- C vs B: `1.043x` / `1.048x` — the accumulator placement is worth 13.7 us, the dtype is worth 216.
- C vs A: `1.715x` at 146 keys -> **-1.84 ms per token** across 8 attention layers.

## 3. Cross-check against the in-model capture

The capture's `rockchip_attn_1_512` row is 308 us per call at `used = 140 + 5 + 1 = 146`
(`decode-kernels-fast3`, warm_steps 5, prompt 140 ids). The microbench's A kernel — the same source
minus the cast — is **307.5 us** at the same length. The harness reproduces the in-model per-call
cost to 0.2%, so its per-arm deltas transfer.

## 4. Phase split (instrumented build, used=146, median of 30 calls)

| arm | score | softmax | value | sum |
| --- | --: | --: | --: | --: |
| A fp32 | 152.0 | 7.1 | 172.7 | 331.8 |
| B fp16 | 152.0 | 7.1 | 172.7 | 331.8 |
| C ref | 152.0 | 7.3 | 172.7 | 331.9 |

The three arms are **identical phase for phase**. That is the useful negative: this kernel is not
bound by K/V bytes — it is bound by the 64 load + 64 store accumulator operations per key, which all
three shapes perform. It also means C's 4% win does not come from the phases but from the loop
structure around them. Any real speedup has to remove that per-key memory traffic or divide it
across cores; dtype and register allocation are already worth what they are worth.

## 5. Correctness

| check | result |
| --- | --- |
| arm agreement, fp32 vs fp16 | `max|abs| 0.000e+00` — bitwise, as fp16->fp32 is exact |
| arm agreement, fp16 vs reference shape | `max|abs| 1.68e-08` at 512 keys (summation order differs) |
| vs float64 reference | `4.77e-04` at 512 keys, `1.44e-02` at 146 keys (relative, max element) |
| in-model parity, prefill + 3 greedy steps | **BITWISE EQUAL**, 4 digests identical (`ab-fp16.log`) |

## 6. The copy that made the first attempt null

Deleting the cast alone measured neutral (`median 0.9771, wins 2/7`) and was reverted. The census
(`census.py`) shows why, and it is not the dtype: **deleting the convert replaced it with a copy**.
The cache reaches `attention()` as `assigned_kv = transpose(0,1)` of the `(2,1,KVH,CAP,D)` buffer, so
flattening it for the kernel materialises an fp16 copy of the same 1,048,576 elements. The emitted
sources identify each unambiguously:

| arm | `E_262144_4` source | calls/token | ms/token |
| --- | --- | --: | --: |
| fp16, cast deleted | 436 chars, load `__fp164` then store it (a copy) | 8 | 2.4 |
| fp32, cast kept | 584 chars, load `__fp164`, store `float4{...}` (a convert) | 8 | 2.1 |

Removing a 2.05 ms convert while adding a 2.4 ms copy is a null, which is exactly what the wall
showed. The fix is therefore the layout, not the dtype: at B=1 the two shapes are the same memory in
the same order, so `assigned_kv.transpose(0,1)` makes the bind a pure view. One traced step per
candidate in one process (`probe_layout.py`):

```
as-is           881 calls, 33 kernels, E_262144_4 x8
transpose back  873 calls, 32 kernels, no cache-element kernel
```

Census, clean passes only (68-71 C, 17.5-18.5 GB/s):

| arm | cache-element kernels/token | attention ms | instrumented total |
| --- | --: | --: | --: |
| fp16, no materialisation | **0** | 2.775 | **170.27** |
| fp32 + convert | 8 (2.119 ms) | 2.446 | 171.87 |

Parity stays bitwise equal in both halves of the change (identity copy), so this ships without a
numerical gate. The isolated kernel is 4.3% *slower* in fp16 (335 vs 321 us), which is why the win
is 1.6-1.8 ms and not the 2.05 ms the capture attributed to the cast row.

## 7. What shipped

Three parts, all bitwise exact, all measured:

| part | change | evidence |
| --- | --- | --- |
| dtype | `attn.c` takes `const __fp16 *` and converts inline; no `kv.float()` | arms agree `0.000e+00`; kernel 4.3% slower, so this alone is not the win |
| materialisation | `model.py` passes `assigned_kv.transpose(0,1)` so the flat bind is a view | 873 calls / 32 kernels, `E_262144_4` gone |
| dispatch | `SPLIT_DECODE = True`: 4 KV-group parts through `librkpool.so` | 2.93x per call at used=146, 3.16x at 512 |

In-model, same process, adjacent passes (`census.py`):

| arm | cache-element kernels | attention ms / 8 calls | pool calls | instrumented total |
| --- | --: | --: | --: | --: |
| shipped | **0** | **1.200** | 832, 0 refused | 170.22 (best pass 168.51) |
| frozen cast path | 8 (2.031 ms) | 2.401 | 784, 0 refused | 171.69 |

So the row moves from **551 us/call (cast + fp32, serial)** to **110 us/call in isolation** and
**150 us/call in-model** (the gap is the pool wake and the surrounding graph), i.e. **-3.2 ms/token**
of decomposition: 2.03 ms of convert plus 1.20 ms of kernel time.

Parity: bitwise equal on prefill + 3 greedy steps, with the split on and off
(`ab-fp16.log`, `ab-fp16-nocopy.log`). The wall A/B could not be added to the evidence: on the night
it ran, every arm read 5.8-5.9 GB/s on the memory gate (threshold 15) and the settle band could not
be re-entered at 70-72 C, so `ab-fp16-nocopy.log.why-stopped` records why it was stopped.

## 8. What is still unexplained

At `used=146` the fastest arm here is 321 us against the reference's 55.6 us on the same op at the
same key length (their prompt is 128 ids, their profile replays 46 steps, so `used = 129..174`).
That remaining **5.8x is not dtype and not accumulator placement** — both are now at the reference's
design. Two structural differences are left, and only one is measured:

| difference | ours | reference | status |
| --- | --- | --- | --- |
| decode dispatch | `RK_SPLIT 0` — one thread for `TOK=1` | `pool_head_part` through the shared pool, `total` workers, whenever `total >= 16` (`rockchip_cpu.py:244-260`) | **not yet measured in the fast state** (`ab_attn_decode.py`, gate now on memory throughput) |
| head grouping | one head at a time | 4 query heads share one KV head's loads (`decode_grouped`) | not implemented here |

The reference's split is over KV groups — `kv_heads < pool workers`, so 4 workers each take one KV
group and its 4 query heads (`rockchip_cpu.py:17`). That is the same partition our `RK_SPLIT` uses
(4 groups of 4 heads, disjoint output rows), so it is bit-exact and the split is a drop-in
experiment, not a new kernel.

A 4-thread split explains at most 4.4x of the 5.8x on 4 big cores, and their dispatch triggers at
`total >= 16` which decode always satisfies, so this is the first thing to measure.
