# RK3588 parity handoff

Targets, controls and promotion gates live in [the parity plan](../plan-to-parity.md). Results live in
`results/`; the two that carry the current numbers are
[pinned-12-regression.md](pinned-12-regression.md) (the twelve rows) and
[timing-by-layer.md](timing-by-layer.md) (the gemma4 decomposition).

## Where the tree stands

| item | state |
| --- | --- |
| gemma4-e2b prefill | **certified 426.39 ms** (426.4 / 425.9 / 426.5, spread 0.1%), 10.97 ms ahead of the 437.36 wall, 52.7 ahead of published 479.08; `verify437-gemma4/report.json` |
| twelve-row table | **done** on this tree, clocks pinned, all twelve rows: 9 ahead of both engines on both metrics; `pinned-12-regression.md` |
| qwen35-4b row | **1200.32 ms / 6.749 tok/s** (3 trials, spread 1.0 ms, one flagged soft reset) on the fixed tree; ahead of oNPU 1263.09 / 6.48 and RKLLM 2068.88 / 6.22 |
| qwen35-4b memory | fixed and bitwise: **9759 → 5508 MiB** staged; see below |
| DeepSeekOCR-3B | separate correctness track; its old passing report is not a certificate for the current path |
| gemma4 decode | per-layer table says on par: every block at or below the reference, layer 1 at 1.418 vs 1.443; `gemma4-decode-layers.md` |
| deepseekocr prefill | 605.3 ms, 457.3 of it CPU expert GEMM; the NPU expert lever is rejected at 294 ms per call; `deepseekocr-prefill-layers.md` |
| tinyllama decode | 26.7479 against a published 27.04, the only published cell still behind |

## The 4B staging defect, and what fixed it

qwen35-4b needed 9.76 GiB resident before its first submit, which left ~5 GiB for the forward arena on
a 15 GiB board; its row and a retry both died with exit 137 once eleven checkpoints had filled the page
cache. The holder was not the checkpoint and not the packed arena — it was `HostAllocator.cache`:
**270 cached storages, 4249 MiB**, each pinning the anonymous mapping `_alloc` made, against 652 MiB
of live CPU Tensors.

Two defects, harmless alone: nothing called `free_cache()` after packing, and `HostAllocator._free`
handled only the remote case so even a real `free_cache()` left the mapping open. `prepare_linears`
now frees the CPU allocator cache after its walk, and `_free` closes `storage.meta` when it is an
`mmap`. Bitwise: `36d21772fbda7ad5` with the fix and with it stashed. Full detail in
[pinned-12-regression.md](pinned-12-regression.md#where-its-memory-actually-goes).

Not established: that the `RKNPU: soft reset, num: 6` entries shared this cause. The archived boot
logged 9 and the current one logged 1 during a run that still completed, so a reset is neither unique
to this row nor automatically fatal.

## Protocol that has already cost time

- Pin clocks before any measurement and re-check after every reboot. DDR at 528 MHz is a 4× error that
  looks like a regression. `sudo /home/orangepi/oNPU/scripts/prepare_clocks_rk3588.sh`.
- Boot timestamps are unreliable: this board's RTC read 07:17:05 at a boot that happened at 08:06:39.
  Compare `uptime -s` with the first journal line before correlating a log with a run.
- A timing A/B is an in-process ABBA (`ab_fused_host.py`). Two sequential harness runs attribute a
  thermal ramp to whichever arm went second.
- `--quick` is not a measurement: 16-token prompt, no warm-ups, different kernels.
- One row at a time, warm start ≥58 °C, and treat a flag-raising reset or a spread above 20% as a
  re-run rather than a number.
- Never put the only copy of a fix in a `git stash` while a run holds the board (`M622`).
- When a probe reports that a cleanup call had no effect, prove the call ran first (`M621`, `M623`).
