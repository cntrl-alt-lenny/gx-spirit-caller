#include "../game/dwc_match.h"

/* Drops every peer and searches again; not when hosting or joining a friend. */
void DwcMatch_RestartPeerMatch(void) {
    if (DWC_MATCH->matchType == DWC_MATCH_HOST) {
        return;
    }
    if (DWC_MATCH->matchType == DWC_MATCH_JOIN) {
        return;
    }
    DwcMatch_CloseAllPeers();
    DwcMatch_CancelOrRestartMatch(1);
}
