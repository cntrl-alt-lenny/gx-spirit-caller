#include "../game/gs_report_data.h"
#include "../game/datagrams.h"

extern int Gs_ReceiveDatagram(int sock, void *buffer, int size, int flags, SocketAddress *from,
                              int *fromLen);
extern int Gs_IsSocketReadable(int sock);

/* Handles all packets that wait on the socket, if it belongs to the report. */
void GsReport_ReceiveQueries(GsReport *report) {
    SocketAddress from;
    int fromLength = 8;
    int size;

    if (report->ownsSocket == 0) {
        return;
    }
    if (Gs_IsSocketReadable(report->socket) == 0) {
        return;
    }

    do {
        size = Gs_ReceiveDatagram(report->socket, gGsReportReceiveBuffer, 0xff, 0, &from,
                                  &fromLength);
        if (size != -1) {
            gGsReportReceiveBuffer[size] = 0;
            GsReport_HandleQueryPacket(report, (signed char *)gGsReportReceiveBuffer, size, &from);
        }
    } while (Gs_IsSocketReadable(report->socket) != 0);
}
