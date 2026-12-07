"""The kernels this port ships, split by where they run.

The NPU here is a fixed-function GEMM engine driven by register programs (see
`tinygrad/runtime/ops_rockchip.py`), so every non-GEMM kernel in this tree is a CPU kernel. `cpu/` and
`npu/` mirror `slopkernels/src/<vendor>.py` in upstream: group by target, not by model.
"""
