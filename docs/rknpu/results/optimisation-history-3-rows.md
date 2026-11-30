# What the reference's own history says about the three unfinished rows

Recovered from `~/oNPU/benchmark.md` and the cohort artifacts. This is the *method* record: the per-component costs the
reference measured and the changes it made to reach the published cells. It is the answer to "how did they get there",
which survives even though the epoch's source does not.

## tinyllama: a placement list, not a kernel

```
The app reuses existing static first-chunk capture, packed embedding, native scalar generation,
exact activation scaling, shared FFN upload and decode event waits.
entry: scalar true | decode_wait true | embedding true | profile tinyllama-1.1b-context512
```

| mechanism | in our RK3588 path |
| --- | --- |
| packed embedding | yes (`embedding_native.py`) |
| native scalar generation | no |
| **decode event waits** | **no** - every submit here is a blocking ioctl |
| **async IRQ wake** | **no** |
| static first-chunk capture | no |
| shared FFN upload | no |

And the cell itself is a **selected median over 20 requests** (13/20 above reference) with the record stating
"qualification/consistency remain open" - so the -1.1% is not a tight deficit.

## gemma4-e2b: the prefill gap has a named component and a named fix

The reference profiled its own native prefill at 128/64, context 512, per request:

| component | ms/request |
| --- | --: |
| **GELU** | **210.96** |
| CPU attention | 132.94 |
| quantization | 118.47 |
| 12288x1536 NPU projection family | 187.49 |

and recorded the lever:

> Persistent-worker reuse alone saves 2-5% in CPU components. Combining it with the existing **guarded exact exp2
> shortcut** passes 40 bit-exact cases and reduces full 128-row ordinary-RAM GELU from 1.112 -> 0.663 ms (depth 6144) and
> 2.183 -> 1.331 ms (depth 12288), about **39-40%**.

Our gap is **60.4 ms** of prefill (539.5 vs 479.1). 39-40% of a 210.96 ms GELU component is **~82-84 ms** - larger than the
whole gap. **But that shortcut already exists in this tree** (`M479`): `extra/rockchip/gelu_native.py` is wired at `model.py:127`
behind `_gelu_ok(ffn_activation == "gelu_tanh" and fused layout)`, and its docstring records the same measurement -
"bitwise ... 0/786432 differ ... 2.34x faster per element; the two-buffer layout is already 3.4x faster than that one".
So the reference's 210.96 ms predates the change that is already shipped here, and the ~82 ms may already be banked.

**Measured, and the lever is retired.** `prefill_sites.py` on gemma4-e2b, our tree:

| site | ms | calls | us/call | % prefill |
| --- | --: | --: | --: | --: |
| `linear_128_12288_1536` (NPU projection family) | 175.76 | 55 | 3195.6 | 33.4% |
| `linear_64_1536_4096` | 103.17 | 82 | 1258.2 | 19.6% |
| `attn_128_512` | 57.07 | 35 | 1630.6 | 10.8% |
| `E_524288_3` | 30.46 | 20 | 1523.2 | 5.8% |
| **`rockchip_gelu_128_6144`** | **17.41** | 15 | 1160.9 | **3.3%** |

GELU is **17.41 ms here against the reference's 210.96 ms** - the exp2 shortcut is already doing its work, so removing GELU
entirely would gain 17.4 ms against a **60.4 ms** gap. The lever cannot close the row and is retired.

The same table names the real components: the NPU projection family at 175.76 ms (the reference measured 187.49 for the same
family, so we are already slightly ahead there), and `attn_128_512` at 57.07 ms, which is 94% of the whole gap and is the
only host-side item of that size.

That makes the immediate step a **measurement, not an implementation**: run `prefill_sites.py` on gemma4-e2b and read what
GELU actually costs in our prefill. If it is small, this lever is spent and the gemma4 gap lies elsewhere (its CPU attention
of 132.94 ms/request, or quantisation at 118.47); if it is still large, the gate is not taking the path we think.

## deepseekocr-3b: the cost is the experts, not attention or argmax

> DeepSeekOCR spends **19.63 s in expert gate/up matmuls** and **13.17 s in expert down matmuls** - **98.8%** of its
> recorded native prefill time. Those expert matmuls also account for **87.2%** of native decode time.

So the row's optimisation is the grouped expert matmuls (prefill and decode), not the argmax kernel that the crash
instrument last printed. The crash and the performance lever are in different places, which is worth keeping separate.

