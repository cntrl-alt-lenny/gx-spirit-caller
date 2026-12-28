/* Dwc_GetPlayerCount: how many players are in the match, with this one. In a match of type HOST or
 * JOIN only the players that belong to it already count. */
#include "../game/dwc_session.h"

extern int DwcMatch_GetMaskedPeerCount(void);
extern int DwcMatch_GetPeerCount(void);

int Dwc_GetPlayerCount(void) {
    if (gDwcControl == 0) {
        return 0;
    }
    if (gDwcControl->match.type == DWC_MATCH_HOST || gDwcControl->match.type == DWC_MATCH_JOIN) {
        return DwcMatch_GetMaskedPeerCount() + 1;
    }
    return DwcMatch_GetPeerCount() + 1;
}
