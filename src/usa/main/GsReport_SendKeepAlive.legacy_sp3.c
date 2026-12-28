#include "../game/datagrams.h"

void GsReport_SendKeepAlive(GsReport *report) {
    GsReportBuffer buffer;

    buffer.len = 0;
    GsReport_InitPacketHeader(&buffer, 8, (unsigned char *)report->id);
    Gs_SendDatagram(report->socket, &buffer, buffer.len, 0, &report->server, 8);
    report->lastSendTime = Gs_GetMilliseconds();
}
