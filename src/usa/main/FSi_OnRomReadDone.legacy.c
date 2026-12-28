#include "../game/file_system.h"

extern int CARD_IsPulledOut(void);

/* Ends a read of the card's archive; the result is 5 when the card was pulled out. */
void FSi_OnRomReadDone(void *archive) {
    FS_NotifyArchiveAsyncEnd(archive, CARD_IsPulledOut() ? 5 : 0);
}
