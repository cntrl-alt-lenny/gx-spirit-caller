/* Os_UnlockWord: thunk — `OSi_DoUnlockByWord` with r3 = mov #0x0. */

#include "../game/system_start.h"

struct OSLockWord;

int Os_UnlockWord(int id, struct OSLockWord *lock, void (*callback)(void)) {
    return OSi_DoUnlockByWord(id, lock, callback, 0x0);
}
