#include <nitro/os_irq.h>
#include <nitro/pxi.h>

struct State {
    void (*callback)(int, int, int);
    unsigned char pad4[0x30];
    unsigned short flags;
    unsigned short active;
};
extern struct State gTpWork;

void TP_RequestAutoSamplingStopAsync(void) {
    int state = OS_DisableIrq();
    int ok = PXI_SendWordByFifo(6, 0x03000200, 0) >= 0;

    if (!ok) {
        OS_RestoreIrq(state);
        gTpWork.flags |= 4;
        if (gTpWork.callback != 0) {
            gTpWork.callback(2, 4, 0);
        }
        return;
    }
    gTpWork.active |= 4;
    ((unsigned short *)&gTpWork)[26] &= ~4;
    OS_RestoreIrq(state);
}
