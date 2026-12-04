#!/usr/bin/env python3
"""In-process ABBA A/B of one gemma4 prefill switch, with ONE CAPTURE PER ARM.

Why this was rewritten (M536): the previous version swapped a Python constant, cleared
`_FUSED_PLANS`/`_FUSED_PROGRAMS`, and then called the model's single `prefill_jit`. A `TinyJit`
traces on its second call and replays `self.captured` from then on (`tinygrad/engine/jit.py:127`),
so the warm-up captured one arm and every later trial, "off" included, replayed that capture. Its
0.3 % spread was repeatability of one program, not an A/B, and both of its verdicts are withdrawn.

This version builds a separate `TinyJit(model._step)` per arm, each with its own plans, its own
`@function` traces and its own hook configuration, and interleaves the captures A,B,B,A. It records
an identity digest per capture so the harness can prove two things before any lever is judged:

  --which none        two independent captures of the SAME configuration: the fairness control.
                      A correct harness puts them within a few ms of each other.
  --which sdk         a switch that is known to change the emitted body (SDK layout on/off).
                      Different digests AND a large delta are the positive control.

A lever is only reportable when its arms' digests differ, or (for `pack`) its mechanism count does.

Same convention as `bench_llm.py`: positions are bound UOps (bound once, because TinyJit keys the
capture on the UOp), temperature is a Tensor, and the call goes through `Transformer.__call__` with
`model.prefill_jit` pointing at the arm, so the measured path is the cell's path.

Usage:
  DEV=CPU .venv/bin/python extra/rockchip/ab_fused_host.py \
    --ckpt .../Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf --prompt 128 --which none --rounds 2
"""
from __future__ import annotations

import argparse, ctypes, hashlib, json, math, os, pathlib, re, statistics as st, subprocess, sys, threading, time, traceback
from collections.abc import Iterable

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))   # the repo root, so `extra.rockchip.kernels.cpu.attn_native` is the package module

import thread_split  # noqa: E402
thread_split.install()
# The replay is part of the cell's configuration (`bench_replay_c.py` certifies this row). Without
# it this harness measures a different, ~2x slower path and no ratio carries over.
from tinygrad.llm.kernels import replay_c  # noqa: E402
# Before `install()` and every emission: the per-layer delta needs a clock read per layer boundary.
# `SITE_TIMING` is deliberately OFF: it turns the pack arm's -5.40 ms host win into a +26.7 ms loss,
# so any A/B measured with per-call timing is measuring a different configuration. `SITE_STAMPS`
# reads the clock once per attention marker instead (~35 per prefill), in both arms, so the
# instrumentation cannot favour the arm that removes intra-layer calls.
replay_c.SITE_STAMPS = True
replay_c.SITE_STAMP_MATCH = ("rockchip_attn",)
replay_c.install()
import decode_measure as DM  # noqa: E402
PIN_ERROR = DM.pin_big_cores()

from tinygrad import Device, Tensor, TinyJit  # noqa: E402
from tinygrad.uop.ops import Ops  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
from kernels.npu import npu_linear as NL  # noqa: E402
# The *package* module object: model.py holds `extra.rockchip.kernels.cpu.attn_native`, and a bare
# `import attn_native` is a different module object, so toggling it does nothing (M518).
import importlib  # noqa: E402
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native")
RN = importlib.import_module("extra.rockchip.kernels.cpu.rmsnorm_native")
from kernels.cpu import ffn_pack_native as FP  # noqa: E402
import tinygrad.llm.gemma4 as _G4  # noqa: E402

#: The wide blocks the tree ships packed. Captured once at import so an arm can add one block and
#: the next arm can restore exactly what ships, rather than re-deriving it from the mutated constant.
WIDE_SHIPPED = tuple(NL.PACK_SEPARATE_LAYERS)


def _RC_SEG() -> int:
  import tinygrad.llm.kernels.replay_c as _RC
  return _RC.MAX_CALLS_PER_SEG


def _PLE_CALLS() -> int:
  """Packed side-gather calls, read from whichever module object the model imported."""
  import sys
  for name in ("extra.rockchip.kernels.cpu.embedding_native", "embedding_native"):
    mod = sys.modules.get(name)
    if mod is not None:
      return getattr(getattr(mod, "PackedQ8Embedding", None), "CALLS", 0)
  return 0

ROOT = pathlib.Path("/home/orangepi/pr/tinygrad")

#: Set once the model exists, so the attribution arms can reach it.
MODEL: list = []
#: How many per-layer norms `--which nonorm` marked. The fused-program digest cannot see a graph
#: ablation (it hashes `NL._FUSED_PROGRAMS` only), so this counter is the arm's identity.
ABLATED_NORMS: list = []
#: Attribution hook for `--which nonorm`: a marked `nn.RMSNorm` returns its input. Installed once,
#: inert unless an arm sets `_ablate` on the module.
def _install_norm_hook() -> None:
    import tinygrad.nn as _nn
    orig = _nn.RMSNorm.__call__
    def call(self, x):
        if getattr(self, "_ablate", False):
            return x
        return orig(self, x)
    if not getattr(_nn.RMSNorm, "_ablate_hook", False):
        _nn.RMSNorm.__call__, _nn.RMSNorm._ablate_hook = call, True
CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Gemma4-E2B/google_gemma-4-E2B-it-Q8_0.gguf"
FIXTURE = ROOT / "docs/rknpu/results/ref-gemma4-body/input_ids.json"

CLOCK_PATHS = {
    "ddr_hz": "/sys/class/devfreq/dmc/cur_freq",
    "npu_min_hz": "/sys/class/devfreq/fdab0000.npu/min_freq",
    "npu_cur_hz": "/sys/class/devfreq/fdab0000.npu/cur_freq",
    "cpu6_hz": "/sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq",
    "cpu6_gov": "/sys/devices/system/cpu/cpufreq/policy6/scaling_governor",
}


def temp_c() -> float:
    try:
        return float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000.0
    except OSError:
        return float("nan")


def clocks() -> dict:
    out = {}
    for name, path in CLOCK_PATHS.items():
        try:
            raw = pathlib.Path(path).read_text().strip()
            out[name] = int(raw) if raw.isdigit() else raw
        except OSError:
            out[name] = None
    return out


def sha(text: str) -> str:
    return hashlib.sha256(text.encode()).hexdigest()[:16]


def provenance() -> dict:
    head = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "HEAD"],
                          capture_output=True, text=True).stdout.strip()
    dirty = subprocess.run(["git", "-C", str(ROOT), "status", "--porcelain", "--", "extra/rockchip"],
                           capture_output=True, text=True).stdout.strip()
    files = {}
    for rel in ("extra/rockchip/npu_linear.py", "extra/rockchip/ffn_pack_native.py",
                "extra/rockchip/ab_fused_host.py", "extra/rockchip/attn.c", "extra/rockchip/attn_native.py",
                "tinygrad/llm/gemma4.py", "tinygrad/llm/model.py", "tinygrad/llm/kernels/replay_c.py"):
        files[rel] = sha((ROOT / rel).read_text())
    return {"head": head, "extra_rockchip_dirty": bool(dirty), "file_sha256_16": files}


