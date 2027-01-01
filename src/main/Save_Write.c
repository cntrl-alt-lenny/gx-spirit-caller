#include "game/file_io.h"
#include "game/scene.h"
#include "game/save_io.h"

#include <nitro/os_lock.h>

/* Packs the save (stores it plain if packing fails: Compression_PackLz then gives 0) and writes
 * header and data into the next two of the SAVE_SLOTS slots, so the older copies stay. The
 * checksum covers the bytes as stored. Returns 1 without error. */
int Save_Write(void) {
    u8 *buffer;
    int copy;
    int error;
    SaveBlock header;
    int lock, address;
    void *data;

    Scene_RecordCurrent();
    buffer = Memory_AllocForGroup(SAVE_BYTES, 4, 0);
    header.magic = SAVE_MAGIC;
    header.sequence = ++SAVE_SEQUENCE;
    data = buffer;
    header.length = Compression_PackLz((u8 *)&gSave, SAVE_BYTES, buffer);
    if (header.length == 0) {
        header.length = SAVE_BYTES;
        data = &gSave;
    }
    header.checksum = Save_GetChecksum(data, header.length);
    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != NO_LOCK_ID) {
            Cartridge_LockBackup(lock & 0xffff);
            /* A test read of four bytes into `copy`; only its success counts. */
            error = SAVE_STATE.error |= !CARDi_RequestStreamCommand(0, (u32)&copy,
                sizeof(copy), 0, 0, 0, 6, 1, 0);
            for (copy = 0; copy < 2 && error == 0; copy++) {
                SAVE_STATE.slot++;
                address = SAVE_STATE.slot % SAVE_SLOTS;
                address = SAVE_ADDRESS(address);
                error = SAVE_STATE.error |= !writeSaveData(address, &header, sizeof(header));
                if (error) {
                    break;
                }
                error = SAVE_STATE.error |= !writeSaveData(address + sizeof(header), data,
                    header.length);
                if (error) {
                    break;
                }
            }
            Cartridge_UnlockBackup((u16)lock);
            OS_ReleaseLockID((u16)lock);
        }
    }
    Memory_FreeBlock(buffer);
    if (Save_HasError()) {
        ErrorScreen_HaltOnWrite();
    }
    return SAVE_STATE.error == 0;
}
