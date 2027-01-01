#include "game/save_io.h"

#include <nitro/os_lock.h>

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
        if (lock != NO_LOCK_ID) {
            Cartridge_LockBackup((u16)lock);
            for (i = 0; i < SAVE_SLOTS && SAVE_STATE.error == 0; i++) {
                slot = (SAVE_STATE.slot - i + SAVE_SLOTS) % SAVE_SLOTS;
                address = SAVE_ADDRESS(slot);
                SAVE_STATE.error |= readSaveData(address, &header, sizeof(header)) == 0;
                if (SAVE_STATE.error == 0 && header.magic == SAVE_MAGIC) {
                    valid = 1;
                    if (header.length > SAVE_BYTES) {
                        valid = 0;
                    } else {
                        buffer = Memory_AllocForGroup(header.length, 4, 0);
                        SAVE_STATE.error |= readSaveData(address + sizeof(header), buffer,
                            header.length) == 0;
                        if (header.length == SAVE_BYTES) {
                            if (header.checksum != Save_GetChecksum(buffer, header.length)) {
                                valid = 0;
                            } else {
                                MIi_CpuCopy16(buffer, &gSave, header.length);
                            }
                        } else {
                            /* A compressed block: its first word holds the unpacked size above
                             * the low byte. */
                            if ((*buffer >> 8) == SAVE_BYTES &&
                                header.checksum == Save_GetChecksum(buffer, header.length)) {
                                MI_UncompressLZ8(buffer, &gSave);
                            } else {
                                valid = 0;
                            }
                        }
                        Memory_FreeBlock(buffer);
                    }
                    if (SAVE_STATE.error == 0 && valid) {
                        u32 sequence = header.sequence;

                        SAVE_STATE.slot = slot;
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
        SAVE_STATE.slot = -1;
        Save_DeleteAll();
        return 1;
    }
    return SAVE_STATE.error == 0;
}
