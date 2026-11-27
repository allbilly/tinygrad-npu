# The reference's 25 opt-in mechanisms, and which of ours they were assumed to explain

**Decode target: met.** This tree measures **151.789 ms/token** (median, matched 2+5 protocol:
128-token prompt, 7 decode steps = 1,421 = 203 x 7 submits, context 512, `bench_replay_c.py --npu`,
pinned clocks, affinity [4,5,6,7], clock drift 0) against the reference's **153.451**, and **151.91**
against its **157.344** at 3+3 / 64 tokens. Device **135.9** against the reference's 137.1; host
residual **15.89** against 16.34.

It was closed by **none of the mechanisms catalogued below**. One register field on the `2560x4096`
row did it: `CNA_CBUF_CON0` ran at `0x48` (8 data / 4 weight banks) instead of `0xb1` (1 data /
11 weight banks), because the selector tested the per-part width (2560 splits into `864/864/832`)
and our port kept only the `n==512 or n>=1024` clause of the reference's condition. The reference
reaches `0xb1` on the same parts through `or n in NARROW_DECODE_WIDTHS and getenv(
'ONPU_INT8_DECODE_NARROW_CBUF')`, with the flag exported in its `run.sh` (mistake.md M163, M164).
Measured 397.8 -> 340.2 us per submit, bitwise identical (`max|diff| 0.0`; logits
`8ea1b032100af4d4`, GATE OK). Full evidence: `single-submit-4096.md`.

The rest of this file is the record of the mechanism-by-mechanism attribution that was built before
that field was found. Its purpose now is the opposite of what it is titled: it shows that reading
the reference's opt-in stack, and porting the properties that looked largest, was **not** how a
5.45 ms deficit got closed; the attributable rows in its table were all measured on the `0x48`
configuration that was itself 13% slow on the one row that mattered.

## The recipe, from the receipt

`~/oNPU/analysis/release-20261115/r2-lfm-20261116/candidate-retime-20261117-qwen35-4b/receipt.json`,
`effective_environment`, the run that reported `median_decode_tps = 6.355455`:

```
ONPU_REPLAY_BORROW_BATCH=1        ONPU_REPLAY_BORROW_OUTPUTS=1
ONPU_SHARED_HOST_POOL=1           ONPU_HOST_POOL_WFE=1            ONPU_CPU_DECODE_POOL=0
ONPU_ZERO_PAD_VIEWS=1             ONPU_REPLAY_NATIVE_FROM=1       ONPU_REPLAY_NATIVE_FROM_LARGE=1
ONPU_REPLAY_SCALAR_COPY=1         ONPU_REPLAY_DEDUP_GUARDS=1
ONPU_GDN_DIRECT_DECODE=1          ONPU_GDN_DECODE_PREP_POOL=1     ONPU_GDN_DECODE_SPIN=1
ONPU_GDN_PREP_POOL=1              ONPU_INT8_DECODE_NARROW_CBUF=1  ONPU_INT8_NATURAL2304=1
ONPU_NPU_DOMAINS=3                ONPU_NPU_DOMAIN_BYTES=3221225472
ONPU_SWIGLU_PACK_STATIC_LAYOUT=1  ONPU_EXP2_FAST_PATH=1           ONPU_CPU_TOKEN_INPUTS=1
ONPU_FFN_PACKED_UPLOAD=1          ONPU_CPU_PREFILL_LAYOUT=1       ONPU_PREFILL_CPU_TUNING=1
```

**These are the reference's settings, not ours.** Grepping our `tinygrad/` and `extra/rockchip/` for the
seven vars that matter here (`ONPU_NORM_QUANT`, `ONPU_CPU_DECODE_POOL`, `ONPU_SHARED_HOST_POOL`,
`ONPU_SWIGLU_*`, `ONPU_INT8_EXPERT_DEPTHS`, `ONPU_EXP2_SCALE_BITS`, `ONPU_STATIC_PREFILL`) returns
**zero consumers** - every hit is in `run_ref.py` / `ref_kernel_profile.py`, which export them to drive the
reference. Of that set only `ONPU_NORM_QUANT` is both decode-path and genuinely absent from our tree, and
its price is measured: our Qwen2-0.5B norm pair is `E_224_4` 0.204 ms (74 calls) + `r_224_4` 0.042 ms
(49 calls) = **0.246 ms/token**, ~1.1% of a 21.5 ms step against a 4.9% decode gap. Fusing norm into the
fused Linear's quantise is therefore a ~1% change, not a row lever.

Two of these are the whole answer, because their cost is what our class table shows as our largest
non-device rows.

## Mechanism by mechanism, against what we have

| reference mechanism | what it removes | our tree | our row at the 0x48 capture | ref row | delta |
| --- | --- | --- | ---: | ---: | ---: |
| `BORROW_BATCH` + `BORROW_OUTPUTS` (`rockchip_replay.py:391,405`, both **default 0**) | per-token copies of state/output buffers | **closed locally**: the decode-only zero-pad skip removed 48 x 2 MB fills (parity unchanged, 21/28 pairs, -8.56 ms) | fills **0.68 ms** | ~0 | **+0.7** |
| `SHARED_HOST_POOL` + `HOST_POOL_WFE` (`rockchip_shared_pool.py`) | per-kernel dispatch of host chains; kernels run in one shared pool | **absent at decode** -- `thread_split` is harness-level and prefill-scoped | elementwise **20.04 ms** | 6.57 | **+13.5** |
| `GDN_DIRECT_DECODE` + `GDN_DECODE_PREP_POOL` + `GDN_DECODE_SPIN` | Python-side GDN bookkeeping per step | `scan_native` (kernel only, no prep pool) | scan **5.22 ms** | 4.16 | +1.1 |
| `REPLAY_NATIVE_FROM` + `_LARGE` | per-call `sync_mem` ioctls | `sync_mem` ioctls intact | 2.8 us/call = 0.87 ms | ~0 | +0.9 |
| `ZERO_PAD_VIEWS` (`rockchip_padding.py:13 mark_zero_tail`, `:37 capacity_input`) | materialising zero padding -- pad becomes a **view over a pre-zeroed full buffer**, so the scan writes the full buffer in place | **absent** -- `model.py:819 where(0, state)` materialises a 2 MB copy per block per token | inside the fills row (9.43) | -- | -- |
| `CPU_TOKEN_INPUTS` + `gpt2_decode:DecodeLoop` | one Python->graph entry per token | we re-enter `model(...)` per token | outside-kernel **9.32 ms** | ~0 | +9.3 |
| `INT8_DECODE_NARROW_CBUF`, `INT8_NATURAL2304` | CBUF/geometry slack in the device recipe | **dropped in the port**: the `n in NARROW_DECODE_WIDTHS` clause and the env were not carried, so 864/832-wide parts ran at `0x48` instead of `0xb1` | device **135.9 ms** (after `0xb1`) | 137.1 | **-1.2** |
| `SWIGLU_PACK_STATIC_LAYOUT`, `EXP2_FAST_PATH`, `FFN_PACKED_UPLOAD`, `SCALAR_COPY`, `DEDUP_GUARDS` | assorted copies and dispatch | partial / absent | not separately measured | -- | -- |
| `NPU_DOMAINS=3` | IOMMU domain count | we run **2** | not separately measured | -- | -- |

