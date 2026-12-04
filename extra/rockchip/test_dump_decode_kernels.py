"""Host-only checks against the actual replay trace interface and compiler source join."""
import ctypes, json, pathlib, shutil, tempfile, types, unittest
from unittest.mock import patch

from dump_decode_kernels import CompilerSources, collect, text_sha, write_capture
from tinygrad.llm.kernels import replay_c as RC


class TestDumpDecode(unittest.TestCase):
  def test_transformed_c_recorded_even_on_object_cache_hit(self):
    sources = CompilerSources()
    def compiler(_self, transformed):
      self.assertEqual(transformed, "C after transform")
      return b"object"
    inner = sources.observe_actual(compiler)
    outer = sources.observe_original(lambda self, src: inner(self, src + " after transform"))
    binary = outer(None, "C")
    self.assertEqual(sources.lookup("C", binary), "C after transform")
    self.assertIsNone(sources.lookup("C", b"other object"))

  def test_different_actual_sources_for_same_identity_fail_closed(self):
    sources = CompilerSources()
    inner = sources.observe_actual(lambda _self, _src: b"identical object")
    for variant in ("a", "b"):
      outer = sources.observe_original(lambda self, src: inner(self, src + variant))
      outer(None, "shared")
    self.assertIsNone(sources.lookup("shared", b"identical object"))

  def test_profile_records_exact_per_call_submit_task_deltas(self):
    from tinygrad.uop.ops import Ops, UOp
    prg = UOp(Ops.PROGRAM, src=(UOp(Ops.SOURCE, arg="C"),))
    state = [0.0, 0, 0]
    @ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_void_p)
    def seg(_inputs, _values):
      state[1:] = [1, 3]
      return 0
    built = RC.Compiled(types.SimpleNamespace(seg0=seg), ["seg0"], [("c", "seg0")], 0, (), (),
                        call_sites={"seg0": ("same_name", prg)})
    records = []
    with patch.object(RC, "CALL_TRACE", (records, lambda: tuple(state))):
      self.assertTrue(built.run(types.SimpleNamespace(input_uops=()), None))
    self.assertIs(records[0].program, prg)
    self.assertEqual((records[0].submits, records[0].tasks), (1, 3))
    rows, files, problems, parts = collect(records, lambda _: "actual C", (0.0, 1, 3), 10.0)
    self.assertEqual((rows[0]["submits"], rows[0]["tasks"]), (1, 3))
    self.assertEqual(files[text_sha("actual C")], "actual C")
    self.assertFalse(problems)
    self.assertFalse(parts["reconciled"])

  def test_missing_sources_and_bad_totals_cannot_pass(self):
    trace = [RC.CallTiming("kernel", object(), 2.0, 1.0, 1, 2)]
    _, _, missed, _ = collect(trace, lambda _: None, (1.0, 1, 2), 2.0)
    self.assertTrue(any("no unique" in p for p in missed))
    _, _, mismatch, _ = collect(trace, lambda _: "C", (1.0, 1, 3), 2.0)
    self.assertTrue(any("counts do not match" in p for p in mismatch))

  def test_different_sources_under_same_name_have_individual_rows(self):
    trace = [RC.CallTiming("kernel", p, 0.5, 0.1, 1, n) for p, n in (("float", 3), ("half", 1))]
    rows, files, problems, _ = collect(trace, lambda p: p, (0.2, 2, 4), 1.0)
    self.assertFalse(problems)
    self.assertEqual(len(rows), 2)
    self.assertEqual(set(files.values()), {"float", "half"})

  def test_manifest_renders_the_fused_phase_split(self):
    # Slot 5 is the sync timer. Until a capture runs on hardware, prove the reporting path:
    # the manifest must print every fused phase and the residual, and capture.json must keep them.
    text = "void exact(void) { }\n"
    trace = [RC.CallTiming("kernel", object(), 5.0, 3.0, 1, 1)]
    rows, files, problems, parts = collect(trace, lambda _: text, (3.0, 1, 1), 6.0)
    phases = {"submit_ms": 3.0, "quantise_ms": 0.5, "sync_ms": 0.4, "dequantise_ms": 0.3,
              "non_submit_ms": 2.0, "kernel_cpu_ms": 0.8}
    with tempfile.TemporaryDirectory() as d:
      out = pathlib.Path(d)
      write_capture(out, rows, files, problems, parts, {"fused_phases": phases})
      manifest = (out / "MANIFEST.md").read_text()
      for label in ("submit ioctl", "quantise", "cache syncs (2 per call)", "dequantise",
                    "unaccounted in the call (ctypes/entry)", "fused non-submit total"):
        self.assertIn(label, manifest)
      capture = json.loads((out / "capture.json").read_text())
      self.assertEqual(capture["conditions"]["fused_phases"]["sync_ms"], 0.4)

  def test_manifest_links_to_verbatim_bytes_and_discloses_unknown_work(self):
    text = "void exact(void) { }\n"
    trace = [RC.CallTiming("kernel", object(), 2, 1, 1, 3), RC.CallTiming("unknown", None, 1, 0, 0, 0)]
    rows, files, problems, parts = collect(trace, lambda _: text, (1, 1, 3), 5)
    with tempfile.TemporaryDirectory() as directory:
      out = pathlib.Path(directory)
      write_capture(out, rows, files, problems, parts, {})
      capture = json.loads((out / "capture.json").read_text())
      self.assertFalse(capture["attribution_ok"])
      source = (out / capture["rows"][0]["source"]).read_bytes()
      self.assertEqual(source, text.encode())
      self.assertIn(capture["rows"][0]["source"], (out / "MANIFEST.md").read_text())
      self.assertEqual(capture["wall"]["unclassified_ms"], 3)

  @unittest.skipUnless(shutil.which("clang"), "clang required for CPU replay")
  def test_real_cpu_replay_retains_transformed_source_identity(self):
    from tinygrad import Tensor, TinyJit
    from tinygrad.engine import jit, realize
    from tinygrad.runtime.support.compiler_cpu import ClangCompiler
    from tinygrad.uop.ops import Ops

    sources = CompilerSources()
    inner = sources.observe_actual(ClangCompiler.compile_cached)
    suffix = "\n/* host trace marker */\n"
    outer = sources.observe_original(lambda compiler, src: inner(compiler, src + suffix))
    records = []
    with (patch.object(ClangCompiler, "compile_cached", outer), patch.object(RC, "MAX_CALLS_PER_SEG", 1),
          patch.object(RC, "REPLAY_SOURCE_OUT", None), patch.object(RC, "CALL_TRACE", (records, lambda: (0., 0, 0))),
          patch.object(jit, "run_linear", jit.run_linear), patch.object(realize, "run_linear", realize.run_linear)):
      RC.install()
      @TinyJit
      def step(x): return (x + 2).realize()
      x = Tensor([1., 2., 3., 4.], device="CPU:CLANG").realize()
      for _ in range(4): self.assertEqual(step(x).tolist(), [3., 4., 5., 6.])
    kernels = [r for r in records if r.program is not None]
    self.assertTrue(kernels)
    for row in kernels:
      raw = next(u.arg for u in row.program.src if u.op is Ops.SOURCE)
      obj = next(u.arg for u in row.program.src if u.op is Ops.BINARY)
      self.assertEqual(sources.lookup(raw, obj), raw + suffix)
