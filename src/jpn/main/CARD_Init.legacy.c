#include "../game/card_service.h"

extern int gCartridgeRomOffset;       /* added to every ROM address in CARDi_ReadRom */
extern void *gCardRomReader;     /* the function that reads the ROM */

void CARD_Init(void) {
    CardService *service = &gCartridgeState;

    if (service->flags != 0) {
        return;
    }
    service->flags = CARD_FLAG_INITIALIZED;
    service->source = service->dest = service->remaining = 0;
    service->dma = -1;
    service->callback = 0;
    service->callbackArg = 0;
    gCartridgeRomOffset = 0;
    CARDi_InitCommon();
    gCardRomReader = CARDi_GetRomAccessor();
    CARD_InitPulledOutCallback();
}
