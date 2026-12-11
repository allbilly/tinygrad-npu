#!/usr/bin/env python3
"""Baseline prefill/decode timing for one GGUF on the native tinygrad path.

Protocol: 128-token prompt, 64 greedy decode steps, 1 warm-up pass, 3 measured
passes. Reports every trial plus the median, so a warm-up artifact stays visible.
"""
from __future__ import annotations

import argparse, hashlib, json, os, pathlib, statistics, subprocess, sys, time

import decode_measure as dm

# Read the start temperature before the heavy imports in `main`. On this board two seconds of
# tinygrad import is enough to move the sensor ~3 C, which made the start gate flaky rather than
# strict. `bench_replay_c` overrides this with an even earlier read.
def _temp_now() -> float | None:
    try: return float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000
    except (OSError, ValueError): return None

PROCESS_START_TEMP_C = _temp_now()

PROMPT = ("The history of the printing press begins with movable type in East Asia. "
          "By the fifteenth century, metal type and oil-based ink made books cheap enough "
          "for ordinary readers, and the resulting spread of literacy reshaped religion, "
          "science, and politics across Europe. Printers set each page by hand, one letter "
          "at a time, and a single mistake could ruin an entire sheet. ") * 8


def sha256(path: pathlib.Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for block in iter(lambda: handle.read(1 << 22), b""):
            digest.update(block)
    return digest.hexdigest()


def _read(path: str) -> str | None:
    try:
        return pathlib.Path(path).read_text().strip()
    except OSError:
        return None


def thermal() -> dict:
    """Per-trial temperature and live clocks.

    This exists because `clocks_start`/`clocks_end` cannot detect a thermal ramp *inside* a
    run, and a ramp charged to whichever code path ran later is exactly how two A/B verdicts
    were got wrong (+27.7 ms and +11.57 ms, both neutral when measured fairly with an
    in-process ABBA). Recording it per trial makes the fairness of a comparison checkable
    after the fact instead of assumed.
    """
    def rd(path: str) -> float | None:
        try:
            return float(pathlib.Path(path).read_text().strip())
        except OSError:
            return None
    temp = rd("/sys/class/thermal/thermal_zone0/temp")
    return {
        "temp_c": round(temp / 1000.0, 1) if temp is not None else None,
        "npu_cur_hz": rd("/sys/class/devfreq/fdab0000.npu/cur_freq"),
        "ddr_cur_hz": rd("/sys/class/devfreq/dmc/cur_freq"),
        "cpu6_cur_hz": rd("/sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq"),
        "cpu6_governor": (pathlib.Path("/sys/devices/system/cpu/cpufreq/policy6/scaling_governor").read_text().strip()
                          if pathlib.Path("/sys/devices/system/cpu/cpufreq/policy6/scaling_governor").exists() else None),
    }

def clocks() -> dict:
    """Device state at call time, recorded so a row can be checked after the fact."""
    return {
        "npu_min_hz": _read("/sys/class/devfreq/fdab0000.npu/min_freq"),
        "npu_max_hz": _read("/sys/class/devfreq/fdab0000.npu/max_freq"),
        "npu_cur_hz": _read("/sys/class/devfreq/fdab0000.npu/cur_freq"),
        "npu_governor": _read("/sys/class/devfreq/fdab0000.npu/governor"),
        "ddr_cur_hz": _read("/sys/class/devfreq/dmc/cur_freq"),
        "cpu4_cur_hz": _read("/sys/devices/system/cpu/cpufreq/policy4/scaling_cur_freq"),
        "cpu4_governor": _read("/sys/devices/system/cpu/cpufreq/policy4/scaling_governor"),
        "cpu6_cur_hz": _read("/sys/devices/system/cpu/cpufreq/policy6/scaling_cur_freq"),
        "cpu6_governor": _read("/sys/devices/system/cpu/cpufreq/policy6/scaling_governor"),
        "temperature_c": round(int(_read("/sys/class/thermal/thermal_zone0/temp") or 0) / 1000, 1),
    }


def source_identity() -> dict:
    """Identify the working source, including local scripts absent from HEAD."""
    import tinygrad
    root = pathlib.Path(__file__).resolve().parents[2]
    if pathlib.Path(tinygrad.__file__).resolve().parent != root / "tinygrad":
        raise RuntimeError("benchmark imported tinygrad from outside this checkout")
    paths = ("tinygrad", "extra/rockchip")
    def git(*args): return subprocess.check_output(("git", "-C", str(root), *args))
    tracked = git("diff", "--no-ext-diff", "--binary", "HEAD", "--", *paths)
    extra = [root / p for p in git("ls-files", "-z", "--others", "--exclude-standard", "--", *paths).decode().split("\0") if p]
    return {"head": git("rev-parse", "HEAD").decode().strip(), "python": sys.executable, "backend": tinygrad.__file__,
            "tracked_diff_sha256": hashlib.sha256(tracked).hexdigest(),
            "untracked_sha256": {str(p.relative_to(root)): sha256(p) for p in sorted(extra)}}


# fuse_linears is REQUIRED for this tree: with it disabled Qwen2-0.5B reads 305 ms / 41.49 tok/s against
# 138.2 / 46.19 fused (2.2x), because the fused-cols path only exists for fused Linears. An earlier A/B
# that appeared to favour disabling it was invalid - `bench_nofuse.py` used runpy.run_path, which
# re-executes bench_llm.py in a fresh namespace and therefore ignored the attribute it set, so both arms
# ran fused and the <1% differences were noise.
FUSE_LINEARS = True

def install_minicpm4_host(model, arch: str) -> int:
  """Fold MiniCPM4's two per-layer norms and its scaled stream adds into the NPU consumers.

  Returns the number of blocks installed (0 = not eligible, graph path kept). All-or-nothing: if any
  block's consumers are not single-tile NPULinears, nothing is installed. The norm path is the
  landed `attn_q_a_norm` construction (`norm=` on the fused Linear's quantise); `norm_exact` picks
  the division-form arithmetic that is bitwise with `rmsnorm_native`. The residual path sets
  `res_scale` on `attn_output`/`ffn_down` so their dequantise emits the graph's own
  `fma(y, rs, x)`. Requires `fuse_linears` and `replace_linears` to have run.
  """
  if arch != "minicpm":
    return 0
  import tinygrad.llm.model as _M
  from kernels.npu.npu_linear import NPULinear as _NPULinear, K_TILE as _K_TILE, TILE as _LINEAR_TILE
  def _norm_consumer(linear, width: int) -> bool:
    if not isinstance(linear, _NPULinear) or (linear.columns, linear.depth) != (width, 1024):
      return False
    # One column tile and one K tile is exactly the norm branch's contract; the packer then has one
    # entry for `(tile, 0)`. Geometry only, so this can be checked before `prepare`.
    tile = _LINEAR_TILE if _LINEAR_TILE in linear.grids else linear.tile
    return linear.columns <= tile and linear.depth <= _K_TILE
  blocks = list(getattr(model, 'blk', []))
  eligible = bool(blocks) and all(
    type(b) is _M.TransformerBlock and isinstance(b, _M.FFNBlock)
    and _norm_consumer(getattr(b, 'attn_qkv', None), 1280)
    and _norm_consumer(getattr(b, 'ffn_gateup', None), 8192)
    and isinstance(getattr(b, 'attn_output', None), _NPULinear)
    and isinstance(getattr(b, 'ffn_down', None), _NPULinear)
    and getattr(b.config, 'residual_scale', 1.0) != 1.0
    for b in blocks)
  if not eligible:
    if blocks: print("minicpm4 host: consumers are not single-tile NPULinears; graph norms kept", flush=True)
    return 0
  for b in blocks:
    # Realized here, outside the JIT capture: the quantise reads the weight's address from the plan,
    # and a lazy cast would realize inside the capture (usage of device disallowed).
    b._attn_norm_w16 = b.attn_norm.weight.float().contiguous().realize()
    b._ffn_norm_w16 = b.ffn_norm.weight.float().contiguous().realize()
    b.attn_norm_fused = b.ffn_norm_fused = True
    b.attn_output.res_scale = b.ffn_down.res_scale = b.config.residual_scale
    b.attn_output.fuses_residual_scale = b.ffn_down.fuses_residual_scale = True
  print(f"minicpm4 host: {len(blocks)} blocks, attn_norm->qkv and ffn_norm->gateup, "
        f"residual scale {blocks[0].config.residual_scale:.5f}", flush=True)
  return len(blocks)


def install_minicpm4_swiglu(model, arch: str) -> int:
  """Install `swiglu_native` on every MiniCPM4 FFN block's fused gate/up output.

  MiniCPM4's 8192-wide fused gate|up is already handled by the global path at half=4096
  (`rockchip_swiglu_1_4096` at T=1, `rockchip_swiglu2_128_4096` at T=128). This per-block install
  makes that contract explicit, so a later change to the global width allowlist cannot silently
  move MiniCPM4's decode back to the graph. Returns the number of blocks installed.
  """
  if arch != "minicpm":
    return 0
  import tinygrad.llm.model as _M
  from kernels.cpu import swiglu_native as _swiglu
  installed = 0
  for block in getattr(model, "blk", []):
    if getattr(block, "ffn_gateup", None) is None or not _M._swiglu_config_ok(block.config):
      continue
    block.cpu_swiglu_fused = _swiglu.gated_any
    block.cpu_swiglu = _swiglu.gated2
    installed += 1
  if installed: print(f"minicpm4 swiglu: {installed} blocks", flush=True)
  return installed


def main(*, replay_installed: bool = False) -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--ckpt", type=pathlib.Path, required=True)
    parser.add_argument("--name", required=True)
    parser.add_argument("--out", type=pathlib.Path, required=True)
    parser.add_argument("--warmups", type=int, default=None)
    parser.add_argument("--runs", type=int, default=3)
    parser.add_argument("--prompt", type=int, help="input token count (default 128 outside oracle mode)")
    parser.add_argument("--gen", type=int, default=64)
    # The reference runs context 512 (`run_ref.py --context 512`). Our default sizes the cache to the
    # workload, which makes attention cheaper than theirs, so a gap measured at the default is
    # understated. Pass --context 512 for a like-for-like number.
    parser.add_argument("--context", type=int, default=None)
    parser.add_argument("--npu", action="store_true", help="replace nn.Linear with the generic NPU GEMM")
    parser.add_argument("--embd", action="store_true",
                        help="pass the embedding row from the caller (hoisted lookup) instead of the "
                             "in-graph O(vocab) mask; measures the shipped decode path, not a probe")
    parser.add_argument("--oracle-prompt", type=pathlib.Path,
                        help="140-ID reference workload JSON; generate 64 outputs including the TTFT token")
    parser.add_argument("--pilot", action="store_true", help="record oracle clocks and temperature; never a target verdict")
    parser.add_argument("--expect-submits", type=int, default=None,
                        help="decode submits per token for this route. Default: the frozen control (259). "
                             "A fused route must pass its own count (e.g. 203) or the run is invalid.")
    parser.add_argument("--cool-to", type=float, metavar="MAX_C",
                        help="block until the board is at or below MAX_C before every measured trial. A run's "
                             "own load walks the band upward without it, and the last trial pays: measured "
                             "qwen35-4b 1212.9 / 1251.7 / 1402.4 at 79.5 -> 83.2 C, a 15.6% spread that is the "
                             "board, not the model")
    parser.add_argument("--thermal-band", nargs=2, type=float, metavar=("MIN_C", "MAX_C"),
                        help="predeclared timed band from the pilot, required for non-pilot oracle runs")
    parser.add_argument("--null-rounds", type=int, default=0, help="run this many full ABBA rounds with identical arms")
    parser.add_argument("--null-steps", type=int, default=16,
                        help="outputs per null arm (default 16): keeps the envelope below the 75 C trip")
    parser.add_argument("--quick", action="store_true",
                        help="iteration mode: 16-token prompt, 8 decode tokens, no warm-up, 1 pass. "
                             "Surfaces crashes and gross regressions in ~1/16 the time of the full protocol. "
                             "Never quote a --quick number as a measurement.")
    args = parser.parse_args()
    workload, initial = None, None
    if args.oracle_prompt:
        if not replay_installed or not args.npu:
            parser.error("use bench_replay_c.py --npu with --oracle-prompt")
        if any(os.environ.get(k, "0") not in ("0", "") for k in ("DEBUG", "PROFILE", "BEAM")):
            parser.error("oracle timing requires DEBUG=0, PROFILE=0 and BEAM=0")
        pilot_warmups = (args.pilot or args.null_rounds) and args.warmups in (None, 0, 1)
        if (args.quick or args.prompt not in (None, dm.PROMPT_TOKENS) or args.context not in (None, dm.CONTEXT)
            or args.gen != dm.OUTPUT_TOKENS or not (args.warmups in (None, 3) or pilot_warmups)
            or not (args.runs == 3 or (args.pilot and 1 <= args.runs <= 3))):
            parser.error("oracle protocol requires 140 input tokens, context 512, 64 outputs, 3+3, and no --quick "
                         "(a pilot may use one warm-up and one trial)")
        if args.null_steps < 4:
            parser.error("--null-steps must be at least 4")
        if args.thermal_band and not (0 < args.thermal_band[0] < args.thermal_band[1] <= 100):
            parser.error("invalid thermal band")
        if args.null_rounds < 0 or 0 < args.null_rounds < 5:
            parser.error("use at least five rounds to qualify null pairs")
        if (args.pilot and (args.thermal_band or args.null_rounds)) or (not args.pilot and not args.thermal_band):
            parser.error("choose --pilot alone, or a --thermal-band for measured or null runs")
        try: workload = dm.Workload.read(args.oracle_prompt)
        except (OSError, ValueError) as e: parser.error(f"oracle prompt: {e}")
        if (args.out / "report.json").exists(): parser.error("oracle report already exists; use a fresh --out")
        args.prompt, args.context = dm.PROMPT_TOKENS, dm.CONTEXT
        # A pilot sizes the timed band, not the result; a null sizes noise. One warm-up is enough.
        args.warmups = args.warmups if args.warmups is not None else (1 if (args.pilot or args.null_rounds) else 3)
        initial = dm.board_sample()
        problems = dm.clock_problems(initial)
        # Use the process-start temperature: the sample taken after imports has already warmed.
        start_c = PROCESS_START_TEMP_C if PROCESS_START_TEMP_C is not None else initial["temp_c"]
        initial["process_start_temp_c"] = start_c
        # The start window is a sanity check only: the sensor oscillates +-3 C. The binding gates
        # are the declared timed band and the hard 74 C ceiling on every measured sample.
        if start_c is None or not 50.0 <= start_c <= 62.0:
            problems.append(f"expected a 50-62 °C start, got {start_c} °C")
        if problems: parser.error("; ".join(problems) + ". Check the canonical prepare_clocks_rk3588.sh before running.")
    elif args.pilot or args.thermal_band or args.null_rounds:
        parser.error("--pilot, --thermal-band and --null-rounds require --oracle-prompt")
    elif args.prompt is None:
        args.prompt = 128
    if args.quick:
        args.prompt, args.gen, args.runs = 16, 8, 1
        # A warm-up is what removes JIT capture from the decode figure, so keep it
        # available in quick mode even though the default is off.
        args.warmups = 0 if args.warmups is None else args.warmups
    elif args.warmups is None:
        args.warmups = 1
    # Label by protocol, not by flag: a short run with a warm-up is still not a
    # measurement, and a full-length run without --quick still is.
    full_protocol = args.prompt >= 128 and args.gen >= 64 and args.warmups >= 1 and args.runs >= 3
    args.out.mkdir(parents=True, exist_ok=True)
    checkpoint_sha256 = sha256(args.ckpt)
    if workload and workload.checkpoint_sha256 != checkpoint_sha256: parser.error("checkpoint does not match oracle fixture")
    source_before = source_identity() if workload or (replay_installed and (pathlib.Path(__file__).resolve().parents[2] / ".git").exists()) else None
    replay_stats = None
    if replay_installed:
        from tinygrad.llm.kernels.replay_c import stats as replay_stats

    from tinygrad import Device, Tensor
    from tinygrad.llm.gguf import gguf_parse
    from tinygrad.llm.model import Transformer
    from tinygrad.llm.tokenizer import SimpleTokenizer

    if workload and Device.DEFAULT != "CPU": parser.error("oracle control expects a CPU host device (DEV=CPU:CLANG)")
    kv, _ = gguf_parse(str(args.ckpt))
    if workload:
        import tinygrad.llm.model as M
        if kv["general.architecture"] != "qwen35" or M.LOGITS_OUT or not M.GREEDY_SAMPLING:
            parser.error("oracle protocol needs Qwen3.5 with production greedy sampling")
        vocab = len(kv["tokenizer.ggml.tokens"])
        if max((*workload.prompt_ids, *workload.stop_ids)) >= vocab: parser.error("oracle token ID is out of vocabulary")
        ids, prompt_source = list(workload.prompt_ids), workload.provenance
    else:
        try:
            tokenizer = SimpleTokenizer.from_gguf_kv(kv)
            ids = tokenizer.encode(PROMPT)[:args.prompt]
            prompt_source = "tokenizer"
        except Exception:
            vocab = len(kv["tokenizer.ggml.tokens"]) if "tokenizer.ggml.tokens" in kv else kv[f"{kv['general.architecture']}.vocab_size"]
            ids = [1] + [(i * 37 + 11) % (vocab - 1) + 1 for i in range(args.prompt - 1)]
            prompt_source = "synthetic"
    if len(ids) < args.prompt:
        ids = (ids * (args.prompt // max(1, len(ids)) + 1))[:args.prompt]
    max_context = args.context or (args.prompt + args.gen + 16)

    started = time.time()
    model, _ = Transformer.from_gguf(str(args.ckpt), max_context=max_context)
    # Backend-local prefill shortcut: the final dense block's FFN only needs the last prompt row.
    # Installed here so tinygrad/llm/model.py stays on upstream; the log records whether it applied.
    from last_token_ffn import install as install_last_token_ffn
    install_last_token_ffn(model)
    # ChatGLM3: gate|up is one 27392-wide buffer (`split_at=13696` misses the 24384 tile boundary)
    # and the graph then fuses the gated activation into one scalar-per-lane kernel (`E_3424_4`:
    # 28 calls, 4.89 ms of a 201 ms token). The native single-buffer kernel transcribes the same
    # exp2 polynomial and `(g/d)*u` order (`check_chatglm3_swiglu.py`: 0 differing values on the
    # real block) and splits the lane loop across the pool at decode; the two-buffer hook covers
    # the split and separate gate/up layouts. Installed per block, so no other model changes.
    if kv.get("general.architecture") == "chatglm":
      from kernels.cpu import swiglu_native as _swiglu
      chatglm_blocks = 0
      for block in getattr(model, "blk", []):
        block.cpu_swiglu_fused = _swiglu.gated_any
        block.cpu_swiglu = _swiglu.gated2
        chatglm_blocks += 1
      if chatglm_blocks: print(f"chatglm swiglu: {chatglm_blocks} blocks", flush=True)
    # Gemma3n AltUp: snapshot both FP16 projection tables once, after load and before any JIT
    # capture. The production recipe pins ONPU_STATIC_GEMM_ROWS=8; `configure` returns 0 for every
    # model without the two AltUp tables, so this is inert outside Gemma3n.
    static_projections = 0
    static_row_block = None
    if getattr(model, "altup_proj", None) is not None and getattr(model, "altup_unembd_proj", None) is not None:
      from kernels.cpu.static_gemm_native import configure as configure_static, STATIC_GEMM_ROW_BLOCK
      static_projections = configure_static(model)
      static_row_block = STATIC_GEMM_ROW_BLOCK
      if static_projections:
        print(f"static altup projections: {static_projections} "
              f"(row block {static_row_block})", flush=True)
    # RWKV7: one C pass over the token axis replaces the generic per-token recurrence. It also
    # switches prefill from serial (one row at a time) to a chunk, which is what the NPU baseline
    # needs; the CPU reference keeps the serial path (the scan's per-call cost dominates decode
    # there). No-op for every other architecture.
    if args.npu:
        try:
            from kernels.cpu.rwkv_scan_native import configure as configure_rwkv_scan
            rwkv_blocks = configure_rwkv_scan(model)
        except ImportError:
            rwkv_blocks = 0
        if rwkv_blocks: print(f"rwkv scan: {rwkv_blocks} blocks", flush=True)
    # Do not realize every parameter here. The weights stay lazy and each Linear
    # dequantizes its own slice inside prepare(), which drops the source after
    # packing. Realizing up front costs 7 GB of shmem on Qwen3.5 4B (4 GB -> 11 GB)
    # before a single NPU buffer exists, which is what pushed it into OOM.
    npu_linears = 0
    npu_bytes = 0
    if args.npu:
        from kernels.npu.npu_linear import packed_weight_bytes, prepare_linears, replace_linears
        from kernels.npu.npu_linear import fuse_linears
        # npu_linear.fuse_linears' own docstring says "MEASURED AND REJECTED -- do not call this"
        # (prefill 2771 -> 3179 ms, +14.7%) but kept "because the qkv half alone may pay at m==1".
        # This bench has always called it, so every quoted row includes it. The constant makes the
        # A/B explicit instead of accidental; see extra/rockchip/bench_nofuse.py for the other arm.
        fused = fuse_linears(model) if FUSE_LINEARS else 0
        print(f"fused {fused} groups (qkv+gate, alpha+beta, qkv+gate+alpha/beta, gate/up)", flush=True)
        npu_linears = replace_linears(model)
        prepare_linears(model)
        # MLA blocks: fold attn_q_a_norm into attn_q_b's activation quantise, removing one host
        # kernel and one pass over q_a per layer. MiniCPM3: 62 blocks, decode 5.516/5.529 ->
        # 5.577/5.578 tok/s, host 49.3/48.5 -> 47.2 ms, NPU unchanged, greedy ids identical.
        # The f16 norm weight is realized here: the kernel writes its buffer address into the plan,
        # and a lazy cast would realize inside the JIT capture (usage of device disallowed).
        try:
          import tinygrad.llm.model as _M
          from kernels.npu.npu_linear import NPULinear as _NPULinear, K_TILE as _K_TILE
          qa_fused = 0
          for block in getattr(model, 'blk', []):
            qb = getattr(block, 'attn_q_b', None)
            nw = getattr(getattr(block, 'attn_q_a_norm', None), 'weight', None)
            if not (isinstance(block, _M.MLATransformerBlock) and isinstance(qb, _NPULinear) and nw is not None):
              continue
            # The norm branch needs one column tile, one K tile and one packed entry per grid;
            # anything else falls back to the graph norm instead of aborting inside capture.
            if qb.depth > _K_TILE or qb.columns > qb.tile or nw.shape[-1] != qb.depth:
              continue
            if not all(sum(1 for e in qb.packed if e[0] == g and e[1] == 0) == 1 for g in qb.grids):
              continue
            block._q_a_norm_w16 = nw.half().contiguous().realize()
            block.q_a_norm_fused = True; qa_fused += 1
          if qa_fused: print(f"qa norm fused: {qa_fused}", flush=True)
        except Exception as e:
          print(f"qa norm fusion skipped: {type(e).__name__}: {e}", flush=True)
        install_minicpm4_host(model, kv.get("general.architecture"))
        install_minicpm4_swiglu(model, kv.get("general.architecture"))
        # Gemma3n FFN: one host kernel for the threshold + tanh-GELU + gate*up on the fused buffer.
        # `gated` returns None outside the supported prefill geometry, so decode keeps the graph.
        try:
          from kernels.cpu import sparse_gelu_native as _sparse_gelu
          sparse_blocks = 0
          for block in getattr(model, 'blk', []):
            if hasattr(block, 'ffn_gateup') and hasattr(block, 'sparsity'):
              block.cpu_sparse_gelu = _sparse_gelu.gated; sparse_blocks += 1
          if sparse_blocks: print(f"sparse gelu: {sparse_blocks} blocks", flush=True)
        except ImportError:
          pass
        # Gemma3n prefill: fuse the per-layer side chain (rms, scale, add) into one host kernel.
        try:
          from kernels.cpu import side_chain_native as _side_chain
          if hasattr(model, 'per_layer_token_embd') and hasattr(model, 'per_layer_proj_norm'):
            model.cpu_side_chain = _side_chain.chain
            print("side chain: on", flush=True)
        except ImportError:
          pass
        npu_bytes = packed_weight_bytes(model)
    else:
        from tinygrad.nn.state import get_parameters
        for parameter in get_parameters(model):
            parameter.realize()
    load_seconds = time.time() - started

    temperature = Tensor([0.0])
    # Realized once, outside every trial. A lazy input is realized inside `_prepare_jit_inputs` on
    # every forward, and that 512-byte realize costs 21-22 ms per call in this process (1.2 ms in a
    # bare one), measured 5/5 as 468.5 -> 446.5 ms per prefill (`M619`). The comment below about
    # binding `v_start` once is the same defect class: per-trial setup inside the timed region.
    prompt_tensor = Tensor(ids, dtype="int32").reshape(1, args.prompt).contiguous().realize()
    # Hoisted lookup (`--embd`): the row is gathered here, from a zero-copy view of the fp16 table, so
    # the captured graph does not run nn/_embedding_fwd's mask over all 248,320 vocabulary entries.
    # Zero-copy because the mask selects exactly one non-zero fp16 row and sums it with zeros, which is
    # that row; the gather reads the same fp16 bytes.
    embd_rows = None
    if args.embd:
        import ctypes, numpy as np
        w = model.token_embd.weight
        u = w.realize().uop
        embd_rows = np.ctypeslib.as_array((ctypes.c_uint16 * u.max_numel())
                                         .from_address(u.buffer._buf)).view(np.float16).reshape(w.shape)

    def embd_of(token_ids) -> Tensor | None:
        if embd_rows is None: return None
        return Tensor(embd_rows[token_ids].astype(np.float32)).reshape(1, len(token_ids), -1)
    from tinygrad.uop.ops import UOp
    v_start = UOp.variable("start_pos", 0, max_context - 1)
    # Bind ONCE. `v_start.bind(0)` allocates a fresh UOp, and TinyJit keys capture on that UOp's
    # identity, so binding inside the trial makes every trial re-trace the graph (~2.4 s of Python
    # per prefill on top of the 3.34 s of work). A real server creates its variable once.
    pos_zero = v_start.bind(0)

    trial_index = 0

    def trial(tag: str = "") -> dict:
        nonlocal trial_index
        npu_dev = Device["ROCKCHIP"] if args.npu else None
        th_start = thermal()
        replay_start = replay_stats["exec_ms"] if replay_stats is not None else 0.0
        begin = time.perf_counter()
        s0 = npu_dev.submit_count if npu_dev else 0
        t0 = npu_dev.task_count if npu_dev else 0
        w0 = npu_dev.submit_seconds if npu_dev else 0.0
        from tinygrad.helpers import profile_marker
        profile_marker("prefill_start")
        out = model(prompt_tensor, (pos_zero,), temperature, embd=embd_of(ids)).realize()
        profile_marker("prefill_end")
        ttft_ms = (time.perf_counter() - begin) * 1000
        prefill_replay_ms = replay_stats["exec_ms"] - replay_start if replay_stats is not None else None
        first_token_id = int(out.item())
        prefill_submits = (npu_dev.submit_count - s0) if npu_dev else 0
        prefill_tasks = (npu_dev.task_count - t0) if npu_dev else 0
        prefill_npu_ms = (npu_dev.submit_seconds - w0) * 1000 if npu_dev else 0.0
        print(f"  {tag} prefill {ttft_ms/1000:.1f}s {prefill_submits} submits "
              f"{prefill_npu_ms/1000:.1f}s in npu", flush=True)
        # Machine-readable prefill boundary. `trial_phase_probe.py` splits each window into
        # main-thread CPU / total CPU / off-CPU by watching for exactly these events, so the
        # same instrument can be applied to this tree as to the reference (720/5,140/486 ms).
        print(json.dumps({"event": "first_token", "index": trial_index, "first_token_ms": ttft_ms}), flush=True)
        begin = time.perf_counter()
        s0 = npu_dev.submit_count if npu_dev else 0
        t0 = npu_dev.task_count if npu_dev else 0
        w0 = npu_dev.submit_seconds if npu_dev else 0.0
        # Markers so `tinygrad.viz.cli --interval decode_start decode_end` can isolate the decode
        # window: the whole-run aggregate is dominated by the prefill KV/mask kernels (one per layer),
        # which is why a decode timeline could not be separated from it (see plan-to-parity.md).
        from tinygrad.helpers import profile_marker
        profile_marker("decode_start")
        generated, step_ms, last = [], [], begin
        for step in range(args.gen):
            # The embedding row for the token this step runs on. `out` is the previous step's sampled
            # token, so reading it here is the same sync the loop already pays to record it.
            embd = embd_of([int(out.item())]) if embd_rows is not None else None
            out = model(out, (v_start.bind(args.prompt + step),), temperature, embd=embd).realize()
            now = time.perf_counter()
            step_ms.append(round((now - last) * 1000, 3))
            last = now
            generated.append(int(out.item()))
            if (step + 1) % 16 == 0:
                rate = (step + 1) / (time.perf_counter() - begin)
                print(f"  {tag} decode {step+1}/{args.gen} {rate:.2f} tok/s", flush=True)
        profile_marker("decode_end")
        decode_seconds = time.perf_counter() - begin
        rate = args.gen / decode_seconds
        decode_submits = (npu_dev.submit_count - s0) if npu_dev else 0
        decode_tasks = (npu_dev.task_count - t0) if npu_dev else 0
        decode_npu_ms = (npu_dev.submit_seconds - w0) * 1000 if npu_dev else 0.0
        print(f"  {tag} done decode {rate:.2f} tok/s ({decode_seconds:.1f}s) "
              f"{decode_submits/args.gen:.1f} submits/token {decode_tasks/args.gen:.1f} tasks/token "
              f"npu {decode_npu_ms/args.gen:.1f} ms/token", flush=True)
        print(json.dumps({"event": "run", "index": trial_index, "first_token_ms": ttft_ms,
                          "decode_tps": rate, "prefill_submits": prefill_submits,
                          "decode_submits": decode_submits}), flush=True)
        trial_index += 1
        th_end = thermal()
        print(f"  {tag} thermal start {th_start['temp_c']} C -> end {th_end['temp_c']} C"
              f"  npu {th_end['npu_cur_hz']} cpu6 {th_end['cpu6_cur_hz']} ddr {th_end['ddr_cur_hz']}", flush=True)
        return {"ttft_ms": ttft_ms, "decode": rate, "first_token_id": first_token_id, "generated_ids": generated, "step_ms": step_ms,
                "prefill_replay_ms": prefill_replay_ms,
                "prefill_submits": prefill_submits,
                "temp_start_c": th_start["temp_c"], "temp_end_c": th_end["temp_c"],
                "clocks_at_trial": th_end,
                "prefill_tasks": prefill_tasks, "decode_submits_per_token": decode_submits / args.gen,
                "decode_tasks_per_token": decode_tasks / args.gen,
                "decode_npu_ms_per_token": decode_npu_ms / args.gen,
                "prefill_npu_ms": prefill_npu_ms}

    print(f"loaded in {load_seconds:.1f}s, {npu_linears} linears, prompt {prompt_source}", flush=True)
    if workload:
        import thread_split
        from tinygrad.llm.kernels import replay_c as RC
        RC.REPLAY_SOURCE_OUT = None  # historical result files are not this run's scratch space
        npu_dev = Device["ROCKCHIP"]  # the runtime enforces one owner at open
        band = tuple(args.thermal_band) if args.thermal_band else None

        def counters():
            fused = npu_dev.hw.fused_stats
            return {"submits": npu_dev.submit_count, "tasks": npu_dev.task_count, "submit_ms": npu_dev.submit_seconds * 1e3,
                    "fused_submits": fused[1], "quantise_ms": fused[4] * 1e-6, "dequantise_ms": fused[6] * 1e-6,
                    "sync_ms": fused[5] * 1e-6,
                    "replay_segments": RC.stats["segs"], "replay_fallbacks": RC.stats["fell_back"],
                    "replay_py_ms": RC.stats["py_ms"], "replay_builds": RC.stats["built"],
                    "replay_exec_ms": RC.stats["exec_ms"], "replay_array_ms": RC.stats["arr_ms"], "replay_c_ms": RC.stats["c_ms"]}

        def delta(a, b): return {k: b[k] - a[k] for k in a}

        # A null arm sizes per-token noise; 64 outputs per arm would heat the board across the 75 C
        # trip and mix two CPU states. Acceptance runs always use the full 64.
        n_out = args.null_steps if args.null_rounds else dm.OUTPUT_TOKENS

        def oracle_trial(arm):
            cal_before = dm.cpu_calibration()
            with dm.SampleWindow() as samples:
                before = counters()
                begin = time.perf_counter_ns()
                out = model(prompt_tensor, (pos_zero,), temperature).realize()
                first = int(out.item())
                first_ns = time.perf_counter_ns()
                after_prefill = counters()

                def advance(token, step):
                    nonlocal out
                    embd = embd_of([token])
                    out = model(out, (v_start.bind(args.prompt + step),), temperature, embd=embd).realize()
                    return int(out.item())

                generated, elapsed = dm.greedy_window(first, first_ns, advance, workload.stop_ids, n_outputs=n_out)
                after_decode = counters()
            prefill = delta(before, after_prefill)
            decode = delta(after_prefill, after_decode)
            decode_ms = elapsed / ((n_out - 1) * 1e6) if elapsed is not None else None
            # Include the samples on each side of the first output in both bracket records.
            split = next(i for i, s in enumerate(samples) if s["ns"] >= first_ns)
            prefill_samples, decode_samples = samples[:split+1], samples[split-1:]
            problems = []
            if elapsed is None: problems.append(f"expected {n_out} non-stop outputs, got {len(generated)}")
            expected_submits = (args.expect_submits or dm.CONTROL_SUBMITS_PER_STEP) * (n_out - 1)
            if (prefill["submits"] <= 0 or decode["submits"] != expected_submits
                or decode["fused_submits"] != decode["submits"]):
                problems.append("unexpected NPU submit counts for the frozen control route")
            if not args.pilot and band:
                problems.extend(dm.window_problems(prefill_samples, band, min_samples=2))
                problems.extend(dm.window_problems(decode_samples, band))
            phases = None
            if decode_ms is not None:
                phases = dm.exclusive_wall(decode_ms, {k: decode[k] / (n_out - 1)
                                                       for k in ("submit_ms", "quantise_ms", "sync_ms", "dequantise_ms")})
                if phases["unclassified_ms"] < 0: problems.append("decode phase counters exceed their wall")
            t = {"arm": arm, "ttft_ms": (first_ns - begin) * 1e-6, "decode_ms": decode_ms, "ids": generated,
                 "cal_ms": (cal_before + dm.cpu_calibration()) / 2,
                 "prefill": prefill, "decode": decode, "prefill_samples": prefill_samples, "decode_samples": decode_samples,
                 "partial_decode_wall_per_token": phases,
                 "outside_replay_per_token_ms": (decode_ms - decode["replay_exec_ms"] / (n_out - 1)
                                                 if decode_ms is not None else None),
                 "problems": sorted(set(problems))}
            print(f"{arm}: TTFT={t['ttft_ms']:.2f} ms decode={decode_ms} ms/token problems={t['problems']}", flush=True)
            return t

        mode = "pilot" if args.pilot else "null" if args.null_rounds else "baseline"
        report = {"kind": f"qwen35-oracle-{mode}", "name": args.name, "argv": sys.argv,
                  "checkpoint": str(args.ckpt), "checkpoint_sha256": checkpoint_sha256, "initial_sample": initial,
                  "env": {k: os.environ[k] for k in ("DEV", "PARALLEL", "HALF", "REALIZE", "DEBUG", "PROFILE", "BEAM") if k in os.environ},
                  "source_before": source_before, "prompt_ids": ids, "prompt_provenance": prompt_source,
                  "prompt_fixture_sha256": sha256(args.oracle_prompt), "stop_ids": sorted(workload.stop_ids),
                  "context": args.context, "output_tokens": args.gen, "thermal_band": band, "decode_embd": args.embd,
                  # Which core class the host half ran on: A55 (0-3) costs 66 ms/token more than A76
                  # (4-7) with identical NPU work (M118), so a report without this is not comparable.
                  "affinity": sorted(os.sched_getaffinity(0)), "pin_error": dm.PIN_ERROR,
                  "warmups": [], "trials": [], "rounds": [], "complete": False, "problems": []}

        def save():
            dest = args.out / "report.json"
            pending = dest.with_suffix(".pending.json")
            pending.write_text(json.dumps(report, indent=2) + "\n")
            pending.replace(dest)

        save()
        if band:
            # Model load and the first compile warm-up heat the board past the band. Settle before
            # each measured group so every arm starts in it; record the wait, never skip the check.
            def settle(where: str) -> None:
                # Target 70 C so an arm that heats 2-3 C still ends below the 74 C hard ceiling.
                got = dm.wait_for_band(band, margin=4.0)
                report.setdefault("settles", []).append({"where": where, "sample": got})
                if got is None: report["problems"].append(f"could not enter band before {where}")
                save()
        else:
            def settle(where: str) -> None: return None

        for _ in range(args.warmups):
            report["warmups"].append(oracle_trial("warmup"))
            save()

        def check_warmed(t):
            if t["decode"]["replay_segments"] <= 0 or t["decode"]["replay_fallbacks"] or t["decode"]["replay_py_ms"] or t["decode"]["replay_builds"]:
                t["problems"].append("decode replay missing, rebuilt or fell back during measured window")
            # A null arm is shorter than the warm-up, so compare the prefix it did produce.
            if t["ids"] != report["warmups"][-1]["ids"][:len(t["ids"])]:
                t["problems"].append("production greedy output changed after warmup")
            return t

        if args.null_rounds:
            assert band is not None
            for _ in range(args.null_rounds):
                arms = []
                report["rounds"].append(arms)
                for arm in ("A", "B", "B", "A"):
                    # Each arm re-prefills, and four prefills heat more than one settle can absorb.
                    settle(f"round {len(report['rounds'])} arm {arm}")
                    arms.append(check_warmed(oracle_trial(arm)))
                    save()
            report["null"] = dm.null_report(dm.paired_trials(report["rounds"], band))
            acceptable = report["null"]["qualified"]
            if not acceptable: report["problems"].append("no NPU clock bucket has ten valid null pairs")
        else:
            for _ in range(args.runs):
                settle(f"trial {len(report['trials'])+1}")
                report["trials"].append(check_warmed(oracle_trial("trial")))
                save()
            acceptable = not any(t["problems"] for t in report["trials"])
            if not args.pilot and len({dm.npu_bucket(t["decode_samples"]) for t in report["trials"]}) != 1:
                report["problems"].append("measured trials cross NPU clock buckets")
                acceptable = False
            if all(t["decode_ms"] is not None for t in report["trials"]):
                report["median_decode_ms"] = statistics.median(t["decode_ms"] for t in report["trials"])
                report["median_ttft_ms"] = statistics.median(t["ttft_ms"] for t in report["trials"])
        report["source_after"] = source_identity()
        if report["source_before"] != report["source_after"]: report["problems"].append("source changed during benchmark")
        report["replay"] = {k: RC.stats[k] for k in ("built", "calls_c", "calls_py", "segments", "fell_back")}
        report["thread_split_hits"] = dict(thread_split.HITS)
        # At 140 tokens/context 512 none of the 128-token transform names match, so the CPU path runs
        # untransformed. That is a performance finding to report, not a broken measurement: compare
        # 512 runs only to other 512 runs (mistake.md M72 is about mixing transform states).
        report["warnings"] = [] if thread_split.HITS else ["no thread-split transforms match this workload"]
        report["complete"] = True
        report["valid"] = acceptable and not report["problems"]
        report["target_latency_met"] = (report["median_decode_ms"] <= dm.TARGET_MS
                                        if mode == "baseline" and report["valid"] else None)
        save()
        return 0 if report["valid"] else 2

    for i in range(args.warmups):
        trial(f"warmup {i+1}/{args.warmups}")
    clocks_start = clocks()

    def write_report(trials, clocks_end):
        """Rewrite after every trial: a crash must not cost the passes already run."""
        report = {
            "kind": ("npu-baseline-timing" if args.npu else "native-baseline-timing")
                    if full_protocol else "quick-check",
            "name": args.name,
            "checkpoint": str(args.ckpt),
            # Hashed once at startup: re-reading 4.4 GB per trial is what lost a
            # completed run before its report was written.
            "checkpoint_sha256": checkpoint_sha256,
            "arch": kv.get("general.architecture"),
            # The reference reports "CPU+ROCKCHIP" when parameters are on the host and
            # layers are placed on the NPU, which is exactly what --npu does. Reporting
            # bare "CPU" hides that every Linear runs on the device.
            "device": f"{Device.DEFAULT}+ROCKCHIP" if args.npu else Device.DEFAULT,
            "npu": args.npu,
            "npu_linears": npu_linears,
            "cpu_static_projections": static_projections,
            "cpu_static_row_block": static_row_block if static_projections else None,
            "npu_weight_bytes": npu_bytes,
            "npu_weight_mib": round(npu_bytes / 2**20, 1),
            "argv": sys.argv,
            "process_argv": sys.orig_argv,
            "source_before": source_before,
            "prompt_tokens": args.prompt,
            "prompt_source": prompt_source,
            "generated_tokens": args.gen,
            # The cache size decides attention cost and was unrecorded in steady-7step, so that
            # report cannot be reproduced (its 157.55 was context 152, not the reference's 512).
            "context": max_context,
            # The shipped decode path hoists the embedding lookup; without it every step runs the
            # in-graph O(vocab) mask and decode is ~250 ms/token instead of ~157.
            "decode_embd": args.embd,
            "warmups": args.warmups,
            "runs": args.runs,
            "step_ms": [t["step_ms"] for t in trials],
            "trials_completed": len(trials),
            "complete": len(trials) == args.runs,
            "load_seconds": round(load_seconds, 2),
            "ttft_ms": [round(t["ttft_ms"], 2) for t in trials],
            "prefill_replay_ms": [t["prefill_replay_ms"] for t in trials],
            "first_token_ids": [t["first_token_id"] for t in trials],
            "generated_ids": [t["generated_ids"] for t in trials],
            "decode_tokens_per_second": [round(t["decode"], 4) for t in trials],
            "trial_temperature_c": {"start": [t.get("temp_start_c") for t in trials],
                                    "end": [t.get("temp_end_c") for t in trials]},
            "trial_clock_drift_hz": {
                key: (max(v) - min(v)) if (v := [t.get("clocks_at_trial", {}).get(k) for t in trials
                                                 if t.get("clocks_at_trial", {}).get(k) is not None]) else None
                for key, k in (("npu", "npu_cur_hz"), ("ddr", "ddr_cur_hz"), ("cpu6", "cpu6_cur_hz"))},
            "trial_temperature_drift_c": (
                round(max(v) - min(v), 1) if (v := [x for t in trials
                      for x in (t.get("temp_start_c"), t.get("temp_end_c")) if x is not None]) else None),
            "median_ttft_ms": round(statistics.median(t["ttft_ms"] for t in trials), 2),
            "median_decode_tokens_per_second": round(statistics.median(t["decode"] for t in trials), 4),
            "npu_submits": [{"prefill": t["prefill_submits"], "prefill_tasks": t["prefill_tasks"],
                             "prefill_npu_ms": round(t["prefill_npu_ms"], 1),
                             "decode_per_token": round(t["decode_submits_per_token"], 2),
                             "decode_tasks_per_token": round(t["decode_tasks_per_token"], 2),
                             "decode_npu_ms_per_token": round(t["decode_npu_ms_per_token"], 1)} for t in trials],
            "cool_to_c": args.cool_to,
            "clocks_start": clocks_start,
            # Which core class the host half ran on: A55 (0-3) costs 66 ms/token more than A76
            # (4-7) with identical NPU work, so a report without this cannot be compared.
            "affinity": sorted(os.sched_getaffinity(0)),
            "pin_error": dm.PIN_ERROR,
            "expect_submits_per_step": args.expect_submits or dm.CONTROL_SUBMITS_PER_STEP,
            "clocks_end": clocks_end,
            "total_seconds": round(time.time() - started, 1),
        }
        # A trial's problems must reach the top level: the fused run reported problems=[] while every
        # trial carried a thermal trip and a submit-count mismatch. A report whose headline hides its
        # own invalidators is worse than no report (mistake.md M116/M134).
        report["problems"] = sorted({f"{t.get('arm', 'trial')}: {p}" for t in trials for p in t.get("problems", [])})
        (args.out / "report.json").write_text(json.dumps(report, indent=2) + "\n")
        return report

    def wait_cool(max_c: float) -> None:
        """Hold the measured trials in one thermal state. Passive cooling only: no load, no fan control."""
        t = float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000
        while t > max_c:
            print(f"  cooling to {max_c:.0f}C (now {t:.1f}C)", flush=True)
            time.sleep(5)
            t = float(pathlib.Path("/sys/class/thermal/thermal_zone0/temp").read_text()) / 1000

    trials: list[dict] = []
    for _ in range(args.runs):
        if args.cool_to is not None: wait_cool(args.cool_to)
        trials.append(trial(f"trial {len(trials)+1}/{args.runs}"))
        report = write_report(trials, clocks())
        print(f"  wrote report: {len(trials)}/{args.runs} trials, "
              f"median ttft {report['median_ttft_ms']:.0f} ms decode {report['median_decode_tokens_per_second']:.2f} tok/s", flush=True)
    print(json.dumps({k: report[k] for k in ("name", "median_ttft_ms", "median_decode_tokens_per_second")}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
