import json, sys
sys.path.insert(0,'.')
from rea_mcp import Client
c=Client('/tmp/opencode/rea-schema2.err')
c.call("initialize", {"protocolVersion":"2025-06-18","capabilities":{},"clientInfo":{"name":"schema","version":"1"}},120)
c.send("notifications/initialized",{},notify=True)
t=c.call("tools/list",{},120)["result"]["tools"]
print("open tools:", [x["name"] for x in t if x["name"].startswith("open")])
for x in t:
    if x["name"] in ("open_binary","compare_bundles"):
        print("==",x["name"])
        print(json.dumps(x.get("inputSchema"),indent=1)[:1800])
c.close()