## What this changes

| row | what I had | what the history says |
| --- | --- | --- |
| tinyllama | "unreproducible epoch, -1.1%" | method = event waits / captures / shared FFN upload; cell is a selected median |
| gemma4-e2b | "60.4 ms gap, attention at 46% of fp32 peak" | **GELU 210.96 ms** with a bit-exact exp2 shortcut worth 39-40% (~82 ms) |
| deepseekocr-3b | "argmax segfault, unverified" | **98.8% of prefill / 87.2% of decode is grouped expert matmuls** |

None of the three needs a new theory. Each has a named component, a measured size, and - for gemma4 - a documented fix.

### gemma4: the prefill attention is confirmed exposed (measured)

| arm | TTFT ms | decode tok/s |
| --- | --: | --: |
| base | 5326.11 | 11.40 |
| `noattn8` (prefill attention skipped) | 5274.23 | 11.72 |
| **delta** | **51.88** | +2.8% |

51.88 ms is 91% of the site counter's 57.07 ms and **86% of the 60.4 ms gap** - so `attn_headgroup8` at
`(H=16, KVH=4, D=256)` with m=128 is the gemma4 lever, validated by ablation rather than assumed from the site table.
The absolute TTFT is a cold first trial (compile included); the delta is the measurement.

## Caveat that governs both remaining rows: the profiles are diagnostic cohorts, not the cells

Summing the reference's own recorded components for gemma4:

```
GELU 210.96 + CPU attention 132.94 + quantisation 118.47 + NPU projections 187.49 = 649.86 ms
published prefill cell = 479.08 ms      our prefill = 539.5 ms
```

The profile is **larger than the cell it is supposed to explain**, and the artifact says why: *"These are instrumented
diagnostic costs; selected performance rows remain unchanged."* For DeepSeekOCR the same sentence appears in the same
shape: *"one-request diagnostic kernel timings after three full warmups, not new throughput rows."*

