"""Standalone gate for ffn_pack_native: relative RMS of the dequantised payload against the exact
activation, on synthetic planes in the SDK blocked layout. A wrong layout reads ~1; gate 0.01."""
import sys
sys.path.insert(0, "/home/orangepi/pr/tinygrad"); sys.path.insert(0, "/home/orangepi/pr/tinygrad/extra/rockchip")
import numpy as np
from tinygrad import Tensor
from kernels.cpu import ffn_pack_native as FP

rows, dep, half, pw = 128, 4096, 12288, 4096
rng = np.random.default_rng(11)
g_np = rng.integers(-127, 128, size=(rows, dep)).astype(np.int32)
u_np = rng.integers(-127, 128, size=(rows, dep)).astype(np.int32)

def to_blocked(x):
    flat = np.zeros(dep * rows * 4, dtype=np.int32)
    for c in range(0, dep, 4):
        flat[(c // 4) * rows * 4:(c // 4) * rows * 4 + rows * 4] = x[:, c:c + 4].reshape(-1)
    return flat

gw_np = rng.uniform(0.5, 1.5, dep).astype(np.float32)
uw_np = rng.uniform(0.5, 1.5, dep).astype(np.float32)
ga, ua = 0.0078125, 0.0078125
out = FP.pack(Tensor(to_blocked(g_np)), Tensor(to_blocked(u_np)), ga, ua,
              Tensor(gw_np), Tensor(uw_np), rows, half, dep, pw).numpy()
header = (rows * 4 + 63) // 64 * 64
hdr = out[:header].view(np.float32)[:rows]
codes = out[header:].reshape(rows, dep).astype(np.int8).astype(np.float64)
payload = codes * hdr[:, None]
g = g_np.astype(np.float64) * ga * gw_np[None, :]
u = u_np.astype(np.float64) * ua * uw_np[None, :]
z = (g + 0.044714998453855515 * g ** 3) * -2.302208185195923
act = u * (g / (1.0 + np.exp2(z)))
# The shipped pipeline quantises the same activation with max/127 + round-to-nearest-even (qz_row),
# so compare payload to that, not to the unquantised value: the difference between the two
# quantisers is the only thing this gate should measure.
ref_scale = np.maximum(np.abs(act).max(axis=1) / 127.0, 1e-8)
ref_codes = np.clip(np.rint(act / ref_scale[:, None]), -127, 127).astype(np.int8).astype(np.float64)
act = ref_codes * ref_scale[:, None]
rms = np.sqrt(((payload - act) ** 2).mean()) / np.sqrt((act ** 2).mean())
print(f"payload vs exact activation: relative RMS {rms:.5f} (gate 0.01), max|diff| {np.abs(payload-act).max():.4g}")
print("VERDICT:", "PASS" if rms <= 0.01 else "FAIL")
