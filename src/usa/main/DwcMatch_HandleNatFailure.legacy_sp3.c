/* DwcMatch_HandleNatFailure: a try to get through to another console failed. Unless that is no matter, it ends
 * the match when joining a friend, and else with the fifth failure. Return 0 if it did. */
#include "../game/dwc_session.h"

enum { MAX_FAILURES = 5, DETAIL_NOT_CONNECTED = -86420 };

extern void DwcMatch_Fail(int error, int detail);

int DwcMatch_HandleNatFailure(int isNoMatter) {
    if (isNoMatter != 0) {
        return 1;
    }
    if (DWC_MATCH->type != DWC_MATCH_JOIN) {
        DWC_MATCH->natFailures++;
    }
    if (DWC_MATCH->type == DWC_MATCH_JOIN
        || DWC_MATCH->natFailures >= MAX_FAILURES) {
        DwcMatch_Fail(DWC_ERROR_NETWORK, DETAIL_NOT_CONNECTED);
        return 0;
    }
    return 1;
}
