"""Workload, timing and pairing rules for the Qwen3.5-4B acceptance benchmark."""
from __future__ import annotations

import hashlib, json, math, os, pathlib, statistics, threading, time
from collections.abc import Callable
from dataclasses import dataclass

# This board is 4x A55 (cpu0-3) + 4x A76 (cpu4-7). EAS placement put the decode process on cpu0 by
# default, where the host half of every fused call runs 3.5x slower. Measured, same process, same
# work (259 submits, 729 tasks, NPU 544 us/submit in both):
#   pinned 4-7 : 167.3-167.7 ms/token
#   pinned 0-3 : 233.0-234.5 ms/token
#   scheduler's pick (cpu0): 171.3 median but 233.9 max -- i.e. a coin flip
# Every harness imports this module, so pinning here keeps a measurement from landing on the slow
# core class. 4-7 is also exactly the width the 4-way thread split needs.
BIG_CORES = (4, 5, 6, 7)

def pin_big_cores() -> str | None:
  """Pin every thread of this process to the A76 cluster. Returns None, else the reason.

  `sched_setaffinity(0, ...)` sets only the calling thread, and worker threads created earlier keep
  the mask they inherited -- the rkpool split threads exist before this module is imported in some
  entry points, so they are pinned individually through /proc/self/task.
  """
  try:
    available = os.sched_getaffinity(0)
    chosen = tuple(c for c in BIG_CORES if c in available)
    if len(chosen) < 2: return f"only {sorted(available)} available"
    os.sched_setaffinity(0, chosen)
    for task in pathlib.Path("/proc/self/task").iterdir():
      try: os.sched_setaffinity(int(task.name), chosen)
      except (OSError, ValueError): pass   # thread exited between listdir and the call
    return None
  except (AttributeError, OSError) as e:
    return str(e)

PIN_ERROR = pin_big_cores()

TARGET_MS = 153.20
CONTEXT, PROMPT_TOKENS, OUTPUT_TOKENS = 512, 140, 64
# The frozen route is now the qkv+gate fusion: 259 submits / 729 tasks per decode step, measured as
# 63 x 259 = 16317 in docs/rknpu/results/steady-bigpin/report.json. The old 283 was the pre-fusion
# route (step1b/wall-fused.log); leaving it here made every valid run report a bogus route problem.
CONTROL_SUBMITS_PER_STEP = 259
ORACLE_PROMPT_SHA256 = "2ffe1bb73638e58ea3da4c176582a1ee6e5660698a2804c016b49e373986f3e1"
ORACLE_CHECKPOINT_SHA256 = "10cc391b403021dd11c614679d2fd92f611c3681d29e29651b717316965d61e1"
COLD_START = (52.0, 55.0)
PAIR_TEMP_TOLERANCE = 1.0
# Observed spread of `cpu_calibration` in a steady state is 3.5%; the state change it must catch
# is 2.4x. 10% is three times the spread and still an order below the state change.
CAL_TOLERANCE = 0.10
# thermal_zone0 trip_point_0 on this board is 75 C, and cpufreq-cpu4/cpu6 cooling devices engage
# there. Measured cost of crossing it: the CPU classes of one decode step go 4x slower
# (decode-kernels-512 at 65.6 C vs decode-kernels-512b at 75.8 C), while the NPU submit moves 5%.
TRIP_C = 75.0
THROTTLE_MARGIN_C = 1.0
NPU, DDR = pathlib.Path("/sys/class/devfreq/fdab0000.npu"), pathlib.Path("/sys/class/devfreq/dmc")
CPU = pathlib.Path("/sys/devices/system/cpu/cpufreq")
TEMP = pathlib.Path("/sys/class/thermal/thermal_zone0/temp")
COOLING = pathlib.Path("/sys/class/thermal")