So the history supplies the **shape** of the work (experts dominate DeepSeekOCR; CPU components dominate gemma4's diagnostic),
but it must not be used as a budget for the published cells - its totals contradict them. The only valid budget is a
measurement of our own tree against our own certified cell, which is why `prefill_sites.py` (GELU 17.41) and the `noattn8`
ablation (51.88 ms) supersede the reference's 210.96 / 132.94 for this purpose.

## gemma4: the reference's decision log (accepted and rejected levers)

| lever | measured | verdict |
| --- | --- | --- |
| packed embedding lookup | 128-row CPU **12.38 -> 0.74 ms**, TTFT **-13.08%** | accepted |
| public row preparation | TTFT **-7.47% / -11.25%** in two pairs | accepted |
| **SDK prefill selection, 55 projections** | TTFT **1075.97 -> 997.53 ms (-7.29%)** | accepted |
| explicit-scale GQA (K/V reused across query heads) | isolated 128-row **slower** (2.027 ms) | rejected |
| broader FFN fusion | 1.88% slower in-model | rejected |
| GPU INT8 head (245760x1536) | 31.56 ms vs NPU ~13 ms | rejected |

**The third entry maps onto our largest site.** `prefill_sites` on our tree shows exactly **55 calls** of
`rockchip_linear_128_12288_1536` at **175.76 ms (33.4% of prefill)**. A 7.29% TTFT gain on 539.5 ms is **~39 ms** - most of
the 60.4 ms gap - and it is a *selection* change (which prefill path the 55 projections take), not a new kernel.

**The fourth entry is a warning about our own result.** The reference tested K/V reuse across query heads at gemma4's score
scale and rejected it as slower in isolation, while our `nh == 4` hoist measured 1.23x and bitwise. The same idea has
opposite verdicts on the two implementations, which is the argument for measuring per row rather than porting verdicts.

## deepseekocr: the grouped-INT8 trade, and why it was rejected (from the record)

The lever for the expert matmuls (98.8% of native prefill, 87.2% of decode) is a grouped INT8 path, and the record has a
complete verdict for that shape on MiniCPM3's MLA:

| variant | TTFT ms | prefill proxy | decode | gate |
| --- | --: | --: | --: | --- |
| matched CPU-MLA control | 12049.75 | 10.62 | 3.97 | reference |
| **grouped INT8 candidate** | **6450.59** | **19.84** | **4.81** | **failed; rejected for promotion** |

> 1.87x faster in prefill and 1.21x faster in decode ... but fails two unchanged local limits: relative RMS logit error
> **0.16412 against a 0.01 limit**, and mean probability total variation **0.06455 against a 0.02 limit**. The sampled
> perplexity ratio is 0.96179 and passes its 1.02 limit; **this does not override the failed limits**. Argmax agreement
> 96.875%.

Two things follow for dsocr:

1. The **speedup is real and large** (1.87x prefill) - the lever exists.
2. The **gate is the hard part**, and it is not the PPL ratio we have been using: a *passing* PPL ratio (0.96179) did not
   rescue a failed relative-RMS logit limit. So dsocr's expert work must be gated on logits (relative RMS <= 0.01), not on
   PPL alone - a stricter bar than the qk-norm fusion needed.

### The gemma4 "SDK prefill selection" is a layout, not a switch (checked)

`grep -i sdk` over `extra/rockchip/npu_linear.py` and `tinygrad/llm/model.py` returns **nothing** - no `SDK_PREFILL`, no
`sdk_prefill`, no per-shape selector. All 55 calls of `rockchip_linear_128_12288_1536` take our ported INT8 path and there is
no second path to select.

The reference's own numbers rule out the vendor runtime as the meaning: its int8 API is **2.7x slower** than our fused task
for the same matmul (0.79 vs 0.29 ms device, M413). Its log describes the lever as an *"SDK-derived INT8 prefill layout ...
measured as a complete projection pipeline ... its 64/3072/2048 case is 9.7% faster than the current control"* - a **packing
and layout**, not a switch.

So the -7.29% is not available by flipping a selector; it is a new prefill layout for the projection family, which is an
implementation with its own bitwise gate. That reclassifies the cheapest gemma4 lever from "selection" to "build", and the
first step is therefore to read what the SDK layout does differently from ours at `(m=128, n=12288, k=1536)`, not to look
for a flag.

### Where the gemma4 SDK prefill layout actually lives (portable, unlike tinyllama's epoch)

Not lost. It is in the reference's patch tree:

```
~/oNPU/patches/tg-exp-stream-minicpm3-20261110/tinygrad/llm/kernels/rockchip_norm_quant.py:144
    def try_quantize(x, padded, *, sdk_prefill: bool = False)
~/oNPU/patches/.../tinygrad/llm/kernels/rockchip_gelu_ffn.py:721-741
    sdk = (self.activation == 'gelu_tanh' and getattr(self,'sdk_prefill',False)
           and bool(getenv('ONPU_INT8_SDK_PREFILL', 0)))
    payload, scale = quantize(joint.scaled_input(part), k, sdk_prefill=sdk)
    raw.append(raw_int8_matmul(payload, weight, rows, count, column, sdk_prefill=sdk))
```

So "SDK prefill selection" is an **activation quantisation/packing variant** threaded through `try_quantize` and
`raw_int8_matmul`, switched by `ONPU_INT8_SDK_PREFILL`. The matmul is the same; the packed layout and scale arrangement
differ, which is why the reference measured it as a complete pipeline (quantise, transfer, NPU, dequantise).

Porting it means: read what `sdk_prefill` changes in `try_quantize` and in the task layout built by `raw_int8_matmul`, then
reproduce that packing in `npu_linear`'s prefill path for `(m=128, n=12288, k=1536)` and gate bitwise. This is a build of a
few hundred lines, not a flag - but it is a build whose source exists, which is the first time that has been true for a
remaining lever.

### The SDK prefill packing is one index expression (read from the patch)

`rockchip_norm_quant.py:52`, inside the generated quantise kernel:

```c
index = ((c+j)/16*rows + first+r)*16 + (c+j)%16     // sdk
      : (first+r)*padded + c+j                       // non-sdk (ours)
```

Our quantiser writes the int8 activation **row-major** `(rows, padded)`. The SDK path writes it **16-block transposed** as
`(k/16, rows, 16)`: sixteen consecutive k-values contiguous, then the next row, then the next 16-block. That is the device's
native lhs order - this tree's matmul reads lhs as `(m,k) -> (k/8, m, 8)` - so the SDK quantiser emits the activation already
in submit-ready layout and the matmul needs no re-pack, which is where the 7-9% comes from.

Porting it therefore reduces to: in `npu_linear`'s prefill quantise (`qz_row_n`), emit `(k/16, rows, 16)` instead of
`(rows, padded)`, and point the prefill task's lhs descriptor at that layout. It is a packing change in one kernel plus the
descriptor, not a new matmul, and it is bitwise in the sense that the integer payload and scales are unchanged - only their
order in memory differs, so the gate is "same bytes, permuted" plus a logits check on the shipped model.

### What the port actually touches (read our quantiser)

`npu_linear.py:511` `qz_row_n(const float *xr, int depth, int k, signed char *o, float *scale_out, ...)` is
**per-row**: it writes `o[i]` for one row and emits a single scalar scale, and prefill calls it once per row (128 times at
m=128). The SDK index `((c+j)/16*rows + r)*16 + (c+j)%16` interleaves across rows, so it cannot be produced inside the
current function.

Three changes, all local:

| piece | change |
| --- | --- |
| `qz_row_n` signature | add `int r, int rows` (or bake `rows` at codegen; `r` per call) |
| store | `o[i] = q` -> `o[((i/16)*rows + r)*16 + i%16] = q` |
| prefill lhs descriptor | `(rows, padded)` -> `(k/16, rows, 16)` |

The scales are untouched (one per row either way). Gate: the payload must be the **same multiset of bytes, permuted**, so
compare the sorted byte arrays on a fixed activation, then a logits check on the shipped model, then the certified 3+3.

Note the cost of getting this wrong is a wedged NPU submit, not a slow row - the lhs descriptor and the packing must change
together, which is why this is not a one-line edit.

### The two lever names the patch index surfaced (and where they apply)

Patching the sessions for gemma4/dsocr yields these most-edited files: `prepare-narrow-cbuf-models-v1.py` (19 patches),
`publish-dpu-layout-series-v1.py`, `screen.py`, `measure_warm.py`, `runtime.py`. Two are levers:

**1. Narrow CBUF** (`ONPU_INT8_DECODE_NARROW_CBUF=1`, patched when `m==1 and k==4096 and (n==512 or n>=1024 or n in
NARROW_DECODE_WIDTHS)`). Recorded as *"NINTH WIN: the 2816 tail was running the narrow CBUF recipe - 25.71 -> 29.65 GB/s"*.
It is a **decode** lever. Our decode already sits at 28.8-30.4 GB/s (92-97% of the 31.3 GB/s ceiling), so this is at or
below where we are - not a lever for us.

**2. SDK prefill packing** - the `(k/16, rows, 16)` quantiser layout above. This is the **prefill** lever and the one that
maps onto gemma4's 55-call `linear_128_12288_1536` site.

So of the levers the record names, the decode ones (narrow CBUF, event waits) are either already matched or unimplemented-but-
small, and the prefill one (SDK packing) is the only large, unexploited gain - which is consistent with gemma4 being the row
whose gap sits in prefill.

### Corrected scope of the SDK packing port: four pieces, in generated code (M490)

`qz_row_n(` appears **only at its definition** (`npu_linear.py:511`); it is called by name (`qzfn = "qz_row_n"`, line 669)
from a **generated** row loop, so `r` and `rows` live in emitted C. That makes the port four coupled pieces, not three:

| # | piece | why it matters |
| --: | --- | --- |
| 1 | `qz_row_n` signature: add `r`, `rows` | the store index needs both |
| 2 | the **generated** caller loop: pass `r` (and bake or pass `rows`) | there is no static call site to edit |
| 3 | store: `o[i]` -> `o[((i/16)*rows + r)*16 + i%16]` | the packing itself |
| 4 | **padding tail**: `for (int i = depth; i < k; i++) o[i] = 0;` | under the new layout these offsets belong to *other rows*, so an unported tail silently corrupts neighbours' activations |

plus the prefill lhs descriptor -> `(k/16, rows, 16)`. Five changes, all of which must agree; four of them are in generated
source. That is the concrete reason this is not a one-commit, low-risk edit, and why it needs a session with room to run the
byte-permutation and logits gates.

### Safe implementation order for the five-piece port

Land it behind a module constant, default **off**, so the shipped path cannot regress while the new one is gated:

1. `SDK_PREFILL_PACK = False` in `npu_linear.py` (module constant, not an env var - `AGENTS.md` forbids config flags).
2. Thread it into the code generator at `qzfn` (line 669): when off, emit exactly today's `qz_row_n(xr, depth, k, o, scale, w, eps)`
   call and today's `o[i] = q` / `o[i] = 0` tail; when on, emit the `(k/16, rows, 16)` variants with `r`,`rows`.
3. Verify the off path by **diffing the generated source string** against the previous commit's - it must be byte-identical.
   That is the cheapest possible proof that the default did not move.
4. Only then flip it, run the byte-permutation gate (sorted payload bytes equal) and the logits check, and finally the 3+3.

The reason for the structure: every failure mode here is silent (wrong row, zeroed neighbour) rather than a crash, so the
default must be provably untouched before the new path is measured.

## The reference's actual flag sets for the two remaining models (registry, not inference)

`extra/rockchip/onpu_profiles.py <row>` expands the per-checksum recipe. Both of ours are registry-matched:

### gemma4-e2b -> `gemma4-e2b-shared-prefill-context512`, 43 env vars

```
ONPU_ASYNC_IRQ_WAKE=1   ONPU_DECODE_HOST_WFE=1   ONPU_CPU_DECODE_POOL=1
ONPU_CPU_PREFILL_WIDE_TILE=1   ONPU_EXP2_FAST_PATH=1   ONPU_EXP2_SCALE_BITS=1
ONPU_FFN_PACKED_UPLOAD=1   ONPU_CPU_SMALL_GELU_PREFILL=1
knobs: sdk_gelu_prefill true | wide_tile_pack true | share_projection_weights true |
       scalar_decode_loop true | tile_columns 24576 | prefill_chunk 128 | cached_prefix_warmup true
flags: --fused-gelu-sdk-prefill --share-projection-weights --tile-columns 24576
       --chunk-size 128 --scalar-decode-loop --cpu-q8-embedding --cpu-q8-side-embedding ...
```

So gemma4's prefill levers are **`sdk_gelu_prefill` (fused GELU into the SDK prefill path), `wide_tile_pack`, and
`share_projection_weights` at `tile_columns 24576`** - *not* the activation packing I inferred from the quantiser index.
`ONPU_ASYNC_IRQ_WAKE=1` and `ONPU_DECODE_HOST_WFE=1` are on for this model, confirming the decode-overlap mechanism.

### deepseekocr-3b -> `deepseek-ocr-npu-experts-context512`, 10 env vars

```
ONPU_INT8_EXPERT_DEPTHS=1   ONPU_NPU_DOMAINS=3   ONPU_NPU_DOMAIN_BYTES=3221225472
ONPU_INT8_SDK_PREFILL=0     ONPU_DECODE_HOST_WFE=0   ONPU_SHARED_HOST_POOL=0   ONPU_STATIC_PREFILL=0
knobs: npu_experts true | tile_columns 24576 | fixed_prefill_chunk 128 | initial_bos true
```

So dsocr runs its experts **on the NPU across 3 domains totalling 3 GB**, with SDK prefill and host-wait off - a different
architecture from the grouped-INT8 CPU candidate in the decision log (which was rejected on relative-RMS anyway).

**Consequence:** my "SDK prefill packing" derivation is a different lever from the one the published gemma4 cell used. The
flag set above is the authoritative list, and it is available for both rows without any source recovery.

### None of gemma4's decisive knobs exist in this tree

`grep -rIl` over `tinygrad/` and `extra/rockchip/` for each knob the published profile sets:

| knob | flag / env | in our tree |
| --- | --- | --- |
| wide tile packing | `ONPU_CPU_PREFILL_WIDE_TILE=1`, `wide_tile_pack` | **absent** |
| SDK GELU prefill | `--fused-gelu-sdk-prefill`, `sdk_gelu_prefill` | **absent** (only `onpu_profiles.py`, the reader, names it) |
| shared projection weights | `--share-projection-weights`, `share_projection_weights` | **absent** (same) |
| tile columns 24576 | `--tile-columns 24576` | **absent** (`tile_columns` only in NVIDIA autogen) |
| FFN packed upload | `ONPU_FFN_PACKED_UPLOAD=1` | **absent** |
| small GELU prefill | `ONPU_CPU_SMALL_GELU_PREFILL=1` | **absent** |

So the 77.8 ms gap to the live 461.72 ms is not a setting we are mis-configuring: the published cell runs on **five mechanisms
this tree does not implement**. Reaching it is a port of those, not a flag flip - and the two most likely to matter for
prefill are `wide_tile_pack` (changes the CPU prefill tile layout) and `share_projection_weights` (a 55-call projection family
whose weights are currently per-call).

This also explains why our own component profile looks *better* than the reference's diagnostic one (GELU 17.41 vs 210.96,
attention 57.07 vs 132.94) and still loses overall: they have replaced surrounding machinery we have not.

