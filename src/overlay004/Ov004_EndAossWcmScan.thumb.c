#pragma thumb on
#include "ov004_aoss.h"

/* Ends the scan. */
int Ov004_EndAossWcmScan(void) {
    int irq = OS_DisableIrq();

    if (gOv004_AossDriverState == DRIVER_SCANNING) {
        if (WCM_SearchAsync(0, 0, 0) == WCM_RESULT_STARTED) {
            gOv004_AossDriverState = DRIVER_BECOMING_IDLE;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
