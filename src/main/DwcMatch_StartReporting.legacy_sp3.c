#include "game/dwc_search.h"
#include "game/dwc_status.h"
#include "game/dwc_match.h"

/* Starts to report this console to the server list. Returns 1 if that worked, else 0. */
int DwcMatch_StartReporting(void) {
    if (DwcMatch_GetWork() == 0 || DWC_MATCH->ownProfileId == 0 || Dwc_HasError() != 0) {
        return 0;
    }
    return DwcMatch_InitServerReporting(DWC_MATCH->ownProfileId) == 0;
}
