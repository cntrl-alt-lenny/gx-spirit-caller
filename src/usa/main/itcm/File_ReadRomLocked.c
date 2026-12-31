/* Read count bytes at offset from the start of the file, using the ROM DMA channel
 * saved by Sound_InitArchiveAndHeap. Return 0 if no lock ID is free. */
#include "../../game/archive_data.h"
#include "../../game/file_io.h"
#include <nitro/os_cache.h>
#include <nitro/os_lock.h>

typedef unsigned int u32;
typedef unsigned short u16;

extern void CARD_UnlockRom(u16 lockId);
extern void CARD_LockRom(u16 lockId);
extern void CARDi_ReadRom(u32 dmaNo, int src, void *dest, int size, void (*callback)(void *),
        void *arg, int async);

int File_ReadRomLocked(int *pos, int offset, void *buf, int count) {
    int lockId = OS_GetLockID();

    if (lockId < 0) {
        return 0;
    }
    DC_FlushRange(buf, count);
    CARD_LockRom(lockId);
    CARDi_ReadRom(gFileReadDmaChannel, *pos + offset, buf, count, 0, 0, 0);
    CARD_UnlockRom(lockId);
    OS_ReleaseLockID(lockId);
    return 1;
}
