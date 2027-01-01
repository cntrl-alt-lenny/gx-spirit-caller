#include "game/shared_work.h"
#include "game/system_start.h"

/* Waits for the bus of the game card and takes it for this processor. */
int Os_LockCardBus(int lockId) {
    return Os_LockWord(lockId, CARD_BUS_LOCK, (int)OSi_AllocateCardBus);
}
