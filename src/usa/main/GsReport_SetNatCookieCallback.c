#include "../game/datagrams.h"

/* Sets the function that hears of requests for NAT negotiation. */
void GsReport_SetNatCookieCallback(GsReport *report, GsReportNatCallback callback) {
    if (report == 0) {
        report = gGsReportDefault;
    }
    report->natRequested = callback;
}
