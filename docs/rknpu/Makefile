# Canonical commands for the RK3588 decode work. Every invocation lives here with its environment,
# so a flag is never retyped from memory. Run from anywhere: `make -C docs/rknpu <target>`.
#
# Why this file exists: `DEV=CPU:CLANG` is required (the default CPU renderer is LLVM and dies in
# LLVMParseIRInContext on this tree's programs), and omitting it cost three runs in one session.
# Same class of error: `pkill -f` matching its own shell, and `MAX_CALLS_PER_SEG` left on for a dump
# that did not need it. See mistake.md M109/M110.

PY      := .venv/bin/python
ROOT    := ../..
ENV     := DEV=CPU:CLANG
NAME    ?= decode-kernels-run
ROUNDS  ?= 5
WARM    ?= 14
SEGS    ?= 1
ITERS   ?= 20

.PHONY: help commands smoke gate gdn-parity capture census bench-attn ablate bench-split pool-cost weight-placement inputs reach prefill-ab ab-gdn-fused ab-swiglu steady-census count-calls submit-split dequant-dot align-test shape-submits task-width

help:
	@echo "RK3588 decode targets (all run with $(ENV)):"
	@echo "  smoke              NPU smoke test: max_abs_err must be 0.0000"
	@echo "  gate               bitwise parity, prefill + 3 greedy steps (fp16 vs frozen cast path)"
	@echo "  gdn-parity         16 greedy tokens, fused GDN norm+gate on vs off (numerical)"
	@echo "  ab-gdn-fused       paired ABBA wall measurement of GDN_FUSED (one process)"
	@echo "  capture            per-kernel source+timing capture -> docs/rknpu/results/$(NAME)"
	@echo "  census             per-kernel ms by arm (attention/fp16 arms)"
	@echo "  steady-census      per-kernel ms at the steady level via RC.CALL_TRACE (no sources)"
	@echo "  inmodel-replay     replay one kernel on its own in-model argument buffers"
	@echo "  inmodel-addr       in-model function by address vs our build, same arguments"
	@echo "  ab-wordload-render in-process ABBA: word-load rewrite at render time"
	@echo "  ab-wordload-build  in-process ABBA: word-load rewrite in replay_c.build, one kernel, parity-checked"
	@echo "  parity-wordload    boundary byte-equality: current vs word-load-rewritten, model's own buffers"
	@echo "  parity-split       boundary byte-equality for split+word-load variants, both kernels"
	@echo "  export-ours        dump our decode-geometry kernel sources and objects"
	@echo "  diff-exports       ref vs ours, per kernel: split status, word-load sites, instructions"
	@echo "  ab-swiglu          in-process ABBA: float4 silu(gate)*up vs tinygrad's scalar E_3072_3"
	@echo "  bench-attn         decode-attention kernel bench, ABBA, ROUNDS=$(ROUNDS) ITERS=$(ITERS)"
	@echo "  ablate             exp2 / Q8-load ablations for the elementwise+reduce kernels"
	@echo "  bench-split        per-kernel 4-way split ratios (bitwise checked)"
	@echo "  pool-cost          rk_run dispatch floor, no-op parts"
	@echo "  weight-placement   ffn_down weight base-offset sweep (device timing)"
	@echo "  inputs             per-call argument numels/offsets from replay_c per_call"
	@echo "  reach              does thread_split.transform see the decode kernels"
	@echo "  prefill-ab         prefill A/B for FUSE_QKV_GATE"
	@echo "  count-calls        NPULinear invocations per shape in one decode step (CPU-visible counter)"
	@echo "  shape-submits      fused submits per weight shape from the generated C, vs the driver counters"
	@echo "  submit-split       one fused submit: ioctl wall vs the driver hw_elapse_time"
	@echo "  task-width         ffn_down 1/2/3-task split at fixed m,n,k (device time, ABBA)"

commands:
	@for t in smoke gate gdn-parity capture census bench-attn ablate bench-split pool-cost weight-placement inputs reach prefill-ab task-width; do \
	  echo "== $$t"; $(MAKE) -n $$t | grep -v '^make' | sed 's/^/   /'; done

smoke:
	cd $(ROOT) && $(ENV) $(PY) extra/rockchip/smoke_matmul.py

gate:
	cd $(ROOT) && $(ENV) $(PY) extra/rockchip/ab_attn_kv.py 0

ab-gdn-fused:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/ab_gdn_fused.py $(ROUNDS) $(ITERS)

gdn-parity:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/parity_gdn.py

capture:
	cd $(ROOT) && $(ENV) $(PY) extra/rockchip/dump_decode_kernels.py --out docs/rknpu/results/$(NAME)

ab-swiglu:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/ab_swiglu.py

inmodel-replay:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/inmodel-replay/replay_inmodel.py

inmodel-addr:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/inmodel-replay/replay_inmodel_addr.py

diff-exports:
	cd $(ROOT) && $(PY) docs/rknpu/results/our-export/diff_exports.py

export-ours:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/our-export/export_our_sources.py

parity-split:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/wordload-render/parity_split.py

parity-wordload:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/wordload-render/parity_wordload.py

ab-wordload-build:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/wordload-render/ab_wordload_build.py

ab-wordload-render:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/wordload-render/ab_wordload_render.py

steady-census:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/steady_census.py $(WARM) $(SEGS)

census:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/attn-port/census.py

bench-attn:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/attn-port/bench.py $(ROUNDS) $(ITERS)

ablate:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/ablate.py

bench-split:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/bench_kernel.py

pool-cost:
	cd $(ROOT)/docs/rknpu/results/split-bench && clang -O2 -o pool_cost pool_cost.c ../../../../extra/rockchip/librkpool.so && ./pool_cost

weight-placement:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/weight_placement.py 10

inputs:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/dump_inputs.py

reach:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/reach.py

align-test:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/align_test.py

dequant-dot:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/dequant_dot.py

align-submit:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/device-row/align_submit.py $(REPS) $(ALLOCS)

submit-split:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/submit_split.py 20

count-calls:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/count_calls.py

shape-submits:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/shape_submits.py

prefill-ab:
	cd $(ROOT) && $(ENV) $(PY) extra/rockchip/prefill_ab.py

task-width:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/task_width.py 10