@dataclass(frozen=True)
class Workload:
    prompt_ids: tuple[int, ...]
    stop_ids: frozenset[int]
    checkpoint_sha256: str
    provenance: str

    @staticmethod
    def read(path: pathlib.Path) -> Workload:
        raw = json.loads(path.read_text())
        if not isinstance(raw, dict) or raw.get("context") != CONTEXT or raw.get("output_tokens") != OUTPUT_TOKENS:
            raise ValueError(f"expected context {CONTEXT} and {OUTPUT_TOKENS} output tokens")
        ids, stops, sha, provenance = (raw.get(k) for k in ("prompt_ids", "stop_ids", "checkpoint_sha256", "provenance"))
        def valid_ids(v): return isinstance(v, list) and all(type(i) is int and i >= 0 for i in v)
        if not valid_ids(ids) or len(ids) != PROMPT_TOKENS or not valid_ids(stops) or not stops or len(stops) != len(set(stops)):
            raise ValueError(f"expected {PROMPT_TOKENS} prompt IDs and a nonempty, distinct stop-token list")
        if hashlib.sha256(",".join(map(str, ids)).encode()).hexdigest() != ORACLE_PROMPT_SHA256 or stops != [248046]:
            raise ValueError("prompt IDs or EOS do not match the pinned reconstructed oracle workload")
        if sha != ORACLE_CHECKPOINT_SHA256:
            raise ValueError("checkpoint_sha256 does not match the pinned oracle checkpoint")
        if not isinstance(provenance, str) or not provenance.strip():
            raise ValueError("prompt fixture must declare its provenance (observed or reconstructed)")
        return Workload(tuple(ids), frozenset(stops), sha, provenance)


def greedy_window(first: int, first_ns: int, advance: Callable[[int, int], int], stop_ids: frozenset[int],
                  clock: Callable[[], int] = time.perf_counter_ns,
                  n_outputs: int = OUTPUT_TOKENS) -> tuple[list[int], int | None]:
    """Count output one in TTFT, then use the time between first and last non-stop outputs.

    `n_outputs` is 64 for the acceptance benchmark. A null arm may use fewer, because its job is
    to size per-token noise and a shorter arm keeps the whole envelope below the 75 C trip.
    """
    ids = [] if first in stop_ids else [first]
    last_ns = first_ns
    for i in range(n_outputs - 1):
        if not ids: break
        token = advance(ids[-1], i)
        stamp = clock()
        if token in stop_ids: break
        ids.append(token)
        last_ns = stamp
    return ids, last_ns - first_ns if len(ids) == n_outputs and last_ns > first_ns else None


def board_sample() -> dict:
    def read(path: pathlib.Path) -> str | None:
        try: return path.read_text().strip()
        except OSError: return None

    def num(path: pathlib.Path) -> int | None:
        val = read(path)
        return int(val) if val is not None and val.isdecimal() else None

    temp = num(TEMP)
    cooling = {}
    for dev in sorted(COOLING.glob("cooling_device*")):
        kind, state = read(dev / "type"), num(dev / "cur_state")
        if kind is not None: cooling[kind] = state
    return {
        "ns": time.perf_counter_ns(), "temp_c": temp / 1000 if temp is not None else None,
        "cpu": {f"policy{i}": {"governor": read(CPU / f"policy{i}/scaling_governor"),
                              "current": num(CPU / f"policy{i}/scaling_cur_freq"),
                              "scaling_max": num(CPU / f"policy{i}/scaling_max_freq"),
                              "max": num(CPU / f"policy{i}/cpuinfo_max_freq")} for i in (0, 4, 6)},
        "ddr": {k: num(DDR / f"{k}_freq") for k in ("min", "max", "cur")},
        "npu": {k: num(NPU / f"{k}_freq") for k in ("min", "max", "cur")},
        "cooling": cooling, "loadavg": os.getloadavg(),
    }


class SampleWindow:
    """Take sysfs samples off the token path; use the same sampler for every arm."""
    def __init__(self, sample: Callable[[], dict] = board_sample):
        self.sample, self.samples = sample, []
        self.stop = threading.Event()

    def __enter__(self) -> list[dict]:
        self.samples.append(self.sample())
        self.worker = threading.Thread(target=self._poll, daemon=True)
        self.worker.start()
        return self.samples

    def _poll(self) -> None:
        while not self.stop.wait(1.0): self.samples.append(self.sample())

    def __exit__(self, *_exc) -> None:
        self.stop.set()
        self.worker.join()
        self.samples.append(self.sample())


def clock_problems(s: dict) -> list[str]:
    problems = []
    if any(v["governor"] != "performance" or not v["max"] or v["current"] != v["max"]
           or v.get("scaling_max") != v["max"] for v in s["cpu"].values()):
        problems.append("CPU not at verified performance clock")
    if s["ddr"] != {"min": 2112000000, "max": 2112000000, "cur": 2112000000}:
        problems.append("DDR not pinned at 2112 MHz")
    npu = s["npu"]
    if npu["min"] != 1000000000 or npu["max"] != 1000000000 or npu["cur"] not in (800000000, 1000000000):
        problems.append("NPU floor/ceiling or active clock not verified")
    # A cpufreq cooling device above 0 means the cluster is thermally capped even when the policy
    # still reports its requested maximum. This is the state that read 4x slower at 75.8 C.
    if any(state for kind, state in s.get("cooling", {}).items() if kind.startswith(("cpufreq", "devfreq"))):
        problems.append("thermal cooling device is engaged")
    return problems


