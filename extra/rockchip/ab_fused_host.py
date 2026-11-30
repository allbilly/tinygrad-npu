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

import argparse, hashlib, json, os, pathlib, statistics as st, subprocess, sys, time

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))   # the repo root, so `extra.rockchip.attn_native` is the package module

import thread_split  # noqa: E402
thread_split.install()
# The replay is part of the cell's configuration (`bench_replay_c.py` certifies this row). Without
# it this harness measures a different, ~2x slower path and no ratio carries over.
from tinygrad.llm.kernels import replay_c  # noqa: E402
replay_c.install()
import decode_measure as DM  # noqa: E402
PIN_ERROR = DM.pin_big_cores()

from tinygrad import Device, Tensor, TinyJit  # noqa: E402
from tinygrad.uop.ops import Ops  # noqa: E402
from tinygrad.llm.model import Transformer  # noqa: E402
import npu_linear as NL  # noqa: E402
# The *package* module object: model.py holds `extra.rockchip.attn_native`, and a bare
# `import attn_native` is a different module object, so toggling it does nothing (M518).
import importlib  # noqa: E402
AN = importlib.import_module("extra.rockchip.attn_native")
RN = importlib.import_module("extra.rockchip.rmsnorm_native")
import ffn_pack_native as FP  # noqa: E402

ROOT = pathlib.Path("/home/orangepi/pr/tinygrad")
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
                "extra/rockchip/ab_fused_host.py"):
        files[rel] = sha((ROOT / rel).read_text())
    return {"head": head, "extra_rockchip_dirty": bool(dirty), "file_sha256_16": files}


def setter(which: str):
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
        elif which == "sdk":
            NL.SDK_PREFILL = on
        elif which == "pack":
            NL.FFN_PACK_NATIVE, NL.PACK_ABLATE = on, False
        elif which == "packablate":
            NL.FFN_PACK_NATIVE, NL.PACK_ABLATE = True, on
        elif which == "packp":
            NL.FFN_PACK_NATIVE, NL.PACK_ABLATE = True, False
            NL.PACK_POOL = on
        elif which == "pack1":
            NL.FFN_PACK_NATIVE, NL.PACK_ABLATE = True, False
            NL.PACK_ONEPASS = on
        elif which == "rmsnative":
            import tinygrad.llm.model as _LM
            _LM.RMS_NORM_NATIVE = on
        elif which == "qk2":
            AN.QK2 = on
        elif which == "pv8":
            AN.PVH8_D8 = on
        elif which == "dqbo":
            # TIMING DIAGNOSTIC ONLY: the dequantise writes in the DPU order, so the on arm's model
            # output is garbage. It bounds what the blocked-activation port can win.
            NL.SDK_PREFILL, NL.PARALLEL_DEQUANT, NL.DQ_TILE, NL.DQ_BLOCKED_OUT = True, True, True, on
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
        "ffn_pack_separate": NL.FFN_PACK_SEPARATE,
        "pack_ablate": NL.PACK_ABLATE,
    }


class Arm:
    def __init__(self, label: str, jit: TinyJit):
        self.label = label
        self.jit = jit
        self.identity: dict = {}
        self.capture_ms: float = float("nan")


