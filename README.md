# psvr-reborn-build

Cloud cross-build of a custom Linux kernel for the **Sony PlayStation VR processor unit**
(Marvell 88DE3214 / BG2Q4K, "morpheus" board). Part of the PSVR Reborn standalone-device research project.

**Everything runs on free GitHub-hosted runners.** No personal machine is used or modified. The runner
clones the public GPLv2 vendor source itself, so nothing large is uploaded.

## What the workflow builds
- Target: Linux **3.10.46** vendor tree ([fail0verflow/sony-psvr-linux](https://github.com/fail0verflow/sony-psvr-linux))
- Board: `berlin2q4k-morpheus_release` (device tree) via `berlin2q_morpheus_release_defconfig`
- Toolchain: Linaro **GCC 4.9 2014.09** `arm-linux-gnueabihf` (period-correct for a 2014 kernel)
- Outputs (artifact `psvr-build`): `zImage`, `berlin2q4k-morpheus_release.dtb`, a BusyBox `initramfs.cpio.gz`,
  the `.config`, and full build logs.

## Run it
The workflow runs automatically when the workflow file is pushed, and can be re-run from the
**Actions** tab → *build-psvr-kernel* → **Run workflow**. Download artifacts from the finished run.

## Important
A successful build is a **prepared asset only**. It cannot boot on the unit until two unsolved gates are
met: on-device code execution (secure boot verifies every image) and a tested recovery method. See the
main project's `research/standalone-feasibility.md`. The device tree is expected to build cleanly; the
`zImage` may need toolchain/host fixups — build logs are always uploaded so the workflow can be iterated.

No secrets are used and no personal data is stored in this repository.
