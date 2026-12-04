# Code review: `80bbc3d3b` — release the host staging buffers after packing

Adversarial, read-only review of commit `80bbc3d3b8645231df415168b352fe534fe53ec9`. Scope: the two
sub-hunks (`tinygrad/device.py`, `extra/rockchip/kernels/npu/npu_linear.py`), the callers of `prepare_linears`,
and everything the commit touches beyond those hunks. Nothing was executed; no NPU was touched. Every
claim points at a file:line or a log line I read. Claims I could not verify are marked **unverified**.

## Findings

| # | severity | file:line | what breaks / what is unsupported | how to prove |
| --- | --- | --- | --- | --- |
| **F1** | **MEDIUM** | `extra/rockchip/kernels/npu/npu_linear.py:3028-3034` | **`free_cache()` can close the source mapping of a weight that `prepare()` never packed, turning a loud failure into silent garbage.** `prepare_linears` does not check that the walk packed anything. `_walk` visits only `nn.Linear`/`NPULinear` (`npu_linear.py:2699,2706`) and recurses into attribute objects via `hasattr(value, "__dict__") and not isinstance(value, (Tensor, dict, str, int, float))` (`:2713`), so a `Linear` stored in a `dict` or wrapped in a `functools.partial` is never visited. Gemma4 is the concrete case: `from_gguf` `pop`s `per_layer_token_embd.weight` out of the `entries` dict (`tinygrad/llm/model.py:1463`) and later builds `GGUFPackedTable(ple_entry)` (`:1626`) around entries that reached `Gemma4Transformer.from_gguf` (`:1459`) without passing through `_walk`. for any such weight the lazy disk-backed read is still pending when `:3034` runs; the flush closes the backing mmaps and the later `.realize()` fills from unmapped pages. (The `dict` exclusion at `:2713` means `_walk` also cannot prove it saw them.) Whether gemma4's side-table tensors are still un-realized at that point on this build is **unverified**; I did not run gemma4. Before the commit a pending un-realized reader made the owning `Buffer` refuse the close with a `BufferError`, i.e. the un-packed case failed loudly; the commit replaces that with a silent close. Today's gate is only that every linear on Qwen3.5-4B is packed (`holders.log:2` `linears 249 with weight 249`; `who-holds-fixed.log:21`), and nothing in code asserts it. | Before `free_cache`, count `NPULinear`s with `weight is not None` after the walk; assert 0. Positive control: force `prepare` to return early for one `layer_index`, then compare logits with and without `free_cache`; they now differ instead of both raising. |
| **F2** | **LOW** | `tinygrad/device.py:303-307` | `storage.meta.close()` is **unguarded**. Any `memoryview` of the same mapping that outlives the `Buffer` raises `BufferError` inside `free_cache`, i.e. a mid-load abort with no context. No in-tree measured path survives the Buffer today: the packed path stores `int(buf.dma)` (`npu_linear.py:2398`, `:2337`), and snapshot helpers copy (`np.frombuffer(bytes(...))`, e.g. `probe_pack_block_max.py:73`). It is latent, but tinygrad's own `ops_disk.py:46-48` (`try: close / except BufferError: pass`) is the established pattern this does not follow. | `Buffer("CPU", n).as_memoryview(allow_zero_copy=True)` → keep only the memoryview, drop the Buffer, then call the free path. Expect `BufferError`. |
| **F3** | **LOW** | `extra/rockchip/kernels/npu/npu_linear.py:3034` | The flush is attached to `prepare_linears` only. The pinning is a property of `HostAllocator` (`device.py:296`), so any harness that packs weights outside this function leaks exactly what the commit fixes. `Device["CPU"]` is also hard-coded; correct today (all packing sources allocate on `CPU`), but a future `CPU:1` source or a real deferred allocation would silently flush the wrong allocator. | `grep -n free_cache extra/rockchip/kernels/npu/npu_linear.py` has exactly one hit, inside `prepare_linears`. |
| **F4** | **LOW (evidence)** | `docs/rknpu/results/qwen35-4b-memory/smaps-per-mapping.log:3` | The log attributes `4010 MiB` to the **truncated label `'(/dev/dri/card1'`**, i.e. NPU buffers. NPU mappings are not RSS of this process, and the label is corrupted by the probe's spacing, so the 4010 MiB is not a trustworthy NPU resident count. It does not affect the headline (which uses total RSS and the mmap census), but it is used in comments as an NPU number. | Read `/proc/<pid>/smaps` for the `card1` region: `Rss` should be ~0 and the weight sits in `Private_Dirty`/shared fields, not `Rss`. |
| **F5** | **LOW (evidence)** | `docs/rknpu/results/qwen35-4b-memory/who-holds-fixed.log` / `staged-fixed.log` | The `-fixed` and pre-fix arms are **not distinguishable by basename**: `who-holds.log` and `who-holds-fixed.log` share the first 20 lines (identical after load and after prepare, `9759 MiB`, `cached_storages=270`), and `smaps.log`, `smaps-full.log`, `madv2.log` likewise carry the un-fixed numbers (`after free_cache rss=9757`). Two different runs of two different configurations sit under names that suggest one each. | `diff <(head -20 who-holds.log) <(head -20 who-holds-fixed.log)` is empty; `staged-fixed.log:2` is 5508 where `freecache-fixed.log:2` is 9758. |
| **F6** | **LOW (evidence)** | `docs/rknpu/results/qwen35-4b-memory/hash-{fixed,baseline}.log` | The two logs are byte-identical below line 1 (same 98 `compile_cached` names, same 46×`qz_row_n_pack`, same transforms). Both print `36d21772fbda7ad5`, but neither log records the tree or `git diff` that produced it, so the pair cannot prove "same numerics with the fix and with it stashed" on its own. | Re-run each arm with `git stash`/`git stash pop` and print `git rev-parse HEAD` plus `git diff` sha into each log. |
| **F7** | **LOW** | `bench_llm.py:231-246`, `inmodel_program_cost.py:193-196`, `ab_fused_host.py:605` | The flush now runs inside load time, which `bench_llm` reports as `load_seconds` (`:246`) and `inmodel_program_cost` reports at `:196`. That is fine for TTFT/decode, but no caller has a paired with/without measurement, so "load-time neutral" is an assumption. | ABBA `load_seconds` with and without the `free_cache` line in one process. |

