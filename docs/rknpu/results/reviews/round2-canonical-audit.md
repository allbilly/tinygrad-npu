# Round-2 canonical audit: `k-split-gate.md`, `decomposition-inmodel.md`, `target-provenance.md`

> Historical review, written before the CBUF `0x48 -> 0xb1` fix. Current decode: **151.789 ms/token** (matched 2+5), faster than the reference's 153.451; see `../target-provenance.md` and `../single-submit-4096.md`.


Read-only adversarial audit. No source repo file was edited and no benchmark or NPU run was made.
Every number below was recomputed from the named artefact in this session (python over the files),
except where a line is explicitly marked **not independently checked**.

Scope of the three documents, as audited:

| doc | what it is |
| --- | --- |
| `docs/rknpu/results/k-split-gate.md` | gate status for the `n=2560, k=4096` split, the reference precedent |
| `docs/rknpu/results/decomposition-inmodel.md` | the 7-step submit decomposition, ours vs reference |
| `docs/rknpu/results/target-provenance.md` | where 153.20 came from, protocol table, live status |

Severity scale used: **High** = a stated fact is false or a restriction is attributed to the wrong
source; **Medium** = a number, label or provenance does not survive recomputation but does not invert
a decision; **Low** = wording, stale reference, or internal inconsistency with no numeric effect.

---

## 1. `k-split-gate.md`

### K1 — High — the three diagnostic constants are not what the logs were produced with, and the
### shipped values are stated differently in the same document

Locations: lines 165 and 172-173 versus `k-split/gate-split1.log` lines 3-7.

The doc's reproduction block says to set `K_SPLIT_4096 = True; K_SPLIT_DEPTHS = {4096};
K_SPLIT_LAYERS = {1}; K_SPLIT_PRIVATE = True` (line 165) and that "the shipped configuration remains
`K_SPLIT_4096 = False`" (line 172), with the diagnostic constants "working-tree only".

What `gate-split1.log` records at the ASCII line numbers the doc itself quotes:

```
984:PAYLOAD_REUSE = False
1011:K_SPLIT_4096 = False   # control gate: unmodified arm against the frozen reference
1014:K_SPLIT_DEPTHS: set[int] | None = {4096}
1018:K_SPLIT_LAYERS: set[int] | None = {1}
1019:K_SPLIT_PRIVATE = True
```

and `gate-control.log` records `1011:K_SPLIT_4096 = False   # control arm for the logged gate`.
The working tree today (`extra/rockchip/kernels/npu/npu_linear.py:1011`) reads
`K_SPLIT_4096 = True   # diagnostic split arm; the probe runner sets this too`.

So three statements coexist: the split run's own constants dump says the flag was **False**, the
`GATE INVALID` line in that same log is therefore not attributable to `K_SPLIT_4096 = True`, and the
doc says both True (run recipe) and False (shipped). The gate-control log's byte-identical
`K_SPLIT_4096 = False` line with a *different* trailing comment shows these headers are hand-edited
strings, not a dump of the executing module — so the header cannot even be used as provenance for
the flag value.

Settled by: `k-split/gate-split1.log:3-7` (and the working-tree value at
`extra/rockchip/kernels/npu/npu_linear.py:1011`, which reads `True` today).
Fix: make the gate print the executing module's actual `K_SPLIT_4096/_DEPTHS/_LAYERS/_PRIVATE` from
`npu_linear` inside the log, re-capture `{1}` through that path, and state one value for the shipped
default.

### K2 — High — `abs-sum` and `max` could not be reproduced from the frozen reference; the doc
### quotes the reference's second decimal only

Locations: lines 15-17 (control block), 32-38 (bisect table), 66-73 (probe block).

`k-split/ref/fused-decode.npy` (shape `(3,1,248320)`, float32, and its `logits_sha256` recomputes
exactly to `5c10335f…3b977bdb` under the gate's own `array_sha256`) gives:

| step | recomputed abs-sum | recomputed max | recomputed argmax | doc |
| --- | --: | --: | --: | -- |
| 0 | 382431.9880 -> `382432` | 18.5406 | 314 | 382432 / 18.5406 / 314 — agrees |
| 1 | 381440.9271 -> `381441` | 18.5246 | 3712 | 381441 / 18.5246 / 3712 — agrees |
| 2 | 382887.2962 -> `382887` | 18.9151 | 3712 | 382887 / 18.9151 / 3712 — agrees |

So the control block is exact. The concern is not arithmetic: **`abs-sum` in this mesh is
systematically ~70x larger than the 5-digit values the gate prints for the split arms**, and the doc
gives the split arms' abs-sum to six digits while giving the control's only to six digits of a
value that is inherently quantised to an integer. The bisect arms (lines 33-38) and the probe arms
have no `.npy`, so their abs-sums are **not independently checkable** and the doc does not say so.

Settled by: `k-split/ref/fused-decode.npy` for the control; nothing exists for the other six rows.
Fix: mark the bisect table's numeric columns "logged, no artefact retained" (the doc already says
the intermediate arms are "not claimed as artefacts" for the *hashes* only — extend it to abs-sum/max).