def setter(which: str, pack_block_index: int | None = None):
    """Return `apply(on)` for the chosen switch. Every arm sets every constant it depends on."""
    def apply(on: bool) -> None:
        if which == "none":
            return
        if which == "quant":
            NL.PARALLEL_QUANT = on
        elif which == "dequant":
            NL.PARALLEL_DEQUANT = on
        elif which == "dqvec":
            NL.DQ_VEC = on
        elif which == "geluq":
            NL.FFN_GELU_QUANT = on
        elif which == "outhalf":
            # The wide gate/up dequantise writes `__fp16`; the activation and the down quantise then
            # read half the bytes. Numerics-changing (one rounding of the projection output), so the
            # gate is relative-RMS logits <= 0.01, never a digest.
            NL.OUT_HALF = on
        elif which == "fromsync":
            # DISABLED, not merely off: three forms of this arm wedged the NPU (whole-view, both
            # directions, and per-thread slice invalidation), each with `RKNPU: soft reset, num: 6`
            # and no trial. M561, M565, M566. Refuse to build the arm rather than let a later session
            # wedge the board a fourth time.
            raise SystemExit("fromsync is disabled: the EL0 invalidator wedges this driver (M566)")
        elif which == "syncnative":
            # The two per-call cache-maintenance operations through the probed EL0 instructions
            # instead of the RKNPU_MEM_SYNC ioctl. Cache maintenance changes visibility, not values,
            # so the gate is the logits digest plus unchanged submit and task counts.
            NL.SYNC_NATIVE = on
        elif which == "nople":
            # Attribution only: the whole per-layer-input path is removed - per_layer_model_proj,
            # per_layer_proj_norm, the segmented side gather, inp_gate, the gelu multiply, proj and
            # post_norm. That is the PLE class' price in model; numbers are garbage.
            for m in MODEL:
                if not hasattr(m, "_side_dim_orig"):
                    m._side_dim_orig = m.side_dim
                    for b in m.blk:
                        b._side_dim_orig = b.side_dim
                m.side_dim = 0 if on else m._side_dim_orig
                for b in m.blk:
                    b.side_dim = 0 if on else b._side_dim_orig
        elif which == "seg256":
            # The reference runs the whole prefill as one native replay; ours flushes a segment every
            # `MAX_CALLS_PER_SEG` calls, so the body is stitched from many. Regrouping to bigger
            # segments changes no arithmetic (bitwise at the model's 262144 logits), so this prices
            # the segment overhead and the locality it costs.
            import tinygrad.llm.kernels.replay_c as _RC
            _RC.MAX_CALLS_PER_SEG = 256 if on else 64
            _RC._CACHE.clear() if hasattr(_RC, "_CACHE") else None
        elif which == "kvrope":
            # rope(k) + the KV store as one kernel (`kv_rope_native`). Reaches the 15 non-shared
            # layers; a shared layer reads the source layer's cache and stores nothing.
            import tinygrad.llm.model as _LM
            _LM.KV_ROPE_FUSED = on
        elif which == "plegather":
            # The per-layer side embedding from the packed Q8 table (`embedding_native`), fp32 and
            # row-pooled, instead of the graph's masked sum over 16 chunked lookups. The packed
            # table is attached at load time (`PLE_GATHER_PACKED` is set before `from_gguf` for this
            # arm); the switch here decides whether the forward uses it.
            import tinygrad.llm.model as _LM
            _LM.PLE_GATHER_PACKED = on
        elif which == "blocknorm":
            # The five per-layer block norms through the fused kernel (`rmsnorm_native`), which its
            # own gate proves bitwise at f32/half/weightless. The q/k/v norms already use it.
            import tinygrad.llm.model as _LM
            _LM.BLOCK_NORM_NATIVE = on
        elif which == "nonorm":
            # Attribution only: the five per-layer norms return their input, so `E_32_512_3_4` and
            # `r_128_384_4` lose their reduce/apply and only the fused residual add is left. The
            # q/k/v norms are left alone: `--which rmsnative` already prices those as on par.
            ABLATED_NORMS.clear()
            for m in MODEL:
                for b in m.blk:
                    for name in ("attn_norm", "attn_post_norm", "ffn_norm", "ffn_post_norm", "post_norm"):
                        setattr(getattr(b, name), "_ablate", on)
                        if on: ABLATED_NORMS.append(1)
        elif which == "nopdq":
            # TIMING DIAGNOSTIC ONLY: the dequantise body is not emitted, so every consumer reads a
            # stale fp32 buffer. It measures what removing the class would save in model, which is
            # the ceiling for any fusion that deletes the fp32 write.
            NL.SKIP_DQ = on
        elif which == "nopqz":
            NL.SKIP_QZ = on
        elif which == "nopsync":
            NL.SKIP_SYNCS = on
        elif which == "sdk":
            NL.SDK_PREFILL = on
        elif which == "pack":
            NL.FFN_PACK_NATIVE, NL.PACK_ABLATE = on, False
        elif which == "packablate":
            NL.FFN_PACK_NATIVE, NL.PACK_ABLATE = True, on
        elif which == "packp":
            NL.FFN_PACK_NATIVE, NL.PACK_ABLATE = True, False
            NL.PACK_POOL = on
        elif which == "packsep":
            # The shipped narrow packs and the shipped wide set run in BOTH arms; the on arm adds one
            # zero-based wide block. A wide block's own interval is then the whole difference, without
            # the off arm also losing the blocks the tree already ships.
            NL.FFN_PACK_NATIVE, NL.FFN_PACK_SEPARATE, NL.FFN_PACK_WIDE = True, True, False
            NL.PACK_BATCH4, NL.PACK_POOL = True, True
            block = 15 if pack_block_index is None else pack_block_index
            NL.PACK_SEPARATE_LAYERS = (tuple(sorted({*WIDE_SHIPPED, block})) if on else WIDE_SHIPPED)
        elif which == "embedpack":
            # The main-token embedding through the packed Q8 gather. `gemma4.from_gguf` attaches the
            # table; this only chooses the reader, so both arms share one load and one table.
            _LM = importlib.import_module("tinygrad.llm.model")
            _LM.EMBED_PACKED = on
        elif which == "packsepall":
            # Every block is eligible; the pack's own gate still requires `separate`, so only the
            # two-plane blocks change. Each one's cost is then its own interval delta in one run.
            NL.FFN_PACK_NATIVE, NL.FFN_PACK_SEPARATE, NL.FFN_PACK_WIDE = True, True, False
            NL.PACK_BATCH4, NL.PACK_POOL = True, True
            NL.PACK_SEPARATE_LAYERS = tuple(range(64)) if on else WIDE_SHIPPED
        elif which == "packwide":
            # Single-scale pack: full-depth scan, one owner per row scale, window write per group.
            NL.FFN_PACK_NATIVE, NL.PACK_BATCH4, NL.FFN_PACK_WIDE = on, on, on
            NL.FFN_PACK_SEPARATE = False
        elif which == "packblock":
            # One zero-based block, chosen by `--pack-block-index`. Both arms carry the pack; only the
            # selected block runs it, so the wall delta is that block's own cost change.
            NL.FFN_PACK_NATIVE, NL.PACK_BATCH4, NL.PACK_POOL = True, True, True
            block = pack_block_index if pack_block_index is not None else 0
            NL.PACK_LAYERS = (block, block + 1) if on else (0, 0)
        elif which == "packl1":
            # BOTH arms keep the pack path installed; only the selected layer changes. Toggling
            # `FFN_PACK_NATIVE` instead changes the fallback of every other block (+40 gate/up
            # plans, measured), which made the earlier one-block delta non-local.
            NL.FFN_PACK_NATIVE, NL.PACK_BATCH4, NL.PACK_POOL = True, True, True
            NL.PACK_LAYERS = (0, 1) if on else (0, 0)
        elif which in ("packfirst", "packsecond"):
            NL.FFN_PACK_NATIVE, NL.PACK_BATCH4, NL.PACK_POOL = on, on, on
            NL.PACK_LAYERS = (0, 7) if which == "packfirst" else (7, 14) if on else None
        elif which == "pack4":
            # The same shippable form as `packnarrow`, with the four-row pack loop: four exp2
            # chains behind one range guard, transposed scratch, and the pool slicing the rows.
            # Bitwise against the shipped path in `check_ffn_pack_batch4.py`.
            NL.FFN_PACK_NATIVE, NL.PACK_BATCH4, NL.PACK_POOL = on, on, on
            NL.FFN_PACK_SEPARATE = False
        elif which == "packnarrow":
            # off = the shipped path. on = the pack for the 15 narrow blocks only (the wide ones
            # still decline it: `FFN_PACK_SEPARATE` off), with the tiled band loop. Bitwise at the
            # model's logits on the on arm, so this is the shippable form.
            NL.FFN_PACK_NATIVE, NL.PACK_BAND = on, on
            NL.FFN_PACK_SEPARATE, NL.PACK_ONEPASS, NL.PACK_POOL = False, True, True
        elif which == "packband":
            # Both arms run the in-C pack; the switch is the tiled band loop against the shipped
            # row-major one. Same arithmetic (bitwise at the real geometry standalone), so the
            # mechanism counter is the emitted source digest, which the harness checks per arm.
            NL.FFN_PACK_NATIVE, NL.PACK_BAND = True, on
            NL.PACK_ONEPASS, NL.PACK_POOL = True, False
        elif which == "pack1":
            NL.FFN_PACK_NATIVE, NL.PACK_ABLATE = True, False
            NL.PACK_ONEPASS = on
        elif which == "rmsnative":
            import tinygrad.llm.model as _LM
            _LM.RMS_NORM_NATIVE = on
        elif which == "qk44":
            # Retest the four-query, four-key QK block with the current prefill body and logits gate.
            AN.QK44 = on
        elif which == "qk2":
            AN.QK2 = on
        elif which == "softmax8":
            # Prefill softmax: scalar `exp2_scalar` per score, against four-lane `exp2_vec4` with
            # the same ascending sum. Bitwise at the kernel (`check_softmax8_bitwise.py`,
            # 0/524288 outputs) and gated on the model's logits digest below.
            AN.SOFTMAX_VEC8 = on
        elif which == "pvsplit":
            # The hoisted PV's key loop split at the block's common causal bound: no per-query
            # branch in the inner loop, and only the last seven keys take the masked path.
            AN.PVSPLIT = on
        elif which == "pv8":
            AN.PVH8_D8 = on
        elif which == "dqbo":
            # TIMING DIAGNOSTIC ONLY: the dequantise writes in the DPU order, so the on arm's model
            # output is garbage. It bounds what the blocked-activation port can win.
            NL.SDK_PREFILL, NL.PARALLEL_DEQUANT, NL.DQ_TILE, NL.DQ_BLOCKED_OUT = True, True, True, on
        elif which == "dqtilevec":
            # Both arms run the shipped SDK body and the shipped 32x32 tile; the switch is the tile
            # body's form: four scalar statements, or one F4 convert-multiply-multiply-store. The
            # scalar chain is `(float)s * a * w` left-associative with `fp contract(off)`, and the
            # vector form is that per lane, so the on arm must be bitwise.
            NL.SDK_PREFILL, NL.PARALLEL_DEQUANT, NL.DQ_TILE = True, True, True
            NL.DQ_TILE_VEC = on
        elif which == "dqtile":
            # Both arms use the SDK body and the serial dequantise; the switch is the tiled blocked
            # read. This is the candidate for the 49 ms host penalty the SDK body pays.
            NL.SDK_PREFILL, NL.PARALLEL_DEQUANT, NL.DQ_TILE = True, True, on
        elif which == "qk16":
            # Numerics-changing (q rounded to fp16, fp16 QK accumulation); a candidate needs the
            # relative-RMS logits gate, not a digest.
            AN.QK16 = on
        elif which in ("attn8qk", "attn8sm", "attn8pv"):
            # Attribution only, prefill kernel: stub one phase, numbers are garbage.
            AN.ATTN8_PHASE = which[len("attn8"):] if on else None
        elif which == "noattn8":
            # Attribution only: the prefill attention returns zeros, so every number is garbage.
            # It sizes the class in model; no result from this arm can be shipped.
            AN.NOATTN8 = on
        elif which == "pack_sdk":
            # Both arms pack; the switch is the gate/up body. The pack reads those planes, so the
            # SDK blocked layout (scattered) and the row-major one (sequential) are very different
            # customers even though the GEMM is faster with the SDK body.
            NL.FFN_PACK_NATIVE, NL.SDK_PREFILL = True, not on
        else:
            raise ValueError(which)
    return apply