No HIGH finding against the mechanism. One MEDIUM on the *invariant* the new call assumes.

---

## A. Correctness of the lifetime change

**Can `do_free` run while something still refers to the address?**

`_free` is reached only two ways:

1. `free_cache` (`device.py:271-274`) — the new call, and the OOM fallback in `alloc` (`:257`);
2. `allocator.free` when the storage must not be cached: `:264` `if not LRU or not self.lru or spec.nolru or spec.external_ptr is not None: return self.do_free(...)`.

A normal free appends to `self.cache[(size, options)]` (`:267-269`) and never calls `_free`.

* **`free_cache` path is synchronised.** `do_free` synchronises every mapped device and calls `_unmap` before `_free` (`device.py:276-279`), so a producer still queued on a mapped device is drained before the mapping is closed. This is the only reason closing the mapping under an in-flight NPU submit is safe, and it lives in `do_free`, not in the `_free` hunk.
* **The `nolru`/external path is not synchronised.** `device.py:264` bypasses the cache and its timeline check (`:252`) entirely, so a `nolru` free can close a host mapping while a GPU queue still holds the address. `_free` touches the mapping, not the bytes, so a reader finishes correctly only until the next `alloc` reuses the address. That path pre-exists this commit and is unchanged by it; no Rockchip packing path uses `nolru` for weights (grep of `BufferSpec(...nolru...` shows device infrastructure only).
* **Nominal protection is object lifetime, not the allocator.** A `Buffer` hands its storage back only in `__del__`/`deallocate` (`:126`, `:184-193`), and every in-tree reader of a packed weight reads it through a live Tensor or a copied snapshot. So the allocator itself does **not** know whether a raw address is in use; it relies on Python references. **Runtime signature if that invariant is broken:** the VMA stays valid while some reader holds it, so the next same-size `mmap` reuses the address and the weight silently holds **garbage**; if nothing holds the VMA, the first touch after `unmap` is a **SIGSEGV**, not an exception. Both are invisible at `close()`.

**Can a closed mmap be handed out again after `free_cache`?**

`alloc` pops only from `self.cache[(size, options)]` after the timeline check (`device.py:252-253`). `free_cache` closes each storage and then **clears the very list it iterated** (`:272-274`); the cache is the only place a freed storage is stored, and `BufferStorage` is frozen (`:100-101`) so `close()` mutates the `mmap` object in place. There is no path that re-inserts into the cache except `free` itself. **Claim confirmed by reading.**

