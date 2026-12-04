#!/usr/bin/env python3
"""Host-only tests for `extra/rockchip/decode_gate.py`: no GPU/NPU, no checkpoint, no worker.

Run with the project interpreter (pytest is not configured for `extra/`):

  .venv/bin/python extra/rockchip/test_decode_gate.py

The first class exercises the gate's comparison functions directly. The second drives the gate's
`main()` end to end with a CPU toy model standing in for the checkpoint, so the prompt contract, the
strict reference path and the probe's state reset are tested through the code that actually runs.
"""
from __future__ import annotations

import io
import json
import pathlib
import sys
import tempfile
import types
import unittest
from contextlib import redirect_stdout
from unittest import mock

import numpy as np

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import decode_gate as DG  # noqa: E402

VOCAB, DIM = 64, 8
LABEL = "toy"


# ==================================================================================================
# 1. the comparison logic
# ==================================================================================================
class ReferenceLogic(unittest.TestCase):
  def setUp(self) -> None:
    rng = np.random.default_rng(0)
    self.logits = (rng.standard_normal((4, VOCAB)) * 30).astype(np.float32)
    self.ids = [1, 2, 3, 4]
    self.greedy = [int(np.argmax(row)) for row in self.logits]
    self.want = {"ckpt_sha256": "c" * 64, "prompt_ids": self.ids, "prompt_ids_sha256": DG.prompt_sha256(self.ids),
                 "prompt_len": 4, "context": 512, "steps": 3, "route": "logits", "npu_tokens": 1,
                 "arm": "fused", "label": LABEL, "greedy_ids": list(self.greedy)}
    self.meta = DG.make_meta(arm="fused", label=LABEL, ckpt_sha256=self.want["ckpt_sha256"],
                             prompt_ids=self.ids, context=512, steps=3, route="logits", npu_tokens=1,
                             logits=self.logits, greedy_ids=self.greedy)

  def fails(self, arr=None, **over):
    want = dict(self.want, **{k: over.pop(k) for k in list(over) if k in self.want})
    meta = dict(self.meta, **over)
    return DG.validate_reference(self.logits if arr is None else arr, want, meta)

  def test_valid_comparator_passes(self):
    self.assertEqual(self.fails(), [])

  def test_zeros_rejected(self):
    fails = self.fails(np.zeros_like(self.logits))
    self.assertTrue(any("ALL ZERO" in f for f in fails), fails)

  def test_wrong_greedy_token_rejected(self):
    wrong = list(self.greedy)
    wrong[-1] = self.greedy[1]      # a real index from this array, so the ids are plausible but wrong
    fails = self.fails(greedy_ids=wrong)
    self.assertTrue(any("GREEDY TOKENS" in f and "step 3" in f for f in fails), fails)

  def test_stale_logits_after_alternate_prompt_rejected(self):
    # This run is on a different prompt; the reference is the old prompt's array with its own
    # companion. The logits route must also refuse an array that was regenerated without the sidecar.
    alt = [9, 8, 7, 6]
    fails = self.fails(prompt_ids=alt, prompt_ids_sha256=DG.prompt_sha256(alt))
    self.assertTrue(any("prompt_ids_sha256" in f for f in fails), fails)
    self.assertTrue(any("prompt_ids` differ" in f for f in fails), fails)
    fresh = dict(self.want, prompt_ids=alt, prompt_ids_sha256=DG.prompt_sha256(alt))
    fresh["greedy_ids"] = [int(np.argmax(self.logits[-1]))]
    fails = DG.validate_reference(self.logits, fresh, dict(self.meta, prompt_ids=alt,
                                                           prompt_ids_sha256=DG.prompt_sha256(alt),
                                                           greedy_ids=fresh["greedy_ids"]))
    self.assertEqual(fails, [])   # same array, but its companion now describes the same run: consistent
    fails = DG.validate_reference(DG.wrong_xor(self.logits), self.want, self.meta)
    self.assertTrue(any("digest" in f for f in fails), fails)

  def test_stale_array_after_alternate_prompt_rejected(self):
    # The reference array was regenerated on another prompt but its companion was not updated.
    fails = self.fails(DG.wrong_xor(self.logits))
    self.assertTrue(any("digest" in f for f in fails), fails)

  def test_prompt_content_edit_rejected(self):
    fails = self.fails(prompt_ids=[1, 2, 3, 5], prompt_ids_sha256=self.want["prompt_ids_sha256"])
    self.assertTrue(any("`prompt_ids` differ" in f for f in fails), fails)

  def test_missing_companion_rejected(self):
    fails = DG.validate_reference(self.logits, self.want, {k: self.meta[k] for k in DG.REF_ARM})
    self.assertEqual(len(fails), 1)
    self.assertIn("missing", fails[0])

  def test_context_steps_route_ckpt_arm_label_rejected(self):
    for over, needle in [(dict(context=256), "context"), (dict(steps=8), "steps"),
                         (dict(route="greedy"), "route"), (dict(ckpt_sha256="d" * 64), "ckpt_sha256"),
                         (dict(arm="stock"), "arm"), (dict(label="other"), "label"),
                         (dict(npu_tokens=0), "npu_tokens")]:
      fails = self.fails(**over)
      self.assertTrue(any(needle in f for f in fails), (over, fails))

  def test_reference_logits_must_agree_with_recorded_ids(self):
    # A companion whose recorded ids differ from the array's own argmax on a row that is NOT the last:
    # the ids are checked against the sequence, and the array against the companion, independently.
    wrong = list(self.greedy)
    wrong[1] = self.greedy[0] if self.greedy[0] != self.greedy[1] else self.greedy[2]
    want = dict(self.want, greedy_ids=wrong)
    fails = DG.validate_reference(self.logits, want, dict(self.meta, greedy_ids=wrong))
    self.assertEqual(fails, [])   # ids and array are both self-consistent, and provenance matches
    # ...but if the array is replaced by one that renders a different id sequence, the digest check fires
    other = np.full_like(self.logits, -10.0)
    for i, t in enumerate(wrong[:3]):
      other[i, t] = 10.0
    fails = DG.validate_reference(other, want, dict(self.meta, greedy_ids=wrong))
    self.assertTrue(any("digest" in f for f in fails), fails)

  def test_greedy_route_compares_ids_only(self):
    want = dict(self.want, route="greedy")
    meta = dict(self.meta, route="greedy")
    self.assertEqual(DG.validate_reference(None, want, meta), [])
    wrong = list(self.greedy)
    wrong[-1] = self.greedy[1] if self.greedy[1] != self.greedy[-1] else self.greedy[0]
    fails = DG.validate_reference(None, want, dict(meta, greedy_ids=wrong))
    self.assertTrue(any("GREEDY TOKENS" in f and "step 3" in f for f in fails), fails)


