#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

/* `line` grows with the place of the call: a line number of the original file (guess). */
extern void WcmNotify(int result, int bssDesc, int detail, int line);
extern WcmWork *gWcmWork;

/* The callback of WM_Disconnect. A reset ends the connection instead after FAILED or ILLEGAL_STATE,
 * and also after success in the error phase; other errors are fatal. */
void WcmWmcbDisconnect(WmEvent *event) {
    switch (event->head.error) {
    case WM_ERRCODE_SUCCESS:
        if (gWcmWork->phase == WCM_PHASE_ERROR) {
            WcmSetPhase(WCM_PHASE_DISCONNECTING);
            WcmWmReset();
        } else {
            gWcmWork->aid = 0;
            WcmSetPhase(WCM_PHASE_IDLE);
            WcmNotify(WCM_RESULT_OK, (int)gWcmWork->bssDesc, 0, 2109);
        }
        break;
    case WM_ERRCODE_FAILED:
    case WM_ERRCODE_ILLEGAL_STATE:
        WcmSetPhase(WCM_PHASE_DISCONNECTING);
        WcmWmReset();
        break;
    case WM_ERRCODE_OPERATING:
    case WM_ERRCODE_WM_DISABLE:
    default:
        WcmSetPhase(WCM_PHASE_FATAL);
        WcmNotify(WCM_RESULT_FATAL, (int)gWcmWork->bssDesc, 0, 2127);
        break;
    }
}
