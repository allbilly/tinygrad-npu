# norm-into-quantise: the exact patch for `npu_linear.py`

Target: Qwen3-0.6B's two hidden-size norms per layer (~0.17 ms/token). The graph computes the norm as
`(x / denom) * w` in `E_256_4` and then the fused Linear's `qz_row` quantises the result. Folding the
normalisation into the quantise removes that kernel; it is the reference's `ONPU_NORM_QUANT`.

Bitwise by construction: the emitted kernel already reads each element twice (max scan, then codes), and
both passes compute the same `(x/denom)*w` in fp32 with one divide then one multiply, so the values the
quantiser sees are identical to the ones the graph wrote to memory.

## 1. `_FusedKey` (after `residual: bool = False`)

```python
    # Consume the activation BEFORE its rmsnorm: the quantise applies `(x/denom)*w` on the fly, so the
    # graph can skip `attn_norm`/`ffn_norm` and its `E_256_4` pass. params[11] = fp16 weight,
    # params[12] = one fp32 denominator per row (written by the graph's r_256_4 reduce). Reusing the
    # two probe-only slots keeps the params array at 13 entries, so no allocation moves (M150).
    norm: bool = False
```

## 2. `_fused_plan(...)`: add `norm: bool = False` to the signature, append `norm` to the key tuple,
   and pass `norm=norm` into `_FusedInt8Plan(...)`.

## 3. `_FusedInt8Plan.__init__(..., norm: bool = False)`: `self.norm = norm` (nothing else changes -
   the params array already has the two slots).

**Correction after landing the plumbing (57d48e3c8): only the weight can be a param.**
`params[]` is a block of static u64s written at plan build (`params[9]` is the skip-quantise word,
`params[10]` the split task address), so `params[11] = weight` is fine - the norm weight is a model
constant - but `params[12] = denominator` is **not**: the denominator is a per-row graph intermediate
that changes every token. It has to ride as a **program input**, the same way the residual does
(`self.program.call(out.uop, x.uop, self.params, residual.uop)`, `npu_linear.py:1040`).

The cheap shape of that: the qkv and gate/up plans never take a residual, and the down plan never
takes a norm, so **one extra input slot (index 3) can serve both** - `args[3]` is the residual when
`key.residual`, the denominator when `key.norm`, and the key already distinguishes them. That keeps
`_fused_program` at two shapes (3 inputs, or 4 when either flag is set) instead of four.

## 4. `_fused_source`, in the `_QZ_HELPER` block (before `#if defined(__aarch64__)`)

```c
/* Scalar twin of `qz_row` that normalises first. Same max scan, same `x * (1/scale)`, same
   `__builtin_nearbyintf` and the same +-127 clamp as the shipped helper, so it is bitwise with
   (E_256_4 -> qz_row). */
static void qz_row_n(const float *xr, int depth, int k, signed char *o, float *scale_out,
                     float denom, const __fp16 *w) {
  float largest = 0.0f;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] / denom) * (float)w[i];
    float a = v < 0.0f ? -v : v;
    if (a > largest) largest = a;
  }
  float scale = largest / 127.0f;
  if (scale < 1e-8f) scale = 1e-8f;
  *scale_out = scale;
  float inv = 1.0f / scale;
  for (int i = 0; i < depth; i++) {
    float v = (xr[i] / denom) * (float)w[i];
    float q = __builtin_nearbyintf(v * inv);
    if (q > 127.0f) q = 127.0f;
    if (q < -127.0f) q = -127.0f;
    o[i] = (signed char)q;
  }
  for (int i = depth; i < k; i++) o[i] = 0;
}
```

## 5. `_fused_source`, the quantise block

`qzfn = "qz_row_h" if key.in_half else "qz_row"` becomes, when `key.norm`:
`qzfn = "qz_row_n"` and the call gains two arguments:

```c
      qz_row_n(xr, {key.depth_in}, {key.payload_stride or key.k}, o, scales + row,
               ((const float*)params[12])[row], (const __fp16*)params[11]);
```

The serial and pooled (`rockchip_linear_qz`) call sites both need it; the pooled group already carries
`params` in `ctx[3]`, so both `params[11]` and `params[12]` are reachable there.

## 6. Gate

```bash
# plumbing only: every model must still produce its own logits, norm=False everywhere
DEV=CPU HALF=1 .venv/bin/python extra/rockchip/parity_split.py <gguf>
# once a model turns the flag on:
DEV=CPU HALF=1 .venv/bin/python extra/rockchip/parity_split.py <gguf>   # hash must not move
HALF=1 DEV=CPU .venv/bin/python extra/rockchip/bench_segs.py 64 --ckpt <gguf> --name <n> \
  --out docs/rknpu/results/<n> --npu --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3
```

Steps 1-5 are inert: with `norm=False` the emitted source is byte-identical to today's, which is the
property that makes them safe to land on their own.

## 7. The 4-input variant needs a shape branch, not a widened condition

`_fused_program`'s residual arm builds its 4th placeholder as `(key.m * key.n,)` - a full activation
buffer. A norm denominator is `(key.m,)`, one fp32 per row. So "reuse slot 3 for either" is right for
the *call*, but the placeholder shape has to follow the flag:

```python
        if key.norm or key.residual:
            extra = UOp.placeholder((key.m,) if key.norm else (key.m * key.n,), dtypes.float, 3)
            sink = UOp.sink(out, inp, params, extra, arg=KernelInfo(f"rockchip_linear_{key.m}_{key.n}_{key.k}"))
            ...
```

and `_fused_source` must declare the same pointer for both uses:

```python
    extra_decl = ("const float *dn = *((const float **)args + 3);" if key.norm else
                  "const float *r = *((const float **)args + 3);" if key.residual else "")
```

with `qz_row_n(..., dn[row], (const __fp16*)params[11])` reading it per row. Passing an `(m,)` tensor
into an `(m*n,)` placeholder is the failure mode this avoids - it is a validation error at best and a
silent misread at worst, so the shape must be part of the key's code, not an afterthought.

After that the remaining enable is: `__call__(x, residual=None, split_at=None, denom=None)` passing
`denom.uop` in slot 3, `_fused_plan(norm=True)` from the qkv/gate-up call sites, and in `model.py` for
`qwen3-06b` only `denom = (x.pow(2).sum(-1, keepdim=True) * (1/hidden) + 1e-6).sqrt()` with the norm
skipped. Gate: `parity_split.py` must still print `cb30e91817239109...`.

