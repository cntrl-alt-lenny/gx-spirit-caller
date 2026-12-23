#include <nitro/pxi.h>

extern void PXI_SetFifoRecvCallback(int code, void (*callback)(void));
extern void CARDi_PulledOutCallback(void);
extern int data_021a8c44;

void CARD_InitPulledOutCallback(void) {
    PXI_Init();
    PXI_SetFifoRecvCallback(0xe, CARDi_PulledOutCallback);
    data_021a8c44 = 0;
}
