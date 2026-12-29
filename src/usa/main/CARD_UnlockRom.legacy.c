#include "../game/card_service.h"
#include "../game/system_start.h"

void CARD_UnlockRom(unsigned short lockId) {
    Os_UnlockCardBus(lockId);
    CARDi_UnlockResource(lockId, 1);
}
