#include "../game/save_words.h"
#include "../game/data_strings.h"

/* Save_CheckBackup: check the save data on the backup chip of the card at start-up, and format it if
 * needed. Returns 0 if there were blocks but none was good.
 *
 * The four state words are variables of this file. The original keeps the error word in a register
 * through the two clearing loops, which the compiler does not do for a member of a structure, and
 * reaches all four through one address, which it does only in the file that defines them. They lie
 * in the order gSaveState, sError, sInvalid, sSlot. The other files of the save data read them
 * as one structure at gSaveState. */
#include "game/types.h"
#include <nitro/mi.h>
#include <nitro/os_lock.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

typedef struct { u8 name[8]; u16 version; u16 pad; } Header;
typedef struct { u32 magic, sequence, length, checksum; } Block;
typedef struct { u32 type : 8; u32 size : 24; } Packed;

#define BLOCK_MAGIC 0x59474454 /* "TDGY" */
#define BLOCK_BYTES 0x1b0c
#define BLOCK_ADDRESS(i) (0x20000 + (i) * 0x4000)

extern int CARD_IsEnabled(void);
/* The caller narrows the lock ID to 16 bits before both calls. */
extern void Cartridge_LockBackup(int lock_id);
extern void Cartridge_UnlockBackup(int lock_id);
extern int CARD_IdentifyBackup(int type);
extern int CARDi_RequestStreamCommand(unsigned int src, unsigned int dst, unsigned int length,
    void (*callback)(void *), void *arg, int async, int type, int retry, int mode);
extern void *Memory_AllocForGroup(int size, int alignment, int group);
extern void Memory_FreeBlock(void *block);
extern u32 Save_GetChecksum(const void *data, u32 length);
extern int Save_HasError(void);
extern void ErrorScreen_HaltOnRead(void);

static int sInvalid = 0;
static int sError = 0;
SaveState gSaveState[SAVE_LABEL_COUNT] = { { 0 } };
static int sSlot = 0;

static inline int ReadBackup(u32 src, void *dst, u32 length) {
    return CARDi_RequestStreamCommand(src, (u32)dst, length, 0, 0, 0, 6, 1, 0);
}

static inline int WriteBackup(u32 dst, const void *src, u32 length) {
    return CARDi_RequestStreamCommand((u32)src, dst, length, 0, 0, 0, 7, 10, 2);
}

int Save_CheckBackup(void) {
    Header header;
    Block block;
    int id;
    int i;
    u32 newest;
    Packed *data;
    u32 address;

    sInvalid = 0;
    sSlot = -1;
    if (CARD_IsEnabled() != 0) {
        id = OS_GetLockID();
        if (id != -3) {
            Cartridge_LockBackup((u16)id);
            CARD_IdentifyBackup(0x1202);
            sError |= !ReadBackup(0, &header, sizeof(header));
            if (sError == 0) {
                if (strncmp(header.name, gSaveHeaderMagic, 8) == 0
                    && (u8)((header.version & 0xf0) >> 4) == 2) {
                    sInvalid = 1;
                    newest = 0;
                    for (i = 0, address = BLOCK_ADDRESS(0); i < 8 && sError == 0;
                         address += 0x4000, i++) {
                        sError |= !ReadBackup(address, &block, sizeof(block));
                        if (block.magic == BLOCK_MAGIC) {
                            if (sInvalid && block.length <= BLOCK_BYTES) {
                                data = Memory_AllocForGroup(block.length, 4, 0);
                                sError |= !ReadBackup(address + sizeof(block), data, block.length);
                                if (block.length == BLOCK_BYTES) {
                                    if (block.checksum == Save_GetChecksum(data, block.length)) {
                                        sInvalid = 0;
                                    }
                                } else if (data->size == BLOCK_BYTES) {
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
                        sSlot = -1;
                        MI_CpuFill8(&block, 0, sizeof(block));
                        for (i = 0; i < 8 && sError == 0; i++) {
                            sError |= !WriteBackup(BLOCK_ADDRESS(i), &block, sizeof(block));
                        }
                        sError |= !WriteBackup(0x8000, &block, 4);
                        for (i = 0; i < 50 && sError == 0; i++) {
                            sError |= !WriteBackup(0x10000 + i * 0x200, &block, 4);
                        }
                    } else {
                        sInvalid = 0;
                    }
                } else {
                    strncpy((char *)header.name, (const char *)gSaveHeaderMagic, 8);
                    header.version = 0x20;
                    sError |= !WriteBackup(0, &header, sizeof(header));
                    MI_CpuFill8(&block, 0, sizeof(block));
                    for (i = 0; i < 8 && sError == 0; i++) {
                        sError |= !WriteBackup(BLOCK_ADDRESS(i), &block, sizeof(block));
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
