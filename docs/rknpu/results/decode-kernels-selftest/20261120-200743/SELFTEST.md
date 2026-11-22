Host-only probe of `extra/rockchip/dump_decode_kernels.py`: no model forward, no NPU, no timing claim.

It drives the module's own `Attribution` and `write_outputs` with real tree kernels that run on the host
(`sigmoid_native`, `argmax_native`, and a fused `rockchip_linear` PROGRAM built without a device), plus one
deliberately untraceable call, to show the FAIL-CLOSED path. The rows carry synthetic 1 ms times: this is a
mechanism check, not a measurement.
