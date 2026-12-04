#!/usr/bin/env python3
"""Run the oNPU reference on a model once and report its own timings.

The archive is read-only for design, but running it once is the oracle: it says what
the target actually is on this board, with its own recipe, rather than us inferring
it from a table.

Drives `python -m onpu.worker` over its JSON protocol: wait for `ready`, send one
`generate`, read events until one carries `ttft_ms`.

Usage: python extra/rockchip/run_ref.py --model <gguf> [--context 512] [--tokens 64]
"""
from __future__ import annotations

import argparse
import json
import os
import pathlib
import subprocess
import sys
import time

BACKEND = pathlib.Path.home() / "tinygrad"
ONPU = pathlib.Path.home() / "oNPU"   # overridable with --backend/--onpu (e.g. a patched copy)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--model", required=True)
    ap.add_argument("--context", type=int, default=512)
    ap.add_argument("--tokens", type=int, default=64)
    ap.add_argument("--warmups", type=int, default=2)
    ap.add_argument("--runs", type=int, default=3)
    # Default prompt is the SAME 128 tokens bench_llm uses, built through the tokenizer. The raw
    # x8 text is 612 tokens and the worker rejects it against context=512, so a runner whose
    # default arguments cannot run is worse than no runner (mistake.md M67).
    ap.add_argument("--prompt", default=None)
    ap.add_argument("--timeout", type=float, default=1800.0)
    ap.add_argument("--backend", default=None, help="tree providing the tinygrad package (default ~/tinygrad)")
    ap.add_argument("--onpu", default=None, help="tree providing the onpu package (default ~/oNPU)")
    ap.add_argument("--npu-decode", default="on", choices=("on", "off"),
                    help="off runs the reference's decode entirely on the CPU, which measures its host cost")
    ap.add_argument("--profile", action="store_true",
                    help="enable ONPU_REPLAY_PROFILE and dump per-call samples to --calls-out")
    ap.add_argument("--calls-out", default="/home/orangepi/pr/tinygrad/docs/rknpu/results/ref-calls.jsonl")
    ap.add_argument("--recipe", default="4b", choices=("4b", "auto"),
                    help="4b forces the Qwen3.5-4B environment this script was written for; auto leaves "
                         "the worker's own per-checksum recipe alone, which is the only correct mode for "
                         "any other model (the 4B vars set ONPU_INT8_EXPERT_DEPTHS=0 and "
                         "ONPU_CPU_TOKEN_INPUTS=1, and deepseekocr's recipe wants the opposite)")
    args = ap.parse_args()

    if args.prompt is None:
        sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent.parent))
        from tinygrad.llm.gguf import gguf_parse
        from tinygrad.llm.tokenizer import SimpleTokenizer
        _PROMPT = ("The history of the printing press begins with movable type in East Asia. "
                   "By the fifteenth century, metal type and oil-based ink made books cheap enough "
                   "for ordinary readers, and the resulting spread of literacy reshaped religion, "
                   "science, and politics across Europe. Printers set each page by hand, one letter "
                   "at a time, and a single mistake could ruin an entire sheet. ") * 8
        try:
            kv, _ = gguf_parse(args.model)
            tok = SimpleTokenizer.from_gguf_kv(kv)
            args.prompt = tok.decode(tok.encode(_PROMPT)[:128])
        except KeyError:
            # Some GGUFs (Gemma4) carry no `tokenizer.ggml.pre`, so a tokenizer cannot be built here.
            # The worker tokenises server-side and reports `prompt_tokens`; pass the text through and
            # let the profile carry the real count rather than aborting before the run.
            args.prompt = _PROMPT[:400]

    backend = pathlib.Path(args.backend) if args.backend else BACKEND
    onpu = pathlib.Path(args.onpu) if args.onpu else ONPU
    env = dict(os.environ)
    env.update(DEV="CPU", PYTHONPATH=os.pathsep.join([str(backend), str(onpu)]), DEBUG="0",
               REALIZE="1", HALF="1", PYTHONUNBUFFERED="1", BEAM="0",
               ONPU_PROFILE="ROCKCHIP", ONPU_NPU_PREFILL="on", ONPU_NPU_DECODE=args.npu_decode,
               ONPU_VISION_GPU="1")
    # The Qwen3.5 4B recipe's own environment (`rockchip_options.py:389-401`, the
    # `large = True` branch). Without these the worker tries a single >3 GiB NPU
    # allocation and the driver returns EFAULT, which is what blocked the first two
    # attempts: the archive splits weights across 3 IOMMU domains for exactly this.
    if args.recipe == "4b": env.update({
        "ONPU_SWIGLU_PREFILL_ROWS": "4", "ONPU_SWIGLU_PACK_STATIC_LAYOUT": "1",
        "ONPU_CPU_TOKEN_INPUTS": "1", "ONPU_ZERO_PAD_VIEWS": "1", "ONPU_SHARED_HOST_POOL": "1",
        "ONPU_PREFILL_CPU_TUNING": "1", "ONPU_CPU_PREFILL_LAYOUT": "1",
        "ONPU_REPLAY_BORROW_OUTPUTS": "1", "ONPU_REPLAY_BORROW_BATCH": "1",
        "ONPU_REPLAY_NATIVE_FROM": "1", "ONPU_REPLAY_NATIVE_FROM_LARGE": "1",
        "ONPU_GDN_DECODE_SPIN": "1", "ONPU_GDN_PREP_POOL": "1", "ONPU_FFN_PACKED_UPLOAD": "1",
        "ONPU_CPU_DECODE_POOL": "0", "ONPU_HOST_POOL_WFE": "1",
        "ONPU_GDN_DECODE_PREP_POOL": "1", "ONPU_GDN_DIRECT_DECODE": "1",
        "ONPU_CPU_GQA_PREFILL": "0", "ONPU_REPLAY_SCALAR_COPY": "1",
        "ONPU_REPLAY_DEDUP_GUARDS": "1", "ONPU_NPU_DOMAINS": "3",
        "ONPU_NPU_DOMAIN_BYTES": str(3 * 1024 ** 3),
        "ONPU_EXP2_FAST_PATH": "1", "ONPU_INT8_DECODE_NARROW_CBUF": "1",
        "ONPU_INT8_NATURAL2304": "1", "ONPU_INT8_SDK_PREFILL": "0",
        "ONPU_INT8_EXPERT_DEPTHS": "0",
    })
    else:
        for k in [k for k in env if k.startswith("ONPU_") and k not in
                  ("ONPU_PROFILE", "ONPU_REPLAY_PROFILE", "ONPU_REPLAY_CALLS_OUT")]:
            del env[k]
    if args.profile:
        # The replay collects per-label times into `profile_ns` but the text path never
        # prints them; ONPU_REPLAY_CALLS_OUT is the only channel that survives the
        # subprocess boundary. Profiling inflates the timings, so never quote a rate
        # from a --profile run.
        env["ONPU_REPLAY_PROFILE"] = "1"
        env["ONPU_REPLAY_CALLS_OUT"] = args.calls_out
        pathlib.Path(args.calls_out).unlink(missing_ok=True)
    python = backend / ".venv/bin/python"
    if not python.exists():          # a bare copy has no venv; use the original's interpreter
        python = BACKEND / ".venv/bin/python"
    cmd = [str(python), "-m", "onpu.worker", "--model", args.model, "--context", str(args.context),
           "--realize", "1", "--speculation", "off", "--draft-path", ""]
    print(f"launching: {' '.join(cmd[:6])} ...", flush=True)

    # stderr MUST be drained or redirected: the worker logs to it, and an unread 64 KiB pipe
    # blocks the worker forever right after `ready`. That deadlock, not any thermal gate, is
    # what made the first two re-runs hang with no TTFT.
    err_path = pathlib.Path("docs/rknpu/results/ref-worker.err")
    err_f = err_path.open("w")
    proc = subprocess.Popen(cmd, cwd=str(backend), env=env, stdin=subprocess.PIPE,
                            stdout=subprocess.PIPE, stderr=err_f, text=True, bufsize=1)
    started = time.perf_counter()
    sent = False
    trials: list[dict] = []
    try:
        for line in proc.stdout:
            if time.perf_counter() - started > args.timeout:
                print("timeout", flush=True)
                return 1
            try:
                event = json.loads(line)
            except json.JSONDecodeError:
                continue
            kind = event.get("event")
            if kind == "ready" and not sent:
                print(f"ready: {event.get('name')} context={event.get('context')} "
                      f"device={event.get('device')} after {time.perf_counter()-started:.1f}s", flush=True)
                body = {"model": pathlib.Path(args.model).stem,
                        "messages": [{"role": "user", "content": args.prompt}],
                        "max_tokens": args.tokens, "temperature": 0.0}
                proc.stdin.write(json.dumps({"op": "generate", "id": "t0", "body": body}) + "\n")
                proc.stdin.flush()
                sent = True
            elif kind == "error":
                print(f"error: {event.get('message')}", flush=True)
                return 1
            elif "ttft_ms" in (event.get("metrics") or {}):
                m = event.get("metrics") or {}
                trials.append(m)
                tag = "warmup" if len(trials) <= args.warmups else "trial"
                # With `--tokens` small the worker reports decode_tps=None; formatting it directly
                # kills the run after it has already paid the ~90 s load (M627).
                fmt = lambda v: "n/a" if v is None else f"{v:.2f}"
                print(f"{tag} {len(trials)}: ttft_ms={fmt(m.get('ttft_ms'))} "
                      f"prefill_tps={fmt(m.get('prefill_tps'))} decode_tps={fmt(m.get('decode_tps'))} "
                      f"prompt={m.get('prompt_tokens')} temp={float(pathlib.Path('/sys/class/thermal/thermal_zone0/temp').read_text())/1000:.1f}C",
                      flush=True)
                if len(trials) >= args.warmups + args.runs:
                    meas = [t["ttft_ms"] for t in trials[args.warmups:]]
                    dec = [t["decode_tps"] for t in trials[args.warmups:] if t.get("decode_tps") is not None]
                    import statistics as st
                    print(f"\nREFERENCE ttft {[round(x,2) for x in meas]} median {st.median(meas):.2f} ms")
                    if dec: print(f"REFERENCE decode {[round(x,3) for x in dec]} median {st.median(dec):.3f} tok/s")
                    print(f"prompt_tokens {trials[-1].get('prompt_tokens')} tokens {args.tokens}")
                    return 0
                proc.stdin.write(json.dumps({"op": "generate", "id": f"t{len(trials)}", "body": body}) + "\n")
                proc.stdin.flush()
    finally:
        proc.kill()
        # The worker reports failures on stderr, so never discard it: a silent exit is
        # what made the first reference attempt unattributable.
        err = proc.stderr.read() if proc.stderr else ""
        if err:
            print("--- worker stderr (tail) ---", flush=True)
            print("\n".join(err.strip().splitlines()[-25:]), flush=True)
    return 1


if __name__ == "__main__":
    sys.exit(main())