def arm_identity() -> dict:
    """What the arm actually emitted. Equal digests mean the switch never reached the graph."""
    srcs = []
    for prog in NL._FUSED_PROGRAMS.values():
        src = next((s.arg for s in prog.src if s.op is Ops.SOURCE), "")
        srcs.append(hashlib.sha256(src.encode()).hexdigest()[:16])
    srcs.sort()
    attn_src = sorted(hashlib.sha256(next(s.arg for s in p.src if s.op is Ops.SOURCE).encode()).hexdigest()[:16]
                      for p in AN._PROGRAM.values())
    return {
        "n_programs": len(srcs),
        "n_attn_programs": len(attn_src),
        "rms_calls": RN.CALLS,
        "attn_digest": sha("".join(attn_src)),
        "source_digest": sha("".join(srcs)),
        "pack_kernels": FP.Pack.emitted,
        "skip_qz_out_devices": sorted(NL._SKIP_QZ_OUT_DEVICES),
        "parallel_quant": NL.PARALLEL_QUANT,
        "parallel_dequant": NL.PARALLEL_DEQUANT,
        "dq_vec": NL.DQ_VEC,
        "sdk_prefill": NL.SDK_PREFILL,
        "ffn_pack_native": NL.FFN_PACK_NATIVE,
        "gelu_quant_plans": sum(p.key.gelu_up for p in NL._FUSED_PLANS.values()),
        "native_syncs": sum(src.count("((int(*)(void*,unsigned long))") for src in srcs),
        "sync_from_native": NL.SYNC_FROM_NATIVE,
        "out_half": NL.OUT_HALF,
        "ffn_pack_separate": NL.FFN_PACK_SEPARATE,
        "embed_packed": bool(importlib.import_module("tinygrad.llm.model").EMBED_PACKED),
        "wide_pack_group_offsets": sorted(p.key.k_offset for p in NL._FUSED_PLANS.values()
                                          if p.key.pack is not None and p.key.pack[-1]),
        "pack_ablate": NL.PACK_ABLATE,
        "ablated_norms": len(ABLATED_NORMS),
        "block_rms_calls": _G4.BLOCK_RMS_CALLS,
        "ple_gather_calls": _PLE_CALLS(),
        "kv_rope_calls": _G4.KV_ROPE_CALLS[0],
        # 0 = the side table is read from the checkpoint's Q8 rows; 16 = the 4.38 GiB fp16 mirror.
        "side_mirror_chunks": _G4.SEGMENT_CHUNKS,
        "seg_calls": _RC_SEG(),
        # Global state the pack can perturb without changing the graph: the pooled payload buffers
        # (keyed by row count and stride) and the row-quantise skip set keyed on their addresses.
        "payload_pool": sorted((m, stride) for (_dev, m, stride) in NL._PAYLOAD_POOL),
        "quantised": len(NL._QUANTISED),
        "plan_strides": sorted((p.key.m, p.key.n, p.key.k, p.key.payload_stride, p.key.k_offset,
                                int(bool(p.key.gelu_up)), int(p.key.pack is not None))
                               for p in NL._FUSED_PLANS.values()),
    }


