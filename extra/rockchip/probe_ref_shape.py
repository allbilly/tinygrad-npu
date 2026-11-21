import struct, statistics, sys, time
import tinygrad
print("TREE", tinygrad.__file__, flush=True)
from tinygrad import Device
from tinygrad.runtime import ops_rockchip as R
import numpy as np

class E:  # only .lib is read: m,n,k,cores,rhs_off,lhs_off,split,int8,sdk,scale_off
    lib = struct.pack('<10I', 1, 2560, 4096, 3, 0, 64, 0, 1, 0, 0)

dev = Device['ROCKCHIP']
mm = R.RockchipMatmul(dev, E())
out = dev.allocate(2560 * 4)
lhs = dev.allocate(64 + 4096)
rhs = dev.allocate(2560 * 4096)
import ctypes
ctypes.memmove(lhs.addr, struct.pack('<f', 0.5) + bytes(4096 + 60), 64 + 4096)
dev.sync(lhs, R.rk.RKNPU_MEM_SYNC_TO_DEVICE)
dev.sync(rhs, R.rk.RKNPU_MEM_SYNC_TO_DEVICE)
mm.prepare(out, lhs, rhs)
for _ in range(3): mm(out, lhs, rhs, wait=True)
ts = [mm(out, lhs, rhs, wait=True) * 1e6 for _ in range(20)]
print(f"REF submit us median {statistics.median(ts):.1f} min {min(ts):.1f} max {max(ts):.1f} | {2560*4096/1e6/(statistics.median(ts)/1e3):.1f} GB/s")
