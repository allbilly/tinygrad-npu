# The 4B load: packing headroom, and the unattributed reboot

Two isolated loads of `Qwen3.5-4B-Q8_0.gguf`, each through `bench_replay_c` with the sweep's argv
(`--npu --prompt 128 --gen 63 --context 512 --warmups 3 --runs 3`), stopping after `prepare_linears`
so only the load is exercised. `load.py` is the harness; it samples system-wide `MemAvailable` once a
second and tails `dmesg` for the duration.

`before/` is the tree before the per-linear release: `prepare_linears` calls
`Device["CPU"].allocator.free_cache()` once after the walk. `after/` calls it after each packed
linear. Both packed 4204789760 weight bytes.

| | lowest sampled `MemAvailable` | load wall |
| --- | --: | --: |
| before | **611832 KiB** | 138.5 s |
| after | **5092912 KiB** | 130.3 s |

These are one-second samples, one run per version. They are not process RSS and not a bound on the
instantaneous minimum. The finding is headroom during packing: the old path let the host allocator
cache every source weight until the walk ended, so the board passed within ~0.6 GiB of exhaustion.

## Why the release cannot unmap a live weight

`Allocator.free` caches a storage only after its Buffer has been released
(`tinygrad/device.py:262-268`). `allocator_invariant.py` calls the real allocator: a live 64 MiB
tensor is not in the cache, survives `free_cache` with an unchanged checksum, and a released storage
is then reclaimed with its `mmap` closed.

## Numerics

`parity.py` runs the same prefill twice on qwen35-08b, once with the per-linear release and once with
`npu_linear.py` stashed. Both hash to `df74b3b1ad2c052d`, finite. The 4B with the change also returns
finite logits of shape `(1, 248320)`.

## The reboot

`previous-boot.log` is the saved kernel tail of the boot that died during the first post-layout sweep
(`/var/log.hdd/dmesg-crash.prev.log`, copied here). It ends at uptime 57986.32 s with
`RKNPU: switch iommu domain from 0 to 1`, a message the successful loads in this directory also
produce. The tail contains no OOM kill, panic, or submit timeout. `_RockchipHardware.__init__`
requests a reset when it opens the device, so one `soft reset` per process start is expected and is
not a fault; `refuse.log` shows the fixed sweep refusing on a failed preflight before any row starts.

This evidence establishes the packing headroom fix and bounds the reboot to an unattributed hardware
or driver event. It does not name the cause.
