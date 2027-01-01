#pragma thumb on
#include "ov004_aoss.h"

/* Shuts the wireless driver down. */
int Ov004_EndAossWcm(void) {
    int irq = OS_DisableIrq();

    if (gOv004_AossDriverState == DRIVER_IDLE) {
        if (WCM_CleanupAsync() != WCM_RESULT_STARTED) {
            OS_RestoreIrq(irq);
            return 0;
        }
        gOv004_AossDriverState = DRIVER_ENDING;
        OS_RestoreIrq(irq);
        return 1;
    }
    if (Ov004_StartAossWcmTransition() == 1) {
        gOv004_AossDriverState = DRIVER_ENDING;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
