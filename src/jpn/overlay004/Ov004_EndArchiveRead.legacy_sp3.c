#include "ov004_wifi.h"

extern void FS_NotifyArchiveAsyncEnd(void *self, int result);

/* The card's callback after a read. */
void Ov004_EndArchiveRead(void *archive) {
    FS_NotifyArchiveAsyncEnd(archive, 0);
}
