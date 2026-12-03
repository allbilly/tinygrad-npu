# Gemma4-E2B L16 baseline audit

**Stamp interval 16 is the first wide block, zero-based block 15.** The legacy table's row `L16` is the second wide block, zero-based block 16, and maps to stamp interval 17. For the first wide block, `abba-pack-l16` measured **15.36 → 13.53 ms** in the same process. The paired median gain was **1.92 ms**, with all three rounds faster. The candidate is still **0.54 ms** above the requested 12.99 ms and **0.55 ms** above the correctly mapped 12.978108 ms oNPU call-sum diagnostic. The latter difference mixes stamp wall time and summed instrumented calls, so it is not a like-for-like wall gap.

| Target                                    | Stamp index | Legacy row | oNPU measured call sum | Our measured call sum with narrow pack | Our measured stamp wall                              | RKLLM same interval |
| :---------------------------------------- | ----------: | :--------- | ---------------------: | -------------------------------------: | :-------------------------------------------------- | :------------------ |
| Logical L16, first wide, block 15         |          16 | L15        |           12.978108 ms |                           14.896382 ms | 15.36 → 13.53 ms, block-15-only trial                | Not found           |
| Legacy L16, second wide, block 16         |          17 | L16        |           12.988027 ms |                           15.055923 ms | 15.32 ms, narrow pack, no wide-pack trial here       | Not found           |

The call sums on our side come from `pack-classes/seq-shipped-pack.json`, one diagnostic prefill. The stamp walls are arm medians from `abba-pack-l16/report.json` and `abba-pack-all-stamps/report.json`, respectively. Do not use the single ordered trace to infer the pack's effect.

## Findings

1. **High. The table joins different blocks.** `timing-by-layer.md:20–23,49–52` and `layer-table-shipped.md:20–22` join the legacy row label `Lk` to stamp index `k`. The legacy generator, `~/.config/opencode/skills/rknpu-parity/scripts/layer_table.py:52–56,151–156`, puts everything before the *second* attention marker into `prologue`. Its row `Lk` starts at zero-based marker `k`. The stamp harness uses `[t0] + stamps + [t1]` and keeps the first attention marker, so interval `k+1` starts at zero-based marker `k`. `Gemma4Transformer._decode` visits blocks in order and publishes the zero-based `FFN_LAYER`; attention precedes the FFN in `tinygrad/llm/gemma4.py:264–275,327–338`. Interval 16 starts at block 15's attention and includes that attention, its output projection and FFN, and work up through block 16's input and QKV preparation. It excludes block 16's attention. In the ordered traces this is `[1173:1238]` on oNPU and `[515:542]` on ours. The legacy `L16` is `[1238:1303]` and `[542:569]`, respectively. `abba-block1-l2.log:30–32` confirms the width transition at block 15. In `abba-pack-all-stamps/report.json`, interval 15 saves +1.391 / +1.430 / +1.381 ms from narrowing the pack change to the first 15 blocks. The legacy table applies that gain to `L15`, which is already wide. The same shift contaminates the early L1/L2 projections and leaves stamp interval 35 out of the generated total.

2. **High. The 15.21 ms "shipped" value is derived from the wrong trace and stamp.** `timing-by-layer.md:22,43–47` and `extra/rockchip/layer_table_delta.py:22–31,47–64` attribute 15.19 ms to `pack-classes/seq-shipped.json`. That legacy interval measures 15.577155 ms in the named trace. The 15.189503 ms anchor, and the 499.93 ms total in the same table, reproduce from `ours-calls.jsonl`. `layer-table-shipped.md:21` reports 15.21 by subtracting −0.024209 ms from the rounded 15.19 ms. The −0.024209 ms value belongs to stamp interval 16, not the second wide block. It is also mixed sign across rounds, contrary to the reporting rule at `timing-by-layer.md:357–358`. The historical measured stamp interval 16 was 15.26 ms off and 15.25 ms on medians. The direct candidate-control comparison is finding 3. Neither 15.21 nor its +2.22 ms delta is a measured wall value. `layer-table-shipped.md:40` is rounded sums plus median deltas, not a wall total. The actual all-pack ABBA wall medians are 522.60 and 504.00 ms.

