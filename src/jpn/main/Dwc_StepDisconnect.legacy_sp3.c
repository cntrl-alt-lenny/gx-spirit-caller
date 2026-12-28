/* Dwc_StepDisconnect: go on with closing the connection to the internet. Return 1 when it is closed
 * or was never there. In DWC_LINK_BROKEN nothing is tried and the result is always 0. */
#include "../game/dwc_session.h"

extern int DwcAp_StepShutdown(void);

int Dwc_StepDisconnect(void) {
    DwcLink *link = gDwcLink;

    if (link == 0) {
        return 1;
    }
    if (link->state == DWC_LINK_BROKEN) {
        return 0;
    }
    if (link->state == DWC_LINK_READY) {
        gDwcLink = 0;
        return 1;
    }
    link->state = DWC_LINK_DISCONNECTING;
    if (DwcAp_StepShutdown() != 0) {
        gDwcLink = 0;
        return 1;
    }
    return 0;
}
