#include <nitro/pxi.h>

extern void PXI_SetFifoRecvCallback(int code, void (*callback)(int a0, int cmd, int a2));
extern void CARDi_PulledOutCallback(int a0, int cmd, int a2);
extern int data_021a8d24;

void CARD_InitPulledOutCallback(void) {
    PXI_Init();
    PXI_SetFifoRecvCallback(0xe, CARDi_PulledOutCallback);
    data_021a8d24 = 0;
}
