#include "../game/wcm_state.h"
#include "../game/wireless_scan.h"
#include <nitro/os_irq.h>
#include <nitro/wcm.h>

#include "../game/library_objects.h"

int WCM_EndSearchAsync(void) {
    int mask = OS_DisableIrq();
    WcmWork *work = gWcmWork;

    if (work == 0) {
        OS_RestoreIrq(mask);
        return WCM_RESULT_FAILED;
    }

    switch (work->phase) {
    case WCM_PHASE_SEARCHING:
        WcmSetPhase(WCM_PHASE_SEARCH_ENDING);
        gWcmWork->notifyId = WCM_NOTICE_END_SEARCH;
        break;
    case WCM_PHASE_SEARCH_ENDING:
        OS_RestoreIrq(mask);
        return WCM_RESULT_IN_PROGRESS;
    case WCM_PHASE_IDLE:
        OS_RestoreIrq(mask);
        return WCM_RESULT_OK;
    default:
        OS_RestoreIrq(mask);
        return WCM_RESULT_FAILED;
    }

    OS_RestoreIrq(mask);
    return WCM_RESULT_STARTED;
}
