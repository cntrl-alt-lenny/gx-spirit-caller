#include "../game/datagrams.h"

/* "No challenge value was received from the master server." */
extern char gGsReportNoChallengeError[];

/* Sends the report that is due: again while the server has not reacted, for a change that waits, or
 * the periodic one. After too many without a reaction the game is told once. Sends a keep-alive
 * packet if nothing else was sent for a while; that test uses the time read at the start, so it
 * can also follow a report just sent. */
void GsReport_UpdateReportTimers(GsReport *report) {
    int now = Gs_GetMilliseconds();

    if (report->socket == -1) {
        return;
    }

    if (report->retryCount > 0
        && (unsigned int)(now - report->lastReportTime) > REPORT_MIN_INTERVAL_MSEC) {
        if (report->retryCount >= REPORT_RETRY_LIMIT) {
            report->retryCount = 0;
            report->failed(REPORT_ERROR_NO_ANSWER, gGsReportNoChallengeError, report->user);
            return;
        }
        GsReport_SendServerReport(report, REPORT_NOT_ANSWERED);
        report->retryCount += 1;
    } else if (report->isChangePending != 0
               && (unsigned int)(now - report->lastReportTime) > REPORT_MIN_INTERVAL_MSEC) {
        GsReport_SendServerReport(report, REPORT_CHANGED);
    } else if ((unsigned int)(now - report->lastReportTime) > REPORT_INTERVAL_MSEC
               || report->lastReportTime == 0
               || (unsigned int)now < (unsigned int)report->lastReportTime) {
        GsReport_SendServerReport(report, REPORT_PERIODIC);
    }

    if ((unsigned int)(now - report->lastSendTime) > REPORT_KEEP_ALIVE_MSEC) {
        GsReport_SendKeepAlive(report);
    }
}
