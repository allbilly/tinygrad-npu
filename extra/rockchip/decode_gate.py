#!/usr/bin/env python3
"""Decode logits gate: real T=1 steps from the model's own forward, and the greedy route.

Two routes are gated, because they are not the same route (plan.md, `Correctness`):

* `--route logits` - `LOGITS_OUT` on `Transformer.forward`, so the gate hashes the pre-sampling logits
  the sampler would consume. The token is then picked by NumPy argmax *in the gate*, so this route
  certifies numerics, not a replay loop or the shipped sampler.
* `--route greedy` - the production route: `model(...)` returns `argmax` (`GREEDY_SAMPLING`), the
  emitted token is fed back as the next input, and the ids themselves are compared.

The gate cannot pass without a comparison:

* `--reference DIR` (**strict**; gate on this). The reference arm is frozen once with
  `--save-reference`, as a `.npy` plus a `<arm>.json` companion that records which run produced it.
  Every strict run re-checks the reference against the companion and against this run, and fails on:
    - a **missing** companion (a bare `.npy` is never trusted: its prompt and checkpoint are unknown);
    - a **mismatched** companion: checkpoint sha256, prompt-id content and sha256, context, steps,
      route, arm, label (the exact graph configuration), or the generated token ids;
    - a **stale** array: its digest or shape is not the one the companion recorded;
    - **zeros** in the reference (the defect this gate exists to reject), non-finite values, or
      logits whose argmax contradicts the companion's recorded greedy ids;
    - a **wrong greedy result**: this run's token ids must be identical to the reference's.
  The checker is itself exercised every time: correctly hashed zeros, a stale companion and a
  wrong recorded token must all be rejected, and the known-good array accepted. If one
  gets through, the gate fails with `control` rather than certifying.
* `--dir DIR` (**stock cross-check**; what the published invocation does: run the fused arm, then the
  stock arm with the same `--dir`). Fused-vs-stock logits are not bit-equal, so this is reported as
  numeric diagnostics and can never award a strict pass. With `--greedy` its token comparison *is*
  a hard check: emitted ids must match.

  python extra/rockchip/decode_gate.py --dir docs/rknpu/results/gate --steps 3
  python extra/rockchip/decode_gate.py --stock --dir docs/rknpu/results/gate --steps 3

  # strict, fused arm against a frozen correct fused reference (16 tokens, exact prompt, context 512)
  python extra/rockchip/decode_gate.py --route greedy --steps 16 --tokens 64 --context 512 \\
      --prompt-file docs/rknpu/results/gate/reference-prompt.json \\
      --save-reference docs/rknpu/results/gate/reference
  python extra/rockchip/decode_gate.py --route greedy --steps 16 --tokens 64 --context 512 \\
      --prompt-file docs/rknpu/results/gate/reference-prompt.json \\
      --reference docs/rknpu/results/gate/reference

  # host-only check of the comparison logic itself (no model, no device)
  python extra/rockchip/decode_gate.py --self-test
"""
from __future__ import annotations

import argparse, hashlib, json, pathlib, sys, tempfile
from collections.abc import Callable
import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))

CKPT = "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf"
PROMPT = ("The history of the printing press begins with movable type in East Asia. " * 12)
CONTEXT = 512                 # the reference runs context 512 (`run_ref.py --context 512`)
OUTPUT_TOKENS = 64            # oracle outputs: one from the prefill plus 63 T=1 steps (`decode_measure`)
VOCAB = 248320                # expected logits shape is (1, VOCAB)
CONTRACT_KEYS = ("prompt_ids", "context", "stop_ids", "output_tokens", "checkpoint_sha256")
# Which run produced a frozen reference. `ident` must equal this run's; `arm` is the frozen result.
REF_IDENT = ("ckpt_sha256", "prompt_ids", "prompt_ids_sha256", "prompt_len", "context", "steps",
             "route", "npu_tokens")
REF_ARM = ("array", "arm", "label", "logits_sha256", "logits_shape", "greedy_ids")
# `tinygrad.llm.model` constants that decide the shape of the graph a run executes.
MODEL_CONSTANTS = ("LOGITS_OUT", "GREEDY_SAMPLING", "ARGMAX_KERNEL", "SKIP_ZERO_PAD_DECODE")


# ==================================================================================================
# pure logic: no model, no device, no state shared with a run. `--self-test` and the host test drive it.
# ==================================================================================================
def sha256_file(path: str | pathlib.Path) -> str:
  digest = hashlib.sha256()
  with pathlib.Path(path).open("rb") as handle:
    for block in iter(lambda: handle.read(1 << 22), b""):
      digest.update(block)
  return digest.hexdigest()


def array_sha256(a: np.ndarray) -> str:
  a = np.ascontiguousarray(a)
  return hashlib.sha256(f"{a.dtype.str}{a.shape}".encode() + a.tobytes()).hexdigest()


def prompt_sha256(ids) -> str:
  return hashlib.sha256(json.dumps([int(t) for t in ids], separators=(",", ":")).encode()).hexdigest()


