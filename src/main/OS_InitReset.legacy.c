#include <nitro/pxi.h>

extern unsigned short gOsiResetInitDone;
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void OSi_CommonCallback(int, unsigned int);

void OS_InitReset(void) {
    if (gOsiResetInitDone) {
        return;
    }
    gOsiResetInitDone = 1;
    PXI_Init();
    while (!PXI_IsCallbackReady(12, 1)) {
    }
    PXI_SetFifoRecvCallback(12, (void (*)(int, unsigned int, int))OSi_CommonCallback);
}
