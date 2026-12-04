#!/usr/bin/env python3
"""Run the certified bench with one host-ablation arm selected (separate process per arm).

The fused plans are carved from a build-time arena that is never freed, so `_FUSED_PLANS` cannot be
rebuilt more than a few dozen times in one process - the in-process ABBA this would otherwise use
(`ab_host_ablate.py`) exhausts it. Each arm therefore runs in its own process, bracketed by baseline
runs at both ends so drift is measurable rather than assumed.

  python extra/rockchip/run_host_arm.py <base|sync|qz|dq> --ckpt ... --npu --prompt 128 --gen 16 ...
"""
import sys
arm = sys.argv[1]
sys.argv = [sys.argv[0]] + sys.argv[2:]
import pathlib
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import thread_split
thread_split.install()
from tinygrad.llm.kernels import replay_c
replay_c.install()
from kernels.npu import npu_linear as NL
NL.SKIP_SYNCS = arm == "sync"
NL.SKIP_QZ = arm == "qz"
NL.SKIP_DQ = arm == "dq"
from kernels.cpu import attn_native as AN
# `model.py` imports `extra.rockchip.kernels.cpu.attn_native`; the bare name is a DIFFERENT module object, so
# every attention arm below was setting a constant nothing read and the ablation never fired (M518).
import importlib
import sys as _sys
AN = importlib.import_module("extra.rockchip.kernels.cpu.attn_native")
_sys.modules["attn_native"] = AN
if arm == "noattn8":
  AN.NOATTN8 = True
elif arm == "noattnd":
  AN.NOATTND = True
elif arm == "pvhd":
  AN.PVHOISTD = True
elif arm == "pvhdoff":
  AN.PVHOISTD = False
elif arm in ("pdqk", "pdsm"):
  AN.ATTN_D_PHASE = arm[2:]
elif arm == "splitoff":
  AN.SPLIT_DECODE = False
elif arm == "spliton":
  AN.SPLIT_DECODE = True
elif arm == "f16pv":
  AN.F16PV = True
elif arm == "pv8off":
  AN.PVHOIST8 = False
elif arm == "nomrows":
  NL.NO_MROWS = True
elif arm == "pv8on":
  AN.PVHOIST8 = True
elif arm == "f16pvoff":
  AN.F16PV = False
elif arm == "qk44":
  AN.QK44 = True
elif arm == "qk44off":
  AN.QK44 = False
elif arm in ("p8qk", "p8sm", "p8pv"):
  AN.ATTN8_PHASE = arm[2:]
elif arm == "pvh":
  AN.PVHOIST8 = True
elif arm == "pvhoff":
  AN.PVHOIST8 = False
from bench_llm import main
if "--npu" not in sys.argv:
  sys.exit("requires --npu")
raise SystemExit(main())