class Controls(unittest.TestCase):
  def test_controls_keep_checking_the_checker(self):
    rng = np.random.default_rng(1)
    logits = (rng.standard_normal((4, VOCAB)) * 30).astype(np.float32)
    ids = [1, 2, 3, 4]
    want = {"ckpt_sha256": "c" * 64, "prompt_ids": ids, "prompt_ids_sha256": DG.prompt_sha256(ids),
            "prompt_len": 4, "context": 512, "steps": 3, "route": "logits", "npu_tokens": 1,
            "arm": "fused", "label": LABEL, "greedy_ids": [int(np.argmax(logits[-1]))],
            "logits_shape": list(logits.shape)}
    meta = DG.make_meta(arm="fused", label=LABEL, ckpt_sha256="c" * 64, prompt_ids=ids, context=512,
                        steps=3, route="logits", npu_tokens=1, logits=logits,
                        greedy_ids=want["greedy_ids"])
    problems, notes = DG.run_controls(meta, want, logits)
    self.assertEqual(problems, [])
    self.assertEqual(len(notes), 4)
    self.assertTrue(any("good " in n and "ACCEPTED" in n for n in notes))


class PromptContract(unittest.TestCase):
  def write(self, payload) -> pathlib.Path:
    d = pathlib.Path(tempfile.mkdtemp())
    p = d / "prompt.json"
    p.write_text(payload if isinstance(payload, str) else json.dumps(payload), encoding="utf-8")
    return p

  def test_prompt_object_with_context_defaults_and_extra_keys(self):
    ids, fx = DG.load_prompt_file(self.write({"prompt_ids": [5, 6, 7], "context": 512,
                                              "note": "oracle logged", "tokens": ["a", "b"]}))
    self.assertEqual(ids, [5, 6, 7])
    self.assertEqual(fx["context"], 512)
    self.assertEqual(fx["source"]["note"], "oracle logged")

  def test_prompt_context_defaults_to_512(self):
    _, fx = DG.load_prompt_file(self.write({"prompt_ids": [1, 2]}))
    self.assertEqual(fx["context"], DG.CONTEXT)
    self.assertEqual(fx["context"], 512)

  def test_prompt_bad_fixtures(self):
    for payload in ([1, 2, 3], {"ids": [1]}, {"prompt_ids": []}, {"prompt_ids": [True]},
                    {"prompt_ids": [1], "context": "512"}, {"prompt_ids": [1], "context": 0},
                    {"prompt_ids": [1, 2, 3], "context": 2}, "not json"):
      with self.assertRaises(ValueError, msg=repr(payload)):
        DG.load_prompt_file(self.write(payload))

  def test_contract_is_required_for_partial_prompt(self):
    ns = mock.Mock(prompt_file=None, contract=False, tokens=64)
    exact, why = DG.resolve_contract(ns)
    self.assertFalse(exact)
    self.assertIn("--prompt-file", why)
    self.assertFalse(DG.resolve_contract(mock.Mock(prompt_file=None, contract=True, tokens=64))[0])
    self.assertTrue(DG.resolve_contract(mock.Mock(prompt_file="x.json", contract=False, tokens=64))[0])
    self.assertTrue(DG.resolve_contract(mock.Mock(prompt_file=None, contract=False, tokens=128))[0])

  def test_wrong_xor_and_force_wrong_token_stay_nonzero(self):
    a = np.ones((4, VOCAB), np.float32)
    self.assertTrue(np.any(DG.wrong_xor(a) != 0) and not np.array_equal(DG.wrong_xor(a), a))
    rng = np.random.default_rng(3)
    peaked = rng.standard_normal((4, VOCAB)).astype(np.float32) * 30
    self.assertNotEqual(int(np.argmax(DG.force_wrong_token(peaked)[-1])), int(np.argmax(peaked[-1])))
    # a constant row ties every index; the control must still be a wrong token, not a no-op
    self.assertNotEqual(int(np.argmax(DG.force_wrong_token(a)[-1])), int(np.argmax(a[-1])))


