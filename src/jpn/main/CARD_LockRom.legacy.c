#include "../game/card_service.h"
#include "../game/system_start.h"

void CARD_LockRom(unsigned short lockId) {
    CARDi_LockResource(lockId, 1);
    Os_LockCardBus(lockId);
}
