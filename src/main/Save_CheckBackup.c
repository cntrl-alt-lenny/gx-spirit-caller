#include "game/save_io.h"
#include "game/save_words.h"
#include "game/data_strings.h"

#include "game/types.h"
#include <nitro/mi.h>
#include <nitro/os_lock.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

typedef struct {
    u8 name[8];
    u16 version;                /* the format number is in bits 4 to 7 */
    u16 pad;
} BackupHeader;
typedef struct {
    u32 type : 8;
    u32 size : 24;
} PackedRecord;

#define SAVE_FORMAT 2          /* BackupHeader.version >> 4 */

extern int CARD_IdentifyBackup(int type);

static int sInvalid = 0;
static int sError = 0;
SaveState gSaveState[SAVE_LABEL_COUNT] = {{0}};
static int sSlot = 0;

/* Check the save data on the backup chip of the card at start-up, and format it if needed.
 * Returns 0 if there were blocks but none was good.
 *
 * The four state words are variables of this file. The original keeps the error word in a
 * register through the two clearing loops, which the compiler does not do for a member of a
 * structure, and reaches all four through one address, which it does only in the file that
 * defines them. They lie in the order gSaveState, sError, sInvalid, sSlot. The other files of the
 * save data read them as one structure at gSaveState. */
int Save_CheckBackup(void) {
    BackupHeader header;
    SaveBlock block;
    int id;
    int i;
    u32 newest;
    PackedRecord *data;
    u32 address;

    sInvalid = 0;
    sSlot = -1;
    if (CARD_IsEnabled() != 0) {
        id = OS_GetLockID();
        if (id != NO_LOCK_ID) {
            Cartridge_LockBackup((u16)id);
            CARD_IdentifyBackup(0x1202);
            sError |= !readSaveData(0, &header, sizeof(header));
            if (sError == 0) {
                if (strncmp(header.name, gSaveHeaderMagic, sizeof(header.name)) == 0 &&
                    (u8)((header.version & 0xf0) >> 4) == SAVE_FORMAT) {
                    sInvalid = 1;
                    newest = 0;
                    for (i = 0, address = SAVE_ADDRESS(0); i < SAVE_SLOTS && sError == 0;
                         address += 0x4000, i++) {
                        sError |= !readSaveData(address, &block, sizeof(block));
                        if (block.magic == SAVE_MAGIC) {
                            if (sInvalid && block.length <= SAVE_BYTES) {
                                data = Memory_AllocForGroup(block.length, 4, 0);
                                sError |= !readSaveData(address + sizeof(block), data, block.length);
                                if (block.length == SAVE_BYTES) {
                                    if (block.checksum == Save_GetChecksum(data, block.length)) {
                                        sInvalid = 0;
                                    }
                                } else if (data->size == SAVE_BYTES) {
                                    if (block.checksum == Save_GetChecksum(data, block.length)) {
                                        sInvalid = 0;
                                    }
                                }
                                Memory_FreeBlock(data);
                            }
                            if (newest <= block.sequence) {
                                newest = block.sequence;
                                sSlot = i;
                            }
                        }
                    }
                    if (sSlot >= 0 && sInvalid) {
                        /* No block is good: erase the save slots, the friends and the recipes. */
                        sSlot = -1;
                        MI_CpuFill8(&block, 0, sizeof(block));
                        for (i = 0; i < SAVE_SLOTS && sError == 0; i++) {
                            sError |= !writeSaveData(SAVE_ADDRESS(i), &block, sizeof(block));
                        }
                        sError |= !writeSaveData(FRIEND_ADDRESS, &block, sizeof(block.magic));
                        for (i = 0; i < SAVE_RECIPES && sError == 0; i++) {
                            sError |= !writeSaveData(RECIPE_ADDRESS(i), &block, sizeof(block.magic));
                        }
                    } else {
                        sInvalid = 0;
                    }
                } else {
                    strncpy((char *)header.name, (const char *)gSaveHeaderMagic, sizeof(header.name));
                    header.version = SAVE_FORMAT << 4;
                    sError |= !writeSaveData(0, &header, sizeof(header));
                    MI_CpuFill8(&block, 0, sizeof(block));
                    for (i = 0; i < SAVE_SLOTS && sError == 0; i++) {
                        sError |= !writeSaveData(SAVE_ADDRESS(i), &block, sizeof(block));
                    }
                }
            }
            Cartridge_UnlockBackup(id & 0xffff);
            OS_ReleaseLockID(id);
        }
    }
    if (Save_HasError()) {
        ErrorScreen_HaltOnRead();
    }
    return !sInvalid;
}
