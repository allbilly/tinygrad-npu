"""One request with max_tokens=1 through the published config: npu_submissions is then ~prefill + 1 token."""
import json, os, subprocess, time, urllib.request
from pathlib import Path
A=Path("/home/orangepi/oNPU"); R=Path("/home/orangepi/tinygrad"); H=Path(__file__).resolve().parent
CK="/home/orangepi/vlm-bench/baseline-20261021/Qwen2-0.5B-Instruct-Q8_0.gguf"
FX=Path("/home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/qwen-current-api-20261102-v1/qwen2-prompt.json")
op=urllib.request.build_opener(urllib.request.ProxyHandler({}))
def req(r,d=None,t=900):
  q=urllib.request.Request("http://127.0.0.1:8092"+r,data=None if d is None else json.dumps(d).encode(),headers={"Content-Type":"application/json"})
  with op.open(q,timeout=t) as res: return json.load(res)
child=None
try:
  env={**os.environ,"PYTHONPATH":f"{R}:{A}","PYTHONUNBUFFERED":"1"}
  child=subprocess.Popen(["taskset","-c","0-7",str(A/".venv/bin/python"),"-m","onpu","--host","127.0.0.1","--port","8092","--backend",str(R),"--data-dir",str(H/"data")],cwd=str(A),env=env,stdout=(H/"api.log").open("w"),stderr=subprocess.STDOUT)
  d=time.monotonic()+300
  while True:
    try:
      s=req("/api/status",timeout=3)
      if "ROCKCHIP" in s.get("profiles", {}): break
    except Exception: pass
    assert child.poll() is None and time.monotonic()<d; time.sleep(.5)
  mid=req("/api/models/import",{"path":CK})["id"]
  req(f"/api/models/{mid}/load",{"profile":"ROCKCHIP","context":512,"realize":True,"npu_prefill":"auto","npu_decode":"auto","vision_gpu":False})
  d=time.monotonic()+1800
  while True:
    row=req("/api/status")["runtime"]["sessions"][0]
    if row["state"]=="ready": break
    assert row["state"]!="error", row
    assert time.monotonic()<d; time.sleep(2)
  fx=json.loads(FX.read_text())
  for mt in (1, 2):
    before=(req("/api/status")["runtime"]["sessions"][0].get("last_metrics") or {}).get("id")
    req("/v1/chat/completions",{"model":mid,"messages":fx["messages"],"max_tokens":mt,"temperature":0,"speculation":"off","cache_prompt":False,"stream":False,"enable_thinking":False})
    while True:
      row=req("/api/status")["runtime"]["sessions"][0]
      if row["state"]=="ready" and not row.get("active_request") and (row.get("last_metrics") or {}).get("id")!=before: break
      time.sleep(.05)
    m=row["last_metrics"]
    print(json.dumps({"max_tokens":mt,"prompt_tokens":m["prompt_tokens"],"npu_submissions":m["npu_submissions"],
                      "ttft_ms":m["ttft_ms"],"decode_tps":m["decode_tps"]}), flush=True)
finally:
  if child:
    child.terminate()
    try: child.wait(timeout=25)
    except subprocess.TimeoutExpired: child.kill(); child.wait()
