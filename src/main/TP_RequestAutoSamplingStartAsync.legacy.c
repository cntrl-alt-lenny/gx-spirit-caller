#include "game/touch_driver.h"
#include <nitro/os_irq.h>
#include <nitro/pxi.h>
#include "game/pxi_callbacks.h"

/* Starts automatic sampling: `frequency` readings in each frame, the first at this screen line
 * (guess), which go round in `entries`. */
void TP_RequestAutoSamplingStartAsync(unsigned int line, unsigned int frequency, void *entries,
    unsigned int count) {
    int irq;
    int ok;
    unsigned int i;

    {
        TpWork *work = &gTpWork;

        work->samples = entries;
        work->index = 0;
        work->frequency = frequency;
        work->count = count;
        for (i = 0; i < count; i++) {
            work->samples[i].touch = 0;
        }
    }
    irq = OS_DisableIrq();
    if (PXI_SendWordByFifo(PXI_TAG_TOUCH, 0x02000100 | (frequency & 0xff), 0) < 0) {
        ok = 0;
    } else if (PXI_SendWordByFifo(PXI_TAG_TOUCH, line | 0x01010000, 0) < 0) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (!(unsigned char)ok) {
        OS_RestoreIrq(irq);
        gTpWork.errors |= 1 << TP_REQUEST_AUTO_START;
        if (gTpWork.callback != 0) {
            gTpWork.callback(TP_REQUEST_AUTO_START, TP_RESULT_CHANNEL_FAILED, 0);
        }
        return;
    }
    gTpWork.pendingRequests |= 1 << TP_REQUEST_AUTO_START;
    gTpWork.errors &= ~(1 << TP_REQUEST_AUTO_START);
    OS_RestoreIrq(irq);
}
