import unittest
from tinygrad import Tensor, dtypes
from tinygrad.codegen.opt import Opt, OptOps
from tinygrad.codegen.opt.postrange import Scheduler
from tinygrad.helpers import Target
from tinygrad.renderer.rockchip import CMAC, RockchipCmacRenderer
from tinygrad.uop.ops import Ops

class TestRockchipCmac(unittest.TestCase):
  def lower(self, m, *, packed=True, widen=True):
    n, k = 384, 896
    a = Tensor.empty(m, 1, k, dtype=dtypes.int8, device="CPU")
    b = Tensor.empty(n//32, k//32, 32, 32, dtype=dtypes.int8, device="CPU")
    if packed: b = b.permute(0, 2, 1, 3)
    b = b.reshape(1, n, k)
    dot = (a.int()*b.int() if widen else a*b).sum(-1, dtype=dtypes.int32)
    call, = dot.schedule_linear().src
    return RockchipCmacRenderer(Target("ROCKCHIP")).lower(call.src[0])

  def test_packed_qkv_core(self):
    for m in (1, 128):
      with self.subTest(m=m): self.assertEqual(self.lower(m), (m, 384, 896, (1, 2, 0)))

  def test_reject_plain_weight_layout(self):
    with self.assertRaisesRegex(ValueError, "unsupported CMAC index"): self.lower(1, packed=False)

  def test_narrow_product_selects_same_atom(self):
    # tinygrad's int8 dot leaves the product narrow and widens at the reduce. The NPU
    # multiplies in hardware, so both graph shapes describe the same signed multiply.
    self.assertEqual(self.lower(1, widen=False), (1, 384, 896, (1, 2, 0)))

  def test_decode_row_has_no_m_range(self):
    # A single output row contracts M away, so the matcher must still find the atom
    # without an M range to count. This is the shipped decode shape.
    x, w = Tensor.empty(1, 896, dtype=dtypes.int8, device="CPU"), Tensor.empty(384, 896, dtype=dtypes.int8, device="CPU")
    call, = x.dot(w.T, dtype=dtypes.int32).schedule_linear().src
    sched = Scheduler(call.src[0], RockchipCmacRenderer(Target("ROCKCHIP")))
    sched.apply_opt(Opt(OptOps.TC, 0, (0, 0, 1)))
    atom, = [u for u in sched.ast.toposort() if u.op is Ops.WMMA]
    self.assertEqual(atom.arg[:3], (CMAC.dims, CMAC.dtype_in, CMAC.threads))
