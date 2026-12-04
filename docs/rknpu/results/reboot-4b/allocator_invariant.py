"""Prove free_cache cannot unmap a weight that is still live.

prepare_linears now calls free_cache after every packed linear. The safety argument is that
Allocator.free only caches a storage after its Buffer was released (tinygrad/device.py:262-268), so a
live Tensor's storage is never in the cache. This script calls the real allocator and checks that.
"""
import gc
import mmap
from tinygrad import Device, Tensor

alloc = Device["CPU"].allocator


def cached(storage):
  return any(st is storage for storages in alloc.cache.values() for st, _ in storages)


def n_cached():
  return sum(len(s) for s in alloc.cache.values())


live = Tensor([float(i % 251) for i in range(1 << 24)]).realize()  # 64 MiB, weight-sized
buf = live.uop.buffer
storage = buf.get_storage()
checksum = float(live.sum().item())
print("live storage is mmap:", isinstance(storage.meta, mmap.mmap), "cached while live:", cached(storage))
alloc.free_cache()
print("after free_cache while live: cached:", cached(storage),
      "checksum unchanged:", float(live.sum().item()) == checksum)

del buf
del live
gc.collect()
print("released storage cached:", cached(storage), "cache entries now:", n_cached())
alloc.free_cache()
print("after second free_cache: cached:", cached(storage),
      "mmap closed:", isinstance(storage.meta, mmap.mmap) and storage.meta.closed,
      "cache entries now:", n_cached())
