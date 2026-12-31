#include "game/dwc_search.h"
#include "game/dwc_match.h"
#include "game/datagrams.h"

/* Runs the server entry and, in the states below, asks for it to be sent again unless a send is
 * already waiting. */
void DwcMatch_UpdateReporting(GsReport *report) {
    if (report == 0) {
        return;
    }
    GsReport_UpdateReporting(report);
    if (report->isChangePending != 0) {
        return;
    }
    switch (DWC_MATCH->matchType) {
    case DWC_MATCH_ANYBODY:
    case DWC_MATCH_FRIENDS:
        switch (DWC_MATCH->state) {
        case DWC_STATE_WAIT_HOST:
        case DWC_STATE_WAIT_LISTED:
        case DWC_STATE_SEARCH:
        case DWC_STATE_RESERVE:
        case DWC_STATE_NAT:
        case DWC_STATE_ACCEPT_NAT:
            GsReport_ReportStateChange(DWC_MATCH->report);
            break;
        }
        break;
    case DWC_MATCH_HOST:
        if (DWC_MATCH->state == DWC_STATE_ACCEPT_NAT) {
            GsReport_ReportStateChange(DWC_MATCH->report);
        }
        break;
    }
}
