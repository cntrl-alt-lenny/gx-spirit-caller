#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

/* Stops the request and the login, waits for the thread and sets the error code to -7. */
void DwcNetCheck_StopWorker(void) {
    if (gDwcNetCheckWork == 0) {
        return;
    }
    if (gDwcNetCheckHttp != 0) {
        DwcHttp_StopRequestThread(gDwcNetCheckHttp);
    }
    DwcAuth_StopWorker();
    if (gDwcNetCheckWork->thread.id != 0) {
        OS_JoinThread(&gDwcNetCheckWork->thread);
    }
    gDwcNetCheckWork->errorCode = -7;
}
