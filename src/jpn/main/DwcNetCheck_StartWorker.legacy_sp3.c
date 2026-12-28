#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

void DwcNetCheck_StartWorker(void) {
    if (gDwcNetCheckWork->thread.id != 0) {
        if (OS_IsThreadTerminated(&gDwcNetCheckWork->thread) == 0) {
            return;
        }
    }
    OS_CreateThread(&gDwcNetCheckWork->thread, DwcNetCheck_RunWorker, gDwcNetCheckWork,
                    gDwcNetCheckWork->threadStack + DWC_THREAD_STACK_SIZE, DWC_THREAD_STACK_SIZE,
                    DWC_THREAD_PRIORITY);
    OS_WakeupThreadDirect(&gDwcNetCheckWork->thread);
}