# ==================================================================================================
# 2. main() end to end, on a CPU toy model
# ==================================================================================================
class ToyJit:
  def __init__(self, fn, seen: dict) -> None:
    self.fn, self.seen = fn, seen

  def reset(self) -> None:
    self.seen["reset"] = self.seen.get("reset", 0) + 1

  def __call__(self, *a, **k):
    return self.fn(*a, **k)


class ToyModel:
  """Two-state stand-in for `Transformer`: a per-prompt script and a call log.

  `_prefill` writes the prompt state and emits output one from the greedy route (the model's own
  `argmax`), exactly like `Transformer.forward`; `_rollout` answers with the next scripted entry. The
  call log records every token the model was handed, so feeding back a stale id is visible, and a run
  that never prefilled has no prompt to answer from.
  """

  def __init__(self, script: dict[tuple[int, ...], list[int]]) -> None:
    self.script, self.max_context = script, 512
    self.prompt: tuple[int, ...] = ()
    self.rows, self.seen, self.calls = 0, {}, []
    self.prefill_jit = ToyJit(self._prefill, self.seen)
    self.rollout_jit = ToyJit(self._rollout, self.seen)

  def prefill(self, ids, embd=None, reset_capture: bool = True) -> np.ndarray:
    return self._prefill(ids, embd)

  def _prefill(self, ids, embd=None) -> np.ndarray:
    """Position-0 prefill: writes the per-prompt state, like the model's `initial = pos == 0`."""
    self.prompt = tuple(int(t) for t in ids)
    self.calls = []
    first = self._script_at(0)
    self.calls.append(int(self.prompt[-1]))   # the prefill consumed the prompt's last token
    # Production returns the first ID; LOGITS_OUT returns the same decision as a full logits row.
    if not M_LOGITS_OUT(): return np.array([[first]], np.int32)
    row = np.full((1, DG.VOCAB), -10.0, np.float32)
    row[0, first] = 10.0
    return row

  def _script_at(self, i: int) -> int:
    ids = self.script[self.prompt]
    return int(ids[i]) if i < len(ids) else 0

  def _rollout(self, toks, embd=None) -> np.ndarray:
    # The model consumes the token it is handed and answers from the state of the current prompt.
    # `calls` holds every token the model has consumed, starting with the prefill's last input, so a
    # T=1 step answers with the entry that follows the prompt in this prompt's script.
    prior = int(toks[0, 0])
    assert self.prompt in self.script, f"no state for prompt {self.prompt}: the prefill never ran"
    self.calls.append(prior)
    return np.array([[self._script_at(len(self.calls) - 1)]], dtype=np.int32)

  @staticmethod
  def _as_numpy(t):
    return t.numpy() if hasattr(t, "numpy") else np.asarray(t)

  def __call__(self, tokens, start_pos, temperature=None, embd=None):
    t = self._as_numpy(tokens)
    from tinygrad import Tensor
    self.rows += 1
    # A decode step in this toy is one row of ints; a prefill is a whole prompt. The prefill writes
    # the per-prompt state (`initial = pos == 0` in the model), the step reads it.
    if t.ndim == 2 and t.shape[1] == 1:
      return Tensor(self._logits(t) if M_LOGITS_OUT() else self._rollout(t, embd))
    return Tensor(self._prefill(t[0], embd))

  def _logits(self, toks) -> np.ndarray:
    """Scripted pre-sampling logits over the real vocabulary width, peaking at the next script entry."""
    row = np.full((1, DG.VOCAB), -10.0, np.float32)
    row[0, self._script_at(len(self.calls)) % DG.VOCAB] = 10.0
    self.calls.append(int(toks[0, 0]))
    return row
