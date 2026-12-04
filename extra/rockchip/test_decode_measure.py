"""Host-only tests for the decode timing protocol; no model, NPU or sysfs writes."""
import hashlib, json, pathlib, sys, tempfile, time, types, unittest
from unittest.mock import Mock, patch

import decode_measure as dm

FIXTURE = pathlib.Path(__file__).with_name("oracle-prompt.json")


def sample(temp=61.0, npu=1000000000, ddr=2112000000, cooling=None):
    return {"temp_c": temp, "cpu": {"policy6": {"governor": "performance", "current": 2256000,
                                                "scaling_max": 2256000, "max": 2256000}},
            "ddr": {"min": 2112000000, "max": 2112000000, "cur": ddr},
            "npu": {"min": 1000000000, "max": 1000000000, "cur": npu},
            "cooling": {"cpufreq-cpu6": 0} if cooling is None else cooling}


def trial(arm, ms, temp=61.0, npu=1000000000, ids=tuple(range(64)), cal=4.0):
    return {"arm": arm, "ttft_ms": 1200, "decode_ms": ms, "ids": ids, "problems": [], "cal_ms": cal,
            "prefill_samples": [sample(temp, npu)] * 3, "decode_samples": [sample(temp, npu)] * 3}


class TestDecodeMeasure(unittest.TestCase):
    def test_fixture(self):
        workload = dm.Workload.read(FIXTURE)
        digest = hashlib.sha256(",".join(map(str, workload.prompt_ids)).encode()).hexdigest()
        self.assertEqual(digest, "2ffe1bb73638e58ea3da4c176582a1ee6e5660698a2804c016b49e373986f3e1")
        self.assertEqual(workload.stop_ids, {248046})
        raw = json.loads(FIXTURE.read_text())
        raw["prompt_ids"][0] = True
        with self.assertRaisesRegex(ValueError, "prompt IDs"):
            dm.Workload.read(Mock(read_text=Mock(return_value=json.dumps(raw))))
        raw["prompt_ids"][0] = 123
        with self.assertRaisesRegex(ValueError, "pinned reconstructed"):
            dm.Workload.read(Mock(read_text=Mock(return_value=json.dumps(raw))))

    def test_window_excludes_first_token_from_decode_count(self):
        advance = Mock(side_effect=lambda token, i: token + 1)
        tick = iter(range(1010, 1640, 10))
        ids, elapsed = dm.greedy_window(10, 1000, advance, frozenset({99}), tick.__next__)
        self.assertEqual(ids, list(range(10, 74)))
        self.assertEqual(elapsed, 630)
        self.assertEqual(advance.call_count, 63)
        self.assertEqual(advance.call_args_list[0].args, (10, 0))
        self.assertEqual(advance.call_args_list[-1].args, (72, 62))

    def test_early_stop_is_not_a_timing_result(self):
        advance = Mock(side_effect=lambda token, i: token + 1)
        for start, ids in ((10, []), (8, [8, 9])):
            tick = iter(range(1010, 1060, 10))
            self.assertEqual(dm.greedy_window(start, 1000, advance, frozenset({10}), tick.__next__), (ids, None))

    def test_wall_never_names_the_residual_as_a_phase(self):
        phases = {"submit": 140, "quantise": 2, "dequantise": 1}
        self.assertEqual(dm.exclusive_wall(175, phases)["unclassified_ms"], 32)
        self.assertFalse(dm.exclusive_wall(175, phases)["reconciled"])
        self.assertTrue(dm.exclusive_wall(144, phases)["reconciled"])
        self.assertFalse(dm.exclusive_wall(142, phases)["reconciled"])
        with self.assertRaises(ValueError): dm.exclusive_wall(175, {"submit": -1})

    def test_thermal_trip_is_a_hard_ceiling_and_cooling_state_is_visible(self):
        # 75 C trip measured on this board: above it the CPU classes of a decode step run 4x slower.
        self.assertFalse(dm.window_problems([sample(72.5)] * 3, (60, 80), 3))
        self.assertTrue(any("thermal trip" in p for p in dm.window_problems([sample(74.5)] * 3, (60, 80), 3)))
        self.assertTrue(dm.clock_problems(sample(cooling={"cpufreq-cpu6": 2})))
        self.assertFalse(dm.clock_problems(sample(cooling={"cpufreq-cpu6": 0})))
        capped = sample()
        capped["cpu"]["policy6"]["scaling_max"] = 1800000
        self.assertTrue(dm.clock_problems(capped))

    def test_short_null_arm_uses_its_own_output_count(self):
        advance = Mock(side_effect=lambda token, i: token + 1)
        tick = iter(range(1010, 1200, 10))
        ids, elapsed = dm.greedy_window(10, 1000, advance, frozenset({99}), tick.__next__, n_outputs=16)
        self.assertEqual(len(ids), 16)
        self.assertEqual(elapsed, 150)

    def test_settle_waits_for_the_band_and_is_bounded(self):
        seq = [sample(78.0), sample(74.0), sample(68.0)]
        waited = []
        got = dm.wait_for_band((62, 72), sample=lambda: seq.pop(0), sleep=waited.append)
        self.assertEqual(got["temp_c"], 68.0)
        self.assertEqual(waited, [10.0, 10.0])
        # never returns a sample above the margin, and times out rather than accepting one
        self.assertIsNone(dm.wait_for_band((62, 72), sample=lambda: sample(76.0), sleep=lambda _s: None, timeout=0.0))

    def test_cpu_calibration_is_positive_and_pairs_require_one_state(self):
        xs = [dm.cpu_calibration() for _ in range(5)]
        self.assertTrue(all(x > 0 for x in xs))
        self.assertLess(max(xs) / min(xs), 1.5, f"probe too noisy: {xs}")
        arms = [trial("A", 175, cal=4.0), trial("B", 175, cal=9.0),
                trial("B", 175, cal=9.0), trial("A", 175, cal=4.0)]
        pairs = dm.paired_trials([arms], (60, 62))
        self.assertTrue(all(any("CPU speed state" in p for p in pr["problems"]) for pr in pairs))
        self.assertTrue(all(pr["decode_delta_ms"] is None for pr in pairs))

    def test_abba_order_noise_and_signed_ratios(self):
        arms = [trial("A", 175), trial("B", 173), trial("B", 179), trial("A", 178)]
        pairs = dm.paired_trials([arms] * 5, (60, 62))
        self.assertEqual([p["decode_delta_ms"] for p in pairs[:2]], [-2, 1])
        self.assertAlmostEqual(pairs[1]["decode_ratio"], 179 / 178)
        self.assertEqual(dm.null_report(pairs)["by_npu_end_hz"]["1000000000"]["decode_noise_ms"], 2)
        self.assertFalse(dm.null_report(pairs[:-1])["qualified"])
        with self.assertRaisesRegex(ValueError, "ABBA"):
            dm.paired_trials([arms[::-1][1:]], (60, 62))

    def test_rejects_cross_bucket_cross_temperature_and_wrong_output(self):
        arms = [trial("A", 170), trial("B", 150, npu=800000000), trial("B", 150, temp=62.1, ids=(999,)), trial("A", 170)]
        pairs = dm.paired_trials([arms], (60, 63))
        self.assertTrue(any("NPU clock" in p for p in pairs[0]["problems"]))
        self.assertTrue(any("boundary temperature" in p for p in pairs[1]["problems"]))
        self.assertIn("greedy outputs differ", pairs[1]["problems"])
        self.assertTrue(all(p["decode_delta_ms"] is None for p in pairs))
        self.assertTrue(dm.clock_problems(sample(ddr=528000000)))
        self.assertFalse(dm.clock_problems(sample(npu=800000000)))

    def test_does_not_pool_clock_buckets_to_qualify_noise(self):
        order = "ABBA"
        fast = [trial(a, 175) for a in order]
        throttled = [trial(a, 175, npu=800000000) for a in order]
        report = dm.null_report(dm.paired_trials([fast] * 3 + [throttled] * 2, (60, 62)))
        self.assertEqual(report["valid_pairs"], 10)
        self.assertFalse(report["qualified"])
        self.assertTrue(dm.null_report(dm.paired_trials([throttled] * 5, (60, 62)))["qualified"])

    def test_oracle_cli_report_uses_real_sequence_boundaries(self):
        # Drive the CLI through model/board stubs; no checkpoint loading and no device opens.
        import bench_llm as B
        import tinygrad
        from tinygrad.llm import gguf, model
        from tinygrad.llm.kernels import replay_c as RC

        class FakeTensor:
            def __init__(self, value, **_): self.value = value
            def reshape(self, *_): return self
            def realize(self): return self
            def item(self): return self.value

        npu = types.SimpleNamespace(submit_count=0, task_count=0, submit_seconds=0.0,
                                    hw=types.SimpleNamespace(fused_stats=[0] * 7))
        class FakeDevice(dict): DEFAULT = "CPU"
        class FakeWindow:
            def __enter__(self):
                self.samples = [dict(sample(54.0), ns=time.perf_counter_ns())]
                return self.samples
            def __exit__(self, *_):
                self.samples.append(dict(sample(54.0), ns=time.perf_counter_ns()))

        prefills = []
        def forward(tokens, _pos, _temp, **_):
            if isinstance(tokens.value, list):
                prefills.append(tokens.value)
                npu.submit_count += 1
                return FakeTensor(100)
            npu.submit_count += dm.CONTROL_SUBMITS_PER_STEP
            npu.hw.fused_stats[1] += dm.CONTROL_SUBMITS_PER_STEP
            RC.stats["segs"] += 1
            return FakeTensor(tokens.value + 1)

        nl = types.SimpleNamespace(fuse_linears=lambda _: 1, replace_linears=lambda _: 1,
                                   prepare_linears=lambda _: 1, packed_weight_bytes=lambda _: 1)
        stubs = {"npu_linear": nl, "thread_split": types.SimpleNamespace(HITS={"fake": 1})}
        with tempfile.TemporaryDirectory() as directory:
            argv = ["bench", "--out", directory, "--name", "fake", "--ckpt", "fake", "--npu",
                    "--oracle-prompt", str(FIXTURE), "--pilot", "--warmups", "3", "--runs", "3"]
            with (patch.object(sys, "argv", argv), patch.dict(sys.modules, stubs),
                  patch.object(B, "sha256", return_value=dm.ORACLE_CHECKPOINT_SHA256),
                  patch.object(B, "source_identity", return_value={"head": "fake"}),
                  patch.object(B, "PROCESS_START_TEMP_C", 54.0),
                  patch.object(dm, "board_sample", return_value=sample(54.0)), patch.object(dm, "SampleWindow", FakeWindow),
                  patch.object(tinygrad, "Device", FakeDevice(ROCKCHIP=npu)), patch.object(tinygrad, "Tensor", FakeTensor),
                  patch.object(model.Transformer, "from_gguf", return_value=(forward, {})),
                  patch.object(model, "LOGITS_OUT", False), patch.object(model, "GREEDY_SAMPLING", True),
                  patch.object(gguf, "gguf_parse", return_value=({"general.architecture": "qwen35",
                                                                "tokenizer.ggml.tokens": range(248320)}, {})),
                  patch.object(RC, "stats", dict(RC.stats)), patch.object(RC, "REPLAY_SOURCE_OUT", None),
                  patch("builtins.print")):
                self.assertEqual(B.main(replay_installed=True), 0)
            report = json.loads((pathlib.Path(directory) / "report.json").read_text())
        self.assertEqual(len(prefills), 6)
        self.assertTrue(all(p == report["prompt_ids"] for p in prefills))
        self.assertEqual(report["trials"][0]["ids"], list(range(100, 164)))
        self.assertEqual(report["trials"][0]["decode"]["submits"], 63 * dm.CONTROL_SUBMITS_PER_STEP)
        self.assertIsNone(report["target_latency_met"])


if __name__ == "__main__": unittest.main()
