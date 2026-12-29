#include "../game/card_service.h"
#include "../game/pxi_callbacks.h"
#include <nitro/pxi.h>

#define PULLED_OUT_FIFO_TAG 14

extern int (*gCardPulledOutCallback)(void);

void CARD_InitPulledOutCallback(void) {
    PXI_Init();
    PXI_SetFifoRecvCallback(PULLED_OUT_FIFO_TAG, CARDi_PulledOutCallback);
    gCardPulledOutCallback = 0;
}
