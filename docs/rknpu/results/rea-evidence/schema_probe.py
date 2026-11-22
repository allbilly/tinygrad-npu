import json, sys
sys.path.insert(0,'.')
from rea_mcp import Client
c=Client('/tmp/opencode/rea-schema.err')
c.call("initialize", {"protocolVersion":"2025-06-18","capabilities":{},"clientInfo":{"name":"schema","version":"1"}},120)
c.send("notifications/initialized",{},notify=True)
t=c.call("tools/list",{},120)["result"]["tools"]
for x in t:
    if x["name"] in ("inspect_artifact","export_evidence_bundle","compare_bundles","compare_artifacts"):
        print("==",x["name"])
        print(json.dumps(x.get("inputSchema"),indent=1)[:2200])
c.close()
