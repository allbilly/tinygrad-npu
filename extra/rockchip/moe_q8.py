#!/usr/bin/env python3
"""Hand-written int8-dot bodies for DeepSeekOCR's expert GEMV kernels.

The emitted kernels are scalar Q8_0 code: per output row, 6 experts x 40 (gate/up) or 28 (down)
blocks, each block 32 separate byte loads routed through `(float)(__fp16(scale * code))`. Decode:
`r_896_6_40_32` and `r_320_6_4_28_32`, together 128 ms of a 146 ms step after the 4-way loop split.
Prefill: `r_<tokens>_896_6_40_32` and `r_<tokens>_320_6_4_28_32`, with the same maths inside a
per-token loop.

Measured ceiling for the same access pattern (same buffer size, 6 random expert strides, 4 threads):
0.35-0.40 ms per call, against 3.26 ms for the split generated kernel - memory-bound at ~18 GB/s.

What is kept: the emitted prologue verbatim. It resolves the six expert indices from a 64-entry
routing permutation and runs once per call (decode) or once per token (prefill), not per element.
Only the output loop is replaced.

What changes numerically, decided explicitly rather than assumed:

  * activations are quantised to int8 once per call, one symmetric scale per activation row;
  * the per-block dot is int8 x int8 -> int32, dequantised once per block by the block's fp16
    weight scale and the activation scale.

So the product is no longer rounded to fp16 before the multiply, and the 32-term sum is reassociated
into four 8-lane groups. This cannot be bitwise-equal to the generated body, so the gate is the
relative error against the generated kernel on identical buffers
(docs/rknpu/results/moe-gemv/check_body.py: 8.1e-3 and 9.3e-3) plus the model's own output. The dense
Linears in this model already run on int8-quantised activations, so this is the arithmetic class they
use, not a new approximation for the model as a whole.

Only *types* may precede the entry function: CPUProgram jumps to offset 0, and a definition there
shifts the entry (the measured "entry must be first" rule in thread_split.py). Quantisation loops are
`while`, not `for`, because the four-way split chooses the first `for` loop and it must be the output
loop (the preamble is copied into every part by split_source, which is what we want).
"""
from __future__ import annotations

import re

_TYPES = r"""
typedef signed char rk_i8x8 __attribute__((ext_vector_type(8)));
typedef short rk_i16x8 __attribute__((ext_vector_type(8)));
typedef int rk_i32x8 __attribute__((ext_vector_type(8)));
"""

_DOT = r"""
          rk_i32x8 d = (rk_i32x8){0,0,0,0,0,0,0,0};
          for (int k = 0; k < 4; k++) {{
            rk_i8x8 va, vb;
            __builtin_memcpy(&va, p + 2 + 8 * k, 8);
            __builtin_memcpy(&vb, x + 8 * k, 8);
            d += __builtin_convertvector(__builtin_convertvector(va, rk_i16x8) *
                                         __builtin_convertvector(vb, rk_i16x8), rk_i32x8);
          }}
          int di = d[0] + d[1] + d[2] + d[3] + d[4] + d[5] + d[6] + d[7];
          acc[e] += (float)di * s;"""

_QUANT1 = r"""
    float mx = 0.0f;
    int i = 0;
    while (i < {n}) {{ float a = xsrc[i]; if (a < 0.0f) a = -a; if (a > mx) mx = a; i++; }}
    xscale = mx > 0.0f ? mx / 127.0f : 1.0f;
    i = 0;
    while (i < {n}) {{
      float v = xsrc[i] / xscale;
      qx[i] = (signed char)(v < -127.0f ? -127 : (v > 127.0f ? 127 : (int)(v < 0.0f ? v - 0.5f : v + 0.5f)));
      i++;
    }}"""

_QUANT6 = r"""
    int eq = 0;
    while (eq < 6) {{
      const float *row = xsrc + eq * 896;
      float mx = 0.0f;
      int i = 0;
      while (i < 896) {{ float a = row[i]; if (a < 0.0f) a = -a; if (a > mx) mx = a; i++; }}
      xs[eq] = mx > 0.0f ? mx / 127.0f : 1.0f;
      i = 0;
      while (i < 896) {{
        float v = row[i] / xs[eq];
        qx[eq * 896 + i] = (signed char)(v < -127.0f ? -127 : (v > 127.0f ? 127 : (int)(v < 0.0f ? v - 0.5f : v + 0.5f)));
        i++;
      }}
      eq++;
    }}"""

