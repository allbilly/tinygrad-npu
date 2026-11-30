#!/usr/bin/env python3
"""Bitwise check of the wired SDK path at the op level: one Gemma4 gate/up Linear, both arms.

The standalone body test (`check_sdk_body.py`) proved the register stream and the layouts. This
proves the **fused path** builds the same three things for a real Linear: blocked quantise,
6-task chain, blocked dequantise. Both arms use the same weight and the same activation, so the
outputs must be bit-identical; a mismatch means the wiring (index or layout), not numerics.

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
import npu_linear as NL  # noqa: E402


def main() -> int:
    rng = np.random.default_rng(7)
    n, k = 12288, 1536
    w = rng.standard_normal((n, k), dtype=np.float32) * 0.05
    x = rng.standard_normal((128, k), dtype=np.float32)

    def run(sdk: bool) -> np.ndarray:
        NL.SDK_PREFILL = sdk
        lin = nn.Linear(k, n, bias=False)
        lin.weight = Tensor(w)
        plan = NL.NPULinear(lin)
        plan.prepare(NL._DOMAINS)
        out = plan(Tensor(x)).numpy()
        return out

    y0 = run(False)
    y1 = run(True)
    diff = np.abs(y0 - y1)
    same = float(diff.max()) == 0.0
    print(f"n={n} k={k} m=128  bitwise={same}  max|diff|={float(diff.max()):.6g}  "
          f"n_differ={int((diff != 0).sum())}", flush=True)
    print("VERDICT:", "BITWISE" if same else "MISMATCH", flush=True)
    return 0 if same else 1


if __name__ == "__main__":
    sys.exit(main())
