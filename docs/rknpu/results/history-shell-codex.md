# Shell and codex/opencode history search — Qwen3.5 4B reference runs

Read-only search performed 2026-11-18. Every search below is shown with the
command that produced it. A search with no hits is stated as such; absence is
claimed only for the paths and patterns actually searched.

**Headline: no command line that ran the reference on Qwen3.5 4B was found in
shell history, in `~/.config/codex/`, or in the opencode logs.** The 4B
identifiers that do appear in `~/.codex/sessions/` are *paths inside
`~/vlm-bench/` and `~/oNPU/docs/`* (staged cohort directories, report filenames,
checkpoint hashes), not invocations.

---

## 1. `/home/orangepi/.bash_history`

File is 2000 lines, 36 KB, last written 2026-11-18 01:48.

```
cd /home/orangepi && for t in run_candidate_warmed_retime qwen35-4b benchmark_inference \
  onpu.worker retime_with_profile probe.py tg-decode-all "rm -rf .git" 6.3555 9335; do \
  printf '%s : ' "$t"; grep -c -F "$t" .bash_history; done
```

| pattern | hits |
| --- | --: |
| `run_candidate_warmed_retime` | 0 |
| `qwen35-4b`                   | 0 |
| `benchmark_inference`         | 0 |
| `onpu.worker`                 | 0 |
| `retime_with_profile`         | 0 |
| `probe.py`                    | 0 |
| `tg-decode-all`               | 2 |
| `rm -rf .git`                 | 0 |
| `6.3555`                      | 0 |
| `9335`                        | 0 |

The only two `tg-decode-all` hits are branch pushes, not runs:

```
.bash_history:1719 | cd ~/tinygrad && git push origin   codex/freeze-tg-exp-attnnpu-20261113   codex/freeze-tg-exp-h5-20261113   codex/freeze-tg-decode-all-20261113
.bash_history:1720 | cd ~/tinygrad && git push origin   codex/freeze-tg-exp-attnnpu-20261113   codex/freeze-tg-exp-h5-20261113   codex/freeze-tg-decode-all-20261113
```

Broader sweep of the 144 lines mentioning `onpu`/`tinygrad` (most are `cd`):

```
cd /home/orangepi && grep -n -E "onpu|tinygrad" .bash_history | grep -v -E "^[0-9]+:cd "
```

Every non-`cd` hit is an editor launch, a `pip install`, a `git clone`/`push`, an
`rm -rf` of an unrelated tree, or an NPU driver/IRQ experiment from October.
None names a model, a cohort, or a probe. Representative lines:

```
.bash_history:754  | git add tinygrad/runtime/ops_rockchip.py
.bash_history:995  | wget https://raw.githubusercontent.com/liej6799/tinygrad/refs/heads/3588-new/tinygrad/runtime/autogen/rockchip.py
.bash_history:1315 | sudo /home/orangepi/tinygrad-1500/.venv/bin/python /home/orangepi/tinygrad-1500/extra/rockchip_gpt2_1500/experiments/irq-routing-20261014/run.py --apply
.bash_history:1497 | git push origin HEAD:tinygrad-oNPU
.bash_history:1914 | code ~/pr/tinygrad/
```

**Conclusion for this file:** the reference runs on 4B were not launched from an
interactive shell that writes `.bash_history`. They were launched by an agent
harness.

---

## 2. `/home/orangepi/.config/codex/`

Directory contains only three bridge stubs with no files:

```
$ ls -la /home/orangepi/.config/codex/
drwxrwxr-x 2 orangepi orangepi 4096 Jun 13 15:24 claude-bridge
drwxrwxr-x 2 orangepi orangepi 4096 Jun 13 15:24 droid-bridge
drwxrwxr-x 2 orangepi orangepi 4096 Jun 13 15:24 pi-bridge
```

```
grep -rn -E "run_candidate_warmed_retime|qwen35-4b|benchmark_inference|onpu\.worker|tg-decode-all|rm -rf \.git" .config/codex/
```

Returned nothing (16 KB total, no regular files). **No session data here.**

---

## 3. `/home/orangepi/.codex/` (sessions, 1407 JSONL files, 12 GB)

Inventory:

```
$ du -sh /home/orangepi/.codex/sessions/   ->  12G
$ find sessions -type f | wc -l            ->  1407
```

Also present and searched: `history.jsonl` (1.4 MB), `session_index.jsonl`
(6.3 KB), `config.toml`. Not searched: `thread_history_1.sqlite` (3.8 GB),
`logs_2.sqlite` (75 MB), `state_5.sqlite` — these are the largest stores and
were out of scope for the time box. **Their contents are unverified.**

### 3a. Specific identifiers — nothing

```
cd /home/orangepi/.codex && grep -rn -E "run_candidate_warmed_retime|tg-qwen35-pack-signature-fix|7f87f221|5229660b" sessions/2026/11/
```

Returned nothing. Scope caveat: this covered `sessions/2026/11/` only, not
`2026/08/`, `2026/10/`, or the sqlite stores.

### 3b. `qwen35-4b` / `Qwen3.5-4B` — many hits, all paths and report text

