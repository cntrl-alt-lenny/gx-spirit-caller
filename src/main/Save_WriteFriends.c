#include "game/save_io.h"
#include <nitro/os_lock.h>

#include "game/friend.h"

int Save_WriteFriends(Friend *friends) {
    int lock;
    u32 header[2];
    u32 status;

    if (CARD_IsEnabled()) {
        lock = OS_GetLockID();
        if (lock != NO_LOCK_ID) {
            header[0] = FRIEND_MAGIC;
            header[1] = Save_GetChecksum(friends, FRIEND_BYTES);
            Cartridge_LockBackup((u16)lock);
            if ((SAVE_STATE.error |= !readSaveData(0, &status, 4)) == 0) {
                if ((SAVE_STATE.error |= !writeSaveData(FRIEND_ADDRESS, header,
                    sizeof(header))) == 0) {
                    SAVE_STATE.error |= !writeSaveData(FRIEND_ADDRESS + sizeof(header), friends,
                        FRIEND_BYTES);
                }
            }
            Cartridge_UnlockBackup(lock & 0xffff);
            OS_ReleaseLockID((u32)lock << 16 >> 16);
        }
    }
    if (Save_HasError()) {
        ErrorScreen_HaltOnWrite();
    }
    return SAVE_STATE.error == 0;
}
