#!/usr/bin/env python3
"""Does `E_524288_3` come from the FFN hook? Run the shipped site probe with the hook disabled.

`ffn_gateup_activation` returns None at its first line when `FFN_TAIL_NATIVE` and `FFN_PACK_NATIVE`
are both false, so no gate/up plan and no `o.bitcast(dtypes.int32)` (npu_linear.py:2777) runs. If the
copy disappears from the ledger, it belongs to that hook; if it stays, it is somewhere else.

  DEV=CPU .venv/bin/python extra/rockchip/probe_notail.py <gguf> <seq.json>
"""
import pathlib, sys
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import probe_prefill_sites as P
from kernels.npu import npu_linear as NL
NL.FFN_TAIL_NATIVE = False
NL.FFN_PACK_NATIVE = False
print(f"[notail] FFN_TAIL_NATIVE={NL.FFN_TAIL_NATIVE} FFN_PACK_NATIVE={NL.FFN_PACK_NATIVE}", flush=True)
raise SystemExit(P.main())