```
cd /home/orangepi/.codex && grep -roh -E '.{0,160}(qwen35-4b|Qwen3\.5-4B|...).{0,200}' sessions/2026/11/ | sort -u
```

The hits are of four kinds. None is an invocation.

**(i) `~/vlm-bench` staged cohort paths** — these name the cohort directories
that *contain* the probes, but no command:

```
sessions/2026/11/02/...jsonl | /home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/qwen4b-direct-decode-20261101-v1/probe.py
sessions/2026/11/02/...jsonl | /home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/qwen4b-direct-decode-20261101-v1/qwen35-4b-128.json
sessions/2026/11/02/...jsonl | /home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/qwen4b-safe-head-api-20261101-v2/probe.py
sessions/2026/11/02/...jsonl | /home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/qwen35-4b-prep-check-v1/probe.py:8:from tinygrad.llm.kernels.rockchip_shared_pool import SharedHostPool
sessions/2026/11/02/...jsonl | /home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/qwen35-4b-prep-check-v2/build_command.py
```

**(ii) The option registry in `~/oNPU/onpu/rockchip_options.py`**, quoted as
file content with line numbers — this is the per-checksum registry the task
brief refers to, and it confirms the 4B checkpoint hash:

```
sessions/2026/11/...jsonl | QWEN35_4B_CHECKPOINT = "10cc391b403021dd11c614679d2fd92f611c3681d29e29651b717316965d61e1"
sessions/2026/11/...jsonl | QWEN35_FAST_CHECKPOINTS = {
sessions/2026/11/...jsonl |     QWEN35_4B_CHECKPOINT: "qwen35-4b-context512",
sessions/2026/11/...jsonl |     "0ad885ffd4bb022fc4f0d33a3308fa108ef8613159d3b3a67e23abca056b7a6c": "qwen35-0.8b-context512",
sessions/2026/11/...jsonl |     "1b04acba824817554f4ce23639bc8495ff70453b8fcb047900c731521021f2c1": "qwen3...
```

**(iii) Report JSON fragments** — measured numbers, not commands:

```
sessions/2026/11/...jsonl | "prefill_proxy_tokens_per_second": 82.52293341346412, "decode_tokens_per_second": 6.318243829617209, "slug": "qwen35-4b-api-oct31-4b", "report": ".../qwen-serving-sidecar-v4/results/qwen35-4b.json", "report_sha256": "553089e14508cb...
sessions/2026/11/...jsonl | "prefill_proxy_tokens_per_second": 47.800589174136455, "decode_tokens_per_second": 5.292688697670675, "slug": "qwen35-4b-cpu-gdn-models-v1", "report": "/home/orangepi/oNPU/docs/benchmark-cpu-gdn-qwen35-4b-v1.json"
sessions/2026/11/...jsonl | 'prefill_proxy_tps': 78.45175197834729} medians None None None
sessions/2026/11/...jsonl | checkpoint '/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf', checkpoint_sha256 '10cc391b403021dd11c614679d2fd92f611c3681d29e29651b717316965d61e1', profile 'qwen35-4b-context512', recurrent True, prompt 'qwen35-4b-128.json'
```

**(iv) Archive prose about the 4B result** — the only place a `9335`-scale TTFT
appears near 4B, and it is prose, not a run:

```
sessions/2026/11/...jsonl | An October 26 follow-up now completes Qwen3.5-4B with two memory domains and deferred CPU weight realization. Three full warmups and three measured requests record **32.20 prefill proxy tok/s** and **4.84 decode tok/s**, below the ...
sessions/2026/11/...jsonl | The latest gated-attention follow-up improves Qwen3.5-4B from 32.20 to **41.74 prefill proxy tok/s**, and from 4.84 to **5.23 decode tok/s**.
sessions/2026/11/...jsonl | — / 6.14 | — / 9341.85* |\nSpark-X2.6 now has a measured INT8 candidate; no RKLLM reference row is available.
```

Note `9341.85` in that last fragment: a TTFT in the 9.3 s range attached to a
different model row, adjacent to 4B text. It is **not** a 4B measurement and
must not be read as one.

---

## 4. `/home/orangepi/.local/share/opencode/log/` (25 MB)

`opencode.log` is the only file with content; the sibling
`2026-06-13T…`/`2026-08-08T…`/`2026-10-26T…` logs are small session logs.

```
cd /home/orangepi && for t in run_candidate_warmed_retime qwen35-4b benchmark_inference \
  onpu.worker retime_with_profile tg-qwen35-pack-signature-fix 7f87f221 5229660b \
  "rm -rf .git" 6.3555 9335; do printf '%s : ' "$t"; grep -c -F "$t" .local/share/opencode/log/opencode.log; done
```

| pattern | hits | what the hits actually are |
| --- | --: | --- |
| `run_candidate_warmed_retime` | 0 | — |
| `qwen35-4b` | 0 | — |
| `benchmark_inference` | 511 | **all `pgrep`/`ps`/monitor lines**, never a launch |
| `onpu.worker` | 15 | **all `ps`/`pgrep`/status-poll lines** |
| `retime_with_profile` | 0 | — |
| `tg-qwen35-pack-signature-fix` | 0 | — |
| `7f87f221` | 0 | — |
| `5229660b` | 0 | — |
| `rm -rf .git` | 0 | — |
| `6.3555` | 0 | — |
| `9335` | 6 | **false positives**: `sed -n '1578300,1579335p'`, and `event.created=1794169335581`-style timestamps |