def window_problems(samples: list[dict], band: tuple[float, float], min_samples: int = 3) -> list[str]:
    if len(samples) < min_samples: return ["missing a required window sample"]
    problems = sorted({p for s in samples for p in clock_problems(s)})
    if any(s["temp_c"] is None or not band[0] <= s["temp_c"] <= band[1] for s in samples):
        problems.append("temperature outside declared band")
    # Hard ceiling: never accept a sample at/over the trip, whatever band was declared.
    if any(s["temp_c"] is not None and s["temp_c"] >= TRIP_C - THROTTLE_MARGIN_C for s in samples):
        problems.append(f"temperature at/over {TRIP_C:.0f} C thermal trip")
    return problems


def npu_bucket(samples: list[dict]) -> tuple[int | None, int | None, frozenset[int | None]]:
    cur = [s["npu"]["cur"] for s in samples]
    return cur[0], cur[-1], frozenset(cur)


def exclusive_wall(wall_ms: float, phases: dict[str, float]) -> dict:
    """Only disjoint elapsed brackets belong here. Caller/thread time does not."""
    if not math.isfinite(wall_ms) or wall_ms <= 0 or any(not math.isfinite(ms) or ms < 0 for ms in phases.values()):
        raise ValueError("invalid elapsed wall/phase counters")
    remaining = wall_ms - math.fsum(phases.values())
    return {"wall_ms": wall_ms, "phases_ms": phases, "unclassified_ms": remaining,
            "reconciled": 0 <= remaining <= 0.02 * wall_ms}


def wait_for_band(band: tuple[float, float], *, sample: Callable[[], dict] = board_sample,
                  timeout: float = 900.0, margin: float = 3.0,
                  sleep: Callable[[float], None] = time.sleep) -> dict | None:
    """Block until the board is inside the declared band, passively cooling.

    A model load plus the first compile warm-up heats this board past the band before any arm is
    timed, so a run that starts cold still times its early arms hot. Settling before each measured
    group makes every arm start in-band; it is recorded, bounded, and never skips the band check.
    """
    target = band[1] - margin
    begin = time.perf_counter()
    while True:
        s = sample()
        if s["temp_c"] is None: return None
        if band[0] <= s["temp_c"] <= target: return s
        if time.perf_counter() - begin > timeout: return None
        sleep(10.0)


_SPIN: list = []
def _spin():
    """Compiled dependent-FMA loop, built once. No allocation, no Python interpreter effects."""
    if not _SPIN:
        import ctypes, subprocess, tempfile
        d = pathlib.Path(tempfile.mkdtemp(prefix="cpuprobe-"))
        src = d / "spin.c"
        src.write_text("double cpu_spin(long n){double x=1.0;for(long i=0;i<n;i++)x=x*1.0000001+1e-9;return x;}\n")
        subprocess.run(["clang", "-O2", "-shared", "-fPIC", "-o", str(d / "spin.so"), str(src)], check=True)
        lib = ctypes.CDLL(str(d / "spin.so"))
        lib.cpu_spin.restype, lib.cpu_spin.argtypes = ctypes.c_double, [ctypes.c_long]
        lib.cpu_spin(1_000_000)          # fault in the code pages before any timed call
        _SPIN.append(lib.cpu_spin)
    return _SPIN[0]


def cpu_calibration(iterations: int = 3_000_000) -> float:
    """Milliseconds for a fixed scalar FMA chain: an effective CPU-speed probe.

    `scaling_cur_freq` reports the *requested* clock, and a Python-level loop is confounded by
    allocator state (it read 15.8–29.4 ms under load against 7 ms at idle). This is the kernels'
    own regime: compiled scalar dependent FMAs, no allocation, so it tracks delivered throughput.
    """
    fn = _spin()                       # build/compile happens outside the timed region
    t0 = time.perf_counter_ns()
    fn(iterations)
    return (time.perf_counter_ns() - t0) / 1e6