### Where each gemma4 mechanism's implementation history lives

Searching both stores by the registry's own names:

| mechanism | codex sessions | opencode rows (`session_part` + `session_message`) |
| --- | --: | --: |
| `share_projection_weights` / `--share-projection-weights` | **0** | **2182** |
| `ONPU_FFN_PACKED_UPLOAD` | 25 | **824** |
| `sdk_gelu_prefill` / `--fused-gelu-sdk-prefill` | **0** | **409** |
| `wide_tile_pack` / `ONPU_CPU_PREFILL_WIDE_TILE` | 4 | **91** |

The two mechanisms with no codex trace are the two with the largest opencode counts. So the earlier "the history has no diffs"
conclusion was a store-selection error, not a fact: codex holds the tinyllama/epoch work, **opencode holds the gemma4
placement work**.

To extract: query `session_part.data LIKE '%share_projection_weights%'` and pull the tool-call payloads (they contain the
patches and the code), then implement `wide_tile_pack` + `share_projection_weights` first - both act on the 55-call
`linear_128_12288_1536` family that is 175.76 ms of our 539.5.

### `ONPU_FFN_PACKED_UPLOAD` - the mechanism, from the actual diff (codex, 2026-10-31)

The one gemma4 mechanism whose implementation diff survives, found in codex session
`rollout-2026-10-31T12-49-16` with a real hunk header (`@@ -401,10 +425,13 @@ class RockchipInt8Ge...`):

