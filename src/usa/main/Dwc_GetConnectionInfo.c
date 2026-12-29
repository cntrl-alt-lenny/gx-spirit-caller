/* Dwc_GetConnectionInfo: the connection data of a slot, &gDwcConnectionInfos[slot]. */
#include "../game/dwc_service_data.h"
#include "../game/dwc_match.h"

extern DwcConnectionInfo gDwcConnectionInfos[32];

DwcConnectionInfo *Dwc_GetConnectionInfo(int slot) {
    return &gDwcConnectionInfos[slot];
}
