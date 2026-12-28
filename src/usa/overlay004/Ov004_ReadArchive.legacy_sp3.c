#include "../game/file_system.h"

extern void Ov004_EndArchiveRead(void *archive);
extern void CARDi_ReadRom(unsigned int a, int b, void *c, int d, void (*e)(void *), void *f, int g);

/* For a card archive the base is a ROM offset. Ov004_EndArchiveRead signals completion. */
int Ov004_ReadArchive(void *archive, void *dst, unsigned int offset, unsigned int size) {
    FSArchive *work = archive;

    CARDi_ReadRom(-1, offset + (int)work->mapBase, dst, size, Ov004_EndArchiveRead, work, 1);
    return FS_RESULT_ASYNC;
}
