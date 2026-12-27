#include <nitro/pxi.h>

extern unsigned short data_021a6610;
extern void PXI_SetFifoRecvCallback(int slot, int value);
extern void OSi_CommonCallback(int, unsigned int);

void OS_InitReset(void) {
    if (data_021a6610) {
        return;
    }
    data_021a6610 = 1;
    PXI_Init();
    while (!PXI_IsCallbackReady(12, 1)) {
    }
    PXI_SetFifoRecvCallback(12, (int)OSi_CommonCallback);
}
