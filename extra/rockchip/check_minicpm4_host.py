"""CPU-only bit-exact checks for the MiniCPM4 host fusions.

1. Norm fold: the exact normalisation (`rk_rms_exact` + `(x/r)*w`, the text embedded in
   `npu_linear.qz_row_n_exact`) must be bitwise against the graph's own norm on a real block input,
   and against `rmsnorm_native`, the recorded bitwise twin of that graph pair. The two 1024-wide
   norms of block 0 are checked with the real GGUF weights.
2. Attention: the hoisted-PV branch (`F16PV4`, the 16/2/64 geometry) must be bitwise against the
   shipped per-head fp16 PV loop on identical buffers, and the kernel must track an fp64 reference
   within its documented fp16-PV tolerance.
3. Hook: `install_minicpm4_host` must fire on the real model after `fuse_linears`/`replace_linears`,
   installing all blocks, and must decline a model whose block type differs.

No NPU. Run: DEV=CPU:CLANG .venv/bin/python extra/rockchip/check_minicpm4_host.py
"""
from __future__ import annotations

import pathlib, platform, sys
from dataclasses import replace

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "extra/rockchip"))

import numpy as np
from tinygrad import Tensor, UOp, dtypes
from tinygrad.helpers import Target
from tinygrad.renderer.cstyle import ClangRenderer
from tinygrad.uop.ops import KernelInfo, Ops, ProgramInfo

CKPT = pathlib.Path("/home/orangepi/vlm-bench/baseline-20261021/checkpoints/MiniCPM4-0.5B/MiniCPM4-0.5B.Q8_0.gguf")

_WRAPPER = r"""
void rk_norm_apply(void *args) {
  float *out = *(float **)args;
  const float *x = *((const float **)args + 1);
  const __fp16 *w = *((const __fp16 **)args + 2);
  const int n = N_;
  for (int row = 0; row < ROWS_; row++) {
    const float *xr = x + (long)row * n;
    const float r = rk_rms_exact(xr, n, EPS_);
    for (int i = 0; i < n; i++) out[(long)row * n + i] = (xr[i] / r) * (float)w[i];
  }
}
"""


def _renderer() -> ClangRenderer:
    arch = {"amd64": "x86_64", "aarch64": "arm64"}.get(platform.machine().lower(), platform.machine())
    return ClangRenderer(Target("CPU", arch=arch + ",native", renderer="CLANG"))


def _norm_program(n: int, rows: int, eps: float) -> UOp:
    import thread_split
    from kernels.npu.npu_linear import _QZ_HELPER
    assert "rk_rms_exact" in _QZ_HELPER, "the exact norm helper moved"
    src = (thread_split.POOL_PRELUDE + _QZ_HELPER
           + _WRAPPER.replace("N_", str(n)).replace("ROWS_", str(rows)).replace("EPS_", f"{eps!r}f"))
    # Mirror the plan's generated source: it starts with this pragma, so the exact helper must not
    # depend on contraction for its precision (it spells the fma explicitly).
    src = "#pragma clang fp contract(off)\n" + src
    out = UOp.placeholder((rows * n,), dtypes.float, 0)
    x = UOp.placeholder((rows * n,), dtypes.float, 1)
    w = UOp.placeholder((n,), dtypes.half, 2)
    renderer = _renderer()
    sink = UOp.sink(out, x, w, arg=KernelInfo("rk_norm_apply"))
    info = replace(ProgramInfo.from_sink(sink, renderer.target), outs=(0,), ins=(1, 2))
    return UOp(Ops.PROGRAM, arg=info,
               src=(sink, UOp(Ops.LINEAR, src=(out, x, w)), UOp(Ops.SOURCE, arg=src),
                    UOp(Ops.BINARY, arg=renderer.compiler.compile_cached(src))))


