#include "game/dwc_ap.h"
#include "game/wireless_scan.h"
#include "game/library_objects.h"
#include <nitro/wcm.h>

/* One step of switching the wireless part off, whatever it is doing; call it until it is done.
 * Returns 1 when it is off, -1 after a fatal error, else 0. The phases in which it only waits are
 * listed because the original has a table of all of them. */
int DwcAp_StepWirelessShutdown(void) {
    int phase = WCM_GetPhase();
    switch (phase) {
    case 0:
        return 1;
    case WCM_PHASE_INITIALIZED:
        WCM_Finish();
        break;
    case WCM_PHASE_STARTING:
        break;
    case WCM_PHASE_IDLE:
        WCM_CleanupAsync();
        break;
    case WCM_PHASE_CLEANING_UP:
        break;
    case WCM_PHASE_SEARCH_STARTING:
        break;
    case WCM_PHASE_SEARCHING:
        WCM_EndSearchAsync();
        break;
    case WCM_PHASE_SEARCH_ENDING:
        break;
    case WCM_PHASE_CONNECTING:
        break;
    case WCM_PHASE_CONNECTED:
        WCM_DisconnectAsync();
        break;
    case WCM_PHASE_DISCONNECTING:
        break;
    case WCM_PHASE_ERROR:
        WCM_TerminateAsync();
        break;
    case WCM_PHASE_FATAL:
        DwcAp_RecordError(0);
        return -1;
    default:
        break;
    }
    return 0;
}
