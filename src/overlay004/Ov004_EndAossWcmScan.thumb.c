#pragma thumb on
#include "ov004_aoss.h"

/* Ends the scan. */
int Ov004_EndAossWcmScan(void) {
    int irq = OS_DisableIrq();

    if (gOv004_AossDriverState == 5) {
        if (WCM_SearchAsync(0, 0, 0) == 3) {
            gOv004_AossDriverState = 4;
            OS_RestoreIrq(irq);
            return 1;
        }
    }
    OS_RestoreIrq(irq);
    return 0;
}
