#include "../game/wcm_state.h"
#include "../game/wireless_scan.h"
#include <nitro/os_irq.h>
#include "../game/library_objects.h"

/* Gives up the work area of WCM_Init. Returns WCM_RESULT_FAILED while the manager is started. */
int WCM_Finish(void) {
    int irq = OS_DisableIrq();
    WcmWork *work = gWcmWork;

    if (work == 0) {
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    }

    if (work->phase != WCM_PHASE_INITIALIZED) {
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    }

    gWcmWork = 0;
    OS_RestoreIrq(irq);
    return WCM_RESULT_OK;
}
