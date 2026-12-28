#include "../game/save_io.h"
#include <nitro/os_lock.h>


extern void ErrorScreen_HaltOnWrite(void);

int Save_EraseBlocks(void) {
    int lock;
    int header;
    int i;
    u32 address;

    if (CARD_IsEnabled()) {
        lock = OS_GetLockID();
        if (lock != -3) {
            int zeros[4] = {0, 0, 0, 0};

            Cartridge_LockBackup((u16)lock);
            SAVE_STATE.error |= !readSaveData(0, &header, 4);
            for (i = 0, address = SAVE_ADDRESS(0); i < SAVE_SLOTS; i++) {
                SAVE_STATE.error |= !writeSaveData(address, zeros, 16);
                address += 0x4000;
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
