#include "../game/system_start.h"
#include <nitro/os_lock.h>

/* The number of the lock's holder, 0 when it is free. */
unsigned short OS_ReadOwnerOfLockWord(OSLockWord *lock) {
    return lock->owner;
}
