#!/usr/bin/env python3
"""REA MCP workflow: two authenticated kernel artifacts -> exported bundles -> compare."""
from __future__ import annotations

import json
import sys

sys.path.insert(0, "/home/orangepi/pr/tinygrad/docs/rknpu/results/rea-evidence")
from rea_mcp import Client

D = "/home/orangepi/pr/tinygrad/docs/rknpu/results/rea-evidence/"


def show(tag, r, n=900):
  print(f"== {tag}: {json.dumps(r)[:n]}", flush=True)
  return r


def main():
  c = Client("/tmp/opencode/rea-workflow.err")
  show("initialize", c.call("initialize", {"protocolVersion": "2025-06-18", "capabilities": {},
       "clientInfo": {"name": "rea-compare", "version": "1"}}, 180), 250)
  c.send("notifications/initialized", {}, notify=True)

  def tool(name, args=None, timeout=240):
    return c.call("tools/call", {"name": name, "arguments": args or {}}, timeout)

  ids = {}
  for side, fname in (("ours", "ours_kernel.o"), ("ref", "ref_kernel.o")):
    r = tool("open_binary", {"path": D + fname})
    show(f"{side} open_binary", r, 350)
    r = tool("inspect_artifact", {"detail": "complete"})
    show(f"{side} inspect_artifact", r, 350)
    ev = None
    if isinstance(r, dict):
      res = r.get("result", {})
      ev = res.get("evidence_id") or (res.get("normalized_result") or {}).get("evidence_id")
      if not ev:
        txt = json.dumps(res)
        import re
        m = re.search(r"ev_[0-9a-f]{64}", txt)
        ev = m.group(0) if m else None
    ids[side] = ev
    print(f"{side} evidence_id = {ev}", flush=True)
    out = tool("export_evidence_bundle", {"path": D + f"{side}-bundle-mcp.json", "overwrite": True})
    show(f"{side} export", out, 300)
    if side == "ours":
      show("close ours", tool("close_binary", {}, 180), 200)

  cmp = tool("compare_bundles", {"left_bundle_path": D + "ours-bundle-mcp.json",
                                 "right_bundle_path": D + "ref-bundle-mcp.json"}, 300)
  with open(D + "compare-bundles-result.json", "w") as f:
    json.dump(cmp, f, indent=1)
  show("compare_bundles", cmp, 3000)
  c.close()


if __name__ == "__main__":
  main()
