# Static review: `antonioacg/rknpu-rk3588` (vendor rknpu on mainline)

Date: 2026-12-08. Repo commit `deaea9e`; driver submodule `w568w/rknpu-module` commit
`1466311` (vendor `rknpu` 0.9.8). **Static review only**: the module was built but never
`insmod`-ed, and no NPU submit was made. This is not a formal security audit.

## What actually ran on this board

| action | ran? | notes |
| --- | --- | --- |
| `git clone --recurse-submodules` | yes | fetched the repo and five submodules |
| `scripts/build-module.sh` | yes (user) | staged/patched/built `rknpu.ko`; no install |
| `scripts/apply-overlay.sh` | yes (root) | merged the NPU overlay into the boot DTB; backed it up |
| `blacklist rocket` + `rmmod` + reboot | yes (root) | the board crashed/rebooted twice |
| `scripts/install-dkms.sh` | **no** | would install/auto-load the module |
| `scripts/test-inference.sh` / `test-rknn.sh` | **no** | network/binary test path |
| `insmod rknpu.ko` | **no** | the module was never executed |

The pristine DTB was restored from `.mainline-bak`, the blacklist removed, and the stock
in-tree `rocket` is loaded (`/dev/accel/accel0`). The vendor module is not installed,
not auto-loaded, and the port is abandoned on this board.

## Inventory

- 5,910 lines of GPL-2.0 driver source: `rknpu_drv.c` 1,697, `rknpu_gem.c` 1,772,
  `rknpu_job.c` 1,056, `rknpu_debugger.c` 601, `rknpu_iommu.c` 288, `rknpu_devfreq.c` 258,
  `rknpu_reset.c` 158, `rknpu_fence.c` 80.
- The repo is ~1.1 GiB; almost all of that is the `ref/rknn-llm` submodule's prebuilt
  OpenCV Android static archives, plus vendor runtime binaries. Those binaries are not
  auditable here and were not loaded.
- `patches/0001` only makes the private `<linux/devfreq-governor.h>` include conditional;
  it is small and expected.

## Security findings

1. **The author's own audit is open.** Issue #2, "Pre-upstream review: security + memory
   optimization audit", lists: DMA/IOMMU (non-IOMMU mode makes any userspace-triggerable
   DMA mapping effectively unrestricted), ioctl argument validation (sizes, overflow,
   TOCTOU), GEM/dma-buf allocation limits, the render-node permission surface, and DMA
   coherency. The issue's exit criteria (defend every touched line; no leaks over 1M+
   inferences) are unmet. The code is therefore **not audited**.
2. **The overlay deliberately strips `iommus`.** The port runs the vendor driver in
   **non-IOMMU mode**. The vendor ioctl path maps user-supplied addresses; without the
   IOMMU this is the unrestricted-DMA exposure the author flags. The in-tree `rocket`
   driver uses the IOMMU. This is the strongest reason not to run the port on a
   multi-user/networked board with `/dev/dri/renderD129` exposed to the `render` group.
3. **Broad kernel interfaces.** The module has `module_param(bypass_irq_handler, 0644)`
   and `module_param(bypass_soft_reset, 0644)`, debugfs/proc nodes including writable
   `power`/`power_put_delay`, and the full `RKNPU_*` ioctl surface with `copy_from_user`.
   These are normal for the vendor driver but are exactly the surfaces the open audit
   has not cleared.
4. **Unpinned supply chain in `test-inference.sh`.** It downloads `librknnrt.so`, a
   header and a model from `raw.githubusercontent.com/airockchip/rknn-toolkit2/master`
   (the moving `master`, not a pinned commit), links the binary into a test and runs it.
   Not executed here. A pinned hash/commit is the minimum before using it.
5. **No malicious kernel behavior found in the static scan.** The module source scan
   found no `call_usermodehelper`, `request_firmware`, `filp_open`, `kernel_read/write`,
   `kallsyms_lookup_name`, `/dev/mem`, socket/netlink, or credential APIs. The ioctl and
   debugfs code is the expected vendor surface. The scripts other than
   `test-inference.sh` have no network access; `apply-overlay.sh` writes only the backed
   up boot DTB, `build-module.sh` compiles as the user, and `install-dkms.sh` was not run.

## Why the board crashed

The crash occurred during the boot-DTB/blacklist bring-up, before `rknpu.ko` was ever
loaded. The overlay deletes the mainline sibling cores and IOMMUs and converts
`npu@fdab0000`; this board is an Orange Pi 5 (`rk3588s-orangepi-5.dtb`, kernel 6.18.24),
while the port was tested on an Orange Pi 5 Pro (RK3588S, 6.18.22). The exact fault was
not isolated because the module never ran. The crash is a **reliability/DTB**
incompatibility, not evidence of malicious code.

## Verdict

- **Did it work?** Built, yes; end-to-end, **no**. The board crashed twice at the
  boot-DTB stage; the module was never loaded; the attempt was reverted.
- **Safe/malicious?** No evidence of malicious intent in the reviewed code, but it is
  **not safe to certify**: unaudited third-party kernel code, non-IOMMU DMA, unresolved
  ioctl/debugfs/OOM risks, and an unpinned binary test. Treat it as untrusted.
- **Use instead:** the in-tree mainline `rocket` driver is the reviewed path and is what
  this board runs. If the vendor ABI is needed later, `marfrit/rkopnu` (a fork of the
  in-tree `rocket` with the vendor ioctl ABI) is a more mainline-based alternative, but
  it is also third-party and must be reviewed; a retry of any out-of-tree NPU module
  needs a serial console, a full source review, and a backup boot.
