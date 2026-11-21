# K-split (k=4096 -> 2x2048, shared scale) — gate status

> **Superseded by `k-split-gate.md`.** This is the earlier, narrower record. Its "Next" hypothesis
> (that the mismatch came from how the second program is delivered inside the capture) was tested and
> rejected; the later probe was itself invalidated by a payload-scale mismatch. The current state,
> the control gate, and the reference precedent are in `../k-split-gate.md`.

## Kernel level: exact

`_fused_split_pair` against `packed_matmul_int8_fused` on the same 2560x4096 weight:

```
byte-equal vs single tile: True   max|diff| 0
int32 planes A+B == single: True  max int diff 0
```

Two 2048-deep submits read windows of one 4096-deep payload (one row scale), the planes are summed
in C, dequantised once. Addresses are the CPU mappings (`buf.addr`); passing `.dma` to the CPU
dequant is what segfaulted first.

## In-model: FAILS, and the control isolates it

Frozen reference: `ref/fused.json`, from this tree with `K_SPLIT_4096 = False`
(`--tokens 128 --steps 3 --context 139`).

| arm | result | detail |
| --- | --- | --- |
| `K_SPLIT_4096 = False` | **GATE OK** | 3 ids identical, `max|diff| 0` vs stock |
| `K_SPLIT_4096 = True` | **GATE INVALID** | abs-sum 379552 vs 381441 (earlier run; current logged gate `../gate-split1.log`) |

So the additions are inert when off, the reference is valid, and the mismatch belongs to the split
path. The kernel is bit-exact, therefore the difference is in how the second program is delivered
inside the `@function` capture: the dequant's params block is a raw CPU BUFFER whose content is the
plane addresses, and replay substitutes buffers by slot. Unverified hypothesis, stated as one.

Instrumentation note: `_fused_split_pair` initially bypassed `FUSED_INPUT_DTYPES`, so the run
printed 216/489 dtypes against the reference's 240/561 -- exactly the 96 split calls. A counter that
one path does not increment is a blind spot; it is now incremented.

## Next

Superseded: the payload diff showed the deferred off arm read a different activation
(scale 0.0156404 vs 0.0155481, 487/4096 codes), so the earlier comparison was invalid. The next
measurement is an input dump from the split's own C, in `../k-split-gate.md` section 4.