def load_prompt_file(path: str | pathlib.Path) -> tuple[list[int], dict]:
  """An exact prompt fixture: a JSON object with `prompt_ids`, plus optional `context` (default 512).

  The oracle fixture (`extra/rockchip/oracle-prompt.json`, read by `decode_measure.Workload`)
  also carries `stop_ids` and `output_tokens`. They are honoured when present, because the oracle's
  64 outputs are defined by them, and ignored when absent, so a bare `{"prompt_ids": [...]}` fixture
  still works. Every other key (`provenance`, `checkpoint_sha256`, ...) is carried through as
  provenance. The two decoders disagree about where the stop token sits in the sequence; see
  `oracle_token_ids`.
  """
  raw = json.loads(pathlib.Path(path).read_text(encoding="utf-8"))
  if not isinstance(raw, dict):
    raise ValueError(f"{path}: the fixture must be a JSON object, got {type(raw).__name__}")
  if "prompt_ids" not in raw:
    raise ValueError(f"{path}: no `prompt_ids` key")
  ids = raw["prompt_ids"]
  if not isinstance(ids, list) or not ids or any(type(t) is not int or not 0 <= t < VOCAB for t in ids):
    raise ValueError(f"{path}: `prompt_ids` must be a non-empty list of ints")
  context = raw.get("context", CONTEXT)
  if isinstance(context, bool) or not isinstance(context, int) or context <= 0:
    raise ValueError(f"{path}: `context` must be a positive int, got {context!r}")
  if len(ids) > context:
    raise ValueError(f"{path}: {len(ids)} prompt ids exceed context {context}")
  stops = raw.get("stop_ids", [])
  if not isinstance(stops, list) or any(isinstance(t, bool) or not isinstance(t, int) for t in stops):
    raise ValueError(f"{path}: `stop_ids` must be a list of ints, got {stops!r}")
  outputs = raw.get("output_tokens", OUTPUT_TOKENS)
  if isinstance(outputs, bool) or not isinstance(outputs, int) or outputs < 1:
    raise ValueError(f"{path}: `output_tokens` must be a positive int, got {outputs!r}")
  return ids, {"context": context, "stop_ids": stops, "output_tokens": outputs,
               "ckpt_sha256": raw.get("checkpoint_sha256"),
               "source": {k: v for k, v in raw.items() if k not in CONTRACT_KEYS}}


def oracle_token_ids(first: int, emit: Callable[[int], int], stop_ids, n_outputs: int) -> list[int]:
  """The oracle-shaped output sequence: the remaining outputs of a `first` that counted in TTFT.

  `first` is the prefill's own argmax (`bench_llm` `oracle_trial`: `first = int(out.item())`), and
  `emit(prev)` runs one T=1 step on `prev` and returns its argmax. Total outputs can never exceed
  `n_outputs`: `first`, then one step per output. A stop id ends the sequence wherever it lands,
  and the short result is what makes `--steps`/`--stop-ok` checkable rather than assumed.
  """
  stops = frozenset(stop_ids)
  seq: list[int] = [] if first in stops else [first]
  while seq and len(seq) < n_outputs:
    token = int(emit(seq[-1]))
    if token in stops:
      break
    seq.append(token)
  return seq


def oracle_sequence_failures(got, stop_ids, n_outputs: int, *, stop_ok: bool, steps: int | None) -> list[str]:
  """Whether the emitted sequence is a well-formed oracle sequence, and long enough for the timings.

  A stop token legitimately ends the sequence wherever it lands (`decode_measure.greedy_window`
  breaks without appending it). That short result is accepted only with `stop_ok`, and is never a
  full-length parity or timing run. A stop token *inside* the sequence is always a defect.
  """
  got, stops = [int(t) for t in got], frozenset(stop_ids)
  bad = []
  if not got:
    return ["no outputs at all (the prefill token was a stop token)"]
  if len(got) > n_outputs:
    bad.append(f"{len(got)} outputs exceed the {n_outputs} the oracle counts")
  if len(got) < n_outputs and not stop_ok:
    bad.append(f"only {len(got)}/{n_outputs} outputs: the sequence stopped early (pass --stop-ok to "
               f"accept a legitimate stop id, which is still not a timing run)")
  if any(t in stops for t in got):
    bad.append(f"a stop id {sorted(t for t in got if t in stops)} is inside the sequence")
  return bad


def resolve_contract(args: argparse.Namespace) -> tuple[bool, str | None]:
  """Whether this invocation may run over a partial prompt, and why in the refusal message.

  `args.prompt_file` is an exact prompt. Otherwise `--tokens <= 64` with no fixture is the published
  queue line; it runs the first `--tokens` ids of the default text, which is *not* the oracle prompt,
  so it is allowed only with `--contract`, and only over a prompt shorter than `--context`. Every
  exact invocation (a fixture, or the 128-token default) must otherwise be strict.
  """
  if args.prompt_file is not None:
    return True, None
  if args.contract:
    return False, None
  if args.tokens <= 64:
    return False, (f"--tokens {args.tokens} runs a PARTIAL prompt (the first {args.tokens} ids of the "
                   f"default text), not an exact reference prompt, so it cannot be gated strictly. Pass "
                   f"--prompt-file <fixture> with the exact `prompt_ids`, or --contract to accept the "
                   f"partial prompt explicitly (that mode is not strict).")
  return True, None


def make_meta(*, arm: str, label: str, ckpt_sha256: str, prompt_ids, context: int, steps: int, route: str,
              npu_tokens: int, logits: np.ndarray, greedy_ids, sequence: dict | None = None,
              extra: dict | None = None) -> dict:
  """`.npy` companion. `sequence` records how `greedy_ids` were produced (legacy smoke vs oracle), so
  a reference frozen under one sequence rule can never be compared to a run using the other."""
  meta = {
    "format": 1, "arm": arm, "label": label, "ckpt_sha256": ckpt_sha256,
    "prompt_ids": [int(t) for t in prompt_ids], "prompt_ids_sha256": prompt_sha256(prompt_ids),
    "prompt_len": len(prompt_ids), "context": context, "steps": steps, "route": route,
    "npu_tokens": npu_tokens, "array": f"{arm}-decode.npy",
    "logits_sha256": array_sha256(logits), "logits_shape": list(logits.shape),
    "greedy_ids": [int(t) for t in greedy_ids],
    "sequence": dict(sequence or {"kind": "legacy",
                                  "detail": "seeded on the prompt's last id, --steps T=1 steps"}),
    "created_utc": __import__("datetime").datetime.now(__import__("datetime").timezone.utc).isoformat(),
  }
  meta.update(extra or {})
  return meta


