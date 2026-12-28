#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

/* A copy of params.otherServer; no code of the main program seen here reads it. */
extern int gDwcHttpUsesOtherServer;

void DwcHttp_StartRequestThread(DwcHttp *http, int priority) {
    http->stop = 0;
    OS_InitMutex(&http->stopMutex);
    OS_InitMutex(&http->lengthMutex);
    if (http->params.otherServer == 1) {
        gDwcHttpUsesOtherServer = 1;
    } else {
        gDwcHttpUsesOtherServer = 0;
    }
    if (http->thread.id != 0) {
        if (OS_IsThreadTerminated(&http->thread) == 0) {
            return;
        }
    }
    OS_CreateThread(&http->thread, DwcHttp_RunRequestThread, http,
                    http->threadStack + DWC_THREAD_STACK_SIZE, DWC_THREAD_STACK_SIZE, priority);
    OS_WakeupThreadDirect(&http->thread);
}
