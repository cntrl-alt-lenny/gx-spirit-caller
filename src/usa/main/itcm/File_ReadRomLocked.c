/* Read `count` bytes at `offset` past the file's start straight from the card, on the DMA channel
 * in gFileReadDmaChannel (nothing else names that variable, so it stays 0): take a card lock, drop the
 * buffer from the data cache, read, and give the lock back.
 * Answers 0 when no lock id is free. */
#include "../../game/file_io.h"
#include <nitro/os_cache.h>
#include <nitro/os_lock.h>

typedef unsigned int u32;
typedef unsigned short u16;

extern u32 gFileReadDmaChannel;
extern void CARD_UnlockRom(u16 lockId);
extern void CARD_LockRom(u16 lockId);
extern void CARDi_ReadRom(u32 dmaNo, int src, void *dest, int size, void (*callback)(void *),
        void *arg, int async);

int File_ReadRomLocked(int *pos, int offset, void *buf, int count) {
    int lockId = OS_GetLockID();

    if (lockId < 0)
        return 0;
    DC_FlushRange(buf, count);
    CARD_LockRom(lockId);
    CARDi_ReadRom(gFileReadDmaChannel, *pos + offset, buf, count, 0, 0, 0);
    CARD_UnlockRom(lockId);
    OS_ReleaseLockID(lockId);
    return 1;
}