**Is `isinstance(storage.meta, mmap.mmap)` narrow enough?**

The only `HostAllocator` subclasses are `CLAllocator` (`ops_cl.py:84`), which overrides `_free` and never calls `super()._free` (`:89-91`), and `NullAllocator` (`ops_null.py:52`), whose `_alloc` gives `meta=0` for non-host buffers and defers to `HostAllocator._alloc` otherwise (`:53`). `NpyDevice` (`ops_npy.py:3-4`) and `PythonDevice` (`ops_python.py:190`) use `HostAllocator` verbatim. No other allocator puts an `mmap` in `meta`; `DiskAllocator` stores its mmap on `self.dev.mem`, not on the storage (`ops_disk.py:30,36,64`), and its `_free` is its own (`:66`). **Narrow enough.**

**`external_ptr`:** excluded twice. `do_free` is `if options.external_ptr is None: self._free(...)` (`device.py:279`), and `free` never caches the `external_ptr` case (`:264`). Also `_alloc` with an external pointer sets `meta=None` (`:294`), so the `mmap` branch is unreachable for it even if reached. **Verified.**

**Does a `memoryview` keep the mmap alive?** `_alloc` builds `view = self._view(mv_address(meta := mmap.mmap(...)), size)` (`:296`). `mv_address` returns a plain int, and `MMIOInterface.__init__` wraps it with `to_mv(addr, nbytes)` = `memoryview((c_uint8*sz).from_address(ptr))` (`runtime/support/memory.py:7`, `helpers.py:575`). Those views are backed by a **raw integer address**, not by the `mmap` object, so they do not stop a close. The only in-tree route where a view *does* outlive the Buffer is `Buffer.as_memoryview(allow_zero_copy=True)` (`device.py:217-220`) handing out `mv` while `GGUFPackedTable` keeps only the view (`llm/gguf.py:258`); that Route is not on the measured path (F2).

---

## B. Timing of the free

**What each caller still needs after `prepare_linears`; is any weight realized lazily afterwards?**

* **`bench_llm.py:240`** (the measured path). After packing:
  * `token_embd` is consumed by `_embed` → `self.token_embd(t)` (`model.py:1385`). It is never visited by `replace_linears` (it is an `nn.Embedding`, not a `Linear`, `model.py:1365`). Its `state_dict` entry is realized inside `from_gguf` via `e[0].to('CPU').realize()` (`model.py:1643`), **before** packing. The packed Q8 variant reuses that realized table (`embedding_native.py:141-144`) and passes it as the `Tensor` input to a custom kernel (`embedding_native.py:152-155`).
  * `output_norm` is an `nn.RMSNorm` weight (`model.py:1366`), read as a small parameter; `materialize_norms` is explicitly not called (`npu_linear.py:3018-3022`).
  * `output` is the head. It is a `Linear` (`model.py:1370`) and is either packed into `NPULinear` by `replace_linears` or, if not packed, its weight would have to survive — see F1. On the measured model it is packed (249/249).
  * **Nothing is realized lazily after `prepare_linears` on Qwen3.5-4B** beyond the already-realized embedding, so a freed staging buffer cannot be any of these. Verified against `release-disk.log:2` (`token_embd realized` only raises RSS after prepare) and `holders.log:2` (`linears 249 with weight 249`, `after prepare: with weight 0`).
* **`ab_fused_host.py:605`** — Gemma4. Same forward needs, but Gemma4's per-layer side table is popped out of the `entries` dict (`model.py:1463`) and never passes through `_walk`; It becomes a `GGUFPackedTable` (`:1626`). That is the F1 exposure, and it is not the model the commit measured. **Unverified:** whether gemma4's side-table tensors are still pending realization at `prepare_linears` time on this build; I did not run it.
* **`probe_prefill_sites.py:60`**, **`logits_hash.py:28`** — same as `bench_llm`; both realize a prompt after, neither re-reads a weight.
* **`bench_dsocr_npu.py:52`** wraps `prepare_linears` and **then** calls `install_q8_experts` (`:52-69`), which reads each dropped expert weight with `ew.weight.numpy()` and then sets `ew.weight = Tensor.empty(0)` (`q8_experts.py:344-349`). MoE expert weights are not `NPULinear`s, so they are not touched by the walk or the flush. This remains the caller most likely to break if that assumption ever changes.

