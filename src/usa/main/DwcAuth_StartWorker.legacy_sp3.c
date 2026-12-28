#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

extern void DwcAuth_RunWorker(void);

void DwcAuth_StartWorker(void) {
    OS_InitMutex(&gDwcAuthWork->mutex);
    gDwcAuthWork->stop = 0;
    if (gDwcAuthWork->thread.id != 0) {
        if (OS_IsThreadTerminated(&gDwcAuthWork->thread) == 0) {
            return;
        }
    }
    OS_CreateThread(&gDwcAuthWork->thread, DwcAuth_RunWorker, &gDwcAuthWork,
                    gDwcAuthWork->threadStack + DWC_THREAD_STACK_SIZE, DWC_THREAD_STACK_SIZE,
                    DWC_THREAD_PRIORITY);
    OS_WakeupThreadDirect(&gDwcAuthWork->thread);
}
