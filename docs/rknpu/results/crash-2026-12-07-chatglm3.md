# Board reboot during the ChatGLM3 parity row, 2026-12-07

Status: recorded for a later driver fix. The parity screen is incomplete.

## What was running

`.audit/parity_screen.sh` (the oNPU-parity screen), first row:

```text
DEV=CPU .venv/bin/python -u extra/rockchip/bench_replay_c.py \
  --ckpt /home/orangepi/vlm-bench/baseline-20261021/checkpoints/ChatGLM3-6B/chatglm3-6b.Q8_0.gguf \
  --name parity-chatglm3 --out docs/rknpu/results/parity/parity-chatglm3 --npu \
  --prompt 128 --gen 64 --context 512 --warmups 1 --runs 1 --cool-to 66
```

Started 07:05:09 UTC. The board rebooted before the row wrote anything else.

## What survived

The row log contains exactly one line:

```text
[preflight] thread_split installed, pool loaded, replay_c installed, --npu present
```

No `loaded in ...` line, so the reboot happened during model load, weight packing, or the
first capture, not during a measured trial. `docs/rknpu/results/parity/parity-chatglm3/` is
empty; no `report.json` exists.

Evidence after the reboot:

```text
$ who -b
  system boot  2026-12-07 14:16
$ ls -A /sys/fs/pstore        # nothing: no pstore record
$ ls /var/log/journal         # not persistent
$ dmesg | grep -iE 'rknn|oom' # nothing from the crashed boot
```

So the kernel log of the crashed boot is gone. The next attempt must capture it live.

## State before the crash

The quick gate had just finished on the same boot with the board at 76.7-81.3 °C:

```text
| tinyllama  | match | 26.38 | -3.4 | 76.7 |
| qwen2-05b  | match | 46.79 | -4.9 | 76.7 |
| qwen3-06b  | match | 40.31 | -1.7 | 76.7 |
| qwen35-08b | match | 30.12 | -4.4 | 81.3 |
```

The parity script has no cooldown before its first row, so the 6B checkpoint was loaded
immediately after that.

Earlier on the same day, ChatGLM3 loaded and ran at 65.6-67.5 °C with 113 NPU linears,
5.7 GiB of weights and 3 IOMMU domains (`.audit/chatglm3-npu/report.json`, 225 submits and
681 tasks per token). So the model is not deterministically fatal.

## Hypotheses, ranked

1. **Thermal plus load.** The row began near 80 °C and loads 5.7 GiB. This board rebooted
   once before during a 12-row sweep (the qwen35-4b row), with nothing in pstore.
2. **NPU driver while packing across three IOMMU domains.** 5.7 GiB exceeds one 3 GiB
   domain, so the allocator spreads it over three; a driver fault there would not leave a
   journal record on this image.
3. **Host OOM.** Less likely: 5.7 GiB of weights against 15.9 GiB, and the NPU path keeps
   the codes quantised. No OOM record survives.

## Reproducer for the deferred fix

```sh
sudo extra/rockchip/pin_clocks_rk3588.sh          # reboot clears every pin
# wait until the board is at or below 60 C:
extra/rockchip/parity_screen.sh                   # or the single row above
```

Capture `dmesg -w` and `while :; do cat /sys/class/thermal/thermal_zone0/temp; sleep 1; done`
during the run, on a second shell. If it reboots again while cool, treat it as a driver
fault and keep the NPU allocation pattern (three domains, 5.7 GiB) as the reproducer.
The driver fix itself is deferred by request.

## Impact

- The parity screen has no completed rows.
- No benchmark may run until the clock pins are reapplied; the reboot left the NPU at a
  300 MHz floor, DDR at 528 MHz and the CPU on `ondemand`.