def M_LOGITS_OUT() -> bool:
  import tinygrad.llm.model as M
  return bool(M.LOGITS_OUT)


class GateMain(unittest.TestCase):
  """`main()` with the checkpoint, device, replay and fusion replaced; everything else is the gate."""

  def setUp(self) -> None:
    # `main` imports `tinygrad.llm.model` lazily and the fakes below replace it in `sys.modules`, so the
    # real module has to exist in `tinygrad.llm` first or the gate would read a bare namespace.
    import tinygrad.llm.model  # noqa: F401
    self.tmp = pathlib.Path(tempfile.mkdtemp())
    self.prompt = self.tmp / "prompt.json"
    self.prompt.write_text(json.dumps({"prompt_ids": [11, 12, 13, 14, 15, 16, 17, 18],
                                       "context": 512, "source": "test"}), encoding="utf-8")
    self.prompt_ids = [11, 12, 13, 14, 15, 16, 17, 18]
    self.alt_ids = [21, 22, 23, 24, 25, 26, 27, 28]
    self.script = {tuple(self.prompt_ids): [100, 101, 102, 103],
                   tuple(self.alt_ids): [200, 201, 202, 203]}
    self.make_model = lambda: ToyModel(self.script)

  def gate(self, *argv: str) -> tuple[int, str]:
    model = self.make_model()
    out = io.StringIO()
    fake_nl, fake_tok = self.fakes()
    fakes = {
      # The logits route: the toy's `__call__` would emit tokens, so it returns scripted logits here,
      # which is exactly what `LOGITS_OUT` makes the real graph do.
      "tinygrad.llm.model": types.SimpleNamespace(
          LOGITS_OUT=False, GREEDY_SAMPLING=True, ARGMAX_KERNEL=True, SKIP_ZERO_PAD_DECODE=True),
      "tinygrad.llm.gguf": types.SimpleNamespace(gguf_parse=lambda p: ({}, {})),
      "tinygrad.llm.tokenizer": types.SimpleNamespace(from_gguf_kv=lambda kv: fake_tok),
      "npu_linear": fake_nl,
      "thread_split": types.SimpleNamespace(install=lambda: None),
      "tinygrad.llm.kernels": types.SimpleNamespace(
          replay_c=types.SimpleNamespace(install=lambda: None, stats={"built": 0, "segments": 0})),
    }
    with mock.patch.dict(sys.modules, fakes), \
        mock.patch.object(sys.modules["tinygrad.llm"], "model", fakes["tinygrad.llm.model"]), \
        mock.patch.object(DG, "build_model", lambda **k: (model, fake_nl, 3, fake_tok)), \
        mock.patch.object(DG, "sha256_file", lambda p: "c" * 64), redirect_stdout(out):
      code = DG.main(list(argv))
    return code, out.getvalue()

  @staticmethod
  def fakes():
    fake_nl = types.SimpleNamespace(FUSED_INPUT_DTYPES={"linear": "float16"}, fuse_linears=lambda m: 0,
                                    replace_linears=lambda m: 3, prepare_linears=lambda m: None)
    return fake_nl, types.SimpleNamespace(encode=lambda s: [1] * 128)

  # The toy's token ids must be real vocabulary indices: the fake model module still serves the real
  # `nn.Linear` kernels, and `decode_gate` reads the logits shape as (1, 248320).
  TOK_A = [100 + i for i in range(8)]
  TOK_B = [200 + i for i in range(8)]
  OUT_A, OUT_B = [1, 2, 3, 4], [5, 6, 7, 8]
  OUT_A2 = [1, 2, 999, 4]

  def build_toy(self):
    model = self.make_model()
    fake_nl, _ = self.fakes()
    with mock.patch.object(DG, "build_model", lambda **k: (model, fake_nl, 3, None)):
      return DG.build_model(stock=False, context=512, embd=False)[0]

  def test_greedy_route_freeze_then_strict_pass(self):
    ref = self.tmp / "reference"
    base = ("--route", "greedy", "--steps", "4", "--tokens", "8", "--context", "512",
            "--prompt-file", str(self.prompt))
    code, log = self.gate(*base, "--save-reference", str(ref))
    self.assertEqual(code, 0, log)
    self.assertIn("froze strict reference", log)
    meta = json.loads((ref / "fused.json").read_text())
    self.assertEqual(meta["context"], 512)
    # legacy smoke semantics: seeded on the prompt's last id (18), `--steps` T=1 steps, no prefill token
    self.assertEqual(meta["greedy_ids"], [101, 102, 103, 0])
    self.assertEqual(meta["sequence"]["kind"], "legacy")
    code, log = self.gate(*base, "--reference", str(ref))
    self.assertEqual(code, 0, log)
    self.assertIn("STRICT reference OK", log)

  def test_greedy_route_wrong_token_fails(self):
    ref = self.tmp / "reference"
    base = ("--route", "greedy", "--steps", "4", "--tokens", "8", "--context", "512",
            "--prompt-file", str(self.prompt))
    self.assertEqual(self.gate(*base, "--save-reference", str(ref))[0], 0)
    # The model now emits a different token at step 2: the strict comparison must refuse it.
    self.script[(11, 12, 13, 14, 15, 16, 17, 18)] = [100, 101, 999, 103]
    code, log = self.gate(*base, "--reference", str(ref))
    self.assertEqual(code, 2, log)
    self.assertIn("GATE INVALID", log)
    self.assertIn("GREEDY TOKENS", log)

  def test_missing_companion_fails(self):
    ref = self.tmp / "reference"
    ref.mkdir()
    base = ("--route", "greedy", "--steps", "4", "--tokens", "8", "--context", "512",
            "--prompt-file", str(self.prompt))
    code, log = self.gate(*base, "--reference", str(ref))
    self.assertEqual(code, 2, log)
    self.assertIn("MISSING reference companion", log)

  def test_context_mismatch_fails(self):
    ref = self.tmp / "reference"
    ref.mkdir()
    ids = [11, 12, 13, 14, 15, 16, 17, 18]
    meta = DG.make_meta(arm="fused", label=LABEL, ckpt_sha256="c" * 64, prompt_ids=ids, context=256,
                        steps=4, route="greedy", npu_tokens=1, logits=np.zeros((1, 1), np.float32),
                        greedy_ids=[100, 101, 102, 103])
    (ref / "fused.json").write_text(json.dumps(meta))
    base = ("--route", "greedy", "--steps", "4", "--tokens", "8", "--context", "512",
            "--prompt-file", str(self.prompt))
    code, log = self.gate(*base, "--reference", str(ref))
    self.assertEqual(code, 2, log)
    self.assertIn("context", log)

  def test_context_contradicting_the_fixture_is_refused(self):
    base = ("--route", "greedy", "--steps", "4", "--tokens", "8",
            "--prompt-file", str(self.prompt), "--context", "256", "--dir", str(self.tmp / "d"))
    code, log = self.gate(*base)
    self.assertEqual(code, 2, log)
    self.assertIn("contradicts", log)

  def test_alternate_prompt_resets_model_state(self):
    alt = self.tmp / "alt.json"
    alt.write_text(json.dumps({"prompt_ids": self.alt_ids, "context": 512}))
    base = ("--route", "greedy", "--steps", "4", "--tokens", "8", "--context", "512")
    # Legacy smoke sequence (no oracle fixture): the first step is seeded on ids[-1], the published
    # semantics; later steps feed their output back. The prompt itself must never leak forward: the
    # second prompt answers from ITS state. 51 only ever comes from A's state and 61 only from B's.
    a_script, b_script = [53, 54, 55, 56], [63, 64, 65, 66]   # distinct ids: each belongs to one state
    self.script.update({tuple(self.prompt_ids): a_script, tuple(self.alt_ids): b_script})
    model = self.build_toy()
    probe = DG.Probe(model)
    probe.prefill(self.prompt_ids)
    _, ids_a = probe.run(greedy=True, steps=2)
    self.assertEqual(ids_a, a_script[1:3])                  # steps answer with script[1], script[2]
    self.assertEqual(model.calls, [18, 18, 54])             # prefill, ids[-1], then the last output
    probe.prefill(self.alt_ids)
    _, ids_b = probe.run(greedy=True, steps=2)
    self.assertEqual(ids_b, b_script[1:3])
    self.assertEqual(model.calls, [28, 28, 64])             # only the second prompt's prefill+outputs
    self.assertEqual(model.seen["reset"], 4)                # two captures, reset once per prefill
    self.check_tokens_belong_to_their_prompt(base)

  def check_tokens_belong_to_their_prompt(self, base) -> None:
    """The ids an invocation emits come from THIS prompt's state, never from what ran before it."""
    other = self.tmp / "other.json"
    other.write_text(json.dumps({"prompt_ids": [11, 12, 13, 14, 15, 0, 1, 2], "context": 512}))
    self.script[(11, 12, 13, 14, 15, 0, 1, 2)] = [53, 54, 55, 56]
    code, log = self.gate(*base, "--prompt-file", str(other), "--dir", str(self.tmp / "d2"))
    self.assertEqual(code, 0, log)
    self.assertIn("[54, 55, 56, 0]", log)                       # seeded on 2 -> script[1:]
    self.assertNotIn("[64, 65", log)                           # B's ids never appear for A's prompt
    code, log = self.gate(*base, "--prompt-file", str(self.tmp / "alt.json"), "--dir", str(self.tmp / "d2"))
    self.assertIn("[64, 65, 66, 0]", log)                       # and B's prompt still gets B's ids

  def test_partial_prompt_needs_contract(self):
    code, log = self.gate("--route", "greedy", "--steps", "4", "--tokens", "8", "--reference", str(self.tmp / "d"))
    self.assertEqual(code, 2, log)
    self.assertIn("--contract", log)

  def test_legacy_greedy_smoke_stays_on_the_logits_route(self):
    self.script[(1,) * 64] = [53, 54, 55, 56]
    code, log = self.gate("--greedy", "--steps", "3", "--tokens", "64", "--dir", str(self.tmp / "legacy"))
    self.assertEqual(code, 0, log)
    self.assertIn("route logits", log)
    self.assertIn("sequence legacy", log)

  # ---- the oracle sequence: a fixture that carries stop_ids/output_tokens
  ORACLE_BASE = ("--route", "greedy", "--tokens", "4", "--context", "512")

  def oracle_fixture(self, name="oracle.json", stop=(248046,)) -> pathlib.Path:
    p = self.tmp / name
    self.oracle_ids = [101, 102, 103, 104]          # a different prompt, so it needs its own script
    self.script[tuple(self.oracle_ids)] = [53, 54, 55, 56]
    p.write_text(json.dumps({"prompt_ids": self.oracle_ids, "context": 512, "stop_ids": list(stop),
                             "output_tokens": 4, "provenance": "test", "unrelated": {"a": 1}}))
    return p

  def test_oracle_sequence_starts_at_the_prefill_token(self):
    fixture = self.oracle_fixture()
    # script[0] is the prefill's own argmax and is output one; steps then feed each output back.
    self.script[tuple(self.oracle_ids)] = [53, 54, 55, 56]
    ref = self.tmp / "oracle-ref"
    code, log = self.gate(*self.ORACLE_BASE, "--steps", "3", "--prompt-file", str(fixture),
                          "--save-reference", str(ref))
    self.assertEqual(code, 0, log)
    meta = json.loads((ref / "fused.json").read_text())
    self.assertEqual(meta["greedy_ids"], [53, 54, 55, 56])      # all 4 outputs, prefill included
    self.assertEqual(meta["sequence"]["kind"], "oracle")
    self.assertEqual(meta["sequence"]["first_from"], "prefill_argmax")
    self.assertEqual(meta["sequence"]["step_source"], "previous_output")
    # a second, identical run is strict-OK; a model that changes one output is refused
    self.assertEqual(self.gate(*self.ORACLE_BASE, "--steps", "3", "--prompt-file", str(fixture),
                               "--reference", str(ref))[0], 0)
    self.script[tuple(self.oracle_ids)] = [53, 54, 99, 56]
    code, log = self.gate(*self.ORACLE_BASE, "--steps", "3", "--prompt-file", str(fixture),
                          "--reference", str(ref))
    self.assertEqual(code, 2, log)
    self.assertIn("GREEDY TOKENS", log)

  def test_oracle_preserves_full_fixture_and_refuses_stale_prefill(self):
    fixture = self.oracle_fixture()
    self.script[(101, 102, 104, 104)] = [53, 54, 55, 56]
    ref = self.tmp / "stale"
    code, log = self.gate("--route", "logits", "--prompt-file", str(fixture), "--save-reference", str(ref))
    self.assertEqual(code, 2, log)
    self.assertIn("alternate prompt replayed stale prefill logits", log)
    self.assertFalse(ref.exists())
    self.script[(101, 102, 104, 104)] = [67, 68, 69, 70]
    code, log = self.gate("--route", "logits", "--prompt-file", str(fixture), "--save-reference", str(ref))
    self.assertEqual(code, 0, log)
    self.assertEqual(json.loads((ref / "fused.json").read_text())["greedy_ids"], [53, 54, 55, 56])
    self.assertEqual(json.loads((ref / "fused.json").read_text())["context"], 512)

  def test_oracle_sequence_stop_ends_it(self):
    fixture = self.oracle_fixture(stop=(55,))
    self.script[tuple(self.oracle_ids)] = [53, 54, 55, 56]      # 55 is a stop: only 53, 54 survive
    code, log = self.gate(*self.ORACLE_BASE, "--steps", "3", "--prompt-file", str(fixture),
                          "--dir", str(self.tmp / "o"))
    self.assertEqual(code, 2, log)
    self.assertIn("stopped early", log)
    self.assertIn("[53, 54]", log)
    code, log = self.gate(*self.ORACLE_BASE, "--steps", "3", "--prompt-file", str(fixture), "--stop-ok",
                          "--dir", str(self.tmp / "o2"))
    self.assertEqual(code, 0, log)

  def test_strict_oracle_never_freezes_a_prefix(self):
    fixture = self.oracle_fixture()
    for extra in (("--steps", "2"), ("--stop-ok",)):
      code, log = self.gate(*self.ORACLE_BASE, "--prompt-file", str(fixture),
                            "--save-reference", str(self.tmp / "prefix"), *extra)
      self.assertEqual(code, 2, log)
      self.assertIn("requires all outputs", log)
    self.assertFalse((self.tmp / "prefix").exists())

  def test_bare_fixture_keeps_legacy_smoke(self):
    bare = self.tmp / "bare.json"
    bare.write_text(json.dumps({"prompt_ids": self.prompt_ids, "context": 512, "note": "no stops"}))
    self.script[tuple(self.prompt_ids)] = [51, 52, 53, 54]
    code, log = self.gate("--route", "greedy", "--steps", "3", "--tokens", "8", "--context", "512",
                          "--prompt-file", str(bare), "--dir", str(self.tmp / "b"))
    self.assertEqual(code, 0, log)
    self.assertIn("sequence legacy", log)
    self.assertIn("[52, 53, 54]", log)          # seeded on ids[-1], then each output, capped at 3

  # ---- the logits route, end to end: this is where the array checks and the controls are decidable
  LOGITS_BASE = ("--route", "logits", "--steps", "4", "--tokens", "8", "--context", "512")

  def freeze_logits(self) -> pathlib.Path:
    ref = self.tmp / "ref-logits"
    code, log = self.gate(*self.LOGITS_BASE, "--prompt-file", str(self.prompt), "--save-reference", str(ref))
    self.assertEqual(code, 0, log)
    self.assertTrue((ref / "fused-decode.npy").exists())
    self.assertTrue((ref / "fused.json").exists())
    return ref

  def test_logits_route_freeze_then_strict_pass(self):
    ref = self.freeze_logits()
    meta = json.loads((ref / "fused.json").read_text())
    self.assertEqual(meta["logits_shape"], [4, 1, DG.VOCAB])   # (steps, 1, vocab) as the model returns it
    code, log = self.gate(*self.LOGITS_BASE, "--prompt-file", str(self.prompt), "--reference", str(ref))
    self.assertEqual(code, 0, log)
    self.assertIn("STRICT reference OK", log)
    for name in ("zeros", "wrong_token", "stale_companion", "good"):
      self.assertIn(f"control {name:<18}", log)

  def test_schedule_gate_checks_bitwise_logits_even_when_tokens_match(self):
    ref = self.freeze_logits()
    arr = ref / "fused-decode.npy"
    logits = np.load(arr)
    logits[0, 0, 7] += 0.125
    meta_path = ref / "fused.json"
    meta = json.loads(meta_path.read_text())
    meta["logits_sha256"] = DG.array_sha256(logits)
    np.save(arr, logits)
    meta_path.write_text(json.dumps(meta))
    code, log = self.gate(*self.LOGITS_BASE, "--prompt-file", str(self.prompt), "--reference", str(ref), "--bitwise")
    self.assertEqual(code, 2, log)
    self.assertIn("bitwise parity failed", log)

  def test_logits_route_zeros_rejected(self):
    ref = self.freeze_logits()
    arr = ref / "fused-decode.npy"
    meta = json.loads((ref / "fused.json").read_text())
    zeros = np.zeros_like(np.load(arr))
    # A companion that HONESTLY describes the zeros: this bypasses the digest check, so only the
    # non-degeneracy rule itself can reject it -- which is the rule the gate exists for.
    meta["logits_sha256"] = DG.array_sha256(zeros)
    np.save(arr, zeros); (ref / "fused.json").write_text(json.dumps(meta))
    code, log = self.gate(*self.LOGITS_BASE, "--prompt-file", str(self.prompt), "--reference", str(ref))
    self.assertEqual(code, 2, log)
    self.assertIn("ALL ZERO", log)

  def test_logits_route_stale_logits_after_alternate_prompt(self):
    ref = self.freeze_logits()
    alt = self.tmp / "alt.json"
    alt.write_text(json.dumps({"prompt_ids": self.alt_ids, "context": 512}))
    code, log = self.gate(*self.LOGITS_BASE, "--prompt-file", str(alt), "--reference", str(ref))
    self.assertEqual(code, 2, log)
    self.assertIn("prompt_ids", log)

  def test_logits_route_wrong_token_rejected(self):
    ref = self.freeze_logits()
    self.script[tuple(self.prompt_ids)] = [100, 101, 999, 103]     # a different argmax at step 2
    code, log = self.gate(*self.LOGITS_BASE, "--prompt-file", str(self.prompt), "--reference", str(ref))
    self.assertEqual(code, 2, log)
    self.assertIn("GREEDY TOKENS", log)

  def test_logits_route_missing_array_rejected(self):
    ref = self.freeze_logits()
    (ref / "fused-decode.npy").unlink()
    code, log = self.gate(*self.LOGITS_BASE, "--prompt-file", str(self.prompt), "--reference", str(ref))
    self.assertEqual(code, 2, log)
    self.assertIn("MISSING reference array", log)


if __name__ == "__main__":
  unittest.main(verbosity=2)
