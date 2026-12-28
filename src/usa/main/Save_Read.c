#include "../game/save_io.h"

#include <nitro/os_lock.h>

extern void Save_FindRecipes(void);
extern void ErrorScreen_HaltOnRead(void);

/* Try the newest slot first, then older copies. A short block holds compressed data. */
int Save_Read(void) {
    SaveBlock header;
    int success = 0;
    u32 lock;
    int i, slot, valid;
    u32 *buffer;
    int address;

    if (Save_Exists() && CARD_IsEnabled()) {
        lock = OS_GetLockID();
        if (lock != -3) {
            Cartridge_LockBackup((u16)lock);
            for (i = 0; i < SAVE_SLOTS && gSaveState.error == 0; i++) {
                slot = (gSaveState.slot - i + SAVE_SLOTS) % SAVE_SLOTS;
                address = SAVE_ADDRESS(slot);
                gSaveState.error |= readSaveData(address, &header, sizeof(header)) == 0;
                if (gSaveState.error == 0 && header.magic == SAVE_MAGIC) {
                    valid = 1;
                    if (header.length > SAVE_BYTES) {
                        valid = 0;
                    } else {
                        buffer = Task_PostLocked(header.length, 4, 0);
                        gSaveState.error |= readSaveData(address + sizeof(header), buffer,
                            header.length) == 0;
                        if (header.length == SAVE_BYTES) {
                            if (header.checksum != Save_GetChecksum(buffer, header.length)) {
                                valid = 0;
                            } else {
                                MIi_CpuCopy16(buffer, &gSave, header.length);
                            }
                        } else {
                            if ((*buffer >> 8) == SAVE_BYTES &&
                                header.checksum == Save_GetChecksum(buffer, header.length)) {
                                MI_UncompressLZ8(buffer, &gSave);
                            } else {
                                valid = 0;
                            }
                        }
                        Task_InvokeLocked(buffer);
                    }
                    if (gSaveState.error == 0 && valid) {
                        u32 sequence = header.sequence;

                        gSaveState.slot = slot;
                        SAVE_SEQUENCE = sequence;
                        success = 1;
                        break;
                    }
                }
            }
            Cartridge_UnlockBackup(lock & 0xffff);
            OS_ReleaseLockID(lock);
            if (success) {
                Save_FindRecipes();
            }
        }
    }
    if (Save_HasError()) {
        ErrorScreen_HaltOnRead();
    }
    if (!success) {
        gSaveState.slot = -1;
        Save_DeleteAll();
        return 1;
    }
    return gSaveState.error == 0;
}
