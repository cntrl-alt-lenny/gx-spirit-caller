#include "../game/system_start.h"
#include <nitro/os_lock.h>

#define CARTRIDGE_BUS_LOCK ((OSLockWord *)0x027fffe8)

/* Returns 0, or -2 when lockId does not hold the bus of the cartridge slot. */
int Os_UnlockCartridgeBus(int lockId) {
    return OSi_DoUnlockByWord(lockId, CARTRIDGE_BUS_LOCK, OSi_FreeCartridgeBus, 1);
}