Representative `benchmark_inference` hits, showing they are process checks:

```
opencode.log:4898  | ps -eo pid,etime,rss,cmd | grep -E 'chatglm_ksplit|benchmark_inference|onpu.worker' | grep -v grep; tail -5 ...
opencode.log:35411 | cd /tmp/opencode/tg-singlewidth && grep -n "packing_width\|def test_grouped_split_decode_branch_is_gated" test/runtime/test_rockchip_int8.py
opencode.log:...   | pgrep -cf \"extra.rockchip.benchmark_inference\" 2>/dev/null || echo 0
opencode.log:...   | pgrep -af \"benchmark_inference|rkllm_bench|run_soak|run_decode_arms\" | grep -v pgrep | cut -c1-45 || echo IDLE
```

Representative `onpu.worker` hits, same character:

```
opencode.log:3160 | ps -eo pid,ppid,etime,rss,cmd | grep -E 'onpu.worker|python -m onpu' | grep -v grep; ls -l /tmp/rk3588_npu_submit.lock; fuser -v /dev/d...
opencode.log:3429 | ps -eo pid,etime,pcpu,rss,cmd | grep -E 'clang|onpu.worker' | grep -v grep | head -10
opencode.log:12261| ps -eo pid,ppid,etime,pcpu,rss,stat,cmd | grep -E 'onpu.worker|onpu --host|restore_sessions|target_lease' | grep -v grep; echo '--- me...
```

**One substantive lead**, not a 4B run: a 1.58-million-line codex session dump
exists as a file in the archive tree, and an agent read a slice of it.

```
opencode.log:7380 | timestamp=2026-11-05T19:56:03.965Z ... command=/bin/bash args="[\"-c\",\"sed -n '1578300,1579335p' /home/orangepi/tinygrad/codex-session-01a14a74-51aa-7872-94b0-1728db28547c_fastonpu.md\"]" cwd=/home/orangepi/tinygrad
```

That file (`~/tinygrad/codex-session-01a14a74-…_fastonpu.md`) is the largest
single session record on disk and was **not** searched here.

---

## 5. `tg-decode-all` `.git` — no evidence either way

```
grep -c -F "rm -rf .git"  /home/orangepi/.bash_history                              -> 0
grep -c -F "rm -rf .git"  /home/orangepi/.local/share/opencode/log/opencode.log     -> 0
grep -rn -E "rm -rf \.git" /home/orangepi/.config/codex/                            -> nothing
grep -rn -E "run_candidate_warmed_retime|tg-qwen35-pack-signature-fix|7f87f221|5229660b" ~/.codex/sessions/2026/11/ -> nothing
```

No recorded command removes a `.git` directory anywhere searched. This is a
**null result, not a proof**: it does not establish that `tg-decode-all/.git`
was never present, only that no such command appears in shell history, the
opencode log, `~/.config/codex/`, or the November codex sessions. The
`tg-decode-all` name appears in shell history only as a pushed branch
(`codex/freeze-tg-decode-all-20261113`, lines 1719-1720), which implies a git
repo existed in `~/tinygrad` at that time — not in `tg-decode-all` itself.

---

## 6. What was searched, and what was not

| source | searched | result |
| --- | --- | --- |
| `~/.bash_history` | all 2000 lines, 10 patterns | only `tg-decode-all` (2, branch pushes) |
| `~/.config/codex/` | recursive, 6 patterns | nothing (dir has no files) |
| `~/.codex/sessions/2026/11/` | recursive, 6 specific patterns | nothing |
| `~/.codex/sessions/2026/11/` | `qwen35-4b`/`Qwen3.5-4B` with context | many, all paths/prose/JSON |
| `~/.local/share/opencode/log/opencode.log` | 11 patterns | `benchmark_inference` 511 (monitors), `onpu.worker` 15 (monitors), `9335` 6 (false positives) |
| `~/.codex/thread_history_1.sqlite` (3.8 GB) | **not searched** | unverified |
| `~/.codex/logs_2.sqlite`, `state_5.sqlite` | **not searched** | unverified |
| `~/.codex/sessions/2026/08/`, `2026/10/` | **not searched** for the 6 specific patterns | unverified |
| `~/tinygrad/codex-session-01a14a74-…_fastonpu.md` | **not searched** | unverified; largest lead |

### What this means for the retime question

The exact command that produced the reference 4B row is **not recoverable from
shell history or the opencode logs**. Those logs record what the agents
*monitored*, not what they launched — the launches went through the codex
harness, whose session JSONL stores tool calls as JSON, and the specific
identifiers (`run_candidate_warmed_retime`, `tg-qwen35-pack-signature-fix`,
`7f87f221`, `5229660b`) do not appear in the November sessions at all. The
remaining unsearched stores above are where an answer, if one exists on this
host, would be.