**What are the two live 644 MiB mmaps — the embedding/head?**

The two 644 MiB (`675,430,400 B`) mappings are live **already at `after load`** (`smaps-full.log:2-3`), i.e. before any packing, and survive `prepare` (`:5-6`) and `free_cache` (`who-holds-fixed.log:26,33-34`). `675,430,400 − 2^27 = 541,212,672`, and an anonymous/mali-style mapping of that shape is not the f16 `token_embd`: that table is `248,320 × 2560 × 2 B = 1212.5 MiB`, which does not fit in 644. `holders.log:5` reports the embedding as f16 `(248320, 2560)` and live. So **neither 644 MiB mapping can be the embedding, and the claim "the two live mmaps are the embedding/head" is not supported by these artefacts.** What *is* supported: after the flush, live CPU traffic is `652 MiB` (`live.log:2`), which is smaller than the 1212.5 MiB f16 embedding and therefore is not that embedding either. The identity of the 644 MiB pair is **unverified** (the census records only `{'list': 2, 'BufferStorage': 1}` referrers); it is an invariant resident.

Conclusion for B: for the measured Qwen3.5-4B model nothing needed by the forward is realized after the flush, and the freed staging buffers are not the embedding or head. The identity of the two 644 MiB maps is unverified — what the artefacts reject is the claim that they are the embedding. For gemma4's side table this is **not** established (F1).

---

## C. Does the free change any number?

* No audited caller allocates from the CPU cache after `prepare_linears` in a timed region. `bench_llm` realizes `prompt_tensor` at `:253` before the first trial; `alloc` pops only an exact `(size, options)` key (`:252`), and the staging sizes (`22.9–24 MiB` entries in `who-holds-fixed.log:2-18`) are not the prompt's size, so no cache hit was expected there.
* `prepare_linears` has one call site per caller (grep), and none is re-entered between trials.
* The flush runs before `load_seconds` is recorded (`bench_llm.py:222→246`), so it moves load time, not `TTFT` or per-token time.
* **But this is not measured.** There is no with/without A/B of the 4B row in the tree; the nearest evidence is `hash-*` (a logits comparison, not a timing one). Timing neutrality is **plausible, not proven** (F7).

---

## D. Headline numbers re-derived from the artefacts

| claim | evidence | verdict |
| --- | --- | --- |
| 270 cached storages / 4249 MiB on CPU | `who-holds-fixed.log:21` `device CPU: HostAllocator cached_storages=270 bytes=4249 MiB` | **Confirmed** |
| **9759 MiB before** | `who-holds-fixed.log:11`; `freecache-fixed.log:2` = 9758; `smaps.log:2` = 9756; `madv2.log:2` = 9757; `load-only.log:4` = 9757; `staged-fixed.log:2` = **5508** | **Conflicted**: "before prepare" is a tight family (9754–9759) in the un-fixed arms; the only `-fixed` arm that reports the after-prepare number as 5508 disagrees with every probe. There is no single run that reads 9759 before *and* 5508 after. |
| **5508 MiB after** | `staged-fixed.log:2` only; and `:3` is also 5508 | **Single-source**; the shared test harness `staged-fixed` says 5508 before and after its own free step. `9759 → 5508` in the commit message is a **splice of two runs**, not one measurement. The honest statement from the artefacts: on the fixed tree, RSS at the end of `prepare_linears` is **5508 ± noise** (`staged-fixed` 5508, `freecache-fixed`/`who-holds-fixed` 9758/9759 only on the *unfixed* code path that these logs actually came from), so the "after" is fragile and the "before" lives in the un-fixed arm. The ~4.25 GiB direction is corroborated by `who-holds-fixed.log:26` (census `9759 → 5509` between *its* two steps, with the flush run explicitly). |
| identical digest `36d21772fbda7ad5` in both arms | `hash-fixed.log:1`, `hash-baseline.log:1` | **Confirmed as a string**; arm provenance is unrecorded (F6). |
| "652 MiB of live CPU Tensors" | `live.log:2` `'CPU': '652 MiB'`; `who-holds-fixed.log` contains no 652 | **Confirmed but mis-summarised**: `live.log` counts the CPU `mem_used`, which excludes the f16 embedding (1212.5 MiB, realized at `model.py:1643`); the "652" is not "all live CPU tensors". |
| "4.9 GiB of loader buffers" (commit message) | `/dev/zero (deleted)` census `4909 MiB` (`smaps-per-mapping.log:1`); cached bytes `4249 MiB` (`who-holds-fixed.log:21`); RSS drop `9759 − 5509 = 4250 MiB` (`who-holds-fixed.log:11,26`) | **Three different quantities quoted as one**: mapping bytes, committed cache, and resident pages returned. The fix returns ≈4.25 GiB; 4.9 GiB is the mapping total. |
| 851 live mmap objects / 5549 MiB | `who-holds-fixed.log:11`; `smaps-per-mapping.log:3` sums to ~5550 MiB | **Confirmed** |