```python
packed, scales = pack(raw, sa, joint.scales[0], tiles, capacity, self.down.depth,
                      depths, math.prod(x.shape[:-1]), pool=self.pool)
shared_input = (capacity >= 16 and getenv('ONPU_FFN_PACKED_UPLOAD', 0)
                and len({layer.packed[0].device for layer in parts}) == 1)
if shared_input:
    # All K groups share one fully written ...
```

and the feature gate that asserts it in placement:

```python
(("sdk_gate_up", "ONPU_INT8_SDK_PREFILL"), ("packed_upload", "ONPU_FFN_PACKED_UPLOAD"))
...
if not all(placement["prefill_features"].values()): raise ValueError(...)
```

**What it does:** packs the FFN gate/up activation **once** and shares that fully-written input across all K groups, when
`capacity >= 16` and every group's packed weights are on one device - instead of re-packing the same activation per group.
That is overhead removal in the prefill path, exactly the class that pays on a 55-call projection family.

**Why it matters here:** it is the portable piece. It needs no new kernel and no new format - it changes how many times the
same activation is packed and uploaded per prefill step. Our `linear_128_12288_1536` site is 55 calls at 175.76 ms; if each
re-packs, that is the overhead this removes.

This also makes the store split concrete: codex holds the *diff* for this mechanism (25 sessions), opencode holds the
*settings* for the others.

