"""Behavior pin for the ANE Linear path, runnable without ANE hardware.

A mock reference runtime implements the ``qwen35.ane.Ane`` surface
(``create``/``run``/``free``/``close``/``input_limits``), so the device,
allocator, plan registry and Linear walk run on the CPU host. The real backend
is ``tinygrad.runtime.ops_ane``; ``extra.ane.ane_linear`` only selects Linears
and builds the graph programs.
"""
from __future__ import annotations

import contextlib
import ctypes
import struct
from types import SimpleNamespace

import numpy as np
import pytest

from tinygrad import Device, Tensor, TinyJit, nn
from tinygrad.helpers import OSX, WIN, Context
import tinygrad.engine.realize as realize
import tinygrad.runtime.ops_ane as ops_ane
import extra.ane.ane_linear as ane_linear


class PlanHandle(int):
    """A plan handle that is int-able but distinct from the packed pointer."""


class MockAne:
    """Reference-runtime stand-in: plans hold FP16 weights, `run` is host GEMM."""

    def __init__(self):
        self.plans: dict[int, np.ndarray] = {}
        self.created: list[tuple[int, tuple[int, ...]]] = []
        self.runs: list[tuple[int, tuple[int, ...], int]] = []
        self.freed: list[int] = []
        self.closed = False
        self.input_limits: dict[int, float] = {}

    def create(self, weight):
        assert weight.dtype == np.float16
        plan = PlanHandle(1000 + len(self.created))
        self.plans[plan] = np.array(weight, dtype=np.float16, copy=True)
        self.created.append((plan, tuple(weight.shape)))
        return plan

    def run(self, plan, x, cols):
        assert cols == self.plans[plan].shape[0]
        self.runs.append((plan, tuple(np.shape(x)), cols))
        return np.asarray(x, dtype=np.float32) @ self.plans[plan].astype(np.float32).T

    def free(self, plan):
        self.freed.append(plan)
        self.plans.pop(plan, None)

    def close(self):
        self.closed = True


# The native tests map a compiled image executable; macOS arm64 forbids that
# without MAP_JIT. The ANE backend itself runs on Asahi Linux.
HOST_JIT = not (OSX or WIN)


@pytest.fixture(autouse=True)
def cpu_default():
    with Context(DEV="CPU"):
        yield


_MOCK_RUN_SRC = """
typedef struct { int cols; int depth; int pad; const float *weight; } mock_plan;
int ane_plan_run_batch(void *plan, const float *input, float *output, int rows) {
  mock_plan *p = (mock_plan *)plan;
  for (int r = 0; r < rows; ++r)
    for (int j = 0; j < p->cols; ++j) {
      float acc = 0;
      for (int k = 0; k < p->depth; ++k)
        acc += input[(unsigned long)r * p->depth + k] * p->weight[(unsigned long)j * p->depth + k];
      output[(unsigned long)r * p->cols + j] = acc;
    }
  return 1;
}
"""


class MockNativeAne(MockAne):
    """Reference runtime with a real `lib.ane_plan_run_batch` entry point."""

    def __init__(self):
        super().__init__()
        addr, self._run_image = ops_ane._jit_entry(_MOCK_RUN_SRC)
        self.lib = SimpleNamespace(ane_plan_run_batch=ctypes.CFUNCTYPE(
            ctypes.c_int, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_int)(addr))
        self._native: dict[int, tuple[ctypes.Array, ctypes.Array]] = {}

    def create(self, weight):
        weight = np.ascontiguousarray(weight, dtype=np.float16)
        raw = np.ascontiguousarray(weight.astype(np.float32))
        wbuf = (ctypes.c_float * raw.size)(*raw.reshape(-1))
        struct_buf = ctypes.create_string_buffer(
            struct.pack("<iii4xQ", weight.shape[0], weight.shape[1], 0, ctypes.addressof(wbuf)))
        ptr = ctypes.addressof(struct_buf)
        self._native[ptr] = (wbuf, struct_buf)  # both must outlive the plan
        self.plans[ptr] = weight
        self.input_limits[ptr] = 8.0
        return ptr

    def free(self, plan):
        self.freed.append(plan)
        self.plans.pop(plan, None)
        self._native.pop(plan, None)


@contextlib.contextmanager
def ane_hardware(mock=None):
    """Open the ANE device over a mock reference runtime and tear it down."""
    mock = mock or MockAne()
    original = ops_ane._open_ane
    ops_ane._open_ane = lambda: mock
    ops_ane._hardware.cache_clear()
    device_state = type(Device)
    device_state._Device__get_canonicalized_item.cache_clear()
    dev = Device["ANE"]
    try:
        yield dev, mock
    finally:
        dev.finalize()
        Device._opened_devices.discard("ANE")
        device_state._Device__get_canonicalized_item.cache_clear()
        # Programs are cached by (kernel key, device name); plan ids restart per device.
        realize.runtime_cache.clear()
        ops_ane._open_ane = original
        ops_ane._hardware.cache_clear()