# (name pattern, required literals, builder). The literals pin the shape the body was written for, so
# a change in the emitted code disables the rewrite instead of silently mis-indexing it. The prefill
# names carry the captured token count, so they are patterns.
REWRITES: list[tuple[re.Pattern, tuple[str, ...], object]] = []


def _assemble(src: str, loop: re.Match, body: str) -> str:
  """Types before the entry, the emitted prologue verbatim, then the new loop."""
  entry = re.search(r"^void \w+\(", src, re.M)
  if entry is None: raise ValueError("no entry")
  return src[:entry.start()] + _TYPES + src[entry.start():loop.start()] + body


def _gate_up_body(src: str) -> str | None:
  """r_896_6_40_32: 896 outputs, 6 experts, 40 blocks of 32, one 1280-float activation row."""
  m = re.search(r"  for \(int Lidx3 = 0; Lidx3 < 896; Lidx3\+\+\) \{", src)
  if m is None: return None
  idx = re.findall(r"\(int\)\(alu(\d+)\)\)\*1218560", src)
  if len(idx) != 6: return None
  body = "\n  int eidx[6] = {" + ", ".join(f"(int)(alu{i})" for i in idx) + "};\n" + \
    "  const float *xsrc = (const float *)val18;\n" + \
    "  const unsigned char *w = (const unsigned char *)val19;\n" + \
    "  float *out = (float *)val17;\n" + \
    "  signed char qx[1280];\n  float xscale;\n  {" + _QUANT1.format(n=1280) + "\n  }\n" + \
    """  for (int o = 0; o < 896; o++) {
    float acc[6] = {0,0,0,0,0,0};
    for (int b = 0; b < 40; b++) {
      const signed char *x = qx + b * 32;
      for (int e = 0; e < 6; e++) {
        const unsigned char *p = w + (long)eidx[e] * 1218560 + (long)o * 1360 + b * 34;
        unsigned short hs; __builtin_memcpy(&hs, p, 2);
        float s = (float)__builtin_bit_cast(__fp16, hs);""" + _DOT + """
      }
    }
    for (int e = 0; e < 6; e++) out[o + e * 896] = acc[e] * xscale;
  }
}
"""
  return _assemble(src, m, body)


def _down_body(src: str) -> str | None:
  """r_320_6_4_28_32: 1280 outputs, 6 experts, 28 blocks, per-expert activation rows."""
  m = re.search(r"  for \(int Lidx3 = 0; Lidx3 < 320; Lidx3\+\+\) \{", src)
  if m is None: return None
  idx = re.findall(r"\(int\)\(alu(\d+)\)\)\*1218560", src)
  if len(idx) != 6: return None
  body = "\n  int eidx[6] = {" + ", ".join(f"(int)(alu{i})" for i in idx) + "};\n" + \
    "  const float *xsrc = (const float *)val18;\n" + \
    "  const unsigned char *w = (const unsigned char *)val19;\n" + \
    "  float *out = (float *)val17;\n" + \
    "  signed char qx[6 * 896];\n  float xs[6];" + _QUANT6 + "\n" + \
    """  for (int o = 0; o < 1280; o++) {
    float acc[6] = {0,0,0,0,0,0};
    for (int b = 0; b < 28; b++) {
      for (int e = 0; e < 6; e++) {
        const unsigned char *p = w + (long)eidx[e] * 1218560 + (long)o * 952 + b * 34;
        const signed char *x = qx + e * 896 + b * 32;
        unsigned short hs; __builtin_memcpy(&hs, p, 2);
        float s = (float)__builtin_bit_cast(__fp16, hs);""" + _DOT + """
      }
    }
    for (int e = 0; e < 6; e++) out[o + e * 1280] = acc[e] * xs[e];
  }
}
"""
  return _assemble(src, m, body)


