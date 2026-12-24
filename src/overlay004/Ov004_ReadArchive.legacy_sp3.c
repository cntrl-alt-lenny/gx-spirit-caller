#include "ov004_wifi.h"

#define ARCHIVE_PENDING 6

/* Only the base address is read here. */
typedef struct {
    u8 unk00[0x28];
    int base;                       /* where the archive starts on the card */
} CardArchive;

extern void CARDi_ReadRom(u32 dma, int src, void *dst, int size, void (*callback)(void *),
                          void *arg, int async);

/* The archive's function for reading: starts a read and answers that it is still going on. */
int Ov004_ReadArchive(void *archive, void *dst, u32 offset, u32 size) {
    CardArchive *work = archive;

    CARDi_ReadRom(-1, offset + work->base, dst, size, Ov004_EndArchiveRead, work, 1);
    return ARCHIVE_PENDING;
}