class Progress:
    """Durable stage log for the long, uninterruptible parts of a capture.

    Three consecutive runs of this harness died between `loaded` and the first arm's `captured`
    line with no evidence of where: one restart, one OOM kill, one 40-minute hang. The stage file
    and the heartbeat make that boundary observable, and the stack dump turns a hang into a line
    number. It writes to disk (not /tmp) and flushes every line, so it survives a kill.
    """

    def __init__(self, path: pathlib.Path | None, stall_s: float = 240.0):
        self.path, self.stall_s = path, stall_s
        self.stage_name, self.stage_t0 = "start", time.monotonic()
        self.dumped = False
        self._lock = threading.Lock()
        if path is not None:
            path.write_text("")
        self._thread = threading.Thread(target=self._beat, daemon=True)
        self._thread.start()

    def _write(self, line: str) -> None:
        with self._lock:
            print(f"[probe] {line}", flush=True)
            if self.path is not None:
                with self.path.open("a") as f:
                    f.write(f"{time.monotonic():.3f} {line}\n")

    @staticmethod
    def _mem() -> str:
        mi = {}
        for line in pathlib.Path("/proc/meminfo").read_text().splitlines():
            k, _, rest = line.partition(":")
            mi[k] = rest.split()[0]
        rss = 0
        for line in pathlib.Path("/proc/self/status").read_text().splitlines():
            if line.startswith("VmRSS:"):
                rss = int(line.split()[1])
        return f"rss={rss // 1024} MiB avail={int(mi.get('MemAvailable', 0)) // 1024} MiB"

    def stage(self, name: str):
        prog = self

        class _Ctx:
            def __enter__(self):
                with prog._lock:
                    prog.stage_name, prog.stage_t0, prog.dumped = name, time.monotonic(), False
                prog._write(f"BEGIN {name} {prog._mem()}")

            def __exit__(self, *exc):
                dt = (time.monotonic() - prog.stage_t0) * 1e3
                prog._write(f"END   {name} {dt:.0f} ms {prog._mem()}")
                return False
        return _Ctx()

    def _beat(self) -> None:
        while True:
            time.sleep(15.0)
            age = time.monotonic() - self.stage_t0
            self._write(f"beat  {self.stage_name} {age:.0f} s {self._mem()}")
            if age > self.stall_s and not self.dumped:
                self.dumped = True
                frames = sys._current_frames()
                for tid, frame in frames.items():
                    self._write(f"STALL thread {tid}\n" + "".join(traceback.format_stack(frame)))


_PROG = Progress(None)


class Arm:
    def __init__(self, label: str, jit: TinyJit):
        self.label = label
        self.jit = jit
        #: Replay segments this arm's capture compiled, so a per-trial drain reads only this arm.
        self.libs: tuple = ()
        self.identity: dict = {}
        self.capture_ms: float = float("nan")
        self.plans: tuple[NL._FusedInt8Plan, ...] = ()


def check_submit_status(plans: Iterable[NL._FusedInt8Plan], stage: str) -> None:
    for plan in plans:
        if err := plan.status.value:
            raise RuntimeError(f"{stage}: Rockchip submit failed with {err} ({plan.key})")


def replay_counters() -> tuple[float, int]:
    return replay_c.stats["exec_ms"], replay_c.stats["fell_back"]


def check_native_replay(before: tuple[float, int], stage: str) -> None:
    elapsed, fallbacks = replay_counters()
    if elapsed <= before[0] or fallbacks != before[1]:
        raise RuntimeError(f"{stage}: compiled native replay did not run without fallback")


