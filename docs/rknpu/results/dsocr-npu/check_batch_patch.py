#!/usr/bin/env python3
"""One 64-expert chain emitted at a base `m`, then patched per expert at runtime.

`check_expert_batch.py` proved the geometry with a body *emitted per expert at that expert's own m*,
which cannot exist in a captured forward: `m` is data-dependent (the router's counts), so the body
would have to be built after the capture. This proves the in-model form instead:

  1. emit every body once at m=1 (a legal shape that is never executed as-is),
  2. patch, per body, the twelve registers `_matmul_body` bakes `m` into, plus the three addresses
     (lhs at word 25, weight at 34, dst at 61 -- derived by diffing bodies, not assumed),
  3. one submit, then compare every expert against float64.

If this matches, the program only needs the per-expert `m` and the prefix sums at runtime, and the
twelve register formulas are the ones `_matmul_body` already writes.

  DEV=CPU python docs/rknpu/results/dsocr-npu/check_batch_patch.py
"""
from __future__ import annotations

import ctypes, pathlib, sys, time

import numpy as np

ROOT = pathlib.Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "extra/rockchip"))
import decode_measure  # noqa: F401  # pins affinity
import thread_split; thread_split.install()

from tinygrad import Device  # noqa: E402
from tinygrad.llm.gguf import gguf_parse  # noqa: E402
from tinygrad.runtime.ops_rockchip import _encode_task_chain, _matmul_body, _matmul_parts  # noqa: E402
from tinygrad.runtime.autogen import rockchip as rk  # noqa: E402

CK = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/DeepSeekOCR-3B(A570M)/DeepSeek-OCR-Q8_0.gguf"
N, K, TOK, PER = 896, 1280, 128, 6

# word index within a body -> register name (see _MATMUL_REGISTERS); derived by diffing bodies at m=1
# and m=2 and by moving each address, not read off the struct
# the union over m=1..51 (not just m=1 vs 2: CBUF's `banks` changes at m=13 for k=1280 and lives in
# two words, 0 and 15, while `_matmul_body` bakes it once per register group)
M_WORDS = (0, 8, 10, 11, 15, 16, 28, 29, 30, 54, 62, 63, 74, 94)
LHS_WORD, RHS_WORD, DST_WORD = 25, 34, 61


def dequant_expert(data: np.ndarray, expert: int, n: int, k: int) -> np.ndarray:
    blocks = k // 32
    row_bytes = blocks * 34
    e = data[expert * n * row_bytes:(expert + 1) * n * row_bytes].reshape(n, blocks, 34)
    scales = e[:, :, 0:2].copy().view(np.float16).astype(np.float32)
    codes = e[:, :, 2:34].view(np.int8).astype(np.float32)
    return (codes * scales).reshape(n, k)


