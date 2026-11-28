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
