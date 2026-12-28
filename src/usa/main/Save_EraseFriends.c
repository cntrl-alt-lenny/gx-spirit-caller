#include "../game/save_io.h"
#include <nitro/os_lock.h>

#include "game/friend.h"

extern void ErrorScreen_HaltOnWrite(void);

int Save_EraseFriends(void) {
    int lock;

    if (CARD_IsEnabled()) {
        lock = OS_GetLockID();
        if (lock != -3) {
            u32 status;

            Cartridge_LockBackup((u16)lock);
            if ((gSaveState.error |= !CARDi_RequestStreamCommand(0,
                (unsigned int)(char *)&status, 4, 0, 0, 0, 6, 1, 0)) == 0) {
                status = 0;
                gSaveState.error |= !CARDi_RequestStreamCommand((unsigned int)&status,
                    FRIEND_ADDRESS, 4, 0, 0, 0, 7, 10, 2);
            }
            Cartridge_UnlockBackup(lock & 0xffff);
            OS_ReleaseLockID((u32)lock << 16 >> 16);
        }
    }
    if (Save_HasError()) {
        ErrorScreen_HaltOnWrite();
    }
    return gSaveState.error == 0;
}
