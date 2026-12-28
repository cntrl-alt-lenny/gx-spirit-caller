#include "ov004_wifi.h"

extern void FS_NotifyArchiveAsyncEnd(struct FSArchive *archive, int result);

/* The card's callback after a read. */
void Ov004_EndArchiveRead(void *archive) {
    FS_NotifyArchiveAsyncEnd(archive, 0);
}