def norm_candidate(x: Tensor, w: Tensor, eps: float) -> Tensor:
    n = x.shape[-1]
    rows = x.numel() // n
    out = Tensor.empty(rows * n, device="CPU", dtype=dtypes.float).custom_kernel(
        x.contiguous().reshape(rows * n), w.half().contiguous(),
        fxn=lambda o, a, b: _norm_program(n, rows, eps))[0]
    return out.reshape(*x.shape)


def bit_same(a: np.ndarray, b: np.ndarray) -> bool:
    return np.array_equal(a.view(np.uint32), b.view(np.uint32))


def main() -> int:
    import thread_split
    thread_split.install()
    from tinygrad.llm.model import Transformer
    from kernels.cpu import attn_native as A
    from kernels.cpu import rmsnorm_native as RN
    from kernels.npu.npu_linear import fuse_linears, replace_linears, _FusedKey, _fused_source, _fused_program
    import bench_llm

    failures = 0
    model, _ = Transformer.from_gguf(str(CKPT), max_context=512)
    cfg = model.blk[0].config
    assert (cfg.n_heads, cfg.n_kv_heads, cfg.head_dim, cfg.dim) == (16, 2, 64, 1024), cfg

    # The generated plan source must select the exact quantise and the fma residual, and compile.
    # `norm_exact=False`/`res_scale=1` must keep the shipped text (no fma, the reciprocal form).
    geometry = dict(m=1, n=8192, k=1024, depth_in=1024, header=64, row_stride=1024, row_offset=0,
                    k_offset=0, column_offset=0, parts=((0, 8192),), payload_size=1 << 20,
                    out_size=1 << 20, domain=0, core_mask=0, subcores=(0,), tasks=1)
    exact_key = _FusedKey(**geometry, residual=True, norm=True, norm_exact=True,
                          res_scale=cfg.residual_scale)
    shipped_key = _FusedKey(**geometry, residual=True, norm=True, norm_exact=False)
    exact_src, shipped_src = _fused_source(exact_key), _fused_source(shipped_key)
    source_ok = ("qz_row_n_exact(xr," in exact_src and "fmaf((float)src" in exact_src
                 and "qz_row_n(xr," in shipped_src and "fmaf((float)src" not in shipped_src)
    print(f"plan source: exact={source_ok} (compiles below)")
    _fused_program(exact_key)
    _fused_program(shipped_key)
    failures += not source_ok

    # Real block input: token 1's embedding row, exactly as Transformer.forward builds it.
    emb = model.token_embd(Tensor([[1]], dtype=dtypes.int32)).float()
    if cfg.embedding_scale != 1.0:
        emb = emb * cfg.embedding_scale
    x = emb.reshape(1, 1, cfg.dim).realize()
    for name in ("attn_norm", "ffn_norm"):
        norm = getattr(model.blk[0], name)
        w = norm.weight.realize()
        graph = norm(x).numpy().reshape(-1)
        native = RN.norm(x.reshape(-1), w.half().contiguous(), cfg.norm_eps).numpy().reshape(-1)
        candidate = norm_candidate(x.reshape(-1), w, cfg.norm_eps).numpy().reshape(-1)
        ok = bit_same(graph, native) and bit_same(graph, candidate)
        print(f"{name:10s} graph-vs-rmsnorm_native={bit_same(graph, native)} "
              f"candidate-bitwise={bit_same(graph, candidate)} "
              f"maxabs={np.abs(graph.astype(np.float64)-candidate.astype(np.float64)).max():.3e}")
        failures += not ok
        # Prefill rows: the same row arithmetic must stay bitwise at 128 rows.
        x128 = Tensor(np.random.default_rng(11).standard_normal((1, 128, cfg.dim)).astype(np.float32)).realize()
        g128 = norm(x128).numpy().reshape(-1)
        n128 = RN.norm(x128, w.half().contiguous(), cfg.norm_eps).numpy().reshape(-1)
        c128 = norm_candidate(x128, w, cfg.norm_eps).numpy().reshape(-1)
        print(f"{name:10s} rows=128 graph-vs-native={bit_same(g128, n128)} native-vs-candidate={bit_same(n128, c128)} "
              f"maxabs={np.abs(g128.astype(np.float64)-c128.astype(np.float64)).max():.3e} "
              f"bad_rows={int(np.any(g128.reshape(128, -1) != c128.reshape(128, -1), axis=1).sum())}")
        failures += not bit_same(g128, c128)

    # The graph's `x + rs*y` contracts to one fma on this CPU; the fused dequantise emits
    # `__builtin_fmaf(y, rs, x)` for `NPULinear.res_scale`. Verify the graph's rounding here so the
    # plan's expression stays the same choice if the compiler changes.
    if cfg.residual_scale != 1.0:
        import ctypes, ctypes.util
        libm = ctypes.CDLL(ctypes.util.find_library("m"))
        libm.fmaf.argtypes, libm.fmaf.restype = [ctypes.c_float] * 3, ctypes.c_float
        rng = np.random.default_rng(3)
        xn = (rng.standard_normal((1, 1, 1024)) * 2).astype(np.float32)
        yn = (rng.standard_normal((1, 1, 1024)) * 0.5).astype(np.float32)
        g = (Tensor(xn).realize() + cfg.residual_scale * Tensor(yn).realize()).numpy()
        fma = np.array([libm.fmaf(float(y), float(np.float32(cfg.residual_scale)), float(x))
                        for y, x in zip(yn.ravel(), xn.ravel())], dtype=np.float32).reshape(xn.shape)
        two = (yn * np.float32(cfg.residual_scale) + xn).astype(np.float32)
        print(f"residual x + rs*y: graph==fma {bit_same(g, fma)}  graph==two-step {bit_same(g, two)}")
        failures += not bit_same(g, fma)

    # Attention: the F16PV4 hoist must be bitwise against the shipped per-head fp16 PV loop.
    rng = np.random.default_rng(7)
    q = Tensor((rng.standard_normal((1, 16, 1, 64)) * 0.5).astype(np.float32)).realize()
    kv = Tensor((rng.standard_normal((1, 2, 2, 512, 64)) * 0.5).astype(np.float16)).realize()
    pos = 128
    got = A.attention(q, kv, pos).numpy().reshape(16, 64)
    A.F16PV4, saved = False, A.F16PV4
    A._PROGRAM.clear()
    try:
        base = A.attention(q, kv, pos).numpy().reshape(16, 64)
    finally:
        A.F16PV4 = saved
        A._PROGRAM.clear()
    qn, kn, vn = q.numpy().reshape(16, 64).astype(np.float64), kv.numpy()[0, 0].astype(np.float64), kv.numpy()[0, 1].astype(np.float64)
    ref = np.zeros((16, 64), np.float64)
    for h in range(16):
        bh = h // 8
        sc = (qn[h] @ kn[bh, :pos + 1].T) / 8.0
        sc = np.exp(sc - sc.max())
        sc /= sc.sum()
        ref[h] = sc @ vn[bh, :pos + 1]
    rel = np.abs(got - ref).max() / max(np.abs(ref).max(), 1e-9)
    print(f"attention 16/2/64 pos={pos}: F16PV4 bitwise={bit_same(got, base)}  max rel vs fp64={rel:.3e}")
    failures += not bit_same(got, base) or rel > 5e-3

    # Hook: the real model must install every block; a different block class must not.
    fuse_linears(model)
    replace_linears(model)
    installed = bench_llm.install_minicpm4_host(model, "minicpm")
    flags = sum(1 for b in model.blk if getattr(b, 'attn_norm_fused', False) and getattr(b, 'ffn_norm_fused', False)
                and b.attn_output.fuses_residual_scale and b.ffn_down.fuses_residual_scale)
    print(f"hook: installed {installed} / {len(model.blk)} blocks, flags on {flags}, "
          f"weight {model.blk[0]._attn_norm_w16.dtype}/{tuple(model.blk[0]._attn_norm_w16.shape)}")
    failures += not (installed == flags == len(model.blk) and len(model.blk) > 0)
    failures += bench_llm.install_minicpm4_host(model, "qwen3") != 0

    # Graph path: a real block forward with shape-correct fake consumers. At T=1 both consumers
    # must receive the exact norm and both projections the fused residual; at T=128 the norm fold
    # stays and the scaled residual falls back to the explicit arm (its plan is decode-only).
    calls = []

    class FakeLinear:
        def __init__(self, real, tag):
            self.columns, self.depth, self.tag = real.columns, real.depth, tag
            self.accepts_residual = self.accepts_split = self.accepts_pack = True
        def __call__(self, x, residual=None, split_at=None, norm=None, pack=None, gelu_up=None, norm_exact=False):
            calls.append((self.tag, norm is not None, norm_exact, residual is not None, x.shape[1]))
            if split_at is not None: return None
            out = Tensor.zeros(*x.shape[:-1], self.columns, dtype=dtypes.float)
            return out if residual is None else out + residual

    block = model.blk[0]
    for name in ("attn_qkv", "ffn_gateup", "attn_output", "ffn_down"):
        fake = FakeLinear(getattr(block, name), name)
        if name in ("attn_output", "ffn_down"): fake.fuses_residual_scale = True
        setattr(block, name, fake)
    for T in (1, 128):
        calls.clear()
        xt = Tensor(np.random.default_rng(T).standard_normal((1, T, 1024)).astype(np.float32)).realize()
        y = block(xt, (0,))[0].realize()
        by = {c[0]: c for c in calls}
        norm_ok = by["attn_qkv"][1] and by["attn_qkv"][2] and by["ffn_gateup"][1] and by["ffn_gateup"][2]
        res_ok = (by["attn_output"][3] and by["ffn_down"][3]) if T == 1 else \
                 (not by["attn_output"][3] and not by["ffn_down"][3])
        ok = norm_ok and res_ok and tuple(y.shape) == (1, T, 1024)
        print(f"graph T={T}: norm-folded={norm_ok} residual-arm-ok={res_ok} out={tuple(y.shape)} ok={ok}")
        failures += not ok

    # Plumbing: the model's `norm=(w, eps), norm_exact=True` must reach the plan, and a set
    # `res_scale` must reach the fused matmul. `_device`/`_fused_plan`/`packed_matmul_int8_fused`
    # are recorders here, so no NPU is touched.
    from kernels.npu import npu_linear as N
    from tinygrad import nn, UOp
    seen = {}

    class FakePlan:
        def __init__(self): self.params = UOp.new_buffer("CPU", 19, dtypes.uint64)
        def __call__(self, dense): return Tensor.zeros(1, 8192, dtype=dtypes.float, device="CPU")

    N._device = lambda name: "CPU"
    N._fused_plan = lambda *a, **kw: (seen.__setitem__("plan", kw), FakePlan())[1]
    def fake_mm(*args, **kwargs):
        seen["mm"] = kwargs.get("res_scale")
        return Tensor.zeros(1, 8192, dtype=dtypes.float, device="CPU")
    N.packed_matmul_int8_fused = fake_mm
    lin = N.NPULinear(nn.Linear(1024, 8192, bias=False))
    lin.grids = [N.TILE]
    lin.packed = [(N.TILE, 0, 0, Tensor.zeros(8192, 1024, dtype=dtypes.uint8).realize(),
                   Tensor.zeros(8192, dtype=dtypes.float).realize())]
    lin(x.reshape(1, 1024), norm=(w, 1e-5), norm_exact=True)
    plumbing_ok = seen["plan"].get("norm") is True and seen["plan"].get("norm_exact") is True
    lin.res_scale = cfg.residual_scale
    lin(x.reshape(1, 1024), residual=Tensor.zeros(1, 1, 8192, dtype=dtypes.float).realize())
    plumbing_ok &= seen["mm"] == cfg.residual_scale
    print(f"plumbing: norm kwargs={seen['plan'].get('norm')}/{seen['plan'].get('norm_exact')} "
          f"res_scale passed={seen['mm']} ok={plumbing_ok}")
    failures += not plumbing_ok
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
