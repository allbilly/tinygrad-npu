#!/usr/bin/env python3
"""In-path gate for `ffn_pack_native`: the packed down projection vs the shipped one, real plans.

The synthetic kernel test (`check_ffn_pack.py`) proves the payload's arithmetic against numpy. This
proves the *wiring* at the model's own geometry, which is where the two earlier attempts failed:

  * the gate/up plan runs with `raw_out`, so the planes the pack reads are the ones the SDK body
    wrote (blocked `(n/4, rows, 4)` at `(col/pw)*pw*rows` int32),
  * the per-row activation scales come from that plan's payload header, not from a scalar,
  * each down K tile is its own group: tile 0 is `[0, 4096)` of the activation and tile 1 is
    `[4096, 6144)`, so a wrong `k0` cannot pass,
  * the payload is written into the down plan's own buffer and the quantise is skipped.

The reference is `ffn_tail_native.activation`, the transcription already proven bitwise against the
graph's dequantise+gelu (the graph's separate-GELU rounding is the *only* difference, and that is
measured in model, not here). So this comparison is expected to be **bitwise**: both arms quantise
the same activation with the same arithmetic, only the code that fills the payload differs.

  DEV=CPU python extra/rockchip/check_ffn_pack_model.py
"""
from __future__ import annotations

import pathlib
import sys

import ctypes
import os

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split as TS
TS.install()
from tinygrad import Tensor, dtypes  # noqa: E402

import ffn_pack_native as FP  # noqa: E402
import ffn_tail_native as FT  # noqa: E402
import npu_linear as NL  # noqa: E402

ROWS, HALF, DEPTH, N = 128, 6144, 1536, 1536
# (k0, dep) per down K tile: 6144 = 4096 + 2048, the narrow gemma4 block's down depth.
GROUPS = ((0, 4096), (4096, 2048))


def main() -> int:
    rng = np.random.default_rng(17)
    w_gu = rng.standard_normal((2 * HALF, DEPTH), dtype=np.float32) * 0.02
    w_down = rng.standard_normal((N, HALF), dtype=np.float32) * 0.02
    x = rng.standard_normal((ROWS, DEPTH), dtype=np.float32)

    gu_codes, gu_scales = NL.pack_weight_int8(Tensor(w_gu), "ROCKCHIP")
    gu_codes, gu_scales = gu_codes.realize(), gu_scales.realize()
    # One packed weight per down K tile, exactly as NPULinear.prepare builds them: a single
    # (1536, 6144) pack would give a plan at k=6144, which the recipe refuses.
    d_packed = {}
    for k0, dep in GROUPS:
        c, s = NL.pack_weight_int8(Tensor(w_down[:, k0:k0 + dep].copy()), "ROCKCHIP")
        d_packed[k0] = (c.realize(), s.realize())

    plans: list = []
    raw = NL.packed_matmul_int8_fused(Tensor(x), gu_codes, gu_scales, 2 * HALF, "ROCKCHIP", ROWS,
                                      raw_out=True, plan_out=plans)
    gate_raw = raw.bitcast(dtypes.int32)
    key = plans[0].key
    pw = key.parts[0][1] if key.parts else 4096
    print(f"gate/up plan: sdk={key.sdk} parts={key.parts[:2]} pw={pw} m={key.m} m_rows={key.m_rows}", flush=True)

    act = FT.activation(gate_raw, gate_raw, plans[0].payload.addr, plans[0].payload.addr,
                        gu_scales, gu_scales, ROWS, HALF, False, pw, key.sdk).realize()

    ref = None
    for k0, _dep in GROUPS:
        c, s = d_packed[k0]
        piece = NL.packed_matmul_int8_fused(act, c, s, N, "ROCKCHIP", ROWS, k_offset=k0)
        ref = piece if ref is None else ref + piece
    ref = ref.realize().numpy()

    # The scales ride in the gate/up plan's payload header; reading them through a fresh
    # `from_addr` view is what fails (see the PACK_PLAIN note below).
    gsv = FP.from_addr(plans[0].payload.addr, (ROWS,), dtypes.float)
    # Diagnosis knob, not a fix: a plain CPU copy of the SAME values makes the kernel produce
    # non-zero scales, so the characters come from the `from_addr` view's binding, not the body.
    if os.environ.get("PACK_PLAIN_PLANES"):
      gate_raw = Tensor(gate_raw.numpy().copy())
    if os.environ.get("PACK_PLAIN_SCALES"):
      gsv = Tensor(gsv.numpy().copy())
    pack = FP.Pack(gate_raw, gate_raw,
                   gsv, gsv,
                   gu_scales, gu_scales, ROWS, HALF, pw, key.sdk, False,
                   token_addr=plans[0].out.addr)
    cand = None
    packs: list = []
    for k0, _dep in GROUPS:
        c, s = d_packed[k0]
        piece = NL.packed_matmul_int8_fused(pack.token(), c, s, N, "ROCKCHIP", ROWS,
                                           k_offset=k0, pack=pack, plan_out=packs)
        cand = piece if cand is None else cand + piece
    cand = cand.realize().numpy()
    for _p in (packs[0], packs[1]):
      _b = (ctypes.c_uint8 * 8).from_address(_p.payload.addr + _p.key.header)
      print(f"after: plan k={_p.key.k} depth={_p.key.depth_in} stride={_p.key.row_stride} "
            f"k_off={_p.key.k_offset} m={_p.key.m} m_rows={_p.key.m_rows} sdk={_p.key.sdk} "
            f"status={_p.status.value} codes={list(_b)} skip={_p._skip_set}", flush=True)
      _h = (ctypes.c_float * 1).from_address(_p.payload.addr)
      print(f"          hdr[0]={_h[0]:.6g}", flush=True)

    print(f"|ref|max {float(np.abs(ref).max()):.4g} |cand|max {float(np.abs(cand).max()):.4g}", flush=True)
    diff = np.abs(ref - cand)
    rel = float(np.sqrt(((ref - cand) ** 2).mean()) / np.sqrt((ref ** 2).mean()))
    print(f"groups filled {pack.fills}", flush=True)
    print(f"packed vs shipped: bitwise={float(diff.max()) == 0.0} max|diff|={float(diff.max()):.6g} "
          f"n_differ={int((diff != 0).sum())} relRMS={rel:.3g}", flush=True)
    print("VERDICT:", "BITWISE" if float(diff.max()) == 0.0 else "MISMATCH", flush=True)
    return 0 if float(diff.max()) == 0.0 else 1


if __name__ == "__main__":
    sys.exit(main())
