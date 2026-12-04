"""Compile the fused Linear's emitted source for the shapes the model actually runs.

Two things are checked, because both have silently produced non-compiling or non-loading kernels
before:

  * the quantise dispatch (serial vs rkpool) is present exactly where expected, and
  * the source **compiles** -- for the fp32 prefill key it was written for, and for the fp16-direct
    decode key (`in_half=True`, m=1) that `qz_row_h` was added for. The dtype is part of the ABI
    (`mistake.md` M99), so a source that compiles for `const float *` proves nothing about
    `const __fp16 *`.

Host-only: no device, no NPU, no model load.
"""
import subprocess, sys, tempfile, pathlib
sys.path.insert(0, "/home/orangepi/pr/tinygrad/extra/rockchip")
from kernels.npu import npu_linear as NL

KEYS = {
  # m=64 prefill, ffn gate: the key this script has always used
  "prefill-f32": NL._FusedKey(m=64, n=9216, k=2560, depth_in=2560, header=256, row_stride=2560,
                              row_offset=0, k_offset=0, column_offset=0, parts=((0,9216),),
                              payload_size=64*2560+256, out_size=64*9216*4, domain=0, core_mask=7,
                              subcores=tuple(range(10)), tasks=3),
  # m=1 decode, GDN qkv: the fp16 activation path, three 864-wide tasks
  "decode-f16": NL._FusedKey(m=1, n=8192, k=2560, depth_in=2560, header=64, row_stride=2560,
                             row_offset=0, k_offset=0, column_offset=0,
                             parts=((0, 2752), (2752, 2752), (5504, 2688)),
                             payload_size=2560+64, out_size=8192*4, domain=0, core_mask=7,
                             subcores=tuple(range(10)), tasks=3, in_half=True),
}


def emit(key, par: bool, pool=None):
    NL.PARALLEL_QUANT = par
    if pool is not None:
        NL._pool_addr = lambda: pool
    return NL._fused_source(key)


serial = emit(KEYS["prefill-f32"], False)
assert "rkq_dispatch_t" not in serial, "serial source must not mention the pool"
par = emit(KEYS["prefill-f32"], True, pool=0x7F1234567890)
assert "rkq_dispatch_t" in par and "rockchip_linear_qz" in par, "parallel source missing quantise dispatch"

for tag, src in (("serial", serial), ("parallel", par), ("decode-f16", emit(KEYS["decode-f16"], True, pool=0x7F1234567890))):
    d = pathlib.Path(tempfile.mkdtemp())
    f = d/"k.c"; f.write_text(src)
    r = subprocess.run(["clang","-c","-O2","-nostdlib","-fPIC","-o",str(d/"k.o"),str(f)],
                       capture_output=True, text=True)
    print(f"{tag:11} bytes={len(src):6} exit={r.returncode}")
    if r.returncode: print(r.stderr[:800])
    assert r.returncode == 0, f"{tag} source does not compile"
assert "qz_row_h" in emit(KEYS["decode-f16"], True, pool=0x7F1234567890), "fp16 key did not select qz_row_h"
assert "qz_row_h" not in serial, "fp32 key must not emit the half quantiser"
print("serial bytes:", len(serial), " parallel delta:", len(par)-len(serial),
      " fp16 key uses qz_row_h: yes")
