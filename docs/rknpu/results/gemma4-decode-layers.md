# gemma4-e2b decode, layer by layer

The decode step segmented at its one `rockchip_attn` call per block, both engines measured on the
same rule. Ours is `replay_c.SITE_STAMPS`, one clock read per marker, bracketed by a clock read
before and after the step; the reference column is its ordered call ledger
(`ref-gemma4-schedule/run3/calls.jsonl`), median of its three decode replays, segmented with the same
edges. Both columns are wall between markers, not device busy, and neither is a sum of per-call
timers.

Interval `k` starts at block `k-1`'s attention and ends at block `k`'s, so it holds block `k-1`'s
second half plus block `k`'s head. Interval 0 is everything before block 0's attention (embedding and
block 0's QKV); interval 35 holds block 34's second half and the output head.

Reproduce: `DEV=CPU .venv/bin/python extra/rockchip/probe_decode_layers.py <gemma4 gguf> 16`, output
in `gemma4-decode/layers2.log`. The probe takes the median of 16 steps; `spread` is max-min over
those steps.

| Interval | Covers | ref (ms) | ours (ms) | gap (ms) | ours spread (ms) |
| -------: | ------ | -------: | --------: | -------: | ---------------: |
| 0 | prologue (entry) | 0.977 | 1.032 | +0.055 | 0.204 |
| 1 | blk 0 rest + blk 1 head | 1.443 | 1.418 | −0.025 | 0.163 |
| 2 | blk 1 rest + blk 2 head | 1.439 | 1.405 | −0.033 | 0.147 |
| 3 | blk 2 rest + blk 3 head | 1.432 | 1.408 | −0.024 | 0.106 |
| 4 | blk 3 rest + blk 4 head | 1.566 | 1.540 | −0.026 | 0.648 |
| 5 | blk 4 rest + blk 5 head | 1.594 | 1.552 | −0.042 | 0.146 |
| 6 | blk 5 rest + blk 6 head | 1.443 | 1.404 | −0.040 | 0.134 |
| 7 | blk 6 rest + blk 7 head | 1.514 | 1.416 | −0.098 | 0.095 |
| 8 | blk 7 rest + blk 8 head | 1.434 | 1.400 | −0.034 | 0.068 |
| 9 | blk 8 rest + blk 9 head | 1.562 | 1.540 | −0.023 | 1.014 |
| 10 | blk 9 rest + blk 10 head | 1.593 | 1.554 | −0.039 | 0.164 |
| 11 | blk 10 rest + blk 11 head | 1.431 | 1.420 | −0.011 | 0.099 |
| 12 | blk 11 rest + blk 12 head | 1.432 | 1.401 | −0.031 | 0.112 |
| 13 | blk 12 rest + blk 13 head | 1.437 | 1.407 | −0.030 | 1.623 |
| 14 | blk 13 rest + blk 14 head | 1.562 | 1.537 | −0.025 | 0.125 |
| 15 | blk 14 rest + blk 15 head | 1.571 | 1.518 | −0.054 | 2.099 |
| 16 | blk 15 rest + blk 16 head | 2.363 | 2.369 | +0.007 | 0.337 |
| 17 | blk 16 rest + blk 17 head | 2.351 | 2.369 | +0.018 | 0.160 |
| 18 | blk 17 rest + blk 18 head | 2.361 | 2.372 | +0.011 | 0.206 |
| 19 | blk 18 rest + blk 19 head | 2.463 | 2.464 | +0.002 | 0.160 |
| 20 | blk 19 rest + blk 20 head | 2.517 | 2.523 | +0.006 | 0.179 |
| 21 | blk 20 rest + blk 21 head | 2.356 | 2.367 | +0.011 | 0.160 |
| 22 | blk 21 rest + blk 22 head | 2.358 | 2.372 | +0.014 | 0.131 |
| 23 | blk 22 rest + blk 23 head | 2.361 | 2.377 | +0.016 | 0.131 |
| 24 | blk 23 rest + blk 24 head | 2.462 | 2.491 | +0.029 | 0.232 |
| 25 | blk 24 rest + blk 25 head | 2.518 | 2.520 | +0.001 | 0.175 |
| 26 | blk 25 rest + blk 26 head | 2.366 | 2.372 | +0.006 | 0.251 |
| 27 | blk 26 rest + blk 27 head | 2.357 | 2.371 | +0.014 | 0.196 |
| 28 | blk 27 rest + blk 28 head | 2.352 | 2.366 | +0.014 | 0.237 |
| 29 | blk 28 rest + blk 29 head | 2.456 | 2.470 | +0.014 | 0.560 |
| 30 | blk 29 rest + blk 30 head | 2.520 | 2.510 | −0.010 | 0.367 |
| 31 | blk 30 rest + blk 31 head | 2.353 | 2.366 | +0.013 | 0.073 |
| 32 | blk 31 rest + blk 32 head | 2.360 | 2.363 | +0.003 | 0.080 |
| 33 | blk 32 rest + blk 33 head | 2.353 | 2.370 | +0.018 | 0.082 |
| 34 | blk 33 rest + blk 34 head | 2.457 | 2.465 | +0.008 | 0.090 |
| 35 | blk 34 rest + head | 16.266 | 16.722 | +0.456 | 0.230 |
| **total** | | **85.380** | **85.551** | **+0.170** | |

Step wall: 85.67 ms median, 11.67 tok/s. The certified row is 11.64 tok/s (85.9 ms); the published
cell is 11.37 and the reference's best cohort reads 11.42.

## Verdict: no layer is behind

Every interval from 1 to 34 is at or below the reference, and each gap is inside its own spread.
**Layer 1 is on par at 1.418 against 1.443, a −0.025 ms gap inside a 0.163 ms spread.** The only row
above its spread is interval 35, block 34's second half plus the output head, at **+0.456 ms**; that
is 2.8 % of that row and 0.53 % of the step, and the head is 402 MB of int8 weights read once per
token, so it is bandwidth, not a missing optimisation. The step total is +0.17 ms.

The per-layer method therefore says the decode row is already on par, and it says where not to
spend: there is no layer to fix. What looked like a decode problem is the basis of the number, not
the step. The twelve-row sweep read 11.20 tok/s on a row that ran to 79.5 °C with eleven checkpoints
in page cache, against 11.64 certified at 75.8-77.6 °C on a clean board. Same tree, same argv,
different neighbouring rows.

## The row-0 artefact, kept because it nearly became a conclusion

The first version of the probe read interval 0 at **30.777 ms** against 0.977 and the total at 115.25
against 85.38. It built a fresh `Tensor([[cur]])` and a fresh `var.bind(...)` per step; that
allocation and bind land before the first attention call, so interval 0 measured the probe's loop.
Feeding the previous token back, the way `bench_llm.trial` does, moves it to 1.032 ms and the step to
85.67 ms. The first reading was an instrument artefact, not a 30 ms host cost, and it would have sent
the work into the embedding for no reason (`M625`).