### Complete map: gemma4 mechanism -> identifier -> store -> present here

| mechanism | code identifier -> env/flag | where the diff is | in our tree |
| --- | --- | --- | --- |
| FFN packed upload | `packed_upload` -> `ONPU_FFN_PACKED_UPLOAD` | **codex, real hunk** (`@@ -401,10 +425,13 @@`, Oct 31) | absent |
| SDK prefill (gate/up) | `sdk_gate_up` -> `ONPU_INT8_SDK_PREFILL` | codex (placement assert) | absent |
| SDK GELU prefill | knob `sdk_gelu_prefill`, flag `--fused-gelu-sdk-prefill` | opencode (409 rows) | absent |
| wide tile pack | reports as `wide_tiles` -> **`RK_WIDE`** | codex (in the reference's `ops_rockchip`) | **absent** (0 files) |
| shared projection weights | `share_projection_weights` (appears beside `cpu_mla_*` / `npu_mla_*` options) | opencode (2182 rows) | absent |

Two clarifications that matter: `sdk_gate_up`/`ONPU_INT8_SDK_PREFILL` and the `sdk_gelu_prefill` knob are **different features**
(gate/up int8 prefill vs GELU-in-SDK-prefill); and `share_projection_weights` appears in the MLA option block, so it may belong
to the MLA family rather than being a gemma4-specific switch even though gemma4's registry sets it true.

So: every gemma4 mechanism is identified, its store located, and **none is present here** - a port of five mechanisms, with
only `FFN_PACKED_UPLOAD` available as an actual diff.
