# INVALID RUN -- do not quote

This is the first NEON quantization attempt, whose `qz_row` used `vmaxq_f32` without a NaN guard.
`vmaxq_f32` propagates NaN where the scalar loop ignores it, so NaN activation lanes produced a NaN
row scale, zeroed every code, and the model collapsed to a repeated token (`248320` x 8). Its
2,680 ms prefill is therefore the timing of a **broken** model and is not comparable to anything.

The valid arms are `neonqz2-3plus3/` (2,773 ms) and `neonqz3-3plus3/` (2,770 ms), which include the
`a != a` NaN guard and whose emitted `qz_row` is bit-identical to the scalar loop over 120 cases.
