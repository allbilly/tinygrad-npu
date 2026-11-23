# DeepSeekOCR expert-GEMV bench and gates

`bench.c` measures the ceiling for the expert GEMV's access pattern before any kernel is written:
896 outputs x 6 experts x 40 Q8_0 blocks, a 78 MB weight buffer with six random expert strides, and
4 threads. Measured 0.35-0.40 ms per call, against 3.26 ms for the four-way-split generated kernel.

    clang -O3 -march=armv8.2-a+dotprod -pthread -o bench bench.c && taskset -c 4-7 ./bench 20 4

`check_body.py` is the numerical gate for `extra/rockchip/moe_q8.py`: it compiles the captured
generated kernel and the rewritten body, calls both on identical synthetic buffers (a real routing
permutation, valid fp16 block scales, random int8 codes) and reports the relative error and the
per-call time.

    .venv/bin/python docs/rknpu/results/moe-gemv/check_body.py

Current: r_896 relative error 8.1e-3, 8.5x faster serial; r_320 9.3e-3, 9.3x faster.

`prologue.c` evaluates the emitted selection prologue on the routing permutation that was dumped from
a live call. It is how the expert indices were established without guessing: for the 64-int table
[1,60,30,19,...] the six chains resolve to 7, 56, 1, 20, 34, 59, which are the positions in that table
of the values 58..63. The generated body computes the same thing; no rewrite needs to know why.
