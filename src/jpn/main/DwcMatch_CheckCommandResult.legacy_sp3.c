#include "../game/dwc_peers.h"
#include "../game/dwc_search.h"
#include "../game/dwc_match.h"

int DwcMatch_CheckCommandResult(int result) {
    if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY) {
        return DwcMatch_CheckBrowserResult(result);
    }
    return DwcMatch_CheckGpResult(result);
}
