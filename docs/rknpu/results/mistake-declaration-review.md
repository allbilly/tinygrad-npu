# Declaration and ABI defects in `mistake.md` — a review of one defect class

Scope: every entry in `mistake.md` (M1–M103, B1–B11, read end-to-end) whose root cause is a
**declaration**: a pointer, scalar or struct field declared or unpacked with a type that does not
match the thing it actually addresses, or a calling convention / ABI that the declaration silently
disagrees with. This is a read-only documentation review — no source was edited, no benchmark run.

The class in one sentence: **the C source compiles, the test at position 0 / shape 0 / one dtype
passes, and the kernel reads a different array than the one it was handed.** Nothing crashes, and a
timing number still comes out, so the defect is discovered late or never.

---

## (a) Entries that are declaration / ABI defects

| id | symptom (one line) | rule it implies | guard installed | where |
| --- | --- | --- | --- | --- |
| **M99** | An **fp16** buffer was bound into a CALL whose emitted C reads `const float *` (slot 1); the kernel read half the bytes and reinterpreted fp16 pairs as fp32, giving 3.5e3 → 3.6e27 in one block | *A dtype a kernel dereferences is part of its ABI.* The declaration `const float *` is a promise the caller must keep — nothing in the runtime checks it | Cast at the boundary + `FUSED_INPUT_DTYPES` Counter incremented per call (prints as "fused input dtypes" in `logits_gate.py`, `decode_gate.py`) — **now a per-dtype kernel instead of a cast** (`in_half` → `__fp16`/`qz_row_h`, `npu_linear.py:914-921`) | `mistake.md` M99, guards table |
| **M35** | `start_pos` passed as a **float** buffer, unpacked with `const int pos = *(*((const int**)args + 3));` → `pos=137` read as `1124663296`, wrote past `scores[CAP]`, SIGSEGV with no Python traceback | *When an ABI type is chosen for a reason, unpack it as that type.* Position 0 hides every scale and offset error | AGENTS "A number is only valid with its conditions" does not cover it; the in-code guard is the comment + development discipline ("test at a **non-zero** position") | `mistake.md` M35 |
| **M34** | Kernel entry declared **seven typed parameters** while `CPUProgram` calls `CFUNCTYPE(None, c_void_p)` — one packed argument buffer; the kernel read garbage and one variant segfaulted | *The calling convention lives in the runtime.* Copy the signature from a working kernel in the same tree: `void entry(void *args)` + manual unpacking | No automated guard. `AGENTS.md` states the layout for the derived kernel (`npu_linear.py` docstrings M99-adjacent), not for hand-written C | `mistake.md` M34 |
| **M62** | Two ABI errors in one entry: `ctypes.cast(rt.fxn, c_void_p).value` is a **thunk, not the code address** (real one is `rt.buf.buf`), and `CFUNCTYPE(None, c_void_p)` called through an emitted `void(*)(U64,U64,U64)` → callee read an address as if it were the packed buffer | *Match the runtime's actual `argtypes` and pack exactly as `Program.__call__` does* | Unbuffered per-call marker so the crash names the call; no type check | `mistake.md` M62, guards table ("emit a marker per call") |
| **M61 (defect 2 and 4)** | (2) `unpack()` allocated **float32** and assigned int32 planes into it, so the kernel read float bit patterns through `const int *`; (4) the kernel indexes a **part-blocked** plane buffer but was handed the unpacked `(m,n)` view — a *layout* declaration mismatch, row 1 read row 0's column 864 | *A buffer's declared layout is part of its ABI, not just its element type.* Consumers take the flat buffer + `key.parts`, never an `(m,n)` reshape | `parity_pack.py:90` asserts planes stay `np.int32`; AGENTS/guards table: "plane consumers take the flat buffer + `key.parts`" | `mistake.md` M61 |
| **M86** | Timing written into `stats[5]` / `stats[3]`, which are the dequantise- and quantise-success counters; an "eighth slot" would have written past `ctypes.c_uint64 * 7` — a **field-offset / struct-width** defect | *Enumerate every live slot of an instrumented struct and grow the allocation on both sides* | Guard is procedural: `grep -n 'stats\['` before writing a field; slot map documented in M86 | `mistake.md` M86 |
| **M49 (defect 1)** | `static int g_x; g_x = 42; &g_x` returns **`0x0`** inside a `jit_loader`'d kernel; a pool that parks workers in a static array can never be woken, and `pthread_create` still returns success | *File-scope (static) storage in a jit-loaded kernel has address 0.* This is an *address-space* declaration defect: the symbol resolves, but to nothing | Probe kernel that writes a static and reads it back must return the written value; AGENTS "NPU device"/guards table | `mistake.md` M49 |
| **M53** | The transform emitted its helper `_group` **before** the entry; `CPUProgram` jumps to **offset 0**, so `_group` — with a garbage group index — was the entry point | *Symbol order in the translation unit is the ABI: the entry is whatever lands at offset 0.* The entry must be the only non-static function | Guard is procedural (M34's rule); M53's own guard is the dispatch counter | `mistake.md` M53 |

### Borderline entry that belongs here

**M6** — "the reference run fails from a driver ABI mismatch" was a **false** ABI diagnosis. The real
cause was a missing per-run configuration variable (`ONPU_NPU_DOMAINS=3`), not a struct-layout
mismatch. It is included only because it is the one place in the ledger where an ABI explanation was
*invented*: the rule it implies is that a struct/driver ABI claim must be checked by driving the
allocator at 2/3/4 GiB, not inferred from a failure. `mistake.md` M6.

---

## (b) Entries that look similar but are not declaration defects

These came up in the search for "wrong type / wrong field / wrong thing passed" and are **not** this
class. Recording them prevents a future reader from widening the class until it means nothing.

| id | why it is not a declaration defect | what it actually is |
| --- | --- | --- |
| M1, M2, M37, M90 | no C type involved | isolated-vs-in-model measurement error |
| M4 | register *values* in a recipe, not type declarations | applying another recipe's measured limit; `banks` collapsing to its floor |
| M5 | a memory ceiling | attributing a crash without its log |
| M7 | a count | stated a number from memory instead of counting |
| M8 | a harness initialisation bug | repeating a subagent's conclusion unverified |
| M10, M11, M24, M41, M48, M50, M51, M58, M59, M63, M64, M72, M82, M83, M85, M87, M94, M100, M102 | protocol / harness identity | comparisons, ABBA validity, knob connectivity |
| M25 | `/proc/pid/stat` is a thread *sum*, but no type is mis-declared | instrument denominator (a per-thread ratio that exceeds 1) |
| M30, M103 | Python module identity (`from X import y`, two module objects) — the *name* is right, the *binding* is stale | monkey-patch / import-root defects |
| M31 | an arithmetic constant shared by candidates | kernel identification |
| M33, M98 | a readout that is empty rather than mistyped | non-degenerate-instrument failure |
| M36 | a dim picked by tuple position (`q.shape[2]` is T, not D) — a **reference-script indexing** error, not a kernel declaration | numerical reference bug |
| M38, M57 | sampled ids as an oracle | oracle validity |
| M39 | `a < a` NaN predicate | logic error in a guard, not a type |
| M40, M14 | process matching | `pkill -f` matching itself |
| M44, M45, M46, M47 | geometry and plan-field wiring (`m_rows` not passed) — adjacent to ABI, but the *declaration* is right and the *value* is wrong | silent-zero half-output |
| M55, M60, M69, M70, M71, M74–M81, M84, M88, M91, M92, M93, M95, M101 | attribution and arithmetic | row definitions, overlaps, units |
| M89 | generated-text delimiters | balanced-scanner parsing (text, not types) |
| M9, M13, M15, M16, M17, M18, M19, M22, M23, M26–M29, M32, M42, M43, M52, M66, M67, M73, M75, M96, M97 | run/reproduce/config | which command, tree, or wiring form ran |
| M20, M21 | affinity | deliberate pinning misread as a bug |
| B1–B11 | environment properties | archive, driver, thermals, kernel availability |

**M44 is the closest miss:** `if (qfp(...) != 0)` and a `_FusedKey` field are a *plumbing* error, and
`m_rows` is a field of a struct — but the struct is a Python dataclass, its declaration was correct,
and the defect was that a consumer read `m` where `m_rows` was meant. Wrong field, not wrong type.

---

## Which installed guards would have caught this class

Judged against what is actually in the tree, not what the ledger says should be.

| guard | would it catch a declaration/ABI defect? |
| --- | --- |
| **Process boundary parity** (`parity_fused_linear.py`, `parity_pack.py`, "function-boundary parity check") | **Yes**, for the int8 Linear path — it compares the kernel's own output bitwise against the path it replaced. This is the only structural (non-procedural) guard that can catch M61/M99. |
| **`parity_pack.py:90`** `assert g_planes.dtype == np.int32 and u_planes.dtype == np.int32` | **Yes**, for M61(2) specifically — it is a direct element-type assertion at the boundary. |
| **`FUSED_INPUT_DTYPES` counter** (`npu_linear.py:893/911`, printed by both gates) | **Partially.** It makes the arriving dtype *visible*, so M99 becomes observable — but nothing compares it to the dtype the plan was built with. A plan built for `float` fed a `half` buffer still only changes a Counter; the counter does not fail the run. Since M99's fix it is a per-dtype kernel (`in_half`), so the Counter is now corroboration, not the gate. |
| **Capability gates in `swiglu_native.py:54` and `sigmoid_native.py:63`** (`if x.dtype != dtypes.float ... return None`) | **Yes, by construction, for those two kernels only** — a non-fp32 tensor declines to use the fast path. This is the model to copy; it is not generalised to `attn_native`, `argmax_native`, `embed_native`, or `attn.c`. |
| **`logits_gate.py` / `decode_gate.py`** | **No** — a dtype-manifest kernel can produce a wrong-but-finite model output whose digest simply differs from a stored reference; M98 showed the gate was hashing zeros for a whole session, so its diagnostic power for this class is nil until the reference is trustworthy. |
| **Smoke test `smoke_matmul.py`** | **No** — it checks the NPU GEMM, not the host kernels, and feeds the dtype the recipe expects. |
| **`check_fused_src.py`, `deadcode_scan.py`** | **No** — source-text checks; they can see a `const float *` but not the buffer bound to it. |
| **M35's "test at non-zero position"** | **Yes**, for M35 — position 0 is the only value where a float 0.0 read back as int 0. Nothing enforces it; `attn_case.py` takes `pos` from argv and defaults to 0. |
| **M34's "copy the signature from a working kernel"** | **Yes** by review, but it is a habit, not a check. Note `attn.c` as committed already follows it (`void rockchip_attn(void *args)`, every helper `static`). |
| **M62's per-call marker** | **Only for crashes.** A wrong-but-in-bounds read (M99) runs to completion. |
| **`mistake.md` "Guards now installed" table** | **No** — it carries M99's rule and M61's/M86's/M62's rules, but M34, M35 and M53 (three of the eight entries above) have **no row** in the table at all. |

### The gap, stated plainly

Every declared guard for this class is either (i) a process-boundary parity compare that only exists
for the fused int8 Linear, or (ii) a capability gate written one kernel at a time, or (iii) a
procedural habit in a comment. **Nothing in the tree derives the expected argument types from the
plan and asserts them against the buffers actually passed.** In this tree the ABI is implicit: the
`UOp.placeholder(shape, dtype, slot)` in the generated source declares `dtypes.float` "for shape/ABI
purposes" (M99), and `exec_kernel` resolves each slot to whatever the caller handed over. So the
declaration and the buffer are checked against each other by nothing.

---

## Reviewer checklist for any new C kernel patch

Run these in order; a pass on 1–4 is cheaper than a debug cycle, and 5–8 are the ones that catch what
compiles.

1. **One packed argument, unpacked by hand.** Entry is `void name(void *args)`, every helper is
   `static`, and the entry is the **only non-static function** in the object. Check with
   `awk '/^[a-z].*\\(/ && !/static/' file.c` — expect exactly the entry. (M34, M53)
2. **Slot map on paper before code.** Write the list `slot → (role, element type, length, owner)` as a
   comment at the top of the kernel. Every slot the C unpacks has a line; every line has a caller that
   passes exactly that. (M34, M61, M86)
3. **Each slot is unpacked as the type the caller chose.** If a value crosses as `float` in Python, it
   is read as `float` in C — not `int`. If a position or length could be non-zero, the test must be at
   a **non-zero** position. (M35)
4. **Dtype gate at the Python boundary.** The wrapper that binds the buffer asserts
   `x.dtype is <the type the emitted C dereferences>`, or emits a per-dtype kernel (`__fp16` vs
   `float`) and keys the program cache on that dtype. Returning `None` from a capability gate
   (as `swiglu_native` does) is preferred to a silent cast. (M99, M61)
5. **Layout, not just element type.** If the kernel indexes a part-blocked or padded buffer, the
   caller passes the flat buffer **plus** the part/pad description; it never passes an `(m,n)` view.
   State the stride arithmetic in a comment beside the index expression. (M61)
6. **No file-scope state.** `static` variables in a jit-loaded kernel live at address 0. Any worker
   pool, dispatcher address or cached scratch must come in as an argument or be a separate `.so`.
   (M49)
7. **Struct fields: enumerate before writing.** Before touching an instrumented struct, print every
   slot the producer writes and every slot the consumer reads (`grep -n 'stats\['`); grow the
   allocation on both sides rather than reusing a slot. (M86)
8. **Boundary parity at the dtype the model actually passes.** Compare the new kernel bitwise against
   the path it replaces, with the input dtype taken from the model at that call site — not from the
   test's convenience. Feed it once with the wrong dtype and confirm it is **rejected**, not silently
   reinterpreted. Count the dtypes that arrive and print the counter. (M47, M99, M98)
9. **Report which of these you actually ran.** A declaration defect does not raise; it produces a
   plausible number. The only defence is to say which check fired, not that the tests passed.

---

## Tree audit: every decode-path kernel's bound dtype vs its C declaration

The review above is about the ledger. This is the same question asked of the tree: for each custom
kernel actually on the decode path, what dtype does the Python side bind, what does the C side
declare, and is anything checking they agree?

| kernel | python binding | C declaration | check |
| --- | --- | --- | --- |
| `attn_native` | out/q/pos `float`, kv `half` | `float *` / `float *` / `float *` / `const __fp16 *` | **gated** (`attention()` raises on non-half KV) |
| `scan_native` | all seven `float` | `float *` / `const float *` | **gated** (added 2026-11-20; raises on any non-float slot) |
| `argmax_native` | logits `float` → `int` out | `float *` | gated in `supported()` |
| `embed_native` | out `float`, w `half`, idx `int` | `__fp16 *` / `int *` | gated in `supported()` |
| `swiglu_native`, `sigmoid_native` | `float` only | `float *` | gated on `dtype != dtypes.float` |
| `npu_linear` fused | out `float`, in `half` or `float`, params `u64` | selected by the `in_half` plan key (`qz_row` vs `qz_row_h`, `const float *` vs `const __fp16 *`) | correct **by construction**: the dtype is part of the cache key, so a mismatch builds a different plan rather than reinterpreting bytes |
| `thread_split` transforms | operate on emitted C text | no buffer binding | n/a |

Two findings came out of this audit and are fixed:

1. **`scan_native` had no dtype gate** — seven `float` placeholders, 24 calls/token, and a half
   tensor would have been reinterpreted silently. Now raises. Verified against the live path with
   a `--quick` smoke: `283 submits/token, 801 tasks/token`, no raise.
2. **`scan_native`'s state slot was declared `const float **` while the kernel mutates it.** The
   new `-Werror=incompatible-pointer-types` caught this as a build failure; fixed at the
   declaration, not by relaxing the flag.

Residual risk, stated rather than hidden: the gates are per-kernel and hand-written. A new kernel
gets one only if its author adds it. The compile flag is the only *automatic* guard, and it only
sees declarations that are already wrong relative to a typed pointer expression — it cannot know
what dtype the caller will bind.
