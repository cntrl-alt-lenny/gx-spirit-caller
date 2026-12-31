/* DwcMatch_ReleaseWork -> src/usa/main/DwcMatch_ReleaseWork.legacy_sp3.c (mwcc 1.2/sp4: push{lr}+sub sp,#4+pop{pc}) */
#include "../game/dwc_match.h"
#include "../game/dwc_peers.h"
#include "../game/dwc_search.h"
#include "../game/dwc_status.h"

void DwcMatch_ReleaseWork(void) {
    DwcMatch_SetWork(0);
    if (gDwcMatchExtraFilter != 0) {
        Dwc_FreeMemory(4, /*r1 leftover*/ gDwcMatchExtraFilter, 0);
        gDwcMatchExtraFilter = 0;
    }
    DwcMatch_ClearSearchKeys();
    if (gDwcMatchTimer != 0) {
        Dwc_FreeMemory(4, gDwcMatchTimer, 0);
        gDwcMatchTimer = 0;
    }
    gDwcMatchOnce.isEnabled = 0;
    gDwcMatchOnce.isDone = 0;
}
