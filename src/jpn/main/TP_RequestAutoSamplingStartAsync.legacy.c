#include "../game/touch_driver.h"
#include <nitro/os_irq.h>
#include <nitro/pxi.h>

#define TOUCH_TAG 6

/* Clear the touch markers in the ring before sending the two sampling parameters. */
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
    if (PXI_SendWordByFifo(TOUCH_TAG, 0x02000100 | (frequency & 0xff), 0) < 0) {
        ok = 0;
    } else if (PXI_SendWordByFifo(TOUCH_TAG, line | 0x01010000, 0) < 0) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (!(unsigned char)ok) {
        OS_RestoreIrq(irq);
        gTpWork.errors |= 2;
        if (gTpWork.callback != 0) {
            gTpWork.callback(1, 4, 0);
        }
        return;
    }
    gTpWork.pendingRequests |= 2;
    gTpWork.errors &= ~2;
    OS_RestoreIrq(irq);
}
