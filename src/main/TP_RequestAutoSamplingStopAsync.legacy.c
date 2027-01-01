#include "game/touch_driver.h"
#include <nitro/os_irq.h>
#include <nitro/pxi.h>
#include "game/pxi_callbacks.h"

void TP_RequestAutoSamplingStopAsync(void) {
    int irq = OS_DisableIrq();
    int ok = PXI_SendWordByFifo(PXI_TAG_TOUCH, 0x03000200, 0) >= 0;

    if (!ok) {
        OS_RestoreIrq(irq);
        gTpWork.errors |= 1 << TP_REQUEST_AUTO_STOP;
        if (gTpWork.callback != 0) {
            gTpWork.callback(TP_REQUEST_AUTO_STOP, TP_RESULT_CHANNEL_FAILED, 0);
        }
        return;
    }
    gTpWork.pendingRequests |= 1 << TP_REQUEST_AUTO_STOP;
    gTpWork.errors &= ~(1 << TP_REQUEST_AUTO_STOP);
    OS_RestoreIrq(irq);
}
