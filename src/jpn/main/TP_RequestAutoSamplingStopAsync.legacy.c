#include "../game/touch_driver.h"
#include <nitro/os_irq.h>
#include <nitro/pxi.h>

#define TOUCH_TAG 6

void TP_RequestAutoSamplingStopAsync(void) {
    int irq = OS_DisableIrq();
    int ok = PXI_SendWordByFifo(TOUCH_TAG, 0x03000200, 0) >= 0;

    if (!ok) {
        OS_RestoreIrq(irq);
        gTpWork.errors |= 4;
        if (gTpWork.callback != 0) {
            gTpWork.callback(2, 4, 0);
        }
        return;
    }
    gTpWork.pendingRequests |= 4;
    gTpWork.errors &= ~4;
    OS_RestoreIrq(irq);
}
