#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

extern int WM_EndDCF(int callback);
extern void WcmWmcbEndDCF(WmEvent *event);
extern WcmWork *gWcmWork;

int WCM_DisconnectAsync(void) {
    int mask = OS_DisableIrq();
    WcmWork *work = gWcmWork;

    if (work == 0) {
        OS_RestoreIrq(mask);
        return WCM_RESULT_FAILED;
    }
    switch (work->phase) {
    case WCM_PHASE_DISCONNECTING:
        OS_RestoreIrq(mask);
        return WCM_RESULT_IN_PROGRESS;
    case WCM_PHASE_IDLE:
        OS_RestoreIrq(mask);
        return WCM_RESULT_OK;
    default:
        OS_RestoreIrq(mask);
        return WCM_RESULT_FAILED;
    case WCM_PHASE_CONNECTED:
        break;
    }
    if (work->resetting == 1) {
        WcmSetPhase(WCM_PHASE_DISCONNECTING);
        gWcmWork->notifyId = WCM_NOTICE_DISCONNECT;
    } else {
        switch (WM_EndDCF((int)WcmWmcbEndDCF)) {
        case WM_ERRCODE_OPERATING:
            WcmSetPhase(WCM_PHASE_DISCONNECTING);
            gWcmWork->notifyId = WCM_NOTICE_DISCONNECT;
            break;
        case WM_ERRCODE_FIFO_ERROR:
            OS_RestoreIrq(mask);
            return WCM_RESULT_FIFO_ERROR;
        case WM_ERRCODE_ILLEGAL_STATE:
        default:
            WcmSetPhase(WCM_PHASE_FATAL);
            OS_RestoreIrq(mask);
            return WCM_RESULT_FATAL;
        }
    }
    OS_RestoreIrq(mask);
    return WCM_RESULT_STARTED;
}
