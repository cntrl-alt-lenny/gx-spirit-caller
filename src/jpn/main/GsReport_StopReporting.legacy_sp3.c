#include "../game/peer_socket.h"
#include "../game/datagrams.h"

extern void Gs_ShutdownSocketsStub(void);

/* Ends the report. The server is told only if it is public; the built-in object is not freed. */
void GsReport_StopReporting(GsReport *report) {
    if (report == 0) {
        report = gGsReportDefault;
    }
    if (report->isPublic != 0) {
        GsReport_SendServerReport(report, REPORT_STOPPING);
    }
    if (report->socket != -1) {
        if (report->ownsSocket != 0) {
            Gs_CloseSocket(report->socket);
        }
    }
    report->socket = -1;
    report->lastReportTime = 0;
    if (report->ownsSocket != 0) {
        Gs_ShutdownSocketsStub();
    }
    if (report != &gGsReportStaticObject) {
        GsMem_Free(report);
    }
}
