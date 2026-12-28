#include <nitro/mi.h>
#include <nitro/os_lock.h>

#include "game/friend.h"

#include "../game/save_words.h"

/* The error word immediately follows the sleep flag in Save_CheckBackup. */
#define SAVE_ERROR SAVE_STATE.error
extern int CARD_IsEnabled(void);
extern void Cartridge_LockBackup(int lock_id);
extern void Cartridge_UnlockBackup(int lock_id);
extern int CARDi_RequestStreamCommand(unsigned int src, unsigned int dst, unsigned int length,
    void (*callback)(void *), void *arg, int async, int type, int retry, int mode);
extern u32 Save_GetChecksum(const void *data, u32 length);
extern int Save_HasError(void);
extern void ErrorScreen_HaltOnRead(void);

int Save_ReadFriends(Friend *friends) {
    int ok = 0;
    int lock;
    u32 header[2];
    int i;

    if (CARD_IsEnabled()) {
        lock = OS_GetLockID();
        if (lock != -3) {
            Cartridge_LockBackup((u16)lock);
            SAVE_ERROR |= !CARDi_RequestStreamCommand(0x8000, (unsigned int)header, 8, 0, 0, 0, 6, 1, 0);
            if (SAVE_ERROR == 0 && header[0] == 0x59474652) {
                SAVE_ERROR |= !CARDi_RequestStreamCommand(0x8008, (unsigned int)friends,
                    sizeof(Friend) * MAX_FRIENDS, 0, 0, 0, 6, 1, 0);
                if (header[1] == Save_GetChecksum(friends, sizeof(Friend) * MAX_FRIENDS)) {
                    ok = 1;
                }
            }
            if (!ok) {
                MI_CpuFill8(friends, 0, sizeof(Friend) * MAX_FRIENDS);
            }
            Cartridge_UnlockBackup(lock & 0xffff);
            OS_ReleaseLockID((u32)lock << 16 >> 16);
        }
    }
    if (Save_HasError()) {
        ErrorScreen_HaltOnRead();
    }

    for (i = 0; i < MAX_FRIENDS; i++, friends++) {
        if (friends->isUsed) {
            if (friends->lastMet > data_020c3f48[0].lastMet) {
                data_020c3f48[0].lastMet = friends->lastMet;
            }
        }
    }
    if (SAVE_ERROR == 0 && ok) {
        return 1;
    }
    return 0;
}
