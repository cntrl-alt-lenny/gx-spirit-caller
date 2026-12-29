#include "../game/system_start.h"

/* Os_LockWord  lock number, address of the lock, callback */

#define CARD_BUS_LOCK 0x027fffe0 /* an OSLockWord that both processors use */

/* Waits for the bus of the game card and takes it for this processor. */
int Os_LockCardBus(int lockId) {
    return Os_LockWord(lockId, CARD_BUS_LOCK, (int)OSi_AllocateCardBus);
}
