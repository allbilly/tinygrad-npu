#!/usr/bin/env python3
"""Minimal MCP stdio client for the locally installed REA 6.7.0 CLI.

Used to run the REA operations that the one-shot CLI cannot chain: build
retained Evidence for both trees, export canonical bundles, then compare them.
"""
from __future__ import annotations

import json
import selectors
import subprocess
import sys
import time

CMD = ["npx", "-y", "rea-agents@6.7.0", "--mcp"]


class Client:
  def __init__(self, err_path: str):
    self.err = open(err_path, "w")
    self.p = subprocess.Popen(CMD, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                              stderr=self.err, text=True, bufsize=1, cwd="/home/orangepi")
    self.sel = selectors.DefaultSelector()
    self.sel.register(self.p.stdout, selectors.EVENT_READ)
    self.n = 0

  def send(self, method, params=None, notify=False):
    self.n += 1
    msg = {"jsonrpc": "2.0", "method": method}
    if params is not None: msg["params"] = params
    if not notify: msg["id"] = self.n
    self.p.stdin.write(json.dumps(msg) + "\n")
    self.p.stdin.flush()
    return self.n

  def recv(self, want_id=None, timeout=180):
    end = time.time() + timeout
    while time.time() < end:
      for key, _ in self.sel.select(timeout=max(0.1, end - time.time())):
        line = self.p.stdout.readline()
        if not line: return None
        try: msg = json.loads(line)
        except json.JSONDecodeError: continue
        if "method" in msg and "id" not in msg:  # notification
          continue
        if want_id is None or msg.get("id") == want_id: return msg
    return None

  def call(self, method, params=None, timeout=180):
    rid = self.send(method, params)
    return self.recv(rid, timeout)

  def close(self):
    try: self.p.stdin.close()
    except OSError: pass
    self.p.terminate()
    self.err.close()


def main():
  c = Client(sys.argv[1] if len(sys.argv) > 1 else "/tmp/opencode/rea-mcp.err")
  init = c.call("initialize", {"protocolVersion": "2025-06-18", "capabilities": {},
                               "clientInfo": {"name": "rea-cli-probe", "version": "1"}}, timeout=120)
  print("initialize:", json.dumps(init)[:400], flush=True)
  c.send("notifications/initialized", {}, notify=True)
  tools = c.call("tools/list", {}, timeout=120)
  names = [t["name"] for t in (tools or {}).get("result", {}).get("tools", [])]
  print("tools:", len(names), flush=True)
  print("\n".join(n for n in names if any(k in n for k in
        ("evidence", "compare", "reference", "artifact", "analysis_view"))), flush=True)
  c.close()


if __name__ == "__main__":
  main()
