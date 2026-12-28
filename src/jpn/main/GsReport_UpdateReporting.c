#include "../game/datagrams.h"

/* To be called regularly: sends the reports that are due. Queries are read here only if the report
 * owns its socket. */
void GsReport_UpdateReporting(GsReport *report) {
    if (report == 0) {
        report = gGsReportDefault;
    }
    if (report->isPublic) {
        GsReport_UpdateReportTimers(report);
    }
    GsReport_ReceiveQueries(report);
}
