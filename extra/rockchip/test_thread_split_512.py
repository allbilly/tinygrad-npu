"""The 140-token / context-512 split candidates, kept as a REJECTED record.

The split is exact (bitwise logits equal) but **slower**: in `docs/rknpu/results/ab-thread-split-3.log`
the split arms lost 7 of 8 pairs against an untransformed control, median base/split ratio ~0.85.
These kernels are 60–258 µs and run 24× per token; four-way handoff through `rkpool` costs more
than the parallelism recovers. The entries were removed from `THREAD_SPLIT`.

This test keeps the transform/compile evidence so the rejection is reproducible, and asserts the
shipped table does not contain them again.
"""
import json, pathlib, subprocess, tempfile, unittest

import thread_split as TS

CAPTURE = pathlib.Path(__file__).resolve().parents[2] / "docs/rknpu/results/decode-kernels-512"
CANDIDATE = {"E_1024_4": 0, "E_262144_4": 0, "E_2_16_32_4": 1, "E_8_32_4_4": 0,
             "E_3072_3": 0, "r_16_32_4": 0, "E_8192_4": 0}


def captured_sources() -> dict[str, set[str]]:
  cap = json.loads((CAPTURE / "capture.json").read_text())
  out: dict[str, set[str]] = {}
  for row in cap["rows"]:
    if row["kernel"] in CANDIDATE and row.get("source"):
      out.setdefault(row["kernel"], set()).add((CAPTURE / row["source"]).read_text())
  return out


class TestThreadSplit512(unittest.TestCase):
  def test_rejected_entries_are_not_in_the_shipped_table(self):
    for name in CANDIDATE:
      self.assertNotIn(name, TS.THREAD_SPLIT, f"{name} was measured slower and must stay out")

  def test_every_candidate_has_captured_sources(self):
    src = captured_sources()
    for name in CANDIDATE:
      self.assertTrue(src.get(name), f"{name} has no captured source")

  def test_candidates_still_transform_and_compile(self):
    src = captured_sources()
    for name, occ in CANDIDATE.items():
      for i, text in enumerate(sorted(src[name])):
        out = TS.split_source(text, name, occ, 4)
        self.assertIsNotNone(out, f"{name} variant {i}: split_source refused")
        self.assertIn(f"{name}_part", out)
        self.assertIn("* group / 4", out)
        self.assertIn("* (group + 1) / 4", out)
        d = pathlib.Path(tempfile.mkdtemp(prefix="split-src-"))
        f = d / "k.c"; f.write_text(out)
        r = subprocess.run(["clang", "-c", "-O2", "-nostdlib", "-fPIC", "-o", str(d / "k.o"), str(f)],
                           capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, f"{name} variant {i} does not compile:\n{r.stderr[:800]}")

  def test_prefill_entries_keep_their_occurrence(self):
    for name, occ in (("E_2_16_32_32_4_4", 2), ("E_1024_32_4_4", 0), ("E_32_32_128_4", 0),
                      ("r_32_16_4_32_4", 0), ("E_393216_3", 0)):
      self.assertEqual(TS.THREAD_SPLIT[name], occ)


if __name__ == "__main__": unittest.main()

