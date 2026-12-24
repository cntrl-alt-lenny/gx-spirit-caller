#pragma thumb on
#include "ov004_aoss.h"

/* Leaves the network joined. */
int Ov004_LeaveAossWcm(void) {
    int irq = OS_DisableIrq();

    if (gOv004_AossDriverState == 7) {
        if (WCM_DisconnectAsync() == 3) {
            gOv004_AossDriverState = 4;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
