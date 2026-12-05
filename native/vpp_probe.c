/*
 * vpp_probe.c -- SCAFFOLD for the PSVR's proprietary AMP/VPP display pipeline.
 *
 * NOT a working display driver yet. This proves the native cross-compile plus
 * QEMU user-mode emulation pipeline end to end, and defines the real ioctl
 * constants read directly from the PSVR's own shipped kernel source
 * (arch/arm/mach-berlin/modules/amp_core/kernel/amp_ioctl.h,
 *  github.com/fail0verflow/sony-psvr-linux), so the real ioctl sequence the
 * graphics-feasibility research is still mapping out can be dropped straight
 * into open_vpp()/push_frame() below without re-deriving these constants.
 *
 * Confirmed from source (not guessed):
 *   VPP_IOCTL_VBI_DMA_CFGQ            0xbeef0001
 *   VPP_IOCTL_VBI_BCM_CFGQ            0xbeef0002
 *   VPP_IOCTL_VDE_BCM_CFGQ            0xbeef0003
 *   VPP_IOCTL_GET_MSG                 0xbeef0004
 *   VPP_IOCTL_START_BCM_TRANSACTION   0xbeef0005
 *   VPP_IOCTL_BCM_SCHE_CMD            0xbeef0006
 *   VPP_IOCTL_INTR_MSG                0xbeef0007
 *   CEC_IOCTL_RX_MSG_BUF_MSG          0xbeef0008
 *   VDEC_IOCTL_ENABLE_INT             0xbeef1001
 *   AOUT_IOCTL_START_CMD              0xbeef2001
 *   AOUT_IOCTL_STOP_CMD               0xbeef2002
 *   AIP_IOCTL_START_CMD               0xbeef2003
 *   AIP_IOCTL_STOP_CMD                0xbeef2004
 *   AIP_AVIF_IOCTL_START_CMD          0xbeef2005
 *   AIP_AVIF_IOCTL_STOP_CMD           0xbeef2006
 *   AIP_AVIF_IOCTL_SET_MODE           0xbeef2007
 *   AIP_IOCTL_GET_MSG_CMD             0xbeef2008
 *   AIP_IOCTL_SemUp_CMD               0xbeef2009
 *
 * Under QEMU user-mode emulation (no real hardware), the open() call below is
 * EXPECTED to fail: there is no /dev/vpp node in an emulated userspace with no
 * kernel driver underneath it. That is the correct, honest result at this
 * stage. CI is verifying that the program builds for ARMv7 and that its
 * control flow (argument handling, constant values, error handling) runs
 * correctly, not that it drives real hardware. The real test happens on the
 * device, once gates G1 and G2 are solved and this scaffold is filled in with
 * the real ioctl sequence.
 */
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define VPP_IOCTL_VBI_DMA_CFGQ            0xbeef0001u
#define VPP_IOCTL_VBI_BCM_CFGQ            0xbeef0002u
#define VPP_IOCTL_VDE_BCM_CFGQ            0xbeef0003u
#define VPP_IOCTL_GET_MSG                 0xbeef0004u
#define VPP_IOCTL_START_BCM_TRANSACTION   0xbeef0005u
#define VPP_IOCTL_BCM_SCHE_CMD            0xbeef0006u
#define VPP_IOCTL_INTR_MSG                0xbeef0007u
#define CEC_IOCTL_RX_MSG_BUF_MSG          0xbeef0008u
#define VDEC_IOCTL_ENABLE_INT             0xbeef1001u
#define AOUT_IOCTL_START_CMD              0xbeef2001u
#define AOUT_IOCTL_STOP_CMD               0xbeef2002u
#define AIP_IOCTL_START_CMD               0xbeef2003u
#define AIP_IOCTL_STOP_CMD                0xbeef2004u
#define AIP_AVIF_IOCTL_START_CMD          0xbeef2005u
#define AIP_AVIF_IOCTL_STOP_CMD           0xbeef2006u
#define AIP_AVIF_IOCTL_SET_MODE          0xbeef2007u
#define AIP_IOCTL_GET_MSG_CMD             0xbeef2008u
#define AIP_IOCTL_SemUp_CMD               0xbeef2009u