def check_meta(mined: dict, want: dict, *, need_arm: bool = True) -> list[str]:
  """Every way a reference companion fails to describe this run, or its own array."""
  missing = [k for k in REF_IDENT if k not in mined] + ([k for k in REF_ARM if k not in mined]
                                                        if need_arm else [])
  if missing:
    return [f"reference companion is missing {missing}"]
  bad = []
  for k in ("ckpt_sha256", "prompt_ids_sha256", "prompt_len", "context", "steps", "route", "npu_tokens"):
    if mined[k] != want[k]:
      bad.append(f"reference `{k}` {mined[k]!r} != this run {want[k]!r}")
  if want.get("sequence") is not None and mined.get("sequence") not in (None, want["sequence"]):
    bad.append(f"reference sequence {mined.get('sequence')} differs from this run's "
               f"{want.get('sequence')}: the greedy ids are not the same claim")
  if [int(t) for t in mined["prompt_ids"]] != [int(t) for t in want["prompt_ids"]]:
    bad.append("reference `prompt_ids` differ from this run")
  if need_arm:
    if mined["arm"] != want["arm"]:
      bad.append(f"reference arm is {mined['arm']!r}, this run is {want['arm']!r} (use --reference-arm)")
    elif mined["label"] != want["label"]:
      bad.append("reference label differs from this run's: a differently configured graph is a "
                 "different claim, not the same reference")
  return bad


def check_array(arr: np.ndarray, mined: dict, expect: tuple | None = None) -> list[str]:
  """The array must be the one the companion recorded, and must not be degenerate."""
  bad = []
  if array_sha256(arr) != mined.get("logits_sha256"):
    bad.append("reference array does not match the digest its companion recorded (stale or edited)")
  if list(arr.shape) != list(mined.get("logits_shape") or []):
    bad.append(f"reference array shape {list(arr.shape)} != companion {mined.get('logits_shape')}")
  if expect is not None and tuple(arr.shape) != tuple(expect):
    bad.append(f"reference logits shape {tuple(arr.shape)} != expected {tuple(expect)}")
  if not np.isfinite(arr).all():
    bad.append(f"reference logits are not finite ({int((~np.isfinite(arr)).sum())})")
  if not np.any(arr != 0):
    bad.append("reference logits are ALL ZERO (the defect this gate exists to catch)")
  return bad


def token_failures(got, exp) -> list[str]:
  """Greedy parity: identical ids, same length."""
  got, exp = [int(t) for t in got], [int(t) for t in exp]
  if got == exp:
    return []
  first = next((i for i, (a, b) in enumerate(zip(got, exp)) if a != b), min(len(got), len(exp)))
  agree = sum(1 for a, b in zip(got, exp) if a == b)
  return [f"GREEDY TOKENS {agree}/{len(exp)} agree, first divergence at step {first}: reference "
          f"{exp[first] if first < len(exp) else '-'} vs this run {got[first] if first < len(got) else '-'}"]


def validate_reference(ref: np.ndarray | None, want: dict, mined: dict) -> list[str]:
  """Strict. In order: is this a reference for *this* run (provenance), is the greedy result right,
  and, on the logits route, is the array the one the companion recorded and not degenerate?"""
  bad = check_meta(mined, want)
  if bad:
    return bad
  bad = token_failures(want["greedy_ids"], mined["greedy_ids"])
  if bad:
    return bad
  if want["route"] == "logits":
    if ref is None:
      return ["no reference array"]
    expected_shape = tuple(want["candidate_shape"]) if "candidate_shape" in want else None
    bad += check_array(ref, mined, expected_shape)
  return bad


def sensitivity_failures(original, repeat, alternate) -> list[str]:
  import gate_util as G
  problems = [f"{label}: {p}" for label, row in (("prefill", original), ("repeat", repeat), ("alternate", alternate))
              for p in G.health(row, (1, VOCAB))]
  if array_sha256(original) != array_sha256(repeat): problems.append("same prompt did not reproduce its prefill logits")
  if array_sha256(original) == array_sha256(alternate): problems.append("alternate prompt replayed stale prefill logits")
  return problems


def wrong_xor(a: np.ndarray) -> np.ndarray:
  """One flipped low bit in every float: perturbed, but still nonzero and still finite."""
  out = np.array(a, order="C")
  raw = {"float16": np.uint16, "float32": np.uint32, "float64": np.uint64}[out.dtype.name]
  return (out.view(raw) ^ raw(1)).view(out.dtype).reshape(out.shape)


