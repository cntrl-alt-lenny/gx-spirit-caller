#include "../game/wcm_state.h"
#include "../game/wireless_scan.h"
#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

/* The callback for WM_EVENT_INDICATION. Only one counts, a FIFO error with the number 37 (its
 * meaning is not known): a connection is reset, and one that is starting or ending is marked as
 * failed. */
void WcmWmcbIndication(WmEvent *event) {
    if (event->packet.error != WM_ERRCODE_FIFO_ERROR) {
        return;
    }
    if (event->packet.state != WM_STATECODE_FIFO_ERROR) {
        return;
    }
    if (event->packet.unk06 != 37) {
        return;
    }
    switch (gWcmWork->phase) {
    case WCM_PHASE_CONNECTING:
        WcmSetPhase(WCM_PHASE_ERROR);
        break;
    case WCM_PHASE_CONNECTED:
    case WCM_PHASE_ERROR:
        WcmWmReset();
        break;
    case WCM_PHASE_DISCONNECTING:
        WcmSetPhase(WCM_PHASE_ERROR);
        break;
    case WCM_PHASE_FATAL:
    default:
        break;
    }
}
