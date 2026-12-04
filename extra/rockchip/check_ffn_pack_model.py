#!/usr/bin/env python3
"""Check each real FFN down plan against `ffn_tail_native.activation` plus the shipped quantiser.

Narrow uses one gate/up plane and two K groups. Wide uses two planes and three K groups. In
both cases the pack replaces the usual quantiser, but each group keeps its own row scales.

  DEV=CPU python extra/rockchip/check_ffn_pack_model.py
  DEV=CPU PACK_SHAPE=wide python extra/rockchip/check_ffn_pack_model.py
"""
from __future__ import annotations

import ctypes
import os
import pathlib
import sys
from dataclasses import dataclass, fields

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import thread_split as TS
TS.install()
from tinygrad import Tensor, dtypes  # noqa: E402

from kernels.cpu import ffn_pack_native as FP  # noqa: E402
from kernels.cpu import ffn_tail_native as FT  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402

SHAPE = os.environ.get("PACK_SHAPE", "narrow")
ROWS, HALF, DEPTH, N = 128, (6144 if SHAPE == "narrow" else 12288), 1536, 1536
SEPARATE = SHAPE == "wide"
GROUPS = ((0, 4096), (4096, 2048)) if SHAPE == "narrow" else ((0, 4096), (4096, 4096), (8192, 4096))


@dataclass(frozen=True)
class GroupSnapshot:
    key: NL._FusedKey
    scales: np.ndarray
    codes: np.ndarray
    output: np.ndarray


def check_status(plan: NL._FusedInt8Plan, label: str) -> None:
    if plan.status.value:
        raise RuntimeError(f"{label}: fused Rockchip Linear ioctl failed with {plan.status.value}")


