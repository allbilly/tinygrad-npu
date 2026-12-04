#!/usr/bin/env python3
"""Bitwise check of the wired SDK path at the op level: one Gemma4 gate/up Linear, both arms.

The standalone body test (`check_sdk_body.py`) proves the register stream and the layouts. This
proves the **fused path** builds the same three things for a real Linear: lhs layout (blocked vs
row-major), 6-task chain, matching dequantise index. Both arms use the same weight and the same
activation, so the outputs must be bit-identical.

Three mistakes made this gate pass while the SDK path was numerically broken (relative RMS 1.43 on
the model's logits), and each is guarded here:
  * `_FUSED_PLANS.clear()` before each arm. The plan key carries no geometry-independent SDK flag
    and the cache is keyed on weight addresses, so without the clear the second arm reuses the
    first arm's plan and the comparison is SDK against itself.
  * the two arms' packed weights are kept alive, so a freed buffer cannot hand the second arm the
    first arm's address and hit that cached plan anyway.
  * `NL.SDK_PREFILL` is carried in the plan key, so the two configurations cannot share a plan.

  DEV=CPU python extra/rockchip/check_sdk_linear.py
"""
from __future__ import annotations

import pathlib
import sys

import numpy as np

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import thread_split as TS
TS.install()
from tinygrad import Tensor  # noqa: E402
from tinygrad.llm.model import nn  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402


def main() -> int:
    rng = np.random.default_rng(7)
    n, k, m = 12288, 1536, 128
    w = rng.standard_normal((n, k), dtype=np.float32) * 0.05
    x = rng.standard_normal((m, k), dtype=np.float32)
    keep: list = []

    def run(sdk: bool) -> tuple[np.ndarray, tuple]:
        codes, scales = NL.pack_weight_int8(Tensor(w.copy()), "ROCKCHIP")
        codes, scales = codes.realize(), scales.realize()
        keep.append((codes, scales))
        NL._FUSED_PLANS.clear()
        NL.SDK_PREFILL = sdk
        lin = nn.Linear(k, n, bias=False)
        lin.weight = Tensor(w.copy())
        plan = NL.NPULinear(lin)
        plan.prepare(NL._DOMAINS)
        out = plan(Tensor(x.copy()))
        # the call registers its plan in the module cache; read it back rather than pass a hook
        keys = [pl.key for pl in NL._FUSED_PLANS.values() if pl.key.n == n and pl.key.k == k]
        key = keys[0] if keys else None
        return out.numpy(), ((key.sdk, key.tasks, key.m_rows) if key is not None else None)

    y0, k0 = run(False)
    y1, k1 = run(True)
    NL.SDK_PREFILL = True
    diff = np.abs(y0 - y1)
    same = float(diff.max()) == 0.0
    print(f"n={n} k={k} m={m}  nonsdk_key={k0} sdk_key={k1}")
    print(f"bitwise={same}  max|diff|={float(diff.max()):.6g}  n_differ={int((diff != 0).sum())}", flush=True)
    verdict = same and k1 is not None and k1[0] and k1[1] == 6 and not (k0 and k0[0])
    print("VERDICT:", "BITWISE" if verdict else "MISMATCH", flush=True)
    return 0 if verdict else 1


if __name__ == "__main__":
    sys.exit(main())