typedef struct { unsigned int cmd; const char *name; } ioctl_entry;

static const ioctl_entry KNOWN_IOCTLS[] = {
  { VPP_IOCTL_VBI_DMA_CFGQ,          "VPP_IOCTL_VBI_DMA_CFGQ" },
  { VPP_IOCTL_VBI_BCM_CFGQ,          "VPP_IOCTL_VBI_BCM_CFGQ" },
  { VPP_IOCTL_VDE_BCM_CFGQ,          "VPP_IOCTL_VDE_BCM_CFGQ" },
  { VPP_IOCTL_GET_MSG,               "VPP_IOCTL_GET_MSG" },
  { VPP_IOCTL_START_BCM_TRANSACTION, "VPP_IOCTL_START_BCM_TRANSACTION" },
  { VPP_IOCTL_BCM_SCHE_CMD,          "VPP_IOCTL_BCM_SCHE_CMD" },
  { VPP_IOCTL_INTR_MSG,              "VPP_IOCTL_INTR_MSG" },
  { CEC_IOCTL_RX_MSG_BUF_MSG,        "CEC_IOCTL_RX_MSG_BUF_MSG" },
  { VDEC_IOCTL_ENABLE_INT,           "VDEC_IOCTL_ENABLE_INT" },
  { AOUT_IOCTL_START_CMD,            "AOUT_IOCTL_START_CMD" },
  { AOUT_IOCTL_STOP_CMD,             "AOUT_IOCTL_STOP_CMD" },
  { AIP_IOCTL_START_CMD,             "AIP_IOCTL_START_CMD" },
  { AIP_IOCTL_STOP_CMD,              "AIP_IOCTL_STOP_CMD" },
  { AIP_AVIF_IOCTL_START_CMD,        "AIP_AVIF_IOCTL_START_CMD" },
  { AIP_AVIF_IOCTL_STOP_CMD,         "AIP_AVIF_IOCTL_STOP_CMD" },
  { AIP_AVIF_IOCTL_SET_MODE,         "AIP_AVIF_IOCTL_SET_MODE" },
  { AIP_IOCTL_GET_MSG_CMD,           "AIP_IOCTL_GET_MSG_CMD" },
  { AIP_IOCTL_SemUp_CMD,             "AIP_IOCTL_SemUp_CMD" },
};
#define N_IOCTLS ((int)(sizeof(KNOWN_IOCTLS)/sizeof(KNOWN_IOCTLS[0])))

static int open_vpp(const char *path) {
  int fd = open(path, O_RDWR);
  if (fd < 0) {
    fprintf(stderr, "open(%s) failed: %s", path, strerror(errno));
    fprintf(stderr, " (expected under QEMU/no hardware: there is no real VPP device node here)\n");
  }
  return fd;
}

int main(int argc, char **argv) {
  const char *devpath = argc > 1 ? argv[1] : "/dev/vpp0";

  printf("vpp_probe: PSVR AMP/VPP ioctl scaffold\n");
  printf("Known ioctl constants (from PSVR's own shipped kernel source):\n");
  for (int i = 0; i < N_IOCTLS; i++) {
    printf("  %-32s = 0x%08x\n", KNOWN_IOCTLS[i].name, KNOWN_IOCTLS[i].cmd);
  }

  int fd = open_vpp(devpath);
  if (fd < 0) {
    printf("No device present (expected in CI/emulation). Scaffold logic ran to completion.\n");
    return 0; /* a missing device node is the EXPECTED result here, not a failure of this scaffold */
  }

  /* The real push-one-framebuffer ioctl sequence goes here once the
   * graphics-feasibility research confirms it. */
  close(fd);
  return 0;
}