_MEMBUF: list = []
def mem_calibration(nbytes: int = 32 << 20, best_of: int = 3) -> float:
    """Streaming read throughput in GB/s, best of `best_of` (the state that tracks the kernels).

    The compute probe (`cpu_calibration`) moves only 1.26x when the board is slow, while wall and
    *thread CPU* both move ~3x together (`ab-cpu-null`: 176 ms/36 ms -> 248 ms/109 ms). A
    descheduled thread accrues no CPU time, so this is not preemption: the work itself executes
    slower, which for these kernels means the memory path. Throughput probes stabilise on the best
    of N because a transient stall only ever adds time.
    """
    import numpy as np
    if not _MEMBUF: _MEMBUF.append(np.ones(nbytes // 8, dtype=np.float64))
    buf = _MEMBUF[0]
    best = 0.0
    for _ in range(best_of):
        t0 = time.perf_counter_ns()
        _ = float(buf.sum())
        dt = (time.perf_counter_ns() - t0) / 1e9
        best = max(best, (buf.nbytes / 1e9) / dt)
    return best


def paired_trials(rounds: list[list[dict]], band: tuple[float, float]) -> list[dict]:
    """Pair A1/B1 and A2/B2 within each round; invalid pairs are retained with reasons."""
    pairs = []
    for r, arms in enumerate(rounds, 1):
        if [a["arm"] for a in arms] != ["A", "B", "B", "A"]: raise ValueError("expected complete ABBA round")
        for a, b in ((arms[0], arms[1]), (arms[3], arms[2])):
            problems = list(a["problems"]) + list(b["problems"])
            if a["ids"] != b["ids"]: problems.append("greedy outputs differ")
            for phase in ("prefill_samples", "decode_samples"):
                sa, sb = a[phase], b[phase]
                n = 2 if phase == "prefill_samples" else 3
                problems.extend(window_problems(sa, band, n) + window_problems(sb, band, n))
                if not sa or not sb: continue
                if any(None in (x["temp_c"], y["temp_c"]) or abs(x["temp_c"] - y["temp_c"]) > PAIR_TEMP_TOLERANCE
                       for x, y in ((sa[0], sb[0]), (sa[-1], sb[-1]))):
                    problems.append(f"{phase}: boundary temperature differs by more than {PAIR_TEMP_TOLERANCE} C")
                ta, tb = [s["temp_c"] for s in sa], [s["temp_c"] for s in sb]
                if None not in (*ta, *tb) and max(abs(min(ta) - min(tb)), abs(max(ta) - max(tb))) > PAIR_TEMP_TOLERANCE:
                    problems.append(f"{phase}: in-window temperature ranges differ by more than {PAIR_TEMP_TOLERANCE} C")
                if npu_bucket(sa) != npu_bucket(sb): problems.append(f"{phase}: NPU clock buckets differ")
            # Same CPU state, or the two arms cannot be subtracted. 5% is the spread of the probe
            # in a steady state; the observed state change was >2x.
            ca, cb = a.get("cal_ms"), b.get("cal_ms")
            if not ca or not cb or max(ca, cb) / min(ca, cb) > 1 + CAL_TOLERANCE:
                problems.append(f"CPU speed state differs (cal {ca} vs {cb} ms)")
            if any(not isinstance(x, (int, float)) or not math.isfinite(x) or x <= 0
                   for x in (a["decode_ms"], b["decode_ms"], a["ttft_ms"], b["ttft_ms"])):
                problems.append("incomplete or invalid latency")
            pairs.append({"round": r, "problems": sorted(set(problems)),
                          "npu_end_hz": None if problems else a["decode_samples"][-1]["npu"]["cur"],
                          "decode_delta_ms": None if problems else b["decode_ms"] - a["decode_ms"],
                          "decode_ratio": None if problems else b["decode_ms"] / a["decode_ms"],
                          "ttft_delta_ms": None if problems else b["ttft_ms"] - a["ttft_ms"]})
    return pairs


def null_report(pairs: list[dict]) -> dict:
    """Conservative observed null envelope, not an estimate from rejected pairs."""
    good = [p for p in pairs if not p["problems"]]
    buckets = {}
    for hz in sorted({p["npu_end_hz"] for p in good}):
        same = [p for p in good if p["npu_end_hz"] == hz]
        buckets[str(hz)] = {"valid_pairs": len(same),
                            "median_decode_ratio": statistics.median(p["decode_ratio"] for p in same),
                            "negative_decode_pairs": sum(p["decode_delta_ms"] < 0 for p in same),
                            "decode_noise_ms": max(abs(p["decode_delta_ms"]) for p in same) if len(same) >= 10 else None,
                            "ttft_noise_ms": max(abs(p["ttft_delta_ms"]) for p in same) if len(same) >= 10 else None}
    return {"pairs": pairs, "valid_pairs": len(good), "by_npu_end_hz": buckets,
            "qualified": any(b["valid_pairs"] >= 10 for b in buckets.values())}
