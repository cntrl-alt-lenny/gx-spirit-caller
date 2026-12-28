#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include <nitro/wm_state.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

extern int WMi_GetStatusAddress(void);
extern int WM_Disable(int callback);
extern int WM_PowerOff(int callback);
extern void WcmWmcbCommon(WmEvent *event);
extern void WcmWcmbReset(WmEvent *event);
extern WcmWork *gWcmWork;

/* Shuts down towards the phase after WCM_Init, from the idle, connected, searching or error phase.
 * In that phase itself there is nothing to do (OK), while terminating it is IN_PROGRESS, and the
 * other phases fail. A running search ends at its next event. Returns a WCM_RESULT_. */
int WCM_TerminateAsync(void) {
    int irq = OS_DisableIrq();
    unsigned short *state;      /* WmStatus.state */
    int result;

    if (gWcmWork == 0) {
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    }
    switch (gWcmWork->phase) {
    case WCM_PHASE_TERMINATING:
        OS_RestoreIrq(irq);
        return WCM_RESULT_IN_PROGRESS;
    case WCM_PHASE_INITIALIZED:
        OS_RestoreIrq(irq);
        return WCM_RESULT_OK;
    case WCM_PHASE_SEARCHING:
        WcmSetPhase(WCM_PHASE_TERMINATING);
        gWcmWork->notifyId = WCM_NOTICE_TERMINATE;
        OS_RestoreIrq(irq);
        return WCM_RESULT_STARTED;
    default:
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    case WCM_PHASE_IDLE:
    case WCM_PHASE_CONNECTED:
    case WCM_PHASE_ERROR:
        break;
    }
    if (gWcmWork->resetting == 1) {
        WcmSetPhase(WCM_PHASE_TERMINATING);
        gWcmWork->notifyId = WCM_NOTICE_TERMINATE;
    } else {
        state = (unsigned short *)WMi_GetStatusAddress();
        DC_InvalidateRange(state, sizeof(*state));
        switch (*state) {
        case WM_STATE_INITIALIZED:
            result = WM_Finish();
            if (result == WM_ERRCODE_SUCCESS) {
                WcmSetPhase(WCM_PHASE_INITIALIZED);
                gWcmWork->notifyId = WCM_NOTICE_NONE;
                OS_RestoreIrq(irq);
                return WCM_RESULT_OK;
            }
            break;
        case WM_STATE_ENABLED:
            result = WM_Disable((int)WcmWmcbCommon);
            break;
        case WM_STATE_IDLE:
            result = WM_PowerOff((int)WcmWmcbCommon);
            break;
        default:
            gWcmWork->resetting = 1;
            result = WM_Reset(WcmWcmbReset);
            break;
        }
        switch (result) {
        case WM_ERRCODE_OPERATING:
            WcmSetPhase(WCM_PHASE_TERMINATING);
            gWcmWork->notifyId = WCM_NOTICE_TERMINATE;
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
    }
    OS_RestoreIrq(irq);
    return WCM_RESULT_STARTED;
}