def build_arm(label: str, apply, model, prompt, temperature, pos_zero, position) -> Arm:
    """Trace, then capture, this arm with its own plans and its own `TinyJit`."""
    apply()

    def clear() -> None:
        NL._FUSED_PLANS.clear()
        NL._FUSED_PROGRAMS.clear()
        NL._QUANTISED.clear()
        NL._SKIP_QZ_OUT_DEVICES.clear()
        FP.Pack.emitted = 0
        AN._PROGRAM.clear()   # the attention source is baked per capture; never share across arms
        RN.CALLS = 0

    clear()
    arm = Arm(label, TinyJit(model._step))
    model.prefill_jit = arm.jit
    # cnt 0: eager trace. Builds the plans and compiles the C outside the capture.
    model(prompt, (pos_zero,), temperature).realize()
    # Reset so the identity describes the capture's emission, not the eager trace's.
    clear()
    apply()
    t0 = time.perf_counter()
    model(prompt, (pos_zero,), temperature).realize()   # cnt 1: capture
    arm.capture_ms = (time.perf_counter() - t0) * 1e3
    arm.identity = arm_identity()
    position.append(arm.identity)
    print(f"[arm {label}] captured in {arm.capture_ms:.0f} ms  {json.dumps(arm.identity)}", flush=True)
    return arm


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--rounds", type=int, default=3)
    ap.add_argument("--prompt", type=int, default=128)
    ap.add_argument("--context", type=int, default=512)
    ap.add_argument("--which", choices=("none", "quant", "dequant", "dqvec", "sdk", "pack", "packablate",
                                        "pack_sdk", "noattn8", "attn8qk", "attn8sm", "attn8pv", "qk16", "dqtile", "dqbo", "pv8", "qk2", "rmsnative", "pack1", "packp"),
                    default="none",
                    help="switch to toggle. `none` builds two identical captures as the fairness control.")
    ap.add_argument("--ckpt", default=CKPT)
    ap.add_argument("--out", default=None, help="report directory (default docs/rknpu/results/abba-<which>)")
    args = ap.parse_args()

    if args.prompt != 128:
        raise SystemExit("this row's fixture is 128 tokens; another length is a different row")
    ids = json.loads(FIXTURE.read_text())
    if len(ids) != 128:
        raise SystemExit(f"fixture has {len(ids)} ids, expected 128")
    max_context = args.context
    out_dir = pathlib.Path(args.out or ROOT / ("docs/rknpu/results/abba-" + args.which))
    out_dir.mkdir(parents=True, exist_ok=True)

    before = {"clocks": clocks(), "temp_c": temp_c(), "affinity": sorted(os.sched_getaffinity(0)),
              "pin_error": PIN_ERROR, "provenance": provenance(), "argv": sys.argv}
    print(f"[start] {json.dumps(before['clocks'])}  {before['temp_c']:.1f} C  "
          f"affinity={before['affinity']} pin_error={PIN_ERROR}", flush=True)

    model, _ = Transformer.from_gguf(args.ckpt, max_context=max_context)
    NL.fuse_linears(model)
    n_lin = NL.replace_linears(model)
    NL.prepare_linears(model)
    print(f"loaded, {n_lin} NPU linears, context {max_context}", flush=True)

    from tinygrad.uop.ops import UOp
    prompt = Tensor(ids, dtype="int32").reshape(1, args.prompt)
    temperature = Tensor([0.0])
    v_start = UOp.variable("start_pos", 0, max_context - 1)
    pos_zero = v_start.bind(0)

    apply = setter(args.which)
    applied: list[dict] = []
    off = build_arm("off", lambda: apply(False), model, prompt, temperature, pos_zero, applied)
    on = build_arm("on", lambda: apply(True), model, prompt, temperature, pos_zero, applied)

    # The arms must be different programs before any timing means anything.
    if args.which == "none":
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
    elif args.which in ("noattn8", "attn8qk", "attn8sm", "attn8pv", "qk16", "pv8", "qk2"):
        if off.identity["attn_digest"] == on.identity["attn_digest"]:
            raise SystemExit("noattn8 did not change the attention source")
    elif args.which == "pack_sdk":
        if off.identity["pack_kernels"] <= 0 or on.identity["pack_kernels"] <= 0:
            raise SystemExit(f"pack did not run in both arms: off={off.identity['pack_kernels']} "
                             f"on={on.identity['pack_kernels']}")
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit("pack_sdk did not change the emitted source")
    else:
        if off.identity["source_digest"] == on.identity["source_digest"]:
            raise SystemExit(f"{args.which} never reached the graph: both arms emitted "
                             f"{off.identity['source_digest']}")

    # Warm both captures in the same order they will be measured, so neither starts cold.
    for arm in (off, on):
        model.prefill_jit = arm.jit
        model(prompt, (pos_zero,), temperature).realize()
    print("warm-up done", flush=True)

    # The device split is not optional: a layout switch can trade device time for host time, and the
    # wall alone then hides which half moved. `submit_seconds` is the driver's own busy counter.
    npu_dev = Device["ROCKCHIP"]

    def measure(arm: Arm, r: int) -> tuple:
        model.prefill_jit = arm.jit
        t = temp_c()
        s0, k0, w0 = npu_dev.submit_count, npu_dev.task_count, npu_dev.submit_seconds
        t0 = time.perf_counter()
        model(prompt, (pos_zero,), temperature).realize()
        ms = (time.perf_counter() - t0) * 1e3
        return (r, arm.label, ms, t, npu_dev.submit_count - s0, npu_dev.task_count - k0,
                (npu_dev.submit_seconds - w0) * 1e3)

    rows: list[tuple] = []
    for r in range(args.rounds):
        for arm in (off, on, on, off):                      # ABBA
            row = measure(arm, r)
            rows.append(row)
            print(f"round {r} arm {arm.label:<3} {row[2]:8.2f} ms  device {row[6]:7.2f} ms  "
                  f"{row[4]:4d} submits  temp {row[3]:5.1f} C", flush=True)

    print(f"\n{'round':>5} {'off ms':>8} {'on ms':>8} {'ratio on/off':>13} {'dT(C)':>7} "
          f"{'off dev':>8} {'on dev':>8}")
    ratios = []
    for r in range(args.rounds):
        off_ms = [m for rr, a, m, *_ in rows if rr == r and a == "off"]
        on_ms = [m for rr, a, m, *_ in rows if rr == r and a == "on"]
        off_t = [t for rr, a, _, t, *_ in rows if rr == r and a == "off"]
        on_t = [t for rr, a, _, t, *_ in rows if rr == r and a == "on"]
        off_d = [d for rr, a, _, _, _, _, d in rows if rr == r and a == "off"]
        on_d = [d for rr, a, _, _, _, _, d in rows if rr == r and a == "on"]
        ratio = st.mean(on_ms) / st.mean(off_ms)
        ratios.append(ratio)
        print(f"{r:5} {st.mean(off_ms):8.2f} {st.mean(on_ms):8.2f} {ratio:12.4f}x "
              f"{st.mean(on_t) - st.mean(off_t):7.1f} {st.mean(off_d):8.2f} {st.mean(on_d):8.2f}")
    off_all = [m for _, a, m, *_ in rows if a == "off"]
    on_all = [m for _, a, m, *_ in rows if a == "on"]
    off_dev = [d for _, a, _, _, _, _, d in rows if a == "off"]
    on_dev = [d for _, a, _, _, _, _, d in rows if a == "on"]
    median_ratio = st.median(on_all) / st.median(off_all)
    print(f"\noff median {st.median(off_all):.2f} ms   on median {st.median(on_all):.2f} ms"
          f"   on/off {median_ratio:.4f}x")
    print(f"device median: off {st.median(off_dev):.2f} ms   on {st.median(on_dev):.2f} ms   "
          f"delta {st.median(on_dev) - st.median(off_dev):+.2f} ms")
    print(f"host median:   off {st.median(off_all) - st.median(off_dev):.2f} ms   "
          f"on {st.median(on_all) - st.median(on_dev):.2f} ms   "
          f"delta {(st.median(on_all) - st.median(on_dev)) - (st.median(off_all) - st.median(off_dev)):+.2f} ms")
    print(f"paired rounds where on is faster: {sum(1 for x in ratios if x < 1.0)}/{len(ratios)}")
    print(f"temperature range across all trials: {min(t for *_, t, _, _, _ in rows):.1f} - "
          f"{max(t for *_, t, _, _, _ in rows):.1f} C")
    print(f"off-arm spread {100*(max(off_all)-min(off_all))/st.median(off_all):.1f}%  "
          f"on-arm spread {100*(max(on_all)-min(on_all))/st.median(on_all):.1f}% "
          f"(AGENTS: >20% invalidates)")

    report = {
        "kind": "abba-in-process", "which": args.which, "prompt": args.prompt,
        "context": max_context, "checkpoint": args.ckpt, "npu_linears": n_lin,
        "rounds": args.rounds,
        "trials": [{"round": r, "arm": a, "ms": m, "temp_c": t, "submits": s, "tasks": k,
                    "device_ms": d} for r, a, m, t, s, k, d in rows],
        "off_median_ms": st.median(off_all), "on_median_ms": st.median(on_all),
        "on_over_off": median_ratio,
        "device_median_ms": {"off": st.median(off_dev), "on": st.median(on_dev)},
        "host_median_ms": {"off": st.median(off_all) - st.median(off_dev),
                           "on": st.median(on_all) - st.median(on_dev)},
        "paired_ratios": ratios,
        "rounds_on_faster": sum(1 for x in ratios if x < 1.0),
        "identities": {"off": off.identity, "on": on.identity},
        "capture_ms": {"off": off.capture_ms, "on": on.capture_ms},
        "before": before, "after": {"clocks": clocks(), "temp_c": temp_c()},
    }
    (out_dir / "report.json").write_text(json.dumps(report, indent=1))
    print(f"report {out_dir / 'report.json'}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
