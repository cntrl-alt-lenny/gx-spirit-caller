#include <nitro/os_irq.h>
#include <nitro/pxi.h>

#include "../game/touch_panel.h"

#define TOUCH_TAG 6

typedef struct {
    void (*callback)(int, int, int);
    unsigned char pad04[0x30];
    volatile unsigned short errors;
    volatile unsigned short pendingRequests;
} TouchInput;
extern TouchInput gTpWork;

void TP_RequestSamplingAsync(void) {
    int irq = OS_DisableIrq();
    int ok = PXI_SendWordByFifo(TOUCH_TAG, 0x3000000, 0) >= 0;

    if (!ok) {
        OS_RestoreIrq(irq);
        gTpWork.errors |= 1;
        if (gTpWork.callback != 0) {
            gTpWork.callback(0, 4, 0);
        }
        return;
    }

    gTpWork.pendingRequests |= 1;
    gTpWork.errors &= ~1;
    OS_RestoreIrq(irq);
}
