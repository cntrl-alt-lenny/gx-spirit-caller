#include "game/touch_driver.h"
#include <nitro/os_irq.h>
#include <nitro/pxi.h>
#include "game/pxi_callbacks.h"

void TP_RequestSamplingAsync(void) {
    int irq = OS_DisableIrq();
    int ok = PXI_SendWordByFifo(PXI_TAG_TOUCH, 0x3000000, 0) >= 0;

    if (!ok) {
        OS_RestoreIrq(irq);
        gTpWork.errors |= 1 << TP_REQUEST_SAMPLE;
        if (gTpWork.callback != 0) {
            gTpWork.callback(TP_REQUEST_SAMPLE, TP_RESULT_CHANNEL_FAILED, 0);
        }
        return;
    }

    gTpWork.pendingRequests |= 1 << TP_REQUEST_SAMPLE;
    gTpWork.errors &= ~(1 << TP_REQUEST_SAMPLE);
    OS_RestoreIrq(irq);
}
