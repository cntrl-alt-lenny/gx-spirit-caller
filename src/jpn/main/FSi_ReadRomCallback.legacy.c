#include "../game/card_service.h"
#include "../game/file_system.h"

/* The read function of the archive of the game card. */
int FSi_ReadRomCallback(FSArchive *archive, void *dst, unsigned int offset, int size) {
    CARDi_ReadRom(gFsDefaultDmaNo, offset, dst, size, FSi_OnRomReadDone, archive, 1);
    return FS_RESULT_ASYNC;
}
