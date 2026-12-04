import os, pathlib, subprocess, sys, threading, time

out = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(pathlib.Path("extra/rockchip").resolve()))
from bench_replay_c import bench_llm
from kernels.npu import npu_linear

stop = threading.Event()
def sample():
  with (out / "memory.log").open("w") as f:
    while not stop.is_set():
      available = next(s for s in pathlib.Path("/proc/meminfo").read_text().splitlines() if s.startswith("MemAvailable:"))
      print(time.monotonic(), available, file=f, flush=True)
      os.fsync(f.fileno())
      stop.wait(1)

prepare = npu_linear.prepare_linears
def load_only(model):
  print("entered prepare_linears", flush=True)
  prepare(model)
  print("completed prepare_linears; packed bytes:", npu_linear.packed_weight_bytes(model), flush=True)
  raise SystemExit(0)

npu_linear.prepare_linears = load_only
sys.argv = ["bench_replay_c.py", "--ckpt", "/home/orangepi/vlm-bench/baseline-20261021/checkpoints/Qwen3.5-4B/Qwen3.5-4B-Q8_0.gguf",
            "--name", "reboot-load", "--out", str(out), "--npu", "--prompt", "128", "--gen", "63", "--context", "512",
            "--warmups", "3", "--runs", "3", "--cool-to", "78"]
with (out / "kernel.log").open("w") as f:
  proc = subprocess.Popen(["stdbuf", "-oL", "dmesg", "--follow-new"], stdout=f)
  th = threading.Thread(target=sample)
  th.start()
  try: bench_llm.main(replay_installed=True)
  finally:
    stop.set()
    th.join()
    proc.terminate()
    proc.wait()
