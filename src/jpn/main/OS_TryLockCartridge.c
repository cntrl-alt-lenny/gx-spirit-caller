#include "../game/system_start.h"

struct OSLockWord;

int OS_TryLockCartridge(int lockId) {
    return OSi_DoTryLockByWord(lockId, (struct OSLockWord *)0x27fffe8, OSi_AllocateCartridgeBus,
                               1);
}
