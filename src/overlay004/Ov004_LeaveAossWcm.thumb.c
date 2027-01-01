#pragma thumb on
#include "ov004_aoss.h"

/* Leaves the network joined. */
int Ov004_LeaveAossWcm(void) {
    int irq = OS_DisableIrq();

    if (gOv004_AossDriverState == DRIVER_JOINED) {
        if (WCM_DisconnectAsync() == WCM_RESULT_STARTED) {
            gOv004_AossDriverState = DRIVER_BECOMING_IDLE;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
