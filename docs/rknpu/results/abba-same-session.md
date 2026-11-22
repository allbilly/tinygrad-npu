# Same-session alternating A/B — ours vs the reference runner (1+3, ctx 512, 128/64)

> **Pre-CBUF-fix record.** The arms below ran before the `0x48 -> 0xb1` fix; current decode is
> **151.789 ms/token** (matched 2+5) and **151.91** (3+3), both faster than the reference. The A/B
> method and the per-arm temperatures are what this file documents.

Both arms run the same protocol: prompt 128, 64 generated tokens, context 512, `taskset -c 4-7`
(our harness pins the A76 cluster), NPU 1 GHz / DDR 2112 / CPU `performance`, 203 submits/token.
Order is ABBA; each arm reloads the model, so this is a process-level A/B, not an in-process one.

| order | arm | tok/s | ms/token | temperature |
| --: | --- | --: | --: | --- |
| 1 | ours (`ab-our-1`) | 6.3371 | **157.801** | 73.0 -> 77.6 C |
| 2 | reference runner (`ab-ref-1`) | 5.9945 | **166.818** | 73.9 -> 77.6 C |
| 3 | reference runner (`ab-ref-2`) | 5.9747 | **167.371** | 77.6 -> 77.6 C |
| 4 | ours (`ab-our-2`) | 6.3326 | **157.913** | 77.6 -> 81.3 C |

Paired ratios (ours / reference): **1.05714** (round 1, -9.017 ms) and **1.05989** (round 2, -9.458 ms).

Reading it:

- The reference's **64-token gated artifact** is 6.3555 tok/s (157.344 ms/token) at 69.3-76.7 C.
- The 5.97-5.99 (166.8-167.4) arms above are the **retime child** (`--tokens 64` through the retime
  wrapper), run at 73.9-77.6 C. They are not the `ref-profile` recipe and say nothing about whether
  that recipe reproduces.
- The `ref-profile` recipe **does reproduce**: 6.5167 tok/s = **153.451 ms/token**
  (`ref-profile-repro/report.json`, verbatim command in `reproduce-153.md`). Against it, ours at the
  same 7-step protocol is 157.55, i.e. **+4.10 ms**.
- Against the 64-token gated artifact, ours at 64 tokens is 157.81, i.e. **+0.47 ms**. The two
  comparisons use different protocols and both are quoted for that reason.

The ABBA table itself remains a valid same-session measurement of the **retime child** arm only; the
1.057-1.060 ratios are that arm's, not the reference's.