def build_arm(label: str, apply, model, prompt, temperature, pos_zero, position) -> Arm:
    """Trace, then capture, this arm with its own plans and its own `TinyJit`."""
    apply()

    def clear() -> None:
        NL._FUSED_PLANS.clear()
        NL._FUSED_PROGRAMS.clear()
        NL._QUANTISED.clear()
        NL._PACK_SEEN = 0
        NL._TRACE_SEEN = 0
        NL._SKIP_QZ_OUT_DEVICES.clear()
        FP.Pack.emitted = 0
        AN._PROGRAM.clear()   # the attention source is baked per capture; never share across arms
        RN.CALLS = 0

    clear()
    seg_start = len(replay_c.COMPILED)
    arm = Arm(label, TinyJit(model._step))
    model.prefill_jit = arm.jit
    # cnt 0: eager trace. Builds the plans and compiles the C outside the capture.
    with _PROG.stage(f"{label}:eager"):
        model(prompt, (pos_zero,), temperature).realize()
        check_submit_status(NL._FUSED_PLANS.values(), f"{label}:eager")
    # Reset so the identity describes the capture's emission, not the eager trace's.
    clear()
    apply()
    t0 = time.perf_counter()
    with _PROG.stage(f"{label}:capture"):
        model(prompt, (pos_zero,), temperature).realize()   # cnt 1: capture
    arm.capture_ms = (time.perf_counter() - t0) * 1e3
    # `RC.COMPILED` entries are compile records (`.lib_path`); the drain needs the loaded library.
    arm.libs = tuple(ctypes.CDLL(c.lib_path) for c in replay_c.COMPILED[seg_start:])
    # A replay keeps the address of plan.status, so clearing the plan cache must not free it.
    arm.plans = tuple(NL._FUSED_PLANS.values())
    check_submit_status(arm.plans, f"{label}:capture")
    arm.identity = arm_identity()
    position.append(arm.identity)
    print(f"[arm {label}] captured in {arm.capture_ms:.0f} ms  {json.dumps(arm.identity)}", flush=True)
    return arm


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--rounds", type=int, default=3)
    ap.add_argument("--prompt", type=int, default=128)
    ap.add_argument("--context", type=int, default=512)
    ap.add_argument("--which", choices=("nople", "nonorm", "none", "nopdq", "nopqz", "nopsync", "blocknorm", "plegather", "kvrope", "seg256", "packband", "packnarrow", "pack4", "packblock", "packsep", "packsepall", "embedpack", "dqtilevec", "pvsplit", "quant", "dequant", "dqvec", "geluq", "outhalf", "syncnative", "fromsync", "sdk", "pack", "packablate",
                                        "pack_sdk", "noattn8", "attn8qk", "attn8sm", "attn8pv", "qk16", "dqtile", "dqbo", "pv8", "qk2", "qk44", "rmsnative", "pack1", "packp", "softmax8", "packwide", "packfirst", "packsecond", "packl1"),
                    default="none",
                    help="switch to toggle. `none` builds two identical captures as the fairness control.")
    ap.add_argument("--ckpt", default=CKPT)
    ap.add_argument("--out", default=None, help="report directory (default docs/rknpu/results/abba-<which>)")
    ap.add_argument("--capture-only", action="store_true",
                    help="build both arms, print their identities, and exit before any trial")
    ap.add_argument("--pack-block-index", type=int,
                     help="0-based block index for packblock (default 0) or packsep (default all wide blocks)")
    ap.add_argument("--trial-temp", type=float, default=70.0,
                    help="hold each trial until the thermal zone reads at or below this (default 70 C)")
    ap.add_argument("--cooldown-timeout", type=float, default=900.0,
                    help="abort if the board does not cool within this many seconds")
    args = ap.parse_args()

    if args.prompt != 128:
        raise SystemExit("this row's fixture is 128 tokens; another length is a different row")
    ids = json.loads(FIXTURE.read_text())
    if len(ids) != 128:
        raise SystemExit(f"fixture has {len(ids)} ids, expected 128")
    max_context = args.context
    out_dir = pathlib.Path(args.out or ROOT / ("docs/rknpu/results/abba-" + args.which))
    out_dir.mkdir(parents=True, exist_ok=True)
    global _PROG
    _PROG = Progress(out_dir / "progress.log")

    before = {"clocks": clocks(), "temp_c": temp_c(), "affinity": sorted(os.sched_getaffinity(0)),
              "pin_error": PIN_ERROR, "provenance": provenance(), "argv": sys.argv}
    print(f"[start] {json.dumps(before['clocks'])}  {before['temp_c']:.1f} C  "
          f"affinity={before['affinity']} pin_error={PIN_ERROR}", flush=True)
    if PIN_ERROR is not None or before["affinity"] != list(DM.BIG_CORES):
        raise SystemExit(f"expected CPU affinity {DM.BIG_CORES}, got {before['affinity']} ({PIN_ERROR})")

    if args.which in ("kvrope", "seg256"):
        # Isolate this arm's change; the packed side table costs 2.5 GB and is unchanged here.
        import tinygrad.llm.model as _LM0
        _LM0.PLE_GATHER_PACKED = False
    if args.which == "kvrope":
        # Isolate the KV/rope change: the packed side table costs 2.5 GB and this arm does not test it.
        import tinygrad.llm.model as _LM0
        _LM0.PLE_GATHER_PACKED = False
    if args.which == "plegather":
        # The packed table is built during load, so the switch has to be on before it.
        import tinygrad.llm.model as _LM
        _LM.PLE_GATHER_PACKED = True
    if args.which == "none":
        # The control must measure the shipped tree. The packed side table is built during load,
        # so the switch has to be on before it, exactly as the `plegather` arm does.
        import tinygrad.llm.model as _LM
        _LM.PLE_GATHER_PACKED = True
    model, _ = Transformer.from_gguf(args.ckpt, max_context=max_context)
    if not isinstance(model, _G4.Gemma4Transformer):
        raise SystemExit("this ABBA harness expects a Gemma4 model")
    MODEL[:] = [model]
    _install_norm_hook()
    NL.fuse_linears(model)
    n_lin = NL.replace_linears(model)
    NL.prepare_linears(model)
    print(f"loaded, {n_lin} NPU linears, context {max_context}", flush=True)

    from tinygrad.uop.ops import UOp
    # Realized once: a lazy input is realized inside `_prepare_jit_inputs` on every
    # forward, which measured 21-22 ms per call in this process (M619).
    prompt = Tensor(ids, dtype="int32").reshape(1, args.prompt).contiguous().realize()
    temperature = Tensor([0.0])
    v_start = UOp.variable("start_pos", 0, max_context - 1)
    pos_zero = v_start.bind(0)

    apply = setter(args.which, args.pack_block_index)
    applied: list[dict] = []
    off = build_arm("off", lambda: apply(False), model, prompt, temperature, pos_zero, applied)
    on = build_arm("on", lambda: apply(True), model, prompt, temperature, pos_zero, applied)

    # The arms must be different programs before any timing means anything.
    if args.which == "kvrope":
        if off.identity["kv_rope_calls"] != 0 or on.identity["kv_rope_calls"] < 10:
            raise SystemExit(f"kvrope did not fire: off={off.identity['kv_rope_calls']} "
                             f"on={on.identity['kv_rope_calls']}")
    elif args.which == "plegather":
        if off.identity["ple_gather_calls"] != 0 or on.identity["ple_gather_calls"] < 1:
            raise SystemExit(f"plegather did not fire: off={off.identity['ple_gather_calls']} "
                             f"on={on.identity['ple_gather_calls']}")
    elif args.which == "blocknorm":
        if off.identity["block_rms_calls"] != 0 or on.identity["block_rms_calls"] < 100:
            raise SystemExit(f"blocknorm did not fire: off={off.identity['block_rms_calls']} "
                             f"on={on.identity['block_rms_calls']}")
    elif args.which == "nonorm":
        # A graph ablation does not move the fused-program digest: gate on the counter instead.
        if off.identity["ablated_norms"] != 0 or on.identity["ablated_norms"] < 100:
            raise SystemExit(f"nonorm did not fire: off={off.identity['ablated_norms']} "
                             f"on={on.identity['ablated_norms']}")
    elif args.which == "nople":
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit("nople did not change the emitted source")
    elif args.which == "pvsplit":
        # The change is in attn.c, not in the graph source, so `attn_digest` is the identity.
        if off.identity["attn_digest"] == on.identity["attn_digest"]:
            raise SystemExit("pvsplit did not change the attention source")
    elif args.which == "dqtilevec":
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit("dqtilevec did not change the emitted source")
    elif args.which == "packnarrow":
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit("packnarrow did not change the emitted source")
    elif args.which == "packwide":
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit("packwide did not change the emitted source")
    elif args.which == "packsep":
        # Each packed wide block owns three K groups, and the shipped set already runs in both arms.
        want_off = 3 * len(WIDE_SHIPPED)
        off_groups, on_groups = (off.identity["wide_pack_group_offsets"],
                                 on.identity["wide_pack_group_offsets"])
        if len(off_groups) != want_off or len(on_groups) != want_off + 3:
            raise SystemExit(f"packsep should add one wide block: off {off_groups} on {on_groups}, "
                             f"shipped {WIDE_SHIPPED}")
        if set(off_groups) != {0, 4096, 8192} or set(on_groups) != {0, 4096, 8192}:
            raise SystemExit(f"packsep changed which K offsets are packed: {off_groups} -> {on_groups}")
    elif args.which == "embedpack":
        # The embedding is not a fused Linear, so the source digest cannot see it. The reader flag
        # and the packed kernel's own counter are the mechanism.
        if off.identity["embed_packed"] or not on.identity["embed_packed"]:
            raise SystemExit(f"embedpack did not switch the reader: "
                             f"{off.identity['embed_packed']}/{on.identity['embed_packed']}")
        if on.identity["ple_gather_calls"] <= off.identity["ple_gather_calls"]:
            raise SystemExit(f"embedpack added no packed gather call: "
                             f"{off.identity['ple_gather_calls']}/{on.identity['ple_gather_calls']}")
    elif args.which in ("packfirst", "packsecond", "packl1"):
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit(f"{args.which} did not change the emitted source")
    elif args.which == "pack4":
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit("pack4 did not change the emitted source")
    elif args.which == "packband":
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit("packband did not change the emitted source")
    elif args.which in ("nopdq", "nopqz", "nopsync"):
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit(f"{args.which} did not change the emitted source")
    elif args.which == "none":
        if off.identity["source_digest"] != on.identity["source_digest"]:
            raise SystemExit("control failed: two identical captures emitted different sources")
        if off.identity["pack_kernels"] != on.identity["pack_kernels"]:
            raise SystemExit("control failed: two identical captures emitted different pack counts")
    elif args.which == "pack":
        if on.identity["pack_kernels"] <= 0 or off.identity["pack_kernels"] != 0:
            raise SystemExit(f"pack did not fire: off={off.identity['pack_kernels']} "
                             f"on={on.identity['pack_kernels']}")
        # The in-C pack writes the down plan's own payload, so `skip_qz` is not used and the down
        # output never leaves the device. `pack_kernels` is the count that proves it ran.
        if on.identity["skip_qz_out_devices"] not in ([], ["ROCKCHIP"]):
            raise SystemExit(f"pack put the down output on the host: "
                             f"{on.identity['skip_qz_out_devices']}")
    elif args.which == "packablate":
        if off.identity["pack_kernels"] <= 0 or on.identity["pack_kernels"] != 0:
            raise SystemExit(f"ablation did not replace the pack: off={off.identity['pack_kernels']} "
                             f"on={on.identity['pack_kernels']}")
    elif args.which in ("pack1", "packp"):
        if off.identity["pack_kernels"] <= 0 or on.identity["pack_kernels"] <= 0:
            raise SystemExit(f"{args.which} did not run the pack in both arms")
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit(f"{args.which} did not change the emitted source")
    elif args.which == "pack1":
        if off.identity["pack_kernels"] <= 0 or on.identity["pack_kernels"] <= 0:
            raise SystemExit("pack1 did not run the pack in both arms")
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit("pack1 did not change the emitted source")
    elif args.which == "rmsnative":
        if off.identity["rms_calls"] != 0 or on.identity["rms_calls"] <= 0:
            raise SystemExit(f"rmsnative did not fire: off={off.identity['rms_calls']} "
                             f"on={on.identity['rms_calls']}")
    elif args.which in ("dqtile", "dqbo"):
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit(f"{args.which} did not change the fused source")
    elif args.which == "geluq":
        counts = (off.identity["gelu_quant_plans"], on.identity["gelu_quant_plans"])
        if counts != (0, 60):
            raise SystemExit(f"wide FFN GELU plans off/on {counts}, expected (0, 60)")
    elif args.which == "softmax8":
        # The change is in attn.c's source, not the graph, so `attn_digest` is the identity.
        if off.identity["attn_digest"] == on.identity["attn_digest"]:
            raise SystemExit("softmax8 did not change the attention source")
    elif args.which in ("noattn8", "attn8qk", "attn8sm", "attn8pv", "qk16", "pv8", "qk2", "qk44"):
        if off.identity["attn_digest"] == on.identity["attn_digest"]:
            raise SystemExit(f"{args.which} did not change the attention source")
    elif args.which == "pack_sdk":
        if off.identity["pack_kernels"] <= 0 or on.identity["pack_kernels"] <= 0:
            raise SystemExit(f"pack did not run in both arms: off={off.identity['pack_kernels']} "
                             f"on={on.identity['pack_kernels']}")
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit("pack_sdk did not change the emitted source")
    elif args.which == "seg256":
        # Regrouping replay segments cannot move the fused-program digest; the config is the identity.
        if off.identity["seg_calls"] != 64 or on.identity["seg_calls"] != 256:
            raise SystemExit(f"seg256 config not applied: off={off.identity['seg_calls']} "
                             f"on={on.identity['seg_calls']}")
    else:
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit(f"{args.which} never reached the graph: both arms emitted "
                             f"{off.identity['source_digest']}")

    if args.capture_only:
        print(json.dumps({"off": off.identity, "on": on.identity}, indent=1), flush=True)
        return 0

    # Warm both captures in the same order they will be measured, so neither starts cold.
    for arm in (off, on):
        model.prefill_jit = arm.jit
        with _PROG.stage(f"{arm.label}:warm"):
            replay_before = replay_counters()
            model(prompt, (pos_zero,), temperature).realize()
            check_submit_status(arm.plans, f"{arm.label}:warm")
            check_native_replay(replay_before, f"{arm.label}:warm")
    print("warm-up done", flush=True)

    # `submit_seconds` counts blocking ioctl wall, including time outside driver busy.
    npu_dev = Device["ROCKCHIP"]

    def wait_cool(limit: float, timeout_s: float) -> float:
        deadline = time.monotonic() + timeout_s
        while True:
            t = temp_c()
            if not math.isfinite(t):
                raise SystemExit("cannot read the thermal zone before an ABBA trial")
            if t <= limit:
                return t
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                raise SystemExit(f"cooldown timed out at {t:.1f} C (limit {limit:.1f} C)")
            time.sleep(min(5.0, remaining))

    ANSI = re.compile(r"\x1b\[[0-9;]*m")

    def arm_layers(arm: Arm, t0: int, t1: int) -> list[float] | None:
        """Wall ms per layer, from the marker stamps only.

        Each stamp is the CLOCK_MONOTONIC start of one `rockchip_attn` call, so the difference
        between consecutive stamps is the wall time of everything between them - the second half
        of block k plus the first half of block k+1. The pack changes block k's FFN, which sits in
        interval k+1, so that interval's paired delta is block k's delta. Intervals are wall, not
        sums of per-call timers: the two clock reads per marker are the same in both arms.
        """
        stamps: list[int] = []
        for lib in arm.libs:
            if not hasattr(lib, "replay_stamps"):
                return None
            ns = (ctypes.c_uint64 * 4096)(); ids = (ctypes.c_int * 4096)(); n = ctypes.c_int(0)
            lib.replay_stamps(ns, ids, ctypes.byref(n))
            stamps.extend(int(ns[i]) for i in range(n.value))
        if len(stamps) < 30:
            print(f"[layers {arm.label}] {len(stamps)} attention stamps: skipped", flush=True)
            return None
        edges = [t0] + stamps + [t1]
        return [(b - a) / 1e6 for a, b in zip(edges, edges[1:])]

    def drain(arm: Arm) -> None:
        """Empty every lib's stamp buffer before a timed call.

        The capture runs the forward once, so its 35 markers are still in the static arrays when
        the first measured trial starts; drained inside `arm_layers`, they made interval 0 span the
        whole capture (-4890 ms in `smoke-stamps2`). Draining here makes each trial's stamps its own.
        """
        for lib in arm.libs:
            if not hasattr(lib, "replay_stamps"):
                return
            ns = (ctypes.c_uint64 * 512)(); ids = (ctypes.c_int * 512)(); n = ctypes.c_int(0)
            lib.replay_stamps(ns, ids, ctypes.byref(n))

    def measure(arm: Arm, r: int) -> tuple:
        model.prefill_jit = arm.jit
        t = wait_cool(args.trial_temp, args.cooldown_timeout)
        drain(arm)
        with _PROG.stage(f"{arm.label}:trial{r}"):
            hz = clocks()
            s0, k0, w0 = npu_dev.submit_count, npu_dev.task_count, npu_dev.submit_seconds
            replay_before = replay_counters()
            t0_ns = time.perf_counter_ns()
            model(prompt, (pos_zero,), temperature).realize()
            t1_ns = time.perf_counter_ns()
            ms = (t1_ns - t0_ns) / 1e6
            end_hz = clocks()
            check_submit_status(arm.plans, f"{arm.label}:trial{r}")
            check_native_replay(replay_before, f"{arm.label}:trial{r}")
        return (r, arm.label, ms, t, npu_dev.submit_count - s0, npu_dev.task_count - k0,
                (npu_dev.submit_seconds - w0) * 1e3, hz, end_hz, arm_layers(arm, t0_ns, t1_ns))

    rows: list[tuple] = []
    for r in range(args.rounds):
        for arm in (off, on, on, off):                      # ABBA
            row = measure(arm, r)
            rows.append(row)
            print(f"round {r} arm {arm.label:<3} {row[2]:8.2f} ms  device {row[6]:7.2f} ms  "
                  f"{row[4]:4d} submits  temp {row[3]:5.1f} C  "
                  f"npu {row[7]['npu_cur_hz']}/{row[8]['npu_cur_hz']}", flush=True)

    print(f"\n{'round':>5} {'off ms':>8} {'on ms':>8} {'ratio on/off':>13} {'dT(C)':>7} "
          f"{'off dev':>8} {'on dev':>8}")
    ratios = []
    for r in range(args.rounds):
        off_ms = [m for rr, a, m, *_ in rows if rr == r and a == "off"]
        on_ms = [m for rr, a, m, *_ in rows if rr == r and a == "on"]
        off_t = [t for rr, a, _, t, *_ in rows if rr == r and a == "off"]
        on_t = [t for rr, a, _, t, *_ in rows if rr == r and a == "on"]
        off_d = [d for rr, a, _, _, _, _, d, *_ in rows if rr == r and a == "off"]
        on_d = [d for rr, a, _, _, _, _, d, *_ in rows if rr == r and a == "on"]
        ratio = st.mean(on_ms) / st.mean(off_ms)
        ratios.append(ratio)
        print(f"{r:5} {st.mean(off_ms):8.2f} {st.mean(on_ms):8.2f} {ratio:12.4f}x "
              f"{st.mean(on_t) - st.mean(off_t):7.1f} {st.mean(off_d):8.2f} {st.mean(on_d):8.2f}")
    layer_deltas = None
    if all(row[9] is not None for row in rows):
        per_round = []
        for r in range(args.rounds):
            off_l = [x[9] for x in rows if x[0] == r and x[1] == "off"]
            on_l = [x[9] for x in rows if x[0] == r and x[1] == "on"]
            nseg = min(len(x) for x in off_l + on_l)
            per_round.append([st.mean([o[i] for o in off_l]) - st.mean([o[i] for o in on_l])
                              for i in range(nseg)])
        agree = [all((d[i] > 0) == (per_round[0][i] > 0) for d in per_round)
                 for i in range(len(per_round[0]))]
        layer_deltas = {"per_round": per_round, "sign_agree": agree}
        print(f"\n{'interval':>8} {'delta off-on (ms)':>20} {'sign':>6}")
        labels = {0, 1, 2, 3, len(per_round[0]) - 1}
        if args.pack_block_index is not None:
            labels.add(args.pack_block_index + 1)
        for i in sorted(i for i in labels if 0 <= i < len(per_round[0])):
            print(f"{i:8d} {per_round[0][i]:20.3f} "
                  f"{'ok' if agree[i] else 'mixed':>6}")
        tot = [sum(d) for d in per_round]
        print(f"{'ALL':>7} {tot[0]:20.3f}  rounds {[round(x, 2) for x in tot]}")
    off_all = [m for _, a, m, *_ in rows if a == "off"]
    on_all = [m for _, a, m, *_ in rows if a == "on"]
    off_dev = [d for _, a, _, _, _, _, d, *_ in rows if a == "off"]
    on_dev = [d for _, a, _, _, _, _, d, *_ in rows if a == "on"]
    off_host = st.median(m - d for m, d in zip(off_all, off_dev, strict=True))
    on_host = st.median(m - d for m, d in zip(on_all, on_dev, strict=True))
    median_ratio = st.median(on_all) / st.median(off_all)
    print(f"\noff median {st.median(off_all):.2f} ms   on median {st.median(on_all):.2f} ms"
          f"   on/off {median_ratio:.4f}x")
    print(f"device median: off {st.median(off_dev):.2f} ms   on {st.median(on_dev):.2f} ms   "
          f"delta {st.median(on_dev) - st.median(off_dev):+.2f} ms")
    print(f"host median:   off {off_host:.2f} ms   on {on_host:.2f} ms   delta {on_host - off_host:+.2f} ms")
    print(f"paired rounds where on is faster: {sum(1 for x in ratios if x < 1.0)}/{len(ratios)}")
    temperatures = [row[3] for row in rows]
    print(f"temperature range across all trials: {min(temperatures):.1f} - {max(temperatures):.1f} C")
    samples = [hz for row in rows for hz in row[7:9]]
    npu_hz = {hz["npu_cur_hz"] for hz in samples}
    spreads = [(max(arm) - min(arm)) / st.median(arm) for arm in (off_all, on_all)]
    problems = []
    if len(npu_hz) != 1 or not npu_hz <= {800000000, 1000000000}:
        problems.append("trials do not share a verified NPU clock")
    if any(hz["ddr_hz"] != 2112000000 or hz["npu_min_hz"] != 1000000000 or
           hz["cpu6_hz"] != 2256000 or hz["cpu6_gov"] != "performance" for hz in samples):
        problems.append("trial clocks were not pinned")
    if max(spreads) > 0.2:
        problems.append("arm spread exceeds 20%")
    logits_gate = None
    if args.which in ("geluq", "qk44", "outhalf", "fromsync", "softmax8", "pack4", "packwide",
                      "packfirst", "packsecond", "packl1", "packblock", "packsep", "packsepall", "embedpack") and not problems:
        import numpy as np

        if {row[4:6] for row in rows} != {(297, 1302)}:
            problems.append("expected 297 submits and 1302 tasks in both arms")
        else:
            outputs = []
            gate_jits = (TinyJit(model.logits), TinyJit(model.logits))
            gate_identities = {}
            for arm, logits_jit in zip((off, on), gate_jits, strict=True):
                enabled = arm is on
                apply(enabled)
                NL._FUSED_PLANS.clear()
                NL._FUSED_PROGRAMS.clear()
                NL._QUANTISED.clear()
                NL._PACK_SEEN = 0
                AN._PROGRAM.clear()
                wait_cool(args.trial_temp, args.cooldown_timeout)
                with _PROG.stage(f"{arm.label}:logits"):
                    logits_jit(prompt, pos_zero).realize()
                    logits_jit(prompt, pos_zero).realize()
                    b0, k0 = npu_dev.submit_count, npu_dev.task_count
                    replay_before = replay_counters()
                    outputs.append(logits_jit(prompt, pos_zero).numpy().ravel().copy())
                    check_submit_status(NL._FUSED_PLANS.values(), f"{arm.label}:logits")
                    check_native_replay(replay_before, f"{arm.label}:logits")
                ident = arm_identity()
                gate_identities[arm.label] = {
                    "gelu_quant_plans": ident["gelu_quant_plans"], "attn_digest": ident["attn_digest"],
                    "wide_pack_group_offsets": ident["wide_pack_group_offsets"],
                    "submits": npu_dev.submit_count - b0, "tasks": npu_dev.task_count - k0}
                if gate_identities[arm.label] != {
                    "gelu_quant_plans": arm.identity["gelu_quant_plans"], "attn_digest": arm.identity["attn_digest"],
                    "wide_pack_group_offsets": arm.identity["wide_pack_group_offsets"],
                    "submits": 297, "tasks": 1302,
                }:
                    problems.append(f"{arm.label}: logits and timed captures differ in work or mechanism")
            left, right = outputs
            bitwise = left.tobytes() == right.tobytes()
            # A numerics-changing arm is judged by relative RMS against the 0.01 bar, not a digest.
            rms = float(np.sqrt(np.mean((left - right) ** 2)) / max(float(np.sqrt(np.mean(left ** 2))), 1e-30))
            logits_gate = {"bitwise": bitwise, "relative_rms": rms, "values": left.size,
                           "identities": gate_identities,
                           "sha256_16": [hashlib.sha256(x.tobytes()).hexdigest()[:16] for x in outputs],
                           "max_abs_diff": float(np.max(np.abs(left - right)))}
            print(f"logits gate: {json.dumps(logits_gate)}", flush=True)
            # The one-pack form shares ONE row scale across the down K groups, while the shipped path
            # scales each group separately: that is a real numerics change, judged by relative RMS.
            passed = bitwise if args.which in ("geluq", "qk44", "fromsync", "softmax8", "pack4",
                                                "packfirst", "packsecond", "packl1",
                                                "packblock", "packsep", "packsepall", "embedpack") else rms <= 0.01
            if args.which == "packsep" and logits_gate["sha256_16"][0] != "ab0fd5e80c0b2c3c":
                problems.append("packsep control logits differ from the pinned fixture")
            if not passed or left.size != 262144:
                problems.append(f"logits gate failed: bitwise={bitwise} relative_rms={rms:.6f}")
    print(f"NPU clocks at trial boundaries: {npu_hz}")
    print(f"off-arm spread {spreads[0]:.1%}  on-arm spread {spreads[1]:.1%}")
    if problems:
        print("INVALID: " + "; ".join(problems))

    report = {
        "kind": "abba-in-process", "which": args.which, "prompt": args.prompt,
        "pack_block_index": args.pack_block_index,
        "context": max_context, "checkpoint": args.ckpt, "npu_linears": n_lin,
        "rounds": args.rounds,
        "trials": [{"round": r, "arm": a, "ms": m, "temp_c": t, "submits": s, "tasks": k,
                    "device_ms": d, "npu_cur_hz": hz["npu_cur_hz"], "cpu6_hz": hz["cpu6_hz"],
                    "clocks_start": hz, "clocks_end": end_hz, "layer_ms": layers}
                   for r, a, m, t, s, k, d, hz, end_hz, layers in rows],
        "problems": problems,
        "native_replay_verified": True,
        "logits_gate": logits_gate,
        "trial_temp_limit_c": args.trial_temp,
        "off_median_ms": st.median(off_all), "on_median_ms": st.median(on_all),
        "on_over_off": median_ratio,
        "device_median_ms": {"off": st.median(off_dev), "on": st.median(on_dev)},
        "host_median_ms": {"off": off_host, "on": on_host},
        "paired_ratios": ratios,
        "layer_deltas": layer_deltas,
        "rounds_on_faster": sum(1 for x in ratios if x < 1.0),
        "identities": {"off": off.identity, "on": on.identity},
        "capture_ms": {"off": off.capture_ms, "on": on.capture_ms},
        "before": before, "after": {"clocks": clocks(), "temp_c": temp_c()},
    }
    (out_dir / "report.json").write_text(json.dumps(report, indent=1))
    print(f"report {out_dir / 'report.json'}", flush=True)
    return int(bool(problems))


if __name__ == "__main__":
    raise SystemExit(main())