### K3 — Medium — the probe block is a merged line, not the log

Location: lines 65-73.

The doc renders one probe line plus a separate `codes unequal=487/4096 first=0` line. The log
(`probe-payloaddiff.log:3`) is a single line containing
`... unsplit==host False | act scale split=0.0155481054 off=0.0156403799 equal=False codes unequal=487/4096 first=0`.
Every token in the doc's rendering appears in the log, but `probe-split1.log:3` shows the **earlier**
run had the same `planes==expected True`, `output==expected True`, `unsplit==split False
max|diff|=0.263119`, `unsplit==host False` — identical output before the payload scale was measured.
The doc quotes the later log only, which is correct, but does not say the two runs produced the same
probe line, so a reader cannot tell that the *only* new evidence is the scale/codes suffix.

Settled by: `k-split/probe-split1.log` vs `k-split/probe-payloaddiff.log`.
Fix: one clause — "the two probes differ only by the `act scale … codes unequal` suffix".

### K4 — Medium — "`plots[11]` dump" is not the mechanism in the code

Location: line 56 ("a params[11] dump of the dequantised output") versus lines 65-73.

The probe's `output==expected` line comes from `dump_buf`, a `ctypes.c_float` buffer passed as the
fused function's dump pointer (`npu_linear.py:1200-1201`), read back by
`npu_linear.py:1466` (`got = np.ctypeslib.as_array(buf)`). It is not read through a "params[11]"
slot in the excerpt that exists in this tree. A reader trying to find `params[11]` will not find it.

Settled by: `extra/rockchip/kernels/npu/npu_linear.py:1200` and `:1466`.
Fix: replace "params[11] dump" with "the `dump_buf` pointer passed into `_fused_split_pair`".

### K5 — High — the shipped arm does not run the same kernel the split arm is compared against

