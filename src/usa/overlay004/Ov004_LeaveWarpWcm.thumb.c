#pragma thumb on
#include "ov004_warp.h"

/* Leaves the network joined. */
int Ov004_LeaveWarpWcm(void) {
    int irq = OS_DisableIrq();

    if (gOv004_WarpDriverState == 7) {
        if (WCM_DisconnectAsync() == 3) {
            gOv004_WarpDriverState = 4;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
