#include "game/shared_work.h"
#include "game/system_start.h"

struct OSLockWord;
extern int Os_UnlockWord(int id, struct OSLockWord *lock, void (*callback)(void)); /* lock number, address of the lock, callback */

/* Returns 0, or -2 when lockId does not hold the bus of the game card. */
int Os_UnlockCardBus(int lockId) {
    return Os_UnlockWord(lockId, (struct OSLockWord *)CARD_BUS_LOCK, OSi_FreeCardBus);
}