3. **High. Use the same-process block-15 control; do not transfer the 2.2 ms whole-prefill control spread.** `timing-by-layer.md:77–94` uses that spread to clear a local margin. `abba-control-now/report.json` shows a 2.128 ms whole-prefill off-minus-on difference in one round of identical captures and no `layer_ms`. The other `--which none` reports have no interval timings either. `abba-pack-all-stamps/report.json` gives an unaffected-interval-16 proxy, not an A/A: round deltas −0.024 / +0.147 / −0.168 ms; on-arm range 15.115–15.432 ms, span 0.317 ms. The same-source `abba-block1-l2` run also changes a different block and its interval-16 spill ranges from −6.325 to +3.715 ms; `problems: []` does not make all intervals quiet. In the actual `abba-pack-l16` run, the six controls span 15.305–15.703 ms and the six candidate trials span 13.369–13.795 ms. Interval 16 improves by +2.034 / +1.645 / +1.922 ms off minus on. Intervals 15 and 17 have mixed sign and each round moves by less than 0.27 ms in absolute value. This supports a local improvement, not parity or a same-fixture A/A noise threshold. Whole-prefill ratios are 0.9798 / 1.0686 / 0.9922, only 2/3 faster; do not extrapolate the local gain to end-to-end.

4. **Medium. Keep candidate and reference protocols separate.** Both local ABBA reports use a 128-token prefill at context 512, 64 calls per replay segment, three `off,on,on,off` rounds, and 59.153–68.384 °C trial-start temperatures. Clock snapshots agree at both ends: NPU 1 GHz, DDR 2112 MHz, CPU6 2256000 with `performance`; affinity is CPUs 4–7. Both reports have 297 submits and 1302 tasks per trial, no recorded problems, and bitwise 262144-value logits `ab0fd5e80c0b2c3c`. Only `abba-pack-l16` keeps the 30 narrow pack kernels on in both arms and adds three wide groups at K offsets 0, 4096, 8192. `abba-pack-l16/payload-gate.log` verifies zero differing scales, codes, and down outputs in each group. The old `pack4` run had 0 → 30 kernels and recorded different hashes for `npu_linear.py`, `ffn_pack_native.py`, and `ab_fused_host.py` despite the same `HEAD`. The candidate report's hashes match the inspected files. `ab_fused_host.py:99,541–545` reads a filler fixture, while the reference launcher uses `prompt128.txt`; see `extra/rockchip/ref_gemma_probe/c_dump_hook.py:83–99`. The ordered local probe builds IDs separately in `probe_prefill_sites.py:35–50`. The traces demonstrate matching geometry and marker placement, not matching token IDs.

5. **Medium. 12.99 ms is a diagnostic, not the published oNPU or RKLLM metric.** The first JSONL record of `ref-gemma4-schedule/run3/calls.jsonl` sums to 429.040040 ms across 2543 calls and 35 attention markers. Records 1, 5, and 9 have the same call count. Their corresponding first-wide sums are 12.978108 / 12.963818 / 13.062402 ms, and their second-wide sums are 12.988027 / 13.014276 / 12.958569 ms. These are repeated capture records, not three qualified request trials. `run3/report.json` is incomplete with no trials because the profile failed admission after capture. Use its first record for the historical cell, not the largest replay. `run/report.json` is the separate unprofiled local request diagnostic, 429.811 / 429.702 ms TTFT, not a layer reading. The published oNPU row is 479.08 ms TTFT and 11.37 tok/s decode at 128 input, 64 output, context 512, no board tuning and ten measured requests (`~/oNPU/benchmark.md:711–726`). The nearest RKLLM comparison found is the published RK3588 W8A8 row, 599.06 ms TTFT and 11.12 tok/s decode at 128 input, 64 output and published maximum CPU/NPU clocks (`~/rkllm/benchmark.md:3–9,29`). The 213.67 tok/s prefill proxy is derived from TTFT. Neither the vendor table nor the local Gemma4 coverage record (`~/tinygrad/docs/rockchip-rkllm-coverage.json:314–326`) has per-layer timings. Do not divide TTFT by 35 or use the RK3576 row.

