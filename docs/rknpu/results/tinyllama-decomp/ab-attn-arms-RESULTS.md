# The two attention arms that were "flat" are +0.74% and +0.48% (tinyllama decode)

Harness: `extra/rockchip/ab_tiny_decode.py` (in-process, A,B,B,A, per-arm temperature, drops a pair
whose CPU calibration, memory throughput or boundary temperature moved). It imports
`extra.rockchip.kernels.cpu.attn_native` - the object `model.py` holds - aliases the bare name to it, and refuses
to time an arm unless the generated attention source differs between the arms and the logits are
bitwise equal over 4 rows (prefill + 3 decode).

Raw logs (gitignored by `*.log`): `ab-vhoist-fixed.log`, `ab-softmaxvec-fixed.log`, `ab-both.log`,
`docs/rknpu/results/qwen2-05b/ab-softmaxvec-fixed.log`.

## V_HOIST (nh==8 V hoist), dev=CPU, ctx 512, 24 steps/arm

```
parity off src f43b9c63c64d  digests ['f30db23137e26c91','6e14d0fc4389c8bf','3d55ca0995ab045b','dba24ad55afe9533']
parity on  src 2391b9f8fa69  digests ['f30db23137e26c91','6e14d0fc4389c8bf','3d55ca0995ab045b','dba24ad55afe9533']
source differs between arms: True; logits bitwise equal: True
valid pairs 4/6; ratios off/on [1.0061, 1.0075, 1.0084, 1.0073]
median ratio 1.0074  on-arm faster 4/4  on 40.531 ms  off 40.819 ms
```

## SOFTMAX_VEC (four-wide exp2), same protocol

```
source differs between arms: True; logits bitwise equal: True
valid pairs 2/6; ratios off/on [1.0064, 1.0032]
median ratio 1.0048  on-arm faster 2/2  on 40.613 ms  off 40.807 ms
```

## Both arms together

```
valid pairs 3/6; ratios off/on [1.0111, 1.0114, 1.0241]
median ratio 1.0114  on-arm faster 3/3  on 40.459 ms  off 40.939 ms
```

## Cross-check on the row SOFTMAX_VEC could have cost (qwen2-05b, nh==3)

```
valid pairs 6/6; ratios off/on [1.0037, 1.003, 1.0015, 1.0044, 1.0036, 1.0035]
median ratio 1.0036  on-arm faster 6/6  on 24.706 ms  off 24.804 ms
logits bitwise equal: True
```

## Certifications of the shipped tree (3+3, 128/64, ctx 512, 89 submits + 336 tasks per token)

| run | start C | trial band | decode tok/s | TTFT ms |
| --- | --: | --- | --: | --: |
| `tinyllama-attn-arms` | ~70 | 73.0-74.8 | **27.1539** | 224.53 |
| `tinyllama-attn-arms-band` | 69.3 | 73.0-74.8 | 27.1066 | 225.64 |
| `tinyllama-attn-arms-6811` | 61.9 | 73.0-74.8 | 27.09 | 222.83 |
| `tinyllama-attn-arms-inband` | 57.3 | 71.2-73.0 | 27.1111 | 222.57 |
| `tinyllama-attn-arms-cold` | 52.7 | 64.7-67.5 | 26.9992 | 222.25 |

Control `tinyllama-hoist8-r5`: 26.7479 at 67.5-71.2 C. Published cell 27.04. Five runs span
26.9992-27.1539, so the row is **on par**, not ahead: +0.42% at best, -0.15% at worst, against a
row variation of 0.4-0.6%. The cold run's device time is 34.2-34.5 ms/token against 34.0-34.1 for
the warm ones, so its lower rate is a slower device in that run, not a slower host. Clocks pinned on every
run (npu 1 GHz, ddr 2112 MHz, cpu6 2256 MHz, cpu6 governor performance), cpu6 drift 0, NPU drift 0.
`decode_npu_ms_per_token` is 34.0-34.1 before and after, so the whole gain is host-side.
