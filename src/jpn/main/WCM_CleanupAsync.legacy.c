#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

extern int WM_PowerOff(int callback);
extern void WcmWmcbCommon(WmEvent *event);
extern WcmWork *gWcmWork;

/* Undoes WCM_StartupAsync: from the idle phase back to the one after WCM_Init. Returns a
 * WCM_RESULT_. */
int WCM_CleanupAsync(void) {
    int irq = OS_DisableIrq();

    if (gWcmWork == 0) {
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    }
    switch (gWcmWork->phase) {
    case WCM_PHASE_CLEANING_UP:
        OS_RestoreIrq(irq);
        return WCM_RESULT_IN_PROGRESS;
    case WCM_PHASE_INITIALIZED:
        OS_RestoreIrq(irq);
        return WCM_RESULT_OK;
    default:
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    case WCM_PHASE_IDLE:
        switch (WM_PowerOff((int)WcmWmcbCommon)) {
        case WM_ERRCODE_OPERATING:
            WcmSetPhase(WCM_PHASE_CLEANING_UP);
            gWcmWork->notifyId = WCM_NOTICE_CLEANUP;
            break;
        case WM_ERRCODE_FIFO_ERROR:
            OS_RestoreIrq(irq);
            return WCM_RESULT_FIFO_ERROR;
        case WM_ERRCODE_ILLEGAL_STATE:
        default:
            WcmSetPhase(WCM_PHASE_FATAL);
            OS_RestoreIrq(irq);
            return WCM_RESULT_FATAL;
        }
        OS_RestoreIrq(irq);
        return WCM_RESULT_STARTED;
    }
}
