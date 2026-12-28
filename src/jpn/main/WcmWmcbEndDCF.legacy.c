#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

extern WcmWork *gWcmWork;
extern void WcmWmcbDisconnect(WmEvent *event);
/* `line` grows with the place of the call: a line number of the original file (guess). */
extern void WcmNotify(int result, int bssDesc, int detail, int line);

/* The callback of WM_EndDCF: the data transfer has ended, so WM_Disconnect comes next. Some
 * failures, and the error phase, lead to a reset instead. */
void WcmWmcbEndDCF(WmEvent *event) {
    switch (event->head.error) {
    case WM_ERRCODE_SUCCESS:
        if (gWcmWork->phase == WCM_PHASE_ERROR) {
            WcmSetPhase(WCM_PHASE_DISCONNECTING);
            WcmWmReset();
            return;
        }

        switch (WM_Disconnect(WcmWmcbDisconnect, 0)) {
        case WM_ERRCODE_OPERATING:
            return;
        case WM_ERRCODE_FIFO_ERROR:
            WcmSetPhase(WCM_PHASE_ERROR);
            WcmNotify(WCM_RESULT_FAILED, (int)gWcmWork->bssDesc, 0, 2228);
            return;
        case WM_ERRCODE_ILLEGAL_STATE:
            WcmSetPhase(WCM_PHASE_DISCONNECTING);
            WcmWmReset();
            return;
        default:
            WcmSetPhase(WCM_PHASE_FATAL);
            WcmNotify(WCM_RESULT_FATAL, (int)gWcmWork->bssDesc, 0, 2240);
            return;
        }

    case WM_ERRCODE_FAILED:
    case WM_ERRCODE_ILLEGAL_STATE:
        WcmSetPhase(WCM_PHASE_DISCONNECTING);
        WcmWmReset();
        return;

    default:
    case WM_ERRCODE_OPERATING:
    case WM_ERRCODE_WM_DISABLE:
        WcmSetPhase(WCM_PHASE_FATAL);
        WcmNotify(WCM_RESULT_FATAL, (int)gWcmWork->bssDesc, 0, 2259);
        return;
    }
}