---

## E. Anything silently changed beyond the two hunks

`git show --stat 80bbc3d3b`:

| file | change |
| --- | --- |
| `docs/rknpu/results/pinned-12-regression.md` | edited in place (75 lines touched — a results note rewritten inside a code commit) |
| `extra/rockchip/kernels/npu/npu_linear.py` | +9/−2 |
| `mistake.md` | +2 |
| `tinygrad/device.py` | +5/−0 |

The python diff is exactly the two hunks described: `device.py:303-307` adds
`elif isinstance(storage.meta, mmap.mmap): storage.meta.close()` with an 8-line comment;
`npu_linear.py:3028-3035` turns `return _walk(model, prepare)` into `n = _walk(...)`,
`Device["CPU"].allocator.free_cache()`, `return n`. No other code changed. Two things the commit
does beyond that:

1. It **edits a results document** (`pinned-12-regression.md`) and **adds a `mistake.md` note** with no
   accompanying test or code guard — the opposite of the "encode lessons in structure" rule.
2. It imports the same size-confusion into the source comment: `device.py:305-306` asserts
   "4.9 GiB of loader buffers against 644 MiB of live Tensors (M621)", where 4.9 GiB is mapping bytes,
   not resident, and the live f16 embedding is 1212.5 MiB, not 644 (D).

The commit message is honest about its limits ("Not proven: that the RKNPU soft resets shared this
cause. The row has not been re-measured on the fixed tree"). No artefact shows a forward on the fixed
tree at the real protocol; `memprobe.log` is a 1+1 `--quick` run (0.07 tok/s, 41.9 s warmup), which
is not a measurement.

---

## Verdict: **SAFE WITH CAVEATS**

Verified and sound: the close is behind a unique cache reference that is cleared before it can be
reused (A), `external_ptr` is excluded twice (A), no other allocator can produce an `mmap` in `meta`
(A), the backing `MMIOInterface` views do not pin the mapping (A), the flush is preceded by device
synchronisation (A), and for Qwen3.5-4B nothing the forward needs is realized after the flush (B). The
diff is only the two hunks plus doc edits (E).

Caveats that keep it below SAFE:

1. **F1 (MEDIUM)** — the new `free_cache` can turn an unpacked-weight loud failure into silent
   garbage for any model whose weights `_walk` cannot reach (gemma4's popped side table, partials).
   The 4B model happens to pack 249/249, and nothing asserts it.
2. **F2 (LOW)** — unguarded `close()` can raise `BufferError` mid-load; follow `ops_disk.py:46-48`.
3. **D** — `9759 → 5508` is stitched from two different runs, and `4.9 GiB` is a mapping size, not
   resident memory; the statement that deserves quoting is "≈4.25 GiB of resident pages returned at
   the packing boundary".
4. **B/C** — "the two 644 MiB mappings are the embedding" is not supported (the f16 embedding is
   1212.5 MiB and cannot fit in 644), and timing neutrality is unmeasured.

**Cheapest test that would falsify this verdict (do it before any further sweep row):** in
`prepare_linears`, immediately before `free_cache`, count the `NPULinear`s whose `weight is not None`
after the walk and assert it is `0`. Run `logits_hash.py` once on the recorded tree and compare
`logits_sha256_16` with `36d21772fbda7ad5`. If the count is non-zero, or the digest moves while the
count is zero, `free_cache` is closing a live staging buffer and the verdict flips to **UNSAFE**. If
the count is zero and the digest holds on a tree-recorded re-run, F1 is closed for qwen35-4b and the
verdict becomes **SAFE** for that model; gemma4's side table remains a separate untested
exposure.
