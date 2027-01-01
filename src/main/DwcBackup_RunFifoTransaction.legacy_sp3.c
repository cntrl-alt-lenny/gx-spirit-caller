#include "game/dwc_backup_data.h"
#include "game/cartridge_slot.h"
#include "game/pxi_callbacks.h"
#include <nitro/os_cache.h>
#include <nitro/os_time.h>
#include <nitro/pxi.h>

typedef unsigned int u32;
typedef unsigned long long u64;
extern u64 _ll_udiv(u64, u64);

/* `state`: what is sent next. */
enum {
    BACKUP_READ = 1,
    BACKUP_ALLOW_WRITING = 2,
    BACKUP_WRITE = 3,
    BACKUP_CHECK_ALLOWED = 4, /* reads the status after BACKUP_ALLOW_WRITING */
    BACKUP_WAIT_WRITTEN = 5,  /* reads the status until the write has ended */
    BACKUP_GIVE_UP = 6,
    BACKUP_FORBID_WRITING = 7
};

/* The status byte of the memory chip. */
#define STATUS_WRITING 1
#define STATUS_WRITE_ALLOWED 2
#define STATUS_WRITE_FAILED 0x20 /* (guess) the transaction gives up when it is set */

#define WRITE_TIMEOUT_MS 4000

/* A message is a row of words with 16 bits each. 0x02000000 marks the first one, 0x01000000 the last
 * one, and bits 16 up count them. The first holds the command in bits 8 to 15. */
static inline int sendRead(u32 address, u32 size, u32 buffer) {
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, ((address >> 16) & 0xff) | 0x02002300, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, (address & 0xffff) | 0x10000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, 0x20000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, (size & 0xffff) | 0x30000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, (buffer >> 16) | 0x40000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, (buffer & 0xffff) | 0x01050000, 0) < 0) {
        return 0;
    }
    return 1;
}

static inline int sendWrite(u32 address, u32 size, u32 buffer) {
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, ((address >> 16) & 0xff) | 0x02002500, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, (address & 0xffff) | 0x10000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, size | 0x20000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, (buffer >> 16) | 0x30000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, (buffer & 0xffff) | 0x01040000, 0) < 0) {
        return 0;
    }
    return 1;
}

/* Asks for the status byte, which goes to gDwcBackupStatusBuffer. The arguments are not used. */
static inline int sendReadStatus(u32 address, u32 size, u32 buffer) {
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM, ((u32)gDwcBackupStatusBuffer >> 24) | 0x02002200, 0) <
        0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM,
            (((u32)gDwcBackupStatusBuffer >> 8) & 0xffff) | 0x10000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(PXI_TAG_NVRAM,
            (((u32)gDwcBackupStatusBuffer << 8) & 0xff00) | 0x01020000, 0) < 0) {
        return 0;
    }
    return 1;
}

/* Runs a transaction with the other CPU about the backup memory, from `state` on: BACKUP_READ,
 * BACKUP_ALLOW_WRITING to write, or BACKUP_FORBID_WRITING after writing. Each round sends one
 * message, waits for the answer and goes to the next state. Returns 1 on success. Reading sends only
 * the low 16 bits of `size`. */
int DwcBackup_RunFifoTransaction(u32 state, u32 address, u32 size, u32 buffer) {
    int sent = 0;
    u64 start;
    for (;;) {
        if (!sent) {
            gDwcBackupNvramDone = 0;
            switch (state) {
            case BACKUP_READ:
                sent = sendRead(address, size, buffer);
                break;
            case BACKUP_ALLOW_WRITING:
                sent = PXI_SendWordByFifo(PXI_TAG_NVRAM, 0x03002000, 0) >= 0;
                break;
            case BACKUP_WRITE:
                sent = sendWrite(address, size, buffer);
                start = OS_GetTick();
                break;
            case BACKUP_CHECK_ALLOWED:
            case BACKUP_WAIT_WRITTEN:
                sent = sendReadStatus(address, size, buffer);
                break;
            case BACKUP_GIVE_UP:
                sent = PXI_SendWordByFifo(PXI_TAG_NVRAM, 0x03002d00, 0) >= 0;
                break;
            case BACKUP_FORBID_WRITING:
                sent = PXI_SendWordByFifo(PXI_TAG_NVRAM, 0x03002100, 0) >= 0;
                break;
            }
        } else if (gDwcBackupNvramDone == 1) {
            sent = 0;
            if (gDwcBackupFifoResult == 0) {
                switch (state) {
                case BACKUP_READ:
                    return 1;
                case BACKUP_ALLOW_WRITING:
                    state = BACKUP_CHECK_ALLOWED;
                    break;
                case BACKUP_WRITE:
                    state = BACKUP_WAIT_WRITTEN;
                    break;
                case BACKUP_CHECK_ALLOWED:
                case BACKUP_WAIT_WRITTEN:
                    DC_InvalidateRange(gDwcBackupStatusBuffer, 1);
                    if (state == BACKUP_CHECK_ALLOWED) {
                        if (gDwcBackupStatusBuffer[0] & STATUS_WRITE_ALLOWED) {
                            state = BACKUP_WRITE;
                        } else {
                            return 0;
                        }
                    } else {
                        if (!(gDwcBackupStatusBuffer[0] & STATUS_WRITING)) {
                            return 1;
                        }
                        if ((gDwcBackupStatusBuffer[0] & STATUS_WRITE_FAILED) ||
                            _ll_udiv((OS_GetTick() - start) << 6, 0x82ea) > WRITE_TIMEOUT_MS) {
                            state = BACKUP_GIVE_UP;
                        } else {
                            WaitByLoop(0x4000);
                        }
                    }
                    break;
                case BACKUP_GIVE_UP:
                    return 0;
                case BACKUP_FORBID_WRITING:
                    return 1;
                }
            } else {
                return 0;
            }
        }
    }
}
