#!/usr/bin/env bash
# pin_clocks_rk3588.sh — pin NPU / CPU / GPU / DDR to their maximum for benchmarking.
#
# Measurements on this SoC are only comparable when every domain is pinned. Without it
# the big cores sit on `ondemand` and CPU6 moves between 408 MHz and 2256 MHz inside one
# arm, which is larger than any effect being measured. The NPU and DDR domains have the
# same problem through devfreq.
#
# Two vendor-script values are wrong for RK3588 boards with a 2256000 kHz big-core ceiling:
#   1. Writing 2352000 to policy4/policy6 is rejected or clamped, leaving those clusters on
#      `ondemand`. The CPU is pinned with the `performance` governor instead, so the
#      hardware maximum is used without hardcoding a frequency.
#   2. `userspace` + `set_freq` alone does not hold: the rknpu driver can lower cur_freq to
#      800 MHz under sustained thermal load, bypassing devfreq. This pins min_freq ==
#      max_freq as well, and verifies the readback.
#
# The NPU can still be capped to 800 MHz by the driver under sustained heat; there is no
# NPU devfreq cooling device to prevent it. That costs about 0.5 %, so group trials by the
# clock they finished at instead of discarding a run, and never correct a number afterwards.
#
# Apply needs root. --check and --status are read-only.
#
#   sudo extra/rockchip/pin_clocks_rk3588.sh      # pin every domain
#   extra/rockchip/pin_clocks_rk3588.sh --check   # report what apply would do
#   extra/rockchip/pin_clocks_rk3588.sh --status  # print the current state
set -uo pipefail

NPU=/sys/class/devfreq/fdab0000.npu
DMC=/sys/class/devfreq/dmc
GPU=/sys/class/devfreq/fb000000.gpu
CPUROOT=/sys/devices/system/cpu/cpufreq
CPUS=(policy0 policy4 policy6)
MODE=${1:-apply}

say() { printf '%s\n' "$*"; }
hz_mhz() { awk -v f="${1:-0}" 'BEGIN{printf "%.0f", f/1000000}'; }
khz_mhz() { awk -v f="${1:-0}" 'BEGIN{printf "%.0f", f/1000}'; }

if ! [ -d "$NPU" ]; then
  say "ERROR: $NPU is missing; this script is for RK3588 boards with the rknpu devfreq node"
  exit 2
fi

# Highest advertised OPP, independent of the driver's list order. Falls back to the
# current ceiling on drivers that do not publish available_frequencies.
target_max() {
  local dev=$1 max
  max=$(awk 'BEGIN{max=0} {for(i=1;i<=NF;i++) if (($i+0)>max) max=$i} END{if(max>0) printf "%.0f\n", max}' \
    "$dev/available_frequencies" 2>/dev/null)
  [ -n "$max" ] && printf '%s\n' "$max" || cat "$dev/max_freq" 2>/dev/null
}

show() {
  say "  NPU : cur=$(cat $NPU/cur_freq 2>/dev/null)  min=$(cat $NPU/min_freq 2>/dev/null)  max=$(cat $NPU/max_freq 2>/dev/null)"
  say "  DDR : cur=$(cat $DMC/cur_freq 2>/dev/null)  min=$(cat $DMC/min_freq 2>/dev/null)  max=$(cat $DMC/max_freq 2>/dev/null)"
  say "  GPU : cur=$(cat $GPU/cur_freq 2>/dev/null)  min=$(cat $GPU/min_freq 2>/dev/null)  max=$(cat $GPU/max_freq 2>/dev/null)"
  for p in "${CPUS[@]}"; do
    say "  $p: cur=$(cat $CPUROOT/$p/scaling_cur_freq 2>/dev/null)  gov=$(cat $CPUROOT/$p/scaling_governor 2>/dev/null)"
  done
}