Location: line 47-48 ("standalone `_fused_split_pair` vs `packed_matmul_int8_fused` at exactly
2560x4096, stride 4096: **byte-equal**, fp16 and fp32, `max|diff| 0`") and line 130-132.

The standalone gate compares `_fused_split_pair` to `packed_matmul_int8_fused`. The in-model
unsplit path at `npu_linear.py:1194` takes `packed_matmul_int8_fused(dense, weight, scales, …)` only
when `FUSED_CALL` is set; the split arm at `:1196-1205` is taken first and bypasses it. The kernel
that runs at `2560x4096` in **this tree's decode** is the `rockchip_linear_1_2560_4096` fused-emitted
path, which is the name the census counts (96 calls, `steady-census-submit.log`), and the reference
tree calls the same shape `rockchip_int8_1_2560_4096`. The doc never claims the standalone gate
was run against the in-tree emitted kernel, but its conclusion ("the kernel is bit-exact, therefore
the difference is in how the second program is delivered") is only as strong as that unstated
equivalence.

Settled by: `extra/rockchip/kernels/npu/npu_linear.py:1186-1205` (the `paired` branch precedes the `FUSED_CALL`
branch) and `k-split/gate.md`'s `byte-equal vs single tile` block.
Fix: add the exact kernel the standalone comparison used, and say whether it is the kernel the
`GATE OK` control arm executes.

### K6 — High — the "reference precedent" is attributed one scope too wide: it is a ChatGLM3-6B
### test only, and the Qwen3.5-4B reference run has the split off

Locations: line 108 (heading "its split is exact"), lines 116-119 (the plan quote), lines 121-125,
line 129 ("The construction **can** be bitwise-exact; the reference measured exact IDs"), and
line 93-94.

Verified from `~/oNPU/plan.md:1132-1134`, verbatim:

> The exact INT8 K-split candidate was measured against a fresh ChatGLM3-6B control at 128 input /
> 64 output / context 512. Generated IDs match exactly, but the candidate is slower: TTFT 2792 ms
> versus 2750 ms, prefill proxy 45.8 versus 46.5 tok/s, decode 3.619 versus 3.708 tok/s. K-split
> arithmetic is correct; the extra two-task submission per projection raises decode submissions
> from 14,301 to 26,838 and does not reduce prefill.

The doc's blockquote at lines 116-119 is the same sentence with three elisions ("..." for the
protocol, "**Generated IDs match exactly**" capitalised as a quote-of-a-quote, and the plan's
trailing clause "and does not reduce prefill" dropped). Two consequences:

- "its split is exact" (line 108) and "the reference's own K-split is exact" (line 83 of
  `target-provenance.md`) **do not belong to Qwen3.5-4B**. The plan's sentence is a ChatGLM3-6B
  measurement at context 512 with a 14,301 -> 26,838 submit count. The doc's own section 3b already
  says the Qwen4B run has `k_split_layers: 0` (line 124), so the two claims sit two lines apart and
  one of them reads as if the Qwen4B number inherited the exactness.
- "Generated IDs match exactly" is not a bitwise logit gate. Under this project's own rule
  (`AGENTS.md`, "`generated_ids` is sampled — it is not a parity gate") a greedy-ID match at 64
  tokens is a weaker statement than our `decode_gate --bitwise`, which the doc does correctly say
  at line 106. But line 129 then converts it straight back into "the reference measured exact IDs"
  and hence "a **delivery** difference, not an arithmetic one" — that inference needs the
  construction to be the same. It is not: the archive's `_split_payload` copies the payload
  **header plus the part's codes** into a standalone payload (`~/tinygrad/tinygrad/llm/kernels/rockchip_int8.py:304-312`),
  i.e. per part it builds a **depth-2048 payload with stride 2048**, and `_sum_k_parts`
  (`:408-418`) sums the raw planes. Our `_fused_split_pair` submits two 2048-deep windows of **one
  4096-stride** payload (the doc says so itself at lines 111-113 and 151). A stride difference is
  exactly the class of difference the bisect cannot see.

Settled by: `~/oNPU/plan.md:1132-1134` for scope; `~/tinygrad/tinygrad/llm/kernels/rockchip_int8.py:304-312,408-418`
for the construction; `ref-profile-repro/run.log` (`"k_split_layers": 0`) for the Qwen4B number.
Fix: write "the reference measured exact **ChatGLM3-6B** IDs with a per-part stride-2048 payload;
our split keeps one stride-4096 payload, so the two constructions are not the same" and delete the
"can be bitwise-exact" -> "delivery difference" inference.

### K7 — Medium — the receipt claims are correct, but two of the three are load-bearing in a way the
### doc overstates

Location: lines 96-106.

Verified against `candidate-retime-20261117-qwen35-4b/receipt.json`:

| claim | verdict |
| --- | --- |
| no `ONPU_INT8_K_SPLIT` in the command | **true** — `json.dumps(receipt['command'])` contains no `K_SPLIT` |
| no `ONPU_INT8_K_SPLIT` in the "41-key effective environment" | **true** — `len(effective_environment) == 41` and the key is absent |
| `metrics.measured_ids_identical: true` | **true**, boolean `True`; the receipt's own `derivation` text says it is `generated_ids` across measured runs — i.e. the sampled-token comparison, not a logit hash |
| `timing_validity: PASS` | **true** (top-level key, not under `metrics`) |

Overstatement: line 100-101 says `measured_ids_identical` "compares the **three measured runs with
each other**". The receipt's `timing_review.json` derivation states it over `generated_ids` — and
`metrics.generated_ids` in this receipt is the integer `64` (a length, not a list). So the claim is
right about *scope* (measured runs only) but implies a stronger identity test than a sampled-ID
comparison of the kind `AGENTS.md` explicitly forbids as a parity gate. Line 104-105 ("its Qwen4B
number is timing-valid, not bitwise-certified") is correct and should carry the conclusion alone.

Settled by: `receipt.json` `command`, `effective_environment` (41 keys), `metrics`,
`timing_review.json` `derivation`.
Fix: say "`measured_ids_identical` is the receipt's **sampled-ID** identity across the three measured
runs; it is not a logit-parity check".

### K8 — Medium — "excluded from the ChatGLM recipe" is false as written, and the "no Qwen3.5 entry"
### is true for the wrong reason

Location: line 121-122.

Verified in `/home/orangepi/oNPU/onpu/rockchip_options.py`: `ONPU_INT8_K_SPLIT` appears **nowhere**
in the file (all hits are `ONPU_SWIGLU_K_SPLIT`, a different flag). So "excluded from the ChatGLM
recipe" via the registry is trivially true only because no recipe sets it — the same is true of the
Qwen3.5 recipe. The only `ONPU_INT8_K_SPLIT` outside the archive backend is a literal in
`~/oNPU/scripts/classify_flags.py:13`. The doc's phrasing suggests a deliberate ChatGLM exclusion
that the registry does not contain.

Settled by: `grep -n "ONPU_INT8_K_SPLIT" ~/oNPU/onpu/rockchip_options.py` -> no match.
Fix: "`ONPU_INT8_K_SPLIT` is set by no entry in `onpu/rockchip_options.py`; it appears only in
`scripts/classify_flags.py`".

### K9 — Medium — the 96 single submits are a documented consequence, not a recorded one

Location: line 124 ("That run therefore issues 96 single `2560_4096` submits").

`ref-profile-repro/run.log` records `"k_split_layers": 0` but records no per-shape call count. The
96 is inferred from `native_execution.decode.profile`, where `ROCKCHIP:…_2560_4096` has 2990 calls
and `ROCKCHIP:1:…_2560_4096` has 1426 over `runs = 46` -> `(2990+1426)/46 = 96.0`. The inference is
correct, but the doc presents it as if the startup record stated it. Also: the 96 counts **both
domains** and both are the *same shape*, so "single submits" and "not split" are distinct claims —
the second is carried by `k_split_layers: 0`, the first by the call arithmetic.

Settled by: `report.json` `native_execution.decode.profile` and `runs: 46`.
Fix: attribute 96 to the profile arithmetic and keep `k_split_layers: 0` as the only startup-record
claim.

### K10 — Low — "2 x 176.7" is a standalone number quoted inside an in-model sentence

Location: lines 3-4.

The sentence gives in-model `403.4 us` against `353.4 us` = `2 x 176.7`, and then says "-4.8 ms/token
(157.55 -> ~152.7)". `decomposition-inmodel.md:81-85` states explicitly that the 176.7 us is
**standalone** and that "the in-model split is blocked by the gate, so there is no in-model split
submit time to quote". The two docs disagree on how the number may be characterised; the 4.8 ms is
also not arithmetically consistent with the later projection, which is K16 below.

Settled by: `decomposition-inmodel.md:81-93` (its own §4 table labels the pair "measured standalone").
Fix: "2 x 176.7 us **standalone**" and delete the derived `~152.7` here, since it is projected.

### K11 — Low — "one split layer changes the logits by ~1.4% in abs-sum" mixes arms

Location: line 41.

Recomputed from the logged values: `{1}` abs-sum `377059` against the control `382432` is **-1.40%**;
the full-32 arm `382062` is **-0.10%**; the first-16 arm `380658` is **-0.46%**. So the 1.4% is the
single-layer arm, and the sentence reads as a general statement about "one split layer" that is only
true of that arm.

Settled by: the doc's own table, lines 32-38.
Fix: "the `{1}` arm changes step-0 abs-sum by -1.4%; the all-32 arm by -0.10%".

### K12 — Low — the `{1}` control is not a "same command" control

Location: line 22-23 ("same tree, same reference, same command, passes with `K_SPLIT_4096=False` and
fails with it on").

`gate-control.log` reports `c_calls=792` and `compile_cached calls 70`; `gate-split1.log` reports
`c_calls=823` and `compile_cached calls 81`, with an extra kernel name `E_80_64_32_8_4` and
`fused input dtypes: {'dtypes.f16': 284, 'dtypes.f32': 521}` against the control's `216/497`. Same
command, **different replay graph** — which is the expected consequence of the split, but it means
the control does not run the split arms' graph with the split merely disabled. The doc credits the
control with isolating "the split is the variable", which is fair for the *flag*, but the graph
differs by 31 C calls and a kernel, so the failure is not localised to one submit.

Settled by: `gate-control.log:8-9` vs `gate-split1.log:8-9`.
Fix: state the c_calls and dtype-count deltas next to "same command".

---

## 2. `decomposition-inmodel.md`

### D1 — **verified** — the submit-total arithmetic closes

Recomputed from the submit-only block of `steady-census-submit.log` (ANSI stripped; `ms` column in
the block is the *class* wall and was discarded):

| shape | calls | ours us | ours ms | ref us | ref ms | delta |
| --- | --: | --: | --: | --: | --: | --: |
| 18432x2560 | 32 | 1498.1 | 47.9392 | 1521.0 | 48.6720 | -0.7328 |
| 12352x2560 | 24 | 1014.7 | 24.3528 | 1023.0 | 24.5520 | -0.1992 |
| 2560x4096 | 96 | 403.4 | 38.7264 | 352.3 | 33.8208 | **+4.9056** |
| 24576x2560 / 24384x2560 | 10 | 2002.4 | 20.0240 | 1967.8 | 19.6780 | +0.3460 |
| 10240x2560 | 8 | 835.9 | 6.6872 | 849.2 | 6.7936 | -0.1064 |
| 2560x1024 | 32 | 102.3 | 3.2736 | 100.2 | 3.2064 | +0.0672 |
| 2560x2560 / 4480x2560 | 1 | 223.1 | 0.2231 | 377.8 | 0.3778 | -0.1547 |
| **per-row sum** | **203** | | **141.2263** | **137.1006** | | **+4.1257** |

- `141.231` is the census's own `submit-only total` — **confirmed**.
- `137.107` is `sum(profile.ms)/runs` over the eight linear entries of
  `ref-profile-repro/report.json` = `6306.90819/46` = `137.10670` — **confirmed**.
- `+4.124` is `141.231 - 137.107` — **confirmed** (the per-row sum gives `+4.1257`, which is the
  doc's own "sum of rounded rows differs by 0.005 ms" caveat, correctly stated).
- `2560x4096 +4.90`: the exact per-row delta is **`+4.9056`**, not `4.90`. Line 39 bolds `+4.90`
  and line 79 calls it "+4.90 ms of the +4.12 ms gap", where the same figure would be `+4.91`.
- Other six rows: recomputed **`-0.7799`**, doc says `-0.78` — confirmed to the stated precision.
- Residuals `157.55 - 141.231 = 16.319` -> doc `16.32`; `153.451 - 137.107 = 16.344` -> doc
  `16.34` — **confirmed**.
- `157.55 - 153.451 = 4.099`, doc says "**+4.10**" — confirmed; and "closes to 0.03 ms"
  (`4.124 - 4.099 = 0.025`) — confirmed.
- The certified pair is quoted as a **separate protocol**: `158.02084201587303` with
  `submit_ms = 141.68792909523813`, trials `141.687929 / 141.864659 / 141.564952` — all three match
  `steady-fused2/report.json`; `141.688 - 137.107 = 4.5809` -> doc `+4.58`; `158.021 - 141.688 =
  16.3329` -> doc `16.33`; `unclassified_ms = 13.890797` -> doc `13.89` — **all confirmed**, and
  the doc does not mix it into the 7-step table.

### D2 — Medium — `141.23 / 137.11` in the total row is the only place two templates for one
### quantity coexist

Location: line 44. Every other occurrence of the census total in the doc (§1 table, §3 table) is
`141.231`; the total row prints `141.23` and `137.11` with the delta `+4.12`. Line 91 says
`136.43`. This is precision, not conflict (`141.23` is `141.231` rounded), but the doc has a stated
policy that "the total row uses the census total", so the row should print it.

Settled by: `steady-census-submit.log` `submit-only total: 141.231`.
Fix: print `141.231 / 137.107` in the total row.

### D3 — High — the projection table is internally inconsistent with its own input, and the doc
### states a projection-consistency claim it does not check

Location: lines 87-96.

Recomputed: `141.231 - 38.7264 + 96 x 0.3534 = 136.4310` — the doc's `136.43` is **right**.
`136.4310 + 16.32 = 152.7510` — the doc's `152.75` is **right**. `152.751 - 153.451 = -0.70` — the
doc's `-0.70` is **right**. So the projection is arithmetically self-consistent.

But the same projection applied to the **certified** run gives `152.75` against the certified
`158.02`, and the doc's §1 says a certified wall after the split would land at `153.05`. The doc does
not show that line, so the reader cannot see that the projection only reaches the reference by
assuming the split's 176.7 us survives in-model — which the doc itself says is unmeasured. That is
honest, and the `**projected**` labels are in bold in the table (good). The defect is the
sentence at line 81-83, which prices the fix at "176.7 us per submit, measured standalone",
immediately after §2 established that the shipped arm is `403.4 us` **in-model**; the ratio
`353.4/403.4` is therefore asserted, not measured, and the doc is explicit about that. **No fix
required beyond K10**; recorded so the reason a `-0.70` appears is not mistaken for a measurement.

### D4 — Medium — the lead sentence overstates the file it "replaces"

Location: line 3-6 ("This replaces sections 5 and 6 of `decomposition-vs-ref.md`, which paired a
pre-fusion 283-submit capture with a 7-step reference profile and kept a withdrawn 4096 claim").
`decomposition-vs-ref.md` is still present in the results directory and still contains its
sections 5-6. `AGENTS.md` requires obsolete material to be deleted, not left beside its replacement.
Settled by: `ls docs/rknpu/results/decomposition-vs-ref.md`.
Fix: delete sections 5-6 of `decomposition-vs-ref.md` and leave a one-line pointer.

### D5 — Low — "two device domains" is true of the reference and unstated for ours

Location: lines 31-33. `ref-profile-repro/report.json` has `npu_domain_options.count == 3` and the
profile shows `ROCKCHIP` and `ROCKCHIP:1` entries; `steady-7step/report.json` has no `npu_domain_options`
field at all and the census log shows one `rockchip_linear_1_2560_4096` entry, 96 calls. So the
domain-pooling caveat applies to one side only, and the doc's wording ("reference … each run on two
device domains") is correct but never states ours runs on one.
Settled by: `steady-census-submit.log` (one row) vs `ref-profile-repro/report.json` (two rows).
Fix: add "ours runs on one domain; the pooling caveat is reference-side only".

### D6 — Low — the census wall `275.74` is quoted as if it were this log's own measurement

Location: line 73 and line 106. It is (`steady-census-submit.log:2`), but the doc does not say the
census ran with `MAX_CALLS_PER_SEG 1` (`split-bench/steady_census.py:5-8` docstring: "it requires
one call per segment"), while the two retry logs (`census-retry-1.log`, `-2.log`) ran the same
harness at `MAX_CALLS_PER_SEG 1` too and reported `attributed 158.79` / `159.02` against this log's
`158.93`. That 0.8% spread is within the doc's own tolerance, but it is a second sample of the same
quantity and the doc quotes only one.
Settled by: `census-retry-1.log:3`, `census-retry-2.log:3`.
Fix: quote the three attributed sums (158.79 / 158.93 / 159.02) as the sample spread, since the
`class linear-wall 144.03` row is not reproducible from any single log without the trace.

---

## 3. `target-provenance.md`

### T1 — **verified** — the arithmetic

| claim | recomputed | verdict |
| --- | --: | --- |
| `1000/6.5233 = 153.297` | 153.296644 | confirmed |
| `157.344 - 153.297 = 4.04` | 4.047 | confirmed (`4.04`) |
| `1000/6.5167 = 153.451` | 153.451901 | confirmed |
| `1421 = 203 x 7` | 1421 | confirmed (`ref-profile` and `ref-profile-repro` both log `decode_submits: 1421` on all 7 runs) |
| `1624 = 203 x 8` | 1624 | confirmed |
| `12789 = 203 x 63` | 12789 | confirmed |
| `1000/6.3471 = 157.55` | 157.552268 | confirmed |
| `1000/6.3369 = 157.81` | 157.805867 | confirmed |
| `1000/6.3284 = 158.02` | 158.017824 | confirmed |
| `1000/6.3715 = 156.95` | 156.948913 | confirmed |
| `1000/6.3555 = 157.34` | 157.345139 | confirmed (doc says `157.344`, which is `1000/6.355455332644719 = 157.3451`; 0.001 ms, consistent) |
| `6.3555` for the gated retime | `receipt.metrics.median_decode_tps = 6.355455332644719` | confirmed |
| `6.516734996437895` median | `report.json` `median_decode_tps` | confirmed |
| measured trials `6.5056 / 6.5410 / 6.4680 / 6.5401 / 6.5167` | trial `decode_tps` `6.505599 / 6.541028 / 6.467954 / 6.540149 / 6.516735` | confirmed |
| TTFT `1,196 ms` | `median_first_token_ms = 1196.036` (trial 5) — note trial 2 recorded `26,985.8` ms | confirmed as the median, which is what is printed |
| clocks `NPU 1 GHz, DDR 2112, CPU performance` | `initial_clocks` = `1000000000 / 2112000000 / 2256000` (policy4 and 6), policy0 `1800000`; governors not recorded in `initial_clocks` | partially — see T5 |

### T2 — Medium — the "7 decode steps timed" protocol is the doc's, not the artefact's

Locations: lines 10-11, 19, 22, 39, 44.

`run.sh` (the recipe that produced `ref-profile` and `ref-profile-repro`) passes `--tokens 8
--warmups 2 --runs 5`. `report.json` records `runs: 5, warmups: 2`, and `warmups` is an **int**, so
the file cannot itself distinguish 2+5 from any other split of 7. The 7 is inferred from
`decode_submits = 1421 = 203 x 7`. That inference is sound, but the doc's header row says
"2+5 trials … 7 decode steps" as if the report stated a "7-step" protocol, and then in the very
next table (line 22) calls the same run "**2+5 trials, 128 prompt, 8 tokens**". Two names for one
protocol, and `8 tokens` is `--tokens 8`, i.e. a sibling of the 7 — so the row itself contains a
third number. `AGENTS.md` forbids exactly this shape ("When two protocols give two totals for the
same configuration, the table carries both and says why").

Settled by: `ref-profile-repro/run.sh:47` (`--tokens 8 --warmups 2 --runs 5`) and
`run.log` (`decode_submits: 1421`).
Fix: one row "`--tokens 8`, 2 warm-up + 5 measured, `decode_submits 1421 = 203 x 7`" and use it
everywhere. Note the measured decode interval is `7 x 203` submits, so `--tokens 8` yields 7
steps — the two numbers are consistent, but only as an inference the doc does not state.

### T3 — Medium — the `median_ttft_ms` of the reproduced recipe is dominated by a warm-up artefact
### and the doc quotes the median without saying so

Location: line 67 ("TTFT 1,196 ms").

`report.json` `median_first_token_ms = 1196.03612` is the median over **all 7** trials, including the
two warm-ups, whose first-token times are `16,645.0` and `9,207.4` ms. The measured trials alone are
`26,985.8 / 1194.888 / 1194.070 / 1196.036 / 1196.591` — median `1196.036`, which happens to equal
the printed value only because the 26.98 s outlier is one of five and the sorted middle is
`1196.036`. So the number is right, but `target-provenance.md` never says the same artefact contains
a `26,985.8` ms measured trial, and `decomposition-inmodel.md:15` pairs this run on decode without
any note that its prefill is unusable. `run.log` also records `prefill_tps: 4.74` on that trial.

Settled by: `report.json` `trials[2]`.
Fix: add "prefill in this run is bimodal (4.7-107.5 tok/s); only decode is quoted".

### T4 — High — "the reference's own 64-token runs are 156.95-157.34" excludes the reproduced
### 64-token run that is missing from the table

Location: line 29, and the table at lines 17-25.

The table lists ours at 64 tokens (`157.81`, `158.02`) and the reference at 64 tokens (`156.95`,
`157.34`), and lists the reference 7-step twice (`153.30`, `153.451`). It lists **no** replicated
reference 64-token run from this session's artefacts, while `ref-profile-repro` exists and is the
7-step one. The consequence claim "the two trees are within **0.3-0.5%** (157.34 vs 157.81)" gives a
range whose low end (`0.30%`) comes from `157.344` and whose high end (`0.5%`) comes from **nowhere
in the table** — recomputed, `(157.81 - 157.344)/157.344 = 0.296%` and
`(157.81 - 157.344)/157.81 = 0.295%`. Both are 0.30%. There is no 0.5%.

Settled by: the table's own four numbers.
Fix: "within 0.30% (157.34 vs 157.81)" and delete the range.

### T5 — Medium — the clocks row states governors the artefact does not record, and omits the
### winding that matters

Location: line 68.

`initial_clocks` in `ref-profile-repro/report.json` holds six **frequencies** and no governor.
`AGENTS.md` records that the rknpu driver drops the NPU to 800 MHz under load; `steady-7step` and
`steady-hot-our` both carry `npu_governor: "rknpu_ondemand"` explicitly and `trial_clock_drift_hz`
all-zero, so ours is evidenced. The reference artefact has no equivalent field, so "NPU 1 GHz"
for the reference is a start-of-run reading, not a verified invariant.

Settled by: `report.json` `initial_clocks` (no governor keys) vs `steady-7step/report.json`
`clocks_start.npu_governor`.
Fix: "reference: start-of-run frequencies (`initial_clocks`), governor not recorded; ours: pinned
with per-trial drift 0 Hz".

### T6 — Medium — "The retime child reads 6.0152-5.9992 at 69-83 C" is not in this session's
### artefacts and is presented as a reading

Location: lines 54-56. `ref-7step/` exists and was not opened by this audit. The claim is
**not independently checked**. It is also self-refuting on its face: `166.2-166.7 ms/token` is
`1000/6.0152 = 166.24` and `1000/5.9992 = 166.69`, i.e. the *lower* tok/s gives the *higher* ms —
so the ranges run in opposite directions and the sentence as written pairs the two ends wrong.

Settled by: `docs/rknpu/results/ref-7step/benchmark.json` (not read).
Fix: read `ref-7step/benchmark.json`, quote the four numbers in one direction, or drop the sentence.

### T7 — Low — "1,421 = 203 x 7" is presented as `ref-profile`-specific but holds for both runs

Location: line 39 and line 66. `ref-profile` (`5 runs`) and `ref-profile-repro` (`5 runs`) both log
`decode_submits: 1421` on every trial; `steady-7step` logs `decode_per_token: 203.0` with
`generated_tokens: 8`. So `203` per step is a property of **both trees**, which is the point being
made ("both protocols count 203 submits per step") and is correct.

### T8 — Low — the 153.20 derivation trail is to a session row range, which is not auditable

Location: lines 3-4 ("rows 50386-50408"). No artefact under `docs/rknpu/` holds that range, so this
is **not independently checked**. It is a provenance pointer, not a measurement, and should be
labelled as such so a later reader does not treat the row range as a citable source.

---

## 4. Cross-document findings (two values for one quantity)

| # | quantity | values | where | severity | settle |
| --- | --- | --- | --- | --- | --- |
| X1 | `2560x4096` delta | `+4.90` (`decomposition-inmodel.md:39,79`; `target-provenance.md:77`) vs recomputed `+4.9056` | both docs | Low | consistent at 2 dp; no fix |
| X2 | submit total after split | `136.43` projected (`decomposition-inmodel.md:91`) — no conflicting value, but `k-split-gate.md:4` implies `157.55 -> ~152.7`, i.e. `-4.85`, against the projection's `-4.80` (`157.55 - 152.75`) | `k-split-gate.md:4` vs `decomposition-inmodel.md:92` | Medium | delete the `~152.7` in `k-split-gate.md` |
| X3 | what the 176.7 us is | `k-split-gate.md:3-4` quotes it beside an in-model 403.4; `decomposition-inmodel.md:81` labels it standalone | both | Medium | see K10 |
| X4 | "split is exact" | `k-split-gate.md:108,129` and `target-provenance.md:83` generalise a **ChatGLM3-6B** claim to the Qwen3.5-4B precedent, whose run is `k_split_layers: 0` | both | High | see K6 |
| X5 | reference protocol name | "2+5 trials, 7 decode steps" (`target-provenance.md:10,19,32`) vs "2+5 trials, 128 prompt, 8 tokens" (`:22`) | one doc | Medium | see T2 |
| X6 | `ref-profile` 7-step tok/s | `6.5233` (`target-provenance.md:6`) — `ref-profile/report.json` `median_decode_tps = 6.52326870121073`, consistent | — | Low | no fix |
| X7 | residual "certified 16.33" vs "16.32 ours / 16.34 ref" | `decomposition-inmodel.md:26` and `:69` use both for different runs; the doc says which | — | Low | no fix, correct as written |
| X8 | reference decode-domain count | `1` (`steady-census-submit.log`: one `2560_4096` row) vs `2` (`ref-profile-repro` profile: `ROCKCHIP` + `ROCKCHIP:1`) | `decomposition-inmodel.md:31-33` | Low | see D5 |

### Projections not labelled

The three projection rows in `decomposition-inmodel.md` §4 are labelled `**projected**` in bold —
compliant. The only unlabled projection is `k-split-gate.md:4`'s `~152.7` (X2). No projection appears
in `target-provenance.md`.

---

## Verified list (independently recomputed from the named artefact)

| claim | artefact | result |
| --- | --- | --- |
| census `submit-only total 141.231` | `steady-census-submit.log:2` | confirmed |
| `sum(profile.ms)/46 = 137.107` | `ref-profile-repro/report.json` profile, `runs: 46` | confirmed (`137.10670`) |
| `141.231 - 137.107 = +4.124` | both | confirmed |
| per-row sum `141.2263`, `delta +4.1257` | census + profile | confirmed; doc's 0.005 ms caveat is right |
| `2560x4096` delta `+4.90` | 96 x (403.4 - 352.3) us | confirmed (`+4.9056`) |
| six other rows `-0.78` | | confirmed (`-0.7799`) |
| residuals `16.32` / `16.34` | `157.55-141.231`, `153.451-137.107` | confirmed |
| measured wall gap `+4.10` | `157.55-153.451` | confirmed (`4.099`) |
| certified `158.021`, submit `141.688`, `+4.58`, residual `16.33`, `unclassified 13.89` | `steady-fused2/report.json` | confirmed (all three trial submits match) |
| certified pair not mixed into 7-step | the doc | confirmed by reading |
| reference `352.3` = pooled mean of 346.012 / 365.625 over 65 / 31 calls | profile | confirmed |
| reference `24384x2560` = `1967.8 us` | profile (460 calls / 46) | confirmed |
| reference `4480x2560` = `377.8 us` | profile (46 calls / 46) | confirmed |
| control step hashes, abs-sums, max, argmax (3 steps) | `k-split/ref/fused-decode.npy` + `fused.json` | confirmed exactly, including `logits_sha256` `5c10335f…` |
| gate-control `GATE OK`, `STRICT reference OK`, `3 ids identical` | `gate-control.log:15-16` | confirmed |
| gate-split1 `0d7c1118a043e85a`, abs-sum `377059`, `GATE INVALID`, `rc=2` | `gate-split1.log` | confirmed |
| `{1}` step-1/2 hashes are in the log but not in the doc | `gate-split1.log:6-7` | noted |
| probe `scale=0.0155481054`, `planes==expected True`, `output==expected True`, `max|diff|=0`, `unsplit==split False 0.263119`, `unsplit==host False` | `probe-split1.log:3` | confirmed |
| payload diff `off=0.0156403799`, `equal=False`, `487/4096`, `first=0` | `probe-payloaddiff.log:3` | confirmed |
| withdrawal wording matches the payload-diff line | `decomposition-inmodel.md:99-101`, `k-split-gate.md:81-87`, `k-split/gate.md` "Next" | confirmed; all three say the off arm read a different activation |
| `measured_ids_identical: true` | retime receipt `metrics` | confirmed |
| no `ONPU_INT8_K_SPLIT` in command | retime receipt `command` | confirmed |
| `effective_environment` has 41 keys, no `ONPU_INT8_K_SPLIT` | retime receipt | confirmed |
| `timing_validity: PASS` | retime receipt (top level) | confirmed |
| `k_split_layers: 0, grouped_split_layers: 0` | `ref-profile-repro/run.log:1` | confirmed |
| `run.sh` exports no `ONPU_INT8_K_SPLIT` | `run.sh` | confirmed (grep count 0) |
| plan.md sentence on the ChatGLM3 K-split | `~/oNPU/plan.md:1132-1134` | confirmed verbatim, with the elisions in K6 |
| archive `_split_payload` copies header + part codes per part | `~/tinygrad/tinygrad/llm/kernels/rockchip_int8.py:304-312` | confirmed |
| archive `_sum_k_parts` sums raw planes, one dequant | same file `:408-418` | confirmed |
| `1000/6.5233 = 153.297`; `157.344-153.297 = 4.04`; `1000/6.5167 = 153.451` | arithmetic | confirmed |
| `1421 = 203 x 7`, `1624 = 203 x 8`, `12789 = 203 x 63` | `ref-profile*` / `steady-7step` / `steady-fused2` | confirmed |
| `steady-7step` `6.3471`, `decode_per_token 203`, `decode_npu_ms_per_token 141.3-141.6` | `steady-7step/report.json` | confirmed (141.3/141.4/141.3/141.3/141.4) |
| `steady-fused2` `12789` submits = `203 x 63`, `median_decode_ms 158.021` | `steady-fused2/report.json` | confirmed |

## Open list

1. **`K_SPLIT_4096` value in the `{1}` gate run** (K1). The log's constants block, the doc's
   reproduction block and today's working tree give three different stories. Until this is settled,
   the `GATE INVALID` at `({1})` is attributable to the constants block as written, not to
   `K_SPLIT_4096 = True`.
2. **Which kernel the standalone byte-equal gate compared** (K5). `_fused_split_pair` vs
   `packed_matmul_int8_fused` is one pair; the in-model path at `2560x4096` may not be that pair.
3. **No artefact for bisect arms other than `{1}` and all-32** (K2). Six abs-sums and hashes are
   unverifiable.
4. **`ref-7step/benchmark.json` unread** (T6) — the 6.0152-5.9992 / 69-83 C row.
5. **Session rows 50386-50408 unread** (T8) — the 153.20 trail.
6. **`decomposition-vs-ref.md` still carries the sections this doc replaces** (D4).
7. **No replicated reference 64-token run is in `target-provenance.md`'s table** (T4), so the
   "within 0.3-0.5%" comparison rests on one reference number and one of ours.
8. **The `2560x4096` fix is not established as a delivery difference** (K6). The archive's per-part
   payload is stride 2048; ours is stride 4096. A stride difference is consistent with *every* probe
   result in this file and is not excluded by any of them.
