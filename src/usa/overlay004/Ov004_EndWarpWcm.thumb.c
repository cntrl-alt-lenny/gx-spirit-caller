#pragma thumb on
#include "ov004_warp.h"

/* Shuts the wireless driver down. */
int Ov004_EndWarpWcm(void) {
    int irq = OS_DisableIrq();

    if (gOv004_WarpDriverState == 3) {
        if (WCM_CleanupAsync() != 3) {
            OS_RestoreIrq(irq);
            return 0;
        }
        gOv004_WarpDriverState = 2;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (Ov004_StartWarpWcmTransition() == 1) {
        gOv004_WarpDriverState = 2;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