Sum of the measured deltas, as recorded at the `0x48` capture: 9.4 + 13.5 + 1.1 + 0.9 + 9.3 + 5.5 =
39.7 ms against a then-gap of 32.4. That sum did not predict where the deficit was. The device row
(+5.5 at the time) was the only one that turned out to matter, and it was **-1.2** once the CBUF
field was correct — the reference's narrow-CBUF mechanism *was* the lever, but porting it as a
mechanism was not needed: restoring the dropped clause on our existing formula was.

## The single most important line in their source

`rockchip_gpt2_decode.py:24-40` generates and compiles this:

```c
for(int i=0;i<count;i++) {
  U64 current[N]={0};
  int error=((int(*)(long long,long long,U64*))REPLAY)(position+i,token,current);
  ...
  token=*((volatile int*)OUTPUT);      // next token read inside C
}
```

The token loop, the next-token read and the replay entry are one C call for `count` tokens. We call
the model once per token from Python and let TinyJit replay it. That is the `outside 9.32 ms` of this
capture. The submit count divided the two trees at the time — 307-355 against their 203 — but it is
not the mechanism: it was closed to **203 against 203** by the gate/up and qkv fusions
(`decomposition-inmodel.md`), and the wall moved only when the CBUF field changed.

## What this means for the objective

The gap was **not** a kernel we had not written, and it was not one of the three architectural
properties below either. Every kernel row had a reference counterpart at or near parity, and the
remaining device deficit was one register field (`single-submit-4096.md`).

The three properties are still real differences in shape — buffers borrowed rather than copied
(`BORROW_*`, `ZERO_PAD_VIEWS`), host work in a shared pool instead of per-kernel dispatch
(`SHARED_HOST_POOL`), and the token loop in C (`CPU_TOKEN_INPUTS`, `DecodeLoop`) — but none of them is
needed to meet the target, and the measured size once attributed to them (9.4 / 13.5 / 9.3 ms) was
read off a configuration that was itself 0.34 ms per submit slow on the one row that mattered.

`ZERO_PAD_VIEWS` is the one that can be tested without adopting their replay: their pad is a view
over a buffer that is zeroed **once at capacity**, so nothing is materialised per token. Our
`where(0, state)` materialises per token, and removing the copy outright breaks parity
(`c693475255158a69`) because the scan then writes the persistent buffer. A capacity-sized zero buffer
that the scan writes in place is a third option between those two, and it is what their code does.

## Today's measurements that feed this

- **`E_62080_4` ablation: +5.31 ms** (ratio 1.0473, 6 rounds). One kernel, 8.50 ms of CPU, 62% of it
  on the wall. It is the 248,320-element vocabulary op and it carries the byte-assembly pattern
  **not at all**, so the word-load rewrite does not touch it. Log:
  `results/threadsplit/noop-E_62080_4.log`.
- This **contradicts** the earlier inference that the vocabulary-wide op does not transfer. That
  inference came from the `GREEDY_SAMPLING` ABBA (ratio 0.9991 over 16 pairs), which changed the
  sampling *path* rather than removing this kernel. Both measurements are real; the earlier
  inference from one to the other was not. The kernel is unidentified: it appears in both sampling
  paths, costs 8.50 ms, and is the largest single addressable CPU kernel we have.
- **Two configurations exist for "ours"**: `bench_llm.py --npu` reports **3.42 tok/s (292 ms)** and
  4252 ms TTFT because it never installs `replay_c`, `attn_native` or `scan_native`; the `ab_*`
  harnesses and the kernel dump run the replay path at ~190 ms. Every number in the class table is
  the replay path. Installing the word-load hook in `bench_llm.py` was reverted: it changes a script
  whose numbers are not the objective's basis, and a single 1+1 run cannot validate a 1.6% effect.

## The oracle: their stack measured on this board, in this session

Everything above was attribution from their source and receipt. `extra/rockchip/run_ref.py` already
carries the receipt's environment and drives their worker, so the reference number can be *measured*
rather than quoted. Run with the receipt's protocol (1 warm-up + 3 measured, 64 tokens):

| | ours | reference (oracle) |
| --- | --: | --: |
| decode | **181.26 - 181.45 ms** (5.51 tok/s) | **153.2 ms** (6.525 tok/s) |
| temperature | 71-73 C | 79.5 - 84.1 C |
| trials | 12 + 16 paired | 6.348, 6.549, 6.525 tok/s |
| TTFT | 1.2 s (frozen) | 2120 - 2247 ms |

Trial log: `results/threadsplit/ref-oracle.log`. The receipt's 157.344 reproduces here as **153.2**
at 1+3 / 64 tokens, which is that protocol's reference figure and not the 153.451 of the matched
2+5 7-step protocol (`target-provenance.md`). Our column in this table, 181.26-181.45, predates the
word-load and no-pad work and the CBUF fix; the same tree is now **151.789** (2+5, 7 steps) and
**151.91** (3+3, 64 tokens).

## The one comparison from their profile that is unambiguous

Their own per-call profile (`results/ref-calls.jsonl`, `--profile` run) is recorded per **batch**
(m=32 segments), not per token, so a per-token class split from it is not yet trustworthy and is not
claimed. One entry is directly comparable, because it is a single call of a kernel both trees emit
under the same name and shape (62080 float4 = 248,320 elements, the vocabulary op):

| kernel | theirs | ours | ratio |
| --- | --: | --: | --: |
| `E_62080_4` | **0.375 ms** | **8.497 ms** | **22x** |

