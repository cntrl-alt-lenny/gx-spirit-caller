#pragma thumb on
#include "ov004_aoss.h"

/* Joins a network. */
int Ov004_JoinAossWcm(ClientNetwork *desc, void *wepKey, u32 mode) {
    int irq = OS_DisableIrq();

    gOv004_AossJoinMode = mode;
    if (wepKey != 0) {
        MI_CpuCopyBytes(wepKey, gOv004_AossJoinKey, 0x50);
    } else {
        MI_CpuFill8(gOv004_AossJoinKey, 0, 0x50);
    }
    Copy32(desc, gOv004_AossJoinDesc, sizeof(*desc));
    if (Ov004_StartAossWcmTransition() == 1) {
        gOv004_AossDriverState = DRIVER_JOINING;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (gOv004_AossDriverState == DRIVER_IDLE) {
        if (WCM_ConnectAsync((struct WcmBssDesc *)gOv004_AossJoinDesc, gOv004_AossJoinKey,
                             gOv004_AossJoinMode) == WCM_RESULT_STARTED) {
            gOv004_AossDriverState = DRIVER_JOINING;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
