#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

/* Asks the login thread and its request to give up, then waits for the thread. */
void DwcAuth_StopWorker(void) {
    if (gDwcAuthWork == 0) {
        return;
    }
    OS_LockMutex(&gDwcAuthWork->mutex);
    gDwcAuthWork->stop = 1;
    OS_UnlockMutex(&gDwcAuthWork->mutex);
    if (gDwcAuthWork->http != 0) {
        DwcHttp_StopRequestThread(gDwcAuthWork->http);
    }
    if (gDwcAuthWork->thread.id != 0) {
        OS_JoinThread(&gDwcAuthWork->thread);
    }
}