6. **Medium. The class bound rules out removing only the old standalone GELU.** For the correctly mapped first wide block, the oNPU `ROCKCHIP:` call sum is 7.647683 ms and the complement in the same 12.978108 ms interval is 5.330425 ms. These are labelled call durations, not pure busy time. Our call trace's `rockchip_linear_*` entries already include host work and have no interval-level device field. Do not subtract oNPU's device time from our interval to declare an own-host measurement. In `seq-shipped-pack.json`, deleting all 1.514 ms of `E_524288_3` with everything else fixed would leave about 13.38 ms of the measured 14.896 ms call sum. That optimistic arithmetic still misses 12.99 ms. The real pack also changes surrounding work; the standalone GELU cannot be counted again as a saving on top of the wide-pack candidate. `timing-by-layer.md:158–165` calls 499.92 ms a clean counter wall, but 499.92 is the sum of rounded snapshot rows from the table generator. The matching 238.10 ms submit median in `pack-classes/off2.log` has a 507.79 ms median wall in that same receipt. Do not use the mixed 261.82 ms host number as a budget.

7. **Low. Correct timer and temperature prose.** `timing-by-layer.md:49–54` and `ab_fused_host.py:743–750` refer to two clock reads at each marker; `tinygrad/llm/kernels/replay_c.py:580–585` emits one start-time read per marker. The outer trial has its own start and end reads. Stamp intervals are positive and sum to each trial wall to floating-point precision. This checks coverage, not the join. `abba-pack-l16/run.log` prints `297.0 - 297.0 C` because `ab_fused_host.py:853–854` unpacks the submit field as temperature. The individual trials and their JSON fields contain the actual temperature. The "Next instrument" section at `timing-by-layer.md:339–356` still proposes the per-call timer for interleaved trials. The saved ABBA instead uses `SITE_STAMPS`, as shown at `ab_fused_host.py:43–49`. Keep the ordered timer for composition and the stamp timer for pairwise wall changes.

## Read-only verification

From `~/pr/tinygrad`, regenerate the old tables without writing them. The loop displays the mismatch between the file the table cites and the one that reproduces it.

```bash
d=docs/rknpu/results
for trace in ours-calls.jsonl pack-classes/seq-shipped.json pack-classes/seq-shipped-pack.json; do
	printf '%s\n' "$trace"
	.venv/bin/python ~/.config/opencode/skills/rknpu-parity/scripts/layer_table.py \
		--ref-calls "$d/ref-gemma4-schedule/run3/calls.jsonl" --ours-calls "$d/$trace" |
		grep -E 'L1[4567] |ALL'
done
.venv/bin/python extra/rockchip/layer_table_delta.py "$d/abba-pack-all-stamps" | grep -E 'L16|ALL|interval|same run'
rg -m3 'layer=(14|15|16) ' "$d/abba-block1-l2.log"
nl -ba ~/rkllm/benchmark.md | sed -n '1,9p;29p'
nl -ba ~/oNPU/benchmark.md | sed -n '711,726p'
nl -ba ~/tinygrad/docs/rockchip-rkllm-coverage.json | sed -n '314,326p'
for report in "$d"/{abba-control-now,abba-none,abba-none-cool,abba-none-shipped}/report.json; do
	jq -c '{paired_ratios,stamped_trials:([.trials[]|select(.layer_ms != null)]|length)}' "$report"
done
```

This check reads the raw traces with the correct index mapping and recomputes the trial statistics.

