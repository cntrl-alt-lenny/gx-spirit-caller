#include "game/cartridge_state.h"
#include "game/card_service.h"
#include "game/pxi_callbacks.h"
#include <nitro/pxi.h>

void CARD_InitPulledOutCallback(void) {
    PXI_Init();
    PXI_SetFifoRecvCallback(PXI_TAG_CARD_PULLED_OUT, CARDi_PulledOutCallback);
    gCardPulledOutCallback = 0;
}
