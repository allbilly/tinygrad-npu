import json, os, subprocess, pathlib, time
flags = json.load(open("/home/orangepi/oNPU/analysis/retime-20261114/qwen2-0.5b/run_manifest.json")).get("environment_flags") or {}
env = {**os.environ, **{k: str(v) for k, v in flags.items()},
       "PYTHONPATH": "/home/orangepi/tg-retime-pack-fix",
       "ONPU_BENCHMARK_CHECKPOINT_SHA256": "a07bd33b0e52babc1083e97d9bb6018197d7af25697552cc4d0b751e035158ff"}
env.pop("ONPU_REPLAY_PROFILE", None)   # <-- the only difference from bm.json
out = "/home/orangepi/pr/tinygrad/docs/rknpu/results/ref-qwen2/report-clean.json"
cmd = ["/usr/bin/taskset","-c","4-7","/home/orangepi/oNPU/.venv/bin/python","extra/rockchip/benchmark_inference.py",
       "--checkpoint","/home/orangepi/vlm-bench/baseline-20261021/Qwen2-0.5B-Instruct-Q8_0.gguf",
       "--input","/home/orangepi/vlm-bench/baseline-20261021/main-task-20261023/staged/w8a8-sweep-v1/inputs/tinyllama-11b.txt",
       "--device","CPU","--native-replay","--prefill","on","--decode","on","--context","512",
       "--tokens","64","--warmups","3","--runs","5","--precision","int8","--scalar-decode-loop","--report",out]
t0=time.time()
r = subprocess.run(cmd, env=env, capture_output=True, text=True, cwd="/home/orangepi/tg-retime-pack-fix")
print("rc:", r.returncode, "wall_s:", round(time.time()-t0,1))
print("TAIL:", (r.stdout or "")[-400:])
print("ERR:", (r.stderr or "")[-300:])
if os.path.exists(out):
    d = json.load(open(out))
    print("complete:", d.get("complete"), "| error:", str(d.get("error"))[:200])
    print("median_decode_tps:", d.get("median_decode_tps"), "| median_first_token_ms:", d.get("median_first_token_ms"))
