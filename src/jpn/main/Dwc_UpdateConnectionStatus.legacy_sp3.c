/* Dwc_UpdateConnectionStatus: how far the connection to the internet is, as a DWC_LINK_ state; 0 if
 * it is not set up. An error is kept in the state and reported. */
#include "../game/dwc_ap.h"
#include "../game/dwc_connections.h"
#include "../game/dwc_session.h"

/* From DwcAp_GetConnectionStatus; below 0 it is an error, and the first ten are worse. */
enum { STATUS_CONNECTED = 5, LAST_FATAL_STATUS = -10 };
enum { ERROR_NO_CONNECTION = 5, FATAL_DETAIL = 700 };

int Dwc_UpdateConnectionStatus(void) {
    int status;

    if (gDwcLink == 0) {
        return 0;
    }
    if (gDwcLink->state == DWC_LINK_READY) {
        return gDwcLink->state;
    }
    status = DwcAp_GetConnectionStatus();
    if (status == STATUS_CONNECTED) {
        gDwcLink->state = DWC_LINK_CONNECTED;
        gDwcLink->isWatched = 1;
        return DWC_LINK_CONNECTED;
    }
    if (status < 0) {
        if (status >= LAST_FATAL_STATUS) {
            Dwc_SetError(DWC_ERROR_FATAL, status - FATAL_DETAIL);
            gDwcLink->state = DWC_LINK_BROKEN;
            return DWC_LINK_BROKEN;
        }
        Dwc_SetError(ERROR_NO_CONNECTION, status);
        gDwcLink->state = DWC_LINK_FAILED;
        return DWC_LINK_FAILED;
    }
    return DWC_LINK_CONNECTING;
}