def snapshot_group(dense: Tensor, weight: Tensor, scale: Tensor, k0: int, dep: int, pack: FP.Pack | None = None) -> GroupSnapshot:
    plans: list[NL._FusedInt8Plan] = []
    piece = NL.packed_matmul_int8_fused(dense, weight, scale, N, "ROCKCHIP", ROWS, k_offset=k0,
                                       cores=NL.CORES_OVERRIDE.get(N, 3), pack=pack, plan_out=plans)
    plan, = plans
    key = plan.key
    rows, stride = key.m_rows or key.m, key.payload_stride or key.k
    if (key.k_offset, key.k, stride, rows) != (k0, dep, dep, ROWS) or (key.pack is not None) != (pack is not None):
        raise ValueError(f"expected a local {ROWS}x{dep} payload for K group {k0}, got {key}")

    piece.realize()
    check_status(plan, f"K group {k0} {'pack' if pack is not None else 'reference'}")
    # Plans of the same geometry share scratch. Copy the header and codes before any other submit.
    base = plan.payload.addr
    scales = np.frombuffer(ctypes.string_at(base, rows * 4), dtype=np.uint32)
    # k_offset selects source columns. A per-group payload starts at column zero.
    raw = np.frombuffer(ctypes.string_at(base + key.header, rows * stride), dtype=np.int8)
    codes = raw.reshape(stride // 16, rows, 16).transpose(1, 0, 2).reshape(rows, stride) if key.sdk else raw.reshape(rows, stride)
    output = piece.numpy().copy()
    if output.shape != (rows, N) or output.dtype != np.float32:
        raise ValueError(f"K group {k0}: expected {rows}x{N} fp32 output, got {output.shape} {output.dtype}")
    return GroupSnapshot(key, scales, codes, output)


def main() -> int:
    if SHAPE not in ("narrow", "wide"):
        print(f"unsupported PACK_SHAPE={SHAPE!r}; use narrow or wide", file=sys.stderr)
        return 1
    if os.environ.get("WIDE", "0") == "1" or (SEPARATE and NL.FFN_PACK_WIDE):
        print("WIDE=1 shares a scale across K groups; this gate requires per-group scales", file=sys.stderr)
        return 1

    rng = np.random.default_rng(17)
    extreme = os.environ.get("EXTREME", "0") == "1"
    w_gu = rng.standard_normal((2 * HALF, DEPTH), dtype=np.float32) * 0.02
    w_down = rng.standard_normal((N, HALF), dtype=np.float32) * 0.02
    x = rng.standard_normal((ROWS, DEPTH), dtype=np.float32)
    if extreme:
        x = (x * 0.03).astype(np.float32)
        x[rng.random(x.shape) < 0.02] *= float(os.environ.get('TAIL', '40.0'))

    if SEPARATE:
      # Two plans, each 12288 wide: the gate plan's output buffer and the up plan's, exactly as
      # `ffn_gateup_activation` builds them (`buffer_slot` = the plan's column offset).
      gu_packed = []
      for slot in (0, HALF):
        c, s = NL.pack_weight_int8(Tensor(w_gu[slot:slot + HALF].copy()), "ROCKCHIP")
        gu_packed.append((c.realize(), s.realize()))
    else:
      c, s = NL.pack_weight_int8(Tensor(w_gu), "ROCKCHIP")
      gu_packed = [(c.realize(), s.realize())]
    # One packed weight per down K tile, exactly as NPULinear.prepare builds them: a single
    # (1536, 6144) pack would give a plan at k=6144, which the recipe refuses.
    d_packed = {}
    for k0, dep in GROUPS:
        c, s = NL.pack_weight_int8(Tensor(w_down[:, k0:k0 + dep].copy()), "ROCKCHIP")
        d_packed[k0] = (c.realize(), s.realize())

    dense = Tensor(x)
    plans: list[NL._FusedInt8Plan] = []
    outs = []
    width = HALF if SEPARATE else 2 * HALF
    for slot, (c, s) in enumerate(gu_packed):
      outs.append(NL.packed_matmul_int8_fused(dense, c, s, width, "ROCKCHIP", ROWS,
                                              cores=NL.CORES_OVERRIDE.get(width, 3), raw_out=True,
                                              plan_out=plans, buffer_slot=slot * HALF))
    raw = [o.bitcast(dtypes.int32) for o in outs]
    gate_raw, up_raw = (raw[0], raw[1]) if SEPARATE else (raw[0], raw[0])
    gate_w, up_w = (gu_packed[0][1], gu_packed[1][1]) if SEPARATE else (gu_packed[0][1], gu_packed[0][1])
    gate_a = plans[0].payload.addr
    up_a = plans[1].payload.addr if SEPARATE else gate_a
    key = plans[0].key
    pw = key.parts[0][1] if key.parts else 4096
    print(f"gate/up plan: sdk={key.sdk} parts={key.parts[:2]} pw={pw} m={key.m} m_rows={key.m_rows} "
          f"separate={SEPARATE}", flush=True)

    pack = FP.Pack(gate_raw, up_raw, gate_a, up_a, gate_w, up_w, ROWS, HALF, pw, key.sdk, SEPARATE,
                   token_addr=plans[0].out.addr,
                   gate_plane_addr=plans[0].out.addr,
                   up_plane_addr=plans[-1].out.addr)
    pack.deps = tuple(plan._device_out for plan in plans)
    # Run the pack first so only its own dependencies can schedule the gate/up producers.
    packed = {}
    for k0, dep in GROUPS:
        packed[k0] = snapshot_group(dense, *d_packed[k0], k0, dep, pack)
        for i, plan in enumerate(plans):
            check_status(plan, f"gate/up plan {i}")
        if k0 == 0 and os.environ.get("LIFETIME", "0") == "1":
            # Overwrite the pooled down payload before the next pack without touching gate/up.
            probe_k0, probe_dep = GROUPS[-1]
            other = Tensor(np.zeros((ROWS, HALF), dtype=np.float32))
            snapshot_group(other, *d_packed[probe_k0], probe_k0, probe_dep)

    act = FT.activation(gate_raw, up_raw, gate_a, up_a,
                        gate_w, up_w, ROWS, HALF, SEPARATE, pw, key.sdk).realize()
    for i, plan in enumerate(plans):
        check_status(plan, f"gate/up plan {i}")
    shipped = {k0: snapshot_group(act, *d_packed[k0], k0, dep) for k0, dep in GROUPS}

    print(f"groups filled {pack.fills}; expected {list(GROUPS)}", flush=True)
    passed = pack.fills == list(GROUPS)
    ref, cand = shipped[0].output.copy(), packed[0].output.copy()
    for k0, dep in GROUPS:
        a, b = shipped[k0], packed[k0]
        keydiff = {f.name: (getattr(a.key, f.name), getattr(b.key, f.name)) for f in fields(a.key)
                   if getattr(a.key, f.name) != getattr(b.key, f.name)}
        scales = np.count_nonzero(a.scales != b.scales)
        codes = np.count_nonzero(a.codes != b.codes)
        outputs = np.count_nonzero(a.output.view(np.uint32) != b.output.view(np.uint32))
        print(f"group k0={k0} k={dep}: differing scales {scales}/{a.scales.size}, "
              f"codes {codes}/{a.codes.size}, output {outputs}/{a.output.size}; plan-key differences {keydiff}", flush=True)
        passed = passed and not (scales or codes or outputs)
        if k0:
            ref += a.output
            cand += b.output

    diff = np.abs(ref - cand)
    n_differ = np.count_nonzero(ref.view(np.uint32) != cand.view(np.uint32))
    ref_rms = float(np.sqrt((ref ** 2).mean()))
    rel = float(np.sqrt((diff ** 2).mean())) / ref_rms if ref_rms else (float("inf") if diff.any() else 0.0)
    print(f"summed down output: bitwise={n_differ == 0} max|diff|={float(diff.max()):.6g} "
          f"n_differ={n_differ} relRMS={rel:.3g}", flush=True)
    passed = passed and not n_differ
    print("VERDICT:", "BITWISE" if passed else "MISMATCH", flush=True)
    return 0 if passed else 1


if __name__ == "__main__":
    sys.exit(main())
