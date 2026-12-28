#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

/* Asks the request thread to give up and waits for it. */
void DwcHttp_StopRequestThread(DwcHttp *http) {
    if (http->ready != 0xff) {
        return;
    }
    OS_LockMutex(&http->stopMutex);
    http->stop = 1;
    OS_UnlockMutex(&http->stopMutex);
    if (http->thread.id != 0) {
        OS_JoinThread(&http->thread);
    }
}