def _linear(rows: int, cols: int, seed: int = 0) -> tuple[nn.Linear, np.ndarray, np.ndarray]:
    rng = np.random.default_rng(seed)
    linear = nn.Linear(cols, rows, bias=True)
    weight = rng.standard_normal((rows, cols), dtype=np.float32).astype(np.float16)
    bias = rng.standard_normal((rows,), dtype=np.float32)
    linear.weight.assign(Tensor(weight.astype(np.float32), device="CPU"))
    linear.bias.assign(Tensor(bias, device="CPU"))
    return linear, weight, bias


@pytest.mark.parametrize("shape", [(8,), (2, 8), (3, 2, 8), (40, 8)])
def test_ane_linear_matches_numpy(shape):
    linear, weight, bias = _linear(8, 8, seed=3)
    with ane_hardware() as (dev, mock):
        op = ane_linear.ANELinear(linear, dev).prepare()
        assert op.prepared
        assert len(mock.created) == 1 and mock.created[0][1] == (8, 8)

        x = np.random.default_rng(4).standard_normal(shape, dtype=np.float32)
        out = op(Tensor(x, device="CPU")).numpy()
        expected = x.reshape(-1, 8) @ weight.astype(np.float32).T + bias
        np.testing.assert_allclose(out.reshape(-1, 8), expected, rtol=2e-3, atol=2e-3)
        assert out.dtype == np.float32 and out.shape == shape[:-1] + (8,)
        # One submission per row batch of ANE_BATCH.
        rows = int(np.prod(shape[:-1]))
        assert dev.submit_count == (rows + 31) // 32
        assert dev.task_count == rows
        assert [run[1][0] for run in mock.runs] == [min(32, rows - r0) for r0 in range(0, rows, 32)]


def test_input_from_a_pending_cpu_kernel_is_synchronized():
    linear, weight, bias = _linear(8, 8, seed=21)
    with ane_hardware() as (dev, _):
        op = ane_linear.ANELinear(linear, dev).prepare()
        x = np.random.default_rng(22).standard_normal((3, 8), dtype=np.float32)
        out = op(Tensor(x, device="CPU") * 2).numpy()  # the multiply is still queued
        np.testing.assert_allclose(out, (x * 2) @ weight.astype(np.float32).T + bias, rtol=2e-3, atol=2e-3)


@pytest.mark.skipif(not HOST_JIT, reason="requires an executable host mapping")
def test_native_path_uses_the_scaled_entry_and_plan():
    linear, weight, bias = _linear(8, 8, seed=9)
    with ane_hardware(MockNativeAne()) as (dev, mock):
        assert dev.native and dev.hw.scaled is not None
        op = ane_linear.ANELinear(linear, dev).prepare()
        assert dev.plans[op.chunks[0][2][0][2]].limit == 8.0  # the live reference limit, not the 64.0 fallback
        x = np.random.default_rng(10).standard_normal((1, 8), dtype=np.float32)
        out = op(Tensor(x, device="CPU")).numpy()
        np.testing.assert_allclose(out, x @ weight.astype(np.float32).T + bias, rtol=2e-3, atol=2e-3)
        assert dev.submit_count == 1 and mock.freed == []


@pytest.mark.skipif(not HOST_JIT, reason="requires an executable host mapping")
def test_native_chunked_columns_and_depth(monkeypatch):
    monkeypatch.setattr(ops_ane, "ANE_MAX_COLS", 4)
    monkeypatch.setattr(ops_ane, "ANE_MAX_DEPTH", 4)
    linear, weight, bias = _linear(8, 8, seed=11)
    with ane_hardware(MockNativeAne()) as (dev, mock):
        op = ane_linear.ANELinear(linear, dev).prepare()
        assert len(op.chunks) == 2 and all(len(depth) == 2 for _, _, depth in op.chunks)
        x = np.random.default_rng(12).standard_normal((2, 8), dtype=np.float32)
        out = op(Tensor(x, device="CPU")).numpy()
        np.testing.assert_allclose(out, x @ weight.astype(np.float32).T + bias, rtol=2e-3, atol=2e-3)
        assert dev.submit_count == 4  # one row batch, 2 column x 2 depth plans


def test_tinyjit_replays_the_plan():
    linear, weight, bias = _linear(8, 8, seed=5)
    with ane_hardware() as (dev, _):
        op = ane_linear.ANELinear(linear, dev).prepare()
        x = np.random.default_rng(6).standard_normal((1, 8), dtype=np.float32)
        expected = x @ weight.astype(np.float32).T + bias
        jit = TinyJit(op)
        for _ in range(2):
            out = jit(Tensor(x, device="CPU")).numpy()
            np.testing.assert_allclose(out, expected, rtol=2e-3, atol=2e-3)
        assert dev.submit_count == 2