case "$MODE" in
  --status) say "=== current clocks ==="; show; exit 0 ;;
  --check)
    say "=== current clocks (check mode) ==="; show
    say ""; say "=== what apply would set ==="
    say "  NPU min=max=$(hz_mhz "$(target_max "$NPU")") MHz"
    say "  DDR min=max=$(hz_mhz "$(target_max "$DMC")") MHz"
    say "  GPU min=max=$(hz_mhz "$(target_max "$GPU")") MHz"
    for p in "${CPUS[@]}"; do
      say "  $p: performance (max=$(khz_mhz "$(cat "$CPUROOT/$p/cpuinfo_max_freq" 2>/dev/null)") MHz)"
    done
    exit 0 ;;
  apply) ;;
  *) say "usage: $0 [--check|--status]"; exit 2 ;;
esac

if [ "$(id -u)" -ne 0 ]; then
  say "ERROR: apply mode needs root. Run: sudo $0"
  say "=== current state (read-only) ==="; show
  exit 1
fi

# 1. cpuidle state1 parks cores and skews wake-up latency.
for c in /sys/devices/system/cpu/cpu[0-7]/cpuidle/state1/disable; do
  [ -w "$c" ] && echo 1 > "$c" 2>/dev/null
done

# 2. devfreq domains: pin min_freq == max_freq, and userspace+set_freq where exposed.
pin_devfreq() {
  local dev=$1 label=$2 max
  max=$(target_max "$dev")
  if [ -z "${max:-}" ]; then
    say "  $label: no usable frequency ceiling, skipped"; return
  fi
  echo "$max" > "$dev/max_freq" 2>/dev/null
  echo "$max" > "$dev/min_freq" 2>/dev/null
  if [ -w "$dev/userspace/set_freq" ]; then
    echo userspace > "$dev/governor" 2>/dev/null
    echo "$max" > "$dev/userspace/set_freq" 2>/dev/null
  fi
  if [ "$(cat "$dev/min_freq" 2>/dev/null)" = "$max" ]; then
    say "  $label: min=max=$(hz_mhz "$max") MHz"
  else
    say "  $label: FAILED to pin min_freq (thermal cap still possible)"
  fi
}

say "=== pinning devfreq domains ==="
pin_devfreq "$NPU" NPU
pin_devfreq "$DMC" DDR
pin_devfreq "$GPU" GPU

# 3. CPU: `performance` reaches the hardware maximum without hardcoding a frequency.
say "=== pinning CPU clusters ==="
for p in "${CPUS[@]}"; do
  g=$CPUROOT/$p/scaling_governor
  if [ -w "$g" ]; then
    echo performance > "$g" 2>/dev/null
    say "  $p: performance (max=$(khz_mhz "$(cat "$CPUROOT/$p/cpuinfo_max_freq" 2>/dev/null)") MHz)"
  else
    say "  $p: governor not writable"
  fi
done

# 4. Verify the readback and fail loudly. A silent partial pin produces a run that looks
#    controlled and is not, which is worse than an obviously unpinned one.
say ""; say "=== result ==="; show; say ""; say "=== verification ==="
rc=0
check() { # path expected label
  local got; got=$(cat "$1" 2>/dev/null)
  if [ "$got" = "$2" ]; then say "  OK   $3 = $got"
  else say "  FAIL $3: wanted $2, got ${got:-<unreadable>}"; rc=1; fi
}
for dev in "$NPU:NPU" "$DMC:DDR" "$GPU:GPU"; do
  check "${dev%%:*}/min_freq" "$(target_max "${dev%%:*}")" "${dev##*:} min_freq"
  check "${dev%%:*}/max_freq" "$(target_max "${dev%%:*}")" "${dev##*:} max_freq"
done
for p in "${CPUS[@]}"; do
  check "$CPUROOT/$p/scaling_governor" performance "$p governor"
done
say ""
if [ $rc -eq 0 ]; then
  say "All clocks pinned. The NPU can still be capped to 800 MHz by the driver under heat:"
  say "  cat $NPU/cur_freq   # record this per trial and compare arms within one clock"
else
  say "WARNING: pinning incomplete (see FAIL above). Do not report these numbers as a"
  say "controlled comparison."
fi
exit $rc
