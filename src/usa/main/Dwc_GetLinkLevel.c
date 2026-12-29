/* Dwc_GetLinkLevel: minimal pass-through thunk to WCM_GetLinkLevel. */

#include "../game/dwc_connections.h"
#include "../game/wireless_scan.h"

int Dwc_GetLinkLevel(void) {
    return WCM_GetLinkLevel();
}