def test_prepare_is_idempotent_and_drops_the_weight():
    linear, _, _ = _linear(8, 8)
    with ane_hardware() as (dev, mock):
        op = ane_linear.ANELinear(linear, dev).prepare()
        assert op.weight is None
        assert op.prepare() is op
        assert len(mock.created) == 1


def test_anelinear_rejects_a_non_canonical_device():
    with ane_hardware():
        direct = ops_ane.AneDevice("ANE")
        try:
            linear, _, _ = _linear(8, 8)
            with pytest.raises(ValueError, match="shared ANE device"):
                ane_linear.ANELinear(linear, direct).prepare()
        finally:
            direct.finalize()


def test_close_reopens_the_device():
    linear, weight, bias = _linear(8, 8, seed=13)
    with ane_hardware() as (dev, mock):
        ane_linear.close()
        assert dev.released and mock.closed
        fresh = ane_linear.ane_device()
        assert fresh is dev and not fresh.released
        op = ane_linear.ANELinear(linear, fresh).prepare()
        x = np.random.default_rng(14).standard_normal((1, 8), dtype=np.float32)
        out = op(Tensor(x, device="CPU")).numpy()
        np.testing.assert_allclose(out, x @ weight.astype(np.float32).T + bias, rtol=2e-3, atol=2e-3)
        fresh.finalize()


def test_copies_after_close_raise():
    with ane_hardware() as (dev, _):
        buf = dev.allocate(64)
        ane_linear.close()
        with pytest.raises(RuntimeError, match="released"):
            dev.allocator._copyin(buf, memoryview(bytearray(64)))
        with pytest.raises(RuntimeError, match="released"):
            dev.allocator._copyout(memoryview(bytearray(64)), buf)


def test_free_plan_releases_the_reference_plan():
    linear, _, _ = _linear(8, 8)
    with ane_hardware() as (dev, mock):
        op = ane_linear.ANELinear(linear, dev).prepare()
        plan_id = op.chunks[0][2][0][2]
        dev.free_plan(plan_id)
        assert mock.freed == [1000] and isinstance(mock.freed[0], PlanHandle)
        assert dev.plans == {}


def test_buffers_round_trip_and_free():
    with ane_hardware() as (dev, _):
        buf = dev.allocate(64)
        assert buf.size >= 64 and dev.mapped_bytes == buf.size
        dev.allocator._copyin(buf, memoryview(bytearray(b"\x01" * 64)))
        out = bytearray(64)
        dev.allocator._copyout(memoryview(out), buf)
        assert bytes(out) == b"\x01" * 64
        dev.free(buf)
        assert dev.mapped_bytes == 0 and dev.allocations == {}


def test_missing_reference_tree_is_a_hardware_gate(monkeypatch, tmp_path):
    monkeypatch.setattr(ops_ane, "ANE_REF", tmp_path)
    ops_ane._hardware.cache_clear()
    with pytest.raises(RuntimeError, match="M1 ANE device is unavailable"):
        ops_ane.AneDevice("ANE")


def test_replace_linears_walks_attributes_and_lists_and_skips_small(monkeypatch):
    monkeypatch.setattr(ane_linear, "ANE_MIN_DIM", 4)

    class Block:
        def __init__(self):
            self.proj = nn.Linear(16, 16)
            self.small = nn.Linear(2, 16)

    class Model:
        def __init__(self):
            self.blocks = [Block(), Block()]

    with ane_hardware() as (dev, mock):
        model = Model()
        assert ane_linear.replace_linears(model, dev, max_weight=1 << 20) == 2
        assert ane_linear.prepare_linears(model) == 2
        assert len(mock.created) == 2


@pytest.mark.skipif(not HOST_JIT, reason="requires an executable host mapping")
def test_native_scaling_wrapper_builds_and_round_trips_on_this_host():
    # The wrapper is host code, so the compile, map and arithmetic are testable without ANE.
    entry = ops_ane._scaled_entry()
    run_type = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p,
                                ctypes.POINTER(ctypes.c_float), ctypes.POINTER(ctypes.c_float), ctypes.c_int)

    @run_type
    def copy_run(plan, inp, out, rows):
        for i in range(4): out[i] = inp[i]  # one row, four columns
        return 1

    x = np.array([[1.5, -2.0, 0.0, 3.25]], dtype=np.float32)
    out = np.zeros_like(x)
    scaled = np.zeros_like(x)
    shifts = np.zeros(1, dtype=np.int32)
    ok = entry(None, ctypes.cast(copy_run, ctypes.c_void_p),
               ctypes.cast(x.ctypes.data, ctypes.c_void_p), ctypes.cast(out.ctypes.data, ctypes.c_void_p),
               1, 4, 4, 64.0, ctypes.cast(scaled.ctypes.data, ctypes.c_void_p),
               ctypes.cast(shifts.ctypes.data, ctypes.c_void_p))
    assert ok == 1
    # The wrapper scales into the plan's range and multiplies the inverse back out.
    np.testing.assert_allclose(out, x, rtol=1e-6, atol=1e-6)
