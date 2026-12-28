#include "../game/datagrams.h"

/* Tells the server that something has changed: at once, or as soon as the last report is long
 * enough ago. */
void GsReport_ReportStateChange(GsReport *report) {
    unsigned int elapsed;

    if (report == 0) {
        report = gGsReportDefault;
    }
    if (report->isPublic == 0) {
        return;
    }

    elapsed = (unsigned int)(Gs_GetMilliseconds() - report->lastReportTime);
    if (elapsed < REPORT_MIN_INTERVAL_MSEC) {
        report->isChangePending = 1;
        return;
    }
    GsReport_SendServerReport(report, REPORT_CHANGED);
    report->isChangePending = 0;
}
