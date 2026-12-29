/* Dwc_StepConnection: go on with connecting to the internet; once connected, notice when the
 * wireless part leaves the phase it has during a connection. */
#include "../game/dwc_ap.h"
#include "../game/dwc_connections.h"
#include "../game/dwc_session.h"
#include <nitro/wcm.h>

enum { WCM_PHASE_CONNECTED = 9 };

void Dwc_StepConnection(void) {
    DwcLink *link = gDwcLink;

    if (link == 0) {
        return;
    }
    if (link->state == DWC_LINK_CONNECTING) {
        gDwcLink->stepResult = DwcAp_StepConnection();
        return;
    }
    if (link->state != DWC_LINK_CONNECTED) {
        return;
    }
    if (link->isWatched == 0) {
        return;
    }
    if (WCM_GetPhase() == WCM_PHASE_CONNECTED) {
        return;
    }
    gDwcLink->isWatched = 0;
    gDwcLink->state = DWC_LINK_LOST;
}
