#include "../game/save_io.h"
#include <nitro/os_lock.h>

#include "game/friend.h"

extern void ErrorScreen_HaltOnWrite(void);

int Save_WriteFriends(Friend *friends) {
    int lock;
    u32 header[2];
    u32 status;

    if (CARD_IsEnabled()) {
        lock = OS_GetLockID();
        if (lock != -3) {
            header[0] = FRIEND_MAGIC;
            header[1] = Save_GetChecksum(friends, FRIEND_BYTES);
            Cartridge_LockBackup((u16)lock);
            if ((gSaveState.error |= !readSaveData(0, &status, 4)) == 0) {
                if ((gSaveState.error |= !writeSaveData(FRIEND_ADDRESS, header, 8)) == 0) {
                    gSaveState.error |= !writeSaveData(FRIEND_ADDRESS + 8, friends, FRIEND_BYTES);
                }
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