The 22x was a path difference, not kernel quality: at temperature 0 their run takes `gpt2_argmax`
(0.086 ms) and ours was building the Gumbel-max expression. Our ported
`rockchip_argmax_1_248320` now costs **0.10 ms** in the model (decode-gap.md §"Our argmax was 78x
slower in isolation"), so this row is at parity and is not part of the gap.

Their profile also shows multi-millisecond host kernels (`E_2_16_8_32_4_4` 96.7 ms, `r_32_16_32_4`
50.4 ms, `rockchip_cpu_gated_delta_scan` 47.2 ms) inside a 32-token segment, so "their host work is
small" is false: it is *batched* over 32 tokens, and m=32 GEMMs appear in the same segment. That is
the `ONPU_CPU_DECODE_POOL`/`DecodeLoop(count=32)` shape, and it is the next thing to quantify before
porting anything.

**Not claimed:** any per-token class decomposition from `ref-calls.jsonl` until the segment split is
shown to isolate a single token. My first attempt at that split produced a 1886-call / 563 ms
"token" containing m=32 GEMMs, which is a batch, not a token.

## Two-sided per-token decomposition, each side from its own instrumentation

Their `ref-calls.jsonl` resolves into two block shapes: prefill blocks (1886-2836 calls, 11 m=1
GEMMs, 363-740 ms) and **decode blocks of exactly 1700 calls with 203 m=1 GEMMs, device 136.4-137.0 ms,
host 26.2-26.7 ms, copies 0.59 ms**. One block is one token -- not the 4-token batch I first
normalised by, which had made the count look like 487 and briefly contradicted the archive's 203. The
archive was right.

| per token | ours | reference | delta |
| --- | --: | --: | --: |
| device submits | **307** | **203** | **+104** |
| device ms | 142.66 | 136.6 | **+6.1** |
| us per submit | 465 | 673 | ours are 31% cheaper each |
| host CPU ms | 32.35 | 26.4 | **+6.0** |
| host calls | 910 | **1700** | ours are *fewer* |
| us per host call | 35.5 | 15.5 | **ours are 2.3x dearer** |
| copies ms | -- | 0.59 | -- |

Sources: ours = `decode-kernels/MANIFEST.md` (device, 307 submits) plus the itemiser's 175.01 ms total
(host = total - device); theirs = `ref-calls.jsonl`, median of the eight 1700-call blocks. Their
profile carries per-call `clock_gettime`, so their 163.5 ms block total sits ~10 ms above the 153.2 ms
their own harness reports -- the same block, measured with and without instrumentation.

**The device row here is part of the `0x48` state.** This 307-submit capture ran the `2560x4096` row at
`0x48`; at `0xb1` the submit is 340.2 us against 397.8, and at 203 submits/token the device total is
**135.9** against the reference's **137.1** (`single-submit-4096.md`). The submit-count reading
(ours 307 against their 203) stands; the per-byte rate comparison this row invited is withdrawn,
because the extra device time was prefetch banks, not bytes.

**What this refutes.** The "they batch 32 tokens so they make far fewer host calls" story is wrong:
they make **1700 host calls per token against our 910**. The advantage is not fewer calls, it is
**cost per call** -- 15.5 us against our 35.5, and that reading is from the `0x48` configuration.

**What it implies.** Both remaining rows are efficiency-per-call, which is exactly what kernel-level
porting addresses, and it is what the four landed changes did (word-load, zero-pad, greedy, argmax).
The structural-batching project is not indicated by this data and should not be started on the
strength of it.

## Matched-kernel comparison: the host gap is dispatch, not arithmetic

The decode graphs are the same. Their 1700-call decode block and our 910-call token contain the
**same kernel names with the same call counts**: `E_2_16_32_4` 48, `E_8_32_4_4` 24, `E_1024_4`
48/72, `E_640_4` 98/97, `r_16_32_4` 48, `r_640_4` 65, `E_8192_4` 24, `E_16_64_4` 8, `E_8_4` 48,
`E_62080_4` 1. So this is not two different models -- it is the same graph, compiled differently.

| kernel | calls ours/theirs | theirs µs/call | ours µs/call | ratio |
| --- | --- | --: | --: | --: |
| `E_8_4` (8 elements!) | 48/48 | **2.2** | **8.7** | **4.0x** |
| `r_640_4` | 65/65 | 3.0 | 13.6 | **4.5x** |
| `E_640_4` | 97/98 | 6.9 | 14.2 | 2.1x |
| `E_1024_4` | 72/48 | 16.3 | 23.9 | 1.5x |
| `r_16_32_4` | 48/48 | 16.1 | 23.6 | 1.5x |
| `E_8192_4` | 24/24 | 25.2 | 34.6 | 1.4x |
| `E_2_16_32_4` | 48/48 | 50.6 | 46.8 | 0.9x |
| `E_124160_2` | 1/1 | 2129.7 | 2104 | 1.0x |
| attention | 8/8 | **34.4** | **290** | **8.4x** |
| argmax | 1/1 | 86.3 | 96.6 | 1.1x |
| `E_62080_4` | 1/1 | 8523.8 | 433.9 | **0.05x (ours wins)** |

An 8-element kernel costing 8.7 us against 2.2 us cannot be arithmetic. It is the fixed dispatch
cost, and the reference's source shows why:

```python
# theirs (ops_cpu.py, CPUProgram.__call__)
self.fxn(*[ctypes.c_uint64(x) for x in args])
# ours (same method, before this change)
kernargs = ctypes.create_string_buffer(hdr + len(args) * 8)   # malloc + zero, every launch
self.packer.pack_into(kernargs, hdr, *args)
self.fxn(kernargs)
```

Every CPU kernel in this tree takes `void *args` and reads its pointers back out of that buffer; the
reference passes typed ctypes arguments. At ~900 launches per token that is a malloc per launch.

**Fixed so far:** the buffer is now allocated once per `CPUProgram` and reused. Total CPU
**175.01 -> 173.92 ms/token**, parity `895365e2` unchanged. Worth 1.09 ms of the 6.07 ms host gap;
too small for the ABBA to resolve (0.6%), so the itemiser is the instrument and the wall claim is
deliberately not made.

**Still open:** the rest of the dispatch difference is the ABI itself. Porting the typed-argument
signature means changing `ClangRenderer` and every custom kernel in `extra/rockchip` (`attn.c`,
`scan`, `argmax_native` all use `void *args`), for an estimated 4-5 us/call over ~900 calls. That is
a project, and it is the largest remaining *identified* host item after attention.

## The per-call dispatch overhead: found, removed, and it does not reach the wall

The matched-kernel table pointed at dispatch: `E_8_4` is 8 elements at 8.7 us against their 2.2.
Two candidates were tested by direct measurement.

**Refuted: the argument ABI.** Their `CPUProgram` passes typed ctypes arguments, ours packs a buffer.
A trivial kernel called 200,000 times through both styles:

| dispatch style | ns/call |
| --- | --: |
| packed args buffer (ours) | **694** |
| typed ctypes args (theirs) | 844 |

Typed arguments are **150 ns slower** -- `c_uint64` construction costs more than `pack_into` plus one
ctypes call. The ABI port I had queued as "the largest remaining identified host item" is worth
**-0.135 ms** if done, i.e. nothing. Dropped.

**Confirmed: `cpu_profile` per call.** `CPUProgram.__call__` entered a generator context manager and
built a `ProfileRangeEvent` on *every* launch, then discarded it when `PROFILE` is off. Bypassed when
profiling is disabled:

| | before | after |
| --- | --: | --: |
| total CPU, itemiser | 174.20 ms | **167.96** |
| `E_640_4` | 13.5 us/call | **6.8** (theirs 6.9) |
| `r_640_4` | 13.1 | **6.6** (theirs 3.0) |
| `E_8_4` | 12.4 | **6.0** (theirs 2.2) |
| parity | `895365e2` | **`895365e2`** |

**-6.24 ms of CPU, and no wall movement.** The paired A/B (arm A re-enables `PROFILE`, i.e. the old
path; arm B is the new one):

| arm | median | fast mode |
| --- | --: | --: |
| A profiled (old) | 192.62 | 171.5 |
| B bare (new) | 189.08 | 171.4 |

7 of 12 pairs, both arms bimodal across 171-245 ms, fast modes within 0.1 ms. So the 6.24 ms of
host work is **not on the critical path** -- the third time a CPU-side saving has failed to transfer
here (fills, sampler, this). The per-kernel numbers now match the reference and the wall does not,
which means the wall's 171 ms is set by something the itemiser does not attribute: the device path,
not the host.

**Kept anyway**: it is strictly less work per call and parity is unchanged, so the per-kernel table is
now comparable with theirs. At this capture the gap stood at +17.8; it was closed device-side by the
CBUF bank fix, not by any host change (`single-submit-4096.md`).

## Device, per GEMM shape: where the 104 extra submits are

Both per-token tables, joined on `(n, k)`:

| shape (n,k) | ours calls / ms | theirs calls / ms | delta |
| --- | ---: | ---: | ---: |
| 9216 x 2560 | **64** / 49.78 | **0** | +64 calls |
| 18432 x 2560 | 0 | **32** / 48.29 | -32 calls |
| 2560 x 4096 | 96 / **40.01** | 96 / **33.70** | **+6.31 ms, same calls** |
| 24576 x 2560 | 10 / 20.19 | (24384) 10 / 19.58 | +0.61 |
| 8192 x 2560 | **24** / 16.62 | 0 | +24 calls |
| 4096 x 2560 | **24** / 8.63 | 0 | +24 calls |
| 12352 x 2560 | 0 | **24** / 24.52 | -24 calls |
| 10240 x 2560 | 8 / 6.84 | 8 / 6.76 | +0.08 |
| 2560 x 1024 | 32 / 3.61 | 32 / 3.22 | +0.39 |
| 32 x 2560 | **48** / 1.44 | 0 | +48 calls |
| **total** | **307 / 147.36** | **203 / 136.44** | **+104 calls, +10.92 ms** |

Three findings:

1. **`+6.31 ms` is a same-shape inefficiency.** 96 calls in both trees, `n=2560, k=4096`, ours
   417 us/call against their 351. At 10.49 MB of weights per call that is **25.2 GB/s against
   29.9 GB/s**. This is the single largest device item and it is not a submit-count problem.
2. **`64 -> 32` calls is gate/up fusion.** Their `n=18432` is exactly `2 x 9216`. We already have
   the code: `npu_linear.fuse_linears` fuses gate/up and its own docstring records the blocker --
   *"MEASURED AND REJECTED -- do not call this. With 40 groups fused, prefill went 2,771 -> 3,179 ms
   (+14.7%)"*, because `n=19456` exceeds the 12288 prefill width so the call still splits, and the
   fused weight is packed as one 24576-column tile. At `m == 1` the limit is 24576, so decode would
   get one submit instead of two: **32 fewer submits, ~1.5 ms**. The switch is `if False and ...`.
3. **`8192 + 4096 -> 12352` is the qkv fusion** (12288 padded to 12352): 24 fewer submits, ~0.73 ms,
   same function, same blocker.

Plus `48 x n=32` submits costing 1.44 ms for 48 tiny GEMMs.

**Discarded measurement:** a cores sweep for `n=2560,k=4096` (1/2/3) via `packed_matmul_int8` in a
loop reported 96 ms/call, i.e. the JIT never captured the call and every iteration re-scheduled.
That is M90 again and it says nothing about the device. A cores sweep has to be in-model.

**Blocked on a decision, not on work:**

- enabling gate/up + qkv fusion removes **56 of the 104** extra submits (~2.2 ms) but its own
  recorded cost is **+14.7% prefill**, against a frozen 1,198.87 ms target;
- the `+6.31 ms` same-shape gap points at CBUF/tiling width (`ONPU_INT8_DECODE_NARROW_CBUF` in their
  recipe), and the only CBUF experiment this tree has run (k=9216) wedged the board and rebooted it.

### Attempt on the +6.31 ms same-shape gap: the core split is not it

`n=2560, k=4096`, 96 calls in both trees, ours 417.8 us against their 351. The fused forward
hard-codes `cores=3`, so the first hypothesis was that 2560 is being split badly. A/B **in-model**
(JIT captured, itemiser over 5 warm decode steps, override on `npu_linear.CORES_OVERRIDE[2560]`):

| cores for n=2560 | per call | total |
| --- | --: | --: |
| **3 (shipped)** | **417.8 us** | **40.11 ms** |
| 1 | 965.2 us | 92.65 ms |

Three cores are worth 2.3x and are already in use. The hypothesis is refuted, so the 19% is not the
core split. What is left is the task plan itself (`int8_task_plan`: tasks per submit, CBUF banks,
subcore assignment) -- the recipe area that wedged this board at k=9216, and which I have not
touched.

`npu_linear.CORES_OVERRIDE` is kept: default empty (so every shape uses 3, the shipped value) and it
is the hook an in-model A/B needs, since the fused forward does not expose the argument.

## Reconciling the unattributed 7.8 ms: it is a comparison artefact, not work

| | device | host | copies | sum | wall | outside |
| --- | --: | --: | --: | --: | --: | --: |
| ours | 142.66 | 24.85 | -- | **167.51** | **171.0** | +3.49 |
| theirs | 136.44 | 26.28 | 0.59 | **163.31** | **153.2** | **-10.11** |

Their profiled per-label sum **exceeds their own unprofiled wall by 10.11 ms**. The two numbers come
from different runs of their tree (`--runs 3` unprofiled for 153.2, `--runs 1 --profile` for the
labels), so the 10.11 ms is either instrumentation (5.9 us/call over 1700 calls) or run-to-run
variation -- and either way it means **summing profiled labels from one run and comparing against an
unprofiled wall from another cannot reconcile by construction**.

So the "+7.8 ms unattributed" was my own arithmetic mixing two runs. It is not work. What remains
defensible:

- the wall-to-wall gap at this capture was **+17.8 ms** (both sides measured properly); it is now
  **-1.66 ms** in our favour at 2+5 / 7 steps and **-5.4 ms** at 3+3 / 64 tokens, and both changes are
  device-side;
- the per-shape device table gives **+10.92 ms** (same-instrument deltas, one run per side);
- the host comparison is **at or slightly better than theirs, with an unknown bias**: our 24.85 ms
  has no instrumentation, their 26.28 ms is a profiled run. The honest statement is that the host is
  no longer the gap, not that it is proven equal.

## No software tiling knob is left for n=2560

| knob | value | effect at columns=2560 |
| --- | --- | --- |
| `TILE` | 24576 | 1 piece (2560 < 24576) |
| `width` (m==1 rule) | 24576 | 1 submit (no width split) |
| `cores` | 3 | `_matmul_parts` = (0,864),(864,864),(1728,832) |

`n=2560, k=4096` already runs as **one submit, three tasks, three cores**, with a 864/864/832 split.
The A/B the last turn asked for (TILE / the 24576 width choice) therefore has **nothing to vary**:
any setting reproduces the same single call. The remaining 19% against their 351 us/call is inside
`int8_task_plan` -- tasks, banks, subcore assignment -- not in the Python tiling.

## Landed: ssm_alpha + ssm_beta fused (48 submits -> 24), and why balancing the 2560 split cannot help

`ssm_alpha` and `ssm_beta` are both `Linear(dim, num_v_heads=32)` on the same `x`, 2 submits per
GDN layer. Fusing them to one `n=64` GEMM (24 GDN blocks, so 48 -> 24 submits/token):

| | before | after |
| --- | --: | --: |
| `rockchip_linear_1_32_2560` | 48 calls, **1.47 ms** | **gone** |
| `rockchip_linear_1_64_2560` | -- | 24 calls, **0.98 ms** |
| total CPU, itemiser | 167.54 ms | **167.19** |
| parity | `895365e2` | **`895365e2`** |
| prefill spot-check (`bench_llm` TTFT, same config) | 4251.8 ms | **4243.8** |

Unlike gate/up this cannot push prefill over a tiling boundary: `n=64` against a 12288 prefill width.

**The bug that made the first attempt silent:** the model's projections are
`tinygrad.llm.kernels.amd.Linear`, a **subclass** of `nn.Linear`, so `type(x) is nn.Linear` matched
nothing and `fuse_linears` fused 0 of 24 blocks while reporting success. `isinstance` fixed it.
Measured the hard way: the itemiser still showed 48 x `n=32` after the rule was added.

**Balance 864/864/832 -> 864/864/864: not tested, because it cannot help.** `_matmul_parts(1, 2560,
4096, 3)` returns `(0,864), (864,864), (1728,832)`. Per-call time is set by the **largest** part,
which is already 864; padding `n` to 2592 raises the smallest part to 864 and adds 1.25% of work
without touching the critical part. Reporting it as an untested hypothesis with that arithmetic is
more useful than a run that can only come back neutral.

### attn_qkv + attn_gate fused to 12288: decode wins, prefill spot-check loses, reverted

`attn_qkv` (4096) + `attn_gate` (8192) = **12288**, exactly the prefill width limit -- the case the
`fuse_linears` docstring's objection does *not* cover (gate/up is 19456, over the limit). Their tree
runs the same pair as one 12352-wide GEMM.

| | before | after |
| --- | --: | --: |
| `8192x2560` | 24 calls, 16.62 ms | -- |
| `4096x2560` | 24 calls, 8.87 ms | -- |
| `12288x2560` | -- | 24 calls, **24.86 ms** |
| submits/token | 283 | **259** |
| total CPU | 167.19 ms | **166.48** |
| parity | `895365e2` | **`895365e2`** |
| prefill TTFT spot-check | 4243.8 ms | **4336 ms (+2.2%)** |

The decode side is exactly what the per-shape table predicted (-0.71 ms, 24 fewer submits, 1.6%
off their 24.52 ms for the same shape), and parity held.

**Settled by measurement, and rejected.** `prefill_ab.py` runs prefill in the *native* configuration
-- the one whose 1,198.87 ms target is frozen -- with the flag flipped per process, in ABBA order:

| arm | stabilized trials (ms) | median |
| --- | --- | --: |
| off | 1180.4, 1179.8 | **1180.4** |
| on | 1361.3, 1342.1 | **1361.3** |
| on | 1456.2, 1457.9 | 1457.9 |
| off | 1186.9, 1189.5 | **1189.5** |

**+15% to +22% prefill** against -0.71 ms of decode, consistent across both orders and one thermal
band (73-75 C). `fused_groups` goes 32 -> 56, so the arm demonstrably ran. That is the same verdict
the gate/up docstring recorded at 19456 (+14.7%): a wider GEMM costs prefill more than the submit it
saves, even at 12288, which is exactly the width limit.

**The measurement error worth keeping:** my earlier spot-check was a `bench_llm --warmups 1 --runs 1`
run and reported +2.2%, understating a +15-22% regression by an order of magnitude -- because that
script's prefill (4.2 s) is a different, CPU-dominated configuration from the frozen one (1.18 s).
Measuring the right thing in the wrong configuration gave a number that was both precise and
irrelevant. `FUSE_QKV_GATE` stays False and the rule stays in the tree behind it.

**Also at the resolution limit:** the shipped alpha/beta fusion measured 167.54 -> 167.19 when it
landed and 167.64 on a later run of the same code, so its *total* effect (~0.35 ms) is inside the
itemiser's run-to-run spread (~0.45 ms). Its structural effect is solid -- 48 x `n=32` (1.47 ms) is
now 24 x `n=64` (0.96 ms) and 24 submits are gone.

## The CBUF experiment was withdrawn on a false premise: the register program was not already theirs

The +6.31 ms same-shape gap on `m=1, n=2560, k=4096` was the right target, and this section reached
the wrong conclusion about it by reading the reference's **source branch** without evaluating it at
our **part width**.

Both trees carry the same formula on the same parts:

```python
groups = ceildiv(k,512)                                   # 8 at k=4096
banks  = max(0x1b, 177-15*(groups-1)-15*groups*(ceildiv(m,64)-1))
if m==1 and k==4096 and (n==512 or n>=1024 or n in NARROW_DECODE_WIDTHS and getenv('ONPU_INT8_DECODE_NARROW_CBUF',0)):
  banks = 0xb1
```

2560 splits into `864/864/832` in **both** trees, so `n==512 or n>=1024` fires for neither: the
`n` in the body is the **part** width, not the Linear's. The reference reached `0xb1` through the
third clause, with 832 and 864 in `NARROW_DECODE_WIDTHS` and `ONPU_INT8_DECODE_NARROW_CBUF=1`
exported in its `run.sh`; our port had kept only the first clause. The statement below that "their
extra clause is unreachable for `n=2560` because `n>=1024` already matches" tested the Linear's width
against a branch that receives the part's width — the exact error M163 records.

The register diff in this section compared the two **formulas** and read them as equal; it did not
evaluate our emitted value per part, which was `0x48`. What the source comparison did establish
still stands — task encoding, subcore expression, K padding and core split are identical — but the
`+6.31 ms` was in the register program after all: restoring the clause takes the submit from 397.8 to
**340.2 us**, and the row from +4.90 ms to a reference-beating device total of 135.9 against 137.1
(`single-submit-4096.md`). No board-wedge risk was bought: the arm is bitwise identical.

That is the lesson for the rest of this file: a source diff of a register recipe is only evidence
when the comparison is the **emitted register value per call**, not the branch text.

## Task encoding and padding are also identical: what is left of the +6.31 ms

The 1-task-with-3-subcores hypothesis is refuted as well. Their encoder
(`runtime/ops_rockchip.py:222`) is the same expression as ours, character for character:

```python
self.subcores = ((0,self.tasks),) if active_cores==1 else (
  (0,0),(0,0),*((i*(self.tasks//3),self.tasks//3) for i in range(3)))
```

So they also emit N tasks with one subcore each -- not one task with three subcores. And the K
padding matches: their `padded_depth(4096)` returns 4096, ours `_int8_padded_depth(4096)` returns
4096, so neither tree pads this depth.

Everything structural that can be read has now been compared for `m=1, n=2560, k=4096`:

| aspect | ours vs theirs |
| --- | --- |
| emitted int8 registers (CNA/DPU/CORE) | **21 of 31 identical, 0 differing** |
| `CBUF_CON0` | **not equal** — ours `0x48`, theirs `0xb1`; this is the gap |
| task encoding / subcore expression | identical source |
| K padding at 4096 | 4096 both |
| core split | 3 parts (864/864/832) both use `_matmul_parts` |

**The remaining candidate, and it is a hypothesis:** their per-token cost may be lower because their
decode loop runs four tokens inside one C function, so the next token's weight DMA can overlap the
current token's compute. 10.5 MB streams from DRAM per call; four calls in a loop can pipeline the
stream, four calls issued from Python cannot, because each one waits for its own submit. That would
explain an 18% per-call advantage with byte-identical registers -- and it is the same
`CPU_TOKEN_INPUTS` / `DecodeLoop` mechanism already listed as a structural gap, not a kernel.

It is labelled a hypothesis because it cannot be tested without building the token loop, and every
cheaper explanation has now been measured and eliminated.

## Pipelining refuted: their per-call time is 345 us with or without cross-token overlap

The last hypothesis was that their `DecodeLoop` hides the next token's weight DMA behind the current
token's compute, which would make `m=1` GEMMs look faster than ours without any device difference.
Tested by running their worker with a **1-token decode request** (`--tokens 1`), so the C loop cannot
overlap tokens, and reading the same kernel from the profile:

| run | blocks | per-call, `rockchip_int8_1_2560_4096` |
| --- | --: | --- |
| 4-token loop (earlier profile) | 9 | 345, 345, 345, 346, 345, 346, 345, 345, 345 us |
| **1-token loop** (`--tokens 1`) | 9 | 346, 345, 345, 345, 345, 345, 345, 345, 346 us |
| ours (itemiser, 96 calls) | -- | **417.8 us** |

**345 us in both cases, to the microsecond.** Removing cross-token overlap changes nothing, so the
gap is a genuine device difference, not a measurement artefact:

- theirs: 345 us for 10.49 MB of weights = **30.4 GB/s**
- ours: 417.8 us including ~9.4 us of in-call quantise/sync/dequantise = **408 us** device = **25.7 GB/s**
- **+63 us per call, 18%, and 96 calls is +6.0 ms** -- the bulk of the +6.31 ms row.

The candidate this section named — `ONPU_NPU_DOMAINS=3` with `ONPU_NPU_DOMAIN_BYTES=3221225472`,
different DMA address topology for the same stream — is refuted by hypothesis 7 below (417.8 vs
419.8 us, no effect). The 18% was the CBUF bank field.

## The same-shape gap: six hypotheses refuted, and the seventh was the dropped CBUF clause

`m=1, n=2560, k=4096` is the one row where both trees run the same number of calls (96) and we were
slower: 417.8 us against their 345 (25.2 vs 30.4 GB/s, 90% of this board's 33.79 GB/s ceiling).
Hypothesis 3 below was recorded as refuted because the comparison read the **branch text** of both
trees. It cited only the `n==512 or n>=1024` clause and never evaluated it at the part width the body
actually receives (`864/864/832`), so it did not see that the reference's third clause — `n in
NARROW_DECODE_WIDTHS and getenv('ONPU_INT8_DECODE_NARROW_CBUF')`, with the flag exported — was
missing from our port. Our tree emitted `0x48`; the reference emitted `0xb1`. That was the gap.

| # | hypothesis | test | result |
| --: | --- | --- | --- |
| 1 | core split | in-model `cores=1` vs `3` | 965 vs 417.8 us -- 3 is optimal |
| 2 | argument ABI | 200k calls, packed buffer vs typed args | typed is **150 ns slower** |
| 3 | CBUF register value | **re-tested on the emitted value per part** | ours `0x48`, theirs `0xb1` -- **this was the gap**; `0xb1` measures **340.2 us** |
| 4 | task encoding / subcores | source diff | identical expression, character for character |
| 5 | K padding | `padded_depth(4096)` both | 4096 both |
| 6 | cross-token pipelining | their worker with a **1-token** loop | 345 us, unchanged |
| 7 | IOMMU domain layout | `DOMAIN_BUDGET` 3 GiB (2 domains) vs 1.4 GB (3 domains) | 417.8 vs **419.8 us** -- no effect |

Also checked and equal: our own k=2560 rows reach **30.3-31.2 GB/s** on the same board, so the
hardware and our harness can do it.

**Resolved, not left unexplained.** The row is **340.2 us** with the CBUF field restored, bitwise
identical (`max|diff| 0.0`), and the decode total is **135.9 ms** device against the reference's
137.1. The previously recorded "honest bound" — "+17.8 ms total = +6.0 this row + +3.7 from GEMMs we
still split, and reaching 153.2 needs a mechanism none of the above identifies" — was wrong on the
first term and is withdrawn; the fused GEMM rows that were "still split" measure at parity or better
in `decomposition-inmodel.md`. The target is met at 151.789 (2+5, 7 steps) and 151.91 (3+3).

## The residual is closed: 83.4% device, 18.2% CPU, and the wall sums

Every earlier decomposition inferred device time from a kernel dump produced by a different
protocol, which is why ~8 ms never reconciled. `reconcile_wall.py` measures the three quantities on
the **same steps**: wall (`perf_counter`), all CPU work (`thread_time_ns`, which covers every
dispatch path), and device wait from the driver's own `npu.submit_seconds`.

| step | wall ms | thread CPU ms | device ms |
| --: | --: | --: | --: |
| 1 | 180.0 | 40.2 | 142.7 |
| 2 | 217.6 | 77.8 | 143.3 |
| 3 | 192.3 | 52.5 | 142.4 |
| 4 | 170.7 | 31.1 | 142.3 |
| 5 | 170.4 | 30.8 | 142.2 |
| 6 | 170.5 | 30.8 | 142.3 |
| 7 | 170.8 | 31.1 | 142.4 |
| 8 | 170.4 | 30.8 | 142.3 |

Steps 1-3 are capture transients; 4-8 are the steady state:

| component | ms | share |
| --- | --: | --: |
| device wait (`submit_seconds`) | 142.34 | **83.4%** |
| thread CPU (all kernels + python) | 31.11 | **18.2%** |
| residual (syncs/copies/alloc, negative = clock overlap) | -2.69 | -1.6% |
| **wall** | **170.76** | |

**Correction to the two-sided table.** Our host CPU is **31.1 ms**, not the 24.85 derived from
`itemiser total - device`: the itemiser wraps `CPUProgram.__call__`, and the fused Linear binds its
CALL uop directly (`npu_linear.py:712`, `self.program.call(...)`) so its in-call quantise and
dequantise are counted, but **~6 ms of executor/Python work per token is not**. That is the
difference the "unattributed" 7-8 ms was made of: not device, not mystery work, just CPU the
itemiser cannot see.

**First attempt failed instructively:** a class hook on `CPUProgram.__call__` measured 0.00 ms for the
fused Linears, because that path never enters it. The thread clock was the right instrument.

### What this settles about the objective

Device is **83.4%** of this wall, so the target could only be reached device-side — and it was, but
not by removing 17.6 ms of device time: **one register field** took the `2560x4096` submit from 397.8
to 340.2 us, worth 5.45 ms at the wall, and the device total from 141.5 to **135.9**, which is 1.2 ms
*better* than the reference's 137.1. The host was never the constraint (residual 15.89 against 16.34).

The "remaining device work is the +6.0 ms same-shape row and the +3.7 ms of split GEMMs" reading is
superseded: the +6.0 was the CBUF field, and the "split GEMMs" rows measure at parity or better in
`decomposition-inmodel.md`. Closing the gap did not require taking 12% off total device time; it took
57.6 us off each of the 96 submits of one row that was running a bank configuration the reference
never ran.

## The slow shape is 35% above the DMA floor, and the excess scales with k

Separating bandwidth from per-call overhead using this board's 33.79 GB/s LPDDR ceiling
(2112 MHz x 8 bytes x 2):

| shape (n,k) | MB | floor us | ours us, `0x48` | our GB/s, `0x48` | above floor, `0x48` |
| --- | --: | --: | --: | --: | --: |
| 24576x2560 | 62.91 | 1862 | 2019 | 31.2 | **8%** |
| 10240x2560 | 26.21 | 776 | 862 | 30.4 | 11% |
| 9216x2560 | 23.59 | 698 | 779 | 30.3 | 12% |
| 8192x2560 | 20.97 | 621 | 692 | 30.3 | 12% |
| **2560x4096**, per submit | 3.50 | 103 | **402** (now **340.2**) | **8.7** | **290%** |
| 2560x4096, per GEMM (isolation, one call = 2560 cols) | 10.49 | 310 | 408 (now ~345) | 25.7 | 32% |
| 4096x2560 | 10.49 | 310 | 370 | 28.4 | 19% |
| 2560x2560 | 6.55 | 194 | 240 | 27.3 | 24% |
| 2560x1024 | 2.62 | 78 | 113 | 23.2 | 46% |

The `2560x4096` rows are the **`0x48` configuration** and are kept as the record of the slowdown the
investigation chased. With the CBUF field restored they measure **340.2 us per submit**, which is
below the reference's 352.3 us mean for the same row (`decomposition-inmodel.md`) and at the top of
this table's efficiency range.

**Unit warning, corrected:** every other row in this table is per *whole GEMM*; the `2560x4096` row is
per **submit**, and each GEMM is three of them (864/864/832 columns). Dividing the whole 10.49 MB by
one submit's 402 us is what produced the old "25.1 GB/s / 35%" figure — the same whole-vs-part error
recorded as M107. The per-GEMM line above (25.7 GB/s, from one isolated call covering all 2560
columns) is the comparable one, and the in-model submit count for this shape is still disputed
(96 submits for 32 GEMMs per the capture, ~1 per Linear per the driver count).

The excess over theirs, as overhead:

| shape | ours - floor | theirs - floor | delta |
| --- | --: | --: | --: |
| 2560x4096 (per GEMM, isolation, `0x48`) | 98 us | 35 us | **+63 us — resolved, it was the bank field** |
| 2560x1024 | 35 us | 23 us | **+12 us** |

The k-scaling inference that stood here ("~1.1 us per k-block over `ceildiv(k,64)=64` blocks") was
derived from the withdrawn whole-vs-part arithmetic and is **withdrawn**; it has not been re-derived
on per-submit time.

The "+63 us, k-block stall" target this section pointed at a driver trace for was not a driver effect:
it was the missing CBUF narrow-width clause (`single-submit-4096.md`). No driver trace was needed.

## Raw vs fused call path, measured: the fused wrapper is worth 84 ms, and it cannot be replaced

The open question was whether the +73 us/call on `2560x4096` sits in the fused C wrapper (quantise,
payload, skip handling) or in the device submit. The obvious A/B is the raw `packed_matmul_int8` path
against `packed_matmul_int8_fused`, in-model, same weights, same steps.

`npu_linear.FUSED_CALL` was added to route `NPULinear` through the raw API and the arms were run
ABBA in one process:

| arm | decode wall |
| --- | --: |
| fused (shipped) | **171.2 ms** |
| raw `packed_matmul_int8` | **255.7 ms** |

Two results, one of them decisive:

1. **The raw path is 84 ms worse and cannot run prefill at all** -- `_int8_matmul_body` rejects
   `m=128` (`ValueError: Unsupported Rockchip INT8 matmul geometry (128, 1376, 2560)`), so it could
   never be the shipped path. The fused wrapper is not a cost to be removed; it is worth 84 ms.
2. **The per-call attribution still failed**, and for the same reason as `reconcile_wall.py`'s first
   attempt: the fused plan binds its CALL uop directly and `replay_c` calls the compiled entry
   through a function pointer, so a `CPUProgram.__call__` hook observes neither arm. The wall is
   reliable; the per-name split is not.

So the +73 us is *not* explained by the call form, and this instrument cannot split the remaining
candidates. That closes the last in-tree avenue that the step named: localisation now needs the
driver, which needs root.

## The per-shape numbers are per TASK, and that is fine: the tasks run in parallel

`shape_device_ab.py` measures one fused GEMM in isolation, JIT-captured, from `npu.submit_seconds`:

| shape | MB | submits/call | us/call | GB/s | above floor |
| --- | --: | --: | --: | --: | --: |
| 2560x1024 | 2.62 | 1 | 102 | 25.6 | 32% |
| 2560x2048 | 5.24 | 1 | 183 | 28.6 | 18% |
| 2560x3072 | 7.86 | 1 | 266 | 29.5 | 14% |
| **2560x4096** | 10.49 | 1 | **402** | **26.1** | 30% |
| 9216x2560 | 23.59 | 1 | 762 | 31.0 | 9% |

Counting calls in one decode token: **32** `NPULinear` calls with shape `n=2560, k=4096`
(`ssm_out` x24, `attn_output` x8), against **96** manifest entries. So the manifest's `calls` column
counts **tasks** -- the three `_matmul_parts` slices 864/864/832 -- not GEMMs. (The table above is
the `0x48` state; the same GEMM now measures **340.2 us** per submit at `0xb1`.)

**That does not make the row 3x slower, because the three tasks run in parallel on three cores.**
Summing them triple-counts: the row total of 40.08 ms over 96 entries is 418 us per task, and one
task *is* the GEMM's wall. Isolation agrees: **402 us** for the whole GEMM. An earlier version of
this section divided the row total by 32 GEMMs, got 1253 us, and concluded a 3.1x model-context
penalty; that was a summation error, now retracted.

So the comparison, restated with its unit: **one submit of 864 columns takes 402 us here and 354 us
there (8.7 against 9.9 GB/s of the 3.5 MB it moves); one whole GEMM in isolation takes 408 us (25.7
GB/s).** `hw_elapse_time` shows the ioctl adds 0.7% on top of NPU-busy, so the difference is inside
NPU execution, not the submit path. What is *not* settled is the in-model submit count for this
shape (96 per token per the capture versus ~1 per Linear per the driver).

### Why the width lever cannot be applied here

The sweep showed wider calls are more efficient at the same k:

| shape | MB | us/call | GB/s | above floor |
| --- | --: | --: | --: | --: |
| 2560x4096 | 10.49 | 405 | 25.9 | 30% |
| 5120x4096 | 20.97 | 674 | 31.1 | 9% |
| 7680x4096 | 31.46 | 1004 | 31.3 | 8% |
| 10240x4096 | 41.94 | 1320 | 31.8 | 6% |

Fusing two `n=2560` GEMMs into one `n=5120` would save ~136 us per pair, but **there is no pair to
fuse**: the 32 Linears of this shape are one per block (`ssm_out` in each GDN block, `attn_output` in
each attention block) and none of them shares an input. The lever exists but the model cannot use it.

The residual on this row is therefore intrinsic to our GEMM at this width: overhead above the DMA
floor is 53-95 us across the width sweep against **35 us** for theirs, and at `n=2560` there is no
wider call available to amortise it.

## "Fewer, larger submits": yes at m=1, no at m=128 -- measured on the same weight

The reference does issue fewer, wider GEMMs (18432, 12352 against our 9216x2 and 8192+4096), so the
obvious question is whether we can do the same. Measured directly, one packed 12288-wide weight, both
call shapes, no model:

| regime | one 12288-wide call | split 4096 + 8192 | verdict |
| --- | --: | --: | --- |
| **m=128** (prefill) | **3461 us**, 1 submit | **3038 us**, 2 submits | wider is **14% slower** |
| **m=1** (decode) | 12288-wide fusion in-model | two calls | wider is **0.71 ms faster** (`167.19 -> 166.48`) |

So the prefill regression is **the GEMM, not the slicing** -- the same weight, same bytes, one submit
instead of two, and it is 14% slower. That matches the +15-22% the ABBA measured across four runs and
replaces an earlier hypothesis that the 128x12288 slice was responsible.

The asymmetry is the point: at `m=1` the per-submit width limit is 24576 and a wide call amortises the
fixed per-call cost (the width sweep: 25.9 GB/s at n=2560, 31.1 at n=5120, 31.8 at n=10240). At
`m=128` the limit is 12288 and a call at exactly that width packs worse than two calls inside it.

**Consequence:** "fewer, larger submits" is available only as a decode-only behaviour -- one wide call
when `rows == 1`, the split calls when `rows > 1`, on the same packed weight via `column_offset`. That
is implementable, and it is worth **0.71 ms of decode (0.4%)**. It is not worth restructuring the
forward for.
