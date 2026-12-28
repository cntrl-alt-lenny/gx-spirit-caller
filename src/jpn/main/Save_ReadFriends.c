#include <nitro/mi.h>
#include <nitro/os_lock.h>

#include "game/friend.h"

/* These two labels must remain a word array and a scalar to match the load order. */
extern int gSaveState[];
extern u32 data_020c3f48;            /* largest lastMet value */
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
            gSaveState[1] |= !CARDi_RequestStreamCommand(0x8000, (unsigned int)header, 8, 0, 0, 0, 6, 1, 0);
            if (gSaveState[1] == 0 && header[0] == 0x59474652) {
                gSaveState[1] |= !CARDi_RequestStreamCommand(0x8008, (unsigned int)friends,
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
            if (friends->lastMet > data_020c3f48) {
                data_020c3f48 = friends->lastMet;
            }
        }
    }
    if (gSaveState[1] == 0 && ok) {
        return 1;
    }
    return 0;
}