def pack(w: np.ndarray, n: int, k: int) -> np.ndarray:
    return w.reshape(n // 16, 16, k // 32, 32).transpose(0, 2, 1, 3).copy()


def upload(dev, array: np.ndarray):
    storage = dev.allocator.alloc(array.nbytes)
    dev.allocator._copyin(storage.buf, memoryview(bytearray(array.tobytes())))
    return storage.buf


def set_word(words, index: int, value: int) -> None:
    """Write the 32-bit value of a command word, keeping its target and register id."""
    words[index] = (words[index] & 0xffff00000000ffff) | ((value & 0xffffffff) << 16)


def main() -> int:
    dev = Device["ROCKCHIP"]
    kv, entries = gguf_parse(CK)
    raw = entries["blk.1.ffn_gate_exps.weight"][0].numpy()
    rng = np.random.default_rng(7)
    sel = np.stack([rng.choice(64, PER, replace=False) for _ in range(TOK)])
    tokens = (rng.standard_normal((TOK, K)) * 0.6).astype(np.float32)
    rows = {e: np.nonzero(sel == e)[0].tolist() for e in range(64)}
    counts = [len(rows[e]) for e in range(64)]
    ms = [max(1, c) for c in counts]
    print(f"pairs {sum(counts)} over 64 experts, max rows/expert {max(counts)}, sum(ms) {sum(ms)}")

    w64 = {e: dequant_expert(raw, e, N, K) for e in range(64)}
    packed = np.concatenate([pack(w64[e], N, K) for e in range(64)]).astype(np.float16)
    wbuf = upload(dev, packed)

    lhs_off = np.concatenate([[0], np.cumsum([m * K for m in ms])])
    lhs_np = np.zeros(int(lhs_off[-1]), np.float16)
    for e in range(64):
        m = ms[e]
        blk = np.zeros((m, K), np.float16)
        if counts[e]: blk[:counts[e]] = tokens[rows[e]]
        lhs_np[int(lhs_off[e]):int(lhs_off[e + 1])] = blk.reshape(m, K // 8, 8).transpose(1, 0, 2).reshape(-1)
    lhs = upload(dev, lhs_np)
    out_off = np.concatenate([[0], np.cumsum([m * N for m in ms])])
    outs = upload(dev, np.zeros(int(out_off[-1]), np.float32))

    parts_of = {}
    bodies = []
    for e in range(64):                       # the emitted shape: m=1, dummy addresses
        parts = _matmul_parts(1, N, K, 3, int8=False)
        parts_of[e] = parts
        for part, (off, w) in enumerate(parts):
            bodies.append(_matmul_body(1, w, K, 0, 0, 0))
    cmd, task, tasks, core_mask, subcores = _encode_task_chain(dev, tuple(bodies), 3)

    # per-body word offset inside the command buffer, same rounding the encoder uses
    offs, o = [], 0
    for b in bodies:
        offs.append(o)
        o += ((len(b) + 4 + 1) // 2) * 2
    words = (ctypes.c_uint64 * (cmd.size // 8)).from_address(cmd.addr)

    def patch(m_of: np.ndarray, vary_addresses: bool) -> None:
        for t, e in enumerate(np.repeat(np.arange(64), 3)):
            part = t % 3
            off, w = parts_of[e][part]
            ref = _matmul_body(int(m_of[e]), w, K, 0, 0, 0)
            for idx in M_WORDS:
                words[offs[t] + idx] = ref[idx]
            if vary_addresses:
                set_word(words, offs[t] + LHS_WORD, lhs.dma + int(lhs_off[e]) * 2)
                set_word(words, offs[t] + RHS_WORD, wbuf.dma + e * N * K * 2 + off * K * 2)
                set_word(words, offs[t] + DST_WORD, outs.dma + int(out_off[e]) * 4 + off * int(m_of[e]) * 4)
        dev.sync(cmd, rk.RKNPU_MEM_SYNC_TO_DEVICE)

    def submit() -> None:
        rk.DRM_IOCTL_RKNPU_SUBMIT(dev.fd, flags=rk.RKNPU_JOB_PC | rk.RKNPU_JOB_BLOCK | rk.RKNPU_JOB_PINGPONG,
                                  timeout=6000, task_start=0, task_number=tasks, task_counter=0, priority=0,
                                  task_obj_addr=task.meta.obj_addr, iommu_domain_id=dev.domain, task_base_addr=0,
                                  hw_elapse_time=0, core_mask=core_mask, fence_fd=-1,
                                  subcore_task=(rk.struct_rknpu_subcore_task * 5)(
                                      *[rk.struct_rknpu_subcore_task(*s) for s in subcores]))

    patch(np.array(ms), True)
    submit()
    dev.sync(outs, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    flat = np.frombuffer(bytes((ctypes.c_ubyte * (int(out_off[-1]) * 4)).from_address(outs.addr)), dtype=np.float32)
    got = [flat[int(out_off[e]):int(out_off[e + 1])].reshape(N // 4, ms[e], 4).transpose(1, 0, 2).reshape(ms[e], N)
           for e in range(64)]

    worst = 0.0
    for e in range(64):
        if not counts[e]: continue
        refv = tokens[rows[e]].astype(np.float64) @ w64[e].astype(np.float64).T
        val = got[e][:counts[e]].astype(np.float64)
        worst = max(worst, np.abs(val - refv).max() / max(np.abs(refv).max(), 1e-9))
    print(f"worst relative error over 64 experts, patched chain: {worst:.3e}")

    # control: the m words must matter. Patch the addresses but leave every body at m=1, on a zeroed
    # output buffer so the control cannot read the correct rows the first submit left behind.
    ctypes.memset(outs.addr, 0, outs.size)
    patch(np.ones(64, int), True)
    submit()
    dev.sync(outs, rk.RKNPU_MEM_SYNC_FROM_DEVICE)
    flat = np.frombuffer(bytes((ctypes.c_ubyte * (int(out_off[-1]) * 4)).from_address(outs.addr)), dtype=np.float32)
    worst1 = 0.0
    for e in range(64):
        if not counts[e]: continue
        refv = tokens[rows[e]].astype(np.float64) @ w64[e].astype(np.float64).T
        val = flat[int(out_off[e]):int(out_off[e + 1])].reshape(N // 4, ms[e], 4).transpose(1, 0, 2).reshape(ms[e], N)
        worst1 = max(worst1, np.abs(val[:counts[e]].astype(np.float64) - refv).max() / max(np.abs(refv).max(), 1e-9))
    print(f"control, same chain without the m patch: {worst1:.3e}  (must be large: proves the patch does work)")

    ts = []
    for _ in range(10):
        patch(np.array(ms), True)
        t0 = time.perf_counter(); submit(); ts.append((time.perf_counter() - t0) * 1e3)
    print(f"one patched 64-expert submit: median {np.median(ts):.3f} ms  spread {min(ts):.3f}-{max(ts):.3f}")
    ok = worst < 5e-3 and worst1 > 1e-2
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