def force_wrong_token(a: np.ndarray) -> np.ndarray:
  """Make the last row's argmax differ, without zeroing or non-finitising anything.

  The runner-up (`loser`) is lifted above the winner instead of the winner being lowered, so a
  constant (tied) row also ends with a different maximum. With fewer than two columns there is no
  index to change, so the value itself is nudged.
  """
  out = np.array(a, copy=True)
  row = out.reshape(-1, out.shape[-1])[-1]
  if row.shape[-1] < 2:
    row[0] = np.float32(row[0]) + np.float32(1.0)
  else:
    loser, winner = np.argsort(row)[-2:]
    grant = np.float32(np.abs(row[winner]) + 1.0)   # 0 < |v|+1 <= float32 max, so this stays finite
    row[loser], row[winner] = np.float32(grant + np.float32(1.0)), -grant
  return out


def run_controls(mined: dict, want: dict, logits: np.ndarray | None) -> tuple[list[str], list[str]]:
  """Check the checker against the gate's own logits (or a synthetic array when it has none).

  Required: zeros, a perturbed array under a stale companion, and a wrong-token array are all
  rejected; the known-good array under its own companion is accepted. Returns (problems, notes).

  The array cases need a logits array. A greedy run that carries none compares ids only; its token
  control is a tampered reported id, and the array cases are reported as not decidable rather than
  quietly counted as a pass.
  """
  problems, notes = [], []
  shape = logits.shape if logits is not None else (0,)
  base = logits if logits is not None else np.empty(shape, dtype=np.float32)
  # The companion this run's own facts would produce...
  good_meta = dict(mined)
  for k in REF_IDENT:
    good_meta[k] = want[k]
  good_meta.update({"arm": want["arm"], "label": want["label"],
                    "greedy_ids": list(want.get("greedy_ids") or mined.get("greedy_ids", [])),
                    "route": want["route"], "logits_shape": list(base.shape),
                    "logits_sha256": array_sha256(base)})
  # ...and, on the logits route, the same for the array the controls feed in.
  array_meta = dict(good_meta, route="logits", logits_shape=list(base.shape), logits_sha256=array_sha256(base))

  def note(name: str, fails: list[str]) -> None:
    notes.append(f"control {name:<18} {'REJECTED' if fails else 'ACCEPTED'}"
                 f"{('  ' + fails[0]) if fails else ''}")

  if want.get("route") == "logits":
    if logits is None or not logits.size:
      return ["no logits for sensitivity controls"], notes
    array_want = dict(want, logits_shape=list(base.shape))
    zeros = np.zeros(shape, dtype=np.float32)
    wrong = list(good_meta["greedy_ids"])
    if not wrong: return ["no greedy IDs for sensitivity controls"], notes
    wrong[-1] = (int(wrong[-1]) + 1) % VOCAB
    cases = {"zeros": (zeros, dict(array_meta, logits_sha256=array_sha256(zeros))),
             "wrong_token": (base, dict(array_meta, greedy_ids=wrong)),
             "stale_companion": (base, dict(array_meta, prompt_ids_sha256="0" * 64)),
             "good": (np.array(base, np.float32), array_meta)}
    for name, (arr, meta) in cases.items():
      fails = validate_reference(arr, array_want, meta)
      note(name, fails)
      if bool(fails) != (name != "good"):
        problems.append(f"control `{name}` was {'rejected' if fails else 'accepted'}, expected "
                        f"{'ACCEPTED' if name == 'good' else 'rejected'}: {fails or 'no failure'}")
  else:
    target = list(good_meta["greedy_ids"])
    if target:
      target[-1] = (int(target[-1]) + 1) % VOCAB
      fails = validate_reference(None, want, dict(good_meta, greedy_ids=target))
      note("wrong_token", fails)
      if not fails:
        problems.append("control `wrong_token` was ACCEPTED: a tampered id passed the comparison")
    fails = validate_reference(None, want, dict(good_meta, prompt_ids_sha256="0" * 64))
    note("stale_companion", fails)
    if not fails:
      problems.append("control `stale_companion` was ACCEPTED: provenance is not being checked")
    fails = validate_reference(None, want, good_meta)
    note("good", fails)
    if fails:
      problems.append(f"control `good` was REJECTED with its own companion: {fails}")
    notes.append("control zeros              NOT DECIDABLE: ids-only run, no logits array")
  return problems, notes


