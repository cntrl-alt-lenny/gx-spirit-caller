#include "../game/dwc_backup_data.h"
#include "../game/cartridge_slot.h"
#include <nitro/os_cache.h>
#include <nitro/os_time.h>
#include <nitro/pxi.h>

typedef unsigned int u32;
typedef unsigned long long u64;
extern u64 _ll_udiv(u64, u64);
static inline int send1(u32 a, u32 b, u32 c) {
    if (PXI_SendWordByFifo(4, ((a >> 16) & 0xff) | 0x02002300, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, (a & 0xffff) | 0x10000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, 0x20000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, (b & 0xffff) | 0x30000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, (c >> 16) | 0x40000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, (c & 0xffff) | 0x01050000, 0) < 0) {
        return 0;
    }
    return 1;
}
static inline int send2(u32 a, u32 b, u32 c) {
    if (PXI_SendWordByFifo(4, ((a >> 16) & 0xff) | 0x02002500, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, (a & 0xffff) | 0x10000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, b | 0x20000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, (c >> 16) | 0x30000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, (c & 0xffff) | 0x01040000, 0) < 0) {
        return 0;
    }
    return 1;
}
static inline int send3(u32 a, u32 b, u32 c) {
    if (PXI_SendWordByFifo(4, ((u32)gDwcBackupStatusBuffer >> 24) | 0x02002200, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, (((u32)gDwcBackupStatusBuffer >> 8) & 0xffff) | 0x10000, 0) < 0) {
        return 0;
    }
    if (PXI_SendWordByFifo(4, (((u32)gDwcBackupStatusBuffer << 8) & 0xff00) | 0x01020000, 0) < 0) {
        return 0;
    }
    return 1;
}
/* Runs a transaction with the other CPU about the backup memory, from `state` on: 1 reads, 2
 * starts a write, 7 is sent after writing. Returns 1 on success. State 1 sends only the low 16 bits
 * of `size`. */
int DwcBackup_RunFifoTransaction(u32 state, u32 address, u32 size, u32 buffer) {
    int sent = 0;
    u64 start;
    for (;;) {
        if (!sent) {
            gDwcBackupNvramDone = 0;
            switch (state) {
            case 1:
                sent = send1(address, size, buffer);
                break;
            case 2:
                sent = PXI_SendWordByFifo(4, 0x03002000, 0) >= 0;
                break;
            case 3:
                sent = send2(address, size, buffer);
                start = OS_GetTick();
                break;
            case 4:
            case 5:
                sent = send3(address, size, buffer);
                break;
            case 6:
                sent = PXI_SendWordByFifo(4, 0x03002d00, 0) >= 0;
                break;
            case 7:
                sent = PXI_SendWordByFifo(4, 0x03002100, 0) >= 0;
                break;
            }
        } else if (gDwcBackupNvramDone == 1) {
            sent = 0;
            if (gDwcBackupFifoResult == 0) {
                switch (state) {
                case 1:
                    return 1;
                case 2:
                    state = 4;
                    break;
                case 3:
                    state = 5;
                    break;
                case 4:
                case 5:
                    DC_InvalidateRange(gDwcBackupStatusBuffer, 1);
                    if (state == 4) {
                        if (gDwcBackupStatusBuffer[0] & 2) {
                            state = 3;
                        } else {
                            return 0;
                        }
                    } else {
                        if (!(gDwcBackupStatusBuffer[0] & 1)) {
                            return 1;
                        }
                        if ((gDwcBackupStatusBuffer[0] & 0x20) ||
                            _ll_udiv((OS_GetTick() - start) << 6, 0x82ea) > 4000) {
                            state = 6;
                        } else {
                            WaitByLoop(0x4000);
                        }
                    }
                    break;
                case 6:
                    return 0;
                case 7:
                    return 1;
                }
            } else {
                return 0;
            }
        }
    }
}
