#include "../game/dwc_match.h"

extern void GsReport_ReportStateChange(struct GsReport *report);

/* Zeroes the player counts of this console's server entry, unless it hosts for friends. */
void DwcMatch_ResetReportedCounts(void) {
    if (DWC_MATCH->matchType == DWC_MATCH_HOST) {
        return;
    }
    DWC_MATCH->memberCount = 0;
    DWC_MATCH->maxMembers = 0;
    GsReport_ReportStateChange(DWC_MATCH->report);
}