# ==================================================================================================
# the run: model, probe, record, compare
# ==================================================================================================
class Probe:
  """One model instance driven over one prompt, then `steps` T=1 steps on one route.

  `prefill` resets both TinyJit caches, because `pos == 0` is the only thing that zeros the GDN
  conv/recurrent state and the KV-cache prefix: re-prefilling through a capture taken for another
  prompt keeps that prompt's state (see the `alternate prompt` case in `test_decode_gate.py`, run on
  the CPU against a two-state toy model).
  """

  def __init__(self, model, *, embd: bool = False):
    from tinygrad import Tensor
    from tinygrad.uop.ops import UOp
    self.model, self.Tensor, self.UOp = model, Tensor, UOp
    self.tp = Tensor([0.0])
    self.embd, self.rows = embd, None
    if embd: self.rows = self._embedding_rows()
    self.ids: list[int] | None = None

  def _embedding_rows(self):
    import ctypes
    w = self.model.token_embd.weight
    u = w.realize().uop
    n = u.max_numel()
    return np.ctypeslib.as_array((ctypes.c_uint16 * n).from_address(u.buffer._buf)) \
      .view(np.float16).reshape(w.shape)

  def _embd(self, token_ids: list[int]):
    if self.rows is None:
      return None
    return self.Tensor(self.rows[token_ids].astype(np.float32)).reshape(1, len(token_ids), -1)

  @property
  def _wants_logits(self) -> bool:
    import tinygrad.llm.model as M
    return M.LOGITS_OUT

  def prefill(self, ids: list[int], *, use_embd: bool = True) -> np.ndarray:
    """Prefill from position 0 and return the one item every route can read as "output one":
    the production `argmax` token on the greedy route, the pre-sampling logits on the logits route."""
    self.model.prefill_jit.reset()
    self.model.rollout_jit.reset()
    self.ids = [int(t) for t in ids]
    self.next_pos = len(self.ids)          # the first T=1 step writes here, and each step advances it
    var = self.UOp.variable("start_pos", 0, self.model.max_context - 1)
    t = self.Tensor(self.ids, dtype="int32").reshape(1, len(self.ids))
    return self.model(t, (var.bind(0),), self.tp, embd=self._embd(self.ids) if use_embd else None).realize().numpy().copy()

  def step(self, prior: int, pos: int):
    """One T=1 step on token `prior`. Returns (id, logits or None)."""
    m, var = self.model, self.UOp.variable("start_pos", 0, self.model.max_context - 1)
    t = self.Tensor([int(prior)], dtype="int32").reshape(1, 1)
    out = m(t, (var.bind(pos),), self.tp, embd=self._embd([int(prior)])).realize()
    self.next_pos = pos + 1
    if self._wants_logits:
      lg = out.numpy().astype(np.float32)
      return int(np.argmax(lg)), lg
    return int(out.item()), None
  def run(self, *, greedy: bool, steps: int, seed: int | None = None) -> tuple[np.ndarray, list[int]]:
    """`steps` T=1 steps after the prefill; returns (logits rows [logits route only], token ids).

    Legacy sequence (the published smoke): the first step runs on `ids[-1]`, the prompt's last token.
    `seed` overrides that first token only, which is how the oracle sequence starts every step from
    the sequence's own previous output instead (`oracle_token_ids`).
    """
    assert self.ids is not None, "prefill first"
    tok = int(self.ids[-1]) if seed is None else int(seed)
    rows, toks = [], []
    for _ in range(steps):
      emitted, lg = self.step(tok, self.next_pos)
      toks.append(emitted)
      if greedy: tok = emitted
      if lg is not None: rows.append(lg)
    logits = np.stack(rows) if rows else np.zeros((steps, 1), dtype=np.float32)
    return logits, toks


def build_model(*, stock: bool, context: int, embd: bool):
  import tinygrad.llm.model as M
  from tinygrad.llm.model import Transformer
  from tinygrad.llm.tokenizer import SimpleTokenizer
  from tinygrad.llm.gguf import gguf_parse
  from kernels.npu import npu_linear as NL
  kv, _ = gguf_parse(CKPT)
  model, _ = Transformer.from_gguf(CKPT, max_context=context)
  installed = 0
  if not stock:
    NL.fuse_linears(model); installed = NL.replace_linears(model); NL.prepare_linears(model)
  return model, NL, installed, SimpleTokenizer.from_gguf_kv(kv)


def arm_label(args: argparse.Namespace, mod) -> str:
  """The exact graph configuration of a run. A reference frozen under another label is not reused."""
  import tinygrad.llm.model as M
  return json.dumps({
    "arm": ("stock" if args.stock else "fused") + ("+embd" if args.embd else ""),
    "route": args.route, "embd": bool(args.embd),
    "replay": None if mod is None else {k: mod.stats.get(k) for k in ("built", "segments")},
    "model_constants": {k: getattr(M, k, None) for k in MODEL_CONSTANTS},
    "thread_split": True,
  }, sort_keys=True)


