#include "../game/dwc_connections.h"
#include "../game/dwc_session.h"

int Dwc_IsLinkLost(void) {
    DwcLink *link = gDwcLink;

    if (link && link->state == DWC_LINK_LOST) {
        return 1;
    }
    return 0;
}
