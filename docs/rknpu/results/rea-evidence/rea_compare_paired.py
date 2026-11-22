import json,sys
sys.path.insert(0,'.')
from rea_mcp import Client
D='/home/orangepi/pr/tinygrad/docs/rknpu/results/rea-evidence/'
c=Client('/tmp/opencode/rea-paired.err')
c.call("initialize",{"protocolVersion":"2025-06-18","capabilities":{},"clientInfo":{"name":"paired","version":"1"}},120)
c.send("notifications/initialized",{},notify=True)
args={"left_bundle_path":D+"ours-bundle-mcp.json","right_bundle_path":D+"ref-bundle-mcp.json",
      "record_pairs":[{"left_evidence_id":"ev_9e1624c6aeb53b1fe86e6fefbd90c4da1113c140983fe8c852ea18f208449217",
                       "right_evidence_id":"ev_e87a2e0647b694ea478afa75bede7cca391589bfdf5d5110ee7d5c9a0205f4ca"}]}
r=c.call("tools/call",{"name":"compare_bundles","arguments":args},300)
json.dump(r,open(D+"compare-paired-result.json","w"),indent=1)
sc=r["result"]["structuredContent"]
print("evidence",sc["evidence_id"])
print("summary",json.dumps(sc["normalized_result"].get("summary")))
for ch in sc["normalized_result"].get("changes",[])[:8]:
    print(ch.get("entity"),ch.get("key","")[:20],ch.get("classification"),ch.get("conclusion_kind"))
c.close()