def main(argv: list[str] | None = None) -> int:
  ap = argparse.ArgumentParser()
  ap.add_argument("--stock", action="store_true", help="stock nn.Linear, no npu_linear at all")
  ap.add_argument("--embd", action="store_true", help="pass the embedding row from the caller")
  ap.add_argument("--no-replay", action="store_true")
  ap.add_argument("--tokens", type=int, help="prefill length (default: full fixture or 128)")
  ap.add_argument("--steps", type=int, help="T=1 steps after the prefill (default: full oracle or 3)")
  ap.add_argument("--context", type=int, default=None,
                  help=f"cache size; a prompt fixture's own `context` wins over this (default {CONTEXT})")
  ap.add_argument("--prompt-file", default=None,
                  help="exact prompt fixture: JSON object with `prompt_ids`, optional `context` (512), and "
                       "optionally `stop_ids`/`output_tokens` (the oracle fixture: then the oracle "
                       "sequence is used)")
  ap.add_argument("--stop-ok", action="store_true",
                  help="oracle sequence: accept a legitimate stop id ending it early. A short sequence "
                       "is still reported as a non-timing run, never as full-length parity")
  ap.add_argument("--route", choices=("logits", "greedy"), default=None,
                  help="logits = LOGITS_OUT parity (token selected in NumPy, diagnostic); "
                       "greedy = the production sampler route")
  ap.add_argument("--greedy", action="store_true",
                  help="feed the argmax back as the next token (implied by --route greedy)")
  ap.add_argument("--dir", default=None,
                  help="stock cross-check directory (the published invocation). Numeric diagnostics, "
                       "never a strict pass; token comparison over it is still hard")
  ap.add_argument("--reference", default=None,
                  help="STRICT: directory holding a frozen `--save-reference` arm, provenance-checked")
  ap.add_argument("--reference-arm", default=None,
                  help="name of the frozen arm inside --reference (default: this run's arm)")
  ap.add_argument("--save-reference", default=None,
                  help="STRICT: freeze this run as the reference for later `--reference` runs")
  ap.add_argument("--contract", action="store_true",
                  help="accept the published `--tokens 64` partial prompt. That mode is NOT strict.")
  ap.add_argument("--tol", type=float, default=0.02,
                  help="diagnostic: max|diff| as a fraction of |max| for the stock cross-check")
  ap.add_argument("--bitwise", action="store_true", help="require identical logits in a strict logits comparison")
  ap.add_argument("--self-test", action="store_true",
                  help="host-only: exercise the comparison logic on synthetic arrays and exit")
  args = ap.parse_args(argv)

  if args.self_test:
    return self_test()

  if args.reference is not None and args.save_reference is not None:
    print("GATE INVALID: --reference and --save-reference are different jobs; run them separately")
    return 2
  if args.dir is not None and (args.reference or args.save_reference):
    print("GATE INVALID: --dir is the loose stock cross-check; --reference/--save-reference are "
          "strict. Pass one of them, not both kinds.")
    return 2
  if not (args.dir or args.reference or args.save_reference):
    print("GATE INVALID: no comparison requested. Pass --dir (stock cross-check) or --reference "
          "(strict). A gate that cannot compare certifies nothing.")
    return 2
  if args.route is None:
    args.route = "logits"  # legacy --greedy fed NumPy argmax from the logits route
  greedy = args.greedy or args.route == "greedy"
  if args.bitwise and (args.route != "logits" or args.reference is None):
    ap.error("--bitwise requires --route logits with --reference")

  fixture = None
  if args.prompt_file is not None:
    try:
      ids, fixture = load_prompt_file(args.prompt_file)
    except (OSError, ValueError) as e:
      print(f"GATE INVALID: {e}")
      return 2
    if args.context is not None and args.context != fixture["context"]:
      print(f"GATE INVALID: --context {args.context} contradicts the fixture's context "
            f"{fixture['context']}; pass neither or the same value")
      return 2
    if args.tokens not in (None, len(ids)):
      print(f"GATE INVALID: an exact prompt fixture has {len(ids)} ids, not {args.tokens}")
      return 2
    args.context = fixture["context"]
  else:
    args.tokens = args.tokens if args.tokens is not None else 128
    ok, refusal = resolve_contract(args)
    if not ok and refusal and not args.dir:
      print(f"GATE INVALID: {refusal}")
      return 2
  # Oracle sequence iff the fixture carries the oracle's stop/output definition. Without it the gate
  # keeps the published smoke semantics exactly: seed on the prompt's last id, `--steps` T=1 steps.
  oracle = bool(fixture and fixture.get("stop_ids") and fixture.get("output_tokens"))
  if args.steps is None: args.steps = fixture["output_tokens"] - 1 if oracle else 3
  # The oracle fixture's own context (512) wins: the parity gate must run the same cache size as
  # the timed benchmark, not the smallest cache that happens to fit the sequence.
  if args.context is None:
    args.context = fixture["context"] if fixture else args.tokens + args.steps + 8
  if oracle and (args.reference or args.save_reference) and (args.stop_ok or args.steps != fixture["output_tokens"] - 1):
    print("GATE INVALID: a strict oracle reference requires all outputs and does not allow early stop")
    return 2
  if args.steps < 1 or args.context <= 0 or (fixture and len(ids) + args.steps > args.context):
    print("GATE INVALID: the requested steps do not fit the context")
    return 2
  ckpt_sha256 = sha256_file(CKPT)
  if oracle and fixture.get("ckpt_sha256") and fixture["ckpt_sha256"] != ckpt_sha256:
    print(f"GATE INVALID: the fixture's checkpoint_sha256 {fixture['ckpt_sha256'][:16]} is not "
          f"{CKPT}")
    return 2

  import gate_util as G
  import thread_split; thread_split.install()
  mod = None
  if not args.no_replay:
    from tinygrad.llm.kernels import replay_c as mod
    mod.REPLAY_SOURCE_OUT = None
    mod.install()

  import tinygrad.llm.model as M
  M.LOGITS_OUT = args.route == "logits"
  if args.route == "greedy" and not M.GREEDY_SAMPLING:
    print("GATE INVALID: production greedy sampler is not active")
    return 2
  model, NL, installed, tokenizer = build_model(stock=args.stock, context=args.context, embd=args.embd)
  if fixture is None:
    ids = tokenizer.encode(PROMPT)[:args.tokens]

  arm = ("stock" if args.stock else "fused") + ("+embd" if args.embd else "")
  want = {
    "ckpt_sha256": ckpt_sha256, "prompt_ids": list(ids), "prompt_ids_sha256": prompt_sha256(ids),
    "prompt_len": len(ids), "context": args.context, "steps": args.steps, "route": args.route,
    "npu_tokens": int(not args.stock), "arm": args.reference_arm or arm,
    "label": arm_label(args, mod),
  }

  probe = Probe(model, embd=args.embd)
  prefill_out = probe.prefill(ids, use_embd=not oracle)
  steps_meta = {"kind": "legacy", "tokens": args.steps, "seed": "prompt_last_id"}
  if oracle:
    # Oracle sequence (`bench_llm` `oracle_trial` + `decode_measure.greedy_window`): the prefill's own
    # argmax is output one and is emitted by the prefill call itself; each later output is a T=1 step
    # on the previous output; a stop id ends the sequence. `--steps` bounds the *steps*; the oracle
    # caps the *outputs* at `output_tokens`, so a full run stops at whichever is reached first.
    if args.route == "greedy":
      first = int(np.asarray(prefill_out).reshape(-1)[0])
    else:
      first = int(np.argmax(np.asarray(prefill_out).reshape(-1)))
    budget = max(0, min(args.steps, int(fixture["output_tokens"]) - 1))
    rows = []
    def emit(prior):
      token, row = probe.step(prior, probe.next_pos)
      if row is not None and token not in fixture["stop_ids"]: rows.append(row)
      return token
    greedy_ids = oracle_token_ids(first, emit, fixture["stop_ids"], budget + 1)
    logits = np.stack(rows) if rows else np.empty((0, 1, VOCAB), dtype=np.float32)
    steps_meta = {"kind": "oracle", "first_from": "prefill_argmax", "step_source": "previous_output",
                  "output_tokens": int(fixture["output_tokens"]), "stop_ids": list(fixture["stop_ids"]),
                  "steps_requested": args.steps, "stop_ok": bool(args.stop_ok)}
  else:
    logits, greedy_ids = probe.run(greedy=greedy, steps=args.steps)
  want["greedy_ids"] = greedy_ids
  want["sequence"] = steps_meta

  problems: list[str] = []
  if oracle:
    problems += oracle_sequence_failures(greedy_ids, fixture["stop_ids"], int(fixture["output_tokens"]),
                                         stop_ok=args.stop_ok, steps=args.steps)
  print(f"ARM {arm}  route {args.route}  prefill {len(ids)} tokens  steps {args.steps}  "
        f"context {args.context}  sequence {steps_meta['kind']}")
  print(f"   prompt ids sha256 {want['prompt_ids_sha256'][:16]}  prompt len {len(ids)}"
        f"  fixture {args.prompt_file}")
  if args.route == "logits":
    if oracle:
      # Change prompt content, not just sidecar metadata. Re-prefill from zero on both controls.
      alternate = list(ids)
      alternate[len(ids)//2] = (alternate[len(ids)//2] + 1) % VOCAB
      repeat = probe.prefill(ids, use_embd=False)
      changed = probe.prefill(alternate, use_embd=False)
      problems += sensitivity_failures(prefill_out, repeat, changed)
      want["prefill_logits_sha256"] = array_sha256(prefill_out)
    for i, row in enumerate(logits):
      print("   " + G.describe(f"step {i} (pos {len(ids) + i})", row))
      problems += [f"step {i}: {p}" for p in G.health(row, (1, VOCAB))]
    if len(logits) > 1 and G.digest(logits[0]) == G.digest(logits[1]):
      problems.append("two different positions gave the same digests: the step did not execute")
  else:
    where = "prefill token then T=1 steps from each output" if oracle else f"from pos {len(ids)}"
    print(f"   greedy tokens ({len(greedy_ids)}), {where}: {greedy_ids}")
  if not args.stock:
    print(f"   fused input dtypes: {dict(sorted(NL.FUSED_INPUT_DTYPES.items()))}  linears {installed}")
  if mod is not None:
    s = mod.stats
    print(f"   replay built={s['built']} segs={s['segments']} c_calls={s.get('calls_c',0)} "
          f"py_calls={s.get('calls_py',0)}")

  # ---- freeze a strict reference
  if args.save_reference is not None:
    if problems:
      print("GATE INVALID: " + "; ".join(problems))
      return 2
    meta = make_meta(arm=arm, label=want["label"], ckpt_sha256=want["ckpt_sha256"], prompt_ids=ids,
                     context=args.context, steps=args.steps, route=args.route,
                     npu_tokens=want["npu_tokens"], logits=logits, greedy_ids=greedy_ids,
                     sequence=steps_meta,
                     extra={"prompt_fixture": args.prompt_file,
                            "prompt_fixture_source": fixture["source"] if fixture else None,
                            "prefill_logits_sha256": want.get("prefill_logits_sha256")})
    out = pathlib.Path(args.save_reference)
    out.mkdir(parents=True, exist_ok=True)
    saved = out / f"{arm}.json"
    if saved.exists() or (out / f"{arm}-decode.npy").exists():
      print(f"GATE INVALID: won't overwrite {arm} in {out}; use a fresh reference directory")
      return 2
    if args.route == "logits":
      G.save_with_meta(out, arm, "decode", logits, meta)
    saved.write_text(json.dumps(meta, indent=1, sort_keys=True) + "\n", encoding="utf-8")
    print(f"   froze strict reference: {saved}")
    if oracle and len(greedy_ids) < int(fixture["output_tokens"]):
      print(f"   NOTE: {len(greedy_ids)}/{fixture['output_tokens']} outputs. This reference certifies "
            f"that prefix only; it is not full-length greedy parity.")
    print("GATE OK (reference frozen; `--reference` runs are what gate)")
    return 0

  # ---- strict comparison
  if args.reference is not None:
    name = want["arm"]
    meta_path = pathlib.Path(args.reference) / f"{name}.json"
    arr_path = pathlib.Path(args.reference) / f"{name}-decode.npy"
    mined: dict | None = None
    ref: np.ndarray | None = None
    if not meta_path.exists():
      problems.append(f"MISSING reference companion {meta_path} (strict mode never reads a bare .npy)")
    else:
      try:
        mined = json.loads(meta_path.read_text(encoding="utf-8"))
      except (OSError, ValueError) as e:
        problems.append(f"unreadable reference companion {meta_path}: {e}")
    if mined is not None:
      if not isinstance(mined, dict):
        print("GATE INVALID: reference metadata must be a JSON object")
        return 2
      want["candidate_shape"] = list(logits.shape)
      if args.route == "logits" and not problems:
        if logits.shape[0] == 0:
          print("   diagnostic: no step logits (the oracle sequence stopped at output one)")
        elif not arr_path.exists():
          problems.append(f"MISSING reference array {arr_path}")
        else:
          try:
            ref = np.load(arr_path).astype(np.float32)
          except (OSError, ValueError) as e:
            problems.append(f"unreadable reference array {arr_path}: {e}")
      problems += validate_reference(ref, want, mined)
      if ref is not None and ref.shape == logits.shape:
        for i, row in enumerate(ref):
          problems += [f"reference step {i}: {p}" for p in G.health(row, (1, VOCAB))]
        recorded = mined.get("greedy_ids", [])[1 if oracle else 0:]
        if [int(np.argmax(row)) for row in ref] != recorded:
          problems.append("reference logits contradict the recorded greedy IDs")
      if args.bitwise and ref is not None and array_sha256(ref) != array_sha256(logits):
        problems.append("bitwise parity failed: candidate logits differ from the frozen reference")
      if args.bitwise and oracle and want.get("prefill_logits_sha256") != mined.get("prefill_logits_sha256"):
        problems.append("bitwise prefill parity failed")
      control_fails, notes = run_controls(mined, dict(want, route=args.route),
                                          logits if args.route == "logits" else None)
      for note in notes:
        print("   " + note)
      problems += control_fails
      if not problems:
        out_n = int(fixture["output_tokens"]) if oracle else len(greedy_ids)
        full = not oracle or len(greedy_ids) >= out_n
        note = "" if full else f" over {len(greedy_ids)}/{out_n} outputs (NOT full-length parity)"
        print(f"   STRICT reference OK: {name} provenance-checked against {meta_path}; "
              f"{len(greedy_ids)} ids identical{note}")
        if ref is not None and len(ref):
          _, summary = G.compare(ref[0], logits[0], args.tol)
          print("   diagnostic (first decode step) " + summary)

  # ---- stock cross-check: loose for logits, hard for tokens
  if args.dir is not None:
    if args.route == "logits":
      saved = G.save(args.dir, arm, "decode", logits)
      other = G.load_other(args.dir, arm, "decode")
      if other is None:
        print("   no comparison yet: run the other arm with the same --dir to get one")
      elif other.shape != logits.shape:
        print(f"   diagnostic: the other arm has shape {other.shape}, this run {logits.shape}")
        if not greedy and not oracle: problems.append("stock logits shape mismatch")
      else:
        failures, summary = G.compare(other, logits, args.tol)
        print("   stock cross-check " + summary)
        if not greedy and not oracle: problems += failures
      if saved is not None:
        print(f"   saved {saved}")
    if greedy or oracle:
      toks = np.array(greedy_ids, dtype=np.int64)
      saved = G.save(args.dir, arm, "tokens", toks)
      other = G.load_other(args.dir, arm, "tokens")
      if other is None:
        print("   no token comparison yet: run the other arm with the same --dir to get one")
      else:
        fails = token_failures([int(t) for t in np.atleast_1d(other)], greedy_ids)
        if fails:
          problems += [f"STOCK CROSS-CHECK {f}" for f in fails]
        else:
          print(f"   stock cross-check: {len(greedy_ids)}/{len(greedy_ids)} greedy tokens identical")
      if saved is not None:
        print(f"   saved {saved}")

  if problems:
    print("GATE INVALID: " + "; ".join(problems))
    return 2
  print("GATE OK")
  return 0


def self_test() -> int:
  """Host-only: the comparison logic on synthetic arrays, through the same functions a gate uses."""
  rng = np.random.default_rng(0)
  shape = (4, VOCAB)
  good = (rng.standard_normal(shape) * 30).astype(np.float32)
  ids = [1, 2, 3, 4]
  want = {"ckpt_sha256": "c" * 64, "prompt_ids": ids, "prompt_ids_sha256": prompt_sha256(ids),
          "prompt_len": 4, "context": CONTEXT, "steps": 3, "route": "logits", "npu_tokens": 1,
          "arm": "fused", "label": "L", "greedy_ids": [int(np.argmax(good[-1]))]}
  meta = make_meta(arm="fused", label="L", ckpt_sha256=want["ckpt_sha256"], prompt_ids=ids,
                    context=CONTEXT, steps=3, route="logits", npu_tokens=1, logits=good,
                    greedy_ids=want["greedy_ids"])
  zeros = np.zeros(shape, np.float32)
  cases = {
    "zeros": (zeros, dict(meta, logits_sha256=array_sha256(zeros))),
    "wrong_token": (good, dict(meta, greedy_ids=[(want["greedy_ids"][0] + 1) % VOCAB])),
    "stale_array": (wrong_xor(good), meta),
    "stale_companion": (good, dict(meta, prompt_ids_sha256="0" * 64)),
    "missing_companion": (good, {k: meta[k] for k in REF_ARM}),
  }
  ok = True
  for name, (arr, m) in cases.items():
    fails = validate_reference(arr, want, m)
    print(f"   {name:<18} {'REJECTED' if fails else 'ACCEPTED'}  {fails[:1]}")
    ok &= bool(fails)
  fails = validate_reference(good, want, meta)
  print(f"   {'valid':<18} {'REJECTED' if fails else 'ACCEPTED'}  {fails[:1]}")
  ok &= not fails
  if not ok:
    print("GATE INVALID: the comparison logic accepted a case it must reject, or rejected a valid one")
    return 2
  print("GATE OK")
  return 0


if __name__ == "__main__":
  raise SystemExit(main())
