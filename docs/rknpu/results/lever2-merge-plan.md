# Lever 2 — the three K-tiles of `ffn_down` in one submit

*Citations to `split/FINDINGS.md`, `doc-audit.md` or `audit-refdoc.md` resolve via git history; those files were deleted in the docs cleanup because their conclusions were superseded.*

Design only. Nothing here was run: no NPU submit, no benchmark. Every number is
either **measured** (cited artifact) or **derived** (arithmetic shown). The two are
labelled.

---

## Verdict

**Feasible with the existing encoder — yes. A drop-in, no. Worth ~23 ms, not 200.**

| question | answer |
| --- | --- |
| Does it need a new encoder or register program? | **No.** `int8_task_plan_multi` already chains N independent 3-part sources with per-source `m, n, k, lhs, rhs, out`, and each `_int8_matmul_body` bakes its own K into its own 108-register program. 6 sources × 3 parts = 18 bodies = 6 tasks/core, `18 % 3 == 0` |
| Does it need changes elsewhere? | **Yes — three of them.** Payload must hold 3 live regions (today one pooled buffer is time-multiplexed), the plane needs 3 disjoint regions (today one pooled plane is overwritten), and the generated C must dequantise 3 regions summed in tile order |
| Are the 96 `64_2560_4096` calls all `ffn_down` K-tiles? | **No — 64 are, 32 are not.** 32 of them are `o_proj` (n=2560, k=4096, a single tile). `ffn_down` is 3 submits/layer named `64_2560_4096`, `64_2560_4096`, `128_2560_1024` |
| Submits removed | **64** (96 → 32, i.e. 3 → 1 per layer × 32 layers) |
| Expected saving | **64 × 0.3589 = 23.0 ms**, 1,402.60 → **1,379.6 ms** (−1.64%) |
| Can it reach 1.2 s alone? | **No.** It closes 11.3% of the 202.60 ms gap |
| Can *any* amount of merging reach 1.2 s? | **No.** 355 submits × 0.3589 = 127.4 ms is the ceiling of the whole lever class, so 1,275.2 ms is the floor merging can reach |

---

## 1. What `int8_task_plan_multi` actually requires

Quoted from `tinygrad/runtime/ops_rockchip.py`.

| # | requirement | line | source |
| --- | --- | ---: | --- |
| R1 | every source is split into **3 column parts**, computed here and not passed in | 227 | `parts = _matmul_parts(m, n, k, 3, int8=True)` |
| R2 | a source whose `n` does not split 3 ways collapses to **1 part** | 101 | `if len(parts) not in (1,3): parts = ((0,n),)` |
| R3 | each source contributes **one body per core**, so a 3-part source is exactly 3 bodies | 230-231 | `[... for offset, w in parts]` then indexed by `core` |
| R4 | bodies must be ordered **by core, not by source** | 236-237 | `[per_source[src][core] for core in range(3) for src in range(len(per_source))]` |
| R5 | `tasks % 3 == 0`; every core gets `tasks//3` contiguous tasks | 238, 167 | `if len(bodies) % 3: raise ...` / `if tasks%active_cores: raise ...` |
| R6 | the flat task array is split into equal contiguous thirds | 184 | `*((i*(tasks//3),tasks//3) for i in range(3))` |
| R7 | each body carries its **own** `lhs`, `rhs` and `dst` | 230-231 | `lhs_dma`, `rhs_dma + offset*k`, `out_dma + offset*m*4` |
| R8 | the K depth of one body is that body's own business | 124-155 | `_int8_matmul_body(m, n, k, lhs, rhs, dst, stride)` |
| R9 | every body rewrites **every** register in `_MATMUL_REGISTERS` | 155 | `values.get((t,r),0)` — no register is inherited across a link |
| R10 | body legality: `m<=64` when `k>2048` (`128` when `k<=2048`), `k` in `{576,768,1152,2304}` or `512..4096` step 512, `n<=4096` (`8192` if `m==1`), `n%32==0`, `stride==n` | 131-133, 116-121 | `if not (1<=m<=(128 if k<=2048 else 64) and _int8_supported_depth(k) ...` |

Answers to the three sub-questions:

- **Disjoint output ranges: allowed and required.** Nothing in the encoder checks
  overlap; each source's `out_dma` is baked into its body. Disjointness is a caller
  obligation. The region stride is `m*n*4`, **not** `n*4` — the trap is documented at
  `extra/rockchip/kernels/npu/npu_linear.py:723-727` ("the two coincide only at m==1 ... m=64 fails
  with maxdiff ~1.2").
- **3 parts per source: yes, mandatory.** `per_source[src][core]` indexes 0..2, so a
  1-part source raises `IndexError` (the bug recorded in commit
  `c91ba6db9`, item 3). Narrow `n` is therefore not mergeable through this function.
- **`tasks % active_cores == 0` means:** you may only add a source as a *whole* 3-body
  group. It also means the count, not the geometry, is the constraint — which is why
  heterogeneous `k` is expressible at all.

## 2. What the three K-tiles actually share today

This is where the task's premise needs correcting.

| resource | today | consequence for a merge |
| --- | --- | --- |
| payload | `_payload_buffer(dev, rows_total, k)` (`npu_linear.py:604`, pool at 673-678), keyed `(rows_total, k)` | tiles 0 and 1 (both k=4096) share **one** buffer; tile 2 (k=1024) has a different one. Sharing is **time-multiplexed**: each plan quantises its own slice, submits, then dequantises before the next plan overwrites it. It is *not* one shared activation |
| int32 plane | `_plane_buffer(dev, rows_total, n)` (`605`, pool at 681-689), keyed `(rows_total, n)` | **all three tiles share one plane buffer at the same offsets**, overwritten serially. Not "one plane at different offsets" |
| accumulation | `npu_linear.py:857` `acc = piece if acc is None else acc + piece` | the sum is over **dequantised float pieces**, not int32 partials. The dequantise is `dst[j] = (float)src[j]*a*w_scale[...]` (`482-486`) |
| quantise | `475` `signed char *o = codes + (long)row*key.k` → payload row stride is **k** | a merged plan needs 3 code regions live at once |
| second m-half | `609` `self.payload.dma + header + m * row_stride` | see R-4 — this is `m*k` only when the plan's k equals the activation depth |

So the merge is not "collapse three submits that already write one accumulator". It is
"make three regions live simultaneously and sum them on the way out".

## 3. Is it expressible without changing the register program?

**Yes.** Concretely, for `ffn_down` (n=2560, depth 9216, 128 rows) the merged submit is
six sources:

| # | K tile | rows | k | lhs (payload) | rhs | out (plane) |
| ---: | ---: | --- | ---: | --- | --- | --- |
| 0 | 0 | 0-63 | 4096 | `p + 512` | `w0 + col*4096` | `o + 0` |
| 1 | 0 | 64-127 | 4096 | `p + 512 + 262144` | `w0 + col*4096` | `o + 655360` |
| 2 | 1 | 0-63 | 4096 | `p + 525312` | `w1 + col*4096` | `o + 1310720` |
| 3 | 1 | 64-127 | 4096 | `p + 525312 + 262144` | `w1 + col*4096` | `o + 1966080` |
| 4 | 2 | 0-63 | 1024 | `p + 1050112` | `w2 + col*1024` | `o + 2621440` |
| 5 | 2 | 64-127 | 1024 | `p + 1050112 + 65536` | `w2 + col*1024` | `o + 3276800` |

Region arithmetic (derived):

```
header per region   = round_up(128*4, 64)            = 512 B
region 0            = 512 + 128*4096                 = 524,800 B   at 0
region 1            = 512 + 128*4096                 = 524,800 B   at 524,800
region 2            = 512 + 128*1024                 = 131,584 B   at 1,049,600
payload total       = 1,181,184 B      (1.13 MiB, from 0.50 MiB)
half offset         = 64*k  (262,144 at k=4096; 65,536 at k=1024)
plane region        = 128*2560*4                     = 1,310,720 B each
plane total         = 3,932,160 B      (3.75 MiB, from 1.25 MiB)
```

Bodies: `6 sources × 3 parts = 18`, ordered by core → core 0 = sources 0..5 part 0,
core 1 = part 1, core 2 = part 2; `per_core = 6`;
`subcores = (0,0),(0,0),(0,6),(6,6),(12,6)`. `18 % 3 == 0` satisfies R5. Every body is
legal under R10 at `n=864/864/832` (parts of 2560: `round_up(ceildiv(2560,3),32)=864`).

**What does change** (and this is the real cost): the payload layout, the plane layout,
the generated C, the parameter block, and the caller. Not the encoder.

## 4. Exact change list

### C1 — `tinygrad/runtime/ops_rockchip.py`: no functional change

`int8_task_plan_multi` is used exactly as it stands. One optional 1-line diagnostic:
replace the `IndexError` with an explicit check at line 227 —

```python
if len(parts) != 3: raise ValueError(f'merged source does not split 3 ways: {(m, n, k)} -> {len(parts)}')
```

### C2 — `extra/rockchip/kernels/npu/npu_linear.py`: a new K-merged plan

Keep `_FusedInt8Plan` byte-identical so the 1,402.60 source is untouched; add a
sibling, and a keyed entry point.

```python
@dataclass(frozen=True)
class _KTile:
    k: int            # physical K of this weight tile (already 512-multiple / natural depth)
    depth_in: int     # valid activation columns for this tile
    k_offset: int     # column offset in the activation row
    weight_dma: int
    w_scale_addr: int

class _FusedInt8PlanK:
    """One fused INT8 Linear whose K tiles go out as ONE submit.

    Payload: one region per tile, each = a 64-aligned fp32 scale header + rows*k int8 codes.
    Plane:   one rows*n int32 region per tile.  The dequantise sums the regions in tile
    order, which is the order `acc + piece` already uses, so the float result is bitwise
    identical to the three-submit path.
    """

    def __init__(self, dev, m_rows, m_task, n, tiles, column_offset, row_stride, row_offset):
        self.status = ctypes.c_int(0)
        self.shape = (m_rows, n)
        header = round_up(m_rows * 4, 64)
        off, self.region, self.size = [], [], 0
        for t in tiles:                                  # 512, 524800+512, 1049600+512
            self.region.append((self.size, self.size + header))
            self.size += header + m_rows * t.k
        self.payload = _payload_buffer_k(dev, m_rows, tuple(t.k for t in tiles))
        self.out = _plane_buffer_k(dev, m_rows, n, len(tiles))
        halves = m_rows // m_task
        sources = tuple(
            (m_task, n, t.k,
             self.payload.dma + self.region[i][0] + header + half * m_task * t.k,
             t.weight_dma + column_offset * t.k,
             self.out.dma + (i * m_rows + half * m_task) * n * 4)
            for i, t in enumerate(tiles) for half in range(halves))
        cmd, task, tasks, core_mask, subcores, parts = int8_task_plan_multi(dev, sources)
        self.owned = (cmd, task)
        self.key = _FusedKeyK(m=m_task, n=n, m_rows=m_rows, header=header, parts=parts[0],
                              tiles=tiles, column_offset=column_offset, row_stride=row_stride,
                              row_offset=row_offset, payload_size=self.size, out_size=self.out.size,
                              core_mask=core_mask, subcores=tuple(v for p in subcores for v in p),
                              tasks=tasks)
        self.program = _fused_program_k(self.key)
        # 11 slots: the base 9, but slot 2 carries tile 0's w_scale and slots 9,10 carry tiles 1,2
        self.params = UOp.new_buffer("CPU", _PARAMS_K, dtypes.uint64)
        ctypes.memmove(self.params.buffer._buf, struct.pack(
            "<11Q", self.payload.addr, self.out.addr, tiles[0].w_scale_addr,
            ctypes.addressof(self.status), task.meta.obj_addr, self.payload.meta.obj_addr,
            self.out.meta.obj_addr, dev.fd.fd, dev.fused_stats_addr,
            tiles[1].w_scale_addr, tiles[2].w_scale_addr), _PARAMS_K * 8)
```

`_payload_buffer_k` / `_plane_buffer_k` are the existing pools with the tile-count in the
key and the total size above — **not** a re-use of `(m_rows, k)`, or the merged plan
would collide with `o_proj`'s single-region buffer, which has the same `(128, 4096)` key.

### C3 — `extra/rockchip/kernels/npu/npu_linear.py`: the generated C (`_fused_source_k`)

Quantise, three independent calls with three independent scales, same arithmetic as
`_QZ_HELPER`/`qz_row` today (`npu_linear.py:472-477`):

```c
  { const int poff[3]={0,524800,1049600}, kk[3]={4096,4096,1024};
    const int kof[3]={0,4096,8192}, dep[3]={4096,4096,1024};
    for (int t=0;t<3;t++) for (int row=0;row<128;row++) {
      const float *xr = x + (long)(ROWOFF+row)*ROWS + kof[t];
      qz_row(xr, dep[t], kk[t], payload + poff[t] + 512 + (long)row*kk[t],
             (float*)(payload + poff[t]) + row); } }
```

Dequantise, three terms summed in tile order, written once per output element:

```c
  for (int row=0;row<64;row++) {
    float a0=s0[row], a1=s1[row+64*G], a2=s2[row+64*G];
    const int *r0 = raw + 0*128*N + G*64*N + (long)row*864 + 0;
    const int *r1 = raw + 1*128*N + G*64*N + (long)row*864 + 0;
    const int *r2 = raw + 2*128*N + G*64*N + (long)row*864 + 0;
    for (int j=0;j<864;j++) {
      float v = (float)r0[j]*a0*ws0[j];
      v += (float)r1[j]*a1*ws1[j];
      v += (float)r2[j]*a2*ws2[j];
      out[(long)(G*64+row)*N + j] = v;
    } }
```

`#pragma clang fp contract(off)` stays: without it clang fuses `t*a` into an `fmla` and
rounds once where the reference rounds twice (`npu_linear.py:458-461`).

Syncs: 1 × `sync_mem(fd,1,payload_obj,1181184)` before, 1 ×
`sync_mem(fd,2,out_obj,3932160)` after, one `DRM_IOCTL_RKNPU_SUBMIT`.

### C4 — `extra/rockchip/kernels/npu/npu_linear.py:843-857`: the caller groups the tiles

```python
tiles = [(pk, weight, scales) for pc, pk, weight, scales in self.packed if pc == c0]
if self.int8 and len(tiles) > 1 and all(
        len(_matmul_parts(part.shape[0] if part.shape[0] <= 64 else 64, w2, t[1].shape[1]*32, 3, True)) == 3
        for t in tiles):
    piece = packed_matmul_int8_fused_k(dense, tiles, w2, self.device,
                                       m=part.shape[0], row_offset=r0, column_offset=col)
else:
    ... existing per-tile loop, unchanged ...
```

The `merge`/`step` logic at 831-833 stays; the K merge composes with the m-tile merge
because the merged plan takes `m_rows=128, m_task=64` itself.

### C5 — `extra/rockchip/kernels/npu/npu_linear.py:609`: fix the half-offset in the existing path

`+ m * row_stride` must be `+ m * k` (see §7). The new plan uses `m_task * t.k`; the old
path should be corrected in the same commit so the two arms agree.

### C6 — naming

Give the merged program a distinct name, e.g. `rockchip_linear_64_2560_9216k`. If it
keeps `rockchip_linear_64_2560_4096`, every count in this analysis silently changes
meaning and the trace stops being auditable against a 355-submit baseline.

## 5. Parity argument

The natural argument — "integer accumulation is exact and order-independent" — is **not**
the one that applies, and it is worth stating why: nothing accumulates in int32.
Each tile writes its own int32 region and the sum happens after dequantisation, in
float32 (`npu_linear.py:857`, `482-486`). So exactness has to come from somewhere else:

1. **The int32 values are bit-identical.** Each body is the same register program with the
   same `(m, n, k, lhs, rhs, dst)` semantics; the only thing that changed is *which*
   submit carries it. Allocation is unchanged (the same quantised codes and the same
   weight tile), so `src[j]` is the same integer.
2. **The float sum is bit-identical because the order is preserved.** Today:
   `((p0 + p1) + p2)` as three float32 adds in Python/tinygrad. Merged:
   `v = t0; v += t1; v += t2` in C float32, i.e. `((0+t0)+t1)+t2 = (t0+t1)+t2`. `0+t0` is
   exact. The per-term expression is unchanged and `contract(off)` prevents an FMA.
3. **Each output element is written exactly once**, by one (row, column) pair of one
   source. The 18 bodies write 18 disjoint regions (3 tiles × 2 row halves × 3 column
   parts), verified by construction: `out = i*128*n*4 + half*64*n*4 + part_offset*64*4`.
4. **No cross-core reduction.** Each core owns a column range for the whole chain, exactly
   as today (R4), so no column is summed across cores.

So parity is *bitwise*, and the test is cheap: for one layer, run the merged plan and the
three-submit path on the same activation and compare `int32` planes elementwise, then the
final `float` output with `maxdiff`. Expected `0.0`, not `1e-3`.

**Caveat, and it is a big one:** this parity is against the **three-separate-submits**
path, not against today's merged baseline. See §7.

## 6. Expected time

Removed submits:

```
ffn_down today  = 3 submits/layer  (64_2560_4096 ×2 + 128_2560_1024 ×1)
ffn_down merged = 1 submit/layer
layers          = 32
removed         = (3 - 1) * 32 = 64
```

Rate: measured 0.36 ms per submit removed — the m-tile merge took prefill 603 → 355
submits for −89 ms, i.e. `89 / 248 = 0.3589 ms` (`split/FINDINGS.md`, `merge-correct-3plus3`).
Note this is *not* the 0.920 ms the `int8_task_plan_multi` docstring still claims; the
measured number is the one to use.

```
saving     = 64 × 0.3589        = 22.97 ms   -> quote 23.0 ms
prefill    = 1,402.60 - 22.97   = 1,379.63 ms -> quote 1,379.6 ms
             (-1.64% of baseline, 11.3% of the 202.60 ms gap to 1.2 s)
submits    = 355 -> 291
```

Cross-checks:

| quantity | value | basis |
| --- | ---: | --- |
| device wall now | 423.5 ms / 355 submits = 1.193 ms per submit | measured, `ioctlprobe/run.log` |
| implied fixed share | 355 × 0.3589 = 127.4 ms | derived |
| implied per-submit work | 1.193 − 0.359 = 0.834 ms | derived |
| ffn_down share of submits | 96/355 = 27.0% of submits, 4.77 ms/layer of fused wall | trace |

**It cannot reach 1.2 s on its own**, and no merge can:

```
every submit in the trace removed: 355 × 0.3589 = 127.4 ms
floor for the whole lever class:   1,402.60 - 127.4 = 1,275.2 ms
lever 2 contribution:              23.0 ms   (18% of that ceiling)
remaining after lever 2:           1,379.6 - 1,200 = 179.6 ms
```

The remaining 179.6 ms is device execution (423.5 ms of submit wall, of which ~296 ms is
irreducible work at this recipe) plus the host half of the fused call. Adding submits is
not where it lives.

Same lever in decode, where the field is bigger (measured: **307 submits and 143.0 ms of
NPU wall per token**, `scanpool-3plus3/report.json`): `ffn_down` there is 3 submits × 32
layers = 96 submits/token, and an m=1 tile also splits 3 ways, so the same machinery drops
64 submits → `64 × 0.3589 = 23.0 ms` per token → `154 - 23 = 131 ms` → ~7.6 tok/s from
6.48. **Projection, not measured** — decode submits are m=1 and their marginal cost is not
established; measure separately.

## 7. The other geometries — what else can share one submit

Derived from `progcost/trace.jsonl` ordering and counts, which reconcile exactly to the
measured 355:

```
24 GDN layers x 12 + 8 full-attn layers x 7 + 11 lm_head groups = 288 + 56 + 11 = 355
```

| group | geometry | today | mergeable? | removed | ms |
| --- | --- | ---: | --- | ---: | ---: |
| **ffn_down K tiles** | 64_2560_4096 ×2 + 128_2560_1024 ×1 | 96 | yes — 6 sources × 3 parts = 18 bodies | **64** | **23.0** |
| **gate + up** | 64_9216_2560 ×2, consecutive (i=77,78) | 64 | yes — 4 sources × 3 parts = 12 bodies; both read the *same* quantised activation, so one payload region and two plane regions | 32 | 11.5 |
| **lm_head column groups** | 10 × `1_24576_2560` + 1 × `1_2560_2560` — one Linear split into `TILE=24576` groups (`npu_linear.py:25,800`), i.e. 248,320 columns, last in the graph and the only Linear wider than one TILE (inferred from the split, not from the checkpoint's vocab) | 11 | yes — 11 sources × 3 parts = 33 bodies; one input row, disjoint output columns | 10 | 3.6 |
| **GDN `n=32` quads** | 64_32_2560 ×4/layer | 96 | only 3 of 4: each is **1 part** (R2), so a 3-source merge gives 3 bodies = 1 task/core. `int8_task_plan_multi` cannot take them (IndexError); `_encode_task_chain(dev, bodies, 3)` can, called directly | 48 | 17.3 |
| total | | 267 | | **154** | **55.4** → 1,402.60 → **1,347.2 ms** |

Not mergeable: `64_8192_2560` / `64_4096_2560` (in_proj → conv/scan → out_proj, a real
dependency chain), `ssm` scan and elementwise programs (not Linear submits), and
`64_10240_2560` (full-attention qkv, already one submit at n=10240 = 3 parts).

The `n=32` quads need one check first: three sources can only share **one** payload region
if all three read the same quantised activation. If they read different norms, it is three
payload regions — still expressible, just more C.

## 8. Risks and what would invalidate this

| # | risk | severity | test that settles it |
| ---: | --- | --- | --- |
| R-1 | **Heterogeneous `k` in one chain is untested on this device.** Every chain so far is same-geometry bodies. A bad chain is the failure mode that soft-resets the board | high | one merged `ffn_down` shape in isolation, then `smoke_matmul.py`; do not batch it with anything else |
| R-2 | **The 0.36 ms rate may not transfer.** It is an average over submits carrying 3-6 tasks; the merged one carries 18 tasks and 3 plane regions through one `sync_from`. If the fixed cost scales with task count, the saving shrinks | high — this is the whole projection | one 3+3 A/B: baseline vs merged, same envelope |
| R-3 | **`npu_overlap.py` is the natural next lever and it overlaps.** It hides CPU work behind the blocking ioctl; merging 3 ioctls into 1 removes 2 of those windows, so lever 2 + overlap is sub-additive. The 1,402.60 baseline does *not* import it (`bench_llm.py` has no such import), so the 23 ms applies to that baseline only | medium | A/B with the overlap module present before quoting a combined number |
| R-4 | ~~out-of-bounds `m * row_stride` for `ffn_down`~~ **resolved**: measured 61,952 bytes past the allocation and all 163,840 values in rows 64–127 wrong; the second half now starts at `m * k` (`npu_linear.py:729-737`). Parity for this lever can therefore be taken against the normal path, not against a special arm | — | closed |
| R-5 | `PARALLEL_DEQUANT` is **False** in the working tree (`npu_linear.py:491`); if a merged source enables it, both arms must use the same setting or the A/B compares two host configurations | medium | assert the generated source contains the dispatch in both arms |
| R-6 | `_FUSED_PLANS`/`_FUSED_PROGRAMS` keys must include the tile list, or the first plan for `(m,n,k)` is reused with a different tile set | medium | two Linears with the same `(m,n)` but different K-tile counts in one process |
| R-7 | one core now runs 6 tasks back to back (18 total); device work is unchanged but the ioctl timeout is 6,000 ms and the whole chain is one wait | low | measured duration of one merged submit vs the sum of three |
| R-8 | plane memory 1.25 → 3.75 MiB, payload 0.50 → 1.13 MiB per pooled geometry | low | — |

Invalidating outcomes, in order of likelihood:

1. The 3+3 A/B shows less than ~12 ms (half the projection) — the diff is not worth it.
2. Any `DRM_IOCTL_RKNPU_SUBMIT` failure or `RKNPU: soft reset` on the heterogeneous chain.
3. R-4 confirmed **and** its fix changes prefill numerics — then the archived baseline is
   not a valid reference and a new baseline must be measured before lever 2 can be quoted.
4. The merged submit's wall time grows enough that 18 tasks do not fit the same envelope
   as 3 × 6 (R-7).

## 9. Provenance

| claim | source | kind |
| --- | --- | --- |
| 1,402.60 ms, 355 submits | `results/threadsplit/scanpool-3plus3/report.json` | measured |
| 423.5 ms submit wall over 355 calls | `results/threadsplit/ioctlprobe/run.log` (355 calls) | measured |
| 0.3589 ms per submit removed | `results/split/FINDINGS.md` (89 ms / 248 submits) | measured |
| 307 submits, 143.0 ms NPU per decode token | `scanpool-3plus3/report.json` | measured |
| geometry counts, per-layer grouping, ordering | `results/progcost/trace.jsonl` (1,006 programs; 355 NPU submits, 11 of them lm_head column groups) | measured |
| encoder requirements, payload/plane pooling, accumulation order | `tinygrad/runtime/ops_rockchip.py`, `extra/rockchip/kernels/npu/npu_linear.py` at HEAD + working tree | code |
| payload/plane byte layout, 18-body chain, region offsets | arithmetic in §3 | derived |
| 23.0 ms, 1,379.6 ms, 1,275.2 ms floor | arithmetic in §6 | derived |
| `m*row_stride` OOB for `ffn_down` | `npu_linear.py:609` vs `475` vs `_payload_buffer` | derived, **unverified** |