```bash
.venv/bin/python - <<'PY'
import hashlib, json, re, statistics as st
from pathlib import Path

d = Path("docs/rknpu/results")
for name, marker in [
    ("ref-gemma4-schedule/run3/calls.jsonl", "CPU:rockchip_cpu_attention"),
    ("ours-calls.jsonl", "rockchip_attn"),
    ("pack-classes/seq-shipped.json", "rockchip_attn"),
    ("pack-classes/seq-shipped-pack.json", "rockchip_attn"),
]:
    for row, line in enumerate((d / name).read_text().splitlines(), 1):
        calls = [(re.sub(r"\x1b\[[0-9;]*m", "", label), ns) for label, ns in json.loads(line)["calls"]]
        if row != 1 and len(calls) != 2543:
            continue
        marks = [i for i, (label, _) in enumerate(calls) if marker in label]
        assert len(marks) == 35
        print(name, "record", row, "calls", len(calls), "sum ms", sum(ns for _, ns in calls) / 1e6)
        for block in (14, 15, 16):
            lo, hi = marks[block:block + 2]
            seg = calls[lo:hi]
            ms = sum(ns for _, ns in seg) / 1e6
            assert all(ns >= 0 for _, ns in seg)
            dev = sum(ns for label, ns in seg if label.startswith("ROCKCHIP:")) / 1e6
            gelu = sum(ns for label, ns in seg if label == "E_524288_3") / 1e6
            up = sum("128_12288_1536" in label for label, _ in seg)
            print("block", block, "stamp", block + 1, "slice", (lo, hi), "up calls", up,
                  "ms", ms, "reference ROCKCHIP ms", dev if marker.startswith("CPU:") else None,
                  "standalone GELU ms", gelu or None)

for name in ("abba-pack-all-stamps", "abba-pack-l16", "abba-block0-stamps",
             "abba-block1-l2", "abba-block7-stamps", "abba-control-now"):
    r = json.loads((d / name / "report.json").read_text())
    trials = r["trials"]
    print(name, r["before"]["argv"], "whole medians", r["off_median_ms"], r["on_median_ms"],
          "ratios", r["paired_ratios"], "problems", r.get("problems"))
    if not r.get("layer_deltas"):
        assert all(t.get("layer_ms") is None for t in trials)
        print("no interval readings")
        continue
    assert all(len(t["layer_ms"]) == 36 and min(t["layer_ms"]) > 0
               and abs(sum(t["layer_ms"]) - t["ms"]) < 1e-9 for t in trials)
    print("temp range", min(t["temp_c"] for t in trials), max(t["temp_c"] for t in trials),
          "counts", {(t["submits"], t["tasks"]) for t in trials},
          "clock snapshots", {tuple(sorted(t[k].items())) for t in trials for k in ("clocks_start", "clocks_end")})
    print("logits", r["logits_gate"], "pack kernels", [a["pack_kernels"] for a in r["identities"].values()])
    for i in (1, 2, 15, 16, 17):
        pairs = []
        for round_idx in range(r["rounds"]):
            a, b, c, e = [t for t in trials if t["round"] == round_idx]
            assert [t["arm"] for t in (a, b, c, e)] == ["off", "on", "on", "off"]
            pairs.append(st.mean([a["layer_ms"][i], e["layer_ms"][i]])
                         - st.mean([b["layer_ms"][i], c["layer_ms"][i]]))
        assert pairs == [row[i] for row in r["layer_deltas"]["per_round"]]
        print("interval", i, "off - on", pairs, "paired median", st.median(pairs))
        for arm in ("off", "on"):
            xs = [t["layer_ms"][i] for t in trials if t["arm"] == arm]
            print(arm, "min/median/max", min(xs), st.median(xs), max(xs))
    if name in ("abba-pack-all-stamps", "abba-pack-l16"):
        print("pinned vs current file hashes")
        for path, saved in r["before"]["provenance"]["file_sha256_16"].items():
            print(path, saved, hashlib.sha256(Path(path).read_bytes()).hexdigest()[:16])

for name in ("run3", "run"):
    r = json.loads((d / "ref-gemma4-schedule" / name / "report.json").read_text())
    print(name, r["complete"], r["clocks_before"], r.get("error"),
          [(t["tag"], t["metrics"]["ttft_ms"], t["metrics"]["npu_submissions"]) for t in r["trials"]])
rows = json.loads((d / "pack-classes/off2.log").read_text().splitlines()[0])["trials"]
print("off2 clean wall/submit medians", *(st.median(t[k] for t in rows) for k in ("wall_ms", "submit_ms")))
PY
rg -n 'temperature range|off-arm spread|paired rounds' docs/rknpu/results/abba-pack-l16/run.log
```
