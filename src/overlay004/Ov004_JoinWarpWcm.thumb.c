#pragma thumb on
#include "ov004_warp.h"

/* Joins a network. */
int Ov004_JoinWarpWcm(ClientNetwork *desc, void *wepKey, u32 mode) {
    int irq = OS_DisableIrq();

    gOv004_WarpJoinMode = mode;
    if (wepKey != 0) {
        MI_CpuCopyBytes(wepKey, gOv004_WarpJoinKey, 0x60);
    } else {
        MI_CpuFill8(gOv004_WarpJoinKey, 0, 0x60);
    }
    Copy32(desc, gOv004_WarpJoinDesc, sizeof(*desc));
    if (Ov004_StartWarpWcmTransition() == 1) {
        gOv004_WarpDriverState = DRIVER_JOINING;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (gOv004_WarpDriverState == DRIVER_IDLE) {
        if (WCM_ConnectAsync((struct WcmBssDesc *)gOv004_WarpJoinDesc, gOv004_WarpJoinKey,
                             gOv004_WarpJoinMode) == WCM_RESULT_STARTED) {
            gOv004_WarpDriverState = DRIVER_JOINING;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
