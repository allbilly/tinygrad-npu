import json,sys
sys.path.insert(0,'.')
from rea_mcp import Client
c=Client('/tmp/opencode/rea-prof.err')
c.call("initialize",{"protocolVersion":"2025-06-18","capabilities":{},"clientInfo":{"name":"p","version":"1"}},120)
c.send("notifications/initialized",{},notify=True)
t=c.call("tools/list",{},120)["result"]["tools"]
kw=("flame","profil","perf","call_graph","gdb","sample","trace_","heat")
for x in t:
    n=x["name"]
    if any(k in n for k in kw):
        d=(x.get("description") or "")[:110].replace("\n"," ")
        print(f"{n:38} {d}")
c.close()