def _prefill_gate_up_body(src: str) -> str | None:
  """r_<tokens>_896_6_40_32: gate/up for a whole prefill, one token per outer iteration."""
  m = re.search(r"    for \(int Lidx4 = 0; Lidx4 < 896; Lidx4\+\+\) \{", src)
  if m is None: return None
  idx = re.findall(r"\(int\)\(alu(\d+)\)\)\*1218560", src)
  if len(idx) != 6: return None
  body = "\n    int eidx[6] = {" + ", ".join(f"(int)(alu{i})" for i in idx) + "};\n" + \
    "    const float *xsrc = (const float *)val1 + (long)Lidx2 * 1280;\n" + \
    "    const unsigned char *w = (const unsigned char *)val3;\n" + \
    "    float *out = (float *)val0 + (long)Lidx2 * 5376;\n" + \
    "    signed char qx[1280];\n    float xscale;\n    {" + _QUANT1.format(n=1280) + "\n    }\n" + \
    """    for (int o = 0; o < 896; o++) {
      float acc[6] = {0,0,0,0,0,0};
      for (int b = 0; b < 40; b++) {
        const signed char *x = qx + b * 32;
        for (int e = 0; e < 6; e++) {
          const unsigned char *p = w + (long)eidx[e] * 1218560 + (long)o * 1360 + b * 34;
          unsigned short hs; __builtin_memcpy(&hs, p, 2);
          float s = (float)__builtin_bit_cast(__fp16, hs);""" + _DOT + """
        }
      }
      for (int e = 0; e < 6; e++) out[o + e * 896] = acc[e] * xscale;
    }
  }
}
"""
  return _assemble(src, m, body)


def _prefill_down_body(src: str) -> str | None:
  """r_<tokens>_320_6_4_28_32: down projection for a whole prefill, per-expert activation rows."""
  m = re.search(r"    for \(int Lidx4 = 0; Lidx4 < 320; Lidx4\+\+\) \{", src)
  if m is None: return None
  idx = re.findall(r"\(int\)\(alu(\d+)\)\)\*1218560", src)
  if len(idx) != 6: return None
  body = "\n    int eidx[6] = {" + ", ".join(f"(int)(alu{i})" for i in idx) + "};\n" + \
    "    const float *xsrc = (const float *)val1 + (long)Lidx2 * 5376;\n" + \
    "    const unsigned char *w = (const unsigned char *)val3;\n" + \
    "    float *out = (float *)val0 + (long)Lidx2 * 7680;\n" + \
    "    signed char qx[6 * 896];\n    float xs[6];" + _QUANT6 + "\n" + \
    """    for (int o = 0; o < 1280; o++) {
      float acc[6] = {0,0,0,0,0,0};
      for (int b = 0; b < 28; b++) {
        for (int e = 0; e < 6; e++) {
          const unsigned char *p = w + (long)eidx[e] * 1218560 + (long)o * 952 + b * 34;
          const signed char *x = qx + e * 896 + b * 32;
          unsigned short hs; __builtin_memcpy(&hs, p, 2);
          float s = (float)__builtin_bit_cast(__fp16, hs);""" + _DOT + """
        }
      }
      for (int e = 0; e < 6; e++) out[o + e * 1280] = acc[e] * xs[e];
    }
  }
}
"""
  return _assemble(src, m, body)


REWRITES += [
  (re.compile(r"^r_896_6_40_32$"),
   ("Lidx3 < 896", "Lidx1_0 < 40", "*1360", "*1218560", "*34", "buf0+5"), _gate_up_body),
  (re.compile(r"^r_320_6_4_28_32$"),
   ("Lidx3 < 320", "Lidx1_0 < 28", "*3808", "*1218560", "*34", "buf0+23"), _down_body),
  (re.compile(r"^r_\d+_896_6_40_32$"),
   ("Lidx4 < 896", "Lidx1_0 < 40", "*1360", "*1218560", "*34", "Lidx2*1280", "Lidx2*5376"),
   _prefill_gate_up_body),
  (re.compile(r"^r_\d+_320_6_4_28_32$"),
   ("Lidx4 < 320", "Lidx1_0 < 28", "*3808", "*1218560", "*34", "Lidx2*5376", "Lidx2*7680"),
   _prefill_down_body),
]


def rewrite(src: str, name: str) -> str | None:
  """Return the source with this kernel's loop replaced, or None to keep the emitted body."""
  entry = next(((req, fn) for pat, req, fn in REWRITES if pat.match(name)), None)
  if entry is None: return None
  required, builder = entry
  if not all(lit in src for lit in required): return None
  out = builder(src)
  if out is None: return None
  # A splice must leave the function closed and the brackets balanced; anything else keeps the
  # generated body rather than emitting a kernel that writes out of bounds.
  if out.count("{") != out.count("}") or not out.rstrip().endswith("}"): return None
  return out
