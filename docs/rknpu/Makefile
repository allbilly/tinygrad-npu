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
ITERS   ?= 20

.PHONY: help commands smoke gate gdn-parity capture census bench-attn ablate bench-split pool-cost weight-placement inputs reach prefill-ab

help:
	@echo 'RK3588 decode targets (all run with $(ENV)):'
	@echo '  smoke              NPU smoke test: max_abs_err must be 0.0000'
	@echo '  gate               bitwise parity, prefill + 3 greedy steps (fp16 vs frozen cast path)'
	@echo '  gdn-parity         16 greedy tokens, fused GDN norm+gate on vs off (occam: numerical change)'
	@echo '  capture            per-kernel source+timing capture -> docs/rknpu/results/$(NAME)'
	@echo '  census             per-kernel ms by arm (attention/fp16 arms)'
	@echo '  bench-attn         decode-attention kernel bench, ABBA, ROUNDS=$(ROUNDS) ITERS=$(ITERS)'
	@echo '  ablate             exp2 / Q8-load ablations for the elementwise+reduce kernels'
	@echo '  bench-split        per-kernel 4-way split ratios (bitwise checked)'
	@echo '  pool-cost          rk_run dispatch floor, no-op parts'
	@echo '  weight-placement   ffn_down weight base-offset sweep (device timing)'
	@echo '  inputs             per-call argument numels/offsets from replay_c per_call'
	@echo '  reach              does thread_split.transform see the decode kernels'
	@echo '  prefill-ab         prefill A/B for FUSE_QKV_GATE'

commands:
	@for t in smoke gate gdn-parity capture census bench-attn ablate bench-split pool-cost weight-placement inputs reach prefill-ab; do \
	  echo "== $$t"; $(MAKE) -n $$t | grep -v '^make' | sed 's/^/   /'; done

smoke:
	cd $(ROOT) && $(ENV) $(PY) extra/rockchip/smoke_matmul.py

gate:
	cd $(ROOT) && $(ENV) $(PY) extra/rockchip/ab_attn_kv.py 0

gdn-parity:
	cd $(ROOT) && $(ENV) $(PY) docs/rknpu/results/split-bench/parity_gdn.py

capture:
	cd $(ROOT) && $(ENV) $(PY) extra/rockchip/dump_decode_kernels.py --out docs/rknpu/results/$(NAME)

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

prefill-ab:
	cd $(ROOT) && $(ENV) $(PY) extra/rockchip/prefill_ab.py
