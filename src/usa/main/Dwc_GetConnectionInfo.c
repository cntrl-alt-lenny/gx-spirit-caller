/* Dwc_GetConnectionInfo: the connection data of a slot, &gDwcConnectionInfos[slot]. */
#include "../game/dwc_match.h"

extern char gDwcConnectionInfos[];

DwcConnectionInfo *Dwc_GetConnectionInfo(int slot) {
    return &((DwcConnectionInfo *)gDwcConnectionInfos)[slot];
}
