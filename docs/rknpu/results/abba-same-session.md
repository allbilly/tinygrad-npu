# Same-session alternating A/B — ours vs the reference runner (1+3, ctx 512, 128/64)

Both arms run the same protocol: prompt 128, 64 generated tokens, context 512, `taskset -c 4-7`
(our harness pins the A76 cluster), NPU 1 GHz / DDR 2112 / CPU `performance`, 203 submits/token.
Order is ABBA; each arm reloads the model, so this is a process-level A/B, not an in-process one.

| order | arm | tok/s | ms/token | temperature |
| --: | --- | --: | --: | --- |
| 1 | ours (`ab-our-1`) | 6.3371 | **157.801** | 58.2 -> 73.9 C |
| 2 | reference runner (`ab-ref-1`) | 5.9945 | **166.818** | 73.9 -> 77.6 C |
| 3 | reference runner (`ab-ref-2`) | 5.9747 | **167.371** | 77.6 -> 77.6 C |
| 4 | ours (`ab-our-2`) | 6.3326 | **157.913** | 77.6 -> 78.5 C |

Paired ratios (ours / reference): **1.05714** (round 1, -9.017 ms) and **1.05989** (round 2, -9.458 ms).

Reading it:

- The reference's **published** artifact is 6.3555 tok/s (157.344 ms/token) at 69.3-76.7 C.
- Its **own runner today** measures 5.97-5.99 (166.8-167.4) at 73.9-77.6 C, i.e. it does not reproduce.
- Ours holds 157.80-157.91 at both 58.2->73.9 C and 77.6->78.5 C, so our arm is the stable one.

Consequence: against the validated artifact ours is **+0.462 ms (0.29%)**; against the reference's
live runner in the same session ours is **5.7-6.0% faster**. The remaining 0.3-0.7 ms cannot be
attributed without a target decision, because the two reference numbers (157.344 published, ~167 live)
differ by more than the gap being chased.
