#include <nitro/pxi.h>

#define PULLED_OUT_FIFO_TAG 14

extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int)); /* value: the function */
extern void CARDi_PulledOutCallback(int tag, unsigned int data, int flag);
extern int (*gCardPulledOutCallback)(void);

void CARD_InitPulledOutCallback(void) {
    PXI_Init();
    PXI_SetFifoRecvCallback(PULLED_OUT_FIFO_TAG, CARDi_PulledOutCallback);
    gCardPulledOutCallback = 0;
}
