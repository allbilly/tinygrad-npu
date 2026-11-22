import json,sys
sys.path.insert(0,'.')
from rea_mcp import Client
c=Client('/tmp/opencode/rea-schema3.err')
c.call("initialize",{"protocolVersion":"2025-06-18","capabilities":{},"clientInfo":{"name":"s","version":"1"}},120)
c.send("notifications/initialized",{},notify=True)
t=c.call("tools/list",{},120)["result"]["tools"]
for x in t:
    if x["name"]=="compare_bundles":
        s=x["inputSchema"]
        print(json.dumps(s["properties"]["record_pairs"],indent=1)[:3000])
c.close()
